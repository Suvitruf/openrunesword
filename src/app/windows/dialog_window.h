// The Game Master or a creature says something, and the player answers. Things are described in the
// same window.
#pragma once

#include <vector>

#include "app/ui/text_field.h"
#include "app/ui/window.h"
#include "core/game/host.h"

namespace ors::app {

class DialogWindow : public Window {
public:
    explicit DialogWindow(core::Dialog dialog);

    void frame(Ui& ui) override;
    const core::Dialog& dialog() const { return dialog_; }
    core::Answer answer() const { return answer_; }

private:
    void draw_item(Ui& ui);
    void draw_replies(Ui& ui, float x, float y);
    void draw_dice(Ui& ui, float x, float y);

    core::Dialog dialog_;
    core::Answer answer_;
    TextField field_{40};
    int chosen_ = 0;  // a reply
    // Dice show random sides before they stop
    std::vector<int> rolling_;
    int rolls_left_ = 0;
    double pause_ = 0;
    Uint64 random_ = 0;
};

}  // namespace ors::app
