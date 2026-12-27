// Words of creatures in the corner of the screen. They do not stop the game: each stays for five
// seconds, and a click hides it.
#pragma once

#include <deque>

#include "app/ui/ui.h"
#include "core/game/host.h"

namespace ors::app {

class BriefMessages {
public:
    void add(core::CreaturePtr speaker, core::Message text) {
        messages_.push_back({std::move(speaker), std::move(text)});
    }

    void clear() {
        messages_.clear();
        seconds_left_ = seconds_to_read;
    }

    /// Has to be called before the windows below, because the click is not for them.
    void read_input(Ui& ui);
    void draw(Ui& ui);

    /// Where the first one is, empty if there is none.
    SDL_FRect area() const;

private:
    struct Entry {
        core::CreaturePtr speaker;
        core::Message text;
    };
    static constexpr double seconds_to_read = 5;

    std::deque<Entry> messages_;
    double seconds_left_ = seconds_to_read;
};

}  // namespace ors::app
