// The dead by the rules of 2.6.4: their bodies, healers who bring them back, and deeds.
#include "core/game/bodies.h"

#include <doctest/doctest.h>

#include <algorithm>
#include <cstddef>
#include <filesystem>
#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "camp.h"
#include "core/game/battle.h"
#include "core/game/combat.h"
#include "core/game/encounter.h"
#include "core/game/examine.h"
#include "core/game/experience.h"
#include "core/game/search.h"
#include "core/game/travel.h"
#include "core/game/turn.h"
#include "core/model/file_format.h"
#include "core/script/interpreter.h"
#include "core/script/variables.h"

using namespace ors::core;
using namespace ors::core::script;
using namespace ors::tests;

namespace {

using Names = std::vector<std::string>;

/// The camp by the rules of 2.6.4. Nobody acts without an order.
struct Graveyard : Camp {
    Graveyard() {
        game.rules = community_rules();
        for (const auto& creature : {borak, nira, goblin, orc}) {
            creature->set(Creature::DmControlled, false);
        }
        nira->pictures = "nira.bmp|face.bmp|tomb.bmp";
        const auto sword = add_thing(nira, "Sword", 7, 3);
        sword->set_ready(true);
        add_thing(nira, "Rope", 20, 10);
        game.tome.cycle = 22;
        game.tome.moon = 3;
        game.tome.year = 1000;
    }

    static ItemPtr add_thing(const CreaturePtr& creature, const char* name, int weight, int bulk) {
        const auto item = creature->items.add();
        item->name = name;
        item->own_weight = weight;
        item->own_bulk = bulk;
        return item;
    }
    void start() {
        run(start_battle(game));
        REQUIRE(game.in_combat());
        host.clear();
    }
    /// One creature kills another one.
    void kill(const CreaturePtr& killer, const CreaturePtr& target) {
        game.active = killer;
        run(apply_damage(game, target, 1000));
    }
    Names things() const {
        Names names;
        for (const ItemPtr& item : game.encounter->items) {
            names.push_back(item->name);
        }
        return names;
    }
    ItemPtr thing(const std::string& name) const {
        for (const ItemPtr& item : game.encounter->items) {
            if (item->name == name) {
                return item;
            }
        }
        FAIL("There is no " << name);
        return nullptr;
    }
};

Names names_of(const Collection<Item>& items) {
    Names names;
    for (const ItemPtr& item : items) {
        names.push_back(item->name + (item->is_ready() ? " (worn)" : ""));
    }
    return names;
}

/// Whoever is not here now.
bool is_away(const Collection<Creature>& creatures, const CreaturePtr& creature) {
    return !creatures.contains(creature);
}

}  // namespace

TEST_CASE("a hero who falls in a battle is a body when the round is over") {
    Graveyard camp;
    Game& game = camp.game;
    camp.start();
    const int strength = camp.nira->strength;
    camp.nira->strength_bonus = 4;
    camp.kill(camp.goblin, camp.nira);
    CHECK(camp.nira->infos.killed_by == "a Goblin");
    CHECK(camp.nira->infos.died_on == "22nd day of the 3rd moon of the year 1000");
    CHECK(camp.nira->infos.deaths == 1);
    CHECK(camp.things().empty());

    run(pass_turn(game));
    CHECK(is_away(game.tome.creatures, camp.nira));
    REQUIRE(camp.things() == Names{"Dead body of Nira"});
    const ItemPtr body = game.encounter->items[0];
    CHECK(names_of(body->items) == Names{"Sword", "Rope"});
    CHECK(body->capacity == 14);
    CHECK(body->bulk() == 13);
    // 18 to 25 for every step of the size, and the things weigh twice as much.
    CHECK(body->own_weight >= 27 + 18 * 3);
    CHECK(body->own_weight <= 27 + 25 * 3);
    CHECK(body->weight() == body->own_weight + 27);
    CHECK(body->size() == BodySize::Medium);
    CHECK(body->picture == "Dead body.bmp");  // there are no files here at all
    CHECK(body->comments ==
          "This is the dead body of Nira, killed by a Goblin on the fateful 22nd day of the 3rd "
          "moon of the year 1000.");

    const CreaturePtr inside = find_dead_in(*body);
    REQUIRE(inside);
    CHECK(inside->name == "Nira");
    CHECK(inside->portrait() == "face.bmp");
    CHECK(inside->strength == strength);
    CHECK(inside->strength_bonus == 0);
    CHECK_FALSE(inside->is_alive());
    CHECK(names_of(inside->items) == Names{"Sword", "Rope"});
}

TEST_CASE("the player reads who has died, when and how") {
    Creature dead;
    dead.name = "Nira";
    const auto phrase = [&] { return describe_body(dead).text; };
    CHECK(phrase() == "body.unknown");
    dead.record().died_on = "1st day of the 11th moon of the year 7";
    CHECK(phrase() == "body.dated");
    dead.record().killed_by = "an Orc";
    const Message message = describe_body(dead);
    CHECK(message.text == "body.killed");
    const auto value = [&](const char* name) {
        for (const Message::Value& candidate : message.values) {
            if (candidate.name == name) {
                return candidate.value;
            }
        }
        return decltype(Message::Value::value)();
    };
    CHECK(value("name") == decltype(Message::Value::value)("Nira"));
    CHECK(value("killer") == decltype(Message::Value::value)("Orc"));
    CHECK(value("day") == decltype(Message::Value::value)(1));
    CHECK(value("moon") == decltype(Message::Value::value)(11));
    CHECK(value("year") == decltype(Message::Value::value)(7));

    // The body in the window of a thing
    Graveyard camp;
    camp.nira->hp = 0;
    run(pass_turn(camp.game));
    run(examine_item(camp.game, camp.thing("Dead body of Nira"), /*can_use=*/true));
    REQUIRE(!camp.host.dialogs.empty());
    CHECK(camp.host.dialogs.front().text.text == "body.unknown");
}

TEST_CASE("enemies are creatures until the battle is won, then only bodies are left") {
    Graveyard camp;
    Game& game = camp.game;
    camp.goblin->experience = 100;
    camp.goblin->set(Creature::Male, true);
    camp.orc->experience = 60;
    Graveyard::add_thing(camp.goblin, "Club", 5, 5);
    camp.start();
    camp.kill(camp.borak, camp.goblin);
    CHECK(camp.borak->infos.kills == 1);
    CHECK_FALSE(is_away(game.encounter->creatures, camp.goblin));
    run(pass_turn(game));
    CHECK_FALSE(is_away(game.encounter->creatures, camp.goblin));
    CHECK(camp.things().empty());

    camp.kill(camp.nira, camp.orc);
    run(next_turn(game));
    REQUIRE_FALSE(game.in_combat());
    CHECK(game.encounter->creatures.empty());
    CHECK(camp.things() == Names{"Dead body of Goblin", "Dead body of Orc"});
    CHECK(camp.borak->experience == 80);
    CHECK(camp.borak->infos.record_xp == 80);
    CHECK(camp.borak->infos.battles == 1);
    CHECK(camp.nira->infos.kills == 1);
    CHECK(camp.host.looks_at_ground == 1);

    // The things of the dead stay in their bodies.
    run(search_here(game));
    CHECK(camp.things().size() == 2);
    CHECK(names_of(camp.thing("Dead body of Goblin")->items) == Names{"Club"});
}

TEST_CASE("those who died in a battle that the party has left are bodies too") {
    Graveyard camp;
    Game& game = camp.game;
    camp.goblin->experience = 100;
    camp.start();
    camp.kill(camp.borak, camp.goblin);
    flee_from_battle(game);
    REQUIRE_FALSE(game.in_combat());
    CHECK(is_away(game.encounter->creatures, camp.goblin));
    CHECK_FALSE(is_away(game.encounter->creatures, camp.orc));
    CHECK(camp.things() == Names{"Dead body of Goblin"});
    CHECK(camp.borak->experience == 0);
}

TEST_CASE("whoever is killed by a script is a body from the next turn on") {
    Graveyard camp;
    Game& game = camp.game;
    game.globals.creature_now = camp.nira;
    game.globals.creature_target = camp.orc;
    constexpr int health = 23;
    const auto script =
        add_script(game.tome.triggers, Event::PostTurnCycle,
                   {statement(Op::Let, {CreatureContext, health, 0, NegativeContext, 5}),
                    statement(Op::Let, {CreatureContext + 4, health, 0, NegativeContext, 1})});
    run(fire_trigger(game, triggers_of(game.tome), script));
    game.tome.triggers.clear();
    REQUIRE_FALSE(camp.nira->is_alive());
    CHECK(camp.nira->infos.killed_by.empty());
    CHECK(camp.nira->infos.died_on == "22nd day of the 3rd moon of the year 1000");

    game.active = camp.nira;
    run(pass_turn(game));
    CHECK(is_away(game.tome.creatures, camp.nira));
    CHECK(is_away(game.encounter->creatures, camp.orc));
    CHECK(game.active == camp.borak);
    CHECK(game.state == Game::State::Playing);
    CHECK(camp.things() == Names{"Dead body of Nira", "Dead body of Orc"});

    camp.borak->hp = 0;
    camp.host.clear();
    run(pass_turn(game));
    CHECK(game.state == Game::State::PartyDied);
    REQUIRE(camp.host.dialogs.size() == 1);
    CHECK(camp.host.dialogs[0].text.text == "battle.party_died");
}

TEST_CASE("a party that has died on the way does not come to the next encounter") {
    Graveyard camp;
    Game& game = camp.game;
    game.options.fast_move = true;
    game.tome.map_x = 5;
    game.tome.map_y = 3;
    game.encounter = std::make_shared<Encounter>();
    game.step_points = 9;
    REQUIRE(game.map->encounter_at(4, 3) == camp.encounter);
    go_to_cell(game, {4, 3});
    REQUIRE(game.walk.moving);
    camp.borak->hp = 0;
    camp.nira->hp = -3;
    run(take_step(game));
    CHECK(game.state == Game::State::PartyDied);
    CHECK(game.encounter != camp.encounter);
    CHECK_FALSE(game.in_combat());
    REQUIRE(camp.host.dialogs.size() == 1);
    CHECK(camp.host.dialogs[0].text.text == "battle.party_died");
    // The bodies lie on the cell of the encounter that the party has just stepped on.
    CHECK(camp.encounter->items.size() == 2);

    // The rest of a script cannot begin a battle any more.
    game.encounter = camp.encounter;
    run(start_battle(game));
    CHECK_FALSE(game.in_combat());
}

TEST_CASE("the dead of the tome are bodies as soon as the party comes") {
    Graveyard camp;
    camp.orc->hp = 0;
    run(enter_encounter(camp.game));
    CHECK(is_away(camp.encounter->creatures, camp.orc));
    CHECK(camp.things() == Names{"Dead body of Orc"});
}

TEST_CASE("a body stays on the map where there was no encounter") {
    Graveyard camp;
    Game& game = camp.game;
    game.tome.map_x = 5;
    game.tome.map_y = 6;
    game.encounter = std::make_shared<Encounter>();
    const auto rat = game.encounter->creatures.add();
    rat->name = "Rat";
    camp.nira->hp = 0;
    run(pass_turn(game));
    const auto here = game.map->encounter_at(5, 6);
    REQUIRE(here);
    CHECK(here == game.encounter);
    CHECK(here->name == "Encounter2");
    CHECK(camp.things() == Names{"Dead body of Nira"});
    CHECK(here->items[0]->map_x == 5);
    CHECK(here->items[0]->map_y == 6);
    // Whoever was here before is here now too.
    CHECK(here->creatures.contains(rat));
    CHECK(rat->map_x == 5);
    CHECK(rat->map_y == 6);

    // On the way into another encounter the body falls there.
    game.encounter = std::make_shared<Encounter>();
    game.tome.map_x = 3;
    game.tome.map_y = 3;
    camp.add_member("Vera")->hp = 0;
    run(pass_turn(game));
    REQUIRE(camp.encounter->items.size() == 1);
    CHECK(camp.encounter->items[0]->name == "Dead body of Vera");
}

TEST_CASE("whoever has been raised for some turns does not leave the party") {
    Graveyard camp;
    Game& game = camp.game;
    camp.nira->hp = 0;
    // Such triggers run although their owner is dead, others do not.
    const auto limit = add_sound(camp.nira->triggers, Event::PreTurn, "tick");
    limit->name = "Limited duration";
    limit->set(Trigger::Timed, true);
    limit->set(Trigger::DeadToo, true);
    limit->turns = 3;
    add_sound(camp.nira->triggers, Event::PreTurn, "breath");
    run(pass_turn(game));
    CHECK_FALSE(is_away(game.tome.creatures, camp.nira));
    CHECK(camp.host.sounds == Names{"tick"});
    run(pass_turn(game));
    run(pass_turn(game));
    CHECK(camp.nira->triggers.size() == 1);
    CHECK_FALSE(is_away(game.tome.creatures, camp.nira));
    run(pass_turn(game));
    CHECK(is_away(game.tome.creatures, camp.nira));
}

TEST_CASE("a creature counts its battles and blows") {
    Graveyard camp;
    Game& game = camp.game;
    camp.goblin->hp = camp.goblin->hp_max = 10'000;
    camp.start();
    CHECK(camp.borak->infos.battles == 1);
    game.active = camp.borak;
    int hits = 0;
    int best = 0;
    constexpr int blows = 60;
    for (int i = 0; i < blows; ++i) {
        game.globals.creature_target = camp.goblin;
        if (run(roll_attack(game, 1, 0))) {
            ++hits;
            best = std::max(best, run(roll_damage(game, {.dice = Dice::from_code(9), .style = 1})));
        }
    }
    CHECK(hits > 5);
    CHECK(camp.borak->infos.hits == hits);
    CHECK(camp.borak->infos.misses == blows - hits);
    CHECK(camp.borak->infos.record_damage == best);

    // The file of 2.6.4 has a place for it, that of 2004 has none.
    camp.borak->record().killed_by = "a Rat";
    const auto loaded = from_bytes<Creature>(to_bytes(*camp.borak)).object;
    REQUIRE(loaded);
    CHECK(loaded->infos.hits == hits);
    CHECK(loaded->infos.killed_by == "a Rat");
    CHECK(camp.orc->version == 0);
}

TEST_CASE("the rules of 2004 leave the dead where they are and count nothing") {
    Graveyard camp;
    Game& game = camp.game;
    game.rules = {};
    Graveyard::add_thing(camp.goblin, "Club", 5, 5);
    camp.start();
    camp.kill(camp.borak, camp.goblin);
    camp.kill(camp.goblin, camp.nira);
    run(pass_turn(game));
    CHECK_FALSE(is_away(game.tome.creatures, camp.nira));
    camp.kill(camp.borak, camp.orc);
    run(next_turn(game));
    REQUIRE_FALSE(game.in_combat());
    CHECK_FALSE(is_away(game.tome.creatures, camp.nira));
    CHECK(game.encounter->creatures.size() == 2);
    run(search_here(game));
    CHECK(camp.things() == Names{"Club"});
    CHECK(camp.borak->version == 0);
    CHECK(camp.borak->infos.kills == 0);
}

TEST_CASE("a level gives what the file of the world says") {
    Graveyard camp;
    Game& game = camp.game;
    game.rules.skill_points_per_level = 12;
    game.rules.hp_per_level = 7;  // in two halves of 3.5, each of them is rounded to 4
    camp.borak->will = 10;
    camp.borak->hp = 5;
    run(award_creature(game, camp.borak, 3000));
    CHECK(camp.borak->level == 3);
    CHECK(camp.borak->skill_points == 24);
    CHECK(camp.borak->hp_max == 36);
    CHECK(camp.borak->hp == 20);              // not above the old maximum
    CHECK(camp.borak->extra_eternium == 36);  // the health by mistake
    CHECK(camp.borak->eternium == 20);
    CHECK(camp.borak->eternium_max(game.rules) == 40 + 3 + 36);
}

// ------------------------------------------------------------------------- Healers of 2.6.2

namespace {

/// The skill of a template in the file of the world.
TriggerPtr skill_of(const std::string& name) {
    const auto people =
        from_bytes<Tome>(read_file(community_data() / "Roster" / "Eternia" / "rune.tom")).object;
    REQUIRE(people);
    for (const CreaturePtr& creature : people->creatures) {
        for (const TriggerPtr& trigger : creature->triggers) {
            if (trigger->name == name) {
                return trigger;
            }
        }
    }
    FAIL("There is no " << name);
    return nullptr;
}

}  // namespace

TEST_CASE("a healer of 2.6.2 brings a hero back to life" * doctest::skip(!has_community_data())) {
    Graveyard camp;
    Game& game = camp.game;
    camp.start();
    camp.kill(camp.goblin, camp.nira);
    run(pass_turn(game));
    game.battle = nullptr;
    const ItemPtr body = camp.thing("Dead body of Nira");
    camp.borak->items.add()->copy_from(*body);  // Borak takes it
    game.encounter->items.clear();
    find_dead_in(*camp.borak->items[0])->hp = -2;  // more than that is too much for a beginner

    const auto skill = camp.borak->triggers.add();
    skill->copy_from(*skill_of("Revive"));
    camp.borak->level = 8;
    game.active = camp.borak;
    game.globals.creature_now = camp.borak;
    // The script asks who carries the body.
    camp.host.creature = [&](const std::vector<CreaturePtr>& list) {
        return std::find(list.begin(), list.end(), camp.borak) == list.end() ? nullptr : camp.borak;
    };
    run(fire_trigger(game, triggers_of(camp.borak), skill));
    REQUIRE(game.tome.creatures.size() == 2);
    const CreaturePtr nira = game.tome.creatures[1];
    CHECK(nira->name == "Nira");
    CHECK(nira->hp == 1);
    CHECK(nira->portrait() == "face.bmp");
    CHECK(names_of(nira->items) == Names{"Sword", "Rope"});
    CHECK(nira->infos.killed_by == "a Goblin");
    CHECK(camp.borak->items.empty());
    run(pass_turn(game));
    CHECK_FALSE(is_away(game.tome.creatures, nira));
}

namespace {

/// What a healer in a temple of 2.6.2 does. He is the same person in four tomes.
TriggerPtr service_of_healer() {
    const std::filesystem::path file =
        community_data() / "Tomes" / "Eternia" / "The Hunt" / "The Hunt1.rsa";
    const auto area = from_bytes<Plot>(read_file(file)).object;
    REQUIRE(area);
    for (const auto& map : area->maps) {
        for (const auto& encounter : map->encounters) {
            for (const auto& creature : encounter->creatures) {
                for (const auto& conversation : creature->conversations) {
                    for (const auto& topic : conversation->topics) {
                        for (const TriggerPtr& trigger : topic->triggers) {
                            if (trigger->name == "Choose character") {
                                return trigger;
                            }
                        }
                    }
                }
            }
        }
    }
    FAIL("There is no healer");
    return nullptr;
}

}  // namespace

TEST_CASE("healers in the tomes of 2.6.2 raise the dead, but the dead have to pay" *
          doctest::skip(!has_community_data())) {
    Graveyard camp;
    Game& game = camp.game;
    camp.start();
    camp.kill(camp.goblin, camp.nira);
    run(pass_turn(game));
    game.battle = nullptr;
    const ItemPtr body = camp.borak->items.add();
    body->copy_from(*camp.thing("Dead body of Nira"));
    game.encounter->items.clear();

    const auto service = camp.orc->triggers.add();
    service->copy_from(*service_of_healer());
    game.active = camp.borak;
    game.globals.creature_now = camp.borak;
    game.globals.creature_target = camp.orc;
    // Only the dead, and yes.
    camp.host.decide = [](const Dialog& dialog) {
        Answer answer{.button = dialog.buttons.front()};
        for (std::size_t i = 0; i < dialog.replies.size(); ++i) {
            const std::string reply = dialog.replies[i].english();
            if (reply == "Dead body of Nira" || reply == "Yes") {
                answer.reply = static_cast<int>(i);
            }
        }
        return answer;
    };
    const auto ask = [&] {
        camp.host.dialogs.clear();
        run(fire_trigger(game, triggers_of(camp.orc), service));
        return camp.host.dialogs.back().text.english();
    };
    CHECK(ask() == "The body doesn't have the 5000 gold pieces.");
    CHECK(game.tome.creatures.size() == 1);
    CHECK(camp.borak->items.contains(body));

    Creature purse;
    purse.set_money(6000, game.rules);
    body->items.add()->copy_from(*purse.items[0]);
    CHECK(ask() == "Welcome back among the living, Nira.");
    REQUIRE(game.tome.creatures.size() == 2);
    const CreaturePtr nira = game.tome.creatures[1];
    CHECK(nira->hp == 1);
    CHECK(nira->money() == 1000);
    CHECK(camp.borak->items.empty());
    // The first attempt has only copied her things.
    CHECK(names_of(nira->items) == Names{"Sword", "Rope", "Gold piece"});
    run(pass_turn(game));
    CHECK(game.tome.creatures.contains(nira));
}
