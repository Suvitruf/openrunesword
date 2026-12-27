#include "app/windows/tomes_window.h"

#include <algorithm>
#include <cstddef>
#include <utility>

#include "app/windows/tome_menu.h"
#include "core/game/character.h"

namespace ors::app {

using engine::Align;
using tome_menu::at;

// 2004:Dt_Main.frm:5728
void TomesWindow::frame(Ui& ui) {
    if (is_busy()) {
        ui.set_active(false);
    }
    tome_menu::draw(ui, ui.texts.phrase("tomes.title"),
                    shelf_.world != nullptr ? tome_menu::world_title(ui, *shelf_.world)
                                            : ui.texts.phrase("tomes.list"));
    list_.frame(ui, tome_menu::rows(22), first_tome() + static_cast<int>(shelf_.tomes.size()),
                [&](int row, const SDL_FRect& area, bool chosen) {
                    const int tome = row - first_tome();
                    ui.text(chosen ? styles::text_gold : styles::text,
                            tome < 0 ? ui.texts.phrase("wizard.title")
                                     : title_of(ui, shelf_.tomes[static_cast<std::size_t>(tome)]),
                            area, Align::Centre);
                });

    const int row = list_.chosen();
    if (row != reset_row_) {
        reset_row_ = -1;
    }
    if (row >= first_tome()) {
        draw_tome(ui, static_cast<std::size_t>(row - first_tome()));
    } else if (row >= 0) {
        wizard_.frame(ui);
    } else {
        ui.phrase(styles::text_black, "tomes.none", {}, at(328, 84, 215, 227));
    }
    if (shelf_.world != nullptr && tome_menu::world_button(ui)) {
        ask({.kind = Request::Kind::NextWorld});
    }
    if (shelf_.has_files && tome_menu::button(ui, 206, 364, "button.from_file")) {
        ask({.kind = Request::Kind::Open});
    }
    if (tome_menu::button(ui, 380, 364, "button.cancel") || ui.key(SDLK_ESCAPE)) {
        close();
    }
    if ((tome_menu::button(ui, 476, 364, "button.play") || ui.key(SDLK_RETURN) ||
         ui.key(SDLK_KP_ENTER)) &&
        row >= 0) {
        play(row);
    }
}

std::string TomesWindow::title_of(const Ui& ui, const core::TomeFile& file) const {
    const std::string name = ui.texts.name(file.tome->name);
    const bool has_folder = file.is_own && file.created == 0;
    const bool has_twin =
        has_folder && std::ranges::any_of(shelf_.tomes, [&](const core::TomeFile& other) {
            return &other != &file && other.tome->name == file.tome->name;
        });
    return has_twin ? ui.texts.phrase("tomes.same_name",
                                      {{"name", name}, {"folder", core::name_of(file.folder)}})
                    : name;
}

void TomesWindow::draw_tome(Ui& ui, std::size_t number) {
    const core::TomeFile& file = shelf_.tomes[number];
    const core::Tome& tome = *file.tome;
    tome_menu::draw_paper_title(ui, ui.texts.name(tome.name));
    ui.text(styles::text_black,
            tome.comments.empty() ? ui.texts.phrase("tomes.no_comments")
                                  : ui.texts.show(core::Message::from_tome(tome.comments)),
            at(328, 84, 215, 227));
    // Dt_Main.frm:6824
    if (shelf_.in_play[number] && !tome.is(core::Tome::Persistent)) {
        draw_reset(ui);
    } else {
        ui.phrase(styles::text_black, "tomes.party",
                  {{"count", core::places_in_party(tome)}, {"level", tome.party_average_level}},
                  at(328, 328, 220, 14), Align::Centre);
    }
    if (tome_menu::button(ui, 158, 331, "button.info")) {
        ask({.kind = Request::Kind::Info, .tome = file});
    }
    // The original deleted tomes of the game, too.
    if (file.is_own && tome_menu::button(ui, 62, 331, "button.delete")) {
        ask({.kind = Request::Kind::Delete, .tome = file});
    }
}

/// The original asked only if a party was inside, so a finished tome could not begin anew.
/// 2004:Dt_Main.frm:5798
void TomesWindow::draw_reset(Ui& ui) {
    ui.phrase(styles::text_black, "tomes.reset", at(328, 328, 164, 18), Align::Right);
    const int row = list_.chosen();
    if (tome_menu::check_box(ui, at(500, 325, 18, 18), "tomes.reset", row == reset_row_)) {
        reset_row_ = row == reset_row_ ? -1 : row;
    }
}

void TomesWindow::play(int row) {
    if (row < first_tome()) {
        ask({.kind = Request::Kind::Create, .tome = wizard_.story(), .wish = wizard_.wish()});
    } else {
        ask({.kind = Request::Kind::Play,
             .tome = shelf_.tomes[static_cast<std::size_t>(row - first_tome())],
             .reset = row == reset_row_});
    }
    reset_row_ = -1;
}

void TomesWindow::begin_anew() {
    wizard_ = WizardPage(shelf_.stories);
    list_ = {};
    reset_row_ = -1;
}

void TomesWindow::request(Request request) {
    if (!is_busy()) {
        ask(std::move(request));
    }
}

std::optional<core::TomeFile> TomesWindow::chosen() const {
    const auto number = static_cast<std::size_t>(list_.chosen() - first_tome());
    return list_.chosen() >= first_tome() && number < shelf_.tomes.size()
               ? std::optional(shelf_.tomes[number])
               : std::nullopt;
}

void TomesWindow::choose(const core::TomeFile& file) {
    for (std::size_t i = 0; i < shelf_.tomes.size(); ++i) {
        if (core::is_same_tome(shelf_.tomes[i], file)) {
            list_.choose(first_tome() + static_cast<int>(i));
        }
    }
}

}  // namespace ors::app
