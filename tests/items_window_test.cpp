// The player drags things between the body, the bag, chests, friends and the ground.
#include "app/windows/items_window.h"

#include <doctest/doctest.h>

#include <algorithm>
#include <format>
#include <memory>
#include <optional>
#include <string>

#include "core/game/items.h"
#include "running_game.h"

using namespace ors;
using ors::tests::RunningGame;

namespace {

// Middles of cells on the screen, see the numbers of cells in core/game/arrange.h.
constexpr SDL_FPoint hand{32 + 22 + 17, 32 + 244 + 17};
constexpr SDL_FPoint bag_cell(int column, int row) {
    return {32 + 290 + 17 + 34.0F * static_cast<float>(column),
            32 + 44 + 17 + 34.0F * static_cast<float>(row)};
}
constexpr SDL_FPoint ground_cell(int column, int row) {
    return {32 + 23 + 17 + 34.0F * static_cast<float>(column),
            32 + 45 + 17 + 34.0F * static_cast<float>(row)};
}
/// Inside a container that is open while the party searches.
constexpr SDL_FPoint chest_cell(int column, int row) {
    return {348 + 23 + 17 + 34.0F * static_cast<float>(column),
            32 + 45 + 17 + 34.0F * static_cast<float>(row)};
}
constexpr SDL_FPoint portrait(int place) {
    return {79 + 36 + 33 + 122.0F * static_cast<float>(place), 540};
}
constexpr SDL_FPoint map{700, 250};

class Things : public RunningGame {
public:
    explicit Things(l10n::Language language = l10n::Language::English)
        : RunningGame("The Ninth Mirror", language) {
        skip_introduction();
        for (const auto& member : game().tome.creatures) {
            member->items.clear();
        }
        core::ensure_encounter(game());  // the ground under the party
        ground().clear();
    }
    core::Collection<core::Item>& ground() { return game().encounter->items; }
    core::Creature& hero() { return *game().active; }

    static core::ItemPtr add(core::Collection<core::Item>& items, const char* name,
                             const char* picture,
                             core::ItemFamily family = core::ItemFamily::None) {
        const auto item = items.add();
        item->name = name;
        item->picture = picture;
        item->family = static_cast<int>(family);
        item->set_wear_type(core::Item::OneHand);
        item->count = 1;
        item->own_weight = 2;
        item->own_bulk = 1;
        return item;
    }
    static core::ItemPtr add_sword(core::Collection<core::Item>& items) {
        const auto sword = add(items, "Long Sword", "sword.bmp", core::ItemFamily::Weapon);
        sword->damage = 8;
        return sword;
    }
    static core::ItemPtr add_torch(core::Collection<core::Item>& items) {
        return add(items, "Torch", "staff.bmp");
    }
    static core::ItemPtr add_chest(core::Collection<core::Item>& items) {
        const auto chest = add(items, "Wooden Chest", "chest1.bmp");
        chest->capacity = 100;
        chest->own_weight = 10;
        return chest;
    }

    void drag(SDL_FPoint from, SDL_FPoint to) {
        play(std::format("drag {} {} {} {}\nwait 3", from.x, from.y, to.x, to.y));
    }
    void click(SDL_FPoint point) { play(std::format("click {} {}\nwait 3", point.x, point.y)); }
    void right_click(SDL_FPoint point) {
        play(std::format("right {} {}\nwait 3", point.x, point.y));
    }
    void press(const char* key) { play(std::format("key {}\nwait 3", key)); }

    void tap(SDL_FPoint point) { play(std::format("tap {} {}\nwait 3", point.x, point.y)); }
    /// The names of the rows in the menu of a thing. While it is open, nothing else can be touched.
    std::string menu() {
        std::string names;
        for (const auto& row : targets()) {
            names += (names.empty() ? "" : ", ") + row.name;
        }
        return names;
    }
    bool has_menu() { return !place_of("button.done"); }
    void choose(const char* label) {
        CAPTURE(label);
        const auto place = place_of(label);
        REQUIRE(place);
        tap(*place);
    }
};

bool has(const core::Collection<core::Item>& items, const char* name) {
    return std::any_of(items.begin(), items.end(),
                       [&](const core::ItemPtr& item) { return item->name == name; });
}

}  // namespace

TEST_CASE("the hero puts a sword on, takes it off and gives it away") {
    Things running;
    core::Creature& hero = running.hero();
    const auto sword = running.add_sword(hero.items);
    running.press("e");
    REQUIRE(running.window_is_open());
    CHECK(sword->inventory_spot == core::first_bag_cell);
    running.shot("inventory");

    running.drag(bag_cell(0, 0), hand);
    CHECK(sword->is_ready());
    CHECK(sword->inventory_spot == 33);
    CHECK(hero.item_in_hand() == sword);
    running.play(std::format("move {} {}\nwait 2", hand.x, hand.y));
    running.shot("inventory_hint");

    // Back into the bag: it takes the first free cells, wherever the player drops it.
    running.drag(hand, bag_cell(5, 4));
    REQUIRE(hero.items.size() == 1);
    CHECK_FALSE(hero.items[0]->is_ready());
    CHECK(hero.items[0]->inventory_spot == core::first_bag_cell);
    // In the bag it lies where the player likes.
    running.drag(bag_cell(0, 0), bag_cell(5, 4));
    CHECK(hero.items[0]->inventory_spot == core::first_bag_cell + 4 * 8 + 5);

    running.drag(bag_cell(5, 4), portrait(2));
    CHECK(hero.items.empty());
    CHECK(has(running.game().tome.creatures[2]->items, "Long Sword"));

    running.press("Escape");
    CHECK_FALSE(running.window_is_open());
}

TEST_CASE("a click does not move a thing, dropping on the map leaves it there") {
    Things running;
    core::Creature& hero = running.hero();
    const auto torch = running.add_torch(hero.items);
    running.press("e");
    running.click(bag_cell(0, 0));
    CHECK(torch->inventory_spot == core::first_bag_cell);
    CHECK(hero.items.size() == 1);

    running.drag(bag_cell(0, 0), map);
    CHECK(hero.items.empty());
    CHECK(has(running.ground(), "Torch"));
    CHECK(running.window_is_open());

    // The hero finds it again.
    running.press("Escape");
    running.press("s");
    REQUIRE(running.window_is_open());
    running.shot("search");
    running.drag(ground_cell(0, 0), portrait(0));
    CHECK(has(hero.items, "Torch"));
    CHECK(running.ground().empty());
}

TEST_CASE("a chest is opened, filled and emptied") {
    Things running;
    core::Creature& hero = running.hero();
    const auto chest = running.add_chest(running.ground());
    running.add_torch(chest->items);
    running.add_sword(chest->items);
    running.press("s");
    REQUIRE(running.window_is_open());
    running.right_click(ground_cell(0, 0));
    running.shot("chest");
    CHECK(chest->items.size() == 2);

    // From the chest to the ground and to a friend.
    running.drag(chest_cell(0, 0), ground_cell(6, 6));
    CHECK(has(running.ground(), "Torch"));
    CHECK(chest->items.size() == 1);
    running.drag({chest->items[0]->inventory_spot == 1 ? chest_cell(0, 0) : chest_cell(2, 0)},
                 portrait(1));
    CHECK(chest->items.empty());
    CHECK(has(running.game().tome.creatures[1]->items, "Long Sword"));

    // Enter closes the chest, then the window.
    running.press("Return");
    CHECK(running.window_is_open());
    running.click({32 + 118 + 45, 32 + 406 + 9});  // Take All
    CHECK_FALSE(running.window_is_open());
    CHECK(running.ground().empty());
    CHECK(has(hero.items, "Torch"));
    CHECK(has(hero.items, "Wooden Chest"));
}

TEST_CASE("the bag of a friend is one click away") {
    Things running(l10n::Language::Russian);
    const auto& party = running.game().tome.creatures;
    const auto chest = running.add_chest(party[0]->items);
    running.add_sword(chest->items);
    running.press("e");
    running.right_click(bag_cell(0, 0));  // the chest is open now
    running.click(portrait(3));
    CHECK(running.game().active == party[3]);
    CHECK(running.window_is_open());
    running.shot("inventory_chest");

    // Its window lies over the figure, things go from it to the member who is chosen now.
    running.drag({23 + 17, 32 + 45 + 17}, bag_cell(4, 4));
    CHECK(has(party[3]->items, "Long Sword"));
    CHECK(chest->items.empty());
}

TEST_CASE("a locked chest is opened by force") {
    Things running;
    const auto chest = running.add_chest(running.ground());
    chest->family = static_cast<int>(core::ItemFamily::Locked);
    running.add_sword(chest->items);
    running.hero().strength = 50;  // always enough: the chance is twice as much
    running.press("s");
    running.right_click(ground_cell(0, 0));
    running.shot("locked_chest");
    CHECK(chest->is_family(core::ItemFamily::Locked));

    running.press("Return");  // the button on the left is Bash
    for (int i = 0; i < 10 && chest->is_family(core::ItemFamily::Locked); ++i) {
        running.press("Return");
    }
    CHECK_FALSE(chest->is_family(core::ItemFamily::Locked));
    CHECK(running.window_is_open());
}

TEST_CASE("the window of a thing explains and offers to use it") {
    Things running;
    core::Creature& hero = running.hero();
    const auto potion = running.add(hero.items, "Potion", "potion.bmp");
    potion->comments = "It smells of mint.";
    potion->set(core::Item::UseDescription, true);
    const auto script = potion->triggers.add();
    script->type = static_cast<int>(core::Event::OnUseInEncounter);
    running.press("e");
    running.right_click(bag_cell(0, 0));
    running.shot("examine");
    const int points = hero.action_points();
    running.press("Escape");  // nothing happens
    CHECK(hero.action_points() == points);
    CHECK(running.window_is_open());

    running.right_click(bag_cell(0, 0));
    running.press("Return");  // the button on the left is Use
    CHECK(hero.action_points() == points - 5);
    CHECK_FALSE(running.window_is_open());
}

TEST_CASE("things of 2.6.x show only what the hero understands") {
    for (const auto language : {l10n::Language::English, l10n::Language::Russian}) {
        const std::string suffix = language == l10n::Language::Russian ? "_ru" : "";
        CAPTURE(suffix);
        Things running(language);
        running.game().rules = core::community_rules();
        core::Creature& hero = running.hero();
        hero.level = 1;
        const auto sword = running.add_sword(hero.items);
        sword->comments = "The blade is as black as the night.";
        sword->set(core::Item::UseDescription, true);
        sword->set_min_level(1);
        sword->attack_bonus = 2;
        sword->defense = -1;
        sword->set_ready(true);
        running.add_chest(hero.items);
        const int points = hero.action_points();

        // The hero feels that there is more, and later finds it out.
        running.press("e");
        running.shot("equipment" + suffix);
        running.right_click(hand);
        running.shot("examine_sword" + suffix);
        running.press("Escape");
        CHECK_FALSE(sword->is_examined());
        hero.level = 3;
        running.right_click(hand);
        running.shot("examine_sword_again" + suffix);
        running.press("Escape");
        CHECK(sword->is_examined());
        running.play(std::format("move {} {}\nwait 2", hand.x, hand.y));
        running.shot("equipment_known" + suffix);

        // A chest may have a trap, and it opens only when the hero uses it.
        const SDL_FPoint chest = bag_cell(0, 0);
        running.right_click(chest);
        running.shot("trap_question" + suffix);
        running.press("Return");
        running.shot("examine_chest" + suffix);
        CHECK(running.place_of("button.empty") == std::nullopt);
        running.press("Return");
        CHECK(running.place_of("button.empty"));
        CHECK(hero.action_points() == points);
    }
}

TEST_CASE("a finger opens the menu of a thing") {
    Things running;
    core::Creature& hero = running.hero();
    const core::CreaturePtr friend_ = running.game().tome.creatures[2];
    const auto sword = running.add_sword(hero.items);
    running.press("e");
    running.tap(bag_cell(0, 0));
    running.shot("thing_menu");
    CHECK(running.menu() == "Examine, Use, Equip, Give to…, Drop");
    running.choose("Equip");
    CHECK(sword->is_ready());
    CHECK_FALSE(running.has_menu());

    running.tap(hand);
    CHECK(running.menu() == "Examine, Use, Take Off, Give to…, Drop");
    SUBCASE("and takes it off") {
        running.choose("Take Off");
        REQUIRE(hero.items.size() == 1);
        CHECK_FALSE(hero.items[0]->is_ready());
    }
    SUBCASE("and gives it to a friend") {
        running.choose("Give to…");
        running.shot("thing_menu_friends");
        running.choose(friend_->name.c_str());
        CHECK(hero.items.empty());
        CHECK(has(friend_->items, "Long Sword"));
    }
    SUBCASE("and leaves it") {
        running.choose("Drop");
        CHECK(hero.items.empty());
        CHECK(has(running.ground(), "Long Sword"));
    }
    SUBCASE("and looks at it") {
        running.choose("Examine, Use");
        CHECK(running.window_is_open());
        running.press("Escape");
        CHECK(sword->is_ready());
    }
    SUBCASE("and changes its mind") {
        // This touch does nothing else, though it is over a button.
        running.tap({32 + 482 + 45, 32 + 406 + 9});
        CHECK_FALSE(running.has_menu());
        CHECK(running.window_is_open());
        running.tap({32 + 482 + 45, 32 + 406 + 9});
        CHECK_FALSE(running.window_is_open());
    }
    SUBCASE("or drags it") {
        running.press("Escape");  // closes only the menu
        const SDL_FPoint place = portrait(2);
        running.play(std::format("swipe {} {} {} {}\nwait 3", hand.x, hand.y, place.x, place.y));
        CHECK(has(friend_->items, "Long Sword"));
    }
}

TEST_CASE("a gamepad opens the menu of a thing") {
    Things running;
    const core::CreaturePtr friend_ = running.game().tome.creatures[2];
    const auto sword = running.add_sword(running.hero().items);
    running.add_torch(running.hero().items);
    const auto press = [&](const char* button) {
        running.play(std::format("pad {}\nwait 3", button));
    };
    press("lefttrigger");
    // The first thing in the bag is under the pointer.
    const SDL_FPoint place = running.pointer();
    press("a");
    running.shot("thing_menu_gamepad");
    CHECK(running.menu() == "Examine, Use, Equip, Give to…, Drop");
    // The pointer goes to the first row by itself, and later it comes back.
    press("dpdown");
    press("a");
    CHECK(sword->is_ready());
    CHECK_FALSE(running.has_menu());
    CHECK(running.pointer().x == doctest::Approx(place.x));
    CHECK(running.pointer().y == doctest::Approx(place.y));

    SUBCASE("in the list of friends too") {
        press("dpleft");
        press("a");
        CHECK(running.menu() == "Examine, Use, Take Off, Give to…, Drop");
        press("dpdown");
        press("dpdown");
        press("a");
        running.shot("thing_menu_gamepad_friends");
        REQUIRE(running.place_of(friend_->name));
        press("dpdown");
        press("a");
        CHECK(has(friend_->items, "Long Sword"));
    }
    SUBCASE("and closes it") {
        press("dpright");
        press("a");
        CHECK(running.has_menu());
        press("b");
        CHECK_FALSE(running.has_menu());
        press("b");
        CHECK_FALSE(running.window_is_open());
    }
    SUBCASE("or carries it") {
        press("dpleft");
        running.play("pad a down\nwait 1\nstick left 0 -1 14\nwait 1");
        running.shot("thing_carried_gamepad");
        running.play("stick left 1 0 30\npad a up\nwait 3");
        CHECK(running.hero().items.size() == 2);
        CHECK_FALSE(running.hero().items[1]->is_ready());
    }
}

TEST_CASE("a finger takes things out of a chest") {
    Things running(l10n::Language::Russian);
    core::Creature& hero = running.hero();
    const auto chest = running.add_chest(running.ground());
    running.add_torch(chest->items);
    running.add_sword(running.ground());
    running.press("s");
    running.tap(ground_cell(0, 0));
    CHECK(running.menu() == "Осмотреть, Взять, Отдать…");
    running.choose("Осмотреть");
    running.tap(chest_cell(0, 0));
    CHECK(running.menu() == "Осмотреть, Взять, Отдать…, Бросить");
    running.shot("thing_menu_chest");
    running.choose("Взять");
    CHECK(has(hero.items, "Torch"));
    CHECK(chest->items.empty());

    const int cell = running.ground()[1]->inventory_spot;
    running.tap(ground_cell((cell - 1) % 8, (cell - 1) / 8));
    running.choose("Положить внутрь");
    CHECK(has(chest->items, "Long Sword"));
}

TEST_CASE("the party camps and reads what it has done") {
    for (const auto language : {l10n::Language::English, l10n::Language::Russian}) {
        Things running(language);
        const std::string code(l10n::language_code(language));
        constexpr const char* button = "button.camp";
        core::Game& game = running.game();
        game.encounter = std::make_shared<core::Encounter>();
        running.press("c");
        CHECK_FALSE(running.place_of(button));  // nobody sleeps by the rules of 2004
        const int turn = game.tome.turn;

        game.rules = core::community_rules();
        game.map->generate |= core::Map::CanRest;
        running.play("wait 1");
        REQUIRE(running.place_of(button));
        running.shot("camp_" + code);
        const core::CreaturePtr hero = game.active;
        hero->hp = 1;
        running.click(*running.place_of(button));
        CHECK(game.tome.turn != turn);
        CHECK(hero->hp > 1);
        REQUIRE(running.window_is_open());
        running.shot("camp_rested_" + code);
        running.press("Return");
        game.rest.turns_awake = 21;
        running.press("c");
        REQUIRE(running.window_is_open());
        running.shot("camp_not_tired_" + code);
        running.press("Return");

        core::Creature::Infos& deeds = hero->record();
        CHECK(deeds.age > 0);
        deeds.age = 1'139'800;
        deeds.hits = 14;
        deeds.misses = 5;
        deeds.record_xp = 12345;
        deeds.killed_by = "a Giant Rat";
        deeds.died_on = "22nd day of the 10th moon of the year 5000";
        running.press("z");
        REQUIRE(running.window_is_open());
        running.shot("deeds_" + code);
        running.drag({585, 104}, {585, 440});  // the scroll bar
        for (int i = 0; i < 3; ++i) {
            running.click({585, 407});  // the arrow below it
        }
        running.shot("deeds_below_" + code);
        running.press("Escape");
        CHECK_FALSE(running.window_is_open());
    }
}

TEST_CASE("the page of status follows the chosen member") {
    for (const auto language : {l10n::Language::English, l10n::Language::Russian}) {
        Things running(language);
        const auto& party = running.game().tome.creatures;
        party[1]->experience = 12345;
        running.press("z");
        REQUIRE(running.window_is_open());
        running.click(portrait(1));
        CHECK(running.game().active == party[1]);
        running.shot(std::format("status_{}", l10n::language_code(language)));
        running.press("e");  // the page of things
        CHECK(running.window_is_open());
        running.press("e");  // the same key closes the window
        CHECK_FALSE(running.window_is_open());
    }
}
