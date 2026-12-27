// Plays instead of a person: for tests and for pictures of the screen. The window is hidden,
// and time goes in equal steps, so the same script always gives the same result.
#pragma once

#include <deque>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

#include "app/ui/input.h"

namespace ors::app {

/// A script has one command per line, coordinates are those of the logical screen:
///
///     wait 30              frames
///     move 400 200
///     click 400 200
///     double 400 200
///     right 400 200        the right button
///     drag 100 90 300 90
///     tap 400 200          a finger
///     hold 400 200         a finger that stays for a second
///     swipe 100 90 300 90
///     pinch 400 200 2.5    two fingers, so much larger becomes the picture
///     pad a                a button of a gamepad, names of SDL: "dpup", "lefttrigger"
///     pad dpright 30       the same, but it is held for so many frames
///     pad a down           only the first half, "pad a up" is the other one
///     stick left 0.5 -1 9  so far to the right and down, for so many frames
///     key s                names of SDL, also "ctrl+s" and "shift+Left"
///     type Goran
///     shot map.png         saves the picture that the command before has left on the screen
///
/// Empty lines and lines that start with # are skipped.
class Robot {
public:
    struct Frame {
        /// If the player has a gamepad, there are only keys in it: see `pad` for the rest.
        Input input;
        std::vector<SDL_Event> pad;  // as they come from SDL
        float pinch = 1;             // how much larger the picture becomes around the mouse
        std::string screenshot;      // the name of the file, usually empty
    };

    static constexpr double seconds_per_frame = 1.0 / 60;

    /// These commands come after the others. False if there is a mistake in the script, the log has
    /// the reason, and nothing is added.
    bool add(std::string_view script);

    /// Nothing if there are no commands any more.
    std::optional<Frame> next();

private:
    std::deque<Frame> frames_;
    // After all these frames
    SDL_FPoint mouse_ = outside;
    Device device_ = Device::Mouse;
};

}  // namespace ors::app
