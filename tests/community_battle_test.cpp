// What is different in battles of tomes of 2.6.x: weapons decide where monsters go, and the party
// can guard.
#include <doctest/doctest.h>

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <set>
#include <string>
#include <utility>
#include <vector>

#include "arena.h"
#include "core/game/battle.h"
#include "core/game/battle_moves.h"
#include "core/game/battlefield.h"
#include "core/game/combat.h"
#include "core/ruleset.h"
#include "core/vb.h"

using namespace ors::core;
using namespace ors::tests;

namespace {

// Ranges of weapons, "far" is a macro of Windows.
constexpr int medium = 1;      // from 2 to 4 cells
constexpr int long_range = 2;  // 4 cells and more

/// A battle has begun, and everybody has enough points for the whole field.
struct NewArena : Arena {
    explicit NewArena(Ruleset rules = community_rules()) {
        game.rules = std::move(rules);
        start();
        spread();
        for (const CreaturePtr& creature : everybody()) {
            creature->agility = 30;  // a step costs one point
            creature->level = 50;
        }
    }
    void let_monster_act(const CreaturePtr& monster, int points) {
        game.active = monster;
        monster->set_action_points(points);
        game.battle->find(monster)->lines.clear();
        host.clear();
        run(act_as_monster(game));
    }
    /// The goblin goes past somebody, from one side of the field to the other.
    void pass_by(int row) {
        game.active = goblin;
        goblin->set_action_points(1000);
        put(goblin, 13, row);
        game.battle->find(goblin)->lines.clear();
        host.clear();
        run(go_over_field(game, {0, row}));
        CHECK(cell_of(*goblin) == Point{0, row});
    }
    int count(const CreaturePtr& creature, const std::string& line) const {
        const Names all = lines(creature);
        return static_cast<int>(std::count(all.begin(), all.end(), line));
    }
    int count_blows() const {
        return static_cast<int>(
            std::count(host.moments.begin(), host.moments.end(), Moment::AttackDie));
    }
    Names things_here() const {
        Names names;
        for (const ItemPtr& item : game.encounter->items) {
            names.push_back(item->name);
        }
        return names;
    }
};

ItemPtr give_arrows(const CreaturePtr& creature, int count) {
    const auto arrows = creature->items.add();
    arrows->name = "Arrow";
    arrows->family = static_cast<int>(ItemFamily::Ammo);
    arrows->set_count(count);
    arrows->damage = 1;
    return arrows;
}

}  // namespace

TEST_CASE("a monster chooses somebody whom its weapon reaches") {
    // Borak stands beside the goblin, too near for a spear, and Nira is three cells away.
    const auto who_is_struck = [](Ruleset rules) {
        NewArena arena(std::move(rules));
        arm(arena.goblin, ItemFamily::Weapon, medium);
        Arena::put(arena.goblin, 7, 6);
        Arena::put(arena.borak, 8, 6);
        Arena::put(arena.nira, 4, 6);
        arena.let_monster_act(arena.goblin, 10);
        CHECK(arena.count(arena.goblin, "battle.attack") == 1);
        CHECK(cell_of(*arena.goblin) == Point{7, 6});
        return arena.game.globals.creature_target->name;
    };
    CHECK(who_is_struck(community_rules()) == "Nira");
    CHECK(who_is_struck({}) == "Borak");
}

TEST_CASE("a monster comes as near as its weapon needs, and goes away from those who are nearer") {
    for (const int range : {medium, long_range}) {
        for (const Point start : {Point{13, 6}, Point{5, 7}}) {
            CAPTURE(range);
            CAPTURE(start.x);
            NewArena arena;
            const ItemPtr spear = arm(arena.goblin, ItemFamily::Weapon, range);
            arena.nira->hp = 0;
            Arena::put(arena.borak, 5, 6);
            Arena::put(arena.goblin, start.x, start.y);
            arena.let_monster_act(arena.goblin, 30);
            const int distance = combat_range(*arena.goblin, *arena.borak);
            CHECK(distance >= spear->min_range(arena.game.rules));
            CHECK(distance <= spear->max_range(arena.game.rules));
            CHECK(arena.count(arena.goblin, "battle.attack") > 0);
            CHECK(arena.goblin->item_in_hand() == spear);
        }
    }
}

TEST_CASE("where there is no room for the weapon the monster throws it away") {
    NewArena arena;
    arm(arena.goblin, ItemFamily::Weapon, medium)->name = "Spear";
    const ItemPtr dagger = arm(arena.goblin, ItemFamily::Weapon);
    dagger->name = "Dagger";
    dagger->set_ready(false);
    Arena::put(arena.goblin, 0, 0);
    Arena::put(arena.borak, 1, 0);
    Arena::put(arena.nira, 0, 1);
    arena.let_monster_act(arena.goblin, 10);
    CHECK(arena.lines(arena.goblin).front() == "battle.no_room");
    CHECK(arena.count(arena.goblin, "battle.attack") == 1);
    CHECK(arena.things_here() == Names{"Spear"});
    CHECK(arena.goblin->item_in_hand() == dagger);
    CHECK(cell_of(*arena.goblin) == Point{0, 0});
}

TEST_CASE("a monster does not shoot without arrows") {
    const auto shoot = [](Ruleset rules, int arrows, bool has_skill) {
        NewArena arena(std::move(rules));
        arm(arena.goblin, ItemFamily::Shooter, long_range)->name = "Bow";
        give_arrows(arena.goblin, arrows);
        if (has_skill) {
            add_script(arena.goblin->triggers, Event::OnAttack,
                       {statement(Op::CombatAttackWithWeapon)});
        }
        Arena::put(arena.goblin, 7, 1);
        arena.let_monster_act(arena.goblin, 30);
        const int thrown_away = arena.count(arena.goblin, "battle.out_of_ammo");
        CHECK(arena.things_here().size() == static_cast<std::size_t>(thrown_away));
        CHECK((arena.goblin->item_in_hand()->name == "Bow") == (thrown_away == 0));
        return thrown_away;
    };
    for (const bool has_skill : {false, true}) {
        CAPTURE(has_skill);
        CHECK(shoot(community_rules(), 5, has_skill) == 0);
        CHECK(shoot(community_rules(), 1, has_skill) == 1);
        CHECK(shoot({}, 1, has_skill) == 0);
    }
}

TEST_CASE("a monster without a weapon strikes or tells that it does not fight") {
    std::set<std::string> lines;
    for (std::uint32_t seed = 1; seed <= 60;
         ++seed) {  // seeds beside each other give much the same
        NewArena arena;
        arena.game.random = vb::Random(seed);
        Arena::put(arena.goblin, 2, 1);
        arena.let_monster_act(arena.goblin, 10);
        lines.insert(arena.lines(arena.goblin).front());
    }
    CHECK(lines == std::set<std::string>{"battle.attack", "battle.stays_away"});
}

TEST_CASE("a player stops where the weapon reaches the enemy") {
    const auto distance_after_attack = [](Ruleset rules) {
        NewArena arena(std::move(rules));
        arm(arena.borak, ItemFamily::Weapon, medium);
        Arena::put(arena.borak, 2, 6);
        Arena::put(arena.goblin, 10, 6);
        arena.game.active = arena.borak;
        arena.borak->set_action_points(100);
        run(attack(arena.game, arena.goblin));
        CHECK(arena.count(arena.borak, "battle.attack") == 1);
        return combat_range(*arena.borak, *arena.goblin);
    };
    CHECK(distance_after_attack(community_rules()) == 4);
    CHECK(distance_after_attack({}) == 1);
}

TEST_CASE("the last target does not stop a walk or a flight") {
    NewArena arena;
    arm(arena.borak, ItemFamily::Shooter, long_range);
    arena.game.globals.creature_target = arena.goblin;
    arena.game.active = arena.borak;
    arena.borak->set_action_points(100);
    run(go_over_field(arena.game, {7, 1}));
    CHECK(cell_of(*arena.borak) == Point{7, 1});

    Arena::put(arena.borak, 4, 6);
    arena.game.globals.creature_target = arena.goblin;
    run(run_away(arena.game));
    CHECK(arena.borak->column == 0);
}

TEST_CASE("a guard strikes everybody who comes in range") {
    NewArena arena;
    arm(arena.borak, ItemFamily::Weapon);
    Arena::put(arena.borak, 7, 6);
    arena.game.options.overswing = false;
    arena.game.active = arena.borak;
    arena.borak->set_action_points(25);
    run(guard(arena.game));
    CHECK(arena.game.active != arena.borak);
    CHECK(arena.borak->action_points() == 25);
    const int usual_bonus = arena.borak->attack_bonus();

    // Two cells of the next row are beside him.
    arena.pass_by(5);
    CHECK(arena.lines(arena.goblin) == Names{"battle.guards", "battle.guards"});
    CHECK(arena.count_blows() == 2);
    CHECK(arena.borak->action_points() == 5);
    CHECK(arena.game.battle->dice.attack_bonus == usual_bonus);

    // The points are not enough for one more, unless the player allows it.
    arena.pass_by(5);
    CHECK(arena.count_blows() == 0);
    CHECK(arena.lines(arena.goblin).empty());
    arena.game.options.overswing = true;
    arena.pass_by(5);
    CHECK(arena.count_blows() == 1);
    CHECK(arena.game.battle->dice.attack_bonus == usual_bonus - 5);
    CHECK_FALSE(arena.borak->opportunity_attack);

    arena.give_turn(arena.borak);
    CHECK(arena.borak->action_points() == arena.borak->action_points_max());
    CHECK_FALSE(arena.borak->opportunity_attack);
}

TEST_CASE("a guard with a spear reaches farther, one with a bow shoots once") {
    NewArena arena;
    SUBCASE("spear") {
        arm(arena.borak, ItemFamily::Weapon, medium);
        Arena::put(arena.borak, 7, 9);
        arena.game.active = arena.borak;
        arena.borak->set_action_points(1000);
        run(guard(arena.game));
        arena.pass_by(4);
        CHECK(arena.count_blows() == 0);
        arena.pass_by(5);
        CHECK(arena.count_blows() > 2);
        arena.pass_by(8);  // some cells there are too near
        CHECK(arena.count_blows() > 2);
        CHECK(cell_of(*arena.borak) == Point{7, 9});
        CHECK(arena.borak->opportunity_attack);
    }
    SUBCASE("bow") {
        arm(arena.borak, ItemFamily::Shooter, long_range);
        const ItemPtr arrows = give_arrows(arena.borak, 5);
        arena.game.active = arena.borak;
        arena.borak->set_action_points(1000);
        run(guard(arena.game));
        arena.pass_by(12);
        CHECK(arena.count_blows() == 1);
        CHECK(arrows->count == 4);
        CHECK_FALSE(arena.borak->opportunity_attack);
        arena.give_turn(arena.borak);
        CHECK(arena.borak->action_points() == arena.borak->action_points_max());
    }
}

TEST_CASE("there are no guards in tomes of 2004") {
    NewArena arena{Ruleset{}};
    arena.game.active = arena.borak;
    run(guard(arena.game));
    CHECK(arena.game.active == arena.borak);
    CHECK_FALSE(arena.borak->opportunity_attack);
}

TEST_CASE("bonuses of weapons and ammunition") {
    const auto bonus = [](Ruleset rules, bool by_player, ItemFamily family) {
        NewArena arena(std::move(rules));
        const CreaturePtr me = by_player ? arena.borak : arena.goblin;
        const CreaturePtr enemy = by_player ? arena.goblin : arena.borak;
        const bool is_bow = family == ItemFamily::Shooter;
        arm(me, family, is_bow ? long_range : 0)->damage_bonus = 3;
        give_arrows(me, 5)->damage_bonus = 2;
        Arena::put(me, 7, 6);
        Arena::put(enemy, is_bow ? 1 : 8, 6);
        enemy->set_defense_bonus(-100);  // cannot be missed
        arena.game.active = me;
        if (by_player) {
            me->set_action_points(100);  // at the end of the turn the dice are put away
            run(attack(arena.game, enemy));
        } else {
            me->set_action_points(10);
            run(act_as_monster(arena.game));
        }
        return arena.game.battle->dice.damage_bonus;
    };
    CHECK(bonus(community_rules(), true, ItemFamily::Weapon) == 3);
    CHECK(bonus(community_rules(), true, ItemFamily::Shooter) == 5);
    CHECK(bonus(community_rules(), false, ItemFamily::Weapon) == 6);
    CHECK(bonus(community_rules(), false, ItemFamily::Shooter) == 5);
    CHECK(bonus({}, true, ItemFamily::Weapon) == 6);
    CHECK(bonus({}, true, ItemFamily::Shooter) == 5);
}

TEST_CASE("the party wins although something that is not alive is still there") {
    for (const bool is_new : {false, true}) {
        CAPTURE(is_new);
        NewArena arena(is_new ? community_rules() : Ruleset{});
        arena.goblin->experience = 100;
        arena.orc->set(Creature::Inanimate, true);
        arena.game.active = arena.borak;
        run(apply_damage(arena.game, arena.goblin, 5000));
        run(next_turn(arena.game));
        CHECK_FALSE(arena.game.in_combat());
        CHECK((arena.borak->experience > 0) == is_new);
        CHECK(arena.encounter->creatures.contains(arena.orc));
    }
}
