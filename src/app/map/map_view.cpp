#include "app/map/map_view.h"

#include <algorithm>
#include <cmath>
#include <utility>

#include "core/game/clock.h"

namespace ors::app {
namespace {

using core::Cell;
using core::Point;

/// Where the view has to be, on the picture of the world. 2004:Dt_Main.frm:1475
SDL_FPoint wanted_corner(const core::Map& map) { return floor_position({map.left, map.top}); }

/// The original counts in cells: the party has to stay within this distance of a cell that is a
/// little to the left of the middle.
bool is_near_party(const core::Game& game, Point place) {
    constexpr double farthest = 8.9;
    return std::hypot(place.x - 2 - game.tome.map_x, place.y + 7 - game.tome.map_y) <= farthest;
}

}  // namespace

Point MapView::cell_under(SDL_FPoint point) const {
    return cell_at({point.x - area.x + corner_.x, point.y - area.y + corner_.y});
}

void MapView::scroll(core::Game& game, int right, int down) {
    core::Map& map = *game.map;
    const Point place{map.left + right - down, map.top + right + down};
    if (is_near_party(game, place)) {
        map.left = place.x;
        map.top = place.y;
    }
}

void MapView::drag(core::Game& game, const std::optional<SDL_FPoint>& way) {
    if (!way) {
        drag_start_.reset();
        return;
    }
    if (!drag_start_) {
        drag_start_ = corner_;
    }
    const SDL_FPoint corner{drag_start_->x - way->x, drag_start_->y - way->y};
    const float along = corner.x / (cell_width / 2);
    const float down = corner.y / (cell_height / 2);
    const Point place{static_cast<int>(std::lround((along - down) / 2)),
                      static_cast<int>(std::lround((along + down) / 2))};
    if (is_near_party(game, place)) {
        core::Map& map = *game.map;
        map.left = place.x;
        map.top = place.y;
        place_ = place;
        rest_ = {corner.x - wanted_corner(map).x, corner.y - wanted_corner(map).y};
        corner_ = corner;
    }
}

void MapView::follow(core::Game& game) {
    core::Map& map = *game.map;
    if (std::exchange(followed_map_, &map) != &map) {
        map.left = game.tome.map_x + 2;  // 2004:Dt_Main.frm:1475
        map.top = game.tome.map_y - 7;
        return;
    }
    constexpr float margin_x = 150;
    constexpr float margin_y = 110;
    constexpr int longest_way = 200;
    for (int i = 0; i < longest_way; ++i) {
        const SDL_FPoint corner = wanted_corner(map);
        const SDL_FPoint party = floor_position(game.position());
        const float x = party.x + cell_width / 2 - corner.x;
        const float y = party.y + cell_height / 2 - corner.y;
        const int right = x < margin_x ? -1 : (x > area.w - margin_x ? 1 : 0);
        const int down = y < margin_y ? -1 : (y > area.h - margin_y ? 1 : 0);
        if (right == 0 && down == 0) {
            return;
        }
        map.left += right - down;
        map.top += right + down;
    }
}

void MapView::load_shadows(Ui& ui) {
    if (skin_ == ui.pictures.skin() && unknown_) {
        return;
    }
    skin_ = ui.pictures.skin();
    // The masks lie in the corner of a picture for the menu. 2004:Dt_Main.frm:12118
    const engine::Picture sheet = ui.pictures.window_picture("MainMenuRollOver");
    constexpr int width = static_cast<int>(cell_width);
    constexpr int height = static_cast<int>(tile_height);
    const engine::Picture black(width, height, {0, 0, 0, 255});
    unknown_ = {ui.pictures.renderer(),
                engine::masked(black, engine::cut(sheet, {0, height, width, height}))};
    dim_ = {ui.pictures.renderer(),
            engine::masked(black, engine::cut(sheet, {width, 0, width, height}))};
}

void MapView::draw(Ui& ui, const core::Game& game) {
    load_shadows(ui);
    const core::Map& map = *game.map;

    // The view glides to its new place, but another map appears at once.
    const bool is_new = std::exchange(drawn_map_, &map) != &map;
    if (is_new || place_ != Point{map.left, map.top}) {
        place_ = {map.left, map.top};
        rest_ = {};
    }
    SDL_FPoint wanted = wanted_corner(map);
    wanted.x += rest_.x;
    wanted.y += rest_.y;
    const float distance = std::hypot(wanted.x - corner_.x, wanted.y - corner_.y);
    if (is_new || distance < 1 || distance > area.w) {
        corner_ = wanted;
    } else {
        constexpr double speed = 9;  // a part of the way per second
        const auto part = static_cast<float>(std::min(1.0, ui.seconds() * speed));
        corner_.x += (wanted.x - corner_.x) * part;
        corner_.y += (wanted.y - corner_.y) * part;
    }

    engine::Canvas& canvas = ui.canvas();
    const auto clip = canvas.clip(area);
    canvas.fill(area, {0, 0, 0, 255});
    const int darkness = map.is_outside() ? core::darkness(game.tome.turn) : 0;
    const TilePicture& tiles = ui.pictures.tiles(map.picture, darkness);

    // Rows of the screen from top to bottom, tall objects of the rows below may look in.
    constexpr int extra_rows = 5;
    const int first_row = static_cast<int>(std::floor(corner_.y / (cell_height / 2))) - 2;
    const int last_row =
        static_cast<int>(std::ceil((corner_.y + area.h) / (cell_height / 2))) + extra_rows;
    const int first_column = static_cast<int>(std::floor(corner_.x / (cell_width / 2))) - 2;
    const int last_column = static_cast<int>(std::ceil((corner_.x + area.w) / (cell_width / 2)));
    for (int row = first_row; row <= last_row; ++row) {
        for (int column = first_column; column <= last_column; ++column) {
            if (((column - row) & 1) == 0) {
                const Point cell{(column - row) / 2, (column + row) / 2};
                if (map.contains(cell.x, cell.y)) {
                    draw_cell(ui, game, tiles, cell);
                }
            }
        }
    }
}

// 2004:Dt_Main.frm:13424
void MapView::draw_cell(Ui& ui, const core::Game& game, const TilePicture& tiles, Point cell) {
    const core::Map& map = *game.map;
    const Cell& content = map.at(cell.x, cell.y);
    const bool hidden = content.is(Cell::Hidden);
    const bool near_known = !hidden || is_near_known(map, cell);

    const SDL_FPoint floor = floor_position(cell);
    const float pixels = static_cast<float>(ui.canvas().pixels_per_unit());
    const auto on_screen = [&](float value) { return std::round(value * pixels) / pixels; };
    const float x = area.x + on_screen(floor.x - corner_.x);
    const float y = area.y + on_screen(floor.y - corner_.y) - (tile_height - cell_height);

    const auto draw_layer = [&](int number, bool flipped) {
        const auto tile = map.tiles.find(number);
        if (tile) {
            const SDL_FRect part = tiles.tile(tile->picture_index);
            ui.canvas().draw(tiles.texture, part, {x, y, part.w, part.h},
                             flipped ? SDL_FLIP_HORIZONTAL : SDL_FLIP_NONE);
        }
        return tile != nullptr;
    };
    if (hidden || !draw_layer(content.bottom, content.is(Cell::FlipBottom))) {
        ui.canvas().draw(unknown_, x, y);
    }
    if (near_known) {
        draw_layer(content.middle, content.is(Cell::FlipMiddle));
        draw_layer(content.top, content.is(Cell::FlipTop));
    }
    draw_objects(ui, game, cell);
    if (!hidden) {
        draw_exit_signs(ui, map, cell);
    } else if (near_known) {
        ui.canvas().draw(dim_, x, y);
    }
}

// 2004:Dt_Main.frm:13515
void MapView::draw_objects(Ui& ui, const core::Game& game, Point cell) {
    const core::Map& map = *game.map;
    const SDL_FPoint floor = floor_position(cell);
    const float x = area.x + floor.x - corner_.x;
    const float y = area.y + floor.y - corner_.y;

    const auto draw_creature = [&](const core::Creature& creature) {
        const std::string picture = creature.is_alive() ? creature.picture() : creature.corpse();
        const engine::Texture& figure =
            ui.pictures
                .creature(picture, creature.portrait(), creature.face_left, creature.face_top)
                .on_map;
        const SDL_FPoint place = spot(creature_spots, creature.tile_spot);
        ui.canvas().draw(figure, x + place.x, y - 24 + place.y - figure.height());
    };

    const auto encounter = map.encounter_at(cell.x, cell.y);
    if (encounter && encounter->is_active() && !map.is_hidden(cell.x, cell.y)) {
        for (const auto& item : encounter->items) {
            if (Point{item->map_x, item->map_y} == cell && !item->picture.empty()) {
                const SDL_FPoint place = spot(item_spots, item->tile_spot);
                ui.canvas().draw(ui.pictures.item(item->picture).on_map, x + place.x,
                                 y - 48 + place.y);
            }
        }
        for (const auto& creature : encounter->creatures) {
            if (Point{creature->map_x, creature->map_y} == cell &&
                !creature->is(core::Creature::Inanimate) && !creature->pictures.empty()) {
                draw_creature(*creature);
            }
        }
    }
    for (const auto& creature : game.tome.creatures) {
        if (Point{creature->map_x, creature->map_y} == cell &&
            !creature->is(core::Creature::Inanimate) && creature->is_alive()) {
            draw_creature(*creature);
        }
    }
}

// 2004:Dt_Main.frm:13575
void MapView::draw_exit_signs(Ui& ui, const core::Map& map, Point cell) {
    for (const auto& entry : map.entry_points) {
        if (Point{entry->map_x, entry->map_y} != cell || entry->is(core::EntryPoint::NoExitSign)) {
            continue;
        }
        const SDL_FPoint floor = floor_position(cell);
        const float x = area.x + floor.x - corner_.x;
        const float y = area.y + floor.y - corner_.y;
        if (entry->area_index == 0) {
            ui.phrase(styles::small, "map.main_exit", {x + 24, y - 12, 48, 72},
                      engine::Align::Centre);
        } else {
            ui.phrase(styles::small, "map.exit", {x, y, 96, 72}, engine::Align::Centre);
        }
    }
}

}  // namespace ors::app
