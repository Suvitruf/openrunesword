// What the author can do with a line of the trees.
#pragma once

#include <optional>

#include "creator/desk.h"

namespace ors::creator {

/// A cell of the map where something new has to stand. The trees do not know any.
using WantedCell = std::optional<core::Point>;

/// Lines of a menu: properties, new objects, cut, copy, paste, delete, move. The menu Edit has them
/// for the chosen line, and every line has them under the right mouse button. Am_mdi.Frm:2368
void draw_commands(Desk& desk, const Line& line, const WantedCell& cell = {});
/// Only the one that puts the last copy there.
void draw_paste(Desk& desk, const Line& line, const WantedCell& cell);
/// Only the one that looks for something in the library.
void draw_insert(Desk& desk, const Line& line, const WantedCell& cell);

/// Alt+Enter, Ctrl+X, Ctrl+C, Ctrl+V and Delete work with the chosen line while the window that is
/// drawn now has the focus.
void take_keys(Desk& desk, const WantedCell& cell = {});

/// A new part for the owner, and its window opens. Am_mdi.Frm:1684
void add_part(Desk& desk, const Path& owner, Kind kind, const WantedCell& cell = {});

}  // namespace ors::creator
