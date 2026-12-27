#include "app/windows/saves_window.h"

#include <cstddef>
#include <utility>

#include "app/date.h"
#include "app/windows/tome_menu.h"
#include "core/text.h"

namespace ors::app {

using engine::Align;
using tome_menu::at;

SavesWindow::SavesWindow(const core::PlayerFiles& files, const std::vector<core::SavedGame>& games,
                         core::SavedGame current, std::string picture)
    : files_(files),
      games_(games),
      current_(std::move(current)),
      current_picture_(std::move(picture)) {
    list_.choose_nothing();
}

const core::SavedGame* SavesWindow::chosen() const {
    const auto row = static_cast<std::size_t>(list_.chosen());
    return row < games_.size() ? &games_[row] : nullptr;
}

// 2004:Dt_Main.frm:5652
void SavesWindow::frame(Ui& ui) {
    if (is_busy()) {
        ui.set_active(false);
    }
    const std::string title =
        current_ ? ui.texts.phrase("saves.save_title", {{"tome", ui.texts.name(current_->tome)}})
                 : ui.texts.phrase("saves.load_title");
    tome_menu::draw(ui, title, ui.texts.phrase(current_ ? "saves.current_list" : "saves.list"));
    draw_list(ui);
    draw_paper(ui);
    draw_buttons(ui);
}

void SavesWindow::draw_list(Ui& ui) {
    opened_ = false;
    list_.frame(ui, tome_menu::rows(22), static_cast<int>(games_.size()),
                [&](int row, const SDL_FRect& area, bool is_chosen) {
                    ui.text(is_chosen ? styles::text_gold : styles::text,
                            games_[static_cast<std::size_t>(row)].name, area, Align::Centre);
                    opened_ = opened_ || ui.double_clicks(area);
                });
}

/// The chosen game, or the one that is played now.
void SavesWindow::draw_paper(Ui& ui) {
    const core::SavedGame* const shown = chosen() != nullptr ? chosen()
                                         : current_          ? &*current_
                                                             : nullptr;
    if (shown == nullptr) {
        return;
    }
    if (shown_ != shown->number) {
        shown_ = shown->number;
        name_.suggest(shown->name);
        const auto picture = engine::read_picture(
            shown == chosen() ? core::picture_of(files_, *shown) : current_picture_,
            engine::Background::Keep);
        picture_ = engine::Texture(ui.canvas().renderer(), picture.value_or(engine::Picture{}));
        SDL_SetTextureScaleMode(picture_.get(), SDL_SCALEMODE_LINEAR);
    }
    tome_menu::draw_paper_title(ui, ui.texts.name(shown->tome));
    ui.canvas().draw(picture_, {0, 0, picture_.width(), picture_.height()}, at(327, 83, 220, 165));
    ui.text(styles::text_black, date_text(ui.texts, shown->time), at(324, 260, 230, 18),
            Align::Centre);
}

// 2004:Dt_Main.frm:6045
void SavesWindow::draw_buttons(Ui& ui) {
    const core::SavedGame* const game = chosen();
    const bool enter = ui.key(SDLK_RETURN) || ui.key(SDLK_KP_ENTER);
    if (game != nullptr && tome_menu::button(ui, 112, 331, "button.delete")) {
        ask({.kind = Request::Kind::Delete, .game = *game});
    }
    if (tome_menu::button(ui, current_ ? 284.0F : 380.0F, 364, "button.cancel") ||
        ui.key(SDLK_ESCAPE)) {
        close();
    }
    if (!current_) {
        if ((tome_menu::button(ui, 476, 364, "button.play") || enter || opened_) &&
            game != nullptr) {
            ask({.kind = Request::Kind::Load, .game = *game});
        }
        return;
    }

    const SDL_FRect field = at(16, 352, 263, 28);
    ui.picture("DialogAcceptText", field.x, field.y);
    name_.frame(ui, field);
    const bool is_blank = core::trim(name_.text()).empty();
    const std::string name = is_blank ? current_->name : name_.text();
    if (game != nullptr && tome_menu::button(ui, 380, 364, "button.replace")) {
        ask({.kind = Request::Kind::Replace, .game = *game, .name = name});
    }
    if (tome_menu::button(ui, 476, 364, "button.save") || enter) {
        ask({.kind = Request::Kind::Save, .name = name});
    }
}

}  // namespace ors::app
