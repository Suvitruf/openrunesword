// Places of things on the body, in the bag and in a chest.
#include "core/game/arrange.h"

#include <doctest/doctest.h>

#include <cstddef>
#include <map>
#include <string>
#include <vector>

using namespace ors::core;

namespace {

struct Things {
    Collection<Item> items;
    std::map<const Item*, CellSize> sizes;

    ItemPtr add(CellSize size, int wear = Item::OneHand, bool ready = false) {
        const ItemPtr item = items.add();
        item->family = static_cast<int>(ItemFamily::Armor);  // others go to a hand
        item->set_wear_type(wear);
        item->set_ready(ready);
        sizes[item.get()] = size;
        return item;
    }
    SizeInCells size_of() const {
        return [this](const Item& item) { return sizes.at(&item); };
    }
    ItemCells inventory() { return arrange_inventory(items, size_of()); }
    ItemCells container() { return arrange_container(items, size_of()); }
};

std::vector<int> cells_with(const ItemCells& all, const ItemPtr& item) {
    std::vector<int> result;
    for (std::size_t cell = 1; cell < all.cells.size(); ++cell) {
        if (all.cells[cell] == item) {
            result.push_back(static_cast<int>(cell));
        }
    }
    return result;
}

using Cells = std::vector<int>;

}  // namespace

TEST_CASE("things fill the bag from the first free cell") {
    Things things;
    const auto sword = things.add({1, 3});
    const auto shield = things.add({2, 2});
    const auto ring = things.add({1, 1});
    ItemCells cells = things.inventory();
    CHECK(cells_with(cells, sword) == Cells{49, 57, 65});
    CHECK(cells_with(cells, shield) == Cells{50, 51, 58, 59});
    CHECK(cells_with(cells, ring) == Cells{52});
    CHECK_FALSE(cells.too_many);

    // The place is kept when something else goes away.
    things.items.remove(sword);
    cells = things.inventory();
    CHECK(shield->inventory_spot == 50);

    // A thing that the player has put over another one looks for a new place.
    ring->inventory_spot = 58;
    cells = things.inventory();
    CHECK(cells_with(cells, shield) == Cells{50, 51, 58, 59});
    CHECK(cells_with(cells, ring) == Cells{49});
}

TEST_CASE("a wide thing does not go over the edge") {
    Things things;
    for (int i = 0; i < 7; ++i) {
        things.add({1, 1});
    }
    const auto wide = things.add({2, 1});
    CHECK(cells_with(things.inventory(), wide) == Cells{57, 58});
    wide->inventory_spot = 64;  // the last column
    CHECK(cells_with(things.inventory(), wide) == Cells{57, 58});

    const auto tall = things.add({1, 3});
    tall->inventory_spot = 121;  // the last row
    CHECK(cells_with(things.inventory(), tall) == Cells{56, 64, 72});
}

TEST_CASE("worn things have their own places on the body") {
    Things things;
    const auto wear = [&](int type, CellSize size) { return things.add(size, type, true); };
    const auto armor = wear(Item::Body, {2, 2});
    const auto shirt = wear(Item::Body, {2, 1});
    const auto helm = wear(Item::Helm, {2, 2});
    const auto shield = wear(Item::Shield, {2, 3});
    const auto boots = wear(Item::Boots, {2, 2});
    const auto necklace = wear(Item::Necklace, {1, 1});
    const auto sword = wear(Item::OneHand, {1, 3});
    const auto pack = wear(Item::Backpack, {2, 2});
    const auto second_pack = wear(Item::Backpack, {2, 2});
    std::vector<ItemPtr> rings;
    for (int i = 0; i < 8; ++i) {
        rings.push_back(wear(i < 6 ? Item::Ring : Item::Glove, {1, 1}));
    }
    const ItemCells cells = things.inventory();
    CHECK(cells_with(cells, armor) == Cells{27, 28, 29, 30});
    CHECK(cells_with(cells, shirt) == Cells{31, 32});
    CHECK(cells_with(cells, helm) == Cells{13, 14, 15, 16});
    CHECK(cells_with(cells, shield) == Cells{39, 40, 41, 42, 43, 44});
    CHECK(cells_with(cells, boots) == Cells{45, 46, 47, 48});
    CHECK(cells_with(cells, necklace) == Cells{25});
    CHECK(cells_with(cells, sword) == Cells{33, 35, 37});
    CHECK(cells_with(cells, pack) == Cells{1, 2, 3, 4});
    CHECK(cells_with(cells, second_pack) == Cells{7, 8, 9, 10});
    CHECK(rings.front()->inventory_spot == 17);
    CHECK(rings[4]->inventory_spot == 21);
    CHECK(rings.back()->inventory_spot == 24);
    CHECK_FALSE(cells.too_many);
}

TEST_CASE("what finds no place on the body is taken off") {
    Things things;
    const auto belt = things.add({2, 1}, Item::Belt, true);
    const auto wide_belt = things.add({2, 2}, Item::Belt, true);
    wide_belt->inventory_spot = 31;  // from an old saved game
    const ItemCells cells = things.inventory();
    CHECK(belt->is_ready());
    CHECK_FALSE(wide_belt->is_ready());
    CHECK(cells_with(cells, wide_belt) == Cells{49, 50, 57, 58});
}

TEST_CASE("the others are shown when a chest is too full") {
    Things things;
    for (int i = 0; i < 9; ++i) {
        things.add({2, 3})->name = std::to_string(i);
    }
    const auto large = things.add({2, 3});
    const auto small = things.add({1, 1});
    for (int i = 0; i < 4; ++i) {
        things.add({2, 3});
    }
    ItemCells cells = things.container();
    CHECK(cells.cells.size() == 81);
    CHECK(cells.too_many);
    CHECK(large->inventory_spot == 1 + 2 * 24 + 2);  // the third row of four things
    CHECK(small->inventory_spot == 53);              // the next free cell
    const ItemPtr last = things.items[things.items.size() - 1];
    CHECK(last->inventory_spot == 0);

    show_other_items(things.items);
    CHECK(things.items.size() == 15);
    CHECK(things.items[0]->inventory_spot == 0);
    cells = things.container();
    CHECK(last->inventory_spot > 0);
}
