// The large window of the menu: a list on the left and a sheet of paper on the right.
// 2004:Dt_Main.frm:5728
#pragma once

#include <string>
#include <string_view>

#include "app/screen.h"
#include "app/ui/list_box.h"
#include "app/ui/ui.h"
#include "core/model/model.h"
#include "core/world.h"

namespace ors::app::tome_menu {

inline constexpr float width = 577;
inline constexpr float height = 395;
inline constexpr float left = static_cast<int>((screen_width - width) / 2);
inline constexpr float top = static_cast<int>((screen_height - height) / 2);

/// A place in the window.
constexpr SDL_FRect at(float x, float y, float w, float h) { return {left + x, top + y, w, h}; }

/// The empty window with a heading and a title of the list. Texts are shown as they are.
void draw(Ui& ui, std::string_view heading, std::string_view list_title);
void draw_paper_title(Ui& ui, std::string_view title);

bool button(Ui& ui, float x, float y, std::string_view phrase);
/// The check box of the skin. True if the player clicks on it or on the text beside.
bool check_box(Ui& ui, const SDL_FRect& area, std::string_view name, bool checked);

/// Under the list. Goes to the next world.
bool world_button(Ui& ui);
/// Eternia is in the release of 2004 and in 2.6.x, so the name tells the release.
std::string world_title(const Ui& ui, const core::World& world);

/// The list with a scroll bar.
constexpr ListBox::Layout rows(float row_height) {
    return {.rows = at(24, 68, 245, 264), .row_height = row_height, .bar = at(276, 62, 18, 267)};
}

/// Strength and the like on the paper.
void draw_characteristics(Ui& ui, const core::Creature& creature);

}  // namespace ors::app::tome_menu
