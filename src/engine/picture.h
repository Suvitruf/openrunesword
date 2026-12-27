// Pictures in memory: reading them and the changes that games make before drawing.
#pragma once

#include <SDL3/SDL.h>

#include <cstddef>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace ors::engine {

/// 32 bits per pixel, rows from top to bottom.
class Picture {
public:
    Picture() = default;
    Picture(int width, int height, SDL_Color colour = {});

    int width() const { return width_; }
    int height() const { return height_; }
    bool empty() const { return pixels_.empty(); }

    SDL_Color& at(int x, int y) { return pixels_[index(x, y)]; }
    const SDL_Color& at(int x, int y) const { return pixels_[index(x, y)]; }
    const std::vector<SDL_Color>& pixels() const { return pixels_; }
    std::vector<SDL_Color>& pixels() { return pixels_; }

private:
    std::size_t index(int x, int y) const {
        return static_cast<std::size_t>(y) * static_cast<std::size_t>(width_) +
               static_cast<std::size_t>(x);
    }

    int width_ = 0;
    int height_ = 0;
    std::vector<SDL_Color> pixels_;
};

enum class Background {
    Keep,
    Transparent,  // every pixel with the colour of the bottom left one disappears
};

/// Nothing if there is no surface or its colours cannot be read.
std::optional<Picture> to_picture(SDL_Surface* source);

/// Reads a BMP, PNG, JPG or the first frame of a GIF. On failure returns nothing, SDL_GetError()
/// has the reason.
std::optional<Picture> read_picture(std::string_view bytes, Background background);
/// A PNG file, empty on failure.
std::string to_png(const Picture& picture);

/// Left and right are swapped.
Picture mirrored(const Picture& picture);

/// Every new pixel is a copy of one old pixel, colours are not mixed.
Picture scaled(const Picture& picture, int width, int height);

/// Every new pixel is the mean of the old ones in its place. For pictures that become smaller.
Picture shrunk(const Picture& picture, int width, int height);
inline Picture halved(const Picture& picture) {
    return shrunk(picture, picture.width() / 2, picture.height() / 2);
}

/// Paints the visible pixels that touch the transparent ones, so the size does not change.
Picture outlined(const Picture& picture, SDL_Color colour);

/// Joins a colour picture with its mask, as Windows did it: black pixels of the mask are visible.
Picture masked(const Picture& colours, const Picture& mask);

/// The part inside the rectangle. What lies outside the picture is transparent.
Picture cut(const Picture& picture, const SDL_Rect& part);

/// Puts one picture over another, transparent pixels do not change anything.
void put(Picture& target, const Picture& picture, int left, int top);

}  // namespace ors::engine
