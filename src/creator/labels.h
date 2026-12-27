// How objects of a tome look in the trees and in the titles of windows.
#pragma once

#include <imgui.h>

#include <cstddef>
#include <string>
#include <string_view>
#include <vector>

#include "creator/gui.h"
#include "creator/objects.h"

namespace ors::creator {

/// The end of the keys of phrases about this kind: "new.entry_point".
std::string_view key_of(Kind kind);

/// "On-Death Drop the key", "Gate (12,7)": what the author has written, in one line.
/// Am_mdi.Frm:3382
std::string label_of(const Object& object);
/// The same with fewer letters, for a tab or a row of names. Nothing is empty.
std::string short_label_of(const Gui& gui, const Object& object);
/// Which of the parts comes first in the trees, and so on: as they are in the tome, or by name.
/// These are places in the list. Some tomes have several parts with the same number.
std::vector<std::size_t> order_of(const Object& owner, Kind kind, bool by_name);

enum class Icon {
    Folder,
    Tome,
    Area,
    Map,
    TileSet,
    Tile,
    EntryPoint,
    Theme,
    Encounter,
    Creature,
    Item,
    Trigger,
    Conversation,
    Page,
};
Icon icon_of(Kind kind);

/// A small picture, as high as a letter.
void draw_icon(ImDrawList& list, Icon icon, ImVec2 corner, float size);

/// A line of a tree with a picture. True if it is open, then it needs ImGui::TreePop().
bool tree_line(const char* id, Icon icon, const std::string& label, ImGuiTreeNodeFlags flags);

}  // namespace ors::creator
