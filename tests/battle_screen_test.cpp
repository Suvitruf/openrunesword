// Battles in the window: the field, the panel below it and the mouse.
#include <doctest/doctest.h>

#include <algorithm>
#include <array>
#include <format>
#include <memory>
#include <set>
#include <string>
#include <utility>
#include <vector>

#include "app/battle/field_view.h"
#include "app/windows/dice.h"
#include "core/game/battle.h"
#include "core/game/battle_moves.h"
#include "core/game/battlefield.h"
#include "core/game/encounter.h"
#include "core/game/skills.h"
#include "core/game/targets.h"
#include "gamepad_player.h"
#include "running_game.h"
#include "simple_fighter.h"

using namespace ors;
using namespace ors::app;
using core::Creature;
using core::CreaturePtr;
using core::Point;
using ors::tests::RunningGame;

namespace {

/// The party of The Ninth Mirror meets the first group of enemies.
class Skirmish {
public:
    explicit Skirmish(l10n::Language language = l10n::Language::English, SDL_Point window_size = {})
        : running("The Ninth Mirror", language, 1, window_size), game(running.game()) {
        running.skip_introduction();
        const auto& encounters = game.map->encounters;
        const auto found = std::find_if(encounters.begin(), encounters.end(), [](const auto& one) {
            return one->is(core::Encounter::CanFight) && one->creatures.size() > 1;
        });
        REQUIRE(found != encounters.end());
        enemies = *found;
    }

    void begin() {
        game.encounter = enemies;
        beginning_ = core::start_battle(game);
        beginning_.start();
        for (int i = 0; i < 5000 && !beginning_.done(); ++i) {
            running.play("wait 3");
        }
        REQUIRE(beginning_.done());
        REQUIRE(game.in_combat());
    }

    /// Until the player can act again, or the battle is over.
    void wait_for_turn() {
        for (int i = 0; i < 5000 && !(view().is_waiting() || window_or_end()); ++i) {
            running.play("wait 3");
        }
        REQUIRE((view().is_waiting() || window_or_end()));
    }
    bool window_or_end() {
        return running.lobby() != nullptr || running.window_is_open() || !game.in_combat();
    }

    BattleView& view() { return running.adventure().screen().battle_view(); }

    /// Finds a point of the screen where the mouse points at the creature.
    SDL_FPoint point_of(const CreaturePtr& creature) {
        const SDL_FRect cell = FieldView::cell_area(core::cell_of(*creature));
        for (float up = 12; up < 100; up += 6) {
            for (const float right : {24.0F, 12.0F, 36.0F, 3.0F, 45.0F}) {
                const SDL_FPoint point{cell.x + right, cell.y + cell.h - up};
                running.play(std::format("move {} {}\nwait 1", point.x, point.y));
                if (view().target() == creature) {
                    return point;
                }
            }
        }
        return {};
    }

    /// A cell that is one step away, and nobody covers it.
    Point next_cell() {
        for (int x = 0; x < core::Field::columns; ++x) {
            for (int y = 0; y < core::Field::rows; ++y) {
                if (core::combat_range(core::cell_of(*game.active), {x, y}) == 1) {
                    mouse("move", Point{x, y});
                    if (view().steps() == std::vector<Point>{{x, y}}) {
                        return {x, y};
                    }
                }
            }
        }
        FAIL("there is no way");
        return {};
    }

    /// Points at the creature with the mouse and clicks it.
    void click(const CreaturePtr& creature, const char* command = "click") {
        const SDL_FPoint point = point_of(creature);
        REQUIRE(point.x > 0);
        mouse(command, point);
    }
    void press(const std::string& key) { running.play(std::format("key {}\nwait 3", key)); }

    /// The player strikes the nearest enemy, and defends itself if that is not possible.
    void act() {
        const CreaturePtr me = game.active;
        const Point cell = core::cell_of(*me);
        const int points = me->action_points();
        click(tests::nearest_enemy(game));
        wait_for_turn();
        if (game.in_combat() && !running.window_is_open() && game.active == me &&
            core::cell_of(*me) == cell && me->action_points() == points) {
            press("d");
            wait_for_turn();
        }
    }

    /// `command` is one of the robot: move, click or right.
    void mouse(const char* command, SDL_FPoint point, const char* shot = nullptr) {
        std::string script = std::format("{} {} {}\nwait 2", command, point.x, point.y);
        const char* folder = SDL_getenv("ORS_SHOTS");
        if (shot != nullptr && folder != nullptr) {
            script += std::format("\nshot {}/{}.png", folder, shot);
        }
        running.play(script);
    }
    void mouse(const char* command, Point cell, const char* shot = nullptr) {
        const SDL_FRect area = FieldView::cell_area(cell);
        mouse(command, SDL_FPoint{area.x + area.w / 2, area.y + area.h / 2}, shot);
    }

    RunningGame running;
    core::Game& game;
    std::shared_ptr<core::Encounter> enemies;

private:
    core::Task<> beginning_;
};

}  // namespace

TEST_CASE("cells of the field are found by their points") {
    for (int x = 0; x < core::Field::columns; ++x) {
        for (int y = 0; y < core::Field::rows; ++y) {
            const SDL_FRect area = FieldView::cell_area({x, y});
            CHECK(FieldView::cell_at({area.x + 1, area.y + 1}) == Point{x, y});
            CHECK(FieldView::cell_at({area.x + area.w - 1, area.y + area.h - 1}) == Point{x, y});
        }
    }
    CHECK(FieldView::cell_at({0, 0}) == Point{0, 13});
    CHECK(FieldView::cell_at({900, 700}) == Point{14, 0});
}

TEST_CASE("the player goes over the field and strikes with the mouse") {
    Skirmish skirmish;
    core::Game& game = skirmish.game;
    skirmish.begin();
    skirmish.running.shot("battle_begins");
    const CreaturePtr me = game.active;
    const int points = me->action_points();

    const Point next = skirmish.next_cell();
    skirmish.mouse("move", next, "battle_step");
    skirmish.mouse("click", next);
    skirmish.wait_for_turn();
    REQUIRE(game.active == me);
    CHECK(core::cell_of(*me) == next);
    CHECK(me->action_points() == points - me->movement_cost(game.rules));

    const CreaturePtr enemy = tests::nearest_enemy(game);
    enemy->hp = enemy->hp_max = 1000;
    const SDL_FPoint place = skirmish.point_of(enemy);
    REQUIRE(place.x > 0);
    skirmish.mouse("move", place, "battle_target");
    skirmish.mouse("click", place);
    skirmish.running.play("wait 40");
    skirmish.running.shot("battle_dice");
    CHECK(game.battle->opponent == enemy);
    CHECK(core::combat_range(*me, *enemy) <= me->item_in_hand()->max_range(game.rules));
    skirmish.wait_for_turn();
    skirmish.running.shot("battle_after_blow");
}

TEST_CASE("the first touch of a finger only shows what the second one will do") {
    Skirmish skirmish;
    core::Game& game = skirmish.game;
    skirmish.running.settings().speed = 20;
    skirmish.begin();
    const CreaturePtr me = game.active;
    const Point start = core::cell_of(*me);
    const Point next = skirmish.next_cell();
    skirmish.mouse("tap", next, "battle_aim");
    CHECK(skirmish.view().steps() == std::vector<Point>{next});
    skirmish.mouse("tap", SDL_FPoint{FieldView::area.x + 700, FieldView::area.y + 60});
    CHECK(skirmish.view().steps() != std::vector<Point>{next});
    skirmish.mouse("tap", next);
    CHECK(core::cell_of(*me) == start);

    // The second touch may be a little to the side.
    const SDL_FRect cell = FieldView::cell_area(next);
    skirmish.mouse("tap", SDL_FPoint{cell.x + cell.w / 2 + 4, cell.y + cell.h / 2 - 4});
    skirmish.wait_for_turn();
    REQUIRE(game.active == me);
    CHECK(core::cell_of(*me) == next);
    CHECK(skirmish.view().steps().empty());

    const CreaturePtr enemy = tests::nearest_enemy(game);
    enemy->hp = enemy->hp_max = 1000;
    const SDL_FPoint place = skirmish.point_of(enemy);
    const int points = me->action_points();
    skirmish.mouse("tap", place, "battle_aim_at_enemy");
    CHECK(skirmish.view().target() == enemy);
    CHECK(me->action_points() == points);

    // The finger looks around and comes back.
    skirmish.running.play(
        std::format("swipe {} {} {} {}\nwait 2", place.x, place.y, place.x + 90, place.y + 30));
    CHECK(skirmish.view().target() != enemy);
    skirmish.running.play(
        std::format("swipe {} {} {} {}\nwait 2", place.x + 90, place.y + 30, place.x, place.y));
    CHECK(skirmish.view().target() == enemy);
    CHECK(me->action_points() == points);

    skirmish.mouse("tap", place);
    skirmish.wait_for_turn();
    CHECK(game.battle->opponent == enemy);
}

TEST_CASE("a gamepad fights") {
    Skirmish skirmish(l10n::Language::English, {1200, 900});
    core::Game& game = skirmish.game;
    RunningGame& running = skirmish.running;
    skirmish.begin();
    const CreaturePtr me = game.active;
    const auto press = [&](const char* button) {
        running.play(std::format("pad {}\nwait 3", button));
    };

    SUBCASE("the cross goes to everybody") {
        press("dpright");  // now the pointer is there
        const auto& fighters = game.battle->fighters;
        for (std::size_t i = 0; i < fighters.size(); ++i) {
            const auto place = running.place_of(std::format("fighter {}", i));
            CHECK(place.has_value() == (fighters[i].creature != me));
            if (place) {
                tests::go_with_cross(running, *place);
                CHECK(skirmish.view().target() == fighters[i].creature);
            }
        }
    }
    SUBCASE("one button strikes") {
        press("dpright");
        me->items.clear();  // an archer would step back
        const CreaturePtr enemy = tests::nearest_enemy(game);
        enemy->hp = enemy->hp_max = 1000;
        const auto& fighters = game.battle->fighters;
        const auto found = std::find_if(fighters.begin(), fighters.end(),
                                        [&](const auto& one) { return one.creature == enemy; });
        const auto place = running.place_of(std::format("fighter {}", found - fighters.begin()));
        REQUIRE(place);
        tests::go_with_cross(running, *place);
        running.shot("battle_gamepad");
        press("a");
        skirmish.wait_for_turn();
        CHECK(game.battle->opponent == enemy);
    }
    SUBCASE("another one defends") {
        press("x");
        CHECK(me->combat_attitude == 3);
    }
    SUBCASE("and one more waits") {
        press("y");
        skirmish.wait_for_turn();
        CHECK(game.active != me);
        CHECK(me->action_points() > 0);
    }
}

TEST_CASE("large buttons for fingers know what to do in a battle") {
    Skirmish skirmish(l10n::Language::Russian, {915, 412});
    core::Game& game = skirmish.game;
    skirmish.begin();
    skirmish.mouse("tap", SDL_FPoint{400, 595}, "battle_phone");
    const CreaturePtr me = game.active;
    const auto place = [](bool right, int number) {
        return SDL_FPoint{right ? 960.0F : -160.0F, 93 + 138 * static_cast<float>(number)};
    };
    const auto is_next = [&] {
        for (int i = 0; i < 60 && game.active == me; ++i) {
            skirmish.running.play("wait 1");
        }
        return game.active != me;
    };
    SUBCASE("to defend oneself") {
        skirmish.mouse("tap", place(true, 0));
        CHECK(is_next());
        CHECK(me->opportunity_attack);
        CHECK(me->action_points() == 0);
    }
    SUBCASE("to wait") {
        const int points = me->action_points();
        skirmish.mouse("tap", place(true, 1));
        CHECK(is_next());
        CHECK_FALSE(me->opportunity_attack);
        CHECK(me->action_points() == points);
    }
    SUBCASE("to guard in tomes of 2.6.x") {
        CHECK_FALSE(skirmish.running.place_of("Охранять"));
        game.rules.party_can_guard = true;
        skirmish.running.play("wait 1");
        const auto button = skirmish.running.place_of("Охранять");
        REQUIRE(button);
        skirmish.mouse("tap", *button, "battle_phone_guard");
        CHECK(is_next());
        CHECK(me->opportunity_attack);
        CHECK(me->action_points() > 0);
    }
    SUBCASE("to change one's mind") {
        auto choice = skirmish.running.start(
            core::target_creature(game, 99, core::TargetKind::Anybody, /*allow_dead=*/false));
        skirmish.mouse("tap", place(true, 0), "battle_phone_choice");
        CHECK_FALSE(me->opportunity_attack);  // this button is not there now
        skirmish.mouse("tap", place(false, 3));
        REQUIRE(choice.done());
        CHECK(choice.result() == nullptr);
    }
}

TEST_CASE("every side of every die has a picture of its own") {
    std::set<std::pair<int, int>> places;
    const auto place = [](int sides, int side) {
        const SDL_Point point = app::place_of_die(sides, side);
        CHECK(point.x < 8);
        CHECK(point.y < 9);
        return std::pair{point.x, point.y};
    };
    for (const int sides : {4, 6, 8, 10, 12, 20}) {
        for (int side = 1; side <= sides; ++side) {
            CAPTURE(sides);
            CAPTURE(side);
            CHECK(places.insert(place(sides, side)).second);
        }
    }
    for (const int sides : {4, 6, 8, 10, 12, 20}) {
        for (int side = 0; side > -4; --side) {
            CHECK(places.count(place(sides, side)) == 0);
        }
    }
}

TEST_CASE("the player makes the turns of others faster") {
    Skirmish skirmish;
    skirmish.begin();
    skirmish.running.settings().speed = 1;
    skirmish.running.play("key D\nwait 3");
    REQUIRE_FALSE(skirmish.view().is_waiting());
    skirmish.running.play("key F8\nwait 1");
    CHECK(skirmish.running.settings().speed == 2);
    CHECK_FALSE(skirmish.view().is_waiting());
}

TEST_CASE("a battle is fought to the end with the mouse") {
    Skirmish skirmish;
    core::Game& game = skirmish.game;
    skirmish.running.settings().speed = 20;
    for (const CreaturePtr& enemy : skirmish.enemies->creatures) {
        enemy->hp = 1;
        enemy->experience = 700;
    }
    for (const CreaturePtr& member : game.tome.creatures) {
        member->hp = member->hp_max = 1000;
        member->experience = 0;
    }
    skirmish.enemies->items.add()->name = "Rusty Sword";
    CHECK(skirmish.running.plays("map"));
    skirmish.begin();
    CHECK(skirmish.running.plays("battle"));
    for (int i = 0; i < 100 && game.in_combat() && !skirmish.running.window_is_open(); ++i) {
        skirmish.act();
    }
    skirmish.running.shot("battle_won");
    REQUIRE(game.in_combat());  // the field stays while the experience is shared
    for (const CreaturePtr& enemy : skirmish.enemies->creatures) {
        CHECK(!enemy->is_alive());
    }
    for (int i = 0; i < 10 && game.in_combat(); ++i) {
        REQUIRE(skirmish.running.window_is_open());
        skirmish.press("Return");
    }
    CHECK(!game.in_combat());
    CHECK(game.tome.creatures[0]->experience > 0);
    CHECK(skirmish.running.window_is_open());  // with the sword
    skirmish.running.shot("battle_things");
    skirmish.press("Escape");
    CHECK(!skirmish.running.window_is_open());
    CHECK(skirmish.running.plays("map"));
    skirmish.running.shot("battle_over");
}

TEST_CASE("the outcome does not depend on what the player sees") {
    const auto fight = [](int speed, bool show_dice) {
        Skirmish skirmish;
        core::Game& game = skirmish.game;
        skirmish.running.settings().speed = speed;
        skirmish.running.settings().show_dice = show_dice;
        skirmish.begin();
        std::string course;
        for (int i = 0; i < 8 && game.in_combat() && !skirmish.running.window_is_open(); ++i) {
            course += std::format("{} {}:", game.active->name, game.random.state());
            for (const core::Fighter& fighter : game.battle->fighters) {
                const Creature& creature = *fighter.creature;
                course += std::format(" {},{},{}", creature.column, creature.row, creature.hp);
            }
            course += '\n';
            skirmish.act();
        }
        return course;
    };
    const std::string slow = fight(5, true);
    CHECK(std::count(slow.begin(), slow.end(), '\n') == 8);
    CHECK(slow == fight(20, false));
}

TEST_CASE("the player points at a target") {
    Skirmish skirmish;
    core::Game& game = skirmish.game;
    skirmish.running.settings().speed = 20;
    skirmish.begin();
    const CreaturePtr me = game.active;
    const CreaturePtr enemy = tests::nearest_enemy(game);
    const auto& party = game.tome.creatures;
    const CreaturePtr friend_ = party[0] == me ? party[1] : party[0];
    REQUIRE(!me->is(Creature::DmControlled));

    SUBCASE("only one that fits") {
        const SDL_FPoint place_of_enemy = skirmish.point_of(enemy);
        auto choice = skirmish.running.start(
            core::target_creature(game, 99, core::TargetKind::Party, /*allow_dead=*/false));
        CHECK(skirmish.view().is_choosing());
        skirmish.mouse("click", place_of_enemy, "battle_choice");
        CHECK(!choice.done());
        SUBCASE("with the mouse") { skirmish.click(friend_); }
        SUBCASE("with a finger") {
            const SDL_FPoint place = skirmish.point_of(friend_);
            skirmish.mouse("tap", place);
            CHECK(!choice.done());
            skirmish.mouse("tap", place);
        }
        REQUIRE(choice.done());
        CHECK(choice.result() == friend_);
        CHECK(!skirmish.view().is_choosing());
    }
    SUBCASE("or nobody") {
        auto choice = skirmish.running.start(
            core::target_creature(game, 99, core::TargetKind::Anybody, /*allow_dead=*/false));
        SUBCASE("with a key") { skirmish.press("Escape"); }
        SUBCASE("with a button") { skirmish.mouse("click", SDL_FPoint{710, 484}); }
        REQUIRE(choice.done());
        CHECK(choice.result() == nullptr);
        CHECK(game.active == me);
    }
    SUBCASE("for a skill, with the right button at once or from the window") {
        me->triggers.clear();
        const auto skill = tests::add_sound(me->triggers, core::Event::OnSkillTarget, "Healing");
        skill->set(core::Trigger::Skill, true);
        skill->turns = skill->skill_points = 5;
        core::set_quick_skill(*me, core::Skill{skill});
        game.globals.creature_target = nullptr;
        skirmish.click(friend_, "right");
        CHECK(game.globals.creature_target == friend_);
        CHECK(!skirmish.view().is_choosing());

        skirmish.mouse("right", SDL_FPoint{FieldView::area.x + 5, FieldView::area.y + 60});
        REQUIRE(skirmish.view().is_choosing());  // nobody was there
        skirmish.click(enemy);
        CHECK(game.globals.creature_target == enemy);
        CHECK(!skirmish.view().is_choosing());
    }
    SUBCASE("for a thing, whose window goes away") {
        me->items.clear();
        const auto potion = me->items.add();
        potion->name = "Potion";
        potion->comments = "It smells of mint.";
        potion->picture = "potion.bmp";
        potion->set(core::Item::UseDescription, true);
        potion->count = potion->own_bulk = 1;
        tests::add_sound(potion->triggers, core::Event::OnUseOnCreature, "drink");
        const int points = me->action_points();
        skirmish.press("e");
        REQUIRE(skirmish.running.window_is_open());

        // The portraits are not there, so nobody else can look into its bag.
        skirmish.mouse("click", SDL_FPoint{270, 540});
        CHECK(game.active == me);
        skirmish.running.shot("battle_bag");

        skirmish.mouse("right", SDL_FPoint{32 + 290 + 17, 32 + 44 + 17});
        skirmish.press("Return");  // the button on the left is Use
        CHECK(!skirmish.running.window_is_open());
        REQUIRE(skirmish.view().is_choosing());
        skirmish.click(enemy);
        CHECK(!skirmish.view().is_choosing());
        CHECK(game.globals.creature_target == enemy);
        CHECK(me->action_points() < points);
    }
    SUBCASE("for a spell") {
        me->triggers.clear();
        game.map->runes.fill(3);
        const auto spell = tests::add_script(
            me->triggers, core::Event::OnCastTarget,
            {tests::statement(core::Op::Runes, {5, 5, 9}), tests::statement(core::Op::PlaySound)});
        spell->name = "Fire Ball";
        core::set_quick_skill(*me, core::Skill{spell});
        const auto said = [&](const char* phrase) {
            const auto& lines = game.battle->find(me)->lines;
            return std::any_of(lines.begin(), lines.end(),
                               [&](const core::Message& line) { return line.text == phrase; });
        };
        const AdventureScreen& screen = skirmish.running.adventure().screen();
        skirmish.press("k");
        REQUIRE(skirmish.running.window_is_open());
        skirmish.mouse("click", SDL_FPoint{191 + 379 + 45, 73 + 364 + 9});  // Use
        REQUIRE(skirmish.view().is_choosing());
        skirmish.click(enemy);

        // The runes light up one after another, and only then the spell goes on.
        CHECK(screen.has_lit_runes());
        CHECK(game.active == me);
        CHECK(game.map->runes[4] == 1);
        CHECK(game.map->runes[8] == 2);
        skirmish.running.shot("battle_runes");
        skirmish.running.play("wait 70");
        CHECK(!screen.has_lit_runes());
        CHECK(said("magic.invoking"));
        skirmish.running.shot("battle_invoking");
        skirmish.wait_for_turn();
        CHECK(game.active != me);  // it has cost the whole turn

        // The third rune comes in the next turn.
        for (int i = 0; i < 50 && game.in_combat() && !said("magic.casting"); ++i) {
            skirmish.press("d");
            skirmish.wait_for_turn();
        }
        CHECK(said("magic.casting"));
        CHECK(game.active == me);
        CHECK(game.globals.creature_target == enemy);
        CHECK(me->rune_limit == 0);
        skirmish.running.shot("battle_casting");

        // Now there are too few of them.
        skirmish.click(enemy, "right");
        CHECK(said("skills.no_runes"));
        CHECK(game.active == me);
    }
}

TEST_CASE("buttons and keys of a battle") {
    Skirmish skirmish;
    core::Game& game = skirmish.game;
    skirmish.running.settings().speed = 20;
    for (const CreaturePtr& creature : skirmish.enemies->creatures) {
        creature->set(Creature::Frozen, true);
    }
    for (const CreaturePtr& creature : game.tome.creatures) {
        creature->hp = creature->hp_max = 1000;
    }
    skirmish.begin();
    const auto press_button = [&](float x) {
        skirmish.mouse("click", SDL_FPoint{x + 40, 484});
        skirmish.wait_for_turn();
    };
    constexpr float talk = 138;
    constexpr float defend = 236;
    constexpr float wait = 334;
    constexpr float flee = 432;
    const auto defends = [](const CreaturePtr& creature) {
        return creature->opportunity_attack && creature->action_points() == 0;
    };

    CreaturePtr me = game.active;
    skirmish.press("Up");
    skirmish.press("o");
    CHECK(game.active == me);  // these belong to the map
    press_button(talk);
    CHECK(skirmish.running.window_is_open());  // there is nobody to talk with
    skirmish.press("Return");
    CHECK(!skirmish.running.window_is_open());

    press_button(defend);
    CHECK(game.active != me);
    CHECK(defends(me));
    me = game.active;
    skirmish.press("d");
    skirmish.wait_for_turn();
    CHECK(game.active != me);
    CHECK(defends(me));

    me = game.active;
    press_button(wait);
    CHECK(game.active != me);
    CHECK(!defends(me));
    CHECK(game.battle->fighters.back().creature == me);
    me = game.active;
    skirmish.press("w");
    skirmish.wait_for_turn();
    CHECK(game.active != me);
    CHECK(game.battle->fighters.back().creature == me);

    // Everybody runs away, and then the party leaves the place.
    const Point here = game.position();
    game.walk.retreat = {here.x + 1, here.y + 1};
    for (int i = 0; i < 200 && game.in_combat(); ++i) {
        press_button(flee);
    }
    CHECK(!game.in_combat());
    CHECK(!skirmish.running.window_is_open());
    CHECK(game.walk.moving);
}

TEST_CASE("the party guards only in tomes of 2.6.x") {
    for (const bool is_new : {false, true}) {
        CAPTURE(is_new);
        Skirmish skirmish(is_new ? l10n::Language::Russian : l10n::Language::English);
        core::Game& game = skirmish.game;
        game.rules = is_new ? core::community_rules() : core::Ruleset{};
        for (const CreaturePtr& creature : skirmish.enemies->creatures) {
            creature->set(Creature::Frozen, true);
        }
        skirmish.begin();
        const auto button = skirmish.running.place_of("button.guard");
        CHECK(button.has_value() == is_new);
        const auto guards = [](const CreaturePtr& creature) {
            return creature->combat_attitude == core::attitude::guards;
        };

        CreaturePtr me = game.active;
        const int points = me->action_points();
        skirmish.press("g");
        skirmish.wait_for_turn();
        CHECK(guards(me) == is_new);
        CHECK((game.active != me) == is_new);
        CHECK(me->action_points() == points);
        if (button) {
            me = game.active;
            me->set_action_points(27);  // there are only 20 balls
            skirmish.mouse("click", *button, "battle_guard");
            skirmish.wait_for_turn();
            CHECK(guards(me));
            CHECK(game.active != me);
        }
    }
}

TEST_CASE("enemies of 2.6.x attack after one look at them") {
    for (const auto language : {l10n::Language::English, l10n::Language::Russian}) {
        const bool is_russian = language == l10n::Language::Russian;
        CAPTURE(is_russian);
        Skirmish skirmish(language);
        core::Game& game = skirmish.game;
        game.rules = core::community_rules();
        game.encounter = skirmish.enemies;
        game.encounter->first_entry.clear();
        game.encounter->second_entry.clear();
        game.encounter->creatures.clear();
        for (const char* name : {"Orc", "Rat", "Goblin", "Rat"}) {
            const auto enemy = game.encounter->creatures.add();
            enemy->name = name;
            enemy->hp = enemy->hp_max = 10;
            enemy->pictures = "orc1.bmp";
        }
        const auto task = skirmish.running.start(core::enter_encounter(game));
        CHECK(skirmish.running.window_is_open());
        skirmish.running.shot(is_russian ? "enemies_ru" : "enemies");

        using core::Message;
        const auto name = [](const char* text, int count) {
            return Message::phrase(count == 1 ? "list.one" : "list.several",
                                   {{"name", text}, {"count", count}});
        };
        const auto list = std::vector{name("Goblin", 1), name("Orc", 1), name("Rat", 2)};
        const Texts& texts = skirmish.running.ui().texts;
        CHECK(texts.show(Message::phrase("encounter.enemies", {{"list", list}})) ==
              (is_russian ? "Вам предстоит бой: Goblin, Orc и Rat (2)."  // not of this tome

                          : "Getting ready for the battle: a Goblin, an Orc and 2 Rats."));

        skirmish.press("Return");
        for (int i = 0; i < 1000 && !task.done(); ++i) {
            skirmish.running.play("wait 3");
        }
        CHECK(task.done());
        CHECK(game.in_combat());
    }
}

TEST_CASE("somebody else has the turn when a script has killed the active one") {
    Skirmish skirmish;
    skirmish.begin();
    skirmish.wait_for_turn();
    const CreaturePtr me = skirmish.game.active;
    me->hp = 0;
    skirmish.press("o");  // does nothing in a battle
    skirmish.wait_for_turn();
    CHECK(skirmish.game.active != me);
    CHECK(skirmish.game.active->is_alive());
}

TEST_CASE("everything that flies comes to its end") {
    using Style = core::Effect::Style;
    Skirmish skirmish;
    skirmish.begin();
    const CreaturePtr me = skirmish.game.active;
    const CreaturePtr enemy = tests::nearest_enemy(skirmish.game);
    for (const Style style :
         {Style::Fling, Style::Stream, Style::FlashHere, Style::FlashThere, Style::Fall}) {
        CAPTURE(static_cast<int>(style));
        core::Task<> effect = skirmish.running.start(skirmish.running.adventure().play_effect(
            {.picture = "flame2.bmp", .frames = 4, .style = style, .from = me, .to = enemy}));
        CHECK(skirmish.view().is_playing());
        skirmish.running.play("wait 6");
        skirmish.running.shot(std::format("battle_effect_{}", static_cast<int>(style)));
        for (int i = 0; i < 100 && !effect.done(); ++i) {
            skirmish.running.play("wait 5");
        }
        CHECK(effect.done());
        CHECK(!skirmish.view().is_playing());
    }
    core::Task<> nothing = skirmish.running.adventure().play_effect(
        {.picture = "there is no such picture.bmp", .from = me, .to = enemy});
    nothing.start();
    CHECK(nothing.done());
}

TEST_CASE("a creature moves in a film of its own") {
    Skirmish skirmish;
    skirmish.begin();
    const CreaturePtr enemy = tests::nearest_enemy(skirmish.game);
    // The game has no such films, but any picture can be one.
    core::Task<> film =
        skirmish.running.start(skirmish.running.adventure().animate(enemy, "flame2.bmp", 4));
    CHECK(skirmish.view().is_playing());
    skirmish.running.play("wait 3");
    skirmish.running.shot("battle_animation");
    for (int i = 0; i < 100 && !film.done(); ++i) {
        skirmish.running.play("wait 1");
    }
    CHECK(film.done());
    CHECK(!skirmish.view().is_playing());
    skirmish.running.play("wait 1");
    skirmish.running.shot("battle_after_animation");

    core::Task<> nothing = skirmish.running.adventure().animate(enemy, "no such film.bmp", 4);
    nothing.start();
    CHECK(nothing.done());
}

TEST_CASE("after the death of the party the menu opens") {
    Skirmish skirmish;
    skirmish.begin();
    for (const CreaturePtr& member : skirmish.game.tome.creatures) {
        member->hp = 0;
    }
    skirmish.press("d");
    for (int i = 0; i < 200 && !skirmish.running.window_is_open(); ++i) {
        skirmish.running.play("wait 3");
    }
    skirmish.running.shot("party_died");
    skirmish.press("Return");
    CHECK(skirmish.running.lobby() != nullptr);
}
