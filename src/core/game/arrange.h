// Where things lie in the windows: on the body, in the bag, in a chest. A thing takes as many
// cells as its picture, so the screen gives the sizes.
#pragma once

#include <functional>
#include <vector>

#include "core/model/model.h"

namespace ors::core {

struct CellSize {
    int columns = 1;
    int rows = 1;
};
using SizeInCells = std::function<CellSize(const Item&)>;

struct ItemCells {
    std::vector<ItemPtr> cells;  // by numbers from 1, a thing is in each cell that it covers
    bool too_many = false;       // something has found no place
};

constexpr int first_bag_cell = 49;
constexpr int last_bag_cell = 128;
constexpr int last_container_cell = 80;
constexpr int bag_columns = 8;

/// The body has the cells 1-48 in blocks of two columns, the bag the rest in rows of eight. What
/// finds no place on the body goes to the bag and is not worn any more, scripts do not notice it.
/// 2004:Dt_Main.frm:2204
ItemCells arrange_inventory(const Collection<Item>& items, const SizeInCells& size_of);

/// 80 cells in rows of eight. 2004:Dt_Main.frm:9180
ItemCells arrange_container(const Collection<Item>& items, const SizeInCells& size_of);

/// Those that are in view make room for the others. 2004:Dt_Main.frm:1966
void show_other_items(Collection<Item>& items);

}  // namespace ors::core
