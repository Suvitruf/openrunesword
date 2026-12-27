#include "app/graphics/blank_menu.h"

#include <algorithm>
#include <cstddef>
#include <cstdlib>
#include <vector>

#include "core/vb.h"

namespace ors::app {
namespace {

/// Marks some pixels of a picture.
class Marks {
public:
    Marks(int width, int height)
        : width_(width),
          height_(height),
          marks_(static_cast<std::size_t>(width) * static_cast<std::size_t>(height)) {}

    bool at(int x, int y) const {
        return x >= 0 && y >= 0 && x < width_ && y < height_ && marks_[index(x, y)] != 0;
    }
    void set(int x, int y) { marks_[index(x, y)] = 1; }

    /// How many are marked in the square of three by three around the pixel.
    int around(int x, int y) const {
        int count = 0;
        for (int dy = -1; dy <= 1; ++dy) {
            for (int dx = -1; dx <= 1; ++dx) {
                count += at(x + dx, y + dy) ? 1 : 0;
            }
        }
        return count;
    }

private:
    std::size_t index(int x, int y) const {
        return static_cast<std::size_t>(y) * static_cast<std::size_t>(width_) +
               static_cast<std::size_t>(x);
    }
    int width_;
    int height_;
    std::vector<char> marks_;
};

template <class Function>
void for_each_pixel(const engine::Picture& picture, Function function) {
    for (int y = 0; y < picture.height(); ++y) {
        for (int x = 0; x < picture.width(); ++x) {
            function(x, y);
        }
    }
}

class AverageColour {
public:
    void add(SDL_Color colour) {
        red_ += colour.r;
        green_ += colour.g;
        blue_ += colour.b;
        ++count_;
    }
    SDL_Color get() const {
        const auto part = [&](int sum) { return static_cast<Uint8>(sum / std::max(count_, 1)); };
        return {part(red_), part(green_), part(blue_), 255};
    }

private:
    int red_ = 0;
    int green_ = 0;
    int blue_ = 0;
    int count_ = 0;
};

}  // namespace

BlankMenu erase_words(const engine::Picture& picture, const engine::Picture& lit) {
    BlankMenu result{.picture = picture};
    if (picture.empty() || lit.width() != picture.width() || lit.height() != picture.height()) {
        return result;
    }
    // Colours of the background differ a little too: both pictures have only 256 of them.
    constexpr int least_difference = 45;
    Marks different(picture.width(), picture.height());
    for_each_pixel(picture, [&](int x, int y) {
        const SDL_Color a = picture.at(x, y);
        const SDL_Color b = lit.at(x, y);
        if (std::max({std::abs(a.r - b.r), std::abs(a.g - b.g), std::abs(a.b - b.b)}) >
            least_difference) {
            different.set(x, y);
        }
    });

    AverageColour colour;
    AverageColour lit_colour;
    constexpr int shadow = 4;
    Marks words(picture.width(), picture.height());
    for_each_pixel(picture, [&](int x, int y) {
        const int around = different.around(x, y);
        if (around == 9) {
            colour.add(picture.at(x, y));
            lit_colour.add(lit.at(x, y));
        }
        if (!different.at(x, y) || around < 5) {
            return;
        }
        for (int v = std::max(y - shadow, 0); v <= std::min(y + shadow, picture.height() - 1);
             ++v) {
            for (int u = std::max(x - shadow, 0); u <= std::min(x + shadow, picture.width() - 1);
                 ++u) {
                words.set(u, v);
            }
        }
    });
    result.colour = colour.get();
    result.lit_colour = lit_colour.get();

    // Every pixel of a word gets the colour of some free pixel that is not far.
    core::vb::Random random(1);
    for_each_pixel(picture, [&](int x, int y) {
        if (!words.at(x, y)) {
            return;
        }
        for (int attempt = 0; attempt < 400; ++attempt) {
            const int reach = 6 + attempt / 4;
            const int u = x - reach + random.below(2 * reach + 1);
            const int v = y - reach / 2 + random.below(reach + 1);
            const bool inside = u >= 0 && v >= 0 && u < picture.width() && v < picture.height();
            if (inside && !words.at(u, v)) {
                result.picture.at(x, y) = picture.at(u, v);
                break;
            }
        }
    });
    return result;
}

}  // namespace ors::app
