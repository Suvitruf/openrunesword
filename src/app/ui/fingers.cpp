#include "app/ui/fingers.h"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <utility>

namespace ors::app {
namespace {

float distance(SDL_FPoint a, SDL_FPoint b) { return std::hypot(a.x - b.x, a.y - b.y); }
SDL_FPoint middle(SDL_FPoint a, SDL_FPoint b) { return {(a.x + b.x) / 2, (a.y + b.y) / 2}; }

}  // namespace

void Fingers::add(const SDL_TouchFingerEvent& event) {
    const SDL_FPoint window = view_.window();
    const SDL_FPoint at{event.x * window.x, event.y * window.y};
    switch (event.type) {
        case SDL_EVENT_FINGER_DOWN: touch({event.fingerID, at}); break;
        case SDL_EVENT_FINGER_MOTION: move(event.fingerID, at); break;
        case SDL_EVENT_FINGER_UP:
            move(event.fingerID, at);
            lift(event.fingerID, event.timestamp);
            break;
        case SDL_EVENT_FINGER_CANCELED: forget(); break;  // the system has taken it for itself
        default: break;
    }
}

void Fingers::forget() {
    if (std::exchange(points_, false)) {
        input_.forget_press();
    }
    fingers_.clear();
}

void Fingers::touch(const Finger& finger) {
    std::erase_if(fingers_, [&](const Finger& other) { return other.id == finger.id; });
    fingers_.push_back(finger);
    if (fingers_.size() == 1) {
        points_ = true;
        input_.touch(view_.to_screen(finger.at));
    } else if (std::exchange(points_, false)) {
        input_.forget_press();
    }
}

void Fingers::move(SDL_FingerID id, SDL_FPoint to) {
    const auto found = std::find_if(fingers_.begin(), fingers_.end(),
                                    [&](const Finger& finger) { return finger.id == id; });
    if (found == fingers_.end() || (found->at.x == to.x && found->at.y == to.y)) {
        return;
    }
    if (points_) {
        found->at = to;
        input_.move_finger(view_.to_screen(to));
        return;
    }
    const auto number = static_cast<std::size_t>(found - fingers_.begin());
    if (fingers_.size() < 2 || number > 1) {
        found->at = to;
        return;
    }
    const SDL_FPoint other = fingers_[1 - number].at;
    constexpr float closest = 20;  // fingers do not come closer, their places are not exact
    const float before = std::max(distance(found->at, other), closest);
    const float after = std::max(distance(to, other), closest);
    view_.pinch(middle(found->at, other), middle(to, other), after / before);
    found->at = to;
}

void Fingers::lift(SDL_FingerID id, Uint64 time) {
    const auto found = std::find_if(fingers_.begin(), fingers_.end(),
                                    [&](const Finger& finger) { return finger.id == id; });
    if (found == fingers_.end()) {
        return;
    }
    if (std::exchange(points_, false)) {
        const float window = std::min(view_.window().x, view_.window().y);
        const bool second = time - last_tap_.time < 400 * SDL_NS_PER_MS &&
                            distance(found->at, last_tap_.at) < window / 12;
        last_tap_ = second ? Tap{outside, 0} : Tap{found->at, time};
        input_.lift_finger(view_.to_screen(found->at), second);
    }
    fingers_.erase(found);
}

}  // namespace ors::app
