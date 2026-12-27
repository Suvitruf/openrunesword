#include "app/map/small_map.h"

#include <cmath>

#include "app/map/geometry.h"

namespace ors::app::small_map {

using core::Cell;
using core::Point;

namespace {

// 2004:Dt_Main.frm:7546
void draw_cell(Ui& ui, const core::Map& map, Point cell, float x, float y) {
    const Cell& content = map.at(cell.x, cell.y);
    const TilePicture& tiles = ui.pictures.small_tiles(map.picture);
    const auto draw_layer = [&](int number, bool flipped) {
        if (const auto tile = map.tiles.find(number)) {
            const SDL_FRect part = tiles.tile(tile->picture_index);
            ui.canvas().draw(tiles.texture, part, {x, y, cell_width * scale, tile_height * scale},
                             flipped ? SDL_FLIP_HORIZONTAL : SDL_FLIP_NONE);
        }
    };
    const bool known = !content.is(Cell::Hidden);
    if (known) {
        draw_layer(content.bottom, content.is(Cell::FlipBottom));
    }
    if (known || is_near_known(map, cell)) {
        draw_layer(content.middle, content.is(Cell::FlipMiddle));
        draw_layer(content.top, content.is(Cell::FlipTop));
    }
}

}  // namespace

// 2004:Dt_Main.frm:7646
void draw(Ui& ui, const core::Game& game, const SDL_FRect& area, SDL_FPoint centre) {
    engine::Canvas& canvas = ui.canvas();
    const auto clip = canvas.clip(area);
    canvas.fill(area, {0, 0, 0, 255});

    // Steps between cells are whole numbers, so only the beginning has to be one.
    const SDL_FPoint origin{std::round(area.x + area.w / 2 - centre.x * scale),
                            std::round(area.y + area.h / 2 - centre.y * scale)};
    const auto column_step = static_cast<int>(cell_width / 2 * scale);
    const auto row_step = static_cast<int>(cell_height / 2 * scale);
    const auto first = [](float from, float to, int step) {
        return static_cast<int>(std::floor((from - to) / static_cast<float>(step))) - 2;
    };
    const int first_row = first(area.y, origin.y, row_step);
    const int last_row = first(area.y + area.h, origin.y, row_step) + 5;
    const int first_column = first(area.x, origin.x, column_step);
    const int last_column = first(area.x + area.w, origin.x, column_step) + 3;
    constexpr float wall = (tile_height - cell_height) * scale;
    const Point party = game.position();
    for (int row = first_row; row <= last_row; ++row) {
        for (int column = first_column; column <= last_column; ++column) {
            const Point cell{(column - row) / 2, (column + row) / 2};
            if (((column - row) & 1) != 0 || !game.map->contains(cell.x, cell.y)) {
                continue;
            }
            const float x = origin.x + static_cast<float>(column * column_step);
            const float y = origin.y + static_cast<float>(row * row_step);
            draw_cell(ui, *game.map, cell, x, y - wall);
            if (cell == party) {
                ui.picture("Misc", {36, 18, 15, 15}, x + 5, y - 12);  // 2004:Dt_Main.frm:13504
            }
        }
    }
}

}  // namespace ors::app::small_map
