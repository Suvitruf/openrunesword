// The options: each one acts at once and is kept.
#include <doctest/doctest.h>

#include <format>
#include <string>
#include <utility>

#include "app/windows/tome_menu.h"
#include "core/game/saves.h"
#include "running_game.h"
#include "small_community.h"

using namespace ors;
using namespace ors::tests;
using app::Settings;

namespace {

std::string click(float x, float y) {
    const SDL_FRect area = app::tome_menu::at(x + 9, y + 8, 0, 0);
    return std::format("click {} {}\nwait 3\n", area.x, area.y);
}

const std::string default_button = click(380, 364);
const std::string done_button = click(476, 364);
const std::string open_options = "key Down\nkey Down\nkey Down\nkey Return\nwait 3\n";

/// The rows of the window in the main menu. The last five are seen only after scrolling.
enum Row {
    Language,
    FullScreen,
    Community,
    Music,
    RightClick,
    Speed,
    ShowDice,
    Sound,
    Debug,
    Overswing,
    ClickSound,
    AutoEndTurn,
    FastMove,
    Interface,
    DiceSet
};
std::string choose(Row row) {
    std::string script = "key Home\n";
    for (int i = 0; i < row; ++i) {
        script += "key Down\n";
    }
    return script + "wait 3\n";
}
std::string box(int visible_row) { return click(26, 73 + 25 * static_cast<float>(visible_row)); }
std::string text(int visible_row) { return click(90, 73 + 25 * static_cast<float>(visible_row)); }

std::size_t windows(RunningGame& running) {
    return running.lobby() != nullptr ? running.lobby()->windows().size()
                                      : running.adventure().windows().size();
}

/// What the game would know after a new start.
Settings kept(RunningGame& running) { return Settings::load(running.player_files()); }

}  // namespace

TEST_CASE("every option can be turned with the mouse and with the keys") {
    RunningGame running("");
    running.play(open_options);
    REQUIRE(windows(running) == 2);
    Settings expected = running.settings();
    const auto check = [&] {
        CHECK(running.settings() == expected);
        CHECK(kept(running) == expected);
    };
    const auto turn = [&](Row row, bool Settings::* flag) {
        CAPTURE(row);
        running.play(row < 10 ? "key Home\n" + box(row) : choose(row) + "key Space\nwait 3");
        expected.*flag = !(expected.*flag);
        check();
        running.play("key Space\nwait 3");
        expected.*flag = !(expected.*flag);
        check();
        running.play(row < 10 ? text(row) : "wait 1");  // only shows the explanation
        check();
    };
    turn(FullScreen, &Settings::full_screen);
    turn(Music, &Settings::music);
    turn(RightClick, &Settings::skills_on_right_click);
    turn(ShowDice, &Settings::show_dice);
    turn(Sound, &Settings::sound);
    turn(Debug, &Settings::debug);
    turn(Overswing, &Settings::overswing);
    turn(ClickSound, &Settings::click_sound);
    turn(AutoEndTurn, &Settings::auto_end_turn);
    turn(FastMove, &Settings::fast_move);

    running.play(choose(Speed) + "key Right\nwait 3");
    expected.speed = 13;
    check();
    running.play(click(340, 296) + click(340, 296));
    expected.speed = 11;
    check();
    running.play(choose(Music) + click(435, 296));
    expected.music_volume = 70;
    check();
    running.play(choose(Sound) + click(340, 296));
    expected.sound_volume = 90;
    check();
    running.play(choose(Speed) + "key Left\nkey Left\nkey Left\nkey Left\nkey Left\nkey Left\n" +
                 "key Left\nkey Left\nkey Left\nkey Left\nkey Left\nkey Left\nwait 3");
    expected.speed = 1;
    check();

    running.play(default_button);
    expected = Settings{};
    expected.language = l10n::Language::English;
    expected.dice = running.settings().dice;  // the letters of the name are of another case
    check();
    CHECK(windows(running) == 2);
    running.play(done_button);
    CHECK(windows(running) == 1);
}

TEST_CASE("the look and the language change while the window is open") {
    RunningGame running("");
    running.play(open_options);
    for (const char* skin : {"WoodWeave", "Standard", "Radioactive"}) {
        CAPTURE(skin);
        CHECK(running.settings().skin == skin);
        running.play(choose(Interface));
        running.shot(std::format("options_en_{}", skin));
        running.play(choose(Language) + "key Right\nwait 3");
        CHECK(running.settings().language == l10n::Language::Russian);
        running.play(choose(Interface));
        running.shot(std::format("options_ru_{}", skin));
        running.play("key Escape\nwait 3");
        running.shot(std::format("menu_ru_{}", skin));
        running.play("key Return\nwait 3" + choose(Language) + "key Left\nwait 3" +
                     choose(Interface) + "key Left\nwait 3");
        CHECK(running.settings().language == l10n::Language::English);
    }
    CHECK(running.settings().skin == "WoodWeave");
}

TEST_CASE("the player sees the dice that will roll") {
    RunningGame running("", l10n::Language::Russian);
    running.play(open_options + choose(DiceSet));
    std::string first = running.settings().dice;
    for (int i = 0; i < 6; ++i) {
        running.shot(std::format("dice_{}", i));
        running.play("key Right\nwait 3");
        CHECK((running.settings().dice == first) == (i == 5));
    }
}

TEST_CASE("the player connects RuneSword 2.6") {
    const SmallCommunity community("options");
    RunningGame running("");
    const std::string connect = click(340, 296);
    const std::string forget = click(435, 296);
    const std::string new_tome = "key Up\nkey Up\nkey Up\nkey Return\nwait 3\n";
    const std::string next_world = click(110, 364);
    running.play(open_options + choose(Community));
    running.shot("options_community_en");
    running.play(forget);  // there is nothing yet
    CHECK(running.settings().community.empty());

    running.play(connect);
    running.play("key Escape\nwait 3");  // the system asks, and the game waits for the answer
    REQUIRE(windows(running) == 2);
    const auto answer = [&](engine::FileDialog::Answer value) {
        running.file_dialog().give_answer(std::move(value));
        running.play("wait 3");
    };

    SUBCASE("and goes to its worlds") {
        answer({.files = {community.folder()}});
        CHECK(windows(running) == 2);
        CHECK(running.settings().community == community.folder());
        CHECK(kept(running).community == community.folder());
        running.shot("options_community_found_en");
        running.play(default_button);
        CHECK(running.settings().community == community.folder());
        running.play(done_button + new_tome + next_world);
        running.shot("options_community_tomes_en");
        CHECK(running.settings().world == "Community/Roster/Ore");

        running.play("key Escape\nwait 3\n" + open_options + choose(Community) + forget);
        CHECK(running.settings().community.empty());
        running.play(done_button + new_tome + next_world);
        running.shot("options_community_gone_en");
    }
    SUBCASE("or changes their mind") {
        answer({});
        CHECK(windows(running) == 2);
        CHECK(running.settings().community.empty());
        running.play("key Escape\nwait 3");
        CHECK(windows(running) == 1);
    }
    SUBCASE("or chooses a wrong folder") {
        answer({.files = {community.folder() + "/Tomes"}});
        running.shot("options_community_wrong_en");
        CHECK(windows(running) == 3);
        CHECK(running.settings().community.empty());
    }
    SUBCASE("or cannot be asked") {
        answer({.error = "no dialogs"});
        CHECK(windows(running) == 3);
        CHECK(running.settings().community.empty());
    }
}

TEST_CASE("RuneSword 2.6 has gone from its folder") {
    RunningGame running("", l10n::Language::Russian);
    running.settings().community = "/a/disk/that/is/not/here/RuneSword";
    running.play(open_options + choose(Community));
    running.shot("options_community_lost_ru");
    CHECK(running.settings().community == "/a/disk/that/is/not/here/RuneSword");
    CHECK(running.settings().world == "Roster");
}

TEST_CASE("the language changes in the middle of a tome") {
    RunningGame running("The Ninth Mirror");
    running.skip_introduction();
    running.play("key Escape\nwait 3\n" + open_options);
    REQUIRE(windows(running) == 2);
    running.play("key Right\nwait 3");
    running.shot("game_options_ru");
    CHECK(running.settings().language == l10n::Language::Russian);
    // The files stay as they are while a tome goes on, so there is one option less.
    running.play("key Home\nkey Down\nkey Down\nkey Space\nwait 3");
    CHECK_FALSE(running.settings().music);
    running.play("key Return\nwait 3\nkey Escape\nwait 3");
    REQUIRE(windows(running) == 0);
    running.shot("game_ru");

    // The suggested name is made of a phrase and of the translated name of the tome.
    running.play("key F2\nwait 3\nkey Return\nwait 3\nkey Return\nwait 3");
    const auto games = core::list_saved_games(running.player_files());
    REQUIRE(games.size() == 1);
    CHECK(games.front().name.starts_with("Девятое зеркало"));
}

TEST_CASE("the keys of the settings work at any moment") {
    RunningGame running("The Ninth Mirror");
    REQUIRE(running.window_is_open());
    running.play("key F6\nkey F7\nkey F8\nwait 3");
    CHECK_FALSE(running.settings().music);
    CHECK_FALSE(running.settings().sound);
    CHECK(running.settings().speed == 13);
    CHECK(kept(running) == running.settings());
    CHECK(running.window_is_open());

    running.skip_introduction();
    running.settings().speed = Settings::fastest;
    running.play("key ctrl+m\nkey ctrl+w\nkey ctrl+z\nwait 3");
    running.shot("speed_line");
    CHECK(running.settings().music);
    CHECK(running.settings().sound);
    CHECK(running.settings().speed == 1);
    CHECK(kept(running) == running.settings());
}

TEST_CASE("Alt and Enter turn the full screen, and so does the system") {
    RunningGame running("");
    const auto send = [&](Uint32 type, SDL_Keycode code = SDLK_UNKNOWN, bool repeat = false) {
        SDL_Event event{};
        event.type = type;
        if (type == SDL_EVENT_KEY_DOWN) {
            event.key.key = code;
            event.key.mod = SDL_KMOD_LALT;
            event.key.repeat = repeat;
        }
        running.send(event);
        running.play("wait 3");
    };
    send(SDL_EVENT_KEY_DOWN, SDLK_RETURN);
    CHECK(running.settings().full_screen);
    CHECK(kept(running).full_screen);
    send(SDL_EVENT_KEY_DOWN, SDLK_RETURN, /*repeat=*/true);
    CHECK(running.settings().full_screen);
    CHECK(windows(running) == 1);  // the menu has not seen the key

    send(SDL_EVENT_WINDOW_LEAVE_FULLSCREEN);
    CHECK_FALSE(running.settings().full_screen);
    CHECK_FALSE(kept(running).full_screen);
}

TEST_CASE("a lost skin is replaced by the usual one") {
    RunningGame running("");
    running.settings().skin = "Crystal";
    running.settings().dice = "crystal.bmp";
    running.play("wait 2");
    CHECK(running.settings().skin == "WoodWeave");
    CHECK(running.settings().dice == Settings{}.dice);
    running.settings().skin = "RADIOACTIVE";
    running.settings().dice = "blood gloss.bmp";
    running.play("wait 2");
    CHECK(running.settings().skin == "Radioactive");
    CHECK(running.settings().dice == "Blood Gloss.BMP");
}
