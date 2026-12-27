#include "creator/map_window.h"

#include <imgui_internal.h>
#include <misc/cpp/imgui_stdlib.h>

#include <algorithm>
#include <array>
#include <cfloat>
#include <charconv>
#include <cmath>
#include <format>
#include <utility>
#include <vector>

#include "core/text.h"
#include "creator/commands.h"
#include "creator/fields.h"
#include "creator/labels.h"

namespace ors::creator {
namespace {

using core::Cell;
using core::Point;

// The sides of a cell are whole numbers at all these sizes, so there are no gaps between tiles.
constexpr std::array zooms{0.125F, 0.25F, 0.5F, 0.75F, 1.0F, 1.5F, 2.0F};

/// Free room around the map, so that its border can be seen well.
float margin() { return std::round(ImGui::GetFontSize() * 4); }

/// Where the map begins if nothing is scrolled. A small one is in the middle.
ImVec2 offset_of(const core::Map& map, float zoom, ImVec2 view) {
    const ImVec2 whole = MapCanvas::size_of(map, zoom);
    const auto offset = [](float size, float room) {
        return std::floor(std::max(margin(), (room - size) / 2));
    };
    return {offset(whole.x, view.x), offset(whole.y, view.y)};
}

/// The next widget stands in the same line if there is room for it.
void keep_line(float right, float width) {
    if (ImGui::GetItemRectMax().x + ImGui::GetStyle().ItemSpacing.x + width <= right) {
        ImGui::SameLine();
    }
}

float width_of_button(const std::string& text) {
    return ImGui::CalcTextSize(text.c_str()).x + ImGui::GetStyle().FramePadding.x * 2;
}

/// A button that stays down while its choice is the current one.
bool toggle(const std::string& label, bool is_on) {
    if (is_on) {
        ImGui::PushStyleColor(ImGuiCol_Button, ImGui::GetStyleColorVec4(ImGuiCol_ButtonActive));
    }
    const bool pressed = ImGui::Button(label.c_str());
    if (is_on) {
        ImGui::PopStyleColor();
    }
    return pressed;
}

/// "map 3,4" is a cell for the robot.
std::optional<Point> cell_named(std::string_view name) {
    constexpr std::string_view prefix = "map ";
    if (!name.starts_with(prefix)) {
        return std::nullopt;
    }
    name.remove_prefix(prefix.size());
    Point cell;
    const char* const end = name.data() + name.size();
    const auto [comma, no_x] = std::from_chars(name.data(), end, cell.x);
    if (no_x != std::errc{} || comma == end || *comma != ',') {
        return std::nullopt;
    }
    const auto [rest, no_y] = std::from_chars(comma + 1, end, cell.y);
    return no_y == std::errc{} && rest == end ? std::optional(cell) : std::nullopt;
}

}  // namespace

MapWindow::MapWindow(Desk& desk, Path place) : desk_(desk), place_(std::move(place)) {
    for (const float zoom : zooms) {
        if (zoom > zoom_ && zoom <= ImGui::GetStyle().FontScaleDpi) {
            zoom_ = zoom;  // points of this display are small
        }
    }
}

void MapWindow::draw(core::Map& map) {
    const core::Tome& tome = *desk_.document().tome();
    const Path start{{Kind::Area, tome.area_index}, {Kind::Map, tome.map_index}};
    look_.start = place_ == start ? tome.entry_index : 0;
    if (fresh_ == first_frames && !target_) {
        auto entry = map.entry_points.find(look_.start);
        if (!entry && !map.entry_points.empty()) {
            entry = map.entry_points[0];
        }
        // It may lie outside if the map has become smaller.
        target_ = entry && map.contains(entry->map_x, entry->map_y)
                      ? Point{entry->map_x, entry->map_y}
                      : Point{map.last_x() / 2, map.last_y() / 2};
    }
    follow_choice(map);
    take_keys();
    draw_tools();
    const float panel = ImGui::GetFontSize() * 15;
    const ImVec2 room = ImGui::GetContentRegionAvail();
    const float height = room.y - ImGui::GetTextLineHeightWithSpacing();
    draw_picture(map, {room.x - panel - ImGui::GetStyle().ItemSpacing.x, height});
    ImGui::SameLine();
    if (ImGui::BeginChild("panel", {panel, height})) {
        draw_layers();
        if (works_with_encounters()) {
            draw_encounters(map);
        } else {
            draw_tiles(map);
        }
    }
    ImGui::EndChild();
    draw_status(map);
    draw_menu();
}

// ------------------------------------------------------------------------------- Tools

void MapWindow::draw_tools() {
    const Gui& gui = desk_.gui;
    const float right = ImGui::GetCursorScreenPos().x + ImGui::GetContentRegionAvail().x;
    constexpr std::array tools{
        std::pair{Tool::Select, "tool.select"},   std::pair{Tool::Brush, "tool.brush"},
        std::pair{Tool::Fill, "tool.fill"},       std::pair{Tool::Eraser, "tool.eraser"},
        std::pair{Tool::Dropper, "tool.dropper"}, std::pair{Tool::Copy, "tool.copy"},
        std::pair{Tool::Stamp, "tool.stamp"},     std::pair{Tool::Hide, "tool.hide"},
        std::pair{Tool::Reveal, "tool.reveal"}};
    for (const auto& [tool, key] : tools) {
        if (tool != Tool::Select) {
            keep_line(right, width_of_button(gui.text(key)));
        }
        ImGui::BeginDisabled(tool == Tool::Stamp && stamp_.empty());
        if (toggle(gui.label(key), tool_ == tool)) {
            tool_ = tool;
        }
        gui.note(key);
        gui.explain(key);
        ImGui::EndDisabled();
    }

    const float digit = width_of_button("0") + ImGui::GetStyle().ItemSpacing.x;
    const std::string width = gui.text("tool.width");
    keep_line(right, ImGui::CalcTextSize(width.c_str()).x + digit * 3);
    ImGui::AlignTextToFramePadding();
    ImGui::TextUnformatted(width.c_str());
    for (const int cells : {1, 3, 5}) {
        ImGui::SameLine();
        if (toggle(std::format("{0}###width {0}", cells), width_ == cells)) {
            width_ = cells;
        }
        gui.note(std::format("width {}", cells));
        gui.explain("tool.width");
    }

    keep_line(right, width_of_button("100 %") + digit * 2);
    if (ImGui::Button("-###zoom out")) {
        change_zoom(-1, middle_of_view());
    }
    gui.note("zoom out");
    gui.explain("zoom");
    ImGui::SameLine();
    if (ImGui::Button(std::format("{} %###zoom", std::lround(zoom_ * 100)).c_str(),
                      {width_of_button("100 %"), 0})) {
        set_zoom(1, middle_of_view());
    }
    gui.note("zoom");
    gui.explain("zoom");
    ImGui::SameLine();
    if (ImGui::Button("+###zoom in")) {
        change_zoom(1, middle_of_view());
    }
    gui.note("zoom in");
    gui.explain("zoom");
}

void MapWindow::take_keys() {
    if (owners_ || corner_ || !carried_.empty()) {
        return;  // the mouse has not finished yet
    }
    if (is_here(desk_.chosen().place)) {
        creator::take_keys(desk_, pointed_);
    }
    constexpr std::array keys{
        std::pair{ImGuiKey_Escape, Tool::Select}, std::pair{ImGuiKey_V, Tool::Select},
        std::pair{ImGuiKey_B, Tool::Brush},       std::pair{ImGuiKey_G, Tool::Fill},
        std::pair{ImGuiKey_E, Tool::Eraser},      std::pair{ImGuiKey_I, Tool::Dropper},
        std::pair{ImGuiKey_C, Tool::Copy},        std::pair{ImGuiKey_S, Tool::Stamp},
        std::pair{ImGuiKey_H, Tool::Hide},        std::pair{ImGuiKey_R, Tool::Reveal}};
    for (const auto& [key, tool] : keys) {
        if (ImGui::Shortcut(key) && (tool != Tool::Stamp || !stamp_.empty())) {
            tool_ = tool;
        }
    }
    constexpr std::array<std::pair<ImGuiKey, std::optional<Layer>>, 4> layers{
        {{ImGuiKey_1, Layer::Bottom},
         {ImGuiKey_2, Layer::Middle},
         {ImGuiKey_3, Layer::Top},
         {ImGuiKey_4, std::nullopt}}};
    for (const auto& [key, layer] : layers) {
        if (ImGui::Shortcut(key)) {
            choose_layer(layer);
        }
    }
    if (ImGui::Shortcut(ImGuiKey_F) && tile_ != 0) {
        flips_[tile_] = !flips_[tile_];
    }
    if (ImGui::Shortcut(ImGuiKey_LeftBracket)) {
        width_ = std::max(width_ - 2, 1);
    }
    if (ImGui::Shortcut(ImGuiKey_RightBracket)) {
        width_ = std::min(width_ + 2, 5);
    }
    if (ImGui::Shortcut(ImGuiKey_Minus) || ImGui::Shortcut(ImGuiKey_KeypadSubtract)) {
        change_zoom(-1, middle_of_view());
    }
    if (ImGui::Shortcut(ImGuiKey_Equal) || ImGui::Shortcut(ImGuiKey_KeypadAdd)) {
        change_zoom(1, middle_of_view());
    }
    if (ImGui::Shortcut(ImGuiKey_0)) {
        set_zoom(1, middle_of_view());
    }
}

void MapWindow::choose_layer(std::optional<Layer> layer) {
    layer_ = layer;
    (layer ? look_.layers[static_cast<std::size_t>(*layer)] : look_.encounters) = true;
}

// ------------------------------------------------------------------------- The picture

void MapWindow::draw_picture(core::Map& map, ImVec2 size) {
    const ImVec2 whole = MapCanvas::size_of(map, zoom_);
    ImGui::SetNextWindowContentSize({whole.x + margin() * 2, whole.y + margin() * 2});
    if (const auto goal = std::exchange(goal_, std::nullopt)) {
        ImGui::SetNextWindowScroll({std::max(goal->x, 0.0F), std::max(goal->y, 0.0F)});
    }
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0));
    ImGui::PushStyleColor(ImGuiCol_ChildBg, IM_COL32(58, 58, 64, 255));
    const bool is_open = ImGui::BeginChild(
        "picture", size, ImGuiChildFlags_Borders,
        ImGuiWindowFlags_HorizontalScrollbar | ImGuiWindowFlags_NoScrollWithMouse);
    ImGui::PopStyleColor();
    ImGui::PopStyleVar();
    if (is_open) {
        const ImRect view = ImGui::GetCurrentWindow()->InnerRect;
        view_corner_ = view.Min;
        view_ = view.GetSize();
        const ImVec2 offset = offset_of(map, zoom_, view_);
        map_corner_ = {view.Min.x + offset.x - ImGui::GetScrollX(),
                       view.Min.y + offset.y - ImGui::GetScrollY()};
        MapCanvas canvas(desk_.gallery(), map, map_corner_, zoom_);

        ImGui::SetCursorScreenPos(view.Min);
        ImGui::InvisibleButton("cells", {std::max(view_.x, 1.0F), std::max(view_.y, 1.0F)},
                               ImGuiButtonFlags_MouseButtonLeft |
                                   ImGuiButtonFlags_MouseButtonRight |
                                   ImGuiButtonFlags_MouseButtonMiddle);
        const Point under = canvas.cell_at(ImGui::GetIO().MousePos);
        const bool is_near = ImGui::IsItemHovered() || ImGui::IsItemActive();
        pointed_ = is_near && map.contains(under.x, under.y) ? std::optional(under) : std::nullopt;

        canvas.draw(look_, chosen_encounter());
        show_plans(map, canvas);
        help_robot(map, canvas);
        move_view(map, canvas);
        receive(map, canvas);
        use_tool(map, canvas);
    }
    ImGui::EndChild();
}

/// The wheel scrolls, with Shift to the sides, and with Ctrl it changes the size.
void MapWindow::move_view(const core::Map& map, const MapCanvas& canvas) {
    const ImGuiIO& io = ImGui::GetIO();
    ImGui::SetItemKeyOwner(ImGuiMod_Alt);  // the dropper, otherwise it would go to the menu
    if (ImGui::IsItemHovered()) {
        ImGui::SetItemKeyOwner(ImGuiKey_MouseWheelX);
        ImGui::SetItemKeyOwner(ImGuiKey_MouseWheelY);
        ImVec2 way{io.MouseWheelH, io.MouseWheel};
        if (io.KeyShift) {
            std::swap(way.x, way.y);
        }
        if (io.KeyCtrl && way.y != 0) {
            change_zoom(way.y > 0 ? 1 : -1, io.MousePos);
        } else if (way.x != 0 || way.y != 0) {
            const float step = ImGui::GetFontSize() * 4;
            ImGui::SetScrollX(ImGui::GetScrollX() - way.x * step);
            ImGui::SetScrollY(ImGui::GetScrollY() - way.y * step);
        }
    }
    const bool holds_ground =
        tool_ == Tool::Select && carried_.empty() && ImGui::IsMouseDragging(ImGuiMouseButton_Left);
    if (ImGui::IsItemActive() && (holds_ground || ImGui::IsMouseDown(ImGuiMouseButton_Middle))) {
        ImGui::SetScrollX(ImGui::GetScrollX() - io.MouseDelta.x);
        ImGui::SetScrollY(ImGui::GetScrollY() - io.MouseDelta.y);
        ImGui::SetMouseCursor(ImGuiMouseCursor_ResizeAll);
    }
    if (!target_) {
        return;
    }
    const float edge = ImGui::GetFontSize() * 2;
    const ImVec2 place = canvas.middle_of(*target_);
    const ImRect seen({view_corner_.x + edge, view_corner_.y + edge},
                      {view_corner_.x + view_.x - edge, view_corner_.y + view_.y - edge});
    if (fresh_ > 0 || !seen.Contains(place)) {
        const ImVec2 offset = offset_of(map, zoom_, view_);
        goal_ = ImVec2(offset.x + place.x - map_corner_.x - view_.x / 2,
                       offset.y + place.y - map_corner_.y - view_.y / 2);
    }
    if (fresh_ > 0) {
        --fresh_;  // a new window gets its size only after a while
    }
    if (fresh_ == 0) {
        target_.reset();
    }
}

ImVec2 MapWindow::middle_of_view() const {
    return {view_corner_.x + view_.x / 2, view_corner_.y + view_.y / 2};
}

void MapWindow::change_zoom(int steps, ImVec2 fixed_point) {
    const auto now = std::ranges::find(zooms, zoom_) - zooms.begin();
    const auto next = std::clamp<std::ptrdiff_t>(now + steps, 0, std::ssize(zooms) - 1);
    set_zoom(zooms[static_cast<std::size_t>(next)], fixed_point);
}

void MapWindow::set_zoom(float zoom, ImVec2 fixed_point) {
    const auto map = desk_.document().find(place_).as<core::Map>();
    if (zoom == zoom_ || !map) {
        return;
    }
    const float before = std::exchange(zoom_, zoom);
    const ImVec2 offset = offset_of(*map, zoom_, view_);
    goal_ = ImVec2(offset.x + (fixed_point.x - map_corner_.x) / before * zoom_ -
                       (fixed_point.x - view_corner_.x),
                   offset.y + (fixed_point.y - map_corner_.y) / before * zoom_ -
                       (fixed_point.y - view_corner_.y));
}

void MapWindow::help_robot(const core::Map& map, const MapCanvas& canvas) {
    Robot* const robot = desk_.gui.robot();
    if (robot == nullptr || robot->wanted().empty()) {
        return;
    }
    const auto show = [&](Point cell, ImVec2 place) {
        const ImRect view(view_corner_, {view_corner_.x + view_.x, view_corner_.y + view_.y});
        if (view.Contains(place)) {
            robot->found(place);
        } else {
            target_ = cell;
        }
    };
    if (const auto cell = cell_named(robot->wanted())) {
        show(*cell, canvas.middle_of(*cell));
    }
    for (const auto& encounter : map.encounters) {
        const auto look_at = [&](const auto& list, Kind kind) {
            for (const auto& somebody : list) {
                if (robot->wanted() == "figure " + somebody->name &&
                    is_on_map(map, *encounter, *somebody)) {
                    const Point cell{somebody->map_x, somebody->map_y};
                    const auto* const figure =
                        canvas.find({Kind::Encounter, encounter->index}, {kind, somebody->index});
                    show(cell, figure ? ImVec2((figure->from.x + figure->to.x) / 2,
                                               (figure->from.y + figure->to.y) / 2)
                                      : canvas.middle_of(cell));
                }
            }
        };
        look_at(encounter->creatures, Kind::Creature);
        look_at(encounter->items, Kind::Item);
    }
}

/// What a click would change, and where the chosen things are.
void MapWindow::show_plans(const core::Map& map, const MapCanvas& canvas) const {
    if (marks_tile_ && tile_ != 0 && !works_with_encounters()) {
        for (const Point cell : cells_with_tile(map, tile_)) {
            canvas.outline(cell, MapColour::good, 2);
        }
    }
    const Path& chosen = desk_.chosen().place;
    if (is_here(chosen)) {
        const Step& part = chosen[place_.size()];
        const auto entry = map.entry_points.find(part.index);
        if (part.kind == Kind::EntryPoint && entry) {
            canvas.outline({entry->map_x, entry->map_y}, MapColour::chosen, 3);
        } else if (chosen.size() > place_.size() + 1) {
            if (const auto* figure = canvas.find(part, chosen[place_.size() + 1])) {
                ImGui::GetWindowDrawList()->AddRect({figure->from.x - 2, figure->from.y - 2},
                                                    {figure->to.x + 2, figure->to.y + 2},
                                                    MapColour::chosen, 3, 2);
            }
        }
    }
    const Point under = canvas.cell_at(ImGui::GetIO().MousePos);
    if (corner_) {
        const auto [left, right] = std::minmax(corner_->x, under.x);
        const auto [top, bottom] = std::minmax(corner_->y, under.y);
        for (int y = std::max(top, 0); y <= std::min(bottom, map.last_y()); ++y) {
            for (int x = std::max(left, 0); x <= std::min(right, map.last_x()); ++x) {
                canvas.fill({x, y}, IM_COL32(255, 255, 255, 70));
            }
        }
        return;
    }
    if (!pointed_ || ImGui::IsItemActive()) {
        return;
    }
    if (tool_ == Tool::Stamp) {
        const Point corner = stamp_.corner_for(*pointed_);
        for (int row = 1 - stamp_.width(); row < stamp_.height(); ++row) {  // those behind first
            for (int x = std::max(-row, 0); x < std::min(stamp_.width(), stamp_.height() - row);
                 ++x) {
                const Point cell{corner.x + x, corner.y + x + row};
                for (const Layer layer : all_layers) {
                    canvas.draw_piece(cell, piece_at(stamp_.at(x, x + row), layer), 0.6F);
                }
                canvas.outline(cell, IM_COL32(255, 255, 255, 60), 1);
            }
        }
        return;
    }
    const Cells cells = is_brush() ? cells_under(map, *pointed_, width_) : Cells{*pointed_};
    for (const Point cell : cells) {
        if (tool_ == Tool::Brush && !works_with_encounters()) {
            canvas.draw_piece(cell, piece(), 0.6F);
        }
        canvas.outline(cell, MapColour::plain, 1);
    }
}

// ------------------------------------------------------------------ What the author does

bool MapWindow::is_brush() const {
    return tool_ == Tool::Brush || tool_ == Tool::Eraser || tool_ == Tool::Hide ||
           tool_ == Tool::Reveal;
}

bool MapWindow::has_paint(const core::Map& map) const {
    return works_with_encounters() ? map.encounters.find(encounter_) != nullptr
                                   : map.tiles.find(tile_) != nullptr;
}

Piece MapWindow::piece() const {
    const auto turned = flips_.find(tile_);
    return {.tile = tile_, .flipped = turned != flips_.end() && turned->second};
}

int MapWindow::chosen_encounter() const {
    const Path& chosen = desk_.chosen().place;
    const bool is_chosen =
        is_here(chosen) && chosen[place_.size()] == Step{Kind::Encounter, encounter_};
    return is_chosen || works_with_encounters() ? encounter_ : 0;
}

bool MapWindow::is_here(const Path& place) const {
    return place.size() > place_.size() && is_inside(place, place_);
}

Path MapWindow::object_at(const core::Map& map, const MapCanvas& canvas, ImVec2 point) const {
    if (const MapCanvas::Figure* figure = canvas.figure_at(point)) {
        return place_ / figure->way[0] / figure->way[1];
    }
    const Point cell = canvas.cell_at(point);
    for (const auto& entry : map.entry_points) {
        if (look_.entries && Point{entry->map_x, entry->map_y} == cell) {
            return place_ / Step{Kind::EntryPoint, entry->index};
        }
    }
    const auto encounter =
        map.contains(cell.x, cell.y) ? map.encounter_at(cell.x, cell.y) : nullptr;
    return encounter ? place_ / Step{Kind::Encounter, encounter->index} : place_;
}

void MapWindow::use_tool(core::Map& map, const MapCanvas& canvas) {
    const ImGuiIO& io = ImGui::GetIO();
    if (ImGui::IsItemHovered() && ImGui::IsMouseReleased(ImGuiMouseButton_Right)) {
        choose(object_at(map, canvas, io.MousePos));
        menu_cell_ = pointed_;
        opens_menu_ = true;
        return;
    }
    const bool begins = ImGui::IsItemActivated() && ImGui::IsMouseClicked(ImGuiMouseButton_Left);
    const bool goes_on = ImGui::IsItemActive() && ImGui::IsMouseDown(ImGuiMouseButton_Left);
    const bool ends = ImGui::IsItemDeactivated();
    Document& document = desk_.document();

    if (tool_ == Tool::Select) {
        if (begins) {
            select(map, canvas);
        }
        carry(map, canvas);
        return;
    }
    if (tool_ == Tool::Dropper || (io.KeyAlt && !owners_)) {
        if (goes_on && pointed_) {
            take_piece(map, *pointed_);
        }
        if (ends && tool_ == Tool::Dropper && ImGui::IsMouseReleased(ImGuiMouseButton_Left)) {
            tool_ = Tool::Brush;
        }
        return;
    }
    if (tool_ == Tool::Copy) {
        if (begins) {
            corner_ = pointed_;
        }
        if (ends && corner_) {
            stamp_ = Stamp(map, *corner_, canvas.cell_at(io.MousePos));
            corner_.reset();
            tool_ = Tool::Stamp;
        }
        return;
    }
    if (tool_ == Tool::Stamp) {
        if (begins && pointed_) {
            stamp_.put(map, stamp_.corner_for(*pointed_));
            document.touch(place_);
        }
        return;
    }

    if ((tool_ == Tool::Brush || tool_ == Tool::Fill) && !has_paint(map)) {
        return;
    }
    if (begins) {
        owners_.emplace(map);
        last_cell_.reset();
        if (tool_ == Tool::Brush || tool_ == Tool::Fill) {
            choose_layer(layer_);
        }
        if (tool_ == Tool::Fill && pointed_) {
            change(map,
                   layer_ ? cells_alike(map, *pointed_, *layer_) : room_around(map, *pointed_));
        } else if (io.KeyCtrl && is_brush() && tool_ != Tool::Brush) {  // Am_TileMap.Frm:1800
            const Point middle{map.last_x() / 2, map.last_y() / 2};
            change(map, cells_under(map, middle, 2 * std::max(map.last_x(), map.last_y()) + 1));
        }
    }
    if (goes_on && owners_ && is_brush()) {
        draw_line(map, canvas.cell_at(io.MousePos));
    }
    if (ends && owners_) {
        document.settle(place_, *owners_);
        owners_.reset();
    }
}

void MapWindow::draw_line(core::Map& map, Point cell) {
    if (last_cell_ == cell) {
        return;
    }
    for (const Point step : cells_between(last_cell_.value_or(cell), cell)) {
        change(map, cells_under(map, step, width_));
    }
    last_cell_ = cell;
}

void MapWindow::change(core::Map& map, const Cells& cells) {
    // The original took everything away that could be seen. Am_TileMap.Frm:981
    const bool one_layer = ImGui::GetIO().KeyShift;
    for (const Point place : cells) {
        Cell& cell = map.at(place.x, place.y);
        if (tool_ == Tool::Hide || tool_ == Tool::Reveal) {
            cell.set(Cell::Hidden, tool_ == Tool::Hide);
        } else if (works_with_encounters()) {
            cell.encounter = tool_ == Tool::Eraser ? 0 : encounter_;
        } else if (tool_ == Tool::Eraser) {
            for (const Layer layer : all_layers) {
                if (look_.layers[static_cast<std::size_t>(layer)] &&
                    (!one_layer || layer == layer_)) {
                    put_piece(cell, layer, {});
                }
            }
            if (cell.is_empty()) {
                cell.set(Cell::Hidden, true);  // like a new one. Am_TileMap.Frm:940
            }
        } else {
            put_piece(cell, *layer_, piece());
        }
    }
    desk_.document().touch(place_);
}

void MapWindow::take_piece(const core::Map& map, Point place) {
    const Cell& cell = map.at(place.x, place.y);
    if (works_with_encounters()) {
        if (cell.encounter != 0) {
            choose(place_ / Step{Kind::Encounter, cell.encounter});
        }
        return;
    }
    Piece found = piece_at(cell, *layer_);
    for (const Layer layer : {Layer::Top, Layer::Middle, Layer::Bottom}) {
        if (found.tile == 0 && look_.layers[static_cast<std::size_t>(layer)]) {
            found = piece_at(cell, layer);
            layer_ = found.tile != 0 ? layer : layer_;
        }
    }
    if (found.tile != 0) {
        tile_ = found.tile;
        flips_[tile_] = found.flipped;
        shows_tile_ = true;
    }
}

void MapWindow::choose(const Path& place) {
    followed_ = place;
    if (is_here(place) && place[place_.size()].kind == Kind::Encounter) {
        encounter_ = place[place_.size()].index;
    }
    if (place != desk_.chosen().place) {
        desk_.show(place);
    }
}

void MapWindow::select(const core::Map& map, const MapCanvas& canvas) {
    const ImVec2 mouse = ImGui::GetIO().MousePos;
    const Path place = object_at(map, canvas, mouse);
    if (ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left) && is_here(place)) {
        desk_.open(place);
        return;
    }
    choose(place);
    const Object object = desk_.document().find(place);
    const auto take = [&](const auto& somebody, ImVec2 feet) {
        if (somebody) {
            carried_ = place;
            grip_ = {feet.x - mouse.x, feet.y - mouse.y};
        }
    };
    if (const MapCanvas::Figure* figure = canvas.figure_at(mouse)) {
        const ImVec2 feet{(figure->from.x + figure->to.x) / 2, figure->to.y};
        take(object.as<core::Creature>(), feet);
        take(object.as<core::Item>(), feet);
    }
    take(object.as<core::EntryPoint>(), mouse);
}

bool MapWindow::show_target(const core::Map& map, const MapCanvas& canvas, const Cargo& cargo,
                            Point cell) const {
    const Document& document = desk_.document();
    const auto owner = cargo.guest ? document.owner_on(cargo.kind, place_, cell)
                                   : document.owner_on(cargo.place, place_, cell);
    canvas.outline(cell, owner ? MapColour::chosen : MapColour::bad, 3);
    if (!owner) {
        ImGui::SetMouseCursor(ImGuiMouseCursor_NotAllowed);
        return false;
    }
    if (const auto encounter = document.find(*owner).as<core::Encounter>()) {
        const bool is_free = map.at(cell.x, cell.y).encounter == 0;
        if (is_free || cargo.guest || *owner != owner_of(cargo.place)) {
            ImGui::BeginTooltip();
            ImGui::TextUnformatted(
                desk_.gui
                    .text(is_free ? "map.takes_cell" : "map.joins", {{"name", encounter->name}})
                    .c_str());
            ImGui::EndTooltip();
        }
    }
    return true;
}

void MapWindow::receive(const core::Map& map, const MapCanvas& canvas) {
    if (!desk_.carried || !ImGui::BeginDragDropTarget()) {
        return;
    }
    const ImGuiPayload* const payload =
        ImGui::AcceptDragDropPayload("object", ImGuiDragDropFlags_AcceptBeforeDelivery |
                                                   ImGuiDragDropFlags_AcceptNoDrawDefaultRect);
    const ImVec2 mouse = ImGui::GetIO().MousePos;
    const Point cell = canvas.cell_at(mouse);
    if (payload != nullptr && show_target(map, canvas, *desk_.carried, cell) &&
        payload->IsDelivery()) {
        const bool copy = ImGui::GetIO().KeyShift;
        const int spot = canvas.spot_at(desk_.carried->kind, cell, mouse);
        desk_.later([&desk = desk_, map = place_, copy, from = *desk_.carried, cell, spot] {
            Document& document = desk.document();
            const auto place = from.guest ? desk.insert(*document.owner_on(from.kind, map, cell),
                                                        *from.guest, cell)
                               : copy ? document.paste(*document.owner_on(from.place, map, cell),
                                                       document.find(from.place), cell)
                                      : document.bring(from.place, map, cell, spot);
            if (place) {
                desk.show(*place);
            }
        });
    }
    ImGui::EndDragDropTarget();
}

void MapWindow::carry(const core::Map& map, const MapCanvas& canvas) {
    if (carried_.empty()) {
        return;
    }
    const ImGuiIO& io = ImGui::GetIO();
    const bool has_moved = io.MouseDragMaxDistanceSqr[ImGuiMouseButton_Left] >=
                           io.MouseDragThreshold * io.MouseDragThreshold;
    const ImVec2 feet{io.MousePos.x + grip_.x, io.MousePos.y + grip_.y};
    const Point cell = canvas.cell_at(feet);
    if (ImGui::IsItemActive()) {
        if (has_moved) {
            show_target(map, canvas, {.kind = carried_.back().kind, .place = carried_}, cell);
            if (carried_.back().kind != Kind::EntryPoint) {
                canvas.draw_shadow(carried_[place_.size()], carried_[place_.size() + 1],
                                   ImGui::GetMouseDragDelta(ImGuiMouseButton_Left));
            }
        }
        return;
    }
    if (has_moved && ImGui::IsItemDeactivated()) {
        const int spot = canvas.spot_at(carried_.back().kind, cell, feet);
        desk_.later([&desk = desk_, map = place_, object = carried_, cell, spot] {
            if (const auto place = desk.document().bring(object, map, cell, spot)) {
                desk.show(*place);
            }
        });
    }
    carried_.clear();
}

// -------------------------------------------------------------- What is chosen elsewhere

void MapWindow::follow_choice(const core::Map& map) {
    const Path& chosen = desk_.chosen().place;
    if (chosen == followed_) {
        return;
    }
    followed_ = chosen;
    if (!is_here(chosen)) {
        return;
    }
    const Step& part = chosen[place_.size()];
    if (part.kind == Kind::Tile) {
        tile_ = part.index;
        shows_tile_ = true;
    } else if (const auto entry = map.entry_points.find(part.index);
               part.kind == Kind::EntryPoint && entry) {
        target_ = Point{entry->map_x, entry->map_y};
    } else if (const auto encounter = map.encounters.find(part.index);
               part.kind == Kind::Encounter && encounter) {
        encounter_ = part.index;
        // Am_TileMap.Frm:1672
        if (const Cells cells = cells_of_encounter(map, part.index); !cells.empty()) {
            target_ = cells.front();
        }
        const std::size_t length = std::min(chosen.size(), place_.size() + 2);
        const Object object = desk_.document().find(
            Path(chosen.begin(), chosen.begin() + static_cast<std::ptrdiff_t>(length)));
        const auto look_at = [&](const auto& somebody) {
            if (somebody && is_on_map(map, *encounter, *somebody)) {
                target_ = Point{somebody->map_x, somebody->map_y};
            }
        };
        look_at(object.as<core::Creature>());
        look_at(object.as<core::Item>());
    }
}

// Am_TileMap.Frm:752
void MapWindow::draw_menu() {
    const Gui& gui = desk_.gui;
    if (std::exchange(opens_menu_, false)) {
        ImGui::OpenPopup("menu");
    }
    if (!ImGui::BeginPopup("menu")) {
        return;
    }
    const Line line = desk_.chosen();
    const bool is_object = is_here(line.place);
    if (is_object) {
        draw_commands(desk_, line, menu_cell_);
    }
    if (menu_cell_) {
        if (is_object) {
            ImGui::Separator();
        }
        for (const Kind kind : {Kind::EntryPoint, Kind::Encounter}) {
            if (gui.menu_item("new." + std::string(key_of(kind)))) {
                add_part(desk_, place_, kind, menu_cell_);
            }
        }
        if (!is_object) {
            draw_insert(desk_, {place_}, menu_cell_);
            draw_paste(desk_, {place_}, menu_cell_);
            if (gui.menu_item("map.properties")) {
                desk_.open(place_);
            }
        }
    }
    ImGui::EndPopup();
}

}  // namespace ors::creator
