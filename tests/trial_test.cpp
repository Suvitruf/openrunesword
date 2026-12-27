// The author tries a tome in the game.
#include <SDL3/SDL.h>
#include <doctest/doctest.h>

#include <algorithm>
#include <string>
#include <string_view>
#include <vector>

#include "core/game/corrections.h"
#include "core/game/saves.h"
#include "core/model/children.h"
#include "core/model/file_format.h"
#include "core/model/model.h"
#include "creator/library.h"
#include "data_files.h"
#include "engine/process.h"
#include "running_editor.h"
#include "temp_folder.h"

namespace core = ors::core;
using namespace ors::creator;
using namespace ors::tests;

namespace {

using Names = std::vector<std::string>;

/// Instead of the game there is only a list of the tomes that would begin.
struct Author : RunningEditor {
    Names played;
    std::string trouble;

    explicit Author(const std::string& tome = {}) : RunningEditor(tome) {
        workshop().set_game([this](const std::string& folder) {
            played.push_back(folder);
            return trouble;
        });
        play("wait 2");
    }
    std::string on_disk() {
        const Document& tome = desk().document();
        return player_files().read(tome.folder() + "/" + tome.file()).value_or("");
    }
    /// A change that the author has made with a window.
    void describe(const std::string& words) {
        document().tome()->comments = words;
        document().touch({});
        document().commit();
    }
};

bool has_text(const core::Tome& tome, std::string_view text) {
    bool found = false;
    core::visit_all(tome, [&]<class T>(const T& object) {
        if constexpr (std::is_same_v<T, core::Trigger>) {
            found = found || std::ranges::any_of(object.statements, [&](const auto& statement) {
                        return statement.text == text;
                    });
        }
    });
    return found;
}

/// Runs the game to its end.
int result_of(const std::vector<std::string>& command) {
    ors::engine::Process game;
    REQUIRE(game.start(command));
    for (int i = 0; i < 1200 && game.is_running(); ++i) {
        SDL_Delay(50);
    }
    REQUIRE_FALSE(game.is_running());
    return game.result();
}

}  // namespace

TEST_CASE("A new tome is saved before it is played") {
    Author author;
    author.play("click menu.play\nwait 3\nkey Escape\nwait 3");
    CHECK(author.played.empty());  // the author has changed their mind
    author.play("click menu.play\nwait 3\nset save_as.name Beach");
    CHECK(author.played == Names{"Tomes/Beach"});
    CHECK(author.desk().folder() == "Tomes/Beach");
    CHECK_FALSE(author.on_disk().empty());

    author.play("key F5\nwait 3");
    CHECK(author.played.size() == 2);
    const std::string before = author.on_disk();
    author.describe("Sand and crabs.");
    author.play("key F5\nwait 3");
    CHECK(author.played == Names(3, "Tomes/Beach"));
    CHECK(author.on_disk() != before);
    CHECK(author.document().is_saved());
}

TEST_CASE("A tome of the game is played as it is, and its copy has a place of its own") {
    Author author("The Hunt");
    CHECK(author.document().is_saved());
    author.play("key F5\nwait 3");
    CHECK(author.played == Names{"Tomes/The Hunt"});
    CHECK(author.player_files().list("Tomes").empty());

    // The game corrects its own tomes, and nobody corrects a copy.
    CHECK(has_text(author.tome(), "Ummush Skull"));
    CHECK_FALSE(has_text(author.tome(), "ummush"));
    author.describe("As it should be.");
    author.play("key F5\nwait 3\nset save_as.name Hunt");
    CHECK(author.played == Names{"Tomes/The Hunt", "Tomes/Hunt"});
    const auto copy = core::open_file<core::Tome>("", author.on_disk());
    REQUIRE(copy);
    core::Area& area = *copy->areas[0];
    area.plot =
        core::open_file<core::Plot>("", author.player_files().read("Tomes/Hunt/" + area.file_name));
    REQUIRE(area.plot);
    CHECK(has_text(*copy, "Ummush Skull"));
}

TEST_CASE("The game begins a changed tome anew") {
    Author author;
    author.play("key ctrl+s\nwait 3\nset save_as.name Beach");
    const auto put_copy = [&](bool on_adventure) {
        core::Tome tome;
        tome.name = "As it was played";
        tome.set(core::Tome::OnAdventure, on_adventure);
        author.player_files().write("World/Beach/Beach/Beach.tom", core::to_bytes(tome));
    };
    put_copy(false);
    author.describe("Sand and crabs.");
    author.play("key ctrl+s\nwait 3");
    CHECK(author.player_files().list("World").empty());
    // But nobody throws a party out.
    put_copy(true);
    author.describe("Sand, crabs and gulls.");
    author.play("key ctrl+s\nwait 3");
    CHECK(author.player_files().list("World").size() == 1);
}

TEST_CASE("The author hears why the game does not start") {
    Author author;
    author.trouble = "No such file";
    author.play("key ctrl+s\nwait 3\nset save_as.name Beach\nwait 2\nkey F5\nwait 3");
    author.shot("trial_failed_en");
    CHECK(author.played.size() == 1);
    author.play("click button.ok\nwait 3\nkey F5\nwait 3");
    CHECK(author.played.size() == 2);
}

TEST_CASE("Maps of the library come as the game plays them") {
    const core::GameFiles files = original_files();
    const LibraryFile file{.shelf = LibraryFile::Shelf::Game,
                           .folder = "Calm Village",
                           .name = "Calm Village1.rsa",
                           .kind = Kind::Area};
    const auto cave_of = [](const core::Plot& plot) {
        for (const auto& map : plot.maps) {
            for (const auto& entry : map->entry_points) {
                if (entry->name == "Dark Cave") {
                    return core::Point{entry->map_x, entry->map_y};
                }
            }
        }
        return core::Point{-1, -1};
    };
    const auto raw = core::open_file<core::Plot>("", files.read(file.path()));
    REQUIRE(raw);
    CHECK(cave_of(*raw) == core::Point{27, 1});
    CHECK(cave_of(*read_library(files, file).as<core::Area>()->plot) == core::Point{27, 11});
    // What the author keeps is not touched.
    core::FilesInMemory own;
    LibraryFile mine = file;
    mine.shelf = LibraryFile::Shelf::Own;
    REQUIRE(own.write(own_path(mine), *files.read(file.path())));
    core::GameFiles both = files;
    add_own_library(both, own);
    CHECK(cave_of(*read_library(both, mine).as<core::Area>()->plot) == core::Point{27, 1});
}

TEST_CASE("The game itself begins the tome from the editor") {
    const TempFolder disk("trial_of_editor");
    ors::app::Options options;
    options.language = ors::l10n::Language::English;
    options.player_folder = disk.path("player");
    std::string folder;
    {
        RunningEditor editor(options);
        editor.play("key ctrl+s\nwait 3\nset save_as.name Beach");
        folder = editor.desk().folder();
    }
    REQUIRE(disk.has("player/Tomes/Beach/Beach.tom"));
    const auto command = [&](const std::string& tome) {
        std::vector<std::string> words = trial_of(tome, options);
        // The window stays hidden, and the game ends after some frames.
        words.insert(words.end(),
                     {"--smoke-test", "--screenshot", disk.path("frame.png"), "--lang", "en"});
        return words;
    };
    CHECK(result_of(command(folder)) == 0);
    CHECK(disk.has("frame.png"));
    CHECK_FALSE(disk.has("player/World/Beach"));
    CHECK(result_of(command("Tomes/Nothing")) != 0);

    ors::engine::Process nothing;
    CHECK_FALSE(nothing.start({disk.path("no such program")}));
    CHECK(std::string_view(SDL_GetError()) != "");
    CHECK_FALSE(nothing.is_running());
}
