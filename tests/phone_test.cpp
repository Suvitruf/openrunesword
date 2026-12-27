// A small display and no mouse: windows come closer, keys and large buttons are on the screen.
#include <doctest/doctest.h>

#include <algorithm>
#include <format>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

#include "app/screen.h"
#include "app/windows/items_window.h"
#include "app/windows/menu_window.h"
#include "app/windows/tome_menu.h"
#include "core/game/arrange.h"
#include "core/game/roster.h"
#include "core/text.h"
#include "engine/text.h"
#include "running_game.h"

using namespace ors;
using ors::tests::RunningGame;

namespace {

constexpr SDL_Point lying{915, 412};
constexpr SDL_Point standing{412, 915};

class Phone : public RunningGame {
public:
    explicit Phone(const char* tome, l10n::Language language = l10n::Language::English,
                   SDL_Point size = lying)
        : RunningGame(tome, language, 1, size) {}

    /// The view needs half a second to come to its place.
    void tap(float x, float y) { play(std::format("tap {} {}\nwait 40", x, y)); }
    void tap_key(std::string_view label) {
        CAPTURE(label);
        const auto place = place_of(label);
        REQUIRE(place);
        play(std::format("tap {} {}\nwait 1", place->x, place->y));
    }
    void type(std::string_view letters) {
        for (std::size_t end = 0; end < letters.size();) {
            const std::size_t begin = end;
            engine::next_character(letters, end);
            tap_key(letters.substr(begin, end - begin));
        }
    }
    bool sees(const SDL_FRect& area) {
        const SDL_FRect visible = view().visible();
        return area.x >= visible.x && area.y >= visible.y &&
               area.x + area.w <= visible.x + visible.w && area.y + area.h <= visible.y + visible.h;
    }
    /// On the left four of the large buttons, on the right the others.
    void tap_side_button(bool right, int number) {
        const SDL_FRect whole = view().whole();
        const float x = right ? whole.x + whole.w - 100 : whole.x + 100;
        tap(x, 93 + 138 * static_cast<float>(number));
    }
    template <class Window>
    bool shows() {
        return dynamic_cast<Window*>(adventure().windows().top()) != nullptr;
    }
};

}  // namespace

TEST_CASE("A finger types a name on the keys of the screen") {
    using app::tome_menu::at;
    Phone phone("", l10n::Language::Russian);
    CHECK_FALSE(phone.view().is_close());
    const auto next = at(496, 372, 0, 0);
    phone.tap(413, 306);  // Characters
    CHECK(phone.view().is_close());
    CHECK(phone.sees(at(0, 0, app::tome_menu::width, app::tome_menu::height)));
    for (int page = 0; page < 3; ++page) {
        CHECK_FALSE(phone.keyboard().is_open());
        phone.tap(next.x, next.y);
    }
    REQUIRE(phone.keyboard().is_open());
    phone.shot("phone_name");
    CHECK(phone.sees(at(276, 340, 285, 40)));  // the buttons of the window

    // Every word begins with a capital letter, the keys show it. The first letter replaces the
    // name that the window suggests.
    CHECK(phone.place_of("Й"));
    CHECK_FALSE(phone.place_of("й"));
    phone.type("Нира");
    CHECK(phone.place_of("й"));
    phone.tap_key("Стереть");
    phone.type("ы Из ");
    phone.tap_key("абв");
    phone.type("ёлок");
    phone.tap_key("EN");
    phone.type("-x");
    phone.tap_key("ABC");
    phone.type("Y2");
    CHECK(phone.typed_text() == "Ниры Из ёлок-xY2");
    phone.shot("phone_name_typed");

    SUBCASE("and closes the page") {
        phone.tap_key("Готово");
        phone.play("wait 40");
        CHECK(phone.player_files().list("Roster").size() == 1);
        CHECK_FALSE(phone.keyboard().is_open());
        CHECK(phone.typed_text().empty());
    }
    SUBCASE("and erases everything with one long touch") {
        const SDL_FPoint erase = *phone.place_of("Стереть");
        phone.play(std::format("hold {} {}\nhold {} {}\nhold {} {}", erase.x, erase.y, erase.x,
                               erase.y, erase.x, erase.y));
        CHECK(phone.typed_text().empty());
    }
    SUBCASE("and finds real keys") {
        phone.play("key Backspace\nwait 40");
        CHECK(phone.typed_text() == "Ниры Из ёлок-xY");
        CHECK_FALSE(phone.keyboard().is_open());
        CHECK(phone.sees(at(0, 0, app::tome_menu::width, app::tome_menu::height)));
        phone.tap(next.x - 200, next.y);
        CHECK(phone.keyboard().is_open());
    }
}

TEST_CASE("Windows come closer on a small display") {
    Phone phone("The Ninth Mirror");
    REQUIRE(phone.window_is_open());
    phone.play("wait 40");
    CHECK_FALSE(phone.view().is_close());  // nobody has touched it yet
    while (phone.window_is_open()) {
        phone.tap(400, 595);
        phone.play("key Return\nwait 5");
    }
    phone.play("wait 40");
    CHECK_FALSE(phone.view().is_close());

    const auto& party = phone.game().tome.creatures;
    phone.tap(40, 484);  // Equip
    REQUIRE(phone.shows<app::ItemsWindow>());
    CHECK(phone.view().is_close());
    CHECK(phone.sees({32, 32, 584, 436}));
    // The portraits are out of sight, so they stand beside the window as well.
    CHECK_FALSE(phone.sees({79, 500, 610, 80}));
    const auto beside = [](std::size_t member) {
        const auto column = static_cast<float>(member / 5);
        const auto row = static_cast<float>(member % 5);
        return SDL_FRect{624 + 90 * column, 32 + 80 * row, 90, 80};
    };
    CHECK(phone.sees(beside(party.size() - 1)));
    phone.shot("phone_items");
    phone.tap(beside(5).x + 40, beside(5).y + 40);
    CHECK(phone.game().active == party[5]);

    SUBCASE("a thing is dropped on a portrait there") {
        core::Creature& hero = *party[5];
        hero.items.clear();
        const auto torch = hero.items.add();
        torch->name = "Torch";
        torch->picture = "staff.bmp";
        phone.play("wait 2");
        phone.play(std::format("swipe 340 100 {} {}\nwait 3", beside(2).x + 40, beside(2).y + 40));
        CHECK(hero.items.empty());
        CHECK(party[2]->items[party[2]->items.size() - 1]->name == "Torch");
    }
    SUBCASE("two fingers may move the view, it stays there") {
        phone.play("pinch 100 100 2\nwait 40");
        CHECK_FALSE(phone.sees({32, 32, 584, 436}));
        const float scale = phone.view().scale();
        phone.tap(100, 100);
        CHECK(phone.view().scale() == scale);
    }
    phone.play("key Escape\nwait 40");
    CHECK_FALSE(phone.window_is_open());
    CHECK_FALSE(phone.view().is_close());
}

TEST_CASE("Portraits stay below a window if there is no room beside it") {
    Phone phone("The Ninth Mirror", l10n::Language::English, {800, 600});
    while (phone.window_is_open()) {
        phone.tap(400, 595);
        phone.play("key Return\nwait 5");
    }
    const auto& party = phone.game().tome.creatures;
    REQUIRE(party.size() == 7);
    phone.tap(40, 484);  // Equip
    REQUIRE(phone.shows<app::ItemsWindow>());
    CHECK(phone.sees({32, 32, 584, 436}));
    CHECK(phone.sees({79, 500, 610, 80}));
    phone.shot("small_screen_items");
    for (const app::Ui::Target& target : phone.targets()) {
        if (target.name.starts_with("member ")) {
            CAPTURE(target.name);
            CHECK(phone.sees(target.area));
        }
    }
    const auto place = phone.place_of("member 4");
    REQUIRE(place);
    phone.tap(place->x, place->y);
    CHECK(phone.game().active == party[4]);
}

TEST_CASE("Large buttons stand where the window has free room") {
    Phone phone("The Hunt", l10n::Language::Russian);
    phone.skip_introduction();
    const SDL_FRect whole = phone.view().whole();
    phone.play(std::format("click {} 93\nwait 3", whole.x + 100));
    CHECK_FALSE(phone.window_is_open());  // the mouse does not need them

    phone.tap(400, 595);
    phone.shot("phone_buttons");
    phone.tap_side_button(false, 0);
    CHECK(phone.shows<app::MenuWindow>());
    CHECK(phone.view().is_close());
    phone.play("key Escape\nwait 40");
    phone.tap_side_button(false, 2);
    CHECK(phone.shows<app::ItemsWindow>());
    phone.play("key Escape\nwait 40");
    phone.tap_side_button(true, 0);  // Search
    CHECK(phone.window_is_open());
}

TEST_CASE("There is one more large button where the party can camp") {
    for (const SDL_Point size : {lying, standing}) {
        Phone phone("The Hunt", l10n::Language::Russian, size);
        phone.skip_introduction();
        phone.tap(400, 595);
        core::Game& game = phone.game();
        game.rules = core::community_rules();
        game.map->generate |= core::Map::CanRest;
        phone.play("wait 1");
        phone.shot(size.x > size.y ? "phone_camp" : "phone_camp_standing");

        // Large buttons are outside of the picture of the original.
        const SDL_FRect whole = phone.view().whole();
        const SDL_FRect picture{0, 0, app::screen_width, app::screen_height};
        std::vector<SDL_FRect> large;
        std::optional<SDL_FRect> camp;
        for (const app::Ui::Target& target : phone.targets()) {
            const SDL_FRect& area = target.area;
            if (SDL_HasRectIntersectionFloat(&area, &picture)) {
                continue;
            }
            CHECK(area.x >= whole.x);
            CHECK(area.y >= whole.y);
            CHECK(area.x + area.w <= whole.x + whole.w);
            CHECK(area.y + area.h <= whole.y + whole.h);
            for (const SDL_FRect& other : large) {
                CHECK_FALSE(SDL_HasRectIntersectionFloat(&area, &other));
            }
            large.push_back(area);
            if (target.name == "Привал") {
                camp = area;
            }
        }
        CHECK(large.size() == 9);
        REQUIRE(camp);
        const int turn = game.tome.turn;
        phone.tap(camp->x + camp->w / 2, camp->y + camp->h / 2);
        CHECK(game.tome.turn != turn);
    }
}

TEST_CASE("Large buttons are below the picture when the phone stands") {
    Phone phone("The Hunt", l10n::Language::English, standing);
    phone.skip_introduction();
    phone.tap(400, 595);
    phone.shot("phone_standing");
    const SDL_FRect whole = phone.view().whole();
    REQUIRE(whole.h > 1700);
    // Menu, Journal, Equip and Skills are nearer to the hand.
    phone.tap(500, 760);
    CHECK(phone.shows<app::ItemsWindow>());
    phone.shot("phone_standing_items");
    CHECK(phone.sees({32, 32, 584, 436}));
    CHECK(phone.sees({79, 500, 610, 80}));  // and the row of portraits
}
