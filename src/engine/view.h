// Which part of the logical screen the window shows.
#pragma once

#include <SDL3/SDL.h>

namespace ors::engine {

/// The logical screen is as large as the window allows. A window of another shape has free room
/// on two sides of it. On a small display a part of the screen can come closer.
class View {
public:
    explicit View(SDL_Point screen);

    /// In pixels. Strips of this width on the left and on the right are left alone: the camera of
    /// a phone may be there, and fingers that slide from the edge mean something to the system.
    void set_window(SDL_Point size, int margin = 0);
    /// Without the strips.
    SDL_FPoint window() const { return window_; }
    /// The lower part of the window is under something else, from 0 to 1. What the player looks
    /// at comes above it.
    void cover_below(float part) { covered_ = part; }

    /// The logical screen and the free room around it, when nothing has come closer.
    SDL_FRect whole() const;
    /// What is in the window now.
    SDL_FRect visible() const;
    /// Pixels in one unit of the logical screen.
    float scale() const { return now_.scale; }
    /// The same when the view has come to its place.
    float wanted_scale() const { return wanted_.scale; }
    float smallest_scale() const;
    bool is_close() const;
    bool has_arrived() const;

    SDL_FPoint to_screen(SDL_FPoint pixel) const;
    SDL_FPoint to_window(SDL_FPoint point) const;

    /// The area fills the window, unless a unit gets more pixels than that. The view goes there
    /// step by step, see `glide`.
    void look_at(const SDL_FRect& area, float largest_scale);
    void look_at_all();
    /// Two fingers were around `from` and are around `to` now. What they touch goes with them.
    void pinch(SDL_FPoint from, SDL_FPoint to, float times);
    void glide(double seconds);

private:
    struct Place {
        SDL_FPoint centre;  // on the logical screen
        float scale = 1;
    };
    Place within_limits(Place place) const;

    /// Of the window, in pixels.
    SDL_FPoint middle() const { return {margin_ + window_.x / 2, window_.y / 2}; }

    SDL_FPoint screen_;
    SDL_FPoint window_;
    float margin_ = 0;
    float covered_ = 0;
    Place now_;
    Place wanted_;
};

}  // namespace ors::engine
