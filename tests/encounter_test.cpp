// Entering an encounter, turns and experience.
#include "core/game/encounter.h"

#include <doctest/doctest.h>

#include <algorithm>
#include <cstddef>
#include <map>
#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "camp.h"
#include "core/game/experience.h"
#include "core/game/travel.h"
#include "core/game/turn.h"

using namespace ors::core;
using namespace ors::tests;

namespace {

using Buttons = std::vector<Button>;
using Sounds = std::vector<std::string>;

/// The button Fight may be the only one, but these tests are not about battles.
void visit(Camp& camp) {
    run(enter_encounter(camp.game));
    camp.game.battle = nullptr;
    camp.game.active = camp.borak;
    for (const auto& creature : {camp.borak, camp.nira, camp.goblin, camp.orc}) {
        creature->hp = creature->hp_max;
    }
}

Dialog enter(Camp& camp) {
    camp.host.clear();
    camp.encounter->set(Encounter::HaveEntered, false);
    visit(camp);
    REQUIRE(camp.host.dialogs.size() == 1);
    return camp.host.dialogs[0];
}

}  // namespace

TEST_CASE("Buttons depend on who is here") {
    Camp camp;
    camp.host.answer = Button::Done;
    const auto buttons = [&](bool friendly, bool aggressive, bool can_talk, bool can_flee) {
        for (const auto& guest : {camp.goblin, camp.orc}) {
            guest->set(Creature::Friendly, friendly);
        }
        camp.orc->set(Creature::Aggressive, aggressive);
        camp.encounter->set(Encounter::CanTalk, can_talk);
        camp.encounter->set(Encounter::CanFlee, can_flee);
        // Ignore is the least harmful of what may stand first
        return enter(camp).buttons;
    };
    for (const bool flag : {false, true}) {
        CHECK(buttons(true, flag, true, flag) == Buttons{Button::Ignore, Button::Talk});
        CHECK(buttons(true, flag, false, flag) == Buttons{Button::Done});
        CHECK(buttons(false, true, true, flag) == Buttons{Button::Fight, Button::Talk});
        CHECK(buttons(false, true, false, flag) == Buttons{Button::Fight});
        CHECK(buttons(false, false, false, flag) ==
              Buttons{Button::Ignore, Button::Fight, Button::Flee});
    }
    CHECK(buttons(false, false, true, true) ==
          Buttons{Button::Ignore, Button::Fight, Button::Flee, Button::Talk});
    CHECK(buttons(false, false, true, false) ==
          Buttons{Button::Ignore, Button::Fight, Button::Talk});

    // One stranger among friends is enough
    camp.goblin->set(Creature::Friendly, true);
    CHECK(enter(camp).buttons == Buttons{Button::Ignore, Button::Fight, Button::Talk});
}

TEST_CASE("The first and the next visits have their own texts") {
    Camp camp;
    camp.host.answer = Button::Ignore;
    CHECK(enter(camp).text.text == "encounter.many");
    CHECK(enter(camp).speaker == camp.goblin);

    // Nothing new to say
    camp.host.clear();
    visit(camp);
    CHECK(camp.host.dialogs.empty());
    // Those who are going to attack do not wait to be asked
    camp.orc->set(Creature::Aggressive, true);
    visit(camp);
    REQUIRE(camp.host.dialogs.size() == 1);
    CHECK(camp.host.dialogs[0].text.text == "encounter.many");

    camp.encounter->first_entry = "Two shadows.";
    camp.encounter->second_entry = "They are still here.|1";
    CHECK(enter(camp).text.text == "Two shadows.");
    camp.host.clear();
    visit(camp);
    REQUIRE(camp.host.dialogs.size() == 1);
    CHECK(camp.host.dialogs[0].text.text == "They are still here.");

    // The words of the generator are phrases of the program, so they have a translation.
    camp.encounter->first_entry = "You encounter some Goblins.";
    CHECK(enter(camp).text.text == "encounter.some");
    camp.encounter->first_entry = "You encounter one Goblin.";
    CHECK(enter(camp).text.text == "encounter.somebody");
    camp.encounter->first_entry = "Two shadows.";

    camp.encounter->creatures.clear();
    const Dialog empty = enter(camp);
    CHECK(empty.speaker == nullptr);
    CHECK(empty.buttons == Buttons{Button::Done});
    CHECK(empty.text.text == "Two shadows.");

    camp.encounter->first_entry.clear();
    camp.encounter->set(Encounter::HaveEntered, false);
    camp.host.clear();
    visit(camp);
    CHECK(camp.host.dialogs.empty());
    CHECK(camp.encounter->is(Encounter::HaveEntered));

    camp.add_guest("Rat");
    CHECK(enter(camp).text.text == "encounter.one");
}

TEST_CASE("Triggers of an encounter run in a fixed order") {
    Camp camp;
    camp.host.answer = Button::Ignore;
    auto& triggers = camp.encounter->triggers;
    add_sound(triggers, Event::PostEnterEncounter, "after");
    add_sound(triggers, Event::OnIgnore, "ignore");
    add_sound(triggers, Event::PostStepEncounter, "step");
    add_sound(triggers, Event::PreEnterEncounter, "before");
    enter(camp);
    CHECK(camp.host.sounds == Sounds{"before", "step", "ignore", "after"});
}

TEST_CASE("a gift on the entry is for the active member") {
    Camp camp;
    camp.host.answer = Button::Ignore;
    const auto trigger = camp.encounter->triggers.add();
    trigger->type = static_cast<int>(Event::PostEnterEncounter);
    const int box = trigger->items.add()->index;
    trigger->statements.push_back(statement(Op::CopyItem, {box, 0}));  // for CreatureNow
    const auto gifts_after = [&](const CreaturePtr& last) {
        camp.borak->items.clear();
        camp.nira->items.clear();
        camp.game.globals.creature_now = last;
        enter(camp);
        return std::pair(camp.borak->items.size(), camp.nira->items.size());
    };
    using Gifts = std::pair<std::size_t, std::size_t>;
    CHECK(gifts_after(camp.borak) == Gifts{1, 0});
    CHECK(gifts_after(camp.nira) == Gifts{1, 0});
    CHECK(gifts_after(camp.goblin) == Gifts{1, 0});
    CHECK(gifts_after(std::make_shared<Creature>()) == Gifts{1, 0});  // a game has been loaded
}

TEST_CASE("A failure after the entry stops the party") {
    Camp camp;
    camp.host.answer = Button::Ignore;
    const auto trigger = add_sound(camp.encounter->triggers, Event::PostEnterEncounter, "stop");
    camp.game.walk.goal = {7, 3};
    camp.game.walk.moving = true;
    enter(camp);
    CHECK(camp.game.walk.moving);
    make_fail(*trigger);
    enter(camp);
    CHECK_FALSE(camp.game.walk.moving);
    CHECK(camp.game.walk.goal == camp.game.position());
}

TEST_CASE("The party may fail to flee") {
    Camp camp;
    camp.host.answer = Button::Flee;
    camp.game.walk.retreat = {1, 3};
    camp.encounter->chance_to_flee = 0;
    camp.host.clear();
    run(enter_encounter(camp.game));
    REQUIRE(camp.host.dialogs.size() == 2);
    CHECK(camp.host.dialogs[1].text.text == "encounter.no_escape");
    CHECK(camp.game.walk.goal == camp.game.position());

    camp.encounter->chance_to_flee = 100;
    enter(camp);
    CHECK(camp.game.walk.goal != camp.game.position());
}

TEST_CASE("A script that wakes an encounter up meets the party there") {
    Camp camp;
    camp.host.answer = Button::Ignore;
    camp.encounter->first_entry = "Boo!";
    run(set_active(camp.game, camp.encounter, false));
    CHECK_FALSE(camp.encounter->is_active());
    CHECK(camp.game.encounter != camp.encounter);
    CHECK(camp.host.dialogs.empty());
    run(set_active(camp.game, camp.encounter, true));
    CHECK(camp.game.encounter == camp.encounter);
    CHECK(camp.host.dialogs.size() == 1);
}

TEST_CASE("Triggers of a turn run in a fixed order") {
    Camp camp;
    const auto add_all = [](auto& triggers, const std::string& name) {
        add_sound(triggers, Event::PostTurnCycle, name + " cycle");
        add_sound(triggers, Event::PreTurn, name + " begins");
        add_sound(triggers, Event::PostTurn, name + " ends");
    };
    camp.encounter->creatures.remove(camp.orc);
    add_all(camp.game.tome.triggers, "tome");
    add_all(camp.encounter->triggers, "camp");
    add_all(camp.borak->triggers, "Borak");
    add_all(camp.nira->triggers, "Nira");
    add_all(camp.goblin->triggers, "Goblin");
    const auto sword = camp.borak->items.add();
    add_all(sword->triggers, "sword");
    camp.nira->hp = 0;

    const int turn = camp.game.tome.turn;
    run(pass_turn(camp.game));
    CHECK(camp.game.tome.turn == turn + 1);
    CHECK(camp.host.sounds == Sounds{"tome cycle", "Borak ends", "Borak begins", "Borak cycle",
                                     "camp cycle", "Goblin ends", "Goblin begins", "Goblin cycle"});
    // Things work when they are worn
    camp.host.clear();
    sword->set_ready(true);
    camp.encounter->creatures.clear();
    run(pass_turn(camp.game));
    CHECK(camp.host.sounds == Sounds{"tome cycle", "Borak ends", "sword ends", "Borak begins",
                                     "sword begins", "Borak cycle", "sword cycle", "camp cycle"});
}

TEST_CASE("A new turn takes all bonuses away and gives action points back") {
    Camp camp;
    Creature& hero = *camp.borak;
    hero.strength_bonus = 5;
    hero.damage_bonus = 3;
    hero.movement_cost_bonus = 2;
    hero.set_attack_bonus(4);
    hero.set_defense_bonus(-4);
    hero.set_resistance_type_bonus(1, 20);
    hero.set(Creature::Frozen, true);
    hero.set(Creature::Afraid, true);
    hero.set(Creature::Unconscious, true);
    hero.set_action_points(0);
    run(pass_turn(camp.game));
    CHECK(hero.strength_bonus == 0);
    CHECK(hero.damage_bonus == 0);
    CHECK(hero.movement_cost_bonus == 0);
    CHECK(hero.attack_bonus() == 0);
    CHECK(hero.defense_bonus() == 0);
    CHECK(hero.resistance_type_bonus(1) == 0);
    CHECK_FALSE(hero.is(Creature::Frozen));
    CHECK_FALSE(hero.is(Creature::Afraid));
    CHECK(hero.is(Creature::Unconscious));
    CHECK(hero.action_points() == hero.action_points_max());
}

TEST_CASE("Timed triggers disappear after their last turn") {
    Camp camp;
    const auto add_timed = [](auto& triggers, int turns) {
        const auto trigger = add_sound(triggers, Event::PreTurn, std::to_string(turns));
        trigger->turns = turns;
        trigger->set(Trigger::Timed, true);
    };
    add_timed(camp.borak->triggers, 1);
    add_timed(camp.borak->triggers, 2);
    add_timed(camp.borak->triggers, 0);  // lasts forever
    add_timed(camp.game.tome.triggers, 1);
    const auto skill = add_sound(camp.borak->triggers, Event::PreTurn, "skill");
    skill->turns = 1;
    skill->set(Trigger::Timed, true);
    skill->set(Trigger::Skill, true);
    run(pass_turn(camp.game));
    CHECK(camp.host.sounds == Sounds{"1", "2", "0", "skill"});
    CHECK(camp.game.tome.triggers.empty());
    camp.host.clear();
    run(pass_turn(camp.game));
    CHECK(camp.host.sounds == Sounds{"2", "0", "skill"});
    camp.host.clear();
    run(pass_turn(camp.game));
    CHECK(camp.host.sounds == Sounds{"0", "skill"});
}

TEST_CASE("Runes grow until there are enough of them") {
    Camp camp;
    for (int i = 0; i < 2000; ++i) {
        run(pass_turn(camp.game));
    }
    int rune = 0;
    for (const int count : camp.game.map->runes) {
        CHECK(count == std::map<int, int>{{0, 1}, {1, 2}, {2, 2}, {3, 3}}[rune % 4]);
        ++rune;
    }
    CHECK(camp.host.runes.size() == 5 * (1 + 2 + 2 + 3));
}

TEST_CASE("Actions take time only without action points") {
    Camp camp;
    run(finish_action(camp.game));
    CHECK(camp.game.step_points == 0);
    camp.borak->set_action_points(0);
    const int turn = camp.game.tome.turn;
    for (int i = 0; i < 9; ++i) {
        run(finish_action(camp.game));
    }
    CHECK(camp.game.step_points == 9);
    CHECK(camp.game.tome.turn == turn);
    run(finish_action(camp.game));
    CHECK(camp.game.step_points == 0);
    CHECK(camp.game.tome.turn == turn + 1);
}

TEST_CASE("A level needs more points every time") {
    CHECK(experience_for_next_level(1) == 1000);
    CHECK(experience_for_next_level(2) == 3000);
    CHECK(experience_for_next_level(3) == 6000);
    CHECK(experience_for_next_level(10) == 55000);

    Camp camp;
    camp.borak->level = 1;
    camp.nira->level = 1;
    camp.borak->hp = 15;
    const auto ghost = camp.add_member("Ghost");
    ghost->hp = 0;
    run(award_party(camp.game, 1999));
    CHECK(camp.borak->experience == 999);
    CHECK(camp.nira->experience == 999);
    CHECK(ghost->experience == 0);
    REQUIRE(camp.host.dialogs.size() == 1);
    CHECK(camp.host.dialogs[0].text.text == "experience.party");
    CHECK(camp.borak->level == 1);

    // A wounded hero is healed, a healthy one can only be healed later
    camp.host.clear();
    run(award_party(camp.game, 2 * 2001));
    CHECK(camp.borak->level == 3);
    CHECK(camp.borak->skill_points == 20);
    CHECK(camp.borak->hp_max == 40);
    CHECK(camp.borak->hp == 20);
    CHECK(camp.nira->hp == 20);
    CHECK(camp.host.dialogs.size() == 3);
    CHECK(camp.host.sounds == Sounds{"NewLevel", "NewLevel"});
}
