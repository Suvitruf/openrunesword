#include "core/game/battle_moves.h"

#include <algorithm>
#include <iterator>
#include <utility>
#include <vector>

#include "core/game/items.h"
#include "core/script/interpreter.h"
#include "core/text.h"

namespace ors::core {
namespace {

constexpr int usual_cost = 10;  // of a blow, if the weapon does not have its own

int cost_of(const Item& weapon) {
    return weapon.action_points() == 0 ? usual_cost : weapon.action_points();
}

int squared_distance(const Creature& a, const Creature& b) {
    const int columns = a.column - b.column;
    const int rows = a.row - b.row;
    return columns * columns + rows * rows;
}

/// Whom a move of the active creature means. Strongest and Weakest leave the target as it was, and
/// for Closest and Farthest only the last enemy in the list is compared with the first fighter,
/// who may be a friend.
CreaturePtr choose_goal(Game& game, Motive motive) {
    const Battle& battle = *game.battle;
    if (motive == Motive::Strongest || motive == Motive::Weakest) {
        return game.globals.creature_target;
    }
    if (motive == Motive::Target && battle.target) {
        return battle.target;
    }
    const Creature& me = *game.active;
    std::vector<CreaturePtr> enemies;
    for (const Fighter& fighter : battle.fighters) {
        if (are_enemies(me, *fighter.creature)) {
            enemies.push_back(fighter.creature);
        }
    }
    if (enemies.empty()) {
        return game.globals.creature_target;
    }
    if (motive == Motive::Closest || motive == Motive::Farthest) {
        const CreaturePtr& first = battle.fighters.front().creature;
        const CreaturePtr& last = enemies.back();
        const int difference = squared_distance(me, *last) - squared_distance(me, *first);
        const bool last_fits = motive == Motive::Closest ? difference < 0 : difference > 0;
        return last_fits ? last : first;
    }
    CreaturePtr chosen = enemies.front();
    for (const CreaturePtr& enemy : enemies) {
        if (game.random.below(100) < 50) {
            chosen = enemy;
        }
    }
    return chosen;
}

Point goal_of(const Game& game, Heading heading, Point cell) {
    const Creature& me = *game.active;
    const Creature& target = *game.globals.creature_target;
    switch (heading) {
        case Heading::Toward: return cell_of(target);
        case Heading::Cell: return cell;
        case Heading::Flee:
            return {me.column < 5 ? 0 : Field::columns - 1, me.row < 3 ? 0 : Field::rows - 1};
        case Heading::Away: break;
    }
    return {5 - target.column, 3 - target.row};  // not away at all, and often outside
}

/// The encounter and the things that the active creature wears may forbid it. Tomes of 2004 have no
/// triggers for these events.
Task<bool> ask_about_move(Game& game, Event event) {
    const CreaturePtr me = game.active;
    game.globals.creature_now = me;
    game.globals.item_now = me->item_in_hand();
    bool agreed = co_await fire(game, game.encounter, event);
    for (Cursor cursor(me->items); const ItemPtr item = cursor.next();) {
        if (item->is_ready()) {
            game.globals.creature_now = me;
            game.globals.item_now = item;
            agreed = co_await fire(game, item, event) && agreed;
        }
    }
    co_return agreed;
}

/// The same for one step. The creature itself has no say in it.
Task<bool> ask_about_step(Game& game, Event event) {
    game.globals.creature_now = game.active;
    game.globals.item_now = game.active->item_in_hand();
    co_await fire(game, game.active, event);
    co_return co_await ask_about_move(game, event);
}

/// Whether the creature may strike an enemy who has made a step.
bool watches(const Game& game, const Creature& creature, const Creature& walker) {
    if (!creature.can_act() || !creature.opportunity_attack || !are_enemies(creature, walker)) {
        return false;
    }
    if (creature.combat_attitude != attitude::guards) {
        return combat_range(walker, creature) <= 1;
    }
    // A guard stays where it is. The original measured from the walker, which is sometimes a cell
    // less, and sent the guard to an enemy whom it could not reach. Dt_Main.frm:4370
    const ItemPtr weapon = creature.item_in_hand();
    const int distance = combat_range(creature, walker);
    return distance >= weapon->min_range(game.rules) && distance <= weapon->max_range(game.rules) &&
           (game.options.overswing || creature.action_points() >= cost_of(*weapon));
}

/// A guard goes on as long as there are points for its blows, but a bow shoots only once. In the
/// original a blow cost twice as much, so most heroes had no points for any. Whoever had used them
/// up, and every archer, had none in the next turn either. Dt_Main.frm:5186
bool goes_on_watching(const Creature& creature) {
    const ItemPtr weapon = creature.item_in_hand();
    return creature.combat_attitude == attitude::guards && !weapon->is_shooter() &&
           creature.action_points() >= cost_of(*weapon);
}

/// Who defends itself strikes an enemy once, as soon as it comes close. A guard strikes everybody
/// whom the weapon reaches. The original named the wrong creature. Its archers could shoot at the
/// one to whom the enemy went, and if the enemy fell, the winner went on with its turn and struck
/// the dead body.
Task<> let_defenders_strike(Game& game) {
    const auto battle = game.battle;
    const CreaturePtr walker = game.active;
    for (std::size_t i = 0; i < battle->fighters.size(); ++i) {
        const CreaturePtr defender = battle->fighters[i].creature;
        if (!watches(game, *defender, *walker)) {
            continue;
        }
        const bool is_guard = defender->combat_attitude == attitude::guards;
        report(game, Message::phrase(is_guard ? "battle.guards" : "battle.defends",
                                     {{"name", defender->name}}));
        defender->opportunity_attack = goes_on_watching(*defender);
        const CreaturePtr walker_target = std::exchange(game.globals.creature_target, walker);
        const CreaturePtr battle_target = std::exchange(battle->target, walker);
        game.active = defender;
        co_await attack_with_weapon(game, defender->item_in_hand()->name);
        if (game.battle != battle) {
            co_return;
        }
        game.active = walker;
        game.globals.creature_target = walker_target;
        battle->target = battle_target;
        if (!walker->is_alive()) {
            co_return;
        }
    }
}

/// A creature that goes to an enemy or away from it has come to where its weapon reaches it. The
/// original measured along a straight line here. In the original this stopped players on their way
/// to a cell and even in flight, if the last target was somewhere there. Dt_Main.frm:5230
bool has_come_in_range(const Game& game, Heading heading) {
    if (!game.rules.walk_ends_in_range ||
        (heading != Heading::Toward && heading != Heading::Away)) {
        return false;
    }
    const ItemPtr weapon = game.active->item_in_hand();
    const int nearest = weapon->min_range(game.rules);
    const int farthest = weapon->max_range(game.rules);
    const int distance = squared_distance(*game.active, *game.globals.creature_target);
    return distance >= nearest * nearest && distance <= farthest * farthest;
}

// 2004:Dt_Main.frm:9327
Task<> show_shot(Game& game, const Item& weapon) {
    if (game.battle && weapon.is_shooter() && weapon.max_range(game.rules) > 1 &&
        weapon.shoot_type() < 2) {
        co_await game.host.play_sound("arrow.wav", false);
        co_await game.host.play_effect(
            {.picture = "arrow.bmp", .from = game.active, .to = game.globals.creature_target});
    }
}

/// The active creature throws its weapon away and says why.
Task<> throw_away_weapon(Game& game, const char* reason) {
    const CreaturePtr me = game.active;
    const ItemPtr weapon = me->item_in_hand();
    report(game, Message::phrase(reason, {{"name", me->name}, {"weapon", weapon->name}}));
    co_await drop_item(game, me, weapon);
}

/// Looks for an enemy whom the weapon in the hand reaches, and goes where it does. A sword is good
/// for the nearest one. False if there is nobody or the turn is over. Dt_Main.frm:4175
Task<bool> find_victim(Game& game) {
    const auto battle = game.battle;
    const CreaturePtr me = game.active;
    const ItemPtr weapon = me->item_in_hand();
    const int nearest = weapon->min_range(game.rules);
    if (nearest == 1) {
        choose_target(game, me, Motive::Closest);
        co_return battle->target != nullptr;
    }

    const int farthest = weapon->max_range(game.rules);
    CreaturePtr first;
    battle->target = nullptr;
    for (const Fighter& fighter : battle->fighters) {
        const CreaturePtr& enemy = fighter.creature;
        if (!enemy->is_alive() || !are_enemies(*me, *enemy)) {
            continue;
        }
        first = first ? first : enemy;
        const int distance = combat_range(*enemy, *me);
        if (distance >= nearest && distance <= farthest) {
            battle->target = enemy;  // the last one of them
        }
    }
    if (!first) {
        co_return false;
    }
    game.globals.creature_target = battle->target ? battle->target : first;
    if (battle->target) {
        co_return true;
    }
    const Point before = cell_of(*me);
    const bool is_too_far = combat_range(*first, *me) > farthest;
    co_await move_active(game, is_too_far ? Heading::Toward : Heading::Away);
    if (keeps_turn(game, battle, me) && cell_of(*me) == before) {
        co_await throw_away_weapon(game, "battle.no_room");
        if (keeps_turn(game, battle, me)) {
            choose_target(game, me, Motive::Closest);
        }
    }
    co_return keeps_turn(game, battle, me);
}

}  // namespace

bool are_enemies(const Creature& a, const Creature& b) {
    return a.is(Creature::Friendly) != b.is(Creature::Friendly);
}

bool keeps_turn(const Game& game, const std::shared_ptr<Battle>& battle,
                const CreaturePtr& creature) {
    return game.battle == battle && game.state == Game::State::Playing && game.active == creature &&
           creature->is_alive() && battle->find(creature) != nullptr;
}

Field field_around(const Game& game, const CreaturePtr& creature) {
    Field field = Field::of(*game.encounter);
    for (const Fighter& fighter : game.battle->fighters) {
        const Point cell = cell_of(*fighter.creature);
        if (fighter.creature != creature && fighter.creature->is_alive() && Field::contains(cell)) {
            field.set(cell, Field::Taken);
        }
    }
    return field;
}

int possible_steps(const Creature& creature, const Ruleset& rules) {
    const int cost = creature.movement_cost(rules);
    return (creature.action_points() + cost - 1) / cost;
}

Task<> move_active(Game& game, Heading heading, std::optional<Motive> motive, Point cell) {
    const auto battle = game.battle;
    const CreaturePtr me = game.active;
    if (motive) {
        game.globals.creature_target = choose_goal(game, *motive);
    }
    const bool allowed = co_await ask_about_move(game, Event::PreCombatMove);
    if (!allowed || !keeps_turn(game, battle, me)) {
        co_return;
    }

    if (std::string sound = me->take_sound(Creature::Sound::Move); !sound.empty()) {
        co_await game.host.play_sound(std::move(sound), false);
    }
    const auto way = find_way(field_around(game, me), cell_of(*me), goal_of(game, heading, cell));
    if (!way.empty()) {
        co_await game.host.play_sound("step" + std::to_string(game.random.die(4)), false);
    }
    int steps = 0;
    for (const Point next : way) {
        const bool step_allowed = co_await ask_about_step(game, Event::PreCombatStep);
        if (!keeps_turn(game, battle, me)) {
            co_return;
        }
        if (!step_allowed || me->action_points() < 1) {
            continue;
        }
        // The odd rows lie half a cell to the right.
        const int shift = (next.x - me->column) * 2 + next.y % 2 - me->row % 2;
        me->facing = shift > 0 ? 1 : 0;
        me->column = next.x;
        me->row = next.y;
        co_await game.host.show_moment(Moment::Step);
        co_await let_defenders_strike(game);
        if (!keeps_turn(game, battle, me)) {
            co_return;
        }
        co_await ask_about_step(game, Event::PostCombatStep);
        if (!keeps_turn(game, battle, me)) {
            co_return;
        }
        ++steps;
        if (me->action_points() - me->movement_cost(game.rules) * steps < 1 ||
            has_come_in_range(game, heading)) {
            break;
        }
    }
    me->set_action_points(me->action_points() - me->movement_cost(game.rules) * steps);
    co_await ask_about_move(game, Event::PostCombatMove);
}

CreaturePtr choose_target(Game& game, CreaturePtr creature, Motive motive) {
    Battle& battle = *game.battle;
    CreaturePtr chosen;
    const auto replaces = [&](const CreaturePtr& candidate) {
        if (!chosen) {
            return true;
        }
        switch (motive) {
            case Motive::Closest:
                return combat_range(*candidate, *creature) < combat_range(*chosen, *creature);
            case Motive::Farthest:
                return combat_range(*candidate, *creature) > combat_range(*chosen, *creature);
            case Motive::Strongest: return candidate->hp > chosen->hp;
            case Motive::Weakest: return candidate->hp < chosen->hp;
            // The original took a number for "none", and the first fighter had this number too.
            case Motive::Random: return chosen == battle.fighters.front().creature;
            case Motive::Target: break;
        }
        return false;
    };
    for (const Fighter& fighter : battle.fighters) {
        const CreaturePtr& candidate = fighter.creature;
        if (motive == Motive::Target || !candidate->is_alive() ||
            !are_enemies(*creature, *candidate)) {
            continue;
        }
        if (replaces(candidate)) {
            chosen = candidate;
        } else if (motive == Motive::Random && game.random.below(100) < 25) {
            chosen = candidate;
            break;
        }
    }
    battle.target = chosen;
    game.globals.creature_target = chosen ? chosen : creature;
    return game.globals.creature_target;
}

Task<> attack_with_body(Game& game, Message name, DamageRoll damage) {
    const auto battle = game.battle;
    const CreaturePtr me = game.active;
    if (battle && combat_range(*me, *game.globals.creature_target) > 1) {
        co_await move_active(game, Heading::Toward, Motive::Target);
        if (!keeps_turn(game, battle, me) || combat_range(*me, *game.globals.creature_target) > 1) {
            co_return;
        }
    }
    const int lack = std::min(me->action_points() - usual_cost, 0);
    if (lack < 0 && !game.options.overswing) {
        co_return;
    }
    report(game, name.empty() ? Message::phrase("battle.claws") : std::move(name));
    if (co_await roll_attack(game, 0, lack)) {
        co_await roll_damage(game, std::move(damage));
    } else {
        report(game, Message::phrase("battle.miss"));
    }
    // The points are taken by whoever has called this, and only if there was no way to go.
}

bool lacks_ammo(const Creature& creature) {
    const ItemPtr weapon = creature.item_in_hand();
    return weapon->is_shooter() && creature.ammo() == weapon;
}

Task<bool> strike(Game& game, bool by_player) {
    const auto battle = game.battle;
    const CreaturePtr me = game.active;
    Globals& globals = game.globals;
    if (battle) {
        const ItemPtr weapon = me->item_in_hand();
        const int distance = combat_range(*me, *globals.creature_target);
        if (distance > weapon->max_range(game.rules)) {
            co_await move_active(game, Heading::Toward, Motive::Target);
        } else if (distance < weapon->min_range(game.rules)) {
            co_await move_active(game, Heading::Away, Motive::Target);
        }
        if (!keeps_turn(game, battle, me)) {
            co_return false;
        }
    }

    const ItemPtr weapon = me->item_in_hand();
    const int cost = cost_of(*weapon);
    const int lack = std::min(me->action_points() - cost, 0);
    if (lack < 0 && !game.options.overswing) {
        if (by_player) {
            report(game, Message::phrase("battle.needs_points",
                                         {{"weapon", weapon->name}, {"points", cost}}));
        }
        co_return false;
    }
    if (battle) {
        const int distance = combat_range(*me, *globals.creature_target);
        if (distance > weapon->max_range(game.rules) || distance < weapon->min_range(game.rules) ||
            (by_player && !are_enemies(*me, *globals.creature_target))) {
            co_return false;
        }
    }

    me->set_action_points(me->action_points() - cost);
    globals.item_now = weapon;
    report(game, Message::phrase("battle.attack", {{"weapon", weapon->name}}));
    co_await show_shot(game, *weapon);
    const ItemPtr ammo = me->ammo();  // the weapon itself if it needs none
    if (co_await roll_attack(game, ammo->damage_type(), weapon->attack_bonus + lack)) {
        // The bonus of a weapon without ammunition counts twice. In 2.6.4 only monsters
        // have this advantage, but there the bonus of a player's arrows was taken away.
        const bool counts_ammo = !by_player || !game.rules.ammo_bonus_needs_ammo || ammo->is_ammo();
        co_await roll_damage(
            game, {.dice = Dice::from_code(ammo->damage - 1),
                   .style = ammo->damage_type(),
                   .check_armor = true,
                   .bonus = weapon->damage_bonus + (counts_ammo ? ammo->damage_bonus : 0)});
    } else {
        report(game, Message::phrase("battle.miss"));
    }
    me->use_ammo();
    co_return true;
}

Task<> attack_with_weapon(Game& game, std::string name) {
    const CreaturePtr me = game.active;
    bool armed = me->item_in_hand()->name != "Hand";
    if (!armed && !name.empty()) {
        for (Cursor cursor(me->items); const ItemPtr item = cursor.next();) {
            if (contains_ignoring_case(item->title(), name) &&
                co_await ready_item(game, me, item)) {
                armed = true;
                break;
            }
        }
    }
    if (!armed) {
        for (Cursor cursor(me->items); const ItemPtr item = cursor.next();) {
            if (item->damage > 0 && !item->is_ammo() &&
                co_await unready_item(game, me, me->item_in_hand()) &&
                co_await ready_item(game, me, item)) {
                armed = true;
                break;
            }
        }
    }
    if ((armed && !lacks_ammo(*me)) || game.random.below(10) < 5) {
        co_await strike(game, /*by_player=*/false);
    } else if (game.battle) {
        if (game.rules.monsters_mind_range) {
            report(game, Message::phrase("battle.stays_away", {{"name", me->name}}));
        }
        co_await move_active(game, Heading::Flee, Motive::Random);
    }
}

Task<> act_as_monster(Game& game) {
    const auto battle = game.battle;
    const CreaturePtr me = game.active;
    while (me->action_points() > 0 && keeps_turn(game, battle, me)) {
        if (game.rules.monsters_mind_range) {
            if (!co_await find_victim(game)) {
                co_return;
            }
        } else {
            choose_target(game, me, Motive::Closest);
            if (!battle->target) {
                co_return;
            }
        }
        const int points = me->action_points();
        std::vector<TriggerPtr> attacks;
        std::copy_if(me->triggers.begin(), me->triggers.end(), std::back_inserter(attacks),
                     [](const TriggerPtr& t) { return t->event() == Event::OnAttack; });
        const bool can_attack = !attacks.empty() || !me->is(Creature::Inanimate);
        if (game.rules.monsters_mind_range && can_attack && lacks_ammo(*me)) {
            co_await throw_away_weapon(game, "battle.out_of_ammo");
            if (!keeps_turn(game, battle, me)) {
                co_return;
            }
        }
        if (!attacks.empty()) {
            game.globals.creature_now = me;
            game.globals.item_now = me->item_in_hand();
            co_await fire_trigger(game, triggers_of(me), game.random.one_of(attacks));
        } else if (!me->is(Creature::Inanimate)) {
            co_await attack_with_weapon(game);
        }
        if (!keeps_turn(game, battle, me)) {
            co_return;
        }
        if (me->action_points() == points) {
            me->set_action_points(points - usual_cost);
        }
        co_await fire_with_items(game, me, Event::PostAttack);
    }
}

}  // namespace ors::core
