// New characters.
#include "core/game/character.h"

#include <doctest/doctest.h>

#include <algorithm>
#include <memory>
#include <optional>
#include <string>
#include <vector>

#include "core/game/skills.h"
#include "core/log.h"
#include "l10n/dictionary.h"
#include "russian.h"
#include "test_host.h"

using namespace ors::core;
using namespace ors::tests;

namespace {

using Names = std::vector<std::string>;

const World& eternia() {
    static const std::vector<World> worlds = load_worlds(original_files());
    return worlds.front();
}
const Kingdom& kingdom(std::string_view name) {
    return *std::find_if(eternia().kingdoms.begin(), eternia().kingdoms.end(),
                         [&](const Kingdom& kingdom) { return kingdom.character->name == name; });
}

struct Stage {
    TestHost host;
    GameFiles files{{}, [](const std::string&) { return std::optional<std::string>(); }};
    Game game{files, host, 1};
};

template <class T>
Names names(const Collection<T>& list) {
    Names result;
    for (const auto& element : list) {
        result.push_back(element->name);
    }
    return result;
}

std::vector<TriggerPtr> pick(const Kingdom& kingdom, const Names& wanted) {
    std::vector<TriggerPtr> skills;
    for (const TriggerPtr& skill : skills_of(kingdom)) {
        if (std::count(wanted.begin(), wanted.end(), skill->name) > 0) {
            skills.push_back(skill);
        }
    }
    return skills;
}

}  // namespace

TEST_CASE("names come from the part of the world") {
    vb::Random random(1);
    CHECK(make_name(random, eternia(), 0).empty());
    for (int set = 1; set <= 15; ++set) {
        Names some;
        for (int i = 0; i < 6; ++i) {
            some.push_back(make_name(random, eternia(), set));
            CHECK(some.back().size() >= 2);
        }
        std::string line;
        for (const std::string& name : some) {
            line += name + ", ";
        }
        MESSAGE(set << ": " << line);
    }
}

TEST_CASE("every name can be read in Russian") {
    const ors::l10n::Dictionary words = russian({"people"});
    const auto check = [&](const std::string& name) {
        CAPTURE(name);
        const auto person = words.name(name, "nom");
        REQUIRE(person);
        CHECK_FALSE(has_latin_letters(*person));
    };
    vb::Random random(7);
    for (int set = 1; set <= 14; ++set) {
        for (int i = 0; i < 1000; ++i) {
            check(make_name(random, eternia(), set));
        }
    }
    // A new character writes every word with a capital letter: "Urate The Dark".
    Stage world;
    for (int i = 0; i < 200; ++i) {
        const NewCharacter wanted{.name = make_name(random, eternia(), 10)};
        check(run(create_character(world.game, kingdom("Gaul"), wanted))->name);
    }
}

TEST_CASE("a new character keeps only the chosen skills") {
    Stage world;
    const Kingdom& gaul = kingdom("Gaul");
    const auto skills = skills_of(gaul);
    REQUIRE(skills.size() > 10);
    CHECK(std::is_sorted(skills.begin(), skills.end(),
                         [](const auto& a, const auto& b) { return a->name < b->name; }));

    NewCharacter wanted{.name = "жак  lе ёж",
                        .skills = pick(gaul, {"Bow", "Pick Locks"}),
                        .picture = gaul.pictures.at(1),
                        .male = false};
    const CreaturePtr hero = run(create_character(world.game, gaul, wanted));
    CHECK(hero->name == "Жак  Lе Ёж");
    CHECK(names(hero->triggers) == Names{"Bow", "Pick Locks"});
    CHECK(names(hero->items) == Names{"Bow", "Quiver", "Dagger", "Gold Piece"});
    CHECK(hero->money() == 100);
    CHECK(hero->skill_points == 60 - 25 - 5);
    CHECK(hero->picture() == "thief9.bmp");
    CHECK(hero->face_left == 33);
    CHECK_FALSE(hero->is(Creature::Male));
    CHECK_FALSE(hero->is(Creature::DmControlled));
    CHECK(world.host.dialogs.empty());

    // The template stays as it was.
    CHECK(gaul.character->triggers.size() > skills.size());
    CHECK(gaul.character->items.empty());
    CHECK(gaul.character->skill_points == 60);
}

TEST_CASE("scripts of 2.6.4 know the name of a new character") {
    Kingdom pits;
    pits.character = std::make_shared<Creature>();
    pits.character->name = "Miner";
    pits.character->skill_points = 50;
    add_script(pits.character->triggers, Event::PostNewCharacter,
               {statement(Op::DialogShow, {}, "DM|[CreatureNow.Name] is here.")});
    Stage world;
    const auto greeting = [&] {
        world.host.clear();
        const CreaturePtr hero = run(create_character(world.game, pits, {.name = "bor dug"}));
        CHECK(hero->name == "Bor Dug");
        CHECK(hero->skill_points == 50);
        REQUIRE(world.host.dialogs.size() == 1);
        return world.host.dialogs[0].text.english();
    };
    CHECK(greeting() == "Miner is here.");
    world.game.rules = community_rules();
    CHECK(greeting() == "Bor Dug is here.");
}

TEST_CASE("a ready party suits the tome") {
    Stage world;
    world.game.tome.party_size = 7;
    world.game.tome.party_average_level = 3;
    add_ready_characters(world.game.tome, eternia(), {}, world.game.random);
    REQUIRE(world.game.tome.creatures.size() == 7);
    for (const CreaturePtr& hero : world.game.tome.creatures) {
        std::string skills;
        for (const TriggerPtr& skill : hero->triggers) {
            if (const auto level = level_of(*skill)) {
                skills += skill->name + " " + std::to_string(*level) + ", ";
            }
        }
        MESSAGE(hero->name << ": " << skills << hero->skill_points << " points, "
                           << hero->item_in_hand()->name << ", health " << hero->hp << " of "
                           << hero->hp_max);
        CHECK(hero->level == 3);
        CHECK(hero->experience == 3000);
        CHECK(hero->hp == hero->hp_max);
        CHECK(hero->hp >= 33 + 20);
        CHECK(hero->skill_points >= 0);
        CHECK(hero->skill_points < 7);
        CHECK(hero->item_in_hand()->name != "Hand");
    }
}

TEST_CASE("a small ready party has a healer and a thief") {
    Stage world;
    world.game.tome.party_size = 3;
    add_ready_characters(world.game.tome, eternia(), {}, world.game.random);
    REQUIRE(world.game.tome.creatures.size() == 3);
    const auto knows = [&](const std::string& skill) {
        const auto& party = world.game.tome.creatures;
        return std::any_of(party.begin(), party.end(), [&](const CreaturePtr& hero) {
            return std::any_of(hero->triggers.begin(), hero->triggers.end(),
                               [&](const TriggerPtr& one) { return one->name == skill; });
        });
    };
    CHECK(knows("Healing Hands"));
    CHECK(knows("Pick Locks"));
    CHECK(knows("Backstab"));  // for one of the quests of The Land Beyond
}

TEST_CASE("ready characters take only free places and names") {
    Stage world;
    world.game.tome.party_size = 0;  // the same as five
    const CreaturePtr guide = world.game.tome.creatures.add();
    guide->name = "Guide";
    add_ready_characters(world.game.tome, eternia(), {}, world.game.random);
    CHECK(world.game.tome.creatures.size() == 5);
    CHECK(world.game.tome.creatures[0] == guide);
    const std::string first = world.game.tome.creatures[1]->name;

    Stage other;
    other.game.tome.party_size = 1;
    add_ready_characters(other.game.tome, eternia(), {}, other.game.random);
    CHECK(other.game.tome.creatures[0]->name == first);
    Stage third;
    third.game.tome.party_size = 1;
    add_ready_characters(third.game.tome, eternia(), {to_upper(first)}, third.game.random);
    CHECK(third.game.tome.creatures[0]->name != first);

    Stage large;
    large.game.tome.party_size = 20;
    add_ready_characters(large.game.tome, eternia(), {}, large.game.random);
    CHECK(large.game.tome.creatures.size() == 9);
}
