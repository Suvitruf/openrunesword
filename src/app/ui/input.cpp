#include "app/ui/input.h"

#include <utility>

namespace ors::app {
namespace {

template <class... Handlers>
struct Overloaded : Handlers... {
    using Handlers::operator()...;
};
template <class... Handlers>
Overloaded(Handlers...) -> Overloaded<Handlers...>;

}  // namespace

SDL_Keycode latin_key(const SDL_KeyboardEvent& event) {
    if (event.key == SDLK_AC_BACK) {  // the button of the system on a phone
        return SDLK_ESCAPE;
    }
    const bool is_ascii = event.key < 0x80;
    const bool is_special = (event.key & (SDLK_SCANCODE_MASK | SDLK_EXTENDED_MASK)) != 0;
    if (is_ascii || is_special) {
        return event.key;
    }
    if (event.scancode >= SDL_SCANCODE_A && event.scancode <= SDL_SCANCODE_Z) {
        return SDLK_A + static_cast<SDL_Keycode>(event.scancode - SDL_SCANCODE_A);
    }
    switch (event.scancode) {
        case SDL_SCANCODE_LEFTBRACKET: return SDLK_LEFTBRACKET;
        case SDL_SCANCODE_RIGHTBRACKET: return SDLK_RIGHTBRACKET;
        default: return event.key;
    }
}

void InputQueue::add(const SDL_Event& event) {
    switch (event.type) {
        case SDL_EVENT_MOUSE_MOTION:
#ifdef SDL_PLATFORM_EMSCRIPTEN
            // Before the mouse has moved SDL says that it is in the corner, and the map would
            // scroll all the time. Real events of a mouse have its number.
            if (event.motion.which == 0) {
                break;
            }
#endif
            events_.emplace_back(Move{{event.motion.x, event.motion.y}});
            break;
        case SDL_EVENT_WINDOW_MOUSE_LEAVE: events_.emplace_back(Leave{}); break;
        case SDL_EVENT_MOUSE_BUTTON_DOWN:
        case SDL_EVENT_MOUSE_BUTTON_UP:
            if (event.button.button == SDL_BUTTON_LEFT || event.button.button == SDL_BUTTON_RIGHT) {
                events_.emplace_back(Press{.at = {event.button.x, event.button.y},
                                           .down = event.button.down,
                                           .right = event.button.button == SDL_BUTTON_RIGHT,
                                           .second = event.button.clicks % 2 == 0});
            }
            break;
        case SDL_EVENT_MOUSE_WHEEL: events_.emplace_back(Wheel{event.wheel.y}); break;
        case SDL_EVENT_KEY_DOWN:
            events_.emplace_back(Key{latin_key(event.key),
                                     (event.key.mod & (SDL_KMOD_CTRL | SDL_KMOD_GUI)) != 0,
                                     (event.key.mod & SDL_KMOD_SHIFT) != 0, event.key.repeat});
            break;
        case SDL_EVENT_TEXT_INPUT: events_.emplace_back(Typed{event.text.text}); break;
        default: break;
    }
}

void InputQueue::touch(SDL_FPoint at) {
    events_.emplace_back(Press{.at = at, .down = true, .device = Device::Finger});
}

void InputQueue::move_finger(SDL_FPoint to) {
    events_.emplace_back(Move{.to = to, .device = Device::Finger});
}

void InputQueue::lift_finger(SDL_FPoint at, bool second) {
    events_.emplace_back(
        Press{.at = at, .down = false, .second = second, .device = Device::Finger});
    move_finger(outside);
}

void InputQueue::move_pointer(SDL_FPoint to) {
    events_.emplace_back(Move{.to = to, .device = Device::Gamepad});
}

void InputQueue::press_pointer(SDL_FPoint at, bool down, bool right, bool second) {
    events_.emplace_back(
        Press{.at = at, .down = down, .right = right, .second = second, .device = Device::Gamepad});
}

void InputQueue::forget_press() { events_.emplace_back(Forget{}); }

Input InputQueue::next_frame() {
    Input input;
    bool button_changed = false;
    while (!events_.empty()) {
        const bool about_mouse = std::holds_alternative<Press>(events_.front()) ||
                                 std::holds_alternative<Move>(events_.front()) ||
                                 std::holds_alternative<Leave>(events_.front()) ||
                                 std::holds_alternative<Forget>(events_.front());
        if (button_changed && about_mouse) {
            break;  // the next frame gets it, the click belongs to this place
        }
        std::visit(Overloaded{[&](const Move& move) {
                                  mouse_ = move.to;
                                  device_ = move.device;
                              },
                              [&](const Leave&) {
                                  // It does not point at the edge any more. A browser tells
                                  // that even if there is no mouse.
                                  mouse_ = device_ == Device::Mouse ? outside : mouse_;
                              },
                              [&](const Forget&) {
                                  mouse_ = device_ == Device::Finger ? outside : mouse_;
                                  held_ = false;
                              },
                              [&](const Press& press) {
                                  button_changed = true;
                                  mouse_ = press.at;
                                  device_ = press.device;
                                  if (press.right) {
                                      input.right_pressed = press.down;
                                  } else {
                                      held_ = press.down;
                                      input.pressed = press.down;
                                      input.released = !press.down;
                                      input.double_click = !press.down && press.second;
                                  }
                              },
                              [&](const Wheel& wheel) { input.wheel += wheel.lines; },
                              [&](const Key& key) { input.keys.push_back(key); },
                              [&](const Typed& typed) { input.text += typed.text; }},
                   events_.front());
        events_.pop_front();
    }
    input.mouse = mouse_;
    input.held = held_;
    input.device = device_;
    return input;
}

}  // namespace ors::app
