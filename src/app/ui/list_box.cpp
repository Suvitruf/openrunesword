#include "app/ui/list_box.h"

#include <algorithm>
#include <cmath>
#include <string>

namespace ors::app {

// 2004:Dt_Main.frm:6452
void scroll_bar(Ui& ui, const SDL_FRect& bar, int count, int visible, int& first) {
    constexpr float size = 18;
    const int last = std::max(count - visible, 0);
    first = std::clamp(first, 0, last);

    const float way = bar.h - 3 * size;
    const auto thumb_place = [&] {
        const float part = last > 0 ? static_cast<float>(first) / static_cast<float>(last) : 0;
        return std::floor(way * part);
    };
    const SDL_FRect up{bar.x, bar.y, size, size};
    const SDL_FRect down{bar.x, bar.y + bar.h - size, size, size};
    const SDL_FRect track{bar.x, bar.y + size, size, bar.h - 2 * size};
    const float thumb = track.y + thumb_place();

    if (ui.clicks(up) && first > 0) {
        ui.sounds.click();
        --first;
    } else if (ui.clicks(down) && first < last) {
        ui.sounds.click();
        ++first;
    } else if (ui.holds(track) && last > 0) {
        // The thumb goes after the mouse, in the original the list jumped by a page.
        const float part = (ui.input().mouse.y - track.y - size / 2) / way;
        first = std::clamp(static_cast<int>(std::lround(part * static_cast<float>(last))), 0, last);
    }

    ui.picture("Misc", {ui.holds(up) ? 90.0F : 72.0F, 18, size, size}, up.x, up.y);
    ui.picture("Misc", {ui.holds(down) ? 54.0F : 36.0F, 18, size, size}, down.x, down.y);
    ui.picture("Misc", {0, 18, size, size}, bar.x,
               ui.holds(track) ? track.y + thumb_place() : thumb);
}

void let_cross_scroll(Ui& ui, const SDL_FRect& rows, int count, int visible, int first) {
    if (first > 0) {
        ui.add_target({.area = rows, .lines = 1});
    }
    if (first + visible < count) {
        ui.add_target({.area = rows, .lines = -1});
    }
}

void ListBox::frame(Ui& ui, const Layout& layout, int count, const DrawRow& draw_row) {
    const int visible = layout.visible();
    for (const Key& key : ui.input().keys) {
        switch (layout.has_keys ? key.code : SDLK_UNKNOWN) {
            case SDLK_UP: --chosen_; break;
            case SDLK_DOWN: ++chosen_; break;
            case SDLK_PAGEUP: chosen_ -= visible; break;
            case SDLK_PAGEDOWN: chosen_ += visible; break;
            case SDLK_HOME: chosen_ = 0; break;
            case SDLK_END: chosen_ = count - 1; break;
            default: break;
        }
    }
    chosen_ = std::clamp(chosen_, count == 0 || optional_ ? -1 : 0, count - 1);
    if (chosen_ != shown_ && chosen_ >= 0) {
        first_ = std::clamp(first_, chosen_ - visible + 1, chosen_);
    }
    first_ -= layout.can_slide ? ui.scrolled_lines(layout.rows, layout.row_height)
                               : ui.wheel(layout.rows);
    if (layout.bar.w > 0) {
        first_ -= ui.wheel(layout.bar);
        scroll_bar(ui, layout.bar, count, visible, first_);
    }
    let_cross_scroll(ui, layout.rows, count, visible, first_);

    for (int i = 0; i < visible && first_ + i < count; ++i) {
        const SDL_FRect area{layout.rows.x,
                             layout.rows.y + static_cast<float>(i) * layout.row_height,
                             layout.rows.w, layout.row_height};
        if (ui.clicks(area, "row " + std::to_string(first_ + i))) {
            ui.sounds.click();
            chosen_ = first_ + i;
        }
        draw_row(first_ + i, area, first_ + i == chosen_);
    }
    shown_ = chosen_;
}

}  // namespace ors::app
