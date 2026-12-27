// The sheets of a map, of its tiles and of its entry points.
// Am_MapProp.frm, Am_area.Frm, Am_TileSetProp.frm, AM_EntryPoint.frm
#include <algorithm>
#include <array>
#include <cmath>
#include <format>
#include <string>
#include <utility>

#include "core/model/names.h"
#include "creator/generator.h"
#include "creator/map_canvas.h"
#include "creator/rules.h"
#include "creator/sheets.h"

namespace ors::creator {
namespace {

constexpr int largest_side = 250;  // the largest map of all releases has 100 columns

// ------------------------------------------------------------------------------- A map

/// Files keep the last column and the last row.
bool draw_side(const Fields& fields, std::string_view key, int& last) {
    int size = last + 1;
    if (!fields.patient_number(key, size, {1, largest_side})) {
        return false;
    }
    last = size - 1;
    return true;
}

void draw_map(const Fields& fields, core::Map& map) {
    const bool community = fields.desk.document().is_community();
    if (fields.gui.button("command.draw_map")) {
        fields.desk.open_map(fields.place);
    }
    fields.line("field.name", map.name);
    fields.paragraph("field.comments", map.comments, 4);
    int last_x = map.last_x();
    int last_y = map.last_y();
    const bool new_width = draw_side(fields, "map.width", last_x);
    const bool new_height = draw_side(fields, "map.height", last_y);
    if (new_width || new_height) {
        map.resize(last_x, last_y);
    }
    int kind = static_cast<int>(map.kind());
    if (fields.choice("map.kind", kind, terms(fields.gui, "map_kind", 4))) {
        map.set_kind(static_cast<core::Map::Kind>(kind));
    }
    if (community) {
        fields.flag("map.can_camp", map, core::Map::CanRest);
    }

    fields.gui.title("map.tiles");
    fields.file("map.picture", map.picture, core::Asset::Tiles);
    // Am_MapProp.frm:1206
    const int pictures = fields.desk.gallery().tiles(map.picture).count();
    ImGui::BeginDisabled(pictures == 0);
    if (fields.gui.button("map.make_tiles")) {
        fields.desk.later([&desk = fields.desk, place = fields.place, pictures] {
            if (const auto same = desk.document().find(place).as<core::Map>()) {
                make_tiles(*same, pictures);
                desk.document().touch(place);
                desk.document().commit();
            }
        });
    }
    fields.gui.explain("map.make_tiles");
    ImGui::EndDisabled();
    draw_picture(fields.desk.gallery().picture(core::Asset::Tiles, map.picture),
                 {ImGui::GetContentRegionAvail().x, ImGui::GetFontSize() * 24});
}

// The names are those of the game. The original form had animals and fish, and dreams and eternium
// the other way round. Am_MapProp.frm:1257
void draw_runes(const Fields& fields, core::Map& map) {
    bool has_runes = !map.is(core::Map::NoRunes);
    if (fields.flag("map.runes", has_runes)) {
        map.set(core::Map::NoRunes, !has_runes);
    }
    ImGui::BeginDisabled(!has_runes);
    {
        const Columns columns("runes", 2);
        const std::size_t half = map.runes.size() / 2;
        for (std::size_t row = 0; row < half; ++row) {
            for (const std::size_t rune : {row, row + half}) {
                fields.number(std::format("rune.{}", rune), map.runes[rune], natural_range);
                columns.next();
            }
        }
    }
    ImGui::EndDisabled();
}

// Am_MapProp.frm:1181
void draw_generation(const Fields& fields, core::Map& map) {
    fields.flag("map.upon_entry", map, core::Map::UponEntry);
    fields.flag("map.append", map, core::Map::Append);
    draw_challenge(fields, map.style);
    fields.choice("map.layout", map.default_style, terms(fields.gui, "layout", 6));
    draw_side(fields, "map.made_width", map.default_width);
    draw_side(fields, "map.made_height", map.default_height);
    fields.number("map.made_encounters", map.default_encounters, {1, 32767});
    fields.make("map.make");
    if (!can_be_built(map)) {
        fields.warning("map.cannot_be_built");
    }
    draw_small_map(fields.desk.gallery(), map, ImGui::GetContentRegionAvail());
}

// Am_MapProp.frm:1000
void draw_wandering(const Fields& fields, core::Map& map) {
    fields.gui.title("map.wandering");
    Choices chances;
    for (const int percent : {0, 1, 5, 10, 20, 25, 33, 50, 67, 75, 100}) {
        chances.push_back({percent, std::format("{} %", percent)});
    }
    fields.choice("map.hazard", map.wander_hazard, chances);
    Choices turns;
    for (int count = 0; count <= 200; count += 10) {
        turns.push_back({count, std::to_string(count)});
    }
    fields.choice("map.interval", map.wander_interval, turns);
}

// ------------------------------------------------------------------------------ A tile

/// The four sides of a cell from above, and what stands there.
void draw_sides(const Fields& fields, const core::Tile& tile, const core::Map& map) {
    constexpr float scale = 2;
    const TileSheet sheet = fields.desk.gallery().tiles(map.picture);
    const ImVec2 size{TileSheet::tile_width * scale, TileSheet::tile_height * scale};
    const ImVec2 corner = ImGui::GetCursorScreenPos();
    draw_part(sheet.texture, sheet.part(tile.picture_index), size);
    // The ground of a tile is a diamond in its lower part.
    const float height = TileSheet::tile_width * scale / 2;
    const ImVec2 left{corner.x, corner.y + size.y - height / 2};
    const ImVec2 right{corner.x + size.x, left.y};
    const ImVec2 up{corner.x + size.x / 2, left.y - height / 2};
    const ImVec2 down{up.x, left.y + height / 2};
    const std::array sides{std::pair{left, up}, std::pair{up, right}, std::pair{left, down},
                           std::pair{down, right}};
    ImDrawList& list = *ImGui::GetWindowDrawList();
    for (int side = 0; side < 4; ++side) {
        const auto& [from, to] = sides[static_cast<std::size_t>(side)];
        const ImU32 colour = tile.blocks_way(side)    ? IM_COL32(232, 72, 60, 255)
                             : tile.blocks_view(side) ? IM_COL32(90, 150, 240, 255)
                                                      : IM_COL32(150, 150, 150, 90);
        list.AddLine(from, to, colour, tile.blocks_way(side) || tile.blocks_view(side) ? 3.0F : 1);
    }
}

/// The original called the last five numbers days, but for the game such a "day" has 20 turns and
/// not 200. The names tell the truth. Tile.cls:104, Am_area.Frm:541
std::string cost_name(const Gui& gui, int code) {
    core::Tile tile;
    tile.movement_cost_code = code;
    const int tenths = tile.movement_cost();
    return tenths < 10 ? gui.text("cost.part", {{"tenths", tenths}})
                       : gui.text("cost.turns", {{"count", tenths / 10}});
}

Choices costs(const Gui& gui, int now) {
    Choices choices;
    constexpr int known = 20;
    for (int code = 0; code < known; ++code) {
        choices.push_back({code, cost_name(gui, code)});
    }
    if (now >= known) {
        choices.push_back({now, cost_name(gui, now)});
    }
    return choices;
}

void draw_look(const Fields& fields, core::Tile& tile, const core::Map& map) {
    fields.line("field.name", tile.name);
    fields.tile_picture("tile.picture", tile.picture_index, map);
    int style = tile.style;
    if (fields.choice("tile.style", style,
                      terms(fields.gui, "tile_style", 12, core::tile_style_name))) {
        tile.set_style(style);
    }
    fields.choice("tile.terrain", tile.terrain_type,
                  terms(fields.gui, "terrain", 18, core::terrain_name));
    fields.choice("tile.cost", tile.movement_cost_code, costs(fields.gui, tile.movement_cost_code));
    Choices sets{{0, fields.gui.text("tile.no_set")}};
    for (const auto& set : map.tile_sets) {
        sets.push_back({set->index, set->name});
    }
    fields.choice("tile.set", tile.tile_set, sets);
}

void draw_walls(const Fields& fields, core::Tile& tile, const core::Map& map) {
    fields.gui.title("tile.sides");
    const Columns columns("sides", 2);
    draw_sides(fields, tile, map);
    columns.next();
    if (ImGui::BeginTable("walls", 3, ImGuiTableFlags_SizingFixedFit)) {
        ImGui::TableNextColumn();
        for (const char* const title : {"tile.no_way", "tile.no_view"}) {
            ImGui::TableNextColumn();
            ImGui::TextUnformatted(fields.gui.text(title).c_str());
        }
        for (int side = 0; side < 4; ++side) {
            ImGui::TableNextColumn();
            ImGui::AlignTextToFramePadding();
            ImGui::TextUnformatted(fields.gui.text(std::format("side.{}", side)).c_str());
            for (const auto& [title, first] : {std::pair{"no_way", 1}, std::pair{"no_view", 16}}) {
                ImGui::TableNextColumn();
                const std::string name = std::format("{} {}", title, side);
                bool on = core::has_bit(tile.walls, first << side);
                if (ImGui::Checkbox(("##" + name).c_str(), &on)) {
                    tile.walls = core::with_bit(tile.walls, first << side, on);
                    fields.changed();
                }
                fields.gui.note(name);
            }
        }
        ImGui::EndTable();
    }
}

void draw_door(const Fields& fields, core::Tile& tile, const core::Map& map) {
    fields.gui.title("tile.door");
    fields.number("tile.chance", tile.chance, byte_range);
    int keys = tile.keys();
    if (fields.keys("tile.keys", keys)) {
        tile.key = (tile.key & ~core::Tile::key_mask) | keys;
    }
    fields.tile("tile.swap", tile.swap_tile, map);
}

// --------------------------------------------------------------------- An entry point

/// The map that the object belongs to. It is always there: nobody else has tiles and entries.
std::shared_ptr<core::Map> map_of(const Fields& fields) {
    return fields.desk.document().find(owner_of(fields.place)).as<core::Map>();
}

}  // namespace

void draw_challenge(const Fields& fields, int& style) {
    int party = style & 3;
    if (fields.choice("challenge.party", party, terms(fields.gui, "party", 4))) {
        style = (style & ~3) | party;
    }
    int level = (style >> 2) & 3;
    if (fields.choice("challenge.level", level, terms(fields.gui, "level", 4))) {
        style = (style & ~0xC) | (level << 2);
    }
}

void draw_sheet(const Fields& fields, core::Map& map) {
    if (!ImGui::BeginTabBar("pages")) {
        return;
    }
    if (const Page page(fields.gui, "page.general"); page) {
        draw_map(fields, map);
        if (fields.desk.document().is_community()) {
            draw_wandering(fields, map);
        }
    }
    if (const Page page(fields.gui, "page.runes"); page) {
        draw_runes(fields, map);
    }
    if (const Page page(fields.gui, "page.generation"); page) {
        draw_generation(fields, map);
    }
    for (const Kind kind : {Kind::Encounter, Kind::EntryPoint, Kind::Theme, Kind::Tile,
                            Kind::TileSet, Kind::Creature}) {
        draw_parts_page(fields, kind);
    }
    ImGui::EndTabBar();
}

void draw_sheet(const Fields& fields, core::TileSet& tile_set) {
    fields.line("field.name", tile_set.name);
    fields.file("tile_set.picture", tile_set.picture, core::Asset::Wallpaper);
    draw_picture(fields.desk.gallery().picture(core::Asset::Wallpaper, tile_set.picture),
                 ImGui::GetContentRegionAvail());
}

void draw_sheet(const Fields& fields, core::Tile& tile) {
    const auto map = map_of(fields);
    if (!map) {
        return;
    }
    draw_look(fields, tile, *map);
    draw_walls(fields, tile, *map);
    draw_door(fields, tile, *map);
}

// The original did not save an entry point if one of its ends was wrong. AM_EntryPoint.frm:547
void draw_sheet(const Fields& fields, core::EntryPoint& entry) {
    const auto map = map_of(fields);
    if (!map) {
        return;
    }
    const Gui& gui = fields.gui;
    fields.line("field.name", entry.name);
    fields.paragraph("entry.description", entry.description, 5);
    int style = entry.style();
    if (fields.choice("entry.style", style, terms(gui, "exit", 3))) {
        entry.set_style(style);
    }
    fields.flag("entry.no_sign", entry, core::EntryPoint::NoExitSign);

    gui.title("entry.place");
    fields.number("entry.x", entry.map_x, {0, map->last_x()});
    fields.number("entry.y", entry.map_y, {0, map->last_y()});
    if (!can_stand(*map, {entry.map_x, entry.map_y})) {
        fields.warning("entry.closed");
    }

    gui.title("entry.target");
    constexpr int menu = 0;
    constexpr int any_map = -1;
    fields.way(entry.area_index, entry.map_index, entry.entry_index,
               {{menu, gui.text("way.menu")}, {any_map, gui.text("way.random")}});
    int kind = entry.map_style();
    if (fields.choice("entry.kind", kind, terms(gui, "map_kind", 4))) {
        entry.set_map_style(kind);
    }
    if (entry.area_index > 0 && !leads_somewhere(*fields.desk.document().tome(), entry.area_index,
                                                 entry.map_index, entry.entry_index)) {
        fields.warning("entry.target_closed");
    }
}

}  // namespace ors::creator
