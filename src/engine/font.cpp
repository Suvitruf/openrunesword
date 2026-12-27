#include "engine/font.h"

#include <algorithm>
#include <cmath>
#include <utility>

#include "core/log.h"

namespace ors::engine {
namespace {

constexpr int page_size = 512;

/// The letter in white with an outline around it. The colour is applied when drawing,
/// and a black outline stays black.
Picture with_outline(const SDL_Surface& letter, int thickness, SDL_Color outline) {
    Picture result(letter.w + 2 * thickness, letter.h + 2 * thickness);
    const auto coverage = [&](int x, int y) {
        if (x < 0 || y < 0 || x >= letter.w || y >= letter.h) {
            return 0;
        }
        const auto* row = static_cast<const Uint8*>(letter.pixels) + y * letter.pitch;
        return static_cast<int>(row[x * 4 + 3]);
    };
    for (int y = 0; y < result.height(); ++y) {
        for (int x = 0; x < result.width(); ++x) {
            const int inside = coverage(x - thickness, y - thickness);
            int around = inside;
            for (int dy = -thickness; dy <= thickness && around < 255; ++dy) {
                for (int dx = -thickness; dx <= thickness; ++dx) {
                    around = std::max(around, coverage(x - thickness + dx, y - thickness + dy));
                }
            }
            around = around * outline.a / 255;
            const int alpha = std::max(inside, around);
            if (alpha == 0) {
                continue;
            }
            const auto mix = [&](Uint8 colour) {
                return static_cast<Uint8>((255 * inside + colour * (alpha - inside)) / alpha);
            };
            result.at(x, y) = {mix(outline.r), mix(outline.g), mix(outline.b),
                               static_cast<Uint8>(alpha)};
        }
    }
    return result;
}

}  // namespace

PictureFont::PictureFont(const Texture& sheet, const std::vector<Letter>& letters, float space,
                         float height, float line_step) {
    height_ = height;
    line_step_ = line_step;
    glyphs_[U' '] = {.advance = space};
    for (const auto& [character, source] : letters) {
        glyphs_[character] = {.texture = sheet.get(),
                              .source = source,
                              .place = {0, 0, source.w, source.h},
                              .advance = source.w};
    }
}

const Glyph* PictureFont::glyph(char32_t character) {
    const auto found = glyphs_.find(character);
    return found == glyphs_.end() ? nullptr : &found->second;
}

std::unique_ptr<TtfFont> TtfFont::create(SDL_Renderer* renderer,
                                         std::shared_ptr<const std::string> file,
                                         const Options& options, int pixels_per_unit) {
    std::unique_ptr<TtfFont> font(new TtfFont(renderer, std::move(file), options, pixels_per_unit));
    return font->font_ != nullptr ? std::move(font) : nullptr;
}

TtfFont::TtfFont(SDL_Renderer* renderer, std::shared_ptr<const std::string> file,
                 const Options& options, int pixels_per_unit)
    : renderer_(renderer),
      file_(std::move(file)),
      options_(options),
      pixels_per_unit_(static_cast<float>(pixels_per_unit)) {
    height_ = options.height;
    line_step_ = options.line_step;
    if (TTF_Init()) {  // calls are counted, the destructor has the pair
        font_ = TTF_OpenFontIO(SDL_IOFromConstMem(file_->data(), file_->size()), true,
                               options.size * pixels_per_unit_);
    }
}

TtfFont::~TtfFont() {
    TTF_CloseFont(font_);
    TTF_Quit();
}

bool TtfFont::has(char32_t character) const { return TTF_FontHasGlyph(font_, character); }

float TtfFont::kerning(char32_t left, char32_t right) {
    int pixels = 0;
    TTF_GetGlyphKerning(font_, left, right, &pixels);
    return static_cast<float>(pixels) / pixels_per_unit_;
}

const Glyph* TtfFont::glyph(char32_t character) {
    const auto found = glyphs_.find(character);
    if (found != glyphs_.end()) {
        return &found->second;
    }
    if (!has(character)) {
        return nullptr;
    }
    Glyph& added = glyphs_[character];
    add_glyph(character, added);
    return &added;
}

std::optional<SDL_Rect> TtfFont::find_place(int width, int height) {
    if (width > page_size || height > page_size) {
        return std::nullopt;
    }
    if (next_place_.x + width > page_size) {
        next_place_ = {0, next_place_.y + row_height_};
        row_height_ = 0;
    }
    if (pages_.empty() || next_place_.y + height > page_size) {
        SdlPtr<SDL_Texture> page(SDL_CreateTexture(renderer_, SDL_PIXELFORMAT_RGBA32,
                                                   SDL_TEXTUREACCESS_STATIC, page_size, page_size));
        if (!page) {
            return std::nullopt;
        }
        SDL_SetTextureBlendMode(page.get(), SDL_BLENDMODE_BLEND);
        SDL_SetTextureScaleMode(page.get(), SDL_SCALEMODE_NEAREST);
        const Picture empty(page_size, page_size);
        SDL_UpdateTexture(page.get(), nullptr, empty.pixels().data(),
                          page_size * static_cast<int>(sizeof(SDL_Color)));
        pages_.push_back(std::move(page));
        next_place_ = {};
        row_height_ = 0;
    }
    const SDL_Rect place{next_place_.x, next_place_.y, width, height};
    next_place_.x += width;
    row_height_ = std::max(row_height_, height);
    return place;
}

void TtfFont::add_glyph(char32_t character, Glyph& glyph) {
    int min_x = 0;
    int max_x = 0;
    int max_y = 0;
    int advance = 0;
    TTF_GetGlyphMetrics(font_, character, &min_x, &max_x, nullptr, &max_y, &advance);
    glyph.advance = static_cast<float>(advance) / pixels_per_unit_;
    if (max_x <= min_x) {
        return;  // a space
    }
    const SdlPtr<SDL_Surface> image(TTF_GetGlyphImage(font_, character, nullptr));
    const SdlPtr<SDL_Surface> letter(image ? SDL_ConvertSurface(image.get(), SDL_PIXELFORMAT_RGBA32)
                                           : nullptr);
    if (!letter) {
        core::log_error("Cannot draw the letter {}: {}", static_cast<unsigned>(character),
                        SDL_GetError());
        return;
    }
    const int thickness =
        options_.outline.a == 0 ? 0 : std::max(1, static_cast<int>(pixels_per_unit_));
    const Picture picture = with_outline(*letter, thickness, options_.outline);
    const auto place = find_place(picture.width(), picture.height());
    if (!place || !SDL_UpdateTexture(pages_.back().get(), &*place, picture.pixels().data(),
                                     picture.width() * static_cast<int>(sizeof(SDL_Color)))) {
        core::log_error("No place for the letter {}: {}", static_cast<unsigned>(character),
                        SDL_GetError());
        return;
    }
    glyph.texture = pages_.back().get();
    SDL_RectToFRect(&*place, &glyph.source);
    glyph.place = {static_cast<float>(min_x - thickness) / pixels_per_unit_,
                   options_.baseline - static_cast<float>(max_y + thickness) / pixels_per_unit_,
                   glyph.source.w / pixels_per_unit_, glyph.source.h / pixels_per_unit_};
}

}  // namespace ors::engine
