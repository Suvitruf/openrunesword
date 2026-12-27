#include "app/windows/dialog_window.h"

#include <algorithm>
#include <string>
#include <utility>

#include "app/windows/dialog_parts.h"
#include "app/windows/dice.h"
#include "core/game/gear.h"

namespace ors::app {
namespace {

constexpr float text_left = 88;
constexpr float text_top = 34;
constexpr float text_width = 354;
constexpr float field_width = 263;
constexpr float field_height = 28;

std::string_view title_of(core::Dialog::Kind kind) {
    switch (kind) {
        case core::Dialog::Kind::Message: return "dialog.game_master";
        case core::Dialog::Kind::Replies: return "dialog.choose_reply";
        case core::Dialog::Kind::Text: return "dialog.enter_reply";
        case core::Dialog::Kind::Dice: return "dialog.roll_dice";
    }
    return "dialog.game_master";
}

}  // namespace

DialogWindow::DialogWindow(core::Dialog dialog)
    : dialog_(std::move(dialog)), random_(dialog_.text.text.size()) {
    if (dialog_.kind == core::Dialog::Kind::Dice) {
        rolls_left_ = 5;
    }
}

// 2004:Dt_Main.frm:10418
void DialogWindow::frame(Ui& ui) {
    if (dialog_.item) {
        draw_item(ui);
        return;
    }
    using Kind = core::Dialog::Kind;
    const std::string text = ui.texts.show(dialog_.text);
    const float text_height = ui.text_height(styles::text, text, text_width);

    float height = text_height + 70;
    if (dialog_.kind == Kind::Replies) {
        height = 42 + 16 + text_height;
        for (const core::Message& reply : dialog_.replies) {
            height += ui.text_height(styles::text, ui.texts.show(reply), text_width) + 4;
        }
        height += 16;
    } else if (dialog_.kind == Kind::Text) {
        height = text_height + 40 + field_height + 40;
    } else if (dialog_.kind == Kind::Dice) {
        height = text_height + 90;
    }
    const DialogFrame frame =
        draw_dialog(ui, std::max(height, 146.0F), ui.texts.phrase(title_of(dialog_.kind)));
    draw_face(ui, dialog_.speaker.get(), frame.x + 10, frame.y + 33);
    ui.text(styles::text, text,
            {frame.x + text_left, frame.y + text_top, text_width, frame.height - text_top});

    switch (dialog_.kind) {
        case Kind::Message: break;
        case Kind::Replies:
            // There is no button: one of the replies has to be chosen.
            draw_replies(ui, frame.x + text_left, frame.y + 42 + 16 + text_height);
            return;
        case Kind::Text: {
            const SDL_FRect area{frame.x + 90, frame.y + text_height + 40, field_width,
                                 field_height};
            ui.picture("DialogAcceptText", area.x, area.y);
            field_.frame(ui, area);
            break;
        }
        case Kind::Dice:
            draw_dice(ui, frame.x + 106, frame.y + frame.height - 52);
            if (rolls_left_ > 0) {
                return;
            }
            break;
    }
    if (const auto button = dialog_buttons(ui, frame, dialog_.buttons)) {
        answer_.button = *button;
        answer_.text = field_.text();
        close();
    }
}

// 2004:Dt_Main.frm:10486
void DialogWindow::draw_item(Ui& ui) {
    constexpr float left = 56;
    constexpr float top = 50;
    constexpr float width = 380;
    constexpr float below = 40;  // room for the buttons
    const core::Item& item = *dialog_.item;
    std::string text = ui.texts.show(dialog_.text);
    for (const core::Message& note : dialog_.notes) {
        text += '\n' + ui.texts.show(note);
    }
    const float height = top + ui.text_height(styles::text, text, width) + below;
    const DialogFrame frame = draw_dialog(ui, std::max(height, 146.0F), ui.texts.item(item));
    ui.canvas().draw(ui.pictures.item(item.picture).on_map, frame.x + 20, frame.y + 34);
    const l10n::Parameter bulk{"bulk", item.bulk()};
    const l10n::Parameter weight{"weight", item.weight()};
    std::string measures = ui.texts.phrase("item.size", {bulk, weight});
    if (dialog_.size_matters) {  // modDialog.bas:898
        const std::string size = ui.texts.phrase(core::size_phrase(item.size()));
        measures = ui.texts.phrase("item.measures", {bulk, weight, {"size", size}});
    }
    ui.text(styles::text_gold, measures, {frame.x + left, frame.y + 34, width, 14});
    ui.text(styles::text, text, {frame.x + left, frame.y + top, width, frame.height - top});
    if (const auto button = dialog_buttons(ui, frame, dialog_.buttons)) {
        answer_.button = *button;
        close();
    }
}

// 2004:Dt_Main.frm:10360
void DialogWindow::draw_replies(Ui& ui, float x, float y) {
    const int count = static_cast<int>(dialog_.replies.size());
    for (const Key& key : ui.input().keys) {
        if (key.code == SDLK_UP || key.code == SDLK_DOWN) {
            chosen_ = std::clamp(chosen_ + (key.code == SDLK_UP ? -1 : 1), 0, count - 1);
        } else if (key.repeat) {
            continue;
        } else if (key.code == SDLK_RETURN || key.code == SDLK_KP_ENTER) {
            answer_.reply = chosen_;
            close();
        } else if (key.code >= SDLK_1 && key.code <= SDLK_9 &&
                   static_cast<int>(key.code - SDLK_1) < count) {
            answer_.reply = static_cast<int>(key.code - SDLK_1);
            close();
        }
    }
    for (int i = 0; i < count; ++i) {
        const std::string reply = ui.texts.show(dialog_.replies[static_cast<std::size_t>(i)]);
        const SDL_FRect area{x, y, text_width, ui.text_height(styles::text, reply, text_width)};
        // The mouse chooses only when it moves, otherwise the keys could not.
        if (ui.points_at(area) && ui.mouse_moved()) {
            chosen_ = i;
        }
        ui.text(i == chosen_ ? styles::text_gold : styles::text_grey, reply, area);
        if (ui.clicks(area, "reply " + std::to_string(i))) {
            ui.sounds.click();
            answer_.reply = i;
            close();
        }
        y += area.h + 4;
    }
}

// 2004:Dt_Main.frm:5089
void DialogWindow::draw_dice(Ui& ui, float x, float y) {
    pause_ -= ui.seconds();
    if (rolls_left_ > 0 && pause_ <= 0) {
        if (rolling_.empty()) {
            ui.sounds.play(dialog_.dice.size() > 1 ? "manydice" : "diceroll");
        }
        rolling_.assign(dialog_.dice.size(), 0);
        for (int& side : rolling_) {
            side = -SDL_rand_r(&random_, 4);
        }
        if (--rolls_left_ == 0) {
            rolling_ = dialog_.dice;
        }
        pause_ = 0.08;
    }
    for (std::size_t i = 0; i < rolling_.size(); ++i) {
        draw_die(ui, dialog_.die_sides, rolling_[i], x + 46 * static_cast<float>(i), y);
    }
}

}  // namespace ors::app
