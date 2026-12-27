#include "core/game/battle.h"

#include <algorithm>
#include <string>
#include <utility>
#include <vector>

#include "core/game/battle_moves.h"
#include "core/game/battlefield.h"
#include "core/game/bodies.h"
#include "core/game/dialog.h"
#include "core/game/experience.h"
#include "core/game/items.h"
#include "core/game/party.h"
#include "core/game/rest.h"
#include "core/game/search.h"
#include "core/game/sorcery.h"
#include "core/game/travel.h"
#include "core/game/turn.h"
#include "core/script/interpreter.h"
#include "core/text.h"
#include "core/vb.h"

namespace ors::core {
namespace {

bool is_player(const Creature& creature) { return !creature.is(Creature::DmControlled); }

bool can_have_turn(const Creature& creature) {
    return creature.is_alive() && !creature.is(Creature::Inanimate);
}

/// Those who have run to the edge of the field are gone.
bool has_escaped(const Creature& creature) {
    return creature.is(Creature::Afraid) &&
           (creature.column < 1 || creature.column > Field::columns - 2);
}

bool enemies_are_dead(const Battle& battle, const Creature& creature) {
    return std::none_of(battle.fighters.begin(), battle.fighters.end(), [&](const Fighter& f) {
        return are_enemies(creature, *f.creature) && can_have_turn(*f.creature);
    });
}

/// The picture of the floor where the party stands. 2004:Dt_Main.frm:4136
std::string choose_wallpaper(Game& game) {
    const std::string_view own = game.encounter->picture();
    if (!own.empty()) {
        return std::string(own);
    }
    if (const auto here = wallpaper_of_tiles(*game.map, game.position()); !here.empty()) {
        return std::string(here);
    }
    if (const auto& sets = game.map->tile_sets; !sets.empty()) {
        return game.random.one_of(sets)->picture;
    }
    return "forest1.bmp";
}

/// Where the two sides stand if the author has not decided it: the party is on the left, in front
/// or behind. The original mixed up columns and rows in the last two cases.
void draw_sides(Game& game, Field& field) {
    const int layout = game.random.below(3);
    for (const Point cell : field.cells(Field::Free)) {
        const int line = layout == 0 ? cell.x - 5 : cell.y - 3;
        if (line != 0) {
            field.set(cell, (line < 0) == (layout < 2) ? Field::ForParty : Field::ForEnemies);
        }
    }
}

/// The original took the column of one cell and the row of another. False if the field is
/// full.
bool place(Game& game, const Field& field, Creature& creature, Field::Ground ground) {
    std::vector<Point> cells = field.cells(ground);
    if (cells.empty()) {
        cells = field.cells(Field::Free);
    }
    if (cells.empty()) {
        return false;
    }
    const Point cell = game.random.one_of(cells);
    creature.column = cell.x;
    creature.row = cell.y;
    creature.initiative = game.random.die(6);
    return true;
}

/// Everybody who takes part in the battle, the party first. Newcomers get a cell and an initiative.
/// 2004:Dt_Main.frm:4654
std::vector<CreaturePtr> call_fighters(Game& game) {
    Field field = Field::of(*game.encounter);
    if (field.cells(Field::ForParty).empty() && field.cells(Field::ForEnemies).empty()) {
        draw_sides(game, field);
    }
    for (const auto* creatures : {&game.tome.creatures, &game.encounter->creatures}) {
        for (const CreaturePtr& creature : *creatures) {
            if (creature->initiative > 0 && Field::contains(cell_of(*creature))) {
                field.set(cell_of(*creature), Field::Taken);
            }
        }
    }

    std::vector<CreaturePtr> called;
    const auto call = [&](const CreaturePtr& creature, Field::Ground ground) {
        constexpr std::size_t most_fighters = 49;
        const bool has_place = creature->initiative > 0 || place(game, field, *creature, ground);
        if (has_place && called.size() < most_fighters) {
            creature->set(Creature::Friendly, ground == Field::ForParty);
            field.set(cell_of(*creature), Field::Taken);
            called.push_back(creature);
        }
    };
    const auto takes_part = [](const Creature& creature) {
        return !has_escaped(creature) && (creature.is_alive() || !creature.is(Creature::Inanimate));
    };
    for (const CreaturePtr& creature : game.tome.creatures) {
        if (takes_part(*creature)) {
            call(creature, Field::ForParty);
        }
    }
    for (const CreaturePtr& creature : game.encounter->creatures.snapshot()) {
        if (takes_part(*creature)) {
            call(creature, Field::ForEnemies);
        } else if (creature->is(Creature::Afraid)) {
            game.encounter->creatures.remove(creature);
        }
    }
    return called;
}

void begin_round(Game& game, Battle& battle) {
    std::vector<Fighter> before = std::exchange(battle.fighters, {});
    std::vector<Fighter>& fighters = battle.fighters;
    for (const CreaturePtr& creature : call_fighters(game)) {
        const auto old = std::find_if(before.begin(), before.end(),
                                      [&](const Fighter& f) { return f.creature == creature; });
        fighters.push_back(old == before.end() ? Fighter{.creature = creature} : std::move(*old));
    }
    // Not a stable sort: this way of sorting decides who is the first of equal ones.
    for (std::size_t i = 0; i < fighters.size(); ++i) {
        for (std::size_t j = i + 1; j < fighters.size(); ++j) {
            if (fighters[i].creature->initiative < fighters[j].creature->initiative) {
                std::swap(fighters[i], fighters[j]);
            }
        }
    }
    battle.turn = 0;
    battle.target = nullptr;
}

const CreaturePtr& whose_turn(const Battle& battle) {
    return battle.fighters[static_cast<std::size_t>(battle.turn)].creature;
}

/// Looks for the next one who can have a turn. After the last one a new round begins. False if
/// there is nobody.
Task<bool> pass_on(Game& game) {
    const auto battle = game.battle;
    const auto last = [&] { return static_cast<int>(battle->fighters.size()) - 1; };
    for (int count = 0; count <= last(); ++count) {
        ++battle->turn;
        if (battle->turn > last()) {
            co_await pass_turn(game);
            if (game.battle != battle) {
                co_return true;
            }
            begin_round(game, *battle);
        }
        if (!battle->fighters.empty() && can_have_turn(*whose_turn(*battle))) {
            co_return true;
        }
    }
    co_return false;
}

void forget_runes(const Collection<Creature>& creatures) {
    for (const CreaturePtr& creature : creatures) {
        creature->runes.fill(0);
        creature->rune_top = 0;
        creature->rune_limit = 0;
    }
}

Task<> share_experience(Game& game) {
    int points = 0;
    for (const CreaturePtr& creature : game.encounter->creatures) {
        if (!creature->is_alive()) {
            points += std::exchange(creature->experience, 0);
        }
    }
    if (points > 0) {
        co_await award_party(game, points, /*for_battle=*/true);
    } else {
        co_await tell(game, Message::phrase("battle.no_experience"));
    }
}

Task<> tell_about_things(Game& game) {
    const auto& things = game.encounter->items;
    if (things.empty()) {
        co_return;
    }
    Dialog dialog;
    dialog.text = things.size() == 1
                      ? Message::phrase("battle.thing", {{"item", things[0]->title()}})
                      : Message::phrase("battle.things");
    dialog.buttons = {Button::Search};
    co_await game.host.show(std::move(dialog));
}

/// 2004:Dt_Main.frm:5254
Task<> end_battle(Game& game, bool won) {
    const auto battle = game.battle;
    const auto here = game.encounter;
    const auto is_free = [&] { return !game.in_combat() && game.state == Game::State::Playing; };
    if (won && !here->creatures.empty()) {
        co_await fire(game, game.tome, Event::PostCombat);
        co_await fire(game, here, Event::PostCombat);
        if (game.battle != battle) {
            co_return;
        }
        co_await share_experience(game);
        if (game.rules.dead_become_bodies) {
            clear_the_dead(game);
        }
        co_await tell_about_things(game);
    }

    game.battle = nullptr;
    co_await game.host.show_moment(Moment::BattleEnds);
    appoint_leader(game);
    forget_runes(game.tome.creatures);
    forget_runes(here->creatures);
    co_await pass_turn(game);
    if (!game.in_combat()) {
        let_wanderers_go(game);
    }
    if (is_free()) {
        co_await check_party(game);
    }
    if (is_free() && won && game.encounter == here && !here->items.empty()) {
        co_await search_here(game);
    }
    if (is_free()) {
        co_await finish_arrival(game);
    }
    if (is_free()) {
        co_await wake_up(game);
    }
}

/// The creature cannot act and tells why. Fear makes it run.
Task<> miss_turn(Game& game) {
    const auto battle = game.battle;
    const CreaturePtr me = game.active;
    struct Reason {
        Creature::Status status;
        const char* phrase;
    };
    for (const Reason& reason : {Reason{Creature::Frozen, "battle.frozen"},
                                 Reason{Creature::Unconscious, "battle.unconscious"},
                                 Reason{Creature::Afraid, "battle.afraid"}}) {
        if (me->is(reason.status)) {
            report(game, Message::phrase(reason.phrase, {{"name", me->name}}));
            co_await game.host.show_moment(Moment::CannotAct);
        }
    }
    if (me->is(Creature::Afraid) && keeps_turn(game, battle, me)) {
        co_await move_active(game, Heading::Flee);
    }
}

/// Whether there is still somebody to strike in this turn. 2004:Dt_Main.frm:14215
bool can_reach_somebody(const Game& game) {
    const CreaturePtr& me = game.active;
    const int reach = me->item_in_hand()->max_range(game.rules);
    const auto steps = static_cast<std::size_t>(possible_steps(*me, game.rules));
    const Field field = field_around(game, me);
    const auto& fighters = game.battle->fighters;
    return std::any_of(fighters.begin(), fighters.end(), [&](const Fighter& fighter) {
        const Creature& enemy = *fighter.creature;
        // The original counted the dead too, and the turn did not end near them.
        if (!are_enemies(*me, enemy) || !enemy.is_alive()) {
            return false;
        }
        if (combat_range(*me, enemy) <= reach) {
            return true;
        }
        const auto way = find_way(field, cell_of(*me), cell_of(enemy));
        return steps > 0 && !way.empty() &&
               combat_range(cell_of(enemy), way[std::min(steps, way.size()) - 1]) <= reach;
    });
}

/// Everything about the previous turn is forgotten.
Task<> begin_turn_of(Game& game, CreaturePtr creature) {
    Battle& battle = *game.battle;
    game.active = creature;
    battle.target = nullptr;
    battle.opponent = nullptr;
    battle.dice = {};
    if (Fighter* const fighter = battle.find(creature)) {
        fighter->lines.clear();
    }
    Globals& globals = game.globals;
    globals.attack_roll = 0;
    globals.armor_roll = 0;
    globals.damage_roll = 0;
    globals.hit_location.clear();
    co_await game.host.show_moment(Moment::TurnBegins);

    if (creature->combat_attitude == attitude::has_waited) {
        creature->combat_attitude = 0;
    } else {
        begin_turn(*creature);
        co_await fire_with_items(game, creature, Event::PreTurn);
    }
}

}  // namespace

void gather_fighters(Game& game) {
    Battle& battle = *game.battle;
    std::vector<Fighter>& fighters = battle.fighters;
    const std::vector<CreaturePtr> called = call_fighters(game);
    for (int i = static_cast<int>(fighters.size()) - 1; i >= 0; --i) {
        const auto fighter = fighters.begin() + i;
        if (std::find(called.begin(), called.end(), fighter->creature) == called.end()) {
            fighters.erase(fighter);
            battle.turn -= i <= battle.turn ? 1 : 0;
        }
    }
    for (const CreaturePtr& creature : called) {
        if (battle.find(creature) == nullptr) {
            const auto next = std::find_if(fighters.begin(), fighters.end(), [&](const Fighter& f) {
                return f.creature->initiative < creature->initiative;
            });
            battle.turn += next - fighters.begin() <= battle.turn ? 1 : 0;
            fighters.insert(next, Fighter{.creature = creature});
        }
    }
    battle.target = nullptr;
}

Task<> start_battle(Game& game) {
    if (game.state != Game::State::Playing) {
        co_return;  // a script goes on although the last hero has died
    }
    stop_walking(game);
    const auto& creatures = game.encounter->creatures;
    const bool somebody =
        std::any_of(creatures.begin(), creatures.end(),
                    [](const CreaturePtr& creature) { return creature->is_alive(); });
    if (!game.encounter->is(Encounter::CanFight) || !somebody) {
        co_await tell(game, Message::phrase("battle.no_reason"));
        co_return;
    }
    for (const CreaturePtr& creature : game.tome.creatures) {
        creature->initiative = 0;
    }
    for (const CreaturePtr& creature : creatures) {
        creature->initiative = 0;
    }
    const auto battle = std::make_shared<Battle>();
    battle->wallpaper = choose_wallpaper(game);
    begin_round(game, *battle);
    if (battle->fighters.empty()) {
        co_await tell(game, Message::phrase("battle.nobody"));
        co_return;
    }
    game.host.show_map();
    co_await fire(game, game.tome, Event::PreCombat);
    co_await fire(game, game.encounter, Event::PreCombat);

    if (game.rules.deeds_are_counted) {
        for (const CreaturePtr& creature : game.tome.creatures) {
            ++creature->record().battles;  // the original forgot to do it
        }
    }
    game.battle = battle;
    game.active = std::make_shared<Creature>();  // nobody has had a turn yet
    battle->turn = static_cast<int>(battle->fighters.size());
    co_await next_turn(game);
}

Task<> next_turn(Game& game) {
    const auto battle = game.battle;
    const auto goes_on = [&] {
        return game.battle == battle && game.state == Game::State::Playing;
    };
    while (goes_on()) {
        bool found = true;
        if (game.active->combat_attitude == attitude::waits) {
            // The next one is already in its place. The original gave it a turn even if it was
            // dead.
            game.active->combat_attitude = attitude::has_waited;
            if (!can_have_turn(*whose_turn(*battle))) {
                found = co_await pass_on(game);
            }
        } else {
            co_await fire_with_items(game, game.active, Event::PostTurn);
            if (goes_on()) {
                found = co_await pass_on(game);
            }
        }
        if (!goes_on()) {
            co_return;
        }
        if (!found) {
            co_await end_battle(game, false);
            co_return;
        }

        co_await game.host.show_moment(Moment::TurnEnds);
        const CreaturePtr me = whose_turn(*battle);
        co_await begin_turn_of(game, me);
        if (!goes_on()) {
            co_return;
        }
        const auto& fighters = battle->fighters;
        if (std::none_of(fighters.begin(), fighters.end(),
                         [](const Fighter& f) { return is_player(*f.creature); })) {
            co_await end_battle(game, false);
            co_return;
        }
        if (battle->find(me) == nullptr) {
            continue;  // a script has taken it away, in the original it could still act
        }
        if (!me->can_act()) {
            co_await miss_turn(game);
            continue;
        }
        if (enemies_are_dead(*battle, *me)) {
            const auto& creatures = game.encounter->creatures;
            const bool won =
                std::none_of(creatures.begin(), creatures.end(), [&](const CreaturePtr& creature) {
                    // In 2004 things that are not alive did not let the party win.
                    const bool can_fight =
                        !game.rules.only_the_living_fight || !creature->is(Creature::Inanimate);
                    return creature->is_alive() && can_fight;
                });
            co_await end_battle(game, won);
            co_return;
        }
        co_await go_on_casting(game, me);
        if (!keeps_turn(game, battle, me)) {
            continue;
        }
        if (!is_player(*me)) {
            co_await act_as_monster(game);
        } else if (!enemies_are_dead(*battle, *me)) {
            co_return;
        }
    }
}

Task<> attack(Game& game, CreaturePtr target) {
    const auto battle = game.battle;
    const CreaturePtr me = game.active;
    battle->target = target;
    game.globals.creature_target = target;
    if (lacks_ammo(*me)) {
        report(game, Message::phrase("battle.no_ammo", {{"weapon", me->item_in_hand()->name}}));
        co_return;
    }
    if (co_await strike(game, /*by_player=*/true) && keeps_turn(game, battle, me)) {
        co_await fire_with_items(game, me, Event::PostAttack);
    }
    co_await finish_battle_action(game);
}

Task<> go_over_field(Game& game, Point cell) {
    game.battle->target = nullptr;
    co_await move_active(game, Heading::Cell, {}, cell);
    co_await finish_battle_action(game);
}

Task<> finish_battle_action(Game& game) {
    const auto battle = game.battle;
    if (!battle || game.state != Game::State::Playing) {
        co_return;
    }
    const CreaturePtr me = game.active;
    if (!keeps_turn(game, battle, me) || me->action_points() < 1 ||
        enemies_are_dead(*battle, *me) ||
        (game.options.auto_end_turn && !can_reach_somebody(game))) {
        co_await next_turn(game);
    }
}

Task<> defend(Game& game) {
    Creature& me = *game.active;
    me.combat_attitude = attitude::defends;
    // The original forgot all other bonuses, for example those of skills.
    me.set_defense_bonus(me.own_defense_bonus + me.action_points() / 5);
    me.set_action_points(0);
    me.opportunity_attack = true;
    co_await next_turn(game);
}

Task<> guard(Game& game) {
    if (game.rules.party_can_guard) {
        game.active->combat_attitude = attitude::guards;
        game.active->opportunity_attack = true;
        co_await next_turn(game);
    }
}

Task<> wait_in_battle(Game& game) {
    auto& fighters = game.battle->fighters;
    const auto me = std::find_if(fighters.begin(), fighters.end(),
                                 [&](const Fighter& f) { return f.creature == game.active; });
    if (me != fighters.end()) {
        std::rotate(me, me + 1, fighters.end());
        game.active->combat_attitude = attitude::waits;
        co_await next_turn(game);
    }
}

Task<> run_away(Game& game) {
    const auto battle = game.battle;
    const CreaturePtr me = game.active;
    me->set(Creature::Afraid, true);
    co_await move_active(game, Heading::Flee);
    if (game.battle != battle || game.state != Game::State::Playing) {
        co_return;
    }
    go_to_cell(game, game.walk.retreat);
    me->set_action_points(0);
    co_await next_turn(game);
}

}  // namespace ors::core
