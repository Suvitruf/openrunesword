#include "engine/view.h"

#include <algorithm>
#include <cmath>

namespace ors::engine {

View::View(SDL_Point screen)
    : screen_{static_cast<float>(screen.x), static_cast<float>(screen.y)},
      window_(screen_),
      now_{{screen_.x / 2, screen_.y / 2}, 1},
      wanted_(now_) {}

float View::smallest_scale() const {
    return std::min(window_.x / screen_.x, window_.y / screen_.y);
}

bool View::is_close() const { return now_.scale > smallest_scale() * 1.001F; }

bool View::has_arrived() const {
    return now_.scale == wanted_.scale && now_.centre.x == wanted_.centre.x &&
           now_.centre.y == wanted_.centre.y;
}

void View::set_window(SDL_Point size, int margin) {
    if (size.x <= 2 * margin || size.y <= 0) {
        return;  // it is hidden or has no place yet
    }
    const SDL_FPoint before = window_;
    margin_ = static_cast<float>(margin);
    window_ = {static_cast<float>(size.x) - 2 * margin_, static_cast<float>(size.y)};
    if (window_.x != before.x || window_.y != before.y) {
        look_at_all();
        now_ = wanted_;
    }
}

SDL_FRect View::whole() const {
    const float scale = smallest_scale();
    const float width = window_.x / scale;
    const float height = window_.y / scale;
    return {(screen_.x - width) / 2, (screen_.y - height) / 2, width, height};
}

SDL_FRect View::visible() const {
    const float width = window_.x / now_.scale;
    const float height = window_.y / now_.scale;
    return {now_.centre.x - width / 2, now_.centre.y - height / 2, width, height};
}

SDL_FPoint View::to_screen(SDL_FPoint pixel) const {
    return {now_.centre.x + (pixel.x - middle().x) / now_.scale,
            now_.centre.y + (pixel.y - middle().y) / now_.scale};
}

SDL_FPoint View::to_window(SDL_FPoint point) const {
    return {middle().x + (point.x - now_.centre.x) * now_.scale,
            middle().y + (point.y - now_.centre.y) * now_.scale};
}

View::Place View::within_limits(Place place) const {
    constexpr float closest = 4;
    const float smallest = smallest_scale();
    place.scale = std::clamp(place.scale, smallest, smallest * closest);
    const SDL_FRect all = whole();
    const float half_width = window_.x / place.scale / 2;
    const float half_height = window_.y / place.scale / 2;
    // min and max and not clamp: when everything is visible, both limits are the same place, and
    // they may differ by a rounding error.
    place.centre.x =
        std::max(std::min(place.centre.x, all.x + all.w - half_width), all.x + half_width);
    const float lowest = all.y + all.h - half_height * (1 - 2 * covered_);
    place.centre.y = std::max(std::min(place.centre.y, lowest), all.y + half_height);
    return place;
}

void View::look_at(const SDL_FRect& area, float largest_scale) {
    const float height = window_.y * (1 - covered_);
    const float scale =
        std::max(std::min({window_.x / area.w, height / area.h, largest_scale}), smallest_scale());
    const float below = window_.y * covered_ / scale;
    wanted_ = within_limits({{area.x + area.w / 2, area.y + (area.h + below) / 2}, scale});
}

void View::look_at_all() { wanted_ = within_limits({{screen_.x / 2, screen_.y / 2}, 0}); }

void View::pinch(SDL_FPoint from, SDL_FPoint to, float times) {
    const SDL_FPoint touched = to_screen(from);
    Place place = within_limits({now_.centre, now_.scale * times});
    place.centre = {touched.x - (to.x - middle().x) / place.scale,
                    touched.y - (to.y - middle().y) / place.scale};
    now_ = within_limits(place);
    wanted_ = now_;
}

void View::glide(double seconds) {
    constexpr double speed = 14;  // a part of the way per second
    const auto part = static_cast<float>(std::min(1.0, seconds * speed));
    now_.centre.x += (wanted_.centre.x - now_.centre.x) * part;
    now_.centre.y += (wanted_.centre.y - now_.centre.y) * part;
    now_.scale += (wanted_.scale - now_.scale) * part;
    if (std::fabs(wanted_.scale / now_.scale - 1) < 0.002F &&
        std::hypot(wanted_.centre.x - now_.centre.x, wanted_.centre.y - now_.centre.y) < 0.5F) {
        now_ = wanted_;
    }
}

}  // namespace ors::engine
