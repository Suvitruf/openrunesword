// The window where the author draws a map. Am_TileMap.Frm
#pragma once

#include <imgui.h>

#include <map>
#include <optional>
#include <string>
#include <string_view>

#include "core/model/model.h"
#include "creator/brush.h"
#include "creator/desk.h"
#include "creator/map_canvas.h"

namespace ors::creator {

class MapWindow {
public:
    MapWindow(Desk& desk, Path place);

    /// Everything inside of the window. The map may be another object in memory every time.
    void draw(core::Map& map);

private:
    enum class Tool { Select, Brush, Fill, Eraser, Dropper, Copy, Stamp, Hide, Reveal };

    // What is drawn.
    void draw_tools();
    void draw_picture(core::Map& map, ImVec2 size);
    void draw_layers();
    void draw_tiles(core::Map& map);
    void draw_palette(const core::Map& map);
    void draw_encounters(core::Map& map);
    void draw_strangers(const core::Map& map, const core::Encounter& encounter);
    void draw_status(const core::Map& map) const;
    void draw_menu();
    void show_plans(const core::Map& map, const MapCanvas& canvas) const;

    // What the author does.
    void take_keys();
    void move_view(const core::Map& map, const MapCanvas& canvas);
    /// The point of the screen keeps its cell.
    void change_zoom(int steps, ImVec2 fixed_point);
    void set_zoom(float zoom, ImVec2 fixed_point);
    ImVec2 middle_of_view() const;
    void use_tool(core::Map& map, const MapCanvas& canvas);
    void select(const core::Map& map, const MapCanvas& canvas);
    void carry(const core::Map& map, const MapCanvas& canvas);
    /// Somebody comes from the trees.
    void receive(const core::Map& map, const MapCanvas& canvas);
    /// The cell where the object would stand, and what that means for encounters. False if it
    /// cannot be there.
    bool show_target(const core::Map& map, const MapCanvas& canvas, const Cargo& cargo,
                     core::Point cell) const;
    void draw_line(core::Map& map, core::Point cell);
    void change(core::Map& map, const Cells& cells);
    void take_piece(const core::Map& map, core::Point cell);
    /// Nothing is a layer too: then it is about encounters. The layer becomes visible.
    void choose_layer(std::optional<Layer> layer);
    /// The author has clicked it here, so the view stays where it is.
    void choose(const Path& place);
    Path object_at(const core::Map& map, const MapCanvas& canvas, ImVec2 point) const;

    /// What somebody has chosen in the trees or in another window becomes visible here too.
    void follow_choice(const core::Map& map);
    /// Cells are "map 3,4", creatures and things are "figure Wolf".
    void help_robot(const core::Map& map, const MapCanvas& canvas);

    /// Tools work with one layer of tiles, or with the cells of an encounter.
    bool works_with_encounters() const { return !layer_; }
    Piece piece() const;
    /// A tile or an encounter for the brush has been chosen, and it is still there.
    bool has_paint(const core::Map& map) const;
    /// Tools that change all cells that the mouse goes over.
    bool is_brush() const;
    /// The encounter with other colours, 0 if nobody is interested in one.
    int chosen_encounter() const;
    /// Whether the object is on this map.
    bool is_here(const Path& place) const;

    Desk& desk_;
    Path place_;

    Tool tool_ = Tool::Select;
    std::optional<Layer> layer_ = Layer::Bottom;
    int width_ = 1;  // of the brush, in cells
    int tile_ = 0;
    int encounter_ = 0;
    std::map<int, bool> flips_;  // tiles that the author has turned
    Stamp stamp_;

    MapLook look_;
    bool marks_tile_ = false;
    bool shows_tile_ = false;  // the chosen one must be visible among the others
    std::string filter_;
    int tile_set_ = 0;

    // The view, in points of the screen.
    float zoom_ = 1;
    ImVec2 view_corner_{};
    ImVec2 view_{};
    ImVec2 map_corner_{};
    std::optional<ImVec2> goal_;         // how far it has to be scrolled in the next frame
    std::optional<core::Point> target_;  // a cell that has to be visible
    static constexpr int first_frames = 3;
    int fresh_ = first_frames;
    Path followed_;

    // Under the mouse.
    std::optional<core::Point> pointed_;
    std::optional<core::Point> last_cell_;  // of a line that is being drawn
    std::optional<core::Point> corner_;     // of a part that is being copied
    std::optional<Owners> owners_;          // before the line has begun
    Path carried_;                          // empty if nobody
    ImVec2 grip_{};                         // from the mouse to the feet of the carried one
    std::optional<core::Point> menu_cell_;  // where the menu was opened
    bool opens_menu_ = false;
};

}  // namespace ors::creator
