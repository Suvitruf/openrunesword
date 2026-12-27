#include "app/ui/gamepad.h"

#include <algorithm>
#include <cmath>
#include <iterator>
#include <tuple>
#include <utility>

#include "core/log.h"

namespace ors::app {
namespace {

using Target = Ui::Target;

float square(float x) { return x * x; }
float length(SDL_FPoint way) { return std::sqrt(square(way.x) + square(way.y)); }

/// Small movements of a stick are not meant. Then the pointer is slow at first and fast in the
/// end, so that it can hit small things and cross the screen.
SDL_FPoint speed_of(SDL_FPoint stick) {
    constexpr float still = 0.2F;
    const float push = length(stick);
    if (push <= still) {
        return {};
    }
    const float speed = square(std::min((push - still) / (1 - still), 1.0F));
    return {stick.x / push * speed, stick.y / push * speed};
}

/// The smallest one if they lie on each other.
const Target* target_at(const std::vector<Target>& targets, SDL_FPoint point) {
    const Target* found = nullptr;
    for (const Target& target : targets) {
        const SDL_FRect& area = target.area;
        if (!target.name.empty() && contains(area, point) &&
            (found == nullptr || area.w * area.h < found->area.w * found->area.h)) {
            found = &target;
        }
    }
    return found;
}

/// The pointer has almost come to a button, or it is there already.
SDL_FPoint attracted(const std::vector<Target>& targets, SDL_FPoint pointer) {
    constexpr float large = 100;  // it is not a button
    float shortest = 16;
    SDL_FPoint place = pointer;
    for (const auto& [area, name, attracts, lines] : targets) {
        if (!attracts || lines != 0 || std::min(area.w, area.h) > large) {
            continue;
        }
        const SDL_FPoint nearest{std::clamp(pointer.x, area.x + 2, area.x + area.w - 3),
                                 std::clamp(pointer.y, area.y + 2, area.y + area.h - 3)};
        const float way = length({nearest.x - pointer.x, nearest.y - pointer.y});
        if (way < shortest) {
            shortest = way;
            place = nearest;
        }
    }
    return place;
}

/// How the player reads: from the top, then from the left. First what is in the window, there may
/// be portraits beside it.
const Target* first_target(const std::vector<Target>& targets,
                           const std::optional<SDL_FRect>& window) {
    const auto comes_before = [&](const Target& a, const Target& b) {
        const bool a_is_inside = window && contains(*window, place_in(a.area));
        const bool b_is_inside = window && contains(*window, place_in(b.area));
        return std::tuple(!a_is_inside, a.area.y, a.area.x) <
               std::tuple(!b_is_inside, b.area.y, b.area.x);
    };
    const Target* first = nullptr;
    for (const Target& target : targets) {
        if (!target.name.empty() && (first == nullptr || comes_before(target, *first))) {
            first = &target;
        }
    }
    return first;
}

struct Range {
    float from;
    float to;
    float middle() const { return (from + to) / 2; }
};
float gap(const Range& a, const Range& b) { return std::max({a.from - b.to, b.from - a.to, 0.0F}); }

/// An area as it looks from a direction.
struct Extent {
    Range along;
    Range across;

    Extent(const SDL_FRect& area, SDL_FPoint direction)
        : along(direction.x != 0 ? Range{area.x, area.x + area.w} : Range{area.y, area.y + area.h}),
          across(direction.x != 0 ? Range{area.y, area.y + area.h}
                                  : Range{area.x, area.x + area.w}) {
        if (direction.x + direction.y < 0) {
            along = {-along.to, -along.from};
        }
    }
};

SDL_FPoint direction_of(int button) {
    switch (button) {
        case SDL_GAMEPAD_BUTTON_DPAD_LEFT: return {-1, 0};
        case SDL_GAMEPAD_BUTTON_DPAD_RIGHT: return {1, 0};
        case SDL_GAMEPAD_BUTTON_DPAD_UP: return {0, -1};
        case SDL_GAMEPAD_BUTTON_DPAD_DOWN: return {0, 1};
        default: return {};
    }
}

bool is_cross(int button) {
    const SDL_FPoint direction = direction_of(button);
    return direction.x != 0 || direction.y != 0;
}

}  // namespace

const Target* next_target(const std::vector<Target>& targets, SDL_FPoint from,
                          SDL_FPoint direction) {
    const Target* const here = target_at(targets, from);
    const Extent start(here != nullptr ? here->area : SDL_FRect{from.x, from.y, 0, 0}, direction);
    const Target* best = nullptr;
    // What lies just on that side. If there is nothing, then what is at least a little there.
    for (const bool strictly : {true, false}) {
        float lowest = 0;
        for (const Target& target : targets) {
            const Extent extent(target.area, direction);
            const float ahead = std::max(extent.along.from - start.along.to, 0.0F);
            const float aside = gap(start.across, extent.across);
            const bool is_there =
                extent.along.middle() > start.along.middle() + 1 &&
                (!strictly || aside == 0 || extent.along.from >= start.along.to - 1);
            if (&target == here || target.name.empty() || !is_there) {
                continue;
            }
            const float turn = std::abs(extent.across.middle() - start.across.middle());
            const float cost = ahead + 2 * aside + turn / 10;
            if (best == nullptr || cost < lowest) {
                best = &target;
                lowest = cost;
            }
        }
        if (best != nullptr) {
            break;
        }
    }
    // The rest of a list comes before everything that is outside.
    const auto goes_on = std::find_if(targets.begin(), targets.end(), [&](const Target& target) {
        return direction.y * static_cast<float>(target.lines) < 0 && contains(target.area, from) &&
               (best == nullptr || !contains(target.area, place_in(best->area)));
    });
    return goes_on != targets.end() ? &*goes_on : best;
}

// ----------------------------------------------------------------------------------- Events

void Gamepad::add(const SDL_Event& event) {
    switch (event.type) {
        case SDL_EVENT_GAMEPAD_ADDED:
            if (SDL_Gamepad* const pad = SDL_OpenGamepad(event.gdevice.which)) {
                pads_.emplace_back(pad);
                const char* const name = SDL_GetGamepadName(pad);
                core::log_info("Gamepad: {}", name != nullptr ? name : "without a name");
            } else {
                core::log_warning("Cannot open the gamepad: {}", SDL_GetError());
            }
            break;
        case SDL_EVENT_GAMEPAD_REMOVED:
            std::erase_if(pads_, [&](const auto& pad) {
                return SDL_GetGamepadID(pad.get()) == event.gdevice.which;
            });
            forget();
            break;
        case SDL_EVENT_GAMEPAD_BUTTON_DOWN:
        case SDL_EVENT_GAMEPAD_BUTTON_UP:
            presses_.push_back({event.gbutton.button, event.gbutton.down});
            break;
        case SDL_EVENT_GAMEPAD_AXIS_MOTION:
            move_axis(static_cast<SDL_GamepadAxis>(event.gaxis.axis),
                      static_cast<float>(event.gaxis.value) / SDL_JOYSTICK_AXIS_MAX);
            break;
        default: break;
    }
}

void Gamepad::move_axis(SDL_GamepadAxis axis, float value) {
    // Between these two a trigger stays as it is.
    constexpr float pulled = 0.5F;
    constexpr float released = 0.3F;
    const auto pull = [&](Trigger trigger) {
        bool& is_down = triggers_[trigger - LeftTrigger];
        const bool now = is_down ? value > released : value > pulled;
        if (std::exchange(is_down, now) != now) {
            presses_.push_back({trigger, now});
        }
    };
    switch (axis) {
        case SDL_GAMEPAD_AXIS_LEFTX: left_.x = value; break;
        case SDL_GAMEPAD_AXIS_LEFTY: left_.y = value; break;
        case SDL_GAMEPAD_AXIS_RIGHTX: right_.x = value; break;
        case SDL_GAMEPAD_AXIS_RIGHTY: right_.y = value; break;
        case SDL_GAMEPAD_AXIS_LEFT_TRIGGER: pull(LeftTrigger); break;
        case SDL_GAMEPAD_AXIS_RIGHT_TRIGGER: pull(RightTrigger); break;
        default: break;
    }
}

void Gamepad::forget() {
    presses_.clear();
    left_ = {};
    right_ = {};
    cross_.reset();
    presses_button_ = false;
    if (input_.device() == Device::Gamepad) {
        input_.forget_press();
    }
}

// ------------------------------------------------------------------------------ Every frame

bool Gamepad::is_used() const {
    return std::any_of(presses_.begin(), presses_.end(),
                       [](const Press& one) { return one.down; }) ||
           length(speed_of(left_)) > 0 || length(speed_of(right_)) > 0;
}

void Gamepad::frame(const Ui& ui, Place place, const SDL_FRect& screen, double seconds) {
    clock_ += seconds;
    if (input_.device() != Device::Gamepad) {
        if (!is_used()) {
            presses_.clear();
            return;
        }
        take_over(screen);
    }
    follow_windows(ui, place);
    move(ui, screen, seconds);
    scroll(ui, place, seconds);
    for (const auto& [button, down] : std::exchange(presses_, {})) {
        if (is_cross(button)) {
            constexpr double first_pause = 0.35;
            cross_ = down ? std::optional(button) : cross_ == button ? std::nullopt : cross_;
            cross_pause_ = down ? first_pause : cross_pause_;
            if (down) {
                turn_cross(ui, place, button, /*repeat=*/false);
            }
        } else if (button == SDL_GAMEPAD_BUTTON_SOUTH && !down) {
            constexpr double soon = 0.4;
            const bool same_place = last_click_at_.x == at_.x && last_click_at_.y == at_.y;
            const bool second = same_place && last_click_ >= 0 && clock_ - last_click_ < soon;
            input_.press_pointer(at_, false, /*right=*/false, second);
            presses_button_ = false;
            last_click_ = second ? -1 : clock_;
            last_click_at_ = at_;
        } else if (down) {
            press(ui, place, button);
        }
    }
    if (cross_ && (cross_pause_ -= seconds) <= 0) {
        constexpr double next_pause = 0.1;
        cross_pause_ += next_pause;
        turn_cross(ui, place, *cross_, /*repeat=*/true);
    }
}

/// The player has just taken the gamepad. The pointer begins where the mouse was.
void Gamepad::take_over(const SDL_FRect& screen) {
    levels_.clear();
    goes_to_start_ = !contains(screen, input_.mouse());
    go(goes_to_start_ ? SDL_FPoint{screen.x + screen.w / 2, screen.y + screen.h / 2}
                      : input_.mouse());
    if (goes_to_start_) {
        // Nobody could see where the pointer was.
        std::erase_if(presses_, [](const Press& one) {
            return one.button == SDL_GAMEPAD_BUTTON_SOUTH || is_cross(one.button);
        });
    }
}

/// In a new window the pointer goes to the first button, and later it comes back.
void Gamepad::follow_windows(const Ui& ui, Place place) {
    const int window = ui.window();
    const std::size_t before = levels_.size();
    while (!levels_.empty() && levels_.back().window > window) {
        levels_.pop_back();
    }
    if (levels_.empty()) {
        levels_.push_back({window, at_});
    } else if (levels_.back().window < window) {
        levels_.back().at = at_;
        levels_.push_back({window, at_});
        goes_to_start_ = true;
    } else if (levels_.size() < before) {
        goes_to_start_ = false;
        go(levels_.back().at);
    }
    if (ui.pointer_call()) {
        goes_to_start_ = false;
        go(place_in(*ui.pointer_call()));
    } else if (goes_to_start_) {
        const Target* const first = first_target(ui.targets(), ui.window_area());
        if (place != Place::Window) {
            goes_to_start_ = false;
        } else if (first != nullptr) {  // dice roll before the button is there
            goes_to_start_ = false;
            go(place_in(first->area));
        }
    }
}

void Gamepad::move(const Ui& ui, const SDL_FRect& screen, double seconds) {
    const SDL_FPoint speed = speed_of(left_);
    SDL_FPoint to = at_;
    if (speed.x != 0 || speed.y != 0) {
        const float step = screen.h * 1.1F * static_cast<float>(seconds);
        to = {at_.x + speed.x * step, at_.y + speed.y * step};
        moves_ = true;
        goes_to_start_ = false;
    } else if (std::exchange(moves_, false) && !presses_button_) {
        to = attracted(ui.targets(), at_);
    }
    to = {std::clamp(to.x, screen.x, screen.x + screen.w - 1),
          std::clamp(to.y, screen.y, screen.y + screen.h - 1)};
    if (to.x != at_.x || to.y != at_.y) {
        go(to);
    }
}

/// The right stick moves the map, or a list below the pointer.
void Gamepad::scroll(const Ui& ui, Place place, double seconds) {
    const SDL_FPoint speed = speed_of(right_);
    scroll_pause_ = std::max(scroll_pause_ - seconds, 0.0);
    if (length(speed) == 0) {
        scrolled_ = 0;
        scroll_pause_ = 0;
        return;
    }
    if (ui.can_scroll()) {
        constexpr float lines_per_second = 15;
        const bool begins = scrolled_ == 0;
        scrolled_ += speed.y * lines_per_second * static_cast<float>(seconds);
        if (begins || std::abs(scrolled_) >= 1) {
            input_.turn_wheel(speed.y > 0 ? -1.0F : 1.0F);
            scrolled_ = begins ? scrolled_ : scrolled_ - std::copysign(1.0F, scrolled_);
        }
    } else if (place == Place::Map && scroll_pause_ == 0) {
        scroll_pause_ = 0.1;
        constexpr float enough = 0.1F;
        if (std::abs(speed.x) > enough) {
            press_key(speed.x < 0 ? SDLK_LEFT : SDLK_RIGHT, /*shift=*/true, /*repeat=*/true);
        }
        if (std::abs(speed.y) > enough) {
            press_key(speed.y < 0 ? SDLK_UP : SDLK_DOWN, /*shift=*/true, /*repeat=*/true);
        }
    }
}

void Gamepad::turn_cross(const Ui& ui, Place place, int button, bool repeat) {
    const SDL_FPoint direction = direction_of(button);
    if (place == Place::Map) {
        press_key(direction.x < 0   ? SDLK_LEFT
                  : direction.x > 0 ? SDLK_RIGHT
                  : direction.y < 0 ? SDLK_UP
                                    : SDLK_DOWN,
                  /*shift=*/false, repeat);
        return;
    }
    goes_to_start_ = false;
    const Target* const next = next_target(ui.targets(), at_, direction);
    if (next != nullptr && next->lines != 0) {
        input_.turn_wheel(static_cast<float>(next->lines));
    } else if (next != nullptr) {
        go(place_in(next->area));
    }
}

void Gamepad::go(SDL_FPoint to) {
    at_ = to;
    input_.move_pointer(at_);
}

void Gamepad::press_key(SDL_Keycode code, bool shift, bool repeat) {
    input_.press_key({.code = code, .shift = shift, .repeat = repeat});
}

/// The original knows most of these keys, see action.cpp.
void Gamepad::press(const Ui& ui, Place place, int button) {
    const bool types = ui.text_field().has_value();
    switch (button) {
        case SDL_GAMEPAD_BUTTON_SOUTH:
            input_.press_pointer(at_, true);
            presses_button_ = true;
            break;
        case SDL_GAMEPAD_BUTTON_EAST: press_key(SDLK_ESCAPE); break;
        case SDL_GAMEPAD_BUTTON_WEST:
            if (types) {
                press_key(SDLK_BACKSPACE);
            } else if (place == Place::Window) {
                input_.press_pointer(at_, true, /*right=*/true);
            } else {
                press_key(place == Place::Map ? SDLK_S : SDLK_D);
            }
            break;
        case SDL_GAMEPAD_BUTTON_NORTH:
            if (types) {
                input_.type(" ");
            } else {
                press_key(place == Place::Window ? SDLK_SPACE
                          : place == Place::Map  ? SDLK_O
                                                 : SDLK_W);
            }
            break;
        case SDL_GAMEPAD_BUTTON_START:
            press_key(place == Place::Window ? SDLK_RETURN : SDLK_ESCAPE);
            break;
        case SDL_GAMEPAD_BUTTON_BACK: press_key(SDLK_J); break;
        case SDL_GAMEPAD_BUTTON_LEFT_SHOULDER: press_key(SDLK_LEFTBRACKET); break;
        case SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER: press_key(SDLK_RIGHTBRACKET); break;
        case SDL_GAMEPAD_BUTTON_LEFT_STICK: press_key(SDLK_T); break;
        case SDL_GAMEPAD_BUTTON_RIGHT_STICK: press_key(SDLK_L); break;
        case LeftTrigger: press_key(SDLK_E); break;
        case RightTrigger: press_key(SDLK_K); break;
        default: break;
    }
}

// --------------------------------------------------------------------------------- Drawing

void Gamepad::draw(Ui& ui) const {
    if (!ui.by_gamepad()) {
        return;
    }
    constexpr SDL_Color black{0, 0, 0, 255};
    constexpr SDL_Color gold{255, 215, 80, 255};
    if (const Target* const target = target_at(ui.targets(), at_)) {
        const SDL_FRect& area = target->area;
        if (target->attracts) {
            ui.canvas().frame({area.x - 2, area.y - 2, area.w + 4, area.h + 4}, black);
            ui.canvas().frame({area.x - 1, area.y - 1, area.w + 2, area.h + 2}, gold);
        }
    }
    // An arrow: how far each of its rows goes to the right.
    constexpr int rows[]{1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 7, 4, 3, 2, 1};
    for (int row = 0; row < static_cast<int>(std::size(rows)); ++row) {
        const auto width = static_cast<float>(rows[row]);
        const float y = at_.y + static_cast<float>(row);
        ui.canvas().fill({at_.x - 1, y, width + 2, 1}, black);
        if (width > 1) {
            ui.canvas().fill({at_.x, y, width - 1, 1}, {255, 255, 255, 255});
        }
    }
}

}  // namespace ors::app
