#include "creator/map_canvas.h"

#include <algorithm>
#include <cmath>
#include <utility>

#include "app/map/geometry.h"
#include "creator/labels.h"

namespace ors::creator {
namespace {

using app::cell_height;
using app::cell_width;
using core::Cell;
using core::Point;

constexpr float above = app::tile_height - cell_height;  // so much walls rise over the floor

constexpr ImU32 dark = IM_COL32(0, 0, 0, 170);

ImU32 with_strength(float strength) {
    return IM_COL32(255, 255, 255, static_cast<int>(strength * 255));
}

ImTextureID id_of(const engine::Texture& texture) {
    return reinterpret_cast<ImTextureID>(texture.get());
}

/// Where the picture of somebody begins, from the corner of the floor. 2004:Dt_Main.frm:13515
ImVec2 corner_of(const core::Creature& creature, const engine::Texture& picture) {
    const SDL_FPoint spot = app::spot(app::creature_spots, creature.tile_spot);
    return {spot.x, spot.y - 24 - picture.height()};
}
ImVec2 corner_of(const core::Item& item, const engine::Texture&) {
    const SDL_FPoint spot = app::spot(app::item_spots, item.tile_spot);
    return {spot.x, spot.y - 48};
}

/// The points of the floor: left, up, right, down.
std::array<ImVec2, 4> corners_of(ImVec2 floor, float zoom) {
    const float width = cell_width * zoom;
    const float height = cell_height * zoom;
    return {{{floor.x, floor.y + height / 2},
             {floor.x + width / 2, floor.y},
             {floor.x + width, floor.y + height / 2},
             {floor.x + width / 2, floor.y + height}}};
}

}  // namespace

void draw_small_map(Gallery& gallery, const core::Map& map, ImVec2 room) {
    bool is_empty = true;
    for (int x = 0; x <= map.last_x(); ++x) {
        for (int y = 0; y <= map.last_y(); ++y) {
            is_empty = is_empty && map.at(x, y).is_empty();
        }
    }
    if (is_empty) {
        return;
    }
    const ImVec2 size = MapCanvas::size_of(map, 1);
    const float zoom = std::min({room.x / size.x, room.y / size.y, 1.0F});
    MapCanvas(gallery, map, ImGui::GetCursorScreenPos(), zoom)
        .draw({.encounters = false, .inhabitants = false, .entries = false}, 0);
    ImGui::Dummy({size.x * zoom, size.y * zoom});
}

ImU32 colour_of_encounter(int index, float strength) {
    constexpr float golden = 0.618034F;
    constexpr float after_yellow = 0.24F;
    constexpr float before_yellow = 1.08F;
    const float part = std::fmod(static_cast<float>(index) * golden, 1.0F);
    const float hue = std::fmod(std::lerp(after_yellow, before_yellow, part), 1.0F);
    ImVec4 colour(0, 0, 0, strength);
    ImGui::ColorConvertHSVtoRGB(hue, 0.65F, 1, colour.x, colour.y, colour.z);
    return ImGui::ColorConvertFloat4ToU32(colour);
}

MapCanvas::MapCanvas(Gallery& gallery, const core::Map& map, ImVec2 corner, float zoom)
    : map_(map),
      gallery_(gallery),
      list_(*ImGui::GetWindowDrawList()),
      sheet_(gallery.tiles(map.picture)),
      zero_(corner.x,
            corner.y + (static_cast<float>(map.last_x()) * cell_height / 2 + above) * zoom),
      zoom_(zoom) {
    for (const auto& tile : map.tiles) {
        const auto number = static_cast<std::size_t>(std::max(tile->index, 0));
        if (number >= pictures_.size()) {
            pictures_.resize(number + 1, -1);
        }
        pictures_[number] = tile->picture_index;
    }
}

ImVec2 MapCanvas::size_of(const core::Map& map, float zoom) {
    const auto sides = static_cast<float>(map.last_x() + map.last_y());
    return {(sides * cell_width / 2 + cell_width) * zoom,
            (sides * cell_height / 2 + app::tile_height) * zoom};
}

ImVec2 MapCanvas::floor_of(Point cell) const {
    const SDL_FPoint floor = app::floor_position(cell);
    return {zero_.x + floor.x * zoom_, zero_.y + floor.y * zoom_};
}

ImVec2 MapCanvas::middle_of(Point cell) const {
    const ImVec2 floor = floor_of(cell);
    return {floor.x + cell_width * zoom_ / 2, floor.y + cell_height * zoom_ / 2};
}

Point MapCanvas::cell_at(ImVec2 point) const {
    // If there is no mouse, ImGui has it very far away.
    constexpr float limit = 1'000'000;
    const auto distance = [&](float from, float to) {
        return std::clamp((to - from) / zoom_, -limit, limit);
    };
    return app::cell_at({distance(zero_.x, point.x), distance(zero_.y, point.y)});
}

template <class Look>
void MapCanvas::for_visible(Look&& look) const {
    const ImVec2 from = list_.GetClipRectMin();
    const ImVec2 to = list_.GetClipRectMax();
    const auto line = [this](float place, float size) {
        return static_cast<int>(std::floor(place / (size / 2 * zoom_)));
    };
    // Tall objects of the rows below may look in.
    constexpr int more_rows = 6;
    const int first_row = std::max(line(from.y - zero_.y, cell_height) - 2, -map_.last_x());
    const int last_row = std::min(line(to.y - zero_.y, cell_height) + more_rows, map_.last_y());
    const int first_column = line(from.x - zero_.x, cell_width) - 2;
    const int last_column = line(to.x - zero_.x, cell_width) + 1;
    for (int row = first_row; row <= last_row; ++row) {
        const int first = std::max(-row, 0);
        const int last = std::min(map_.last_x(), map_.last_y() - row);
        for (int x = first; x <= last; ++x) {
            if (const int column = 2 * x + row; column >= first_column && column <= last_column) {
                look(Point{x, x + row});
            }
        }
    }
}

// ----------------------------------------------------------------------------- The map

void MapCanvas::draw(const MapLook& look, int chosen_encounter) {
    figures_.clear();
    gather_figures(look);
    for_visible([&](Point cell) { draw_cell(cell, look, chosen_encounter); });
    if (look.walls) {
        draw_walls();
    }
    draw_borders(look, chosen_encounter);
    if (look.fog) {
        for_visible([&](Point cell) {
            if (map_.at(cell.x, cell.y).is(Cell::Hidden)) {
                fill(cell, IM_COL32(20, 24, 40, 150));
            }
        });
    }
    if (look.entries) {
        draw_entries(look.start);
    }
}

// Am_TileMap.Frm:1354
void MapCanvas::draw_cell(Point cell, const MapLook& look, int chosen_encounter) {
    const Cell& content = map_.at(cell.x, cell.y);
    const auto draw_layer = [&](Layer layer) {
        const Piece piece = piece_at(content, layer);
        if (look.layers[static_cast<std::size_t>(layer)] && piece.tile != 0) {
            draw_piece(cell, piece, 1);
            return true;
        }
        return false;
    };
    if (!draw_layer(Layer::Bottom)) {
        const ImVec2 floor = floor_of(cell);
        const SDL_FRect& part = sheet_.nothing;
        list_.AddImage(id_of(sheet_.texture), floor,
                       {floor.x + cell_width * zoom_, floor.y + cell_height * zoom_},
                       {part.x, part.y}, {part.x + part.w, part.y + part.h});
    }
    if (content.encounter > 0 && (look.encounters || content.encounter == chosen_encounter)) {
        const bool is_chosen = content.encounter == chosen_encounter;
        fill(cell, is_chosen ? IM_COL32(255, 225, 60, 130)
                             : colour_of_encounter(content.encounter, 0.3F));
    }
    draw_layer(Layer::Middle);
    draw_layer(Layer::Top);

    const auto [first, last] = standing_.equal_range(cell);
    for (auto place = first; place != last; ++place) {
        const Standing& somebody = place->second;
        const ImVec2 floor = floor_of(cell);
        Figure figure = somebody.figure;
        figure.from = {std::round(floor.x + somebody.corner.x * zoom_),
                       std::round(floor.y + somebody.corner.y * zoom_)};
        if (*somebody.picture) {
            figure.to = {figure.from.x + somebody.picture->width() * zoom_,
                         figure.from.y + somebody.picture->height() * zoom_};
            list_.AddImage(id_of(*somebody.picture), figure.from, figure.to, {0, 0}, {1, 1},
                           with_strength(somebody.is_faint ? 0.5F : 1));
        } else {  // its picture is missing
            const float size = 24 * zoom_;
            figure.from.y -= size;
            figure.to = {figure.from.x + size, figure.from.y + size};
            draw_icon(list_, icon_of(figure.way[1].kind), figure.from, size);
        }
        figures_.push_back(figure);
    }
}

void MapCanvas::gather_figures(const MapLook& look) {
    standing_.clear();
    if (!look.inhabitants) {
        return;
    }
    const auto add = [&](const core::Encounter& encounter, const auto& somebody, Kind kind,
                         const engine::Texture& picture, bool is_faint) {
        if (is_on_map(map_, encounter, somebody)) {
            const Figure figure{
                .way = {Step{Kind::Encounter, encounter.index}, Step{kind, somebody.index}},
                .from = {},
                .to = {}};
            standing_.emplace(Point{somebody.map_x, somebody.map_y},
                              Standing{.figure = figure,
                                       .picture = &picture,
                                       .corner = corner_of(somebody, picture),
                                       .is_faint = is_faint || !encounter.is_active()});
        }
    };
    for (const auto& encounter : map_.encounters) {
        for (const auto& item : encounter->items) {
            add(*encounter, *item, Kind::Item, gallery_.figure(core::Asset::Item, item->picture),
                item->picture.empty());
        }
        for (const auto& creature : encounter->creatures) {
            std::string picture = creature->is_alive() ? creature->picture() : creature->corpse();
            if (picture.empty()) {
                picture = "bones.bmp";  // 2004:Dt_Main.frm:13056
            }
            add(*encounter, *creature, Kind::Creature,
                gallery_.figure(core::Asset::Creature, picture),
                creature->is(core::Creature::Inanimate));
        }
    }
}

void MapCanvas::draw_entries(int start) const {
    const float size = std::clamp(30 * zoom_, 14.0F, 30.0F);
    for (const auto& entry : map_.entry_points) {
        if (!map_.contains(entry->map_x, entry->map_y)) {
            continue;
        }
        const Point cell{entry->map_x, entry->map_y};
        const ImVec2 middle = middle_of(cell);
        const ImU32 colour = entry->index == start ? MapColour::good : MapColour::plain;
        outline(cell, colour, entry->index == start ? 2.0F : 1.0F);
        list_.AddCircleFilled(middle, size * 0.72F, dark);
        draw_icon(list_, Icon::EntryPoint, {middle.x - size / 2, middle.y - size / 2}, size);
        if (zoom_ >= 0.5F) {
            draw_label({middle.x, middle.y + size}, entry->name.c_str(), colour);
        }
    }
}

/// A wall is red, a door is yellow.
void MapCanvas::draw_walls() const {
    for_visible([&](Point cell) {
        if (map_.at(cell.x, cell.y).is_empty()) {
            return;
        }
        for (int side = 0; side < 4; ++side) {
            if (map_.blocks_way(cell.x, cell.y, side)) {
                const bool is_wall = map_.has_wall(cell.x, cell.y, side);
                draw_side(cell, side, is_wall ? MapColour::bad : MapColour::chosen, 2);
            }
        }
    });
}

void MapCanvas::draw_borders(const MapLook& look, int chosen_encounter) const {
    for_visible([&](Point cell) {
        const int encounter = map_.at(cell.x, cell.y).encounter;
        const bool is_chosen = encounter == chosen_encounter;
        if (encounter <= 0 || (!look.encounters && !is_chosen)) {
            return;
        }
        for (int side = 0; side < 4; ++side) {
            const Point next = core::Map::neighbour(cell.x, cell.y, side);
            if (!map_.contains(next.x, next.y) || map_.at(next.x, next.y).encounter != encounter) {
                draw_side(cell, side,
                          is_chosen ? MapColour::chosen : colour_of_encounter(encounter, 0.8F),
                          is_chosen ? 2.0F : 1.0F);
            }
        }
    });
}

// ------------------------------------------------------------------------- One cell

void MapCanvas::draw_piece(Point cell, Piece piece, float strength) const {
    const auto number = static_cast<std::size_t>(std::max(piece.tile, 0));
    const SDL_FRect part = sheet_.part(number < pictures_.size() ? pictures_[number] : -1);
    if (part.w <= 0) {
        return;
    }
    const ImVec2 floor = floor_of(cell);
    float left = part.x;
    float right = part.x + part.w;
    if (piece.flipped) {
        std::swap(left, right);
    }
    list_.AddImage(id_of(sheet_.texture), {floor.x, floor.y - above * zoom_},
                   {floor.x + cell_width * zoom_, floor.y + cell_height * zoom_}, {left, part.y},
                   {right, part.y + part.h}, with_strength(strength));
}

void MapCanvas::fill(Point cell, ImU32 colour) const {
    const ImVec2 floor = floor_of(cell);
    const SDL_FRect& part = sheet_.floor;
    list_.AddImage(id_of(sheet_.texture), floor,
                   {floor.x + cell_width * zoom_, floor.y + cell_height * zoom_}, {part.x, part.y},
                   {part.x + part.w, part.y + part.h}, colour);
}

void MapCanvas::outline(Point cell, ImU32 colour, float thickness) const {
    const auto corners = corners_of(floor_of(cell), zoom_);
    list_.AddQuad(corners[0], corners[1], corners[2], corners[3], colour, thickness);
}

void MapCanvas::draw_side(Point cell, int side, ImU32 colour, float thickness) const {
    const auto [left, up, right, down] = corners_of(floor_of(cell), zoom_);
    switch (side) {
        case 0: list_.AddLine(left, up, colour, thickness); break;
        case 1: list_.AddLine(up, right, colour, thickness); break;
        case 2: list_.AddLine(left, down, colour, thickness); break;
        default: list_.AddLine(down, right, colour, thickness); break;
    }
}

void MapCanvas::draw_label(ImVec2 middle, const char* text, ImU32 colour) const {
    const ImVec2 size = ImGui::CalcTextSize(text);
    const ImVec2 corner{std::round(middle.x - size.x / 2), std::round(middle.y - size.y / 2)};
    list_.AddRectFilled({corner.x - 4, corner.y}, {corner.x + size.x + 4, corner.y + size.y}, dark,
                        3);
    list_.AddText(corner, colour, text);
}

void MapCanvas::draw_shadow(const Step& encounter, const Step& inhabitant, ImVec2 way) const {
    const Figure* const figure = find(encounter, inhabitant);
    if (figure == nullptr) {
        return;
    }
    const ImVec2 from{figure->from.x + way.x, figure->from.y + way.y};
    const ImVec2 to{figure->to.x + way.x, figure->to.y + way.y};
    const auto somebody = std::ranges::find_if(
        standing_, [&](const auto& place) { return place.second.figure.way == figure->way; });
    if (somebody != standing_.end() && *somebody->second.picture) {
        list_.AddImage(id_of(*somebody->second.picture), from, to, {0, 0}, {1, 1},
                       with_strength(0.7F));
    } else {
        draw_icon(list_, icon_of(inhabitant.kind), from, to.x - from.x);
    }
}

// --------------------------------------------------------------------- Under the mouse

const MapCanvas::Figure* MapCanvas::figure_at(ImVec2 point) const {
    const auto found = std::find_if(figures_.rbegin(), figures_.rend(), [&](const Figure& figure) {
        return point.x >= figure.from.x && point.x < figure.to.x && point.y >= figure.from.y &&
               point.y < figure.to.y;
    });
    return found == figures_.rend() ? nullptr : &*found;
}

const MapCanvas::Figure* MapCanvas::find(const Step& encounter, const Step& inhabitant) const {
    const std::array way{encounter, inhabitant};
    const auto found = std::ranges::find(figures_, way, &Figure::way);
    return found == figures_.end() ? nullptr : &*found;
}

int MapCanvas::spot_at(Kind kind, Point cell, ImVec2 point) const {
    const ImVec2 floor = floor_of(cell);
    const auto nearest = [&](const auto& spots) {
        // Feet are in the middle of a figure of 32 points.
        const auto distance = [&](const SDL_FPoint& spot) {
            return std::hypot((point.x - floor.x) / zoom_ - spot.x - 16,
                              (point.y - floor.y) / zoom_ - spot.y + 24);
        };
        const auto found = std::ranges::min_element(spots, {}, distance);
        return static_cast<int>(found - spots.begin());
    };
    return kind == Kind::Creature ? nearest(app::creature_spots) : nearest(app::item_spots);
}

}  // namespace ors::creator
