#include "app/border.h"

#include <algorithm>

#include "app/screen.h"

namespace ors::app {

void draw_border_row(Ui& ui, float y) {
    constexpr float piece = 90;
    for (float x = 0; x < screen_width; x += piece) {
        ui.picture("Misc", {38, 180, std::min(screen_width - x, piece), 16}, x, y);
    }
}

void draw_border(Ui& ui) {
    constexpr float corner = 32;
    for (const float x : {0.0F, screen_width - corner}) {
        constexpr float piece = 90;
        for (float y = 16; y < screen_height; y += piece) {
            ui.picture("Misc", {139, 89, corner, std::min(screen_height - y, piece)}, x, y);
        }
    }
    for (const float y : {0.0F, screen_height - 16.0F}) {
        draw_border_row(ui, y);
        ui.picture("Misc", {139, 180, corner, 16}, 0, y);
        ui.picture("Misc", {139, 180, corner, 16}, screen_width - corner, y);
    }
}

}  // namespace ors::app
