// What the player has done since the previous frame.
#pragma once

#include <SDL3/SDL.h>

#include <deque>
#include <string>
#include <utility>
#include <variant>
#include <vector>

namespace ors::app {

struct Key {
    SDL_Keycode code = SDLK_UNKNOWN;  // letters are Latin in any keyboard layout
    bool ctrl = false;
    bool shift = false;
    bool repeat = false;  // the key is held down
};

/// Where the mouse is when it is not over the window. Far away: there is free room around the
/// logical screen.
inline constexpr SDL_FPoint outside{-10000, -10000};

/// What the player points with.
enum class Device { Mouse, Finger, Gamepad };

/// Coordinates are those of the logical screen.
struct Input {
    SDL_FPoint mouse = outside;
    /// The last one that pointed at something. A finger works like the left button, and between
    /// two touches it is nowhere. A gamepad has a pointer that does everything a mouse can do.
    Device device = Device::Mouse;
    bool pressed = false;   // the left button went down in this frame
    bool released = false;  // went up in this frame
    bool held = false;
    bool double_click = false;  // the left button went up for the second time in a row
    bool right_pressed = false;
    float wheel = 0;  // lines, up is positive
    std::vector<Key> keys;
    std::string text;  // typed letters, only while a text field is open

    bool by_finger() const { return device == Device::Finger; }
    bool by_gamepad() const { return device == Device::Gamepad; }
};

/// Events of SDL between frames. A button that went down and up within one frame gives two
/// frames of input, so no click is lost and none comes to another place when the game is slow.
class InputQueue {
public:
    /// What the player has is not known before the first event.
    explicit InputQueue(Device device = Device::Mouse) : device_(device) {}

    /// The event has to be in logical coordinates already. Others have functions of their own.
    void add(const SDL_Event& event);

    void touch(SDL_FPoint at);
    void move_finger(SDL_FPoint to);
    void lift_finger(SDL_FPoint at, bool second);

    void move_pointer(SDL_FPoint to);
    void press_pointer(SDL_FPoint at, bool down, bool right = false, bool second = false);

    /// The touch or the press was the beginning of something else.
    void forget_press();

    void turn_wheel(float lines) { events_.emplace_back(Wheel{lines}); }
    void press_key(const Key& key) { events_.emplace_back(key); }
    void type(std::string text) { events_.emplace_back(Typed{std::move(text)}); }

    Input next_frame();
    /// As they were in the last frame.
    Device device() const { return device_; }
    SDL_FPoint mouse() const { return mouse_; }

private:
    struct Move {
        SDL_FPoint to;
        Device device = Device::Mouse;
    };
    struct Press {
        SDL_FPoint at;
        bool down;
        bool right = false;
        bool second = false;  // soon after another one in the same place
        Device device = Device::Mouse;
    };
    struct Leave {};
    struct Forget {};
    struct Wheel {
        float lines;
    };
    struct Typed {
        std::string text;
    };
    std::deque<std::variant<Move, Press, Leave, Forget, Wheel, Key, Typed>> events_;
    SDL_FPoint mouse_ = outside;
    bool held_ = false;
    Device device_;
};

/// The letter on the key: in the browser SDL reports Cyrillic letters in the Russian layout,
/// then the place of the key on the keyboard decides.
SDL_Keycode latin_key(const SDL_KeyboardEvent& event);

}  // namespace ors::app
