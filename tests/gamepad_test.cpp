// A gamepad instead of a mouse. Battles, things and shops have their own tests of it.
#include <doctest/doctest.h>

#include <algorithm>
#include <format>
#include <string>
#include <string_view>
#include <vector>

#include "app/ui/gamepad.h"
#include "app/windows/dialog_window.h"
#include "app/windows/items_window.h"
#include "app/windows/menu_window.h"
#include "app/windows/skills_window.h"
#include "core/game/items.h"
#include "core/game/saves.h"
#include "gamepad_player.h"
#include "running_game.h"

using namespace ors;
using namespace ors::app;
using ors::tests::RunningGame;

namespace {

using Targets = std::vector<Ui::Target>;

/// The name of what lies on that side of the point.
std::string next(const Targets& targets, SDL_FPoint from, SDL_FPoint direction) {
    const Ui::Target* const target = next_target(targets, from, direction);
    return target == nullptr ? "" : target->lines != 0 ? "more" : target->name;
}
constexpr SDL_FPoint left{-1, 0};
constexpr SDL_FPoint right{1, 0};
constexpr SDL_FPoint up{0, -1};
constexpr SDL_FPoint down{0, 1};

/// A player who sits far from the keyboard, and the window is large.
class Couch : public RunningGame {
public:
    explicit Couch(const char* tome, l10n::Language language = l10n::Language::English)
        : RunningGame(tome, language, 1, {1200, 900}) {}

    /// The real mouse, the robot knows nothing about it.
    void move_mouse(SDL_FPoint to) {
        const SDL_FPoint place = view().to_window(to);
        SDL_Event event{};
        event.type = SDL_EVENT_MOUSE_MOTION;
        event.motion.which = 1;
        event.motion.x = place.x;
        event.motion.y = place.y;
        send(event);
        do_nothing();
    }
    /// The program looks at the events that have come meanwhile.
    void do_nothing() { play("stick right 0 0 1\nwait 1"); }

    void press(std::string_view button) { play(std::format("pad {}\nwait 2", button)); }
    void push(std::string_view stick, float x, float y, int frames) {
        play(std::format("stick {} {} {} {}\nwait 1", stick, x, y, frames));
    }
    /// Goes to the thing with the cross and presses the button there.
    void choose(std::string_view name, std::string_view button = "a") {
        CAPTURE(name);
        const auto place = place_of(name);
        REQUIRE(place);
        tests::go_with_cross(*this, *place);
        REQUIRE(is_at(name));
        press(button);
    }
    /// With the button that agrees to everything.
    void close_windows() {
        for (int i = 0; window_is_open(); ++i) {
            REQUIRE(i < 20);
            press("start");
        }
    }
    /// The pointer stands on it.
    bool is_at(std::string_view name) {
        return std::any_of(targets().begin(), targets().end(), [&](const Ui::Target& target) {
            return target.name == name && contains(target.area, pointer());
        });
    }
    /// The cross can go to everything in the window.
    void look_around(const char* picture) {
        CAPTURE(picture);
        shot(picture);
        CHECK_FALSE(targets().empty());
        CHECK(tests::out_of_reach(targets(), pointer()) == "");
    }
    template <class Window>
    bool shows() {
        const auto window = adventure().windows().top();
        return dynamic_cast<Window*>(window) != nullptr;
    }
};

}  // namespace

TEST_CASE("The cross goes to the nearest thing on its side") {
    const Targets targets{{.area = {100, 100, 200, 30}, .name = "first"},
                          {.area = {100, 135, 200, 30}, .name = "second"},
                          {.area = {150, 170, 20, 20}},
                          {.area = {60, 200, 90, 18}, .name = "yes"},
                          {.area = {260, 200, 90, 18}, .name = "no"}};
    const auto middle = [&](std::size_t i) { return place_in(targets[i].area); };
    CHECK(next(targets, middle(0), down) == "second");
    CHECK(next(targets, middle(1), up) == "first");
    CHECK(next(targets, middle(0), up).empty());
    // Two buttons are below. What has no name does not count.
    CHECK(next(targets, middle(1), left) == "yes");
    CHECK(next(targets, middle(1), right) == "no");
    CHECK(next(targets, middle(3), right) == "no");
    CHECK(next(targets, middle(4), left) == "yes");
    CHECK(next(targets, middle(3), up) == "second");
    // From a place where there is nothing
    CHECK(next(targets, {200, 50}, down) == "first");
    CHECK(next(targets, {20, 210}, right) == "yes");
    CHECK(next(targets, {400, 400}, right).empty());
    CHECK(next({}, {400, 400}, right).empty());
}

TEST_CASE("The cross goes through the whole list before it leaves it") {
    Targets targets{{.area = {100, 100, 200, 60}, .lines = 1},
                    {.area = {100, 100, 200, 60}, .lines = -1},
                    {.area = {100, 100, 200, 30}, .name = "row 4"},
                    {.area = {100, 130, 200, 30}, .name = "row 5"},
                    {.area = {100, 200, 90, 18}, .name = "done"}};
    const SDL_FPoint row{200, 145};
    CHECK(next(targets, row, down) == "more");
    CHECK(next(targets, row, up) == "row 4");
    CHECK(next(targets, {200, 115}, up) == "more");
    CHECK(next(targets, place_in(targets[4].area), up) == "row 5");
    targets.erase(targets.begin() + 1);  // the last row is there
    CHECK(next(targets, row, down) == "done");
}

TEST_CASE("Any gamepad that SDL knows works") {
    Couch couch("");
    // Only the one that is made here. The window is hidden, so it has no focus.
    SDL_SetHint(SDL_HINT_JOYSTICK_HIDAPI, "0");
    SDL_SetHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS, "1");
    REQUIRE(SDL_InitSubSystem(SDL_INIT_GAMEPAD));
    SDL_VirtualJoystickDesc description;
    SDL_INIT_INTERFACE(&description);
    description.type = SDL_JOYSTICK_TYPE_GAMEPAD;
    description.name = "Gamepad of a test";
    description.naxes = SDL_GAMEPAD_AXIS_COUNT;
    description.nbuttons = SDL_GAMEPAD_BUTTON_COUNT;
    const SDL_JoystickID id = SDL_AttachVirtualJoystick(&description);
    REQUIRE(id != 0);
    SDL_Joystick* const joystick = SDL_OpenJoystick(id);
    REQUIRE(joystick != nullptr);

    const auto pass_events = [&] {
        SDL_UpdateJoysticks();
        for (SDL_Event event; SDL_PollEvent(&event);) {
            if (event.type >= SDL_EVENT_GAMEPAD_AXIS_MOTION &&
                event.type <= SDL_EVENT_GAMEPAD_REMOVED && event.gdevice.which == id) {
                couch.send(event);
            }
        }
        couch.do_nothing();
    };
    const auto press = [&](SDL_GamepadButton button) {
        SDL_SetJoystickVirtualButton(joystick, button, true);
        pass_events();
        SDL_SetJoystickVirtualButton(joystick, button, false);
        pass_events();
    };
    pass_events();
    press(SDL_GAMEPAD_BUTTON_DPAD_DOWN);
    CHECK(couch.is_at("menu.new_tome"));
    press(SDL_GAMEPAD_BUTTON_DPAD_DOWN);
    CHECK(couch.is_at("menu.saved_tomes"));

    SDL_SetJoystickVirtualAxis(joystick, SDL_GAMEPAD_AXIS_LEFTX, SDL_JOYSTICK_AXIS_MAX);
    const float x = couch.pointer().x;
    pass_events();
    CHECK(couch.pointer().x > x);
    SDL_SetJoystickVirtualAxis(joystick, SDL_GAMEPAD_AXIS_LEFTX, 0);
    pass_events();

    SDL_SetJoystickVirtualButton(joystick, SDL_GAMEPAD_BUTTON_SOUTH, true);
    pass_events();
    SUBCASE("until its button goes up") {
        SDL_SetJoystickVirtualButton(joystick, SDL_GAMEPAD_BUTTON_SOUTH, false);
        pass_events();
        CHECK(couch.lobby()->windows().size() == 2);
    }
    SUBCASE("until somebody pulls its cable") {
        SDL_CloseJoystick(joystick);
        CHECK(SDL_DetachVirtualJoystick(id));
        pass_events();
        // The button that was held did nothing.
        CHECK(couch.lobby()->windows().size() == 1);
    }
    SDL_QuitSubSystem(SDL_INIT_GAMEPAD);
}

TEST_CASE("The first button only shows the pointer") {
    Couch couch("");
    couch.press("a");
    CHECK(couch.lobby()->windows().size() == 1);
    CHECK(couch.is_at("menu.new_tome"));
    couch.press("a");
    CHECK(couch.lobby()->windows().size() == 2);
}

TEST_CASE("A gamepad goes on where the mouse was") {
    Couch couch("");
    couch.do_nothing();
    const SDL_FPoint options = *couch.place_of("menu.options");
    couch.move_mouse(options);
    couch.press("a");
    CHECK(couch.lobby()->windows().size() == 2);
    // In a new window it goes to the first thing, and then it comes back.
    CHECK(couch.is_at("row 0"));
    couch.press("dpdown");
    CHECK(couch.is_at("row 1"));
    couch.press("b");
    CHECK(couch.lobby()->windows().size() == 1);
    CHECK(couch.pointer().x == doctest::Approx(options.x));
    CHECK(couch.pointer().y == doctest::Approx(options.y));
}

TEST_CASE("The stick moves the pointer, and buttons attract it") {
    Couch couch("");
    couch.press("a");
    const SDL_FPoint start = couch.pointer();
    couch.push("left", 0.15F, -0.1F, 30);  // it is not quite in the middle, all sticks do that
    CHECK(couch.pointer().x == start.x);
    CHECK(couch.pointer().y == start.y);

    couch.push("left", -1, 0, 60);
    CHECK(couch.pointer().x == 0);  // not farther than the edge of the window
    couch.push("left", 1, 0, 6);
    const float fast = couch.pointer().x;
    couch.push("left", 0.6F, 0, 6);
    CHECK(couch.pointer().x - fast < fast / 2);

    // The last word ends 10 units above the place where the stick is let go.
    const SDL_FPoint quit = *couch.place_of("menu.quit");
    couch.move_mouse({quit.x, quit.y + 60});
    couch.push("left", 0, -1, 3);
    CHECK(couch.is_at("menu.quit"));
    couch.move_mouse({quit.x, quit.y + 100});
    couch.push("left", 0, -1, 3);
    CHECK_FALSE(couch.is_at("menu.quit"));
}

TEST_CASE("Every window of the menu can be used with the cross") {
    for (const auto language : {l10n::Language::English, l10n::Language::Russian}) {
        Couch couch("", language);
        const std::string code(l10n::language_code(language));
        const auto name = [&](std::string_view picture) {
            return std::format("pad_{}_{}", picture, code);
        };
        const auto look = [&](std::string_view picture) {
            couch.look_around(name(picture).c_str());
        };
        couch.press("a");
        look("menu");
        couch.choose("menu.options");
        look("options");
        for (int i = 0; i < 20; ++i) {
            couch.press("dpdown");
        }
        look("options_end");
        couch.press("b");

        couch.choose("menu.characters");
        look("create_where");
        couch.choose("button.next");
        look("create_skills");
        couch.choose("button.next");
        look("create_look");
        couch.choose("button.next");
        look("create_name");
        couch.press("start");  // the suggested name is good enough
        CHECK(couch.player_files().list("Roster").size() == 1);
        while (couch.lobby()->windows().size() > 1) {
            couch.press("b");
        }
        couch.choose("menu.saved_tomes");
        look("saved");
        couch.press("b");

        couch.choose("menu.new_tome");
        look("tomes");
        couch.choose("row 2");
        couch.choose("button.play");
        look("gather");
        couch.choose("button.add_ready");
        couch.choose("row 0");
        couch.press("a");  // twice in the same place
        look("gather_party");
        couch.choose("button.play");
        REQUIRE(couch.lobby() == nullptr);
        CHECK(couch.game().tome.name == "The Hunt");
        CHECK(couch.game().tome.creatures.size() == 4);
    }
}

TEST_CASE("Every window of a tome can be used with the cross") {
    for (const auto language : {l10n::Language::English, l10n::Language::Russian}) {
        Couch couch("The Ninth Mirror", language);
        const std::string code(l10n::language_code(language));
        const auto look = [&](std::string_view picture) {
            couch.look_around(std::format("pad_{}_{}", picture, code).c_str());
        };
        couch.close_windows();
        look("map");

        couch.press("lefttrigger");
        CHECK(couch.shows<ItemsWindow>());
        look("items");
        couch.choose("button.status");
        look("status");
        couch.press("b");
        CHECK_FALSE(couch.window_is_open());

        couch.press("righttrigger");
        CHECK(couch.shows<SkillsWindow>());
        look("skills");
        couch.choose("button.done");
        core::ensure_encounter(couch.game());  // the ground under the party
        const auto torch = couch.game().encounter->items.add();
        torch->name = "Torch";
        torch->picture = "staff.bmp";
        couch.press("x");
        CHECK(couch.shows<ItemsWindow>());
        look("search");
        couch.press("b");

        couch.press("back");
        look("journal");
        couch.press("back");

        couch.press("start");
        CHECK(couch.shows<MenuWindow>());
        look("game_menu");
        couch.choose("menu.save_tome");
        couch.play("wait 60");
        CHECK(couch.keyboard().is_open());
        look("save");
        couch.press("start");
        look("saved");
        while (couch.window_is_open()) {
            couch.press("b");
        }
        CHECK(core::list_saved_games(couch.player_files()).size() == 1);

        couch.press("start");
        couch.choose("menu.load_tome");
        look("load");
        couch.press("a");
        couch.press("a");  // twice in the same place
        CHECK_FALSE(couch.window_is_open());
    }
}

TEST_CASE("A gamepad types a name") {
    Couch couch("", l10n::Language::Russian);
    couch.press("a");
    couch.choose("menu.characters");
    for (int page = 0; page < 3; ++page) {
        couch.choose("button.next");
    }
    couch.play("wait 60");
    REQUIRE(couch.keyboard().is_open());
    CHECK(couch.is_at("Р"));  // it goes to the middle of the keys by itself

    // The first letter replaces the suggested name, and X erases the last one.
    for (const char* letter : {"Н", "и", "р", "а"}) {
        couch.choose(letter);
    }
    couch.press("x");
    couch.choose("ы");
    couch.press("y");
    couch.choose("Л");
    couch.press("dpright");
    couch.press("a");
    CHECK(couch.typed_text() == "Ниры Лд");
    couch.press("start");
    couch.play("wait 60");
    CHECK_FALSE(couch.keyboard().is_open());
    CHECK(couch.player_files().list("Roster") == std::vector<std::string>{"Ниры Лд.rsc"});
}

TEST_CASE("On the map the cross walks and the right stick looks around") {
    Couch couch("The Hunt");
    couch.close_windows();
    const core::Map& map = *couch.game().map;
    const core::Point party = couch.game().position();
    const core::Point corner{map.left, map.top};
    couch.push("right", 1, 0, 20);
    CHECK(couch.game().position() == party);
    CHECK(core::Point{map.left, map.top} != corner);

    // One of the four ways is free.
    for (const char* way : {"dpup", "dpright", "dpdown", "dpleft"}) {
        if (couch.game().position() == party) {
            couch.press(way);
            couch.play("wait 60");
            couch.close_windows();
        }
    }
    CHECK(couch.game().position() != party);
}

TEST_CASE("The shoulder buttons choose another member of the party") {
    Couch couch("The Ninth Mirror");
    couch.close_windows();
    const auto& party = couch.game().tome.creatures;
    const auto& active = couch.game().active;
    REQUIRE(active == party[0]);
    couch.press("rightshoulder");
    CHECK(active == party[1]);
    couch.press("lefttrigger");
    couch.press("rightshoulder");
    CHECK(active == party[2]);
    couch.press("leftshoulder");
    couch.press("leftshoulder");
    couch.press("leftshoulder");
    CHECK(active == party[party.size() - 1]);
    CHECK(couch.shows<ItemsWindow>());
}

TEST_CASE("Windows come closer to a gamepad in a small window") {
    RunningGame running("", l10n::Language::English, 1, {800, 600});
    running.play("wait 40");
    CHECK_FALSE(running.view().is_close());
    running.play("pad a\nwait 40");
    CHECK(running.view().is_close());
}
