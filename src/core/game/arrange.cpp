#include "core/game/arrange.h"

#include <cstddef>
#include <initializer_list>
#include <utility>

namespace ors::core {
namespace {

/// Cells in rows, from the first number to the last one.
struct Block {
    int first;
    int last;
    int columns;
};

constexpr Block bag{first_bag_cell, last_bag_cell, bag_columns};
constexpr Block container{1, last_container_cell, bag_columns};

class Arrangement {
public:
    Arrangement(int cell_count, const SizeInCells& size_of) : size_of_(size_of) {
        result_.cells.resize(static_cast<std::size_t>(cell_count) + 1);
    }

    /// Puts a thing where it was the last time, or into the first free place. 2004:Dt_Main.frm:2059
    bool put(const ItemPtr& item, std::initializer_list<Block> blocks) {
        const CellSize size = size_of_(*item);
        const int wish = std::exchange(item->inventory_spot, 0);
        for (const Block& block : blocks) {
            const int first = wish > 0 ? wish : block.first;
            const int last = wish > 0 ? wish : block.last;
            for (int cell = first; cell <= last; ++cell) {
                if (fits(cell, size, block)) {
                    for (int row = 0; row < size.rows; ++row) {
                        for (int column = 0; column < size.columns; ++column) {
                            at(cell + row * block.columns + column) = item;
                        }
                    }
                    item->inventory_spot = cell;
                    return true;
                }
            }
        }
        return false;
    }

    /// Things that have a place already keep it if they can.
    template <class Put>
    ItemCells arrange(const Collection<Item>& items, const Put& put_item) {
        for (const ItemPtr& item : items) {
            if (item->inventory_spot > 0) {
                put_item(item);
            }
        }
        for (const ItemPtr& item : items) {
            if (item->inventory_spot == 0) {
                put_item(item);
                result_.too_many = result_.too_many || item->inventory_spot == 0;
            }
        }
        return std::move(result_);
    }

private:
    ItemPtr& at(int cell) { return result_.cells[static_cast<std::size_t>(cell)]; }

    bool fits(int cell, CellSize size, const Block& block) {
        if (cell < block.first ||
            (cell - block.first) % block.columns + size.columns > block.columns) {
            return false;
        }
        for (int row = 0; row < size.rows; ++row) {
            for (int column = 0; column < size.columns; ++column) {
                const int part = cell + row * block.columns + column;
                if (part > block.last || at(part)) {
                    return false;
                }
            }
        }
        return true;
    }

    const SizeInCells& size_of_;
    ItemCells result_;
};

bool wear(Arrangement& body, const ItemPtr& item) {
    switch (item->wear_type()) {
        case Item::Body: return body.put(item, {{27, 32, 2}, {25, 32, 2}});
        case Item::Helm: return body.put(item, {{13, 16, 2}});
        case Item::Glove:
        case Item::Bracelet:
        case Item::Ring: return body.put(item, {{17, 20, 2}, {21, 24, 2}});
        case Item::Backpack: return body.put(item, {{1, 6, 2}, {7, 12, 2}});
        case Item::Shield: return body.put(item, {{39, 44, 2}});
        case Item::Boots: return body.put(item, {{45, 48, 2}});
        case Item::Necklace: return body.put(item, {{25, 26, 2}});
        case Item::Belt: return body.put(item, {{31, 32, 2}});
        default: return body.put(item, {{33, 38, 2}});
    }
}

}  // namespace

ItemCells arrange_inventory(const Collection<Item>& items, const SizeInCells& size_of) {
    Arrangement cells(last_bag_cell, size_of);
    return cells.arrange(items, [&](const ItemPtr& item) {
        if (item->is_ready()) {
            const bool had_place = item->inventory_spot > 0;
            if (wear(cells, item) || had_place) {
                return;  // otherwise its turn comes again
            }
            item->set_ready(false);
        }
        cells.put(item, {bag});
    });
}

ItemCells arrange_container(const Collection<Item>& items, const SizeInCells& size_of) {
    Arrangement cells(last_container_cell, size_of);
    return cells.arrange(items, [&](const ItemPtr& item) { cells.put(item, {container}); });
}

void show_other_items(Collection<Item>& items) {
    for (const ItemPtr& item : items.snapshot()) {
        if (item->inventory_spot > 0) {
            items.remove(item);
            item->inventory_spot = 0;
            items.append(item);
        }
    }
}

}  // namespace ors::core
