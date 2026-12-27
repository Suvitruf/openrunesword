// Drawing on the logical screen.
#pragma once

#include <SDL3/SDL.h>

#include <functional>

#include "engine/picture.h"
#include "engine/sdl_ptr.h"

namespace ors::engine {

/// A picture in the memory of the video card. An empty one draws nothing.
class Texture {
public:
    Texture() = default;
    Texture(SDL_Renderer* renderer, const Picture& picture,
            SDL_ScaleMode scale_mode = SDL_SCALEMODE_NEAREST);

    /// Another picture of the same size.
    void change(const Picture& picture);

    SDL_Texture* get() const { return texture_.get(); }
    float width() const { return width_; }
    float height() const { return height_; }
    explicit operator bool() const { return texture_ != nullptr; }

private:
    SdlPtr<SDL_Texture> texture_;
    float width_ = 0;
    float height_ = 0;
};

/// All coordinates are those of the logical screen. One unit of it may be several pixels.
class Canvas {
public:
    /// The area is what will be seen of the logical screen, in whole units. A blind canvas draws
    /// nothing: a test that plays the game does not look at every frame.
    Canvas(SDL_Renderer* renderer, int pixels_per_unit, const SDL_FRect& area, bool blind = false)
        : renderer_(renderer), pixels_per_unit_(pixels_per_unit), area_(area), blind_(blind) {}

    SDL_Renderer* renderer() const { return renderer_; }
    int pixels_per_unit() const { return pixels_per_unit_; }
    const SDL_FRect& area() const { return area_; }
    bool is_blind() const { return blind_; }

    void draw(const Texture& texture, float x, float y);
    void draw(const Texture& texture, const SDL_FRect& source, const SDL_FRect& target,
              SDL_FlipMode flip = SDL_FLIP_NONE);
    void draw(const Texture& texture, const SDL_FRect& source, float x, float y) {
        draw(texture, source, {x, y, source.w, source.h});
    }
    void draw_letter(SDL_Texture* texture, const SDL_FRect& source, const SDL_FRect& target);

    void fill(const SDL_FRect& area, SDL_Color colour);
    void frame(const SDL_FRect& area, SDL_Color colour);

    /// Nothing is drawn outside the area until the returned object is gone. Areas can be nested.
    class Clip {
    public:
        Clip(SDL_Renderer* renderer, const SDL_FRect& area);
        ~Clip();
        Clip(const Clip&) = delete;
        Clip& operator=(const Clip&) = delete;

    private:
        SDL_Renderer* renderer_;
        SDL_Rect previous_{};
        bool had_previous_ = false;
    };
    [[nodiscard]] Clip clip(const SDL_FRect& area) { return {renderer_, from_corner(area)}; }

private:
    SDL_FRect from_corner(const SDL_FRect& area) const {
        return {area.x - area_.x, area.y - area_.y, area.w, area.h};
    }

    SDL_Renderer* renderer_;
    int pixels_per_unit_;
    SDL_FRect area_;
    bool blind_;
};

/// The area as the function draws it, one pixel for each of the canvas. It does not matter what is
/// on the screen. Slow.
Picture picture_of(const Canvas& canvas, const SDL_FRect& area,
                   const std::function<void(Canvas&)>& draw);

}  // namespace ors::engine
