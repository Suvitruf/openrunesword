// Coming to a place by the rules of 2.6.4: traps, friends who want to talk, enemies who do not
// wait, and things that are too heavy for a long way.
#include <doctest/doctest.h>

#include <cstdint>
#include <string>
#include <variant>
#include <vector>

#include "camp.h"
#include "core/game/encounter.h"
#include "core/game/search.h"
#include "core/game/travel.h"

using namespace ors::core;
using namespace ors::tests;

namespace {

using Buttons = std::vector<Button>;
using Names = std::vector<std::string>;

struct Place : Camp {
    Place() {
        game.rules = community_rules();
        host.game = &game;
        for (const auto& guest : {goblin, orc}) {
            guest->set(Creature::Guard, false);
            guest->current_conversation = guest->conversations.add()->index;
        }
    }

    void set_guests(bool friendly, bool aggressive) const {
        for (const auto& guest : {goblin, orc}) {
            guest->set(Creature::Friendly, friendly);
            guest->set(Creature::Aggressive, aggressive);
        }
    }
    void enter() {
        game.battle = nullptr;
        game.active = borak;
        borak->agility = borak->will = 0;  // no trap is ever found
        host.clear();
        run(enter_encounter(game));
    }
    void enter_first() {
        encounter->set(Encounter::HaveEntered, false);
        enter();
    }
    /// The key of what the player reads first, and the buttons below.
    std::string said() const { return host.dialogs.empty() ? "" : host.dialogs.front().text.text; }
    Buttons buttons() const { return host.dialogs.at(0).buttons; }
    /// "Rat 2" for every kind of creatures in the text.
    Names list() const {
        Names names;
        for (const Message& kind :
             std::get<std::vector<Message>>(host.dialogs.at(0).text.values.at(0).value)) {
            const auto count = std::get<std::int64_t>(kind.values.at(1).value);
            names.push_back(std::get<std::string>(kind.values.at(0).value) + " " +
                            std::to_string(count));
        }
        return names;
    }
};

}  // namespace

TEST_CASE("Friends of 2.6.4 are named one by one") {
    Place place;
    place.host.answer = Button::Done;
    place.encounter->set(Encounter::CanTalk, false);
    place.set_guests(/*friendly=*/true, /*aggressive=*/false);
    for (const char* name : {"Rat", "Goblin", "Rat", "Elf"}) {
        place.add_guest(name)->set(Creature::Friendly, true);
    }
    place.enter_first();
    CHECK(place.said() == "encounter.company");
    CHECK(place.list() == Names{"Elf 1", "Goblin 2", "Orc 1", "Rat 2"});
    CHECK(place.buttons() == Buttons{Button::Done});
    place.enter();
    CHECK(place.host.dialogs.empty());

    place.game.rules = {};
    place.enter_first();
    CHECK(place.said() == "encounter.many");

    place.game.rules = community_rules();
    place.encounter->creatures.clear();
    place.add_guest("Rat")->set(Creature::Friendly, true);
    place.enter_first();
    CHECK(place.said() == "encounter.one");
}

TEST_CASE("Some friends of 2.6.4 cannot be ignored") {
    Place place;
    place.host.answer = Button::Ignore;
    place.encounter->set(Encounter::CanTalk, true);
    place.set_guests(/*friendly=*/true, /*aggressive=*/false);
    place.enter_first();
    CHECK(place.buttons() == Buttons{Button::Ignore, Button::Talk});
    CHECK(place.host.talks.empty());

    place.set_guests(/*friendly=*/true, /*aggressive=*/true);
    place.enter_first();
    CHECK(place.buttons() == Buttons{Button::Talk});
    CHECK(place.host.talks.size() == 1);
    // Whenever the party comes back, they speak at once.
    place.enter();
    CHECK(place.host.dialogs.empty());
    CHECK(place.host.talks.size() == 1);
    place.encounter->set(Encounter::CanTalk, false);
    place.enter();
    CHECK(place.host.dialogs.empty());
    CHECK(place.host.talks.empty());

    // In 2004 they waited for the player.
    place.game.rules = {};
    place.encounter->set(Encounter::CanTalk, true);
    place.enter();
    CHECK(place.buttons() == Buttons{Button::Ignore, Button::Talk});
}

TEST_CASE("Enemies of 2.6.4 attack at once if nobody has written about them") {
    Place place;
    place.set_guests(/*friendly=*/false, /*aggressive=*/true);
    place.add_guest("Goblin");
    place.add_guest("Elf")->set(Creature::Friendly, true);
    const auto dead = place.add_guest("Rat");
    dead->hp = 0;
    place.enter_first();
    CHECK(place.said() == "encounter.enemies");
    CHECK(place.list() == Names{"Goblin 2", "Orc 1"});
    CHECK(place.buttons() == Buttons{Button::Fight});
    CHECK(place.game.in_combat());
    CHECK(place.encounter->is(Encounter::HaveEntered));
    place.enter();
    CHECK(place.said() == "encounter.enemies_again");
    CHECK(place.game.in_combat());

    // The words of the author leave the choice to the player.
    place.host.answer = Button::Talk;
    place.encounter->set(Encounter::CanTalk, true);
    place.encounter->first_entry = "Two shadows.";
    place.enter_first();
    CHECK(place.said() == "Two shadows.");
    CHECK(place.buttons() == Buttons{Button::Fight, Button::Talk});
    CHECK_FALSE(place.game.in_combat());
    place.encounter->first_entry.clear();

    // Whoever is no enemy yet is one the next time.
    place.host.answer = Button::Ignore;
    place.set_guests(/*friendly=*/false, /*aggressive=*/false);
    place.enter_first();
    CHECK(place.said() == "encounter.company");
    CHECK_FALSE(place.game.in_combat());
    place.enter();
    CHECK(place.said() == "encounter.enemies_again");
    CHECK(place.game.in_combat());

    // The author can forbid battles.
    place.encounter->set(Encounter::CanFight, false);
    place.enter();
    CHECK(place.host.dialogs.empty());
    CHECK_FALSE(place.game.in_combat());
}

TEST_CASE("The leader looks for traps as soon as the party comes") {
    Place place;
    place.encounter->creatures.clear();
    const auto set_trap = [&] {
        place.encounter->triggers.clear();
        add_sound(place.encounter->triggers, Event::PostStepEncounter, "bang")->style =
            Trigger::Trap;
        place.host.clear();
        place.encounter->set(Encounter::HaveEntered, false);
    };
    const auto enter = [&](int skill) {
        place.borak->agility = place.borak->will = skill;
        run(enter_encounter(place.game));
        return place.said();
    };
    set_trap();
    CHECK(enter(0).empty());
    CHECK(place.host.sounds == Names{"bang"});
    set_trap();
    CHECK(enter(50) == "search.trap_here");
    CHECK(place.host.sounds.empty());
    CHECK(place.encounter->triggers.empty());

    // There is no time for chests.
    const auto chest = place.encounter->items.add();
    add_sound(chest->triggers, Event::PreExamine, "bang")->style = Trigger::Trap;
    set_trap();
    enter(50);
    CHECK(chest->triggers.size() == 1);

    place.game.rules = {};
    set_trap();
    CHECK(enter(50).empty());
    CHECK(place.host.sounds == Names{"bang"});
}

TEST_CASE("Nobody searches a place of 2.6.4 before the eyes of an enemy") {
    Place place;
    place.set_guests(/*friendly=*/false, /*aggressive=*/true);
    CHECK_FALSE(run(search(place.game)));
    CHECK(place.said() == "search.in_battle");
    CHECK(place.game.in_combat());
    flee_from_battle(place.game);

    const auto search_with = [&](auto flag) {
        place.game.battle = nullptr;
        place.game.active = place.borak;
        place.set_guests(/*friendly=*/false, /*aggressive=*/true);
        place.goblin->hp = place.orc->hp = 10;
        place.goblin->set(flag, true);
        place.orc->set(flag, true);
        place.host.clear();
        run(search(place.game));
        place.goblin->set(flag, false);
        place.orc->set(flag, false);
        return place.said();
    };
    CHECK(search_with(Creature::Friendly) == "search.nothing");
    CHECK(search_with(Creature::Inanimate) == "search.nothing");
    place.set_guests(/*friendly=*/false, /*aggressive=*/false);
    place.host.clear();
    place.goblin->set(Creature::Guard, true);
    CHECK_FALSE(run(search(place.game)));
    CHECK(place.said() == "search.guarded");

    place.goblin->set(Creature::Guard, false);
    place.set_guests(/*friendly=*/false, /*aggressive=*/true);
    place.game.rules = {};
    place.host.clear();
    run(search(place.game));
    CHECK(place.said() == "search.nothing");
}

TEST_CASE("Whoever carries too much slows the party of 2.6.4 down") {
    Place place;
    place.encounter->creatures.clear();
    place.game.options.fast_move = true;
    const auto load = place.nira->items.add();
    load->own_bulk = 0;
    const auto steps_of_walk = [&](int weight) {
        constexpr int no_turn_ends = -1000;
        load->own_weight = weight;
        place.host.clear();
        place.game.step_points = no_turn_ends;
        go_to_cell(place.game, {place.game.position().x, place.game.position().y == 5 ? 6 : 5});
        for (int i = 0; place.game.walk.moving; ++i) {
            REQUIRE(i < 100);
            run(take_step(place.game));
        }
        return place.game.step_points - no_turn_ends;
    };
    const auto told = [&] {
        Names names;
        for (const auto& [speaker, text] : place.host.brief) {
            CHECK(speaker == place.nira);
            names.push_back(text.text);
        }
        return names;
    };
    steps_of_walk(0);  // to the row without an encounter
    const int most = place.nira->weight_max();
    const int light = steps_of_walk(most / 2);
    CHECK(told().empty());
    CHECK(steps_of_walk(most * 8 / 10) == light + 3);  // three moves for a cell
    CHECK(told() == Names{"party.loaded"});
    CHECK(steps_of_walk(most * 8 / 10) == light + 3);
    CHECK(told().empty());
    CHECK(steps_of_walk(most) == light + 6);
    CHECK(told() == Names{"party.overloaded"});
    CHECK(steps_of_walk(0) == light);
    steps_of_walk(most * 8 / 10);
    CHECK(told() == Names{"party.loaded"});

    // The bulk slows down too.
    load->own_bulk = place.nira->bulk_max(place.game.rules);
    steps_of_walk(0);
    CHECK(told() == Names{"party.overloaded"});

    place.game.rules = {};
    CHECK(steps_of_walk(most) == light);
    CHECK(told().empty());
}
