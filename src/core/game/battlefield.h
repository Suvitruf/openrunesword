// The field of a battle: 15 columns and 14 rows, every other row is shifted by half a cell to the
// right. A cell is a Point with the column in x and the row in y, row 0 is the nearest one.
#pragma once

#include <array>
#include <cstddef>
#include <string_view>
#include <vector>

#include "core/model/model.h"

namespace ors::core {

/// What the tiles of this cell say about the background of a battle, empty if nothing.
/// Dt_Main.frm:4931
std::string_view wallpaper_of_tiles(const Map& map, Point place);

class Field {
public:
    static constexpr int columns = Encounter::combat_columns;
    static constexpr int rows = Encounter::combat_rows;
    static constexpr std::size_t size = static_cast<std::size_t>(columns) * rows;

    enum Ground : int {
        Free = 0,
        Blocked = 1,
        ForParty = 2,  // the party stands here when the battle begins
        ForEnemies = 3,
        Taken = 4,  // somebody is here, files never have it
    };

    /// The author of a tome may have drawn the field, otherwise it is empty.
    /// 2004:Encounter.cls:531
    static Field of(const Encounter& encounter);
    /// For the author: the encounter keeps its picture and gets this field. 2004:Encounter.cls:460
    void write_to(Encounter& encounter) const;

    static bool contains(Point cell) {
        return cell.x >= 0 && cell.x < columns && cell.y >= 0 && cell.y < rows;
    }
    int at(Point cell) const { return grounds_[position(cell)]; }
    void set(Point cell, int ground) { grounds_[position(cell)] = ground; }

    /// All cells of this kind, row by row.
    std::vector<Point> cells(int ground) const;

    /// The place of a cell in a list of all cells.
    static std::size_t position(Point cell) {
        return static_cast<std::size_t>(cell.y * columns + cell.x);
    }

private:
    std::array<int, size> grounds_{};
};

inline Point cell_of(const Creature& creature) { return {creature.column, creature.row}; }

/// How many steps there are to a cell, one for a neighbour and for the same cell.
/// 2004:Dt_Main.frm:3779
int combat_range(Point from, Point to);
inline int combat_range(const Creature& from, const Creature& to) {
    return combat_range(cell_of(from), cell_of(to));
}

/// Cells to go through, the last one is the goal. It is not always the shortest way. If the goal
/// is taken or too far to be found, the way leads to the nearest cell that has been found. Empty:
/// stay. 2004:Dt_Main.frm:12523
std::vector<Point> find_way(const Field& field, Point from, Point to);

}  // namespace ors::core
