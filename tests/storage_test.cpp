#include "engine/storage.h"

#include <doctest/doctest.h>

#include <algorithm>
#include <filesystem>
#include <string>
#include <vector>

#include "app/player_folder.h"
#include "core/game/roster.h"
#include "core/game/saves.h"
#include "core/game/state_file.h"
#include "core/game/travel.h"
#include "core/model/file_format.h"
#include "data_files.h"
#include "test_host.h"

using namespace ors;

TEST_CASE("the folder of the game can be listed and read") {
    const std::string folder = tests::original_data().generic_string();
    const core::GameFiles files(engine::list_files(folder), [&](const std::string& name) {
        return engine::read_file(folder + "/" + name);
    });
    CHECK(files.files_in("data/sounds").size() ==
          tests::original_files().files_in("data/sounds").size());
    CHECK(files.folders_in("tomes").size() == 6);
    const auto notes = files.read("tomes/NOTES.txt");
    REQUIRE(notes);
    CHECK(*notes == tests::read_file(tests::original_data() / "Tomes/Notes.txt"));
    CHECK(!engine::read_file(folder + "/no such file"));
}

TEST_CASE("files of the player are written with their folders and replaced") {
    const std::filesystem::path folder =
        std::filesystem::temp_directory_path() / "openrunesword-storage-test";
    std::filesystem::remove_all(folder);
    const std::string path = (folder / "saves/Мирра.rsc").generic_string();
    // The path is UTF-8, and std::filesystem on Windows is not, so only the engine reads it back.
    CHECK(engine::write_file(path, "one"));
    CHECK(engine::write_file(path, "two"));
    CHECK(engine::read_file(path) == "two");
    const auto names = engine::list_files(folder.generic_string());
    CHECK(std::count(names.begin(), names.end(), "saves/Мирра.rsc") == 1);
    CHECK(names.size() == 2);  // and the folder itself, without a temporary file
    CHECK(engine::remove_file(path));
    CHECK(!engine::read_file(path));
    std::filesystem::remove_all(folder);
}

TEST_CASE("only one can hold a file") {
    const std::filesystem::path folder =
        std::filesystem::temp_directory_path() / "openrunesword-hold-test";
    std::filesystem::remove_all(folder);
    const std::string path = (folder / "Unsaved/1.lock").generic_string();
    auto hold = engine::hold_file(path);
    CHECK(hold);
    CHECK_FALSE(engine::hold_file(path));
    CHECK(engine::hold_file((folder / "Unsaved/2.lock").generic_string()));
    hold.reset();
    CHECK(engine::hold_file(path));
    std::filesystem::remove_all(folder);

    // In the folder of the player nothing stays of it.
    app::PlayerFolder files(folder.generic_string() + "/");
    app::PlayerFolder of_another_program = files;
    hold = files.hold("Unsaved/1.lock");
    CHECK(hold);
    CHECK_FALSE(of_another_program.hold("Unsaved/1.lock"));
    CHECK(files.list("Unsaved") == std::vector<std::string>{"1.lock"});
    hold.reset();
    CHECK_FALSE(std::filesystem::exists(folder / "Unsaved"));
    CHECK(of_another_program.hold("Unsaved/1.lock"));
    std::filesystem::remove_all(folder);
}

TEST_CASE("the address of a folder") {
    CHECK(engine::file_address("/home/me/Tomes") == "file:///home/me/Tomes");
    CHECK(engine::file_address("C:/Users/Я/My #1") == "file:///C:/Users/%D0%AF/My%20%231");
}

TEST_CASE("characters live in the folder of the player") {
    const std::filesystem::path folder =
        std::filesystem::temp_directory_path() / "openrunesword-player-test";
    std::filesystem::remove_all(folder);
    app::PlayerFolder files(folder.generic_string() + "/");
    CHECK(files.list("Roster").empty());

    core::Creature character;
    character.name = "Мирра";
    core::Roster roster(files);
    REQUIRE(roster.save(character));
    REQUIRE(files.write("Roster/old/notes.txt", "not a character"));
    // Folders themselves are not in the list.
    CHECK(files.list("Roster") == std::vector<std::string>{"old/notes.txt", "Мирра.rsc"});
    const core::CreaturePtr found = core::Roster(files).find("Мирра");
    REQUIRE(found);
    CHECK(found->name == "Мирра");
    CHECK(files.remove("Roster/Мирра.rsc"));
    CHECK(core::Roster(files).characters().empty());
    // Empty folders go too, but never the one of the player.
    CHECK(std::filesystem::exists(folder / "Roster"));
    CHECK(files.remove("Roster/old/notes.txt"));
    CHECK_FALSE(std::filesystem::exists(folder / "Roster"));
    CHECK(std::filesystem::exists(folder));
    std::filesystem::remove_all(folder);
}

TEST_CASE("a saved game comes back from the disk") {
    const std::filesystem::path folder =
        std::filesystem::temp_directory_path() / "openrunesword-saves-test";
    std::filesystem::remove_all(folder);
    app::PlayerFolder files(folder.generic_string() + "/");

    const core::GameFiles data = tests::original_files();
    const std::vector<core::TomeFile> tomes = core::list_tomes(data);
    const auto file = std::find_if(tomes.begin(), tomes.end(), [](const core::TomeFile& tome) {
        return tome.tome->name == "The Hunt";
    });
    REQUIRE(file != tomes.end());
    tests::TestHost host;
    core::Game game(data, host, 1);
    game.player_files = &files;
    game.tome = *file->tome;
    game.tome_folder = file->folder;
    game.tome_file = file->file;
    tests::add_hero(game.tome, "Мирра");
    tests::run(core::start_tome(game));
    REQUIRE(core::save_game(game, "Первое: у ворот?", 5, "picture"));
    REQUIRE(core::save_game(game, "Second", 6, "picture"));

    const auto games = core::list_saved_games(files);
    REQUIRE(games.size() == 2);
    CHECK(games[1].name == "Первое: у ворот?");
    core::delete_saved_game(files, games[0]);
    CHECK_FALSE(std::filesystem::exists(folder / "Saves/2"));
    CHECK(std::filesystem::exists(folder / "Saves/1"));

    const auto next = core::load_game(files, games[1]);
    REQUIRE(next);
    core::Game loaded(data, host, 1);
    loaded.player_files = &files;
    loaded.tome = *next->tome;
    loaded.tome_folder = next->folder;
    loaded.tome_file = next->file;
    tests::run(core::start_tome(loaded));
    CHECK(core::state_to_json(loaded) == core::state_to_json(game));
    CHECK(core::to_bytes(loaded.tome) == core::to_bytes(game.tome));
    REQUIRE(loaded.area);
    CHECK(core::to_bytes(*loaded.area->plot) == core::to_bytes(*game.area->plot));
    std::filesystem::remove_all(folder);
}
