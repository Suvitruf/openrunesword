// Tomes from the folder of the player in the windows of the game, and the trial that the editor
// begins.
#include <doctest/doctest.h>

#include <algorithm>
#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "core/game/roster.h"
#include "core/game/saves.h"
#include "core/game/tome_package.h"
#include "core/game/travel.h"
#include "running_game.h"
#include "small_community.h"
#include "small_world.h"
#include "temp_folder.h"

using namespace ors;
using namespace ors::tests;

namespace {

using Names = std::vector<std::string>;

/// A tome with a picture of its own that no other has.
Contents beach(const std::string& folder = "Tomes/Beach") {
    Contents contents = small_tome(folder, "Beach");
    std::string sand = bmp(96, 72, "\x30\xC0\xC0");
    sand[54] = '\0';  // what has the colour of the bottom left corner is transparent
    contents[folder + "/floor.bmp"] = sand;
    return contents;
}

core::TomePackage package_with(const Contents& contents, const std::string& folder) {
    core::TomePackage package{.folder = folder};
    for (const auto& [path, bytes] : contents) {
        const std::string name(core::name_of(path));
        package.files[name] = bytes;
        if (name.ends_with(".tom")) {
            package.file = name;
        }
    }
    return package;
}

/// The menu of the game with the list of tomes.
struct Shelf : RunningGame {
    explicit Shelf(l10n::Language language = l10n::Language::English,
                   const std::string& community = {})
        : RunningGame("", language, 1, {}, community) {}

    void put(const Contents& contents) {
        for (const auto& [name, bytes] : contents) {
            player_files().write(name, bytes);
        }
    }
    void open_list() { play("key Return\nwait 3"); }
    /// The player comes back from another program.
    void come_back() {
        SDL_Event event{};
        event.type = SDL_EVENT_WINDOW_FOCUS_GAINED;
        send(event);
        play("wait 3");
    }
    void drop(const std::string& path) {
        SDL_Event event{};
        event.type = SDL_EVENT_DROP_FILE;
        event.drop.data = path.c_str();
        send(event);
        play("wait 3");
    }
    void click(std::string_view button) {
        const auto place = place_of(button);
        CAPTURE(button);
        REQUIRE(place);
        play(std::format("click {} {}\nwait 3", place->x, place->y));
    }
    void choose_file(const std::string& path) {
        click("button.from_file");
        file_dialog().give_answer({.files = {path}});
        play("wait 3");
    }
    std::size_t windows() { return lobby()->windows().size(); }
    bool has(std::string_view button) { return place_of(button).has_value(); }
    /// Plays what is chosen in the list, and returns the folder.
    std::string play_chosen() {
        click("button.play");
        REQUIRE(windows() == 3);
        click("button.add_ready");
        click("button.play");
        return adventure().game().tome_folder;
    }
};

}  // namespace

TEST_CASE("A tome from the editor is in the list as soon as the player comes back") {
    Shelf game;
    game.open_list();
    game.play("key Down\nkey Down\nwait 2");  // The Hunt
    CHECK_FALSE(game.has("button.delete"));   // it belongs to the game
    game.put(beach());
    game.come_back();
    game.shot("own_tomes_en");
    // It has come before The Hunt, but the player is still there.
    CHECK_FALSE(game.has("button.delete"));
    game.play("key Up\nkey Up\nwait 2");
    CHECK(game.has("button.delete"));
    CHECK(game.play_chosen() == "Tomes/Beach");
    CHECK(game.adventure().game().tome.name == "Beach");
    // The pictures of the tome lie beside it.
    CHECK(core::find_asset(game.game().files, core::Asset::Tiles, "Tomes/Beach", "floor.bmp") ==
          "Tomes/Beach/floor.bmp");
    game.shot("own_tome_en");
}

TEST_CASE("A tome with the name of another one shows its folder") {
    Shelf game(l10n::Language::Russian);
    game.put(small_tome("Tomes/The Hunt 2", "The Hunt"));
    game.open_list();
    game.play("key Down\nkey Down\nkey Down\nwait 2");
    game.shot("own_tomes_twins_ru");
    REQUIRE(game.has("button.delete"));
    CHECK(game.play_chosen() == "Tomes/The Hunt 2");
    CHECK(game.game().map->name == "Shaft");
    // Both can be played at the same time.
    CHECK(game.player_files().read("World/The Hunt 2/The Hunt/The Hunt.tom"));
    CHECK(game.player_files().list("World/The Hunt").empty());
}

TEST_CASE("The player can throw away a tome from the own folder") {
    Shelf game(l10n::Language::Russian);
    game.put(beach());
    game.open_list();
    game.play("key Down\nwait 2");
    game.click("button.delete");
    game.shot("own_tomes_delete_ru");
    REQUIRE(game.windows() == 3);
    game.play("key Escape\nwait 3");
    CHECK(game.player_files().list("Tomes").size() == 3);
    game.click("button.delete");
    game.play("key Return\nwait 3");
    CHECK(game.player_files().list("Tomes").empty());
    CHECK(game.windows() == 2);
    CHECK_FALSE(game.has("button.delete"));
}

TEST_CASE("A package with a tome opens in the game") {
    const TempFolder disk("own_tomes_window");
    const std::string package =
        disk.write("beach.zip", core::write_package(package_with(beach(), "Tomes/Beach")));

    SUBCASE("with the button in the list") {
        Shelf game;
        game.open_list();
        game.choose_file(package);
        CHECK(game.windows() == 2);
        CHECK(game.player_files().list("Tomes/Beach").size() == 3);
        CHECK(game.play_chosen() == "Tomes/Beach");
    }
    SUBCASE("when it falls into the main menu") {
        Shelf game;
        game.drop(package);
        REQUIRE(game.windows() == 2);
        CHECK(game.play_chosen() == "Tomes/Beach");
    }
    SUBCASE("when it falls into the list") {
        Shelf game;
        game.open_list();
        game.drop(package);
        CHECK(game.play_chosen() == "Tomes/Beach");
    }
    SUBCASE("but not in the middle of something else") {
        Shelf game;
        game.play("key Down\nkey Down\nkey Down\nkey Return\nwait 3");  // the options
        game.drop(package);
        CHECK(game.windows() == 2);
        CHECK(game.player_files().list("Tomes").empty());
    }
    SUBCASE("and asks before it replaces another one") {
        Shelf game(l10n::Language::Russian);
        game.put(beach());
        game.player_files().write("Tomes/Beach/Beach.tom", "mine");
        game.open_list();
        game.choose_file(package);
        game.shot("own_tomes_taken_ru");
        REQUIRE(game.windows() == 3);
        game.play("key Escape\nwait 3");
        CHECK(game.player_files().read("Tomes/Beach/Beach.tom") == "mine");
        game.choose_file(package);
        game.play("key Return\nwait 3");
        CHECK(game.player_files().read("Tomes/Beach/Beach.tom") != "mine");
    }
    SUBCASE("beside the tome of the game with the same name") {
        const std::string hunt = disk.write(
            "hunt.zip", core::write_package(package_with(small_tome("Tomes/The Hunt", "The Hunt"),
                                                         "Tomes/The Hunt")));
        Shelf game;
        game.open_list();
        game.choose_file(hunt);
        CHECK(game.play_chosen() == "Tomes/The Hunt 2");
    }
    SUBCASE("unless there is no tome inside") {
        Shelf game(l10n::Language::Russian);
        game.open_list();
        game.choose_file(disk.write("photos.zip", "not an archive"));
        game.shot("own_tomes_damaged_ru");
        CHECK(game.windows() == 3);
        game.play("key Return\nwait 3");
        game.choose_file(disk.path("no such file.zip"));
        CHECK(game.windows() == 3);
        game.play("key Return\nwait 3");
        // The player has changed their mind.
        game.click("button.from_file");
        game.file_dialog().give_answer({});
        game.play("wait 3");
        CHECK(game.windows() == 2);
        CHECK(game.player_files().list("Tomes").empty());
        // The system has no such window.
        game.click("button.from_file");
        game.file_dialog().give_answer({.error = "no portal"});
        game.play("wait 3");
        game.shot("own_tomes_no_window_ru");
        CHECK(game.windows() == 3);
    }
}

TEST_CASE("A package for a world of 2.6.x needs this world") {
    const TempFolder disk("own_tomes_world");
    const std::string folder = "Community/Tomes/Ore/Beach";
    const std::string package =
        disk.write("beach.zip", core::write_package(package_with(beach(folder), folder)));
    {
        Shelf game(l10n::Language::Russian);
        game.open_list();
        game.choose_file(package);
        game.shot("own_tomes_no_world_ru");
        REQUIRE(game.windows() == 3);
        game.play("key Return\nwait 3");
        CHECK(game.player_files().list("Community").empty());
    }
    const SmallCommunity community("own_tomes", small_world());
    Shelf game(l10n::Language::Russian, community.folder());
    game.open_list();
    game.choose_file(package);
    game.shot("own_tomes_world_ru");
    // The list goes to the world of the tome.
    CHECK(game.settings().world == "Community/Roster/Ore");
    CHECK(game.play_chosen() == folder);
}

TEST_CASE("The author tries a tome, and the player finds everything as it was") {
    const TempFolder disk("trial");
    app::Options options;
    options.player_folder = disk.path("player");
    options.language = l10n::Language::Russian;
    options.seed = 1;
    {
        // The player is on an adventure, and one of the heroes waits at home.
        RunningGame game(options);
        for (const auto& [name, bytes] : beach()) {
            game.player_files().write(name, bytes);
        }
        core::Creature nira;
        nira.name = "Nira";
        nira.set(core::Creature::DmControlled, false);
        core::Roster(game.player_files()).save(nira);
    }
    options.tome = "The Hunt";
    {
        RunningGame game(options);
        game.skip_introduction();
        REQUIRE(core::save_game(game.game(), "Hunting", 1, ""));
        SDL_Event quit{};
        quit.type = SDL_EVENT_WINDOW_FOCUS_LOST;
        game.send(quit);
        core::remember_place(game.game());
    }
    const auto on_disk = [&] {
        Names names;
        for (const char* folder : {"Roster", "World", "Interrupted"}) {
            for (const std::string& name :
                 engine::list_files(disk.path("player/" + std::string(folder)))) {
                names.push_back(std::string(folder) + "/" + name);
            }
        }
        return names;
    };
    const Names before = on_disk();
    REQUIRE(std::ranges::find(before, "World/The Hunt/The Hunt/The Hunt.tom") != before.end());
    REQUIRE(std::ranges::find(before, "Roster/Nira.rsc") != before.end());

    options.tome = "Tomes/Beach";
    options.trial = true;
    RunningGame game(options);
    CHECK(game.game().tome.name == "Beach");
    CHECK(game.game().tome.creatures.size() == 2);
    game.shot("trial_ru");
    REQUIRE(core::save_game(game.game(), "On the beach", 2, ""));
    // Only games of this tome can be loaded: the others are not for a trial.
    game.play("key Escape\nwait 3\nkey Down\nkey Return\nwait 3");
    game.shot("trial_load_ru");
    game.play("key Return\nwait 5");
    CHECK(game.game().tome.name == "Beach");
    CHECK(core::list_saved_games(game.player_files()).size() == 2);

    // The party goes home, and the program ends together with the tome.
    core::Task<> leaving = core::go_to_map(game.game(), {.area = 0});
    leaving.start();
    game.play("wait 10");
    CHECK(game.lobby() == nullptr);
    CHECK(game.adventure().is_over());
    CHECK(on_disk() == before);
    CHECK(engine::list_files(disk.path("player/Saves")).size() > 4);
}
