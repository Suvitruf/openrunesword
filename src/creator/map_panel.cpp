// The right side of the map window: layers, tiles and encounters. The line below it is here too.
#include <imgui.h>
#include <misc/cpp/imgui_stdlib.h>

#include <algorithm>
#include <cfloat>
#include <format>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "core/text.h"
#include "creator/fields.h"
#include "creator/labels.h"
#include "creator/map_window.h"

namespace ors::creator {
namespace {

using core::Cell;
using core::Point;

template <class T>
std::string name_in(const core::Collection<T>& list, int index) {
    const auto found = list.find(index);
    return found ? found->name : std::string();
}

}  // namespace

void MapWindow::draw_layers() {
    const Gui& gui = desk_.gui;
    const auto draw_eye = [&](const std::string& key, bool& on) {
        ImGui::Checkbox(("##" + key).c_str(), &on);
        gui.note(key);
        gui.explain("show");
        ImGui::SameLine();
    };
    const auto draw_layer = [&](const char* name, std::optional<Layer> layer, bool& eye) {
        draw_eye("show." + std::string(name), eye);
        const std::string key = "layer." + std::string(name);
        if (ImGui::RadioButton(gui.label(key).c_str(), layer_ == layer)) {
            choose_layer(layer);
        }
        gui.note(key);
        gui.explain(key);
    };
    draw_layer("top", Layer::Top, look_.layers[2]);
    draw_layer("middle", Layer::Middle, look_.layers[1]);
    draw_layer("bottom", Layer::Bottom, look_.layers[0]);
    draw_layer("encounters", std::nullopt, look_.encounters);
    gui.checkbox("show.inhabitants", look_.inhabitants);
    gui.checkbox("show.entries", look_.entries);
    gui.checkbox("show.walls", look_.walls);
    gui.explain("show.walls");
    look_.fog = tool_ == Tool::Hide || tool_ == Tool::Reveal;
}

void MapWindow::draw_tiles(core::Map& map) {
    const Gui& gui = desk_.gui;
    gui.title("folder.tile");
    if (map.tiles.empty()) {
        ImGui::TextWrapped("%s", gui.text("map.no_tiles").c_str());
        if (gui.button("command.properties")) {
            desk_.open(place_);
        }
        return;
    }
    if (shows_tile_ && (tile_set_ != 0 || !filter_.empty())) {
        tile_set_ = 0;
        filter_.clear();
    }
    if (!map.tile_sets.empty()) {
        ImGui::SetNextItemWidth(-FLT_MIN);
        const std::string all = gui.text("map.all_tiles");
        const std::string now = tile_set_ == 0 ? all : name_in(map.tile_sets, tile_set_);
        if (ImGui::BeginCombo("##tile set", now.c_str())) {
            if (ImGui::Selectable(all.c_str(), tile_set_ == 0)) {
                tile_set_ = 0;
            }
            for (const auto& set : map.tile_sets) {
                ImGui::PushID(set->index);
                if (ImGui::Selectable(set->name.c_str(), tile_set_ == set->index)) {
                    tile_set_ = set->index;
                }
                gui.note("choice " + set->name);
                ImGui::PopID();
            }
            ImGui::EndCombo();
        } else {
            gui.note("tile set");
        }
    }
    ImGui::SetNextItemWidth(-FLT_MIN);
    ImGui::InputTextWithHint("##map.find", gui.text("map.find").c_str(), &filter_);
    gui.note("map.find");
    ImGui::BeginDisabled(tile_ == 0);
    if (bool turned = piece().flipped; gui.checkbox("map.flip", turned)) {
        flips_[tile_] = turned;
    }
    gui.explain("map.flip");
    const std::size_t count = tile_ == 0 ? 0 : cells_with_tile(map, tile_).size();
    ImGui::Checkbox(
        Gui::named(gui.text("map.mark", {{"count", static_cast<int>(count)}}), "map.mark").c_str(),
        &marks_tile_);
    gui.note("map.mark");
    ImGui::EndDisabled();

    if (ImGui::BeginChild("tiles")) {
        draw_palette(map);
    }
    ImGui::EndChild();
}

// Am_TileMap.Frm:1126
void MapWindow::draw_palette(const core::Map& map) {
    const Gui& gui = desk_.gui;
    const TileSheet sheet = desk_.gallery().tiles(map.picture);
    const float space = ImGui::GetStyle().ItemSpacing.x;
    const float scale = std::max(ImGui::GetStyle().FontScaleDpi, 1.0F);
    const ImVec2 size{TileSheet::tile_width * scale, TileSheet::tile_height * scale};
    const int in_row = std::max(
        static_cast<int>((ImGui::GetContentRegionAvail().x + space) / (size.x + space)), 1);
    int column = 0;
    for (const auto& tile : map.tiles) {
        if ((tile_set_ != 0 && tile->tile_set != tile_set_) ||
            !core::contains_ignoring_case(tile->name, filter_)) {
            continue;
        }
        if (column++ % in_row != 0) {
            ImGui::SameLine();
        }
        // A tile remembers how the author has turned it the last time.
        const bool turned =
            flips_.try_emplace(tile->index, core::has_bit(tile->key, 1)).first->second;
        const auto take = [&] {
            tile_ = tile->index;
            if (tool_ != Tool::Fill) {
                tool_ = Tool::Brush;
            }
        };
        ImGui::PushID(tile->index);
        const ImVec2 corner = ImGui::GetCursorPos();
        if (ImGui::Selectable("##tile", tile->index == tile_, ImGuiSelectableFlags_AllowDoubleClick,
                              size)) {
            take();
            if (ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left)) {
                flips_[tile_] = !turned;
            }
        }
        gui.note(std::format("tile {}", tile->index));
        gui.hint(tile->name);
        if (ImGui::IsItemHovered() && ImGui::IsMouseReleased(ImGuiMouseButton_Right)) {
            take();
            choose(place_ / Step{Kind::Tile, tile->index});
            menu_cell_.reset();
            opens_menu_ = true;
        }
        if (tile->index == tile_ && std::exchange(shows_tile_, false)) {
            ImGui::SetScrollHereY();
        }
        if (const SDL_FRect part = sheet.part(tile->picture_index); part.w > 0) {
            ImGui::SetCursorPos(corner);
            draw_part(sheet.texture, part, size, turned);
        }
        ImGui::PopID();
    }
}

void MapWindow::draw_encounters(core::Map& map) {
    const Gui& gui = desk_.gui;
    gui.title("folder.encounter");
    if (map.encounters.empty()) {
        ImGui::TextWrapped("%s", gui.text("map.no_encounters").c_str());
        return;
    }
    ImGui::SetNextItemWidth(-FLT_MIN);
    ImGui::InputTextWithHint("##map.find", gui.text("map.find").c_str(), &filter_);
    gui.note("map.find");
    if (const auto encounter = map.encounters.find(encounter_)) {
        draw_strangers(map, *encounter);
    }
    if (ImGui::BeginChild("encounters")) {
        const float height = ImGui::GetTextLineHeight();
        for (const auto& encounter : map.encounters) {
            if (!core::contains_ignoring_case(encounter->name, filter_)) {
                continue;
            }
            ImGui::PushID(encounter->index);
            const ImVec2 corner = ImGui::GetCursorScreenPos();
            const bool is_chosen = encounter->index == encounter_;
            ImGui::Dummy({height, height});
            ImGui::GetWindowDrawList()->AddRectFilled(
                corner, {corner.x + height, corner.y + height},
                is_chosen ? MapColour::chosen : colour_of_encounter(encounter->index, 0.8F), 3);
            ImGui::SameLine();
            if (ImGui::Selectable(encounter->name.c_str(), is_chosen)) {
                followed_.clear();  // the map shows it again if it was already the chosen one
                encounter_ = encounter->index;
                desk_.show(place_ / Step{Kind::Encounter, encounter->index});
            }
            gui.note("encounter " + encounter->name);
            ImGui::PopID();
        }
    }
    ImGui::EndChild();
}

/// Whoever does not stand on the map. Things without a place get one from the game when the party
/// comes, creatures do not. 2004:Dt_Main.frm:13525
void MapWindow::draw_strangers(const core::Map& map, const core::Encounter& encounter) {
    constexpr int most = 12;
    struct Names {
        int count = 0;
        std::string text{};
    };
    Names strangers;
    Names lucky;
    const auto add = [](Names& names, const std::string& name) {
        if (++names.count <= most) {
            names.text += (names.text.empty() ? "" : ", ") + name;
        } else if (names.count == most + 1) {
            names.text += "\u2026";
        }
    };
    for (const auto& creature : encounter.creatures) {
        if (!is_on_map(map, encounter, *creature)) {
            add(strangers, creature->name);
        }
    }
    for (const auto& item : encounter.items) {
        if (!is_on_map(map, encounter, *item)) {
            add(item->map_x == 0 && item->map_y == 0 ? lucky : strangers, item->name);
        }
    }
    if (strangers.count + lucky.count == 0) {
        return;
    }
    const auto draw = [&](std::string_view key, const Names& names) {
        if (names.count > 0) {
            ImGui::PushTextWrapPos(0);
            ImGui::TextDisabled("%s", desk_.gui.text(key, {{"names", names.text}}).c_str());
            ImGui::PopTextWrapPos();
        }
    };
    draw("map.strangers", strangers);
    draw("map.any_cell", lucky);
    ImGui::BeginDisabled(cells_of_encounter(map, encounter.index).empty());
    if (desk_.gui.button("map.gather")) {
        desk_.document().gather(place_ / Step{Kind::Encounter, encounter.index});
    }
    desk_.gui.explain("map.gather");
    ImGui::EndDisabled();
}

// ----------------------------------------------------------------------- Under the map

void MapWindow::draw_status(const core::Map& map) const {
    const Gui& gui = desk_.gui;
    if ((tool_ == Tool::Brush || tool_ == Tool::Fill) && !has_paint(map)) {
        const char* const key = works_with_encounters() ? "map.no_encounter" : "map.no_tile";
        ImGui::TextUnformatted(gui.text(key).c_str());
        return;
    }
    if (!pointed_ || !map.contains(pointed_->x, pointed_->y)) {
        ImGui::TextDisabled("%s", gui.text("map.help").c_str());
        return;
    }
    const Cell& cell = map.at(pointed_->x, pointed_->y);
    std::vector<std::string> facts{gui.text("map.cell", {{"x", pointed_->x}, {"y", pointed_->y}})};
    const auto add = [&](std::string_view key, const std::string& name) {
        if (!name.empty()) {
            facts.push_back(gui.text(key, {{"name", name}}));
        }
    };
    add("map.bottom", name_in(map.tiles, cell.bottom));
    add("map.middle", name_in(map.tiles, cell.middle));
    add("map.top", name_in(map.tiles, cell.top));
    add("map.encounter", name_in(map.encounters, cell.encounter));
    for (const auto& entry : map.entry_points) {
        if (Point{entry->map_x, entry->map_y} == *pointed_) {
            add(entry->index == look_.start ? "map.start" : "map.entry", entry->name);
        }
    }
    for (std::size_t i = 0; i < facts.size(); ++i) {
        if (i > 0) {
            ImGui::SameLine(0, ImGui::GetFontSize() * 1.5F);
        }
        ImGui::TextUnformatted(facts[i].c_str());
    }
}

}  // namespace ors::creator
