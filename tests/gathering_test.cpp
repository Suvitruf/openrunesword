#include "core/game/gathering.h"

#include <doctest/doctest.h>

#include <set>
#include <string>
#include <vector>

#include "test_host.h"

using namespace ors::core;
using namespace ors::tests;

namespace {

struct Stage {
    FilesInMemory files;
    Roster roster{files};
    Tome tome;
    Gathering gathering{tome, roster};
    vb::Random random{1};

    explicit Stage(int places) { tome.party_size = places; }

    CreaturePtr add_character(const std::string& name) {
        Creature character;
        character.name = name;
        character.set(Creature::DmControlled, false);
        REQUIRE(roster.save(character));
        return roster.find(name);
    }
    std::vector<std::string> available() const {
        std::vector<std::string> names;
        for (const CreaturePtr& creature : gathering.available()) {
            names.push_back(creature->name);
        }
        return names;
    }
    std::vector<std::string> party() const {
        std::vector<std::string> names;
        for (const CreaturePtr& creature : tome.creatures) {
            names.push_back(creature->name);
        }
        return names;
    }
};
using Names = std::vector<std::string>;

}  // namespace

TEST_CASE("characters go from the roster to the party and back") {
    Stage stage(2);
    Gathering& gathering = stage.gathering;
    const CreaturePtr nira = stage.add_character("Nira");
    const CreaturePtr argos = stage.add_character("Argos");
    const CreaturePtr tom = stage.add_character("Tom");
    CHECK(stage.available() == Names{"Argos", "Nira", "Tom"});
    CHECK_FALSE(gathering.can_start());

    CHECK(gathering.join(nira));
    CHECK(gathering.join(tom, 1));
    CHECK(gathering.can_start());
    CHECK(stage.party() == Names{"Nira", "Tom"});
    CHECK(stage.available() == Names{"Argos"});
    CHECK_FALSE(gathering.join(argos));  // there is no third place
    CHECK_FALSE(gathering.join(argos, 2));

    // One of them gives the place to another.
    CHECK(gathering.join(argos, 0));
    CHECK(stage.party() == Names{"Argos", "Tom"});
    CHECK(stage.available() == Names{"Nira"});

    // The party has copies.
    stage.tome.creatures[1]->level = 9;
    CHECK(stage.roster.find("Tom")->level == 1);
    CHECK(gathering.leave(stage.tome.creatures[1]));
    CHECK(stage.available() == Names{"Nira", "Tom"});

    CHECK(gathering.dismiss(stage.roster.find("Nira")));
    CHECK(stage.available() == Names{"Tom"});
    CHECK(stage.files.list("Roster") == Names{"Argos.rsc", "Tom.rsc"});
}

TEST_CASE("those who belong to the tome or are in another one stay where they are") {
    Stage stage(3);
    const CreaturePtr guide = add_hero(stage.tome, "Guide");
    guide->set(Creature::RequiredInTome, true);
    guide->set(Creature::DmControlled, true);
    const CreaturePtr nira = stage.add_character("Nira");
    Creature away = *stage.add_character("Argos");
    away.set_on_adventure(true);
    stage.roster.save(away);

    CHECK(stage.available() == Names{"Argos", "Nira"});
    CHECK_FALSE(stage.gathering.join(stage.roster.find("Argos")));
    CHECK_FALSE(stage.gathering.join(nira, 0));
    CHECK_FALSE(stage.gathering.leave(guide));
    CHECK_FALSE(stage.gathering.can_start());  // the guide does not obey the player
    CHECK(stage.gathering.join(nira));
    CHECK(stage.gathering.can_start());
}

TEST_CASE("ready characters fill free places") {
    Stage stage(9);
    const std::vector<World> worlds = load_worlds(original_files());
    REQUIRE(!worlds.empty());
    stage.tome.party_average_level = 2;
    CHECK(stage.gathering.join(stage.add_character("Nira")));
    CHECK(stage.gathering.add_ready(worlds.front(), stage.random));
    CHECK_FALSE(stage.gathering.add_ready(worlds.front(), stage.random));
    REQUIRE(stage.tome.creatures.size() == 9);
    std::set<std::string> looks;
    for (const CreaturePtr& member : stage.tome.creatures) {
        looks.insert(member->picture() + std::to_string(member->face_left));
    }
    CHECK(looks.size() == 9);
    CHECK(stage.files.list("Roster") == Names{"Nira.rsc"});

    // One leaves, but can come back until the window is closed.
    const CreaturePtr ready = stage.tome.creatures[4];
    CHECK(stage.gathering.leave(ready));
    CHECK(stage.available() == Names{ready->name});
    CHECK(stage.gathering.join(ready));
    CHECK(stage.available().empty());
    CHECK(stage.gathering.leave(stage.tome.creatures[8]));
    CHECK(stage.gathering.dismiss(stage.gathering.available().front()));
    CHECK(stage.available().empty());

    // The new one is not a twin of somebody else.
    CHECK(stage.gathering.add_ready(worlds.front(), stage.random));
    looks.clear();
    for (const CreaturePtr& member : stage.tome.creatures) {
        looks.insert(member->picture() + std::to_string(member->face_left));
    }
    CHECK(looks.size() == 9);
}
