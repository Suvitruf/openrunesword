// The paper in the list of tomes where the player tells what a new tome should be like.
#pragma once

#include <array>
#include <cstddef>
#include <string_view>
#include <vector>

#include "app/ui/ui.h"
#include "core/game/tome_wizard.h"

namespace ors::app {

class WizardPage {
public:
    /// The player chooses one of the stories.
    explicit WizardPage(const std::vector<core::TomeFile>& stories);

    void frame(Ui& ui);

    const core::TomeFile& story() const { return (*stories_)[story_]; }
    const core::TomeWish& wish() const { return wish_; }

private:
    /// Four marks in a row, only one of them is set.
    struct Marks {
        std::string_view title;
        std::array<std::string_view, 4> names;
        float top;
        float middle;  // of the first one
        float step;
    };
    static void draw_marks(Ui& ui, const Marks& marks, int& chosen);
    void draw_story(Ui& ui);

    const std::vector<core::TomeFile>* stories_;
    std::size_t story_ = 0;
    core::TomeWish wish_;
};

}  // namespace ors::app
