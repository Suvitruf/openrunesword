#include "engine/picture.h"

#include <SDL3_image/SDL_image.h>

#include <algorithm>
#include <cstdint>
#include <cstring>

#include "engine/sdl_ptr.h"

namespace ors::engine {
namespace {

bool same_colour(SDL_Color a, SDL_Color b) { return a.r == b.r && a.g == b.g && a.b == b.b; }

/// SDL itself knows BMP and PNG.
SDL_Surface* load(std::string_view bytes) {
    SDL_IOStream* const stream = SDL_IOFromConstMem(bytes.data(), bytes.size());
    if (stream == nullptr) {
        return nullptr;
    }
    return IMG_isJPG(stream) || IMG_isGIF(stream) ? IMG_Load_IO(stream, true)
                                                  : SDL_LoadSurface_IO(stream, true);
}

/// A BMP of 256 colours may name only some of them. If its points have others too, SDL refuses the
/// whole picture, as "EPH MYTHOS DARK I.bmp" of 2.6.x. The original has something nearly black
/// there: it reads 256 colours in any case (Bitmaps.bas:213). Here all the colours have names, the
/// new ones are black. Empty if the bytes are something else.
std::string with_whole_palette(std::string_view bytes) {
    constexpr std::size_t offset_place = 10;  // of the first point
    constexpr std::size_t header_place = 14;
    constexpr std::size_t bits_place = 28;
    constexpr std::size_t count_place = 46;
    constexpr std::uint32_t all = 256;
    const auto number = [&](std::size_t place) {
        std::uint32_t value = 0;
        std::memcpy(&value, bytes.data() + place, sizeof value);
        return SDL_Swap32LE(value);
    };
    if (bytes.size() < count_place + sizeof(std::uint32_t) || !bytes.starts_with("BM") ||
        (number(bits_place) & 0xFFFFU) != 8) {
        return {};
    }
    const std::uint32_t count = number(count_place);
    if (count == 0 || count >= all) {
        return {};
    }
    const std::size_t end = std::size_t{number(header_place)} + header_place + count * 4;
    if (end > bytes.size()) {
        return {};
    }
    const std::uint32_t missing = (all - count) * 4;
    std::string whole(bytes);
    whole.insert(end, missing, '\0');
    const auto put = [&](std::size_t place, std::uint32_t value) {
        value = SDL_Swap32LE(value);
        std::memcpy(whole.data() + place, &value, sizeof value);
    };
    put(offset_place, number(offset_place) + missing);
    put(count_place, all);
    return whole;
}

}  // namespace

Picture::Picture(int width, int height, SDL_Color colour)
    : width_(std::max(width, 0)),
      height_(std::max(height, 0)),
      pixels_(static_cast<std::size_t>(width_) * static_cast<std::size_t>(height_), colour) {}

std::optional<Picture> to_picture(SDL_Surface* source) {
    if (source == nullptr) {
        return std::nullopt;
    }
    const SdlPtr<SDL_Surface> surface(SDL_ConvertSurface(source, SDL_PIXELFORMAT_RGBA32));
    if (!surface) {
        return std::nullopt;
    }
    Picture picture(surface->w, surface->h);
    const auto* row = static_cast<const std::uint8_t*>(surface->pixels);
    for (int y = 0; y < picture.height(); ++y, row += surface->pitch) {
        std::memcpy(&picture.at(0, y), row,
                    static_cast<std::size_t>(picture.width()) * sizeof(SDL_Color));
    }
    return picture;
}

std::optional<Picture> read_picture(std::string_view bytes, Background background) {
    SdlPtr<SDL_Surface> loaded(load(bytes));
    if (!loaded) {
        if (const std::string whole = with_whole_palette(bytes); !whole.empty()) {
            loaded.reset(load(whole));
        }
    }
    std::optional<Picture> picture = to_picture(loaded.get());
    if (picture && background == Background::Transparent && !picture->empty()) {
        const SDL_Color transparent = picture->at(0, picture->height() - 1);
        for (SDL_Color& pixel : picture->pixels()) {
            if (same_colour(pixel, transparent)) {
                pixel = {};
            }
        }
    }
    return picture;
}

std::string to_png(const Picture& picture) {
    Picture copy = picture;  // SDL wants pixels that it could change
    const SdlPtr<SDL_Surface> surface(SDL_CreateSurfaceFrom(
        copy.width(), copy.height(), SDL_PIXELFORMAT_RGBA32, copy.pixels().data(),
        copy.width() * static_cast<int>(sizeof(SDL_Color))));
    SDL_IOStream* stream = SDL_IOFromDynamicMem();
    std::string bytes;
    if (surface && stream != nullptr && SDL_SavePNG_IO(surface.get(), stream, false)) {
        const Sint64 size = SDL_GetIOSize(stream);
        const void* data = SDL_GetPointerProperty(
            SDL_GetIOProperties(stream), SDL_PROP_IOSTREAM_DYNAMIC_MEMORY_POINTER, nullptr);
        if (data != nullptr && size > 0) {
            bytes.assign(static_cast<const char*>(data), static_cast<std::size_t>(size));
        }
    }
    SDL_CloseIO(stream);
    return bytes;
}

Picture mirrored(const Picture& picture) {
    Picture result(picture.width(), picture.height());
    for (int y = 0; y < picture.height(); ++y) {
        for (int x = 0; x < picture.width(); ++x) {
            result.at(picture.width() - 1 - x, y) = picture.at(x, y);
        }
    }
    return result;
}

Picture scaled(const Picture& picture, int width, int height) {
    if (picture.empty()) {
        return Picture(width, height);
    }
    Picture result(width, height);
    for (int y = 0; y < result.height(); ++y) {
        const int from_y = (2 * y + 1) * picture.height() / (2 * result.height());
        for (int x = 0; x < result.width(); ++x) {
            const int from_x = (2 * x + 1) * picture.width() / (2 * result.width());
            result.at(x, y) = picture.at(from_x, from_y);
        }
    }
    return result;
}

Picture shrunk(const Picture& picture, int width, int height) {
    Picture result(width, height);
    for (int y = 0; y < result.height(); ++y) {
        const int top = y * picture.height() / result.height();
        const int bottom = (y + 1) * picture.height() / result.height();
        for (int x = 0; x < result.width(); ++x) {
            const int left = x * picture.width() / result.width();
            const int right = (x + 1) * picture.width() / result.width();
            // Transparent pixels have no colour of their own, only the visible ones count.
            int red = 0;
            int green = 0;
            int blue = 0;
            int alpha = 0;
            for (int from_y = top; from_y < bottom; ++from_y) {
                for (int from_x = left; from_x < right; ++from_x) {
                    const SDL_Color pixel = picture.at(from_x, from_y);
                    red += pixel.r * pixel.a;
                    green += pixel.g * pixel.a;
                    blue += pixel.b * pixel.a;
                    alpha += pixel.a;
                }
            }
            if (alpha > 0) {
                const int count = (right - left) * (bottom - top);
                result.at(x, y) = {
                    static_cast<Uint8>(red / alpha), static_cast<Uint8>(green / alpha),
                    static_cast<Uint8>(blue / alpha), static_cast<Uint8>(alpha / count)};
            }
        }
    }
    return result;
}

Picture outlined(const Picture& picture, SDL_Color colour) {
    const auto is_hole = [&](int x, int y) {
        return x >= 0 && y >= 0 && x < picture.width() && y < picture.height() &&
               picture.at(x, y).a == 0;
    };
    Picture result = picture;
    for (int y = 0; y < picture.height(); ++y) {
        for (int x = 0; x < picture.width(); ++x) {
            if (picture.at(x, y).a != 0 && (is_hole(x + 1, y) || is_hole(x, y - 1) ||
                                            is_hole(x, y + 1) || is_hole(x - 1, y))) {
                result.at(x, y) = colour;
            }
        }
    }
    return result;
}

Picture masked(const Picture& colours, const Picture& mask) {
    Picture result = colours;
    for (int y = 0; y < result.height(); ++y) {
        for (int x = 0; x < result.width(); ++x) {
            const bool inside = x < mask.width() && y < mask.height();
            const SDL_Color pixel = inside ? mask.at(x, y) : SDL_Color{255, 255, 255, 255};
            if (pixel.r + pixel.g + pixel.b >= 3 * 128) {
                result.at(x, y) = {};
            }
        }
    }
    return result;
}

Picture cut(const Picture& picture, const SDL_Rect& part) {
    Picture result(part.w, part.h);
    const int first_x = std::max(0, -part.x);
    const int first_y = std::max(0, -part.y);
    const int last_x = std::min(result.width(), picture.width() - part.x);
    const int last_y = std::min(result.height(), picture.height() - part.y);
    for (int y = first_y; y < last_y; ++y) {
        for (int x = first_x; x < last_x; ++x) {
            result.at(x, y) = picture.at(part.x + x, part.y + y);
        }
    }
    return result;
}

void put(Picture& target, const Picture& picture, int left, int top) {
    const int first_x = std::max(0, -left);
    const int first_y = std::max(0, -top);
    const int last_x = std::min(picture.width(), target.width() - left);
    const int last_y = std::min(picture.height(), target.height() - top);
    for (int y = first_y; y < last_y; ++y) {
        for (int x = first_x; x < last_x; ++x) {
            if (picture.at(x, y).a != 0) {
                target.at(left + x, top + y) = picture.at(x, y);
            }
        }
    }
}

}  // namespace ors::engine
