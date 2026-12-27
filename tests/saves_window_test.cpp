// Saving and loading as the player does it.
#include <doctest/doctest.h>

#include <algorithm>
#include <format>
#include <optional>
#include <set>
#include <string>
#include <tuple>
#include <vector>

#include "app/windows/tome_menu.h"
#include "core/game/battle.h"
#include "core/game/roster.h"
#include "core/game/saves.h"
#include "core/game/state_file.h"
#include "core/game/travel.h"
#include "core/model/file_format.h"
#include "engine/picture.h"
#include "running_game.h"
#include "small_community.h"

using namespace ors;
using namespace ors::tests;

namespace {

/// The middle of a button or of something else with this corner in the large window of the menu.
std::string click(float x, float y) {
    const SDL_FRect area = app::tome_menu::at(x + 9, y + 8, 0, 0);
    return std::format("click {} {}\nwait 3\n", area.x, area.y);
}
std::string row(int number) { return click(60, 71 + 22 * static_cast<float>(number)); }

const std::string right_button = click(476, 364);  // Play, Save
const std::string replace_button = click(380, 364);
const std::string delete_button = click(112, 331);
const std::string world_button = click(110, 364);
const std::string reset_box = click(500, 325);
const std::string enter = "key Return\nwait 3\n";
/// In the list of tomes: after the wizard and Dragon Merchant
const std::string the_hunt = "key Down\nkey Down\nwait 2\n";
const std::string escape = "key Escape\nwait 3\n";

std::vector<core::SavedGame> saved_games(RunningGame& running) {
    return core::list_saved_games(running.player_files());
}
std::vector<std::string> names(RunningGame& running) {
    std::vector<std::string> result;
    for (const core::SavedGame& saved : saved_games(running)) {
        result.push_back(saved.name);
    }
    return result;
}
using Names = std::vector<std::string>;

std::size_t windows(RunningGame& running) {
    return running.lobby() != nullptr ? running.lobby()->windows().size()
                                      : running.adventure().windows().size();
}

/// The party goes up, one cell after another.
void walk(RunningGame& running, int cells) {
    for (int i = 0; i < cells; ++i) {
        running.play("key Up\nwait 30");
        while (running.window_is_open()) {
            running.play(enter);
        }
    }
}

int count_colours(const engine::Picture& picture) {
    std::set<std::tuple<int, int, int>> colours;
    for (const SDL_Color& pixel : picture.pixels()) {
        colours.emplace(pixel.r, pixel.g, pixel.b);
    }
    return static_cast<int>(colours.size());
}

}  // namespace

TEST_CASE("a game is saved with a key and loaded with a key") {
    RunningGame running("The Ninth Mirror");
    running.skip_introduction();
    walk(running, 2);
    const core::Point place = running.game().position();

    running.play("key ctrl+s\nwait 3");
    CHECK(windows(running) == 1);
    running.shot("save_en");
    running.play("type At the gate\n" + enter);
    CHECK(windows(running) == 1);  // only the answer is left
    running.shot("saved_en");
    running.play(enter);
    CHECK(windows(running) == 0);
    REQUIRE(names(running) == Names{"At the gate"});
    const std::string state = core::state_to_json(running.game());

    const core::SavedGame saved = saved_games(running).front();
    CHECK(saved.tome == "The Ninth Mirror");
    CHECK(saved.time > 1'700'000'000);
    const auto picture = engine::read_picture(core::picture_of(running.player_files(), saved),
                                              engine::Background::Keep);
    REQUIRE(picture);
    CHECK(picture->width() == 440);
    CHECK(picture->height() == 330);
    CHECK(count_colours(*picture) > 200);

    walk(running, 3);
    REQUIRE(running.game().position() != place);

    SUBCASE("to the place where it was saved") {
        running.play("key ctrl+l\nwait 3");
        CHECK(windows(running) == 1);
        running.shot("load_en");
        running.play(enter);
        CHECK(windows(running) == 0);
        CHECK(running.game().position() == place);
        CHECK(core::state_to_json(running.game()) == state);
        walk(running, 1);
        CHECK(running.game().position() != place);
    }
    SUBCASE("the player changes their mind") {
        const core::Point now = running.game().position();
        running.play("key F3\nwait 3\n" + escape);
        CHECK(windows(running) == 0);
        CHECK(running.game().position() == now);
    }
}

TEST_CASE("the program may be closed at any moment") {
    RunningGame running("The Ninth Mirror");
    const auto send = [&](SDL_EventType type) {
        SDL_Event event{};
        event.type = type;
        running.send(event);
    };
    /// Where the next program goes on.
    const auto kept_place = [&]() -> std::optional<core::Point> {
        const auto file = core::return_to_place(running.player_files());
        return file ? std::optional(core::Point{file->tome->map_x, file->tome->map_y})
                    : std::nullopt;
    };

    // The introduction has not ended.
    send(SDL_EVENT_WILL_ENTER_BACKGROUND);
    CHECK_FALSE(kept_place());
    running.skip_introduction();
    const core::Point first = running.game().position();
    walk(running, 1);
    const core::Point second = running.game().position();
    REQUIRE(second != first);

    // There may be no time for the last words.
    CHECK(kept_place() == first);
    send(SDL_EVENT_WILL_ENTER_BACKGROUND);
    CHECK(kept_place() == second);

    walk(running, 1);
    const core::Point third = running.game().position();
    REQUIRE(third != second);
    SUBCASE("rules in the middle of something are not written down") {
        send(SDL_EVENT_WILL_ENTER_BACKGROUND);
        running.play("key e\nwait 3");
        REQUIRE(running.window_is_open());
        send(SDL_EVENT_WILL_ENTER_BACKGROUND);
        CHECK(kept_place() == third);
    }
    SUBCASE("every minute the place is written down") {
        CHECK_FALSE(kept_place());
        running.play("wait 3600\nkey e\nwait 3");
        CHECK(kept_place() == third);
    }
    SUBCASE("a saved game is not newer") {
        running.play("key ctrl+s\nwait 3\n" + enter + enter + "key e\nwait 3");
        CHECK(kept_place() == third);
    }
    SUBCASE("the menu needs nothing") {
        send(SDL_EVENT_WILL_ENTER_BACKGROUND);
        running.play("key ctrl+x\nwait 3\n" + enter + "wait 5");
        REQUIRE(running.lobby() != nullptr);
        send(SDL_EVENT_WILL_ENTER_BACKGROUND);
        CHECK_FALSE(kept_place());
    }
}

TEST_CASE("the menu of a game") {
    RunningGame running("The Hunt");
    running.skip_introduction();
    running.play(escape);
    CHECK(windows(running) == 1);
    running.shot("game_menu_en");

    SUBCASE("goes away") {
        running.play(escape);
        CHECK(windows(running) == 0);
        running.play(escape + enter);
        CHECK(windows(running) == 0);
    }
    SUBCASE("saves, then loads") {
        running.play("key Down\nkey Down\n" + enter + enter + enter);
        CHECK(names(running) == Names{"The Hunt Save 1"});
        CHECK(windows(running) == 1);  // the menu is still here
        running.play("key Up\n" + enter + enter);
        CHECK(windows(running) == 0);
        CHECK(running.game().state == core::Game::State::Playing);
    }
    SUBCASE("asks before it leaves the game") {
        const std::string leave = "key Up\n" + enter;
        running.play(leave);
        CHECK(windows(running) == 2);
        running.shot("quit_en");
        running.play(escape);
        CHECK(windows(running) == 1);
        running.play(enter + enter);
        REQUIRE(running.lobby() != nullptr);

        // The party still waits in the tome, so the game goes on at once.
        running.play(enter + the_hunt);
        running.shot("tomes_reset_en");
        running.play(enter);
        REQUIRE(running.lobby() == nullptr);
        CHECK(windows(running) == 0);
        CHECK(running.game().tome.name == "The Hunt");
        CHECK_FALSE(running.game().tome.creatures.empty());
    }
}

TEST_CASE("saved games are replaced and deleted") {
    RunningGame running("The Hunt", l10n::Language::Russian);
    running.skip_introduction();
    running.play("key F2\nwait 3\n" + enter + enter);
    running.play("key F2\nwait 3\ntype Перед боем\n" + enter + enter);
    CHECK(names(running) == Names{"Перед боем", "Охота 1"});

    running.play("key F2\nwait 3");
    running.shot("save_ru");
    running.play(row(1));
    running.shot("save_chosen_ru");

    SUBCASE("a new one with the name of the old one") {
        running.play(right_button + enter);
        CHECK(names(running) == Names{"Охота 1", "Перед боем", "Охота 1"});
    }
    SUBCASE("the old one is replaced") {
        running.play("key End\ntype !\n" + replace_button);
        running.shot("saved_ru");
        running.play(enter);
        CHECK(names(running) == Names{"Охота 1!", "Перед боем"});
        CHECK(windows(running) == 0);
    }
    SUBCASE("an old one is deleted after a question") {
        running.play(delete_button);
        CHECK(windows(running) == 2);
        running.shot("delete_saved_ru");
        running.play(escape);
        CHECK(names(running).size() == 2);
        running.play(delete_button + enter);
        CHECK(names(running) == Names{"Перед боем"});
        running.play(delete_button + enter);
        CHECK(names(running).empty());
        CHECK(windows(running) == 1);
        running.shot("save_empty_ru");
    }
}

TEST_CASE("a saved game is loaded from the menu of the program") {
    RunningGame running("The Hunt", l10n::Language::Russian);
    running.skip_introduction();
    running.play("key F2\nwait 3\n" + enter + enter);
    running.play("key F9\nkey ctrl+q\nwait 3\n" + enter);
    REQUIRE(running.lobby() != nullptr);

    const std::string saved_tomes = "key Down\n" + enter;
    running.play(saved_tomes);
    CHECK(windows(running) == 2);
    running.shot("load_ru");

    SUBCASE("a good one") {
        const SDL_FRect first = app::tome_menu::at(60, 80, 0, 0);
        running.play(std::format("double {} {}\nwait 3", first.x, first.y));
        REQUIRE(running.lobby() == nullptr);
        CHECK(running.game().tome.name == "The Hunt");
    }
    SUBCASE("a damaged one") {
        running.player_files().write("Saves/1/The Hunt.tom", "nothing useful");
        running.play(enter);
        CHECK(windows(running) == 3);
        running.shot("damaged_ru");
        running.play(enter + escape);
        CHECK(windows(running) == 1);
    }
    SUBCASE("no saved games at all") {
        running.play(delete_button + enter + enter);
        CHECK(windows(running) == 2);
        running.shot("load_empty_ru");
        running.play(escape + "key Escape\nwait 2");
        CHECK(windows(running) == 1);
    }
}

TEST_CASE("a tome begins anew if the player wants it") {
    const core::TomeFile hunt{.folder = "Tomes/The Hunt", .file = "The Hunt.tom"};
    RunningGame running("The Hunt", l10n::Language::Russian);
    running.skip_introduction();
    running.play("key ctrl+x\nwait 3\n" + enter);
    REQUIRE(running.lobby() != nullptr);
    CHECK(core::find_copy(running.player_files(), hunt));
    running.play(enter + the_hunt + reset_box);
    running.shot("tomes_reset_ru");

    running.play(right_button);
    CHECK(windows(running) == 3);  // the empty party
    CHECK_FALSE(core::find_copy(running.player_files(), hunt));
    running.play(escape);
    CHECK(windows(running) == 2);
    running.shot("tomes_after_reset_ru");
}

TEST_CASE("the author of a tome of 2.6.x may want that it never begins anew") {
    for (const bool is_persistent : {false, true}) {
        Contents contents = small_world();
        std::string& file = contents.at("Community/Tomes/Ore/Lost Mine/Lost Mine.tom");
        const auto tome = core::from_bytes<core::Tome>(file).object;
        tome->set(core::Tome::Persistent, is_persistent);
        file = core::to_bytes(*tome);
        const SmallCommunity community("saves", contents);
        RunningGame running("Community/Tomes/Ore/Lost Mine", l10n::Language::Russian, 1, {},
                            community.folder());
        running.play("wait 3\nkey ctrl+x\nwait 3\n" + enter);
        REQUIRE(running.lobby() != nullptr);
        running.play(enter + world_button + reset_box);
        running.shot(is_persistent ? "tomes_persistent_ru" : "tomes_not_persistent_ru");
        running.play(right_button);
        CHECK((running.lobby() == nullptr) == is_persistent);  // the party goes on
    }
}

TEST_CASE("a battle is saved and goes on") {
    RunningGame running("The Ninth Mirror");
    running.skip_introduction();
    // Without the time of the player, it never stops.
    const auto state = [&] {
        core::Game& game = running.game();
        game.real_time = {};
        game.globals.ticks = 0;
        return core::state_to_json(game);
    };
    const std::string before = [&] {
        core::Game& game = running.game();
        const auto& encounters = game.map->encounters;
        const auto enemies =
            std::find_if(encounters.begin(), encounters.end(), [](const auto& one) {
                return one->is(core::Encounter::CanFight) && one->creatures.size() > 1;
            });
        REQUIRE(enemies != encounters.end());
        game.encounter = *enemies;
        core::Task<> beginning = core::start_battle(game);
        beginning.start();
        for (int i = 0; i < 5000 && !beginning.done(); ++i) {
            running.play("wait 3");
        }
        REQUIRE(beginning.done());
        REQUIRE(game.in_combat());
        running.play("wait 5\nkey F2\nwait 3");
        running.shot("save_battle_en");
        running.play(enter + enter);
        CHECK(windows(running) == 0);
        return state();
    }();
    const auto saved = saved_games(running);
    REQUIRE(saved.size() == 1);

    // The original began the battle anew here.
    running.play("key F3\nwait 3\n" + enter + "wait 10");
    REQUIRE(running.game().in_combat());
    CHECK(state() == before);
    running.shot("loaded_battle_en");
    running.play("key D\nwait 60");
    CHECK(running.game().in_combat());
}
