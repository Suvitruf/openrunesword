// Fingers instead of a mouse.
#include <doctest/doctest.h>

#include <format>

#include "app/adventure.h"
#include "app/ui/fingers.h"
#include "app/windows/dialog_window.h"
#include "app/windows/items_window.h"
#include "running_game.h"

using namespace ors;
using namespace ors::app;
using ors::tests::RunningGame;

namespace {

/// A window of twice the size of the logical screen.
struct Glass {
    engine::View view{{800, 600}};
    InputQueue queue{};
    Fingers fingers{view, queue};
    Uint64 now = SDL_NS_PER_SECOND;

    Glass() { view.set_window({1600, 1200}); }

    /// In units of the logical screen, as it is without a pinch.
    void send(SDL_EventType type, SDL_FingerID finger, float x, float y) {
        SDL_TouchFingerEvent event{};
        event.type = type;
        event.timestamp = now;
        event.fingerID = finger;
        event.x = x / 800;
        event.y = y / 600;
        fingers.add(event);
    }
    void tap(float x, float y) {
        send(SDL_EVENT_FINGER_DOWN, 1, x, y);
        send(SDL_EVENT_FINGER_UP, 1, x, y);
    }
};

bool is_outside(const Input& input) { return input.mouse.x == outside.x; }

}  // namespace

TEST_CASE("One finger works like the left button") {
    Glass glass;
    CHECK_FALSE(glass.queue.next_frame().by_finger());

    glass.send(SDL_EVENT_FINGER_DOWN, 7, 100, 50);
    Input input = glass.queue.next_frame();
    CHECK((input.pressed && input.held && input.by_finger()));
    CHECK((input.mouse.x == doctest::Approx(100) && input.mouse.y == doctest::Approx(50)));
    glass.send(SDL_EVENT_FINGER_MOTION, 7, 140, 60);
    input = glass.queue.next_frame();
    CHECK((!input.pressed && input.held && input.mouse.x == doctest::Approx(140)));
    glass.send(SDL_EVENT_FINGER_UP, 7, 150, 60);
    input = glass.queue.next_frame();
    CHECK((input.released && !input.held && input.mouse.x == doctest::Approx(150)));
    // It does not point at anything when it is up.
    input = glass.queue.next_frame();
    CHECK((is_outside(input) && input.by_finger()));

    SUBCASE("until the mouse moves") {
        SDL_Event event{};
        event.type = SDL_EVENT_MOUSE_MOTION;
        event.motion.which = 1;
        event.motion.x = 5;
        glass.queue.add(event);
        CHECK_FALSE(glass.queue.next_frame().by_finger());
    }
}

TEST_CASE("Two touches in the same place are a double click") {
    const auto second_tap = [](float x, Uint64 milliseconds) {
        Glass glass;
        glass.tap(100, 100);
        glass.now += milliseconds * SDL_NS_PER_MS;
        glass.tap(x, 100);
        int clicks = 0;
        int double_clicks = 0;
        for (int i = 0; i < 6; ++i) {
            const Input input = glass.queue.next_frame();
            clicks += input.released ? 1 : 0;
            double_clicks += input.double_click ? 1 : 0;
        }
        CHECK(clicks == 2);
        return double_clicks == 1;
    };
    CHECK(second_tap(110, 200));
    CHECK_FALSE(second_tap(110, 700));
    CHECK_FALSE(second_tap(200, 200));
}

TEST_CASE("Two fingers bring the picture closer") {
    Glass glass;
    glass.send(SDL_EVENT_FINGER_DOWN, 1, 300, 300);
    CHECK(glass.queue.next_frame().held);
    glass.send(SDL_EVENT_FINGER_DOWN, 2, 500, 300);
    // The first touch was not a click.
    Input input = glass.queue.next_frame();
    CHECK((!input.held && !input.released && is_outside(input)));

    glass.send(SDL_EVENT_FINGER_MOTION, 1, 200, 300);
    glass.send(SDL_EVENT_FINGER_MOTION, 2, 600, 300);
    CHECK(glass.view.scale() == doctest::Approx(4));
    const SDL_FPoint middle = glass.view.to_screen({800, 600});
    CHECK((middle.x == doctest::Approx(400) && middle.y == doctest::Approx(300)));

    glass.send(SDL_EVENT_FINGER_UP, 2, 600, 300);
    glass.send(SDL_EVENT_FINGER_MOTION, 1, 250, 300);
    glass.send(SDL_EVENT_FINGER_UP, 1, 250, 300);
    for (int i = 0; i < 4; ++i) {
        input = glass.queue.next_frame();
        CHECK((!input.pressed && !input.held && !input.released));
    }
    // Now one finger points at things again.
    glass.tap(400, 300);
    input = glass.queue.next_frame();
    CHECK((input.pressed && input.mouse.x == doctest::Approx(400)));
}

TEST_CASE("A finger that the system has taken does nothing") {
    Glass glass;
    glass.send(SDL_EVENT_FINGER_DOWN, 1, 300, 300);
    glass.queue.next_frame();
    SUBCASE("by an event") { glass.send(SDL_EVENT_FINGER_CANCELED, 1, 300, 300); }
    SUBCASE("without any") { glass.fingers.forget(); }
    const Input input = glass.queue.next_frame();
    CHECK((!input.held && !input.released && is_outside(input)));
    glass.tap(100, 100);
    CHECK(glass.queue.next_frame().pressed);
}

TEST_CASE("A finger scrolls the map and walks") {
    RunningGame running("The Hunt");
    running.skip_introduction();
    running.play("wait 60");
    const core::Map& map = *running.game().map;
    const core::Point party = running.game().position();
    const core::Point before{map.left, map.top};

    running.play("swipe 400 250 208 250\nwait 60");
    CHECK(running.game().position() == party);
    // The first 24 of 192 units show that it is not a touch. A cell is 96 units wide.
    const SDL_FPoint old_corner = floor_position(before);
    const SDL_FPoint corner = floor_position({map.left, map.top});
    CHECK(corner.x - old_corner.x == doctest::Approx(168).epsilon(0.2));
    CHECK(corner.y == old_corner.y);

    // The cell where the party stands has gone with the map.
    AdventureScreen& screen = running.adventure().screen();
    const SDL_FPoint floor = floor_position(party);
    const float x = MapView::area.x + floor.x - old_corner.x - 168 + cell_width / 2;
    const float y = MapView::area.y + floor.y - old_corner.y + cell_height / 2;
    CHECK(screen.map_view().cell_under({x, y}) == party);
    CHECK(screen.map_view().cell_under({x + 168, y}) != party);

    // Not too far away from the party
    for (int i = 0; i < 10; ++i) {
        running.play("swipe 700 250 100 250");
    }
    const SDL_FPoint last = floor_position({map.left, map.top});
    CHECK(last.x - old_corner.x < 1000);
}

TEST_CASE("A touch near a small button presses it") {
    RunningGame running("The Hunt");
    running.skip_introduction();
    // The button "Equip" ends at 493, there is nothing between it and the portraits.
    running.play("tap 85 497\nwait 3");
    REQUIRE(running.window_is_open());
    CHECK(dynamic_cast<ItemsWindow*>(running.adventure().windows().top()) != nullptr);
    // Nothing is near this place.
    running.play("tap 60 440\nwait 3");
    CHECK(running.window_is_open());
    // The button "Done" is there from 514 to 604 and from 438 to 456.
    running.play("tap 607 459\nwait 3");
    CHECK_FALSE(running.window_is_open());
}

TEST_CASE("A finger that stays in its place is the right button") {
    RunningGame running("The Ninth Mirror");
    running.skip_introduction();
    running.play("key e\nwait 3");
    auto* const items = dynamic_cast<ItemsWindow*>(running.adventure().windows().top());
    REQUIRE(items != nullptr);
    const core::ItemPtr weapon = running.game().active->item_in_hand();
    const SDL_FPoint corner = items->corner_of(core::ItemList::Worn, weapon->inventory_spot);
    running.play(std::format("hold {} {}\nwait 3", corner.x + 10, corner.y + 10));
    CHECK(dynamic_cast<DialogWindow*>(running.adventure().windows().top()) != nullptr);
}
