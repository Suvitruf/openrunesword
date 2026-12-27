// The windows in the middle: every open object has one.
#pragma once

#include <imgui.h>

#include <memory>
#include <string>
#include <vector>

#include "core/model/model.h"
#include "creator/desk.h"
#include "creator/fields.h"
#include "creator/map_window.h"
#include "creator/objects.h"
#include "creator/script_page.h"

namespace ors::creator {

class Sheets {
public:
    explicit Sheets(Desk& desk) : desk_(desk) {}

    /// Draws all windows. New ones become tabs of this part of the main window.
    void frame(ImGuiID middle);

    /// The menu with all open windows.
    void draw_menu();

    void close_all() { sheets_.clear(); }
    std::size_t count() const { return sheets_.size(); }

private:
    struct Sheet {
        Path place;
        std::unique_ptr<MapWindow> drawing{};  // null if these are the properties of the object
        std::unique_ptr<ScriptPage> script{};  // of a trigger
        int line = -1;                         // of the script, where its cursor has to come
        bool is_open = true;
        bool comes_forward = true;
    };

    Sheet& open(const Path& place, bool as_drawing);
    std::string title_of(const Sheet& sheet, const Object& object) const;
    void draw(Sheet& sheet, const Object& object, ImGuiID middle);
    /// "Area1 / Trapper Jungle / Boorish Boars": the owners, each of them can be opened.
    void draw_owners(const Path& place) const;

    Desk& desk_;
    std::vector<Sheet> sheets_;
};

// What is in the window of an object. The fields and their rules are those of the sheets of the
// original, each file names its form.

void draw_sheet(const Fields& fields, core::Tome& tome);
void draw_sheet(const Fields& fields, core::Area& area);
void draw_sheet(const Fields& fields, core::Map& map);
void draw_sheet(const Fields& fields, core::TileSet& tile_set);
void draw_sheet(const Fields& fields, core::Tile& tile);
void draw_sheet(const Fields& fields, core::EntryPoint& entry);
void draw_sheet(const Fields& fields, core::Theme& theme);
void draw_sheet(const Fields& fields, core::Encounter& encounter);
void draw_sheet(const Fields& fields, core::Creature& creature);
void draw_sheet(const Fields& fields, core::Item& item);
void draw_sheet(const Fields& fields, core::Trigger& trigger, ScriptPage& script);
void draw_sheet(const Fields& fields, core::Conversation& conversation);
void draw_sheet(const Fields& fields, core::Topic& topic);
void draw_sheet(const Fields& fields, core::Factoid& factoid);
void draw_sheet(const Fields& fields, core::Journal& journal);

/// A tab with the parts of this kind that the object has: a list, a button for a new one and the
/// same menu as in the trees. There is no tab if the object cannot have them.
void draw_parts_page(const Fields& fields, Kind kind);

/// The size of the party and its level, for which generators make enemies and treasures. Maps and
/// themes keep them in the same way. 2004:Map.cls:182
void draw_challenge(const Fields& fields, int& style);

}  // namespace ors::creator
