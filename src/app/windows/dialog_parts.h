// What small windows have in common: the frame, a face, a row of buttons.
#pragma once

#include <optional>
#include <string_view>
#include <vector>

#include "app/ui/list_box.h"
#include "app/ui/ui.h"
#include "core/game/host.h"

namespace ors::app {

constexpr float dialog_width = 452;

struct DialogFrame {
    float x = 0;
    float y = 0;
    float height = 0;
};

/// Draws an empty window in the middle of the map. The title is shown as it is.
DialogFrame draw_dialog(Ui& ui, float height, std::string_view title);

/// A portrait in a frame. Null is the Game Master.
void draw_face(Ui& ui, const core::Creature* creature, float x, float y);

/// The picture of a thing takes whole cells, a missing one a single cell.
SDL_FPoint item_size(Ui& ui, const core::Item& item);
/// With the number of things in a pile or in a container.
void draw_item(Ui& ui, const core::Item& item, SDL_FPoint corner);

/// The key of the phrase on a button.
std::string_view button_phrase(core::Button button);

/// The buttons below, from left to right. Enter presses the first one, Esc the one that
/// changes nothing: Cancel, No or Done.
std::optional<core::Button> dialog_buttons(Ui& ui, const DialogFrame& frame,
                                           const std::vector<core::Button>& buttons);

/// The line below a scene that waits for the player. True if there was a click or a key.
bool wants_to_continue(Ui& ui);

/// The dark field with rows in a window that is 348 points high.
constexpr float list_dialog_height = 348;
ListBox::Layout draw_list_field(Ui& ui, const DialogFrame& frame, float row_height);

}  // namespace ors::app
