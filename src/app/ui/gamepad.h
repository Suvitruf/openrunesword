// A gamepad. The left stick moves a pointer that the game draws itself, the cross jumps from one
// thing to the next one, and the buttons do the same as the mouse and the keys. So the windows do
// not have to know much about it.
#pragma once

#include <SDL3/SDL.h>

#include <optional>
#include <vector>

#include "app/ui/ui.h"
#include "engine/sdl_ptr.h"

namespace ors::app {

/// The place of the pointer in something that it stands on. It covers what is on the right of it
/// and below, so that is not the middle.
constexpr SDL_FPoint place_in(const SDL_FRect& area) {
    return {area.x + area.w * 0.75F, area.y + area.h * 0.6F};
}

/// Where the cross goes from this point. Null if there is nothing on that side.
const Ui::Target* next_target(const std::vector<Ui::Target>& targets, SDL_FPoint from,
                              SDL_FPoint direction);

class Gamepad {
public:
    /// What the player sees now, a button may mean different things.
    enum class Place { Map, Battle, Window };

    explicit Gamepad(InputQueue& input) : input_(input) {}

    /// Events of any gamepad: if there are several, they work as one.
    void add(const SDL_Event& event);
    /// Nobody will tell when the buttons go up.
    void forget();

    /// Turns everything into input, once per frame before the windows. `ui` is that of the last
    /// frame, and the pointer stays on the visible part of the screen.
    void frame(const Ui& ui, Place place, const SDL_FRect& screen, double seconds);
    /// The pointer, over everything else.
    void draw(Ui& ui) const;

    SDL_FPoint pointer() const { return at_; }

private:
    struct Press {
        int button;  // of SDL or one of the triggers below
        bool down;
    };
    /// SDL has no buttons for them.
    enum Trigger { LeftTrigger = SDL_GAMEPAD_BUTTON_COUNT, RightTrigger };
    /// A window and the pointer in it while another window lies above.
    struct Level {
        int window;
        SDL_FPoint at;
    };

    void move_axis(SDL_GamepadAxis axis, float value);
    bool is_used() const;
    void take_over(const SDL_FRect& screen);
    void follow_windows(const Ui& ui, Place place);
    void move(const Ui& ui, const SDL_FRect& screen, double seconds);
    void scroll(const Ui& ui, Place place, double seconds);
    void turn_cross(const Ui& ui, Place place, int button, bool repeat);
    void press(const Ui& ui, Place place, int button);
    void go(SDL_FPoint to);
    void press_key(SDL_Keycode code, bool shift = false, bool repeat = false);

    InputQueue& input_;
    std::vector<engine::SdlPtr<SDL_Gamepad>> pads_;
    std::vector<Press> presses_;  // since the last frame
    SDL_FPoint left_{};           // the sticks, from -1 to 1
    SDL_FPoint right_{};
    bool triggers_[2]{};

    SDL_FPoint at_{};
    std::vector<Level> levels_;  // the last one is on top
    bool goes_to_start_ = false;
    bool moves_ = false;
    bool presses_button_ = false;  // that one which works like the left button of a mouse
    std::optional<int> cross_;     // a button that is held
    double cross_pause_ = 0;
    double scroll_pause_ = 0;
    float scrolled_ = 0;
    double clock_ = 0;
    double last_click_ = -1;
    SDL_FPoint last_click_at_{};
};

}  // namespace ors::app
