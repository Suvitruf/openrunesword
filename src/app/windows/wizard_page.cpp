#include "app/windows/wizard_page.h"

#include <algorithm>

#include "app/windows/tome_menu.h"

namespace ors::app {

using engine::Align;
using tome_menu::at;

WizardPage::WizardPage(const std::vector<core::TomeFile>& stories) : stories_(&stories) {
    if (!stories.empty()) {
        wish_ = core::usual_wish(*story().tome);
    }
}

// 2004:Dt_Main.frm:5750
void WizardPage::frame(Ui& ui) {
    tome_menu::draw_paper_title(ui, ui.texts.phrase("wizard.title"));
    draw_marks(ui,
               {.title = "wizard.party",
                .names = {"wizard.solo", "wizard.pair", "wizard.group", "wizard.crowd"},
                .top = 80,
                .middle = 356,
                .step = 55},
               wish_.party);
    draw_marks(ui,
               {.title = "wizard.level",
                .names = {"wizard.novices", "wizard.fighters", "wizard.veterans", "wizard.heroes"},
                .top = 146,
                .middle = 356,
                .step = 55},
               wish_.level);
    draw_story(ui);
    draw_marks(ui,
               {.title = "wizard.size",
                .names = {"wizard.small", "wizard.medium", "wizard.large", "wizard.huge"},
                .top = 260,
                .middle = 344,
                .step = 60},
               wish_.size);
}

void WizardPage::draw_marks(Ui& ui, const Marks& marks, int& chosen) {
    ui.phrase(styles::title_black, marks.title, at(328, marks.top, 215, 14), Align::Centre);
    // Russian words are longer than the places of the original.
    const bool fits = std::all_of(marks.names.begin(), marks.names.end(), [&](auto name) {
        return ui.text_width(styles::text_black, ui.texts.phrase(name)) < marks.step;
    });
    float middle = marks.middle;
    for (int i = 0; i < 4; ++i, middle += marks.step) {
        const float left = middle - marks.step / 2;
        ui.phrase(fits ? styles::text_black : styles::small_black,
                  marks.names[static_cast<std::size_t>(i)],
                  at(left, marks.top + 18, marks.step, 14), Align::Centre);
        const SDL_FRect box = at(middle - 9, marks.top + 34, 18, 18);
        ui.picture("Misc", {i == chosen ? 18.0F : 0.0F, 18, 18, 18}, box.x, box.y);
        if (ui.clicks(at(left, marks.top + 18, marks.step, 36),
                      marks.names[static_cast<std::size_t>(i)])) {
            ui.sounds.click();
            chosen = i;
        }
    }
}

/// A click takes the next one, and the marks that its author had in mind.
void WizardPage::draw_story(Ui& ui) {
    ui.phrase(styles::title_black, "wizard.story", at(328, 212, 215, 14), Align::Centre);
    const SDL_FRect bar = at(328, 230, 218, 18);
    ui.picture("Misc", {0, 0, 86, 18}, bar.x, bar.y);
    ui.picture("Misc", {4, 0, 82, 18}, bar.x + 86, bar.y);
    ui.picture("Misc", {40, 0, 50, 18}, bar.x + 168, bar.y);
    ui.text(styles::title, ui.texts.name(story().tome->name), at(328, 233, 220, 14), Align::Centre);
    if (ui.clicks(bar, "wizard.story")) {
        ui.sounds.click();
        story_ = (story_ + 1) % stories_->size();
        const int size = wish_.size;
        wish_ = core::usual_wish(*story().tome);
        wish_.size = size;
    }
}

}  // namespace ors::app
