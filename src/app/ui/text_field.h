// A line that the player types.
#pragma once

#include <string>

#include "app/ui/ui.h"

namespace ors::app {

class TextField {
public:
    /// The limit is a number of letters.
    explicit TextField(std::size_t limit, std::string text = {})
        : limit_(limit), text_(std::move(text)) {}

    /// Takes letters of any alphabet that the fonts have, digits, spaces and a few signs.
    void frame(Ui& ui, const SDL_FRect& area);

    const std::string& text() const { return text_; }
    /// Puts a text that the player may take, change or replace: it is selected, so the first
    /// letter comes instead of it.
    void suggest(std::string text) {
        text_ = std::move(text);
        selected_ = !text_.empty();
    }

private:
    void read_keys(Ui& ui);
    void add_letters(Ui& ui);

    std::size_t limit_;
    std::string text_;
    bool selected_ = false;
    double seconds_ = 0;  // the cursor blinks
};

}  // namespace ors::app
