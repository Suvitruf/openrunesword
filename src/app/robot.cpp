#include "app/robot.h"

#include <cmath>
#include <iterator>
#include <sstream>
#include <utility>
#include <vector>

#include "core/log.h"

namespace ors::app {
namespace {

std::optional<Key> parse_key(std::string_view name) {
    Key key;
    const auto take = [&](std::string_view prefix) {
        const bool found = name.starts_with(prefix);
        if (found) {
            name.remove_prefix(prefix.size());
        }
        return found;
    };
    key.ctrl = take("ctrl+");
    key.shift = take("shift+");
    key.code = SDL_GetKeyFromName(std::string(name).c_str());
    return key.code == SDLK_UNKNOWN ? std::nullopt : std::optional(key);
}

/// Adds frames one after another and remembers where the mouse is.
struct Writer {
    SDL_FPoint mouse;
    std::vector<Robot::Frame> frames{};
    bool held = false;
    Device device = Device::Mouse;

    Input& add() {
        Input& input = frames.emplace_back().input;
        input.mouse = mouse;
        input.held = held;
        input.device = device;
        return input;
    }
    void press() {
        held = true;
        add().pressed = true;
    }
    void release(bool second = false) {
        held = false;
        Input& input = add();
        input.released = true;
        input.double_click = second;
    }
    void wait(int count) {
        for (int i = 0; i < count; ++i) {
            add();
        }
    }
    void move(SDL_FPoint target) {
        const SDL_FPoint start = mouse;
        constexpr int steps = 8;
        for (int i = 1; i <= steps; ++i) {
            const float part = static_cast<float>(i) / steps;
            mouse = {start.x + (target.x - start.x) * part, start.y + (target.y - start.y) * part};
            add();
        }
    }
};

bool read_point(std::istringstream& line, SDL_FPoint& point) {
    return static_cast<bool>(line >> point.x >> point.y);
}

/// False if the command is wrong.
bool add_touch(Writer& writer, const std::string& name, std::istringstream& line) {
    if (!read_point(line, writer.mouse)) {
        return false;
    }
    writer.device = Device::Finger;
    if (name == "pinch") {
        constexpr int frames = 10;
        float times = 0;
        if (!(line >> times) || times <= 0) {
            return false;
        }
        for (int i = 0; i < frames; ++i) {
            writer.add();
            writer.frames.back().pinch = std::pow(times, 1.0F / frames);
        }
    } else {
        writer.press();
        if (name == "hold") {
            constexpr int frames = 60;
            writer.wait(frames);
        } else if (name == "swipe") {
            SDL_FPoint target;
            if (!read_point(line, target)) {
                return false;
            }
            writer.move(target);
        }
        writer.release();
    }
    writer.mouse = outside;
    writer.wait(1);
    return true;
}

SDL_Event button_event(SDL_GamepadButton button, bool down) {
    SDL_Event event{};
    event.type = down ? SDL_EVENT_GAMEPAD_BUTTON_DOWN : SDL_EVENT_GAMEPAD_BUTTON_UP;
    event.gbutton.button = static_cast<Uint8>(button);
    event.gbutton.down = down;
    return event;
}

SDL_Event axis_event(SDL_GamepadAxis axis, float value) {
    SDL_Event event{};
    event.type = SDL_EVENT_GAMEPAD_AXIS_MOTION;
    event.gaxis.axis = static_cast<Uint8>(axis);
    event.gaxis.value = static_cast<Sint16>(value * SDL_JOYSTICK_AXIS_MAX);
    return event;
}

/// False if the command is wrong.
bool add_gamepad(Writer& writer, const std::string& name, std::istringstream& line) {
    std::string part;
    std::vector<SDL_Event> begin;
    std::vector<SDL_Event> end;
    line >> part;
    if (name == "stick") {
        const bool left = part == "left";
        SDL_FPoint push;
        if ((!left && part != "right") || !read_point(line, push)) {
            return false;
        }
        const auto x = left ? SDL_GAMEPAD_AXIS_LEFTX : SDL_GAMEPAD_AXIS_RIGHTX;
        const auto y = left ? SDL_GAMEPAD_AXIS_LEFTY : SDL_GAMEPAD_AXIS_RIGHTY;
        begin = {axis_event(x, push.x), axis_event(y, push.y)};
        end = {axis_event(x, 0), axis_event(y, 0)};
    } else if (const auto button = SDL_GetGamepadButtonFromString(part.c_str());
               button != SDL_GAMEPAD_BUTTON_INVALID) {
        begin = {button_event(button, true)};
        end = {button_event(button, false)};
    } else if (const auto axis = SDL_GetGamepadAxisFromString(part.c_str());
               axis != SDL_GAMEPAD_AXIS_INVALID) {
        begin = {axis_event(axis, 1)};
        end = {axis_event(axis, 0)};
    } else {
        return false;
    }
    std::string how = "1";
    line >> how;
    int frames = 0;
    if (how != "down" && how != "up" && (!(std::istringstream(how) >> frames) || frames < 1)) {
        return false;
    }
    writer.device = Device::Gamepad;
    writer.mouse = outside;  // only the running game knows where the pointer is
    if (how != "up") {
        writer.add();
        writer.frames.back().pad = std::move(begin);
        writer.wait(frames - 1);
    }
    if (how != "down") {
        writer.add();
        writer.frames.back().pad = std::move(end);
        writer.wait(1);
    }
    return true;
}

/// False if the command is wrong.
bool add_command(Writer& writer, const std::string& name, std::istringstream& line) {
    const auto read_rest = [&] {
        std::string text;
        std::getline(line >> std::ws, text);
        return text;
    };
    if (name == "wait") {
        int count = 0;
        line >> count;
        writer.wait(count);
        return count > 0;
    }
    if (name == "move" || name == "click" || name == "double" || name == "right" ||
        name == "drag") {
        if (!read_point(line, writer.mouse)) {
            return false;
        }
        writer.device = Device::Mouse;
        if (name == "move") {
            writer.add();
        } else if (name == "right") {
            writer.add().right_pressed = true;
        } else {
            writer.press();
            if (name == "drag") {
                SDL_FPoint target;
                if (!read_point(line, target)) {
                    return false;
                }
                writer.move(target);
            }
            writer.release();
            if (name == "double") {
                writer.press();
                writer.release(true);
            }
        }
        writer.wait(1);
        return true;
    }
    if (name == "tap" || name == "hold" || name == "swipe" || name == "pinch") {
        return add_touch(writer, name, line);
    }
    if (name == "pad" || name == "stick") {
        return add_gamepad(writer, name, line);
    }
    if (name == "key") {
        const auto key = parse_key(read_rest());
        if (key) {
            writer.add().keys.push_back(*key);
            writer.wait(1);
        }
        return key.has_value();
    }
    if (name == "type") {
        writer.add().text = read_rest();
        writer.wait(1);
        return true;
    }
    if (name == "shot") {
        // A frame more would change the game: something would be a moment later.
        if (writer.frames.empty() || !writer.frames.back().screenshot.empty()) {
            writer.add();
        }
        writer.frames.back().screenshot = read_rest();
        return !writer.frames.back().screenshot.empty();
    }
    return false;
}

}  // namespace

bool Robot::add(std::string_view script) {
    Writer writer{.mouse = mouse_, .device = device_};
    std::istringstream lines{std::string(script)};
    std::string text;
    while (std::getline(lines, text)) {
        std::istringstream line(text);
        std::string name;
        if (!(line >> name) || name.starts_with('#')) {
            continue;
        }
        if (!add_command(writer, name, line)) {
            core::log_error("Cannot understand the script: {}", text);
            return false;
        }
    }
    std::move(writer.frames.begin(), writer.frames.end(), std::back_inserter(frames_));
    mouse_ = writer.mouse;
    device_ = writer.device;
    return true;
}

std::optional<Robot::Frame> Robot::next() {
    if (frames_.empty()) {
        return std::nullopt;
    }
    Frame frame = std::move(frames_.front());
    frames_.pop_front();
    return frame;
}

}  // namespace ors::app
