// Cells of the map on a flat picture of the whole world. The view shows a part of that picture.
#pragma once

#include <SDL3/SDL.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>

#include "core/model/model.h"

namespace ors::app {

// The floor of a cell is a rhombus of 96 x 48. Pictures of tiles are higher by 24: there stand
// walls and trees.
inline constexpr float cell_width = 96;
inline constexpr float cell_height = 48;
inline constexpr float tile_height = 72;

/// The left top corner of the rectangle around the floor. 2004:Dt_Main.frm:13467
constexpr SDL_FPoint floor_position(core::Point cell) {
    return {static_cast<float>(cell.x + cell.y) * (cell_width / 2),
            static_cast<float>(cell.y - cell.x) * (cell_height / 2)};
}

/// The cell whose floor contains the point. The original counted with a coarse grid, so near
/// the borders of a cell it could be wrong. 2004:Dt_Main.frm:3501
inline core::Point cell_at(SDL_FPoint point) {
    const float along = point.x / cell_width - 0.5F;
    const float down = point.y / cell_height - 0.5F;
    return {static_cast<int>(std::floor(along - down + 0.5F)),
            static_cast<int>(std::floor(along + down + 0.5F))};
}

// Places of objects on a cell. 2004:Monster.cls:1014, 2004:Item.cls:447
inline constexpr std::array<SDL_FPoint, 9> creature_spots{
    {{32, 40}, {20, 46}, {8, 52}, {44, 46}, {32, 52}, {20, 58}, {56, 52}, {44, 58}, {32, 64}}};
inline constexpr std::array<SDL_FPoint, 5> item_spots{
    {{32, 40}, {8, 52}, {32, 52}, {56, 52}, {32, 64}}};

template <std::size_t Count>
constexpr SDL_FPoint spot(const std::array<SDL_FPoint, Count>& spots, int number) {
    return number >= 0 && number < static_cast<int>(Count) ? spots[static_cast<std::size_t>(number)]
                                                           : SDL_FPoint{};
}

/// Walls and trees are visible as soon as one of these cells is known, otherwise they would
/// disappear at the border. 2004:Dt_Main.frm:13439
inline bool is_near_known(const core::Map& map, core::Point cell) {
    return !map.is_hidden(std::min(cell.x + 1, map.last_x()), cell.y) ||
           !map.is_hidden(cell.x, std::max(cell.y - 1, 0));
}

}  // namespace ors::app
