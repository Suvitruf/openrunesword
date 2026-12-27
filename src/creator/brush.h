// What the author draws on a map: tiles in three layers, the cells of encounters, and how much of
// the map the player knows in the beginning. Am_TileMap.Frm
#pragma once

#include <array>
#include <vector>

#include "core/model/model.h"
#include "core/vb.h"

namespace ors::creator {

enum class Layer { Bottom, Middle, Top };
inline constexpr std::array all_layers{Layer::Bottom, Layer::Middle, Layer::Top};

/// A tile as it stands in one layer of a cell, the number 0 is none.
struct Piece {
    int tile = 0;
    bool flipped = false;

    friend bool operator==(const Piece&, const Piece&) = default;
};
Piece piece_at(const core::Cell& cell, Layer layer);
void put_piece(core::Cell& cell, Layer layer, Piece piece);

// ------------------------------------------------------------------------------- Cells

using Cells = std::vector<core::Point>;

/// A square around the middle, without cells that the map does not have. Am_TileMap.Frm:917
Cells cells_under(const core::Map& map, core::Point middle, int width);
/// The way of a quick mouse from one cell to another, both included.
Cells cells_between(core::Point from, core::Point to);
/// The cell and all around it with the same tile in this layer. Am_TileMap.Frm:694
Cells cells_alike(const core::Map& map, core::Point start, Layer layer);
/// All that can be reached from the cell without a wall, a door or another encounter on the way.
/// The original could not fill an encounter.
Cells room_around(const core::Map& map, core::Point start);
/// Where the tile stands, in any layer. Am_TileMap.Frm:1005
Cells cells_with_tile(const core::Map& map, int tile);
Cells cells_of_encounter(const core::Map& map, int encounter);

/// A part of a map that the author puts at another place too.
class Stamp {
public:
    Stamp() = default;
    /// Everything between two corners.
    Stamp(const core::Map& map, core::Point one, core::Point other);

    bool empty() const { return cells_.empty(); }
    int width() const { return width_; }
    int height() const { return height_; }
    const core::Cell& at(int x, int y) const {
        return cells_[static_cast<std::size_t>(y * width_ + x)];
    }
    /// The first corner if this cell is in the middle.
    core::Point corner_for(core::Point middle) const {
        return {middle.x - width_ / 2, middle.y - height_ / 2};
    }

    /// Layers where the stamp has no tile stay as they are: a house does not take the grass away.
    /// Am_TileMap.Frm:956
    void put(core::Map& map, core::Point corner) const;

private:
    int width_ = 0;
    int height_ = 0;
    std::vector<core::Cell> cells_;
};

// ------------------------------------------------------------------------ Inhabitants

/// The game shows creatures and things only on the cells of their encounter.
/// 2004:Dt_Main.frm:13515
template <class T>
bool is_on_map(const core::Map& map, const core::Encounter& encounter, const T& object) {
    return map.contains(object.map_x, object.map_y) &&
           map.at(object.map_x, object.map_y).encounter == encounter.index;
}

/// Puts a creature or a thing on a cell. Several of them stand side by side: if somebody is at the
/// wanted spot already, it is the first free one.
void stand(const core::Encounter& encounter, core::Creature& creature, core::Point cell,
           int spot = 0);
void stand(const core::Encounter& encounter, core::Item& item, core::Point cell, int spot = 0);

/// Everybody who is not on the map gets a place among the cells of the encounter.
void gather(core::vb::Random& random, const core::Map& map, core::Encounter& encounter);

/// Which encounter had each of the cells before the author has begun to draw.
class Owners {
public:
    explicit Owners(const core::Map& map);

    /// Whoever has lost the ground under their feet moves to the cells that the encounter still
    /// has. If it had none before, all its inhabitants come. Others that were not on the map stay
    /// away: there are tomes where they lie in ambush.
    void settle(core::vb::Random& random, const core::Map& map) const;

private:
    int at(int x, int y) const;

    int last_x_;
    int last_y_;
    std::vector<int> encounters_;
};

}  // namespace ors::creator
