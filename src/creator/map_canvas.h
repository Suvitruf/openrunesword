// A map of a tome as the game shows it, and over it what only the author sees.
#pragma once

#include <imgui.h>

#include <array>
#include <map>
#include <optional>
#include <vector>

#include "core/model/model.h"
#include "creator/brush.h"
#include "creator/gallery.h"
#include "creator/objects.h"

namespace ors::creator {

/// Lines and letters over the map.
struct MapColour {
    static constexpr ImU32 plain = IM_COL32(255, 255, 255, 255);
    static constexpr ImU32 chosen = IM_COL32(255, 225, 60, 255);
    static constexpr ImU32 good = IM_COL32(90, 240, 90, 255);
    static constexpr ImU32 bad = IM_COL32(240, 70, 60, 255);
};

/// What the author wants to see.
struct MapLook {
    std::array<bool, all_layers.size()> layers{true, true, true};
    bool encounters = true;  // their cells
    bool inhabitants = true;
    bool entries = true;
    bool walls = false;  // sides of cells that nobody can go through
    bool fog = false;    // cells that the player does not know yet
    int start = 0;       // the entry point where the tome begins
};

class MapCanvas {
public:
    /// Draws into the window that is open now. The map begins at this corner of the screen.
    MapCanvas(Gallery& gallery, const core::Map& map, ImVec2 corner, float zoom);

    /// How much room the whole map needs.
    static ImVec2 size_of(const core::Map& map, float zoom);

    /// May be outside of the map.
    core::Point cell_at(ImVec2 point) const;
    /// The middle of the floor.
    ImVec2 middle_of(core::Point cell) const;

    void draw(const MapLook& look, int chosen_encounter);

    /// A creature or a thing that has been drawn.
    struct Figure {
        std::array<Step, 2> way;  // from the map to it
        ImVec2 from;
        ImVec2 to;
    };
    /// The one in front, null if there is nobody.
    const Figure* figure_at(ImVec2 point) const;
    const Figure* find(const Step& encounter, const Step& inhabitant) const;

    // Over the picture.
    void draw_piece(core::Point cell, Piece piece, float strength) const;
    void outline(core::Point cell, ImU32 colour, float thickness) const;
    void fill(core::Point cell, ImU32 colour) const;
    /// A line along one side of a cell, sides are numbered as in core::Tile.
    void draw_side(core::Point cell, int side, ImU32 colour, float thickness) const;
    void draw_label(ImVec2 middle, const char* text, ImU32 colour) const;
    /// The same figure a little farther, while the mouse carries it.
    void draw_shadow(const Step& encounter, const Step& inhabitant, ImVec2 way) const;

    /// The place on the cell that is the nearest one to the point: several creatures or things can
    /// be on one cell.
    int spot_at(Kind kind, core::Point cell, ImVec2 point) const;

private:
    struct Standing {
        Figure figure;
        const engine::Texture* picture = nullptr;
        ImVec2 corner;  // of the picture, from the corner of the floor and without zoom
        bool is_faint = false;
    };

    void gather_figures(const MapLook& look);
    void draw_cell(core::Point cell, const MapLook& look, int chosen_encounter);
    void draw_entries(int start) const;
    void draw_walls() const;
    void draw_borders(const MapLook& look, int chosen_encounter) const;
    /// The left top corner of the rectangle around the floor.
    ImVec2 floor_of(core::Point cell) const;
    /// Calls look(cell) for every cell that can be seen, those behind come first.
    template <class Look>
    void for_visible(Look&& look) const;

    const core::Map& map_;
    Gallery& gallery_;
    ImDrawList& list_;
    TileSheet sheet_;
    ImVec2 zero_;  // of the floor of the first cell
    float zoom_;
    std::vector<int> pictures_;  // of tiles, by their numbers
    std::multimap<core::Point, Standing> standing_;
    std::vector<Figure> figures_;
};

/// The whole map without its inhabitants, as large as there is room. Nothing if it is empty.
void draw_small_map(Gallery& gallery, const core::Map& map, ImVec2 room);

/// A colour for an encounter, neighbours have other ones. It is never that of the chosen one.
ImU32 colour_of_encounter(int index, float strength);

}  // namespace ors::creator
