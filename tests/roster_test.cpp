#include "core/game/roster.h"

#include <doctest/doctest.h>

#include <algorithm>
#include <string>
#include <vector>

#include "core/game/travel.h"
#include "core/model/file_format.h"
#include "test_host.h"

using namespace ors::core;
using namespace ors::tests;

namespace {

Creature character(const std::string& name, int level = 1) {
    Creature result;
    result.name = name;
    result.level = level;
    result.set(Creature::DmControlled, false);
    return result;
}

std::vector<std::string> names_in(const Roster& roster) {
    std::vector<std::string> names;
    for (const CreaturePtr& creature : roster.characters()) {
        names.push_back(creature->name);
    }
    return names;
}

/// A tome with the party from the roster.
Tome tome_for(const Roster& roster) {
    Tome tome;
    for (const CreaturePtr& creature : roster.characters()) {
        tome.creatures.append(std::make_shared<Creature>(*creature));
    }
    return tome;
}

}  // namespace

TEST_CASE("names of files are allowed on every system") {
    CHECK(file_name_for("Nira the Red") == "Nira the Red");
    CHECK(file_name_for("Нира") == "Нира");
    CHECK(file_name_for("Who? <me>") == "Who_ _me_");
    CHECK(file_name_for("../\\up") ==
          ".._"
          "_up");
    CHECK(file_name_for("Con") == "_Con");
    CHECK(file_name_for("lpt1.x") == "_lpt1.x");
    CHECK(file_name_for("Conan") == "Conan");
    CHECK(file_name_for("") == "_");
}

TEST_CASE("the roster keeps characters in files") {
    FilesInMemory files;
    {
        Roster roster(files);
        CHECK(roster.characters().empty());
        CHECK(roster.save(character("nira")));
        CHECK(roster.save(character("Барон Атетра", 3)));
        CHECK(roster.save(character("Argos")));
        CHECK(names_in(roster) == std::vector<std::string>{"Argos", "nira", "Барон Атетра"});
    }
    CHECK(files.list("Roster") ==
          std::vector<std::string>{"Argos.rsc", "nira.rsc", "Барон Атетра.rsc"});

    Roster roster(files);
    CHECK(names_in(roster) == std::vector<std::string>{"Argos", "nira", "Барон Атетра"});
    REQUIRE(roster.find("барон атетра"));
    CHECK(roster.find("барон атетра")->level == 3);
    CHECK_FALSE(roster.find("Tom"));

    // The name in another case is the same character, and its file stays.
    CHECK(roster.save(character("Nira", 5)));
    CHECK(files.list("Roster").size() == 3);
    CHECK(Roster(files).find("nira")->level == 5);

    CHECK(roster.remove("NIRA"));
    CHECK_FALSE(roster.remove("Nira"));
    CHECK(names_in(Roster(files)) == std::vector<std::string>{"Argos", "Барон Атетра"});
}

TEST_CASE("a file of the roster is never taken from another character") {
    FilesInMemory files;
    Roster(files).save(character("Tom"));
    files.write("Roster/NIRA.rsc", *files.read("Roster/Tom.rsc"));
    files.remove("Roster/Tom.rsc");
    files.write("Roster/broken.rsc", "nothing useful");
    files.write("Roster/readme.txt", "");

    Roster roster(files);
    CHECK(names_in(roster) == std::vector<std::string>{"Tom"});
    CHECK(roster.save(character("Nira")));
    CHECK(roster.save(character("Who?")));
    CHECK(roster.save(character("Who:")));
    CHECK(names_in(Roster(files)) == std::vector<std::string>{"Nira", "Tom", "Who:", "Who?"});
}

TEST_CASE("characters are away while they are in a tome") {
    FilesInMemory files;
    Roster roster(files);
    roster.save(character("Nira"));
    roster.save(character("Argos"));
    Tome tome = tome_for(roster);
    add_hero(tome, "Volunteer");
    const CreaturePtr guide = add_hero(tome, "Guide");
    guide->set(Creature::RequiredInTome, true);

    send_out(roster, tome);
    CHECK(names_in(roster) == std::vector<std::string>{"Argos", "Nira"});
    CHECK(Roster(files).find("Nira")->on_adventure());
    CHECK(tome.creatures[2]->on_adventure());
    CHECK_FALSE(guide->on_adventure());

    for (const CreaturePtr& creature : tome.creatures) {
        creature->level = 7;
    }
    CHECK(bring_back(roster, tome));
    CHECK(names_in(roster) == std::vector<std::string>{"Argos", "Nira", "Volunteer"});
    for (const CreaturePtr& creature : Roster(files).characters()) {
        CHECK(creature->level == 7);
        CHECK_FALSE(creature->on_adventure());
    }
    REQUIRE(tome.creatures.size() == 1);
    CHECK(tome.creatures[0] == guide);
}

TEST_CASE("a character that was called back does not lose anything") {
    FilesInMemory files;
    Roster roster(files);
    roster.save(character("Nira", 2));
    Tome tome = tome_for(roster);
    send_out(roster, tome);
    tome.creatures[0]->level = 4;

    CHECK_FALSE(release(roster, "Tom"));
    CHECK(release(roster, "Nira"));
    CHECK_FALSE(roster.find("Nira")->on_adventure());
    CHECK(roster.find("Nira")->level == 2);

    // The tome still has the other one.
    CHECK(bring_back(roster, tome));
    CHECK(roster.find("Nira")->level == 2);
    REQUIRE(roster.find("Nira 2"));
    CHECK(roster.find("Nira 2")->level == 4);
}

TEST_CASE("a tome sends the party out and lets it go") {
    const GameFiles files = original_files();
    TestHost host;
    FilesInMemory player_files;
    Roster(player_files).save(character("Nira"));

    Game game(files, host, 1);
    game.player_files = &player_files;
    game.tome_folder = "Tomes/The Hunt";
    game.tome =
        *from_bytes<Tome>(read_file(original_data() / "Tomes/The Hunt/The Hunt.tom")).object;
    game.tome.creatures.append(std::make_shared<Creature>(*Roster(player_files).find("Nira")));
    run(start_tome(game));
    CHECK(Roster(player_files).find("Nira")->on_adventure());

    game.tome.creatures[0]->experience = 700;
    run(go_to_map(game, {}));
    CHECK(game.state == Game::State::LeftTome);
    CHECK_FALSE(Roster(player_files).find("Nira")->on_adventure());
    CHECK(Roster(player_files).find("Nira")->experience == 700);
    CHECK(game.tome.creatures.empty());
}
