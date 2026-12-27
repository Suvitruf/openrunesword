// Tomes in the folder of the player: from the wizard, from the editor and from other people.
#include <doctest/doctest.h>

#include <algorithm>
#include <memory>
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>
#include <vector>

#include "core/game/saves.h"
#include "core/game/tomes.h"
#include "core/model/children.h"
#include "session.h"
#include "small_world.h"

using namespace ors::core;
using namespace ors::tests;

namespace {

using Names = std::vector<std::string>;

void put(PlayerFiles& files, const Contents& contents) {
    for (const auto& [name, bytes] : contents) {
        files.write(name, bytes);
    }
}

Names names_of(const std::vector<TomeFile>& tomes) {
    Names names;
    for (const TomeFile& tome : tomes) {
        names.push_back(tome.folder + " | " + tome.tome->name);
    }
    return names;
}

/// All files of the player that the game keeps for tomes, characters and saved games.
Names all_files(const PlayerFiles& files) {
    Names names;
    for (const char* folder : {"Community", "Interrupted", "Roster", "Saves", "Tomes", "World"}) {
        for (const std::string& name : files.list(folder)) {
            names.push_back(std::string(folder) + "/" + name);
        }
    }
    return names;
}

/// The Hunt in the folder of the player, as somebody has copied it from the game.
TomeFile copied_hunt(PlayerFiles& own) {
    const GameFiles& files = files_of_2004();
    for (const char* name : {"The Hunt.tom", "The Hunt1.rsa"}) {
        own.write("Tomes/My Hunt/" + std::string(name),
                  *files.read("Tomes/The Hunt/" + std::string(name)));
    }
    std::vector<TomeFile> tomes = list_own_tomes(own, "Roster");
    REQUIRE(tomes.size() == 1);
    return std::move(tomes[0]);
}

/// How often the scripts of the first area and of the tome have this text.
int count_texts(const Tome& tome, std::string_view text) {
    int count = 0;
    const auto look = [&](const Trigger& trigger) {
        count +=
            static_cast<int>(std::ranges::count(trigger.statements, text, [](const Statement& one) {
                return std::string_view(one.text);
            }));
    };
    visit_all(tome, [&]<class T>(const T& object) {
        if constexpr (std::is_same_v<T, Trigger>) {
            look(object);
        }
    });
    return count;
}

}  // namespace

TEST_CASE("Tomes of the player lie on a shelf or one step deeper") {
    FilesInMemory own;
    put(own, small_tome("Tomes/Beach", "Beach"));
    put(own, small_tome("Tomes", "Alone"));
    put(own, small_tome("Tomes/Old/Deep", "Deep"));
    put(own, small_tome("Community/Tomes/Ore/Cave", "Cave"));
    own.write("Tomes/Beach/crab.bmp", "a picture");
    own.write("Tomes/Bad/Bad.tom", "not a tome");
    Tome tome;
    tome.name = "Another";
    REQUIRE(keep_own_tome(own, "Roster", tome, /*time=*/1'800'000'000));

    const std::vector<TomeFile> tomes = list_own_tomes(own, "Roster");
    CHECK(names_of(tomes) ==
          Names{"Tomes | Alone", "Tomes/1800000000 | Another", "Tomes/Beach | Beach"});
    CHECK(std::ranges::all_of(tomes, &TomeFile::is_own));
    // Only the game knows when it has made a tome.
    CHECK(tomes[0].created == 0);
    CHECK(tomes[1].created == 1'800'000'000);
    CHECK(tomes[2].created == 0);
    CHECK(names_of(list_own_tomes(own, "Community/Roster/Ore")) ==
          Names{"Community/Tomes/Ore/Cave | Cave"});

    SUBCASE("and a deleted one leaves the others there") {
        delete_own_tome(own, tomes[0]);
        delete_own_tome(own, tomes[2]);
        CHECK(names_of(list_own_tomes(own, "Roster")) == Names{"Tomes/1800000000 | Another"});
        CHECK(own.list("Tomes/Beach").empty());
        CHECK(own.list("Tomes/Old").size() == 2);
        CHECK(own.list("Community").size() == 2);
    }
    SUBCASE("and two in one folder do not take the pictures of each other") {
        put(own, small_tome("Tomes/Beach", "Dune"));
        delete_own_tome(own, tomes[2]);
        CHECK(own.list("Tomes/Beach") == Names{"Dune.tom", "Dune1.rsa", "crab.bmp"});
    }
}

TEST_CASE("A saved game waits for its tome and for its world") {
    FilesInMemory own;
    const auto is_here = [&](const GameFiles& game, const std::string& folder,
                             const std::string& file) {
        GameFiles files = game;
        add_own_tomes(files, own);
        return is_at_hand(files, {.folder = folder, .file = file});
    };
    const GameFiles ore = files_of(small_world());
    CHECK(is_here(files_of_2004(), "Tomes/The Hunt", "The Hunt.tom"));
    CHECK_FALSE(is_here(files_of_2004(), "Tomes/Beach", "Beach.tom"));
    CHECK_FALSE(is_here(ore, "Community/Tomes/Ore/Cave", "Cave.tom"));
    put(own, small_tome("Tomes/Beach", "Beach"));
    put(own, small_tome("Community/Tomes/Ore/Cave", "Cave"));
    CHECK(is_here(files_of_2004(), "Tomes/Beach", "Beach.tom"));
    CHECK(is_here(ore, "Community/Tomes/Ore/Cave", "Cave.tom"));
    CHECK_FALSE(is_here(files_of_2004(), "Community/Tomes/Ore/Cave", "Cave.tom"));
}

TEST_CASE("A tome that is made out of another one has a game of its own") {
    FilesInMemory own;
    const TomeFile original = original_tome("The Hunt");
    const TomeFile copied = copied_hunt(own);
    CHECK(copied.file == original.file);
    CHECK_FALSE(is_same_tome(copied, original));
    for (const auto& [file, hero] : {std::pair(original, "Nira"), std::pair(copied, "Sorrel")}) {
        Session session(own, {file.folder, file.file, open_tome(own, file)});
        session.game.tome.creatures.add()->name = hero;
        REQUIRE(keep_copy(session.game));
    }
    CHECK(find_copy(own, original)->creatures[0]->name == "Nira");
    CHECK(find_copy(own, copied)->creatures[0]->name == "Sorrel");
    reset_tome(own, copied);
    CHECK_FALSE(find_copy(own, copied));
    CHECK(find_copy(own, original));
}

TEST_CASE("A tome that its author has changed begins anew") {
    FilesInMemory own;
    put(own, small_tome("Tomes/Beach", "Beach"));
    const TomeFile beach = list_own_tomes(own, "Roster")[0];
    Session session(own, {beach.folder, beach.file, open_tome(own, beach)});
    session.game.tome.creatures.add()->name = "Nira";

    SUBCASE("if nobody is inside") {
        REQUIRE(keep_copy(session.game));
        renew_tome(own, beach);
        CHECK_FALSE(find_copy(own, beach));
    }
    SUBCASE("but the party that is inside goes on") {
        session.game.tome.set(Tome::OnAdventure, true);
        REQUIRE(keep_copy(session.game));
        renew_tome(own, beach);
        REQUIRE(find_copy(own, beach));
        CHECK(find_copy(own, beach)->creatures[0]->name == "Nira");
    }
    SUBCASE("and a damaged copy goes away too") {
        REQUIRE(keep_copy(session.game));
        own.write("World/Beach/Beach/Beach.tom", "nothing");
        renew_tome(own, beach);
        CHECK(own.list("World").empty());
    }
}

TEST_CASE("Only the files of the game itself are corrected") {
    FilesInMemory own;
    // the first text is in the tome, the second one in its area.
    const auto check = [&](TomeFile file, int wrong, int right) {
        Session session(own, std::move(file));
        REQUIRE(open_area(session.game, 1));
        const Tome& tome = session.game.tome;
        CHECK(count_texts(tome, "ummush") + count_texts(tome, "hornhit") == wrong);
        CHECK(count_texts(tome, "Ummush Skull") + count_texts(tome, "horn hit") == right);
    };
    int wrong = 0;
    int right = 0;
    {
        const auto tome = open_file<Tome>("", files_of_2004().read("Tomes/The Hunt/The Hunt.tom"));
        tome->areas[0]->plot =
            open_file<Plot>("", files_of_2004().read("Tomes/The Hunt/The Hunt1.rsa"));
        wrong = count_texts(*tome, "ummush") + count_texts(*tome, "hornhit");
        right = count_texts(*tome, "Ummush Skull") + count_texts(*tome, "horn hit");
        REQUIRE(wrong > 1);
    }
    check(copied_hunt(own), wrong, right);
    check(original_tome("The Hunt"), 0, right + wrong);
}

TEST_CASE("A trial of a tome changes nothing for the player") {
    auto disk = std::make_unique<FilesInMemory>();
    const PlayerFiles& real = *disk;
    disk->write("Roster/Nira.rsc", "as she was");
    disk->write("Community/Roster/Ore/Bor.rsc", "as he was");
    disk->write("World/Beach/Beach/Beach.tom", "a real adventure");
    disk->write("Interrupted/1/save.json", "another one");
    disk->write("Saves/1/save.json", "an old game");
    const Names before = all_files(real);
    TrialFiles files(std::move(disk));

    CHECK(all_files(files) == before);
    CHECK(files.read("Roster/Nira.rsc") == "as she was");
    files.write("Roster/Nira.rsc", "tired");
    files.write("Roster/Sorrel.rsc", "new");
    CHECK(files.remove("Community/Roster/Ore/Bor.rsc"));
    CHECK(files.remove("World/Beach/Beach/Beach.tom"));
    CHECK_FALSE(files.remove("World/Beach/Beach/Beach.tom"));
    files.write("Interrupted/2/save.json", "the trial");
    CHECK(files.remove("Interrupted/1/save.json"));
    // For the trial everything is as usual.
    CHECK(files.read("Roster/Nira.rsc") == "tired");
    CHECK(files.list("Roster") == Names{"Nira.rsc", "Sorrel.rsc"});
    CHECK_FALSE(files.read("World/Beach/Beach/Beach.tom"));
    CHECK(files.list("World").empty());
    CHECK(files.list("Community/Roster/Ore").empty());
    CHECK(files.list("Interrupted") == Names{"2/save.json"});
    files.write("World/Beach/Beach/Beach.tom", "begun again");
    CHECK(files.read("World/Beach/Beach/Beach.tom") == "begun again");
    CHECK(files.list("World").size() == 1);

    CHECK(all_files(real) == before);
    CHECK(real.read("Roster/Nira.rsc") == "as she was");
    CHECK(real.read("World/Beach/Beach/Beach.tom") == "a real adventure");

    // But what the author saves is saved.
    files.write("Saves/2/save.json", "a place to come back to");
    files.write("settings.json", "{}");
    CHECK(files.remove("Saves/1/save.json"));
    CHECK(real.list("Saves") == Names{"2/save.json"});
    CHECK(real.read("settings.json") == "{}");
}
