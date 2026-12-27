// Battles: places, turns, blows, the computer and the end.
#include "core/game/battle.h"

#include <doctest/doctest.h>

#include <algorithm>
#include <cmath>
#include <iterator>
#include <map>
#include <numeric>
#include <set>
#include <string>
#include <utility>
#include <vector>

#include "arena.h"
#include "core/game/battle_moves.h"
#include "core/game/battlefield.h"
#include "core/game/combat.h"
#include "core/game/encounter.h"
#include "core/game/travel.h"
#include "core/game/turn.h"
#include "core/script/interpreter.h"
#include "core/script/variables.h"

using namespace ors::core;
using namespace ors::core::script;
using namespace ors::tests;

namespace {

CreaturePtr newest(const Collection<Creature>& creatures) {
    return creatures[creatures.size() - 1];
}

/// Sets a variable of CreatureNow at the beginning of every turn.
void every_turn(const CreaturePtr& creature, int variable, int value) {
    add_script(creature->triggers, Event::PreTurn,
               {statement(Op::Let, {CreatureContext, variable, 0, PositiveContext, value})});
}
constexpr int is_frozen = 100;
constexpr int is_afraid = 147;

}  // namespace

// ------------------------------------------------------------------------- Places and turns

TEST_CASE("The sides stand apart if the author has not drawn the field") {
    std::set<int> layouts;
    for (std::uint32_t seed = 1; seed <= 60; ++seed) {
        Arena arena;
        arena.game.random = vb::Random(seed);
        arena.start();
        CAPTURE(seed);
        const auto all = [&](auto condition) {
            return condition(*arena.borak, -1) && condition(*arena.nira, -1) &&
                   condition(*arena.goblin, 1) && condition(*arena.orc, 1);
        };
        const bool left =
            all([](const Creature& c, int side) { return (c.column - 5) * side > 0; });
        const bool front = all([](const Creature& c, int side) { return (c.row - 3) * side > 0; });
        const bool back = all([](const Creature& c, int side) { return (c.row - 3) * side < 0; });
        REQUIRE((left || front || back));
        layouts.insert(left ? 0 : front ? 1 : 2);
        std::set<std::pair<int, int>> cells;
        for (const auto& creature : arena.everybody()) {
            cells.emplace(creature->column, creature->row);
            CHECK(creature->initiative >= 1);
            CHECK(creature->initiative <= 6);
        }
        CHECK(cells.size() == 4);
    }
    CHECK(layouts.size() == 3);
}

TEST_CASE("The author decides where the sides stand") {
    for (std::uint32_t seed = 1; seed <= 20; ++seed) {
        Arena arena;
        arena.game.random = vb::Random(seed);
        std::string digits(Field::size, '1');
        digits[0] = '2';   // {0, 0}
        digits[5] = '2';   // {0, 5}
        digits[17] = '3';  // {1, 3}
        digits[30] = '0';  // {2, 2}
        arena.encounter->wallpaper = "forest1.bmp|" + digits;
        arena.start();
        CHECK(arena.borak->column + arena.nira->column == 0);
        CHECK(arena.borak->row + arena.nira->row == 5);
        // There is one cell for enemies, the second one takes a free cell.
        CHECK(cell_of(*arena.goblin) == Point{1, 3});
        CHECK(cell_of(*arena.orc) == Point{2, 2});
        CHECK(arena.game.battle->wallpaper == "forest1.bmp");
    }
}

TEST_CASE("Those who have no place do not fight") {
    Arena arena;
    std::string digits(Field::size, '1');
    digits[0] = digits[1] = '2';
    digits[20] = '3';
    arena.encounter->wallpaper = "|" + digits;
    arena.start();
    CHECK(arena.game.battle->fighters.size() == 3);
    CHECK(arena.game.battle->find(arena.orc) == nullptr);
    CHECK(arena.game.battle->wallpaper == "forest1.bmp");  // a field without a picture of its own
}

TEST_CASE("Behind a battle is the picture of the tile where the party stands") {
    Arena arena;
    Map& map = *arena.game.map;
    const auto grass = map.tile_sets.add();
    grass->picture = "grass1.bmp";
    const auto cave = map.tile_sets.add();
    cave->picture = "cave1.bmp";
    const auto tile = map.tiles.add();
    tile->tile_set = cave->index;
    map.at(arena.game.tome.map_x, arena.game.tome.map_y).middle = tile->index;
    map.tile_sets.remove(grass);  // the author may do it, the number of the other one stays
    arena.start();
    CHECK(arena.game.battle->wallpaper == "cave1.bmp");
}

TEST_CASE("Initiative decides the order, an exchange sort decides between equal ones") {
    Arena arena;
    arena.start();
    arena.borak->initiative = 3;
    arena.nira->initiative = 5;
    arena.goblin->initiative = 3;
    arena.orc->initiative = 5;
    gather_fighters(arena.game);
    CHECK(arena.order() == Names{"Nira", "Orc", "Goblin", "Borak"});
}

TEST_CASE("Everybody has a turn in every round") {
    Arena arena;
    arena.start();
    const Names order = arena.order();
    const int turn = arena.game.tome.turn;
    for (int round = 0; round < 3; ++round) {
        CHECK(arena.game.tome.turn == turn + round);
        for (const std::string& name : order) {
            CHECK(arena.game.active->name == name);
            run(next_turn(arena.game));
        }
    }
    CHECK(arena.order() == order);
}

TEST_CASE("Events of a turn") {
    Arena arena;
    for (const auto& creature : arena.everybody()) {
        add_sound(creature->triggers, Event::PreTurn, creature->name + " begins");
        add_sound(creature->triggers, Event::PostTurn, creature->name + " ends");
    }
    const auto sword = arm(arena.borak, ItemFamily::Weapon);
    add_sound(sword->triggers, Event::PreTurn, "sword");
    add_sound(arena.encounter->triggers, Event::PreCombat, "battle");
    add_sound(arena.encounter->triggers, Event::PostTurnCycle, "round");
    arena.start();
    CHECK(arena.host.sounds.front() == "battle");
    CHECK(contains(arena.host.sounds, "round"));

    arena.give_turn(arena.borak);
    CHECK(arena.host.moments.empty());
    const Names order = arena.order();
    run(next_turn(arena.game));
    const auto after = std::find(order.begin(), order.end(), "Borak") + 1;
    if (after != order.end()) {
        CHECK(arena.host.sounds == Names{"Borak ends", *after + " begins"});
    }
    CHECK(arena.host.moments == std::vector<Moment>{Moment::TurnEnds, Moment::TurnBegins});
    arena.give_turn(arena.orc);
    arena.give_turn(arena.borak);
}

TEST_CASE("The dead and things that are not alive have no turn") {
    Arena arena;
    arena.start();
    arena.goblin->set(Creature::Inanimate, true);
    arena.nira->hp = 0;
    for (int i = 0; i < 6; ++i) {
        run(next_turn(arena.game));
        CHECK((arena.game.active == arena.borak || arena.game.active == arena.orc));
    }
    CHECK(arena.game.battle->fighters.size() == 4);  // a spell may bring the dead back
}

TEST_CASE("Waiting puts the turn off to the end of the round") {
    Arena arena;
    arena.start();
    const Names order = arena.order();
    const CreaturePtr first = arena.game.active;
    add_sound(first->triggers, Event::PreTurn, "begins");
    add_sound(first->triggers, Event::PostTurn, "ends");
    first->set_action_points(7);
    first->damage_bonus = 3;
    arena.host.clear();

    run(wait_in_battle(arena.game));
    CHECK(arena.game.active->name == order[1]);
    CHECK(arena.host.sounds.empty());
    run(next_turn(arena.game));
    CHECK(arena.game.active->name == order[2]);
    run(next_turn(arena.game));
    run(next_turn(arena.game));
    CHECK(arena.game.active == first);
    CHECK(first->action_points() == 7);
    CHECK(first->damage_bonus == 3);
    CHECK(arena.host.sounds.empty());

    run(next_turn(arena.game));  // the next round goes in the old order
    CHECK(arena.host.sounds == Names{"ends", "begins"});
    CHECK(arena.game.active == first);
}

TEST_CASE("After Wait the turn does not go to a dead one") {
    Arena arena;
    arena.start();
    const Names order = arena.order();
    const CreaturePtr second = arena.game.battle->fighters[1].creature;
    second->hp = 0;
    run(wait_in_battle(arena.game));
    CHECK(arena.game.active->name == order[2]);
}

TEST_CASE("Who cannot act misses the turn") {
    Arena arena;
    arena.start();
    arena.spread();
    arena.give_turn(arena.borak);

    every_turn(arena.goblin, is_frozen, 1);
    arena.nira->set(Creature::Unconscious, true);
    for (int i = 0; i < 4; ++i) {
        run(next_turn(arena.game));
        CHECK((arena.game.active == arena.borak || arena.game.active == arena.orc));
    }
    CHECK(arena.lines(arena.goblin) == Names{"battle.frozen"});
    CHECK(arena.lines(arena.nira) == Names{"battle.unconscious"});
    CHECK(std::count(arena.host.moments.begin(), arena.host.moments.end(), Moment::CannotAct) == 4);
}

TEST_CASE("Fear drives a creature out of the field") {
    Arena arena;
    arena.start();
    arena.spread();
    Arena::put(arena.goblin, 11, 6);
    arena.give_turn(arena.borak);
    every_turn(arena.goblin, is_afraid, 1);
    for (int i = 0; i < 12 && arena.encounter->creatures.contains(arena.goblin); ++i) {
        run(next_turn(arena.game));
    }
    CHECK(!arena.encounter->creatures.contains(arena.goblin));
    CHECK(arena.game.battle->find(arena.goblin) == nullptr);
    CHECK(arena.goblin->column == 14);
    CHECK(arena.game.battle->fighters.size() == 3);
}

TEST_CASE("A script changes who is in the battle") {
    Arena arena;
    arena.start();
    arena.spread();
    const auto battle = arena.game.battle;
    arena.game.globals.creature_now = arena.goblin;
    arena.game.globals.creature_target = arena.orc;
    const auto fire_script = [&](std::vector<Statement> statements) {
        const auto list = std::make_shared<Collection<Trigger>>();
        const auto trigger = add_script(*list, Event::OnCast, std::move(statements));
        trigger->creatures.add()->name = "Rat";
        run(fire_trigger(arena.game, list, trigger));
    };

    // A new creature gets a place and an initiative of its own.
    fire_script({statement(Op::CopyCreature, {1, 0})});
    REQUIRE(battle->fighters.size() == 5);
    const CreaturePtr rat = newest(arena.encounter->creatures);
    CHECK(rat->name == "Rat");
    CHECK(battle->find(rat) != nullptr);
    CHECK(rat->initiative > 0);
    CHECK(!rat->is(Creature::Friendly));
    // The copy of a fighter has the place of the original.
    fire_script({statement(Op::MoveCreature, {0, 5, 1, 5})});
    REQUIRE(battle->fighters.size() == 6);
    const CreaturePtr twin = newest(arena.encounter->creatures);
    CHECK(twin->name == "Goblin");
    CHECK(cell_of(*twin) == cell_of(*arena.goblin));
    CHECK(twin->initiative == arena.goblin->initiative);

    fire_script({statement(Op::Destroy, {10, 0})});
    CHECK(battle->fighters.size() == 5);
    CHECK(battle->find(arena.orc) == nullptr);

    // Somebody has been swallowed: the script keeps it.
    arena.game.globals.creature_target = arena.nira;
    fire_script({statement(Op::MoveCreature, {4, 20, 0, 15})});
    CHECK_FALSE(arena.game.tome.creatures.contains(arena.nira));
    CHECK(battle->find(arena.nira) == nullptr);
}

TEST_CASE("A change of the fighters does not break the order of turns") {
    for (std::uint32_t seed = 1; seed <= 20; ++seed) {
        Arena arena;
        arena.game.random = vb::Random(seed);
        // The goblin calls a rat in every turn, one of the rats goes away.
        const auto call = add_script(arena.goblin->triggers, Event::PreTurn,
                                     {statement(Op::CopyCreature, {1, 0})});
        call->creatures.add()->name = "Rat";
        call->creatures[0]->set(Creature::DmControlled, false);
        arena.start();
        const int first_turn = arena.game.tome.turn;
        std::map<int, std::map<CreaturePtr, int>> turns;  // of every creature in every round
        for (int i = 0; i < 60; ++i) {
            const int round = arena.game.tome.turn - first_turn;
            ++turns[round][arena.game.active];
            if (arena.game.active->name == "Rat" && i % 7 == 0) {
                arena.encounter->creatures.remove(arena.game.active);
                gather_fighters(arena.game);
            }
            run(next_turn(arena.game));
        }
        CHECK(turns.size() > 5);
        turns.erase(std::prev(turns.end()));  // this round is not over
        for (const auto& [round, creatures] : turns) {
            for (const auto& [creature, count] : creatures) {
                CHECK(count == 1);
            }
            for (const auto& creature : arena.everybody()) {
                CHECK(creatures.contains(creature));
            }
        }
    }
}

// ------------------------------------------------------------------------------- Moves

TEST_CASE("A step costs action points") {
    Arena arena;
    arena.start();
    arena.spread();
    arena.give_turn(arena.borak);
    Arena::put(arena.borak, 3, 6);
    const int cost = arena.borak->movement_cost(arena.game.rules);
    REQUIRE(cost == 4);

    arena.borak->set_action_points(20);
    run(go_over_field(arena.game, {5, 6}));
    CHECK(cell_of(*arena.borak) == Point{5, 6});
    CHECK(arena.borak->action_points() == 12);
    CHECK(arena.borak->facing == 1);
    CHECK(arena.host.moments == std::vector<Moment>{Moment::Step, Moment::Step});
    REQUIRE(arena.host.sounds.size() == 1);
    CHECK(arena.host.sounds[0].starts_with("step"));

    // The last step may cost more than there is.
    arena.borak->set_action_points(9);
    run(go_over_field(arena.game, {0, 6}));
    CHECK(cell_of(*arena.borak) == Point{2, 6});
    CHECK(arena.borak->facing == 0);
    CHECK(arena.game.active != arena.borak);  // without points the turn is over
}

TEST_CASE("The way leads around others") {
    Arena arena;
    arena.start();
    arena.spread();
    arena.give_turn(arena.borak);
    Arena::put(arena.borak, 3, 6);
    Arena::put(arena.nira, 4, 6);
    arena.borak->set_action_points(200);
    run(go_over_field(arena.game, {5, 6}));
    CHECK(cell_of(*arena.borak) == Point{5, 6});
    CHECK(arena.host.moments.size() == 3);

    // A dead one lies on the ground and is not in the way.
    Arena::put(arena.borak, 3, 6);
    arena.nira->hp = 0;
    arena.host.clear();
    run(go_over_field(arena.game, {5, 6}));
    CHECK(arena.host.moments.size() == 2);
}

TEST_CASE("Whoever defends itself strikes the first enemy who comes close") {
    Arena arena;
    arena.start();
    arena.spread();
    arena.give_turn(arena.borak);
    Arena::put(arena.borak, 7, 6);
    arm(arena.borak, ItemFamily::Weapon);  // a bare hand strikes back only half of the time
    arena.borak->set_action_points(13);
    arena.borak->set_defense_bonus(4);
    run(defend(arena.game));
    CHECK(arena.borak->action_points() == 0);
    CHECK(arena.borak->defense_bonus() == 6);  // 13 / 5, and the bonus of a skill stays
    CHECK(arena.borak->opportunity_attack);

    // A friend may pass by.
    while (arena.game.active != arena.nira && arena.game.active != arena.goblin) {
        run(next_turn(arena.game));
    }
    const auto pass_by = [&](const CreaturePtr& creature) {
        arena.game.active = creature;
        creature->set_action_points(200);
        Arena::put(creature, 10, 5);
        arena.host.clear();
        run(go_over_field(arena.game, {4, 5}));
        CHECK(cell_of(*creature) == Point{4, 5});
        Arena::put(creature, 13, 0);
    };
    pass_by(arena.nira);
    CHECK(arena.borak->opportunity_attack);
    CHECK(arena.host.moments.size() == 6);

    const CreaturePtr target = arena.orc;
    arena.game.globals.creature_target = target;
    pass_by(arena.goblin);
    CHECK(!arena.borak->opportunity_attack);
    CHECK(std::count(arena.host.moments.begin(), arena.host.moments.end(), Moment::AttackDie) == 1);
    CHECK(arena.lines(arena.goblin) == Names{"battle.defends"});
    CHECK(arena.game.battle->find(arena.goblin)->lines[0].values[0].value ==
          decltype(Message::Value::value)("Borak"));
    CHECK(arena.lines(arena.borak).front() == "battle.attack");
    CHECK(arena.game.battle->dice.attack_bonus == -10);  // there were no action points
    CHECK(arena.game.globals.creature_target == target);

    pass_by(arena.goblin);
    CHECK(std::count(arena.host.moments.begin(), arena.host.moments.end(), Moment::AttackDie) == 0);
}

TEST_CASE("Whoever falls on the way has no turn any more") {
    for (std::uint32_t seed = 1; seed <= 40; ++seed) {
        Arena arena;
        arena.start();
        arena.spread();
        arena.give_turn(arena.goblin);
        arena.game.random = vb::Random(seed);
        Arena::put(arena.borak, 7, 6);
        arm(arena.borak, ItemFamily::Weapon);
        arena.borak->opportunity_attack = true;
        arena.goblin->hp = 1;
        arena.goblin->set_defense_bonus(-100);  // cannot be missed
        arena.goblin->set_action_points(200);
        Arena::put(arena.goblin, 10, 6);
        const int borak = arena.borak->hp;
        run(attack(arena.game, arena.borak));
        CHECK(!arena.goblin->is_alive());
        CHECK(cell_of(*arena.goblin) == Point{8, 6});
        CHECK(arena.borak->hp == borak);
        CHECK(arena.game.active != arena.goblin);
        CHECK(arena.game.active->is_alive());
    }
}

// --------------------------------------------------------------------------------- Blows

TEST_CASE("A blow: goes closer, throws the dice, takes points") {
    Arena arena;
    arena.start();
    arena.spread();
    const auto sword = arm(arena.borak, ItemFamily::Weapon);
    sword->attack_bonus = 2;
    int hits = 0;
    int misses = 0;
    for (int i = 0; i < 60; ++i) {
        arena.give_turn(arena.borak);
        arena.borak->set_action_points(40);
        Arena::put(arena.borak, 3, 6);
        Arena::put(arena.goblin, 6, 6);
        const int health = arena.goblin->hp;
        run(attack(arena.game, arena.goblin));
        REQUIRE(arena.game.active == arena.borak);
        CHECK(cell_of(*arena.borak) == Point{5, 6});
        CHECK(arena.borak->action_points() == 40 - 2 * 4 - 10);
        CHECK(arena.borak->facing == 1);

        const BattleDice& dice = arena.game.battle->dice;
        CHECK(arena.game.battle->opponent == arena.goblin);
        CHECK(dice.attack_bonus == 2);
        const bool hit = dice.attack + 2 >= arena.goblin->defense();
        const Names lines = arena.lines(arena.borak);
        CHECK(lines[0] == "battle.attack");
        if (hit) {
            ++hits;
            CHECK(contains(lines, "battle.miss") == false);
            CHECK(dice.damage.size() == 1);
            CHECK(arena.goblin->hp < health);
        } else {
            ++misses;
            CHECK(lines == Names{"battle.attack", "battle.miss"});
            CHECK(dice.damage.empty());
            CHECK(arena.goblin->hp == health);
        }
    }
    CHECK(hits > 10);
    CHECK(misses > 10);
}

TEST_CASE("A blow without enough action points is worse") {
    Arena arena;
    arena.start();
    arena.spread();
    arena.give_turn(arena.borak);
    Arena::put(arena.goblin, 2, 1);
    const auto sword = arm(arena.borak, ItemFamily::Weapon);
    sword->stored_action_points = 12;

    arena.borak->set_action_points(5);
    arena.game.options.overswing = false;
    run(attack(arena.game, arena.goblin));
    CHECK(arena.game.active == arena.borak);
    CHECK(arena.borak->action_points() == 5);
    CHECK(arena.lines(arena.borak) == Names{"battle.needs_points"});

    // The other creatures have no swords of 12 points, so the bonus is Borak's.
    arena.game.options.overswing = true;
    int bonus = 0;
    add_sound(arena.goblin->triggers, Event::PostAttacked, "attacked");
    arena.host.creature = {};
    run(attack(arena.game, arena.goblin));
    bonus = arena.game.battle->dice.attack_bonus;
    CHECK(arena.game.active != arena.borak);  // the turn is over
    CHECK(contains(arena.host.sounds, "attacked"));
    CHECK(bonus == 0);  // the next turn has cleared the dice

    // An empty hand takes ten points.
    arena.give_turn(arena.nira);
    Arena::put(arena.nira, 1, 2);
    Arena::put(arena.goblin, 2, 2);
    arena.nira->set_action_points(4);
    arena.game.globals.creature_target = arena.goblin;
    CHECK(run(strike(arena.game, /*by_player=*/true)));
    CHECK(arena.game.battle->dice.attack_bonus == -6);
    CHECK(arena.nira->action_points() == 0);
}

TEST_CASE("A player cannot strike a friend") {
    Arena arena;
    arena.start();
    arena.spread();
    arena.give_turn(arena.borak);
    arena.borak->set_action_points(100);
    run(attack(arena.game, arena.nira));
    CHECK(combat_range(*arena.borak, *arena.nira) == 1);
    CHECK(arena.lines(arena.borak).empty());
    CHECK(arena.nira->hp == 1000);
}

TEST_CASE("A bow strikes from afar and needs arrows") {
    Arena arena;
    arena.start();
    arena.spread();
    arena.give_turn(arena.borak);
    const auto bow = arm(arena.borak, ItemFamily::Shooter, 2);
    bow->damage = 10;
    bow->damage_bonus = 1;
    arena.borak->set_action_points(100);
    run(attack(arena.game, arena.goblin));
    CHECK(arena.lines(arena.borak) == Names{"battle.no_ammo"});
    CHECK(arena.borak->action_points() == 100);

    const auto arrows = arena.borak->items.add();
    arrows->name = "Arrow";
    arrows->family = static_cast<int>(ItemFamily::Ammo);
    arrows->set_count(3);
    arrows->damage = 3 + 1;  // 4d4
    arrows->damage_bonus = 2;
    arrows->set_damage_type(1);
    arena.goblin->set_defense_bonus(-100);
    arena.host.clear();
    run(attack(arena.game, arena.goblin));
    CHECK(cell_of(*arena.borak) == Point{1, 1});
    CHECK(arrows->count == 2);
    REQUIRE(arena.host.effects.size() == 1);
    CHECK(arena.host.effects[0].picture == "arrow.bmp");
    CHECK(arena.host.effects[0].from == arena.borak);
    CHECK(arena.host.effects[0].to == arena.goblin);
    CHECK(contains(arena.host.sounds, "arrow.wav"));
    const BattleDice& dice = arena.game.battle->dice;
    CHECK(dice.damage.size() == 4);
    CHECK(dice.damage_bonus == 3);
    CHECK(arena.game.globals.damage_style == 1);

    // Too close: the archer goes to a cell that is not always farther away.
    Arena::put(arena.goblin, 2, 1);
    arena.host.clear();
    run(attack(arena.game, arena.goblin));
    CHECK(cell_of(*arena.borak) == Point{3, 2});
    CHECK(arrows->count == 2);
}

TEST_CASE("Damage step by step") {
    Arena arena;
    arena.start();
    arena.spread();
    arena.give_turn(arena.borak);
    Game& game = arena.game;
    Globals& globals = game.globals;
    globals.creature_target = arena.goblin;
    for (auto& part : arena.goblin->body) {
        part.resistance = 0;
    }
    struct Expected {
        int thrown = 0;
        int damage = 0;
    };
    // An ordinary hit by default
    int attack_roll = 14;
    REQUIRE(arena.goblin->defense() == 13);
    const auto throw_damage = [&](DamageRoll roll) {
        arena.goblin->hp = 1000;
        game.battle->find(arena.borak)->lines.clear();
        globals.attack_roll = attack_roll;
        globals.armor_roll = 0;
        globals.damage_roll = 0;
        const int damage = run(roll_damage(game, std::move(roll)));
        CHECK(arena.goblin->hp == 1000 - damage);
        const auto& dice = game.battle->dice.damage;
        return Expected{std::accumulate(dice.begin(), dice.end(), 0), damage};
    };
    const Dice dice{3, 6, 0};

    SUBCASE("dice and bonuses") {
        const auto [thrown, damage] = throw_damage({.dice = Dice{2, 8, 4}, .bonus = 3});
        CHECK(damage == thrown + 4 + 3);
        CHECK(arena.lines(arena.borak) == Names{"combat.hit"});
    }
    SUBCASE("strength helps only near") {
        arena.borak->strength = 17;  // 7 / 3
        auto result = throw_damage({.dice = dice});
        CHECK(result.damage == result.thrown + 2);
        arena.borak->strength = 5;  // a fraction is dropped, not rounded down
        result = throw_damage({.dice = dice});
        CHECK(result.damage == result.thrown - 1);
        arm(arena.borak, ItemFamily::Shooter, 2);
        result = throw_damage({.dice = dice});
        CHECK(result.damage == result.thrown);
    }
    SUBCASE("a great hit doubles everything") {
        attack_roll = 26;
        const auto [thrown, damage] = throw_damage({.dice = dice, .bonus = 1});
        CHECK(damage == (thrown + 1) * 2);
        CHECK(arena.lines(arena.borak) == Names{"combat.great_hit", "combat.hit"});
    }
    SUBCASE("resistance to a kind of damage") {
        arena.goblin->set_resistance_type_bonus(3, 5);  // Fire, 50 %
        auto result = throw_damage({.dice = dice, .style = 4});
        CHECK(result.damage == result.thrown - result.thrown / 2);
        CHECK(arena.lines(arena.borak) == Names{"combat.resists.4", "combat.hit"});
        result = throw_damage({.dice = dice, .style = 3});  // Cold is something else
        CHECK(result.damage == result.thrown);

        arena.goblin->set_resistance_type_bonus(3, 10);
        result = throw_damage({.dice = dice, .style = 4});
        CHECK(result.damage == 0);
        CHECK(arena.lines(arena.borak) == Names{"combat.immune.4", "combat.hit"});
        CHECK(arena.host.sounds.back() == "armor");

        arena.goblin->set_resistance_type_bonus(3, 11);
        result = throw_damage({.dice = dice, .style = 4});
        CHECK(result.damage == result.thrown * 2);
        CHECK(arena.lines(arena.borak) == Names{"combat.double_damage", "combat.hit"});
    }
    SUBCASE("armor") {
        for (auto& part : arena.goblin->body) {
            part.resistance = 30;
        }
        const auto [thrown, damage] = throw_damage({.dice = dice, .check_armor = true});
        const int absorbed = static_cast<int>(std::floor(thrown * 0.3));
        CHECK(damage == thrown - absorbed);
        const Names lines = arena.lines(arena.borak);
        REQUIRE(lines.size() == 2);
        CHECK(lines[0] == "combat.armor_absorbs");
        CHECK(lines[1].starts_with("combat.hit_part."));
        const auto ignored = throw_damage({.dice = dice});
        CHECK(ignored.damage == ignored.thrown);
    }
    SUBCASE("a number replaces all bonuses") {
        const auto [thrown, damage] = throw_damage({.number = [] { return 7; }, .bonus = 5});
        CHECK(damage == 7);
        CHECK(thrown == 0);
    }
    SUBCASE("damage is never negative") {
        const auto [thrown, damage] = throw_damage({.dice = Dice{1, 4, 0}, .bonus = -20});
        CHECK(damage == 0);
    }
    SUBCASE("a dead one feels nothing") {
        arena.goblin->hp = 0;
        CHECK(run(roll_damage(game, {.dice = dice})) == 0);
        CHECK(arena.lines(arena.borak).empty());
    }
}

TEST_CASE("The bonus of a sword counts twice") {
    Arena arena;
    arena.start();
    arena.spread();
    arena.give_turn(arena.borak);
    const auto sword = arm(arena.borak, ItemFamily::Weapon);
    sword->damage_bonus = 3;
    Arena::put(arena.goblin, 2, 1);
    arena.goblin->set_defense_bonus(-100);
    arena.borak->set_action_points(100);
    run(attack(arena.game, arena.goblin));
    CHECK(arena.game.battle->dice.damage_bonus == 6);
}

TEST_CASE("Skills may answer a blow") {
    Arena arena;
    arena.start();
    arena.spread();
    arena.give_turn(arena.borak);
    Arena::put(arena.goblin, 2, 1);
    // The skill Cleave: one more blow that gives the points back.
    const auto cleave = add_script(arena.borak->triggers, Event::PostAttack,
                                   {statement(Op::CombatAttackWithWeapon)});
    cleave->turns = 1;
    arena.borak->set_action_points(100);
    run(attack(arena.game, arena.goblin));
    CHECK(std::count(arena.host.moments.begin(), arena.host.moments.end(), Moment::AttackDie) == 2);
    CHECK(arena.borak->action_points() == 80);
}

// -------------------------------------------------------------------------- The computer

TEST_CASE("Monsters go to the nearest enemy and strike") {
    for (std::uint32_t seed = 1; seed <= 10; ++seed) {
        Arena arena;
        arena.start();
        arena.spread();
        arena.game.random = vb::Random(seed);
        arena.goblin->set(Creature::DmControlled, true);
        arena.goblin->agility = 30;  // a step costs one point
        arena.goblin->level = 50;    // it has enough points for the whole field
        Arena::put(arena.goblin, 10, 1);
        arm(arena.goblin, ItemFamily::Weapon);
        while (arena.game.battle->fighters[static_cast<std::size_t>(arena.game.battle->turn)]
                       .creature != arena.goblin &&
               arena.host.moments.size() < 100) {
            run(next_turn(arena.game));
            if (!arena.lines(arena.goblin).empty()) {
                break;
            }
        }
        CHECK(combat_range(*arena.goblin, *arena.borak) == 1);
        CHECK(contains(arena.lines(arena.goblin), "battle.attack"));
        CHECK(arena.game.active != arena.goblin);
        CHECK(arena.goblin->action_points() == 0);
    }
}

TEST_CASE("A monster chooses one of its special attacks") {
    std::set<std::string> attacks;
    for (std::uint32_t seed = 1; seed <= 20; ++seed) {
        Arena arena;
        arena.start();
        arena.spread();
        arena.game.random = vb::Random(seed);
        arena.goblin->set(Creature::DmControlled, true);
        Arena::put(arena.goblin, 2, 1);
        add_script(
            arena.goblin->triggers, Event::OnAttack,
            {statement(Op::PlaySound, {}, "bite"),
             statement(Op::CombatAttackWithSpecial, {0, 0, 0, 0, 0, DiceContext, 1}, "Bite")});
        add_script(arena.goblin->triggers, Event::OnAttack,
                   {statement(Op::PlaySound, {}, "claw"),
                    statement(Op::CombatAttackWithSpecial, {0, 0, 0, 0, 0, DiceContext, 1})});
        arena.host.clear();
        for (int i = 0; i < 4; ++i) {
            run(next_turn(arena.game));
        }
        const Names lines = arena.lines(arena.goblin);
        REQUIRE(!lines.empty());
        for (const std::string& sound : arena.host.sounds) {
            if (sound == "bite" || sound == "claw") {
                attacks.insert(sound);
            }
        }
        CHECK(arena.goblin->action_points() == 0);
    }
    CHECK(attacks.size() == 2);
}

TEST_CASE("Targets of monsters") {
    Arena arena;
    arena.start();
    arena.spread();
    arena.give_turn(arena.goblin);
    Arena::put(arena.borak, 10, 1);
    arena.borak->hp = 90;
    arena.nira->hp = 80;
    const auto set_order = [&](const std::vector<CreaturePtr>& order) {
        arena.game.battle->fighters.clear();
        for (const CreaturePtr& creature : order) {
            arena.game.battle->fighters.push_back({.creature = creature});
        }
    };
    set_order({arena.goblin, arena.borak, arena.nira, arena.orc});
    const auto choose = [&](Motive motive) {
        return choose_target(arena.game, arena.goblin, motive);
    };
    CHECK(choose(Motive::Closest) == arena.borak);
    CHECK(arena.game.battle->target == arena.borak);
    CHECK(arena.game.globals.creature_target == arena.borak);
    CHECK(choose(Motive::Farthest) == arena.nira);
    CHECK(choose(Motive::Strongest) == arena.borak);
    CHECK(choose(Motive::Weakest) == arena.nira);
    const auto choose_many_times = [&] {
        std::set<CreaturePtr> chosen;
        for (int i = 0; i < 50; ++i) {
            chosen.insert(choose(Motive::Random));
        }
        return chosen;
    };
    CHECK(choose_many_times() == std::set<CreaturePtr>{arena.borak, arena.nira});
    // The first in the order of turns is never chosen if there is anybody else.
    set_order({arena.borak, arena.goblin, arena.nira, arena.orc});
    CHECK(choose_many_times() == std::set<CreaturePtr>{arena.nira});

    arena.borak->hp = 0;
    CHECK(choose(Motive::Closest) == arena.nira);
    arena.nira->hp = 0;
    CHECK(choose(Motive::Closest) == arena.goblin);  // nobody else is left
    CHECK(arena.game.battle->target == nullptr);
}

TEST_CASE("Scripts move and strike only in a battle") {
    Arena arena;
    const auto fires = [&](Statement first) {
        const auto list = std::make_shared<Collection<Trigger>>();
        const auto trigger = add_script(
            *list, Event::OnAttack, {std::move(first), statement(Op::PlaySound, {}, "went on")});
        arena.host.clear();
        const bool succeeded = run(fire_trigger(arena.game, list, trigger));
        CHECK(succeeded == contains(arena.host.sounds, "went on"));
        return succeeded;
    };
    CHECK(!fires(statement(Op::CombatMove, {0, 5})));
    CHECK(!fires(statement(Op::CombatTarget, {0})));
    CHECK(fires(statement(Op::PlaySFX, {0, 0, 0, 5}, "ball1.bmp")));
    CHECK(arena.host.effects.empty());
    CHECK(fires(statement(Op::CombatAnimation, {0, 3}, "bite.bmp")));
    CHECK(arena.host.animations.empty());

    arena.start();
    arena.spread();
    arena.give_turn(arena.goblin);
    Arena::put(arena.goblin, 8, 1);
    arena.goblin->set_action_points(200);
    arena.game.globals.creature_now = arena.goblin;
    CHECK(fires(statement(Op::CombatTarget, {0})));
    CHECK(arena.game.globals.creature_target == arena.borak);
    CHECK(fires(statement(Op::CombatMove, {0, 5})));
    CHECK(combat_range(*arena.goblin, *arena.borak) == 1);
    CHECK(fires(statement(Op::CombatAttackWithSpecial, {0, 0, 0, 0, 0, DiceContext, 1}, "Bite")));
    CHECK(arena.game.battle->find(arena.goblin)->lines.front().text == "Bite");
    CHECK(fires(statement(Op::CombatAttackWithWeapon)));
    CHECK(fires(statement(Op::PlaySFX, {0, 1, 2, 5}, "ball1.bmp")));
    REQUIRE(arena.host.effects.size() == 1);
    CHECK(arena.host.effects[0].style == Effect::Style::Stream);
    CHECK(arena.host.effects[0].from_head);
    CHECK(arena.host.effects[0].slowness == 2);
    CHECK(arena.host.effects[0].frames == 5);
    CHECK(fires(statement(Op::CombatAnimation, {0, 3}, "bite.bmp")));
    REQUIRE(arena.host.animations.size() == 1);
    CHECK(arena.host.animations[0].creature == arena.goblin);
    CHECK(arena.host.animations[0].film == "bite.bmp");
    CHECK(arena.host.animations[0].frames == 5);
}

TEST_CASE("An unarmed monster takes a weapon") {
    Arena arena;
    arena.start();
    arena.spread();
    arena.give_turn(arena.goblin);
    Arena::put(arena.goblin, 2, 1);
    arena.goblin->set_action_points(200);
    arena.game.globals.creature_target = arena.borak;
    const auto dagger = arm(arena.goblin, ItemFamily::Weapon);
    const auto sword = arm(arena.goblin, ItemFamily::Weapon);
    dagger->name = "Dagger";
    sword->name = "Long Sword";
    dagger->set_ready(false);
    sword->set_ready(false);

    SUBCASE("any weapon") {
        run(attack_with_weapon(arena.game));
        CHECK(arena.goblin->item_in_hand() == dagger);
    }
    SUBCASE("the one with this name") {
        run(attack_with_weapon(arena.game, "sword"));
        CHECK(arena.goblin->item_in_hand() == sword);
    }
    CHECK(arena.game.battle->dice.attack > 0);
}

// ------------------------------------------------------------------------------- The end

TEST_CASE("There must be somebody to fight with") {
    Camp camp;
    camp.goblin->hp = 0;
    camp.orc->hp = 0;
    run(start_battle(camp.game));
    CHECK(!camp.game.in_combat());
    CHECK(camp.host.dialogs.back().text.text == "battle.no_reason");

    camp.orc->hp = 5;
    camp.encounter->set(Encounter::CanFight, false);
    run(start_battle(camp.game));
    CHECK(!camp.game.in_combat());
}

TEST_CASE("A victory brings experience and things") {
    Arena arena;
    add_sound(arena.encounter->triggers, Event::PostCombat, "won");
    arena.goblin->experience = 30;
    arena.orc->experience = 13;
    const auto dagger = arena.encounter->items.add();
    dagger->name = "Dagger";
    dagger->map_x = arena.game.tome.map_x;
    dagger->map_y = arena.game.tome.map_y;
    arena.start();
    arena.spread();
    arena.give_turn(arena.borak);
    arena.borak->runes[0] = 3;
    arena.borak->rune_top = 1;
    arena.goblin->hp = 0;
    arena.orc->hp = 1;
    arena.orc->set_defense_bonus(-100);
    Arena::put(arena.orc, 2, 1);
    arena.borak->set_action_points(100);
    run(attack(arena.game, arena.orc));

    CHECK(!arena.game.in_combat());
    CHECK(arena.game.state == Game::State::Playing);
    CHECK(contains(arena.host.sounds, "won"));
    CHECK(arena.borak->experience == 21);  // (30 + 13) / 2
    CHECK(arena.nira->experience == 21);
    CHECK(arena.goblin->experience == 0);
    CHECK(arena.borak->runes[0] == 0);
    CHECK((arena.game.active == arena.borak || arena.game.active == arena.nira));
    REQUIRE(arena.host.dialogs.size() == 2);
    CHECK(arena.host.dialogs[1].text.text == "battle.thing");
    CHECK(arena.host.dialogs[1].buttons == std::vector{Button::Search});
    CHECK(arena.host.looks_at_ground == 1);
}

TEST_CASE("The dead stay in the party") {
    Arena arena;
    arena.start();
    arena.nira->hp = 0;
    arena.goblin->hp = 0;
    arena.orc->hp = 0;
    run(next_turn(arena.game));
    CHECK(!arena.game.in_combat());
    CHECK(arena.game.tome.creatures.size() == 2);
    CHECK(arena.game.active == arena.borak);
    CHECK(arena.host.dialogs.back().text.text == "battle.no_experience");
}

TEST_CASE("The death of the party ends the game") {
    Camp camp;
    camp.goblin->hp = camp.goblin->hp_max = 1000;
    camp.goblin->strength = 40;
    camp.goblin->level = 100;
    run(start_battle(camp.game));
    for (int i = 0; i < 500 && camp.game.in_combat(); ++i) {
        run(next_turn(camp.game));
    }
    CHECK(!camp.game.in_combat());
    CHECK(camp.game.state == Game::State::PartyDied);
    CHECK(camp.host.dialogs.back().text.text == "battle.party_died");
    CHECK(camp.host.sounds.back() == "partydead");
}

TEST_CASE("After running away the party leaves the place") {
    Arena arena;
    arena.game.walk.retreat = {3, 5};
    arena.start();
    arena.spread();
    for (int i = 0; i < 100 && arena.game.in_combat(); ++i) {
        const CreaturePtr me = arena.game.active;
        if (me == arena.borak || me == arena.nira) {
            run(run_away(arena.game));
        } else {
            run(next_turn(arena.game));
        }
    }
    CHECK(!arena.game.in_combat());
    CHECK(arena.game.state == Game::State::Playing);
    CHECK(arena.game.walk.moving);
    CHECK(arena.game.walk.goal == Point{3, 5});
    CHECK(arena.host.dialogs.empty());  // no experience for that
    CHECK(arena.encounter->creatures.size() == 2);
}

TEST_CASE("A battle that begins at the entrance") {
    Arena arena;
    arena.encounter->first_entry = "A camp of goblins.";
    arena.goblin->set(Creature::Aggressive, true);
    add_script(arena.encounter->triggers, Event::PostStepEncounter, {statement(Op::CombatStart)});
    arena.game.encounter = arena.encounter;
    run(enter_encounter(arena.game));
    CHECK(arena.game.in_combat());
    CHECK(arena.host.dialogs.empty());
    CHECK(arena.encounter->is(Encounter::HaveEntered));
}

TEST_CASE("The button Fight begins a battle") {
    Camp camp;
    camp.goblin->set(Creature::Aggressive, true);
    camp.host.answer = Button::Fight;
    run(enter_encounter(camp.game));
    CHECK(camp.game.in_combat());
}

TEST_CASE("The turn ends by itself when there is nobody to reach") {
    Arena arena;
    arena.start();
    arena.spread();
    arena.game.options.auto_end_turn = true;
    arena.give_turn(arena.borak);
    arena.borak->set_action_points(20);
    run(go_over_field(arena.game, {2, 1}));
    CHECK(arena.game.active != arena.borak);  // the goblin is ten steps away

    arena.give_turn(arena.borak);
    arena.borak->set_action_points(30);
    Arena::put(arena.goblin, 7, 1);
    run(go_over_field(arena.game, {3, 1}));
    CHECK(arena.game.active == arena.borak);
    arena.goblin->hp = 0;  // the original waited near a dead body too
    arena.host.clear();
    run(go_over_field(arena.game, {4, 1}));
    CHECK(arena.game.active != arena.borak);
}
