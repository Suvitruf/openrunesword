#include "app/windows/dialog_parts.h"

#include <algorithm>
#include <cmath>
#include <string>

#include "app/map/map_view.h"
#include "app/screen.h"

namespace ors::app {

// 2004:Dt_Main.frm:10418
DialogFrame draw_dialog(Ui& ui, float height, std::string_view title) {
    constexpr float lower_edge = 6;
    constexpr float picture_height = 498;
    height = std::ceil(std::min(height, picture_height));
    const float x = (screen_width - dialog_width) / 2;
    const float y = std::max(std::floor((MapView::area.h - height) / 2), 0.0F);
    ui.picture("DialogShow", {0, 0, dialog_width, height - lower_edge}, x, y);
    ui.picture("DialogShow", {0, picture_height - lower_edge, dialog_width, lower_edge}, x,
               y + height - lower_edge);
    ui.text(styles::title, title, {x, y + 12, dialog_width, 14}, engine::Align::Centre);
    ui.focus({x, y, dialog_width, height});
    return {x, y, height};
}

void draw_face(Ui& ui, const core::Creature* creature, float x, float y) {
    ui.picture("Misc", {0, 36, 74, 84}, x, y);
    if (creature != nullptr) {
        ui.canvas().draw(ui.pictures
                             .creature(creature->picture(), creature->portrait(),
                                       creature->face_left, creature->face_top)
                             .portrait,
                         x + 4, y + 4);
    } else {
        constexpr float game_master = 198;
        ui.picture("DialogFace", {game_master, 0, 66, 76}, x + 4, y + 4);
    }
}

SDL_FPoint item_size(Ui& ui, const core::Item& item) {
    constexpr float cell = 32;
    const engine::Texture& picture = ui.pictures.item(item.picture).plain;
    return {std::max(picture.width(), cell), std::max(picture.height(), cell)};
}

void draw_item(Ui& ui, const core::Item& item, SDL_FPoint corner) {
    const SDL_FPoint size = item_size(ui, item);
    ui.canvas().draw(ui.pictures.item(item.picture).plain, corner.x, corner.y);
    if (item.capacity > 0) {
        ui.text(styles::small, "(" + std::to_string(item.items.size()) + ")",
                {corner.x, corner.y, size.x, 10}, engine::Align::Right);
    }
    if (item.count > 1) {
        ui.text(styles::small, std::to_string(item.count),
                {corner.x, corner.y + size.y - 10, size.x, 10}, engine::Align::Centre);
    }
}

std::string_view button_phrase(core::Button button) {
    switch (button) {
        case core::Button::Done: return "button.done";
        case core::Button::Ok: return "button.ok";
        case core::Button::Cancel: return "button.cancel";
        case core::Button::Yes: return "button.yes";
        case core::Button::No: return "button.no";
        case core::Button::Roll: return "button.roll";
        case core::Button::Talk: return "button.talk";
        case core::Button::Flee: return "button.flee";
        case core::Button::Fight: return "button.fight";
        case core::Button::Ignore: return "button.ignore";
        case core::Button::Use: return "button.use";
        case core::Button::Split: return "button.split";
        case core::Button::Bash: return "button.bash";
        case core::Button::Pick: return "button.pick";
        case core::Button::Search: return "button.search";
    }
    return "button.done";
}

std::optional<core::Button> dialog_buttons(Ui& ui, const DialogFrame& frame,
                                           const std::vector<core::Button>& buttons) {
    // Esc refuses. If there is nothing to refuse, it closes the window.
    const core::Button refusal = [&] {
        for (const core::Button button : {core::Button::Cancel, core::Button::No}) {
            if (std::find(buttons.begin(), buttons.end(), button) != buttons.end()) {
                return button;
            }
        }
        return core::Button::Done;
    }();
    std::optional<core::Button> pressed;
    for (std::size_t i = 0; i < buttons.size(); ++i) {
        const auto from_right = static_cast<float>(buttons.size() - i);
        const core::Button button = buttons[i];
        const bool by_key = (i == 0 && (ui.key(SDLK_RETURN) || ui.key(SDLK_KP_ENTER))) ||
                            (button == refusal && ui.key(SDLK_ESCAPE));
        if (ui.button(frame.x + dialog_width - 6 - 96 * from_right, frame.y + frame.height - 30,
                      button_phrase(button)) ||
            by_key) {
            pressed = button;
        }
    }
    return pressed;
}

bool wants_to_continue(Ui& ui) {
    constexpr float left = MapView::area.x;
    ui.canvas().fill({left, screen_height - 16, MapView::area.w, 16}, {0, 0, 0, 255});
    ui.phrase(styles::small, "scene.continue", {0, screen_height - 14, screen_width, 14},
              engine::Align::Centre);

    const SDL_FRect anywhere = ui.canvas().area();
    const auto& keys = ui.input().keys;
    return ui.clicks(anywhere) ||
           std::any_of(keys.begin(), keys.end(), [](const Key& key) { return !key.repeat; });
}

ListBox::Layout draw_list_field(Ui& ui, const DialogFrame& frame, float row_height) {
    const float x = frame.x + 90;
    const float y = frame.y + 34;
    ui.picture("DialogListBox", x, y);
    return {.rows = {x + 8, y + 8, 320, 264},
            .row_height = row_height,
            .bar = {x + 331, y + 2, 18, 269}};
}

}  // namespace ors::app
