#include "core/game/turn.h"

#include <algorithm>
#include <format>
#include <utility>
#include <vector>

#include "core/game/battle.h"
#include "core/game/bodies.h"
#include "core/game/clock.h"
#include "core/game/combat.h"
#include "core/game/items.h"
#include "core/game/party.h"
#include "core/game/rest.h"
#include "core/script/value.h"
#include "core/script/variables.h"

namespace ors::core {
namespace {

/// How many runes of a kind may be on a map until new ones stop growing. Every fourth is common,
/// others are rare.
int most_runes(int rune) {
    switch (rune % 4) {
        case 0: return 1;
        case 3: return 3;
        default: return 2;
    }
}

/// The same by the lists of 2.6.4, which are the same in all worlds, and the chance in percent. The
/// last number of each list never worked: 17 and 20, counted from 1. Dt_Main.frm:10071
struct RuneRate {
    int most;
    int percent;
};
RuneRate rate_of(int rune) {
    switch (rune + 1) {
        case 1:
        case 5:
        case 9:
        case 13: return {.most = 1, .percent = 10};
        case 3:
        case 8:
        case 12:
        case 16: return {.most = 3, .percent = 30};
        default: return {.most = 2, .percent = 20};
    }
}

// 2004:Dt_Main.frm:8643
void grow_runes(Game& game) {
    if (game.random.below(10) <= 8) {
        return;
    }
    const auto grows = [&](int rune, int count) {
        if (game.rules.runes_have_rates) {
            const RuneRate rate = rate_of(rune);
            return game.random.below(100) < rate.percent && count < rate.most;
        }
        return game.random.below(10) < most_runes(rune) - count;
    };
    std::vector<int> grown;
    int rune = 0;
    for (int& count : game.map->runes) {
        if (grows(rune, count)) {
            ++count;
            grown.push_back(rune);
        }
        ++rune;
    }
    if (!grown.empty()) {
        game.host.light_runes(std::move(grown));
    }
}

/// For the dead only triggers run that are made for them, there are none in the tomes of 2004.
/// Dt_Main.frm:9986
Task<> fire_every_turn(Game& game, CreaturePtr creature, Event event) {
    if (creature->is_alive()) {
        co_await fire_with_items(game, creature, event);
        co_return;
    }
    for (Cursor cursor(creature->triggers); const TriggerPtr trigger = cursor.next();) {
        if (trigger->is(Trigger::DeadToo) && trigger->event() == event) {
            game.globals.creature_now = creature;
            co_await fire_trigger(game, triggers_of(creature), trigger);
        }
    }
}

// 2004:Dt_Main.frm:8554. In a battle every creature has a turn of its own instead.
Task<> pass_turn_of(Game& game, CreaturePtr creature) {
    if (!game.in_combat()) {
        co_await fire_every_turn(game, creature, Event::PostTurn);
        begin_turn(*creature);
        co_await fire_every_turn(game, creature, Event::PreTurn);
    }
    co_await fire_every_turn(game, creature, Event::PostTurnCycle);
    creature->set(Creature::HadTurn, false);
    age_triggers(creature->triggers);
    for (const ItemPtr& item : creature->items) {
        age_triggers(item->triggers);
    }
}

/// After the highest number a counter begins with one instead of zero, so every minute but the
/// first is a second shorter. 2004:Dt_Main.frm:14244
void count_real_time(Game& game) {
    constexpr int most_ticks = 9999;
    int& ticks = game.globals.ticks;
    ticks = ticks < most_ticks ? ticks + 1 : 0;

    RealTime& time = game.real_time;
    if (time.tenths < 9) {
        ++time.tenths;
        return;
    }
    time.tenths = 0;
    struct Counter {
        int& number;
        int highest;
    };
    for (const Counter& counter : {Counter{time.seconds, 59}, Counter{time.minutes, 59},
                                   Counter{time.hours, 23}, Counter{time.days, 10'000}}) {
        if (counter.number < counter.highest) {
            ++counter.number;
            return;
        }
        counter.number = 1;
    }
}

}  // namespace

void begin_turn(Creature& creature) {
    creature.set(Creature::Frozen, false);
    creature.set(Creature::Afraid, false);
    creature.set_action_points(creature.action_points_max());
    creature.strength_bonus = 0;
    creature.agility_bonus = 0;
    creature.will_bonus = 0;
    creature.set_attack_bonus(0);
    creature.damage_bonus = 0;
    creature.set_defense_bonus(0);
    creature.movement_cost_bonus = 0;
    creature.resistance_bonus.fill(0);
    creature.combat_attitude = 0;
    creature.opportunity_attack = false;
}

void add_ailment(Creature& creature, std::string name, int turns, std::string_view variable,
                 int style) {
    constexpr int up_to_ten = 9;
    const auto loses = script::find_variable("CreatureNow", variable).value();
    Statement loss;
    loss.kind = static_cast<int>(Op::Put);
    loss.b = {loses.context,         loses.number, static_cast<int>(script::Operation::Subtract),
              script::RandomContext, up_to_ten,    loses.context,
              loses.number};

    Trigger& ailment = *creature.triggers.add();
    ailment.name = std::move(name);
    ailment.type = static_cast<int>(Event::PreTurn);
    ailment.style = style;
    ailment.turns = turns;
    ailment.statements.push_back(std::move(loss));
}

void age_triggers(Collection<Trigger>& triggers) {
    for (const TriggerPtr& trigger : triggers.snapshot()) {
        if (trigger->is(Trigger::Timed) && trigger->turns > 0 && !trigger->is(Trigger::Skill) &&
            --trigger->turns < 1) {
            triggers.remove(trigger);
        }
    }
}

Task<> pass_time(Game& game) {
    Tome& tome = game.tome;
    if (game.rules.deeds_are_counted) {
        for (const CreaturePtr& member : tome.creatures) {
            member->record().age += member->is_alive() ? 1 : 0;
        }
    }
    if (game.rules.dead_become_bodies) {
        const bool somebody_has_left = part_with_the_dead(game);
        if (!game.in_combat()) {
            clear_the_dead(game);
        }
        if (somebody_has_left && !game.in_combat()) {
            appoint_leader(game);
            co_await check_party(game);  // without the last hero the original went on
            if (game.state != Game::State::Playing) {
                co_return;
            }
        }
    }
    game.rest.turns_awake = std::max(game.rest.turns_awake - 1, 0);
    advance_clock(tome);
    switch (time_of_day(tome.turn)) {
        case TimeOfDay::Dawn: show_line(game, Message::phrase("time.dawn")); break;
        case TimeOfDay::Dusk: show_line(game, Message::phrase("time.dusk")); break;
        case TimeOfDay::Midnight: show_line(game, Message::phrase("time.midnight")); break;
        case TimeOfDay::Ordinary: break;
    }
    game.globals.time_names = {
        std::format("Day {}", tome.cycle), std::format("of Moon {}", tome.moon),
        std::format("in the Year {}", tome.year), std::format("Turn {}", tome.turn)};
    co_await fire(game, tome, Event::PostTurnCycle);
}

Task<> pass_turn(Game& game) {
    co_await pass_time(game);
    if (game.state != Game::State::Playing) {
        co_return;
    }
    co_await meet_wanderers(game);
    grow_runes(game);
    age_triggers(game.tome.triggers);
    for (Cursor cursor(game.tome.creatures); const CreaturePtr creature = cursor.next();) {
        co_await pass_turn_of(game, creature);
    }
    co_await fire(game, game.encounter, Event::PostTurnCycle);
    age_triggers(game.encounter->triggers);
    const auto here = game.encounter;
    for (Cursor cursor(here->creatures); const CreaturePtr creature = cursor.next();) {
        co_await pass_turn_of(game, creature);
    }
}

Task<> pass_real_time(Game& game) {
    const auto prepare = [&game] {
        game.globals.creature_now = game.active;
        game.globals.item_now = game.active->item_in_hand();
    };
    prepare();
    co_await fire(game, game.tome, Event::OnRealTime);
    prepare();
    co_await fire(game, game.encounter, Event::OnRealTime);
    prepare();
    co_await fire(game, game.active, Event::OnRealTime);
    count_real_time(game);
}

Task<> spend_steps(Game& game, int points) {
    constexpr int points_in_turn = 10;
    game.step_points += points;
    while (game.step_points >= points_in_turn) {
        co_await pass_turn(game);
        game.step_points -= points_in_turn;
    }
}

Task<> finish_action(Game& game) {
    if (game.in_combat()) {
        co_await finish_battle_action(game);
    } else if (game.active->action_points() < 1) {
        co_await spend_steps(game, 1);
    }
}

}  // namespace ors::core
