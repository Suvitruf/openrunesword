// Rows with a scroll bar. One of them is chosen with the mouse, the wheel or the keys.
#pragma once

#include <functional>

#include "app/ui/ui.h"

namespace ors::app {

/// Draws a scroll bar 18 points wide and moves `first`, the number of the first visible row.
void scroll_bar(Ui& ui, const SDL_FRect& bar, int count, int visible, int& first);
/// The cross of a gamepad goes along the rows, and at the end the list goes on.
void let_cross_scroll(Ui& ui, const SDL_FRect& rows, int count, int visible, int first);

class ListBox {
public:
    struct Layout {
        SDL_FRect rows;  // the place for all visible rows
        float row_height;
        SDL_FRect bar{};        // none if all rows are always visible
        bool has_keys = true;   // another list may have them
        bool can_slide = true;  // after a finger, unless the finger holds something else
        int visible() const { return static_cast<int>(rows.h / row_height); }
    };
    /// Gets the number of the row, its place and whether it is chosen.
    using DrawRow = std::function<void(int row, const SDL_FRect& area, bool chosen)>;

    void frame(Ui& ui, const Layout& layout, int count, const DrawRow& draw_row);

    /// -1 if nothing is chosen, for example when the list is empty.
    int chosen() const { return chosen_; }
    /// The row comes into view.
    void choose(int row) { chosen_ = row; }
    /// The player does not have to choose anything.
    void choose_nothing() {
        chosen_ = -1;
        optional_ = true;
    }

private:
    int first_ = 0;
    int chosen_ = 0;
    int shown_ = 0;  // what was chosen in the last frame
    bool optional_ = false;
};

}  // namespace ors::app
