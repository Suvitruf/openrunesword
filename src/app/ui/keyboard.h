// Keys on the screen for those who have no others: in a browser on a phone the system does not
// show any, and a gamepad has none.
#pragma once

#include <optional>
#include <string>
#include <utility>
#include <vector>

#include "app/ui/ui.h"

namespace ors::app {

class ScreenKeyboard {
public:
    /// Takes touches before the windows get them. Call it at the beginning of a frame.
    void read_input(Ui& ui);
    /// Over everything else, at the end of a frame.
    void draw(Ui& ui);

    void set_open(bool open) {
        const bool was_open = std::exchange(open_, open && !has_real_one_);
        is_new_ = open_ && (is_new_ || !was_open);
    }
    /// The player types on a real keyboard.
    void hide_until_touch() { has_real_one_ = true; }
    bool is_open() const { return open_; }
    /// The lower part of the window that it covers. The height of the window is in points.
    static float part_of(float window_height);

private:
    enum class Action { Type, Shift, Language, Erase, Done };
    struct ScreenKey {
        Action action;
        std::string label;
        SDL_FRect area;
    };
    void arrange_keys(const Ui& ui);
    void press(Ui& ui, const ScreenKey& key);
    bool has_capitals(const Ui& ui) const;
    /// All keys together.
    SDL_FRect panel(const Ui& ui) const;

    std::vector<ScreenKey> keys_;  // empty while it is closed
    SDL_FRect place_{};
    bool open_ = false;
    bool is_new_ = false;  // a gamepad has not pointed at it yet
    bool has_real_one_ = false;
    bool shift_ = false;
    std::optional<bool> cyrillic_;  // nothing until the player changes it: as the language is
    std::string pressed_;           // the label of the last key, a finger hides the key itself
    double pressed_seconds_ = 0;
    double repeat_ = 0;  // seconds until the same key acts again
};

}  // namespace ors::app
