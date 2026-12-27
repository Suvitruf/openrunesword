#include "app/battle/flying_effect.h"

#include <algorithm>
#include <cmath>
#include <cstddef>

namespace ors::app {
namespace {

using Style = core::Effect::Style;

/// The original showed the steps as fast as a computer of 2004 could draw them, its own pauses
/// were shorter than a hundredth of a second. These times are chosen by eye.
double duration_of(Style style, int slowness, float distance, int frames) {
    constexpr double shortest = 0.25;
    const auto speed = static_cast<std::size_t>(slowness);
    double seconds = 0;
    switch (style) {
        case Style::Fling: {
            constexpr double units_in_second[]{900, 600, 350};
            seconds = distance / units_in_second[speed];
            break;
        }
        case Style::Stream:
        case Style::Fall: {
            constexpr double units_in_second[]{700, 450, 250};
            seconds = distance / units_in_second[speed];
            break;
        }
        case Style::FlashHere:
        case Style::FlashThere: {
            constexpr double seconds_of_frame[]{0.05, 0.08, 0.12};
            seconds = frames * seconds_of_frame[speed];
            break;
        }
    }
    return std::max(seconds, shortest);
}

}  // namespace

// 2004:Dt_Main.frm:9341
FlyingEffect::FlyingEffect(const engine::Texture& film, const core::Effect& effect,
                           const Path& path, double pace)
    : film_(film),
      style_(effect.style),
      frames_(std::max(effect.frames, 1)),
      width_(std::floor(film.width() / static_cast<float>(frames_))),
      path_(path) {
    if (width_ < 1) {
        return;
    }
    const float distance = std::hypot(path.to.x - path.from.x, path.to.y - path.from.y);
    const int widths = static_cast<int>(std::lround(distance / width_));
    prints_ = std::max(widths * 2, 1) * (style_ == Style::Fall ? effect.slowness + 1 : 2);
    duration_ = duration_of(style_, effect.slowness, distance, frames_) * pace;
}

void FlyingEffect::draw(Ui& ui) {
    seconds_ += ui.seconds();
    if (is_over()) {
        return;
    }
    const double part = seconds_ / duration_;
    switch (style_) {
        case Style::Fling: {
            constexpr double seconds_of_frame = 0.05;
            draw_frame(ui, static_cast<int>(seconds_ / seconds_of_frame) % frames_, part);
            break;
        }
        case Style::Stream:
        case Style::Fall:
            for (int i = 0; i <= static_cast<int>(part * (prints_ + 1)); ++i) {
                draw_frame(ui, (i + 1) % frames_, static_cast<double>(i) / prints_);
            }
            break;
        case Style::FlashHere: draw_frame(ui, static_cast<int>(part * frames_), 0); break;
        case Style::FlashThere: draw_frame(ui, static_cast<int>(part * frames_), 1); break;
    }
}

void FlyingEffect::draw_frame(Ui& ui, int frame, double way) const {
    const auto part = static_cast<float>(way);
    const float height = film_.height();
    const float x = path_.from.x + (path_.to.x - path_.from.x) * part - width_ / 2;
    const float y = path_.from.y + (path_.to.y - path_.from.y) * part - height / 2;
    ui.canvas().draw(film_, {static_cast<float>(frame) * width_, 0, width_, height},
                     {std::floor(x), std::floor(y), width_, height},
                     path_.to_the_left ? SDL_FLIP_HORIZONTAL : SDL_FLIP_NONE);
}

}  // namespace ors::app
