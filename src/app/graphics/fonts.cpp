#include "app/graphics/fonts.h"

#include <algorithm>
#include <cstddef>
#include <span>
#include <utility>
#include <vector>

#include "app/graphics/original_letters.h"
#include "core/log.h"
#include "engine/storage.h"

namespace ors::app {
namespace {

std::size_t number(TextStyle style) {
    return static_cast<std::size_t>(style.face) * 4 + static_cast<std::size_t>(style.ink);
}

/// Fonts.bmp has a block of letters for every colour and a mask for every face.
/// 2004:Dt_Main.frm:6530
struct Block {
    int top;
    int mask_top;
    int height;
};
Block block_of(TextStyle style) {
    const int ink = static_cast<int>(style.ink);
    switch (style.face) {
        case Face::Small: return {0, 20, 20};
        case Face::Noxious: return {40 + 42 * ink, 208, 42};
        case Face::Elixir: return {250 + 28 * ink, 362, 28};
        case Face::Large: return {390, 408, 18};
        case Face::Touch: break;
    }
    return {};
}

struct Metrics {
    std::span<const OriginalLetter> letters;
    float space;
    float height;
    float line_gap;
    // The TTF font that takes the place of the old one: its capitals are as high.
    float ttf_size;
    float baseline;
};
Metrics metrics_of(Face face) {
    switch (face) {
        case Face::Small: return {small_letters, 6, 10, 1, 11.5F, 9};
        case Face::Noxious: return {noxious_letters, 6, 14, 2, 14, 11};
        case Face::Elixir: return {elixir_letters, 8, 14, 2, 14, 12};
        case Face::Large: return {large_letters, 17, 18, 2, 24, 17};
        case Face::Touch: return {{}, 8, 22, 2, 20, 17};
    }
    return {};
}

SDL_Color colour_of(Ink ink) {
    switch (ink) {
        case Ink::White: return {252, 252, 252, 255};
        case Ink::Gold: return {252, 244, 150, 255};
        case Ink::Grey: return {156, 156, 152, 255};
        case Ink::Black: return {20, 14, 8, 255};
    }
    return {};
}

std::shared_ptr<const std::string> read_font(std::string_view name) {
    auto file = engine::read_asset(name);
    if (!file) {
        core::log_error("Cannot read {}: {}", name, SDL_GetError());
    }
    return std::make_shared<const std::string>(std::move(file).value_or(std::string{}));
}

}  // namespace

Fonts::Fonts(SDL_Renderer* renderer, l10n::Language language)
    : renderer_(renderer),
      language_(language),
      text_file_(read_font("fonts/PTSerif-Regular.ttf")),
      title_file_(read_font("fonts/Philosopher-Bold.ttf")) {}

void Fonts::set_letters(const engine::Picture& picture) {
    for (auto& font : old_fonts_) {
        font.reset();
    }
    letters_ = {};
    if (picture.empty()) {
        return;
    }
    // Colours and masks are merged into one picture, blocks keep their places.
    engine::Picture sheet(picture.width(), picture.height());
    std::vector<std::pair<TextStyle, Block>> blocks;
    for (const Face face : {Face::Small, Face::Noxious, Face::Elixir, Face::Large}) {
        const bool has_inks = face == Face::Noxious || face == Face::Elixir;
        for (int ink = 0; ink < (has_inks ? 4 : 1); ++ink) {
            const TextStyle style{face, static_cast<Ink>(ink)};
            const Block block = block_of(style);
            blocks.emplace_back(style, block);
            const auto part = [&](int top) {
                return engine::cut(picture, {0, top, picture.width(), block.height});
            };
            engine::put(sheet, engine::masked(part(block.top), part(block.mask_top)), 0, block.top);
        }
    }
    letters_ = engine::Texture(renderer_, sheet);

    for (const auto& [style, block] : blocks) {
        const Metrics metrics = metrics_of(style.face);
        std::vector<engine::PictureFont::Letter> letters;
        for (const OriginalLetter& letter : metrics.letters) {
            letters.push_back(
                {static_cast<char32_t>(letter.character),
                 {static_cast<float>(letter.x), static_cast<float>(block.top + letter.y),
                  static_cast<float>(letter.width), metrics.height}});
        }
        old_fonts_[number(style)] = std::make_unique<engine::PictureFont>(
            letters_, letters, metrics.space, metrics.height, metrics.height + metrics.line_gap);
    }
}

std::unique_ptr<engine::Font> Fonts::open(const std::shared_ptr<const std::string>& file,
                                          const engine::TtfFont::Options& options) {
    if (auto font = engine::TtfFont::create(renderer_, file, options, pixels_per_unit_)) {
        return font;
    }
    core::log_error("Cannot open a font: {}", SDL_GetError());
    return std::make_unique<engine::PictureFont>(
        engine::Texture{}, std::vector<engine::PictureFont::Letter>{}, options.height / 2,
        options.height, options.line_step);
}

engine::Font& Fonts::menu(SDL_Color colour) {
    const Uint32 key = static_cast<Uint32>(colour.r) << 16 | static_cast<Uint32>(colour.g) << 8 |
                       static_cast<Uint32>(colour.b);
    auto& font = new_fonts_[pixels_per_unit_].menu[key];
    if (!font) {
        font = open(title_file_, {.size = 34,
                                  .height = 39,
                                  .line_step = 39,
                                  .baseline = 26,
                                  .colour = colour,
                                  .outline = {20, 12, 4, 255}});
    }
    return *font;
}

engine::Font& Fonts::new_font(TextStyle style) {
    auto& font = new_fonts_[pixels_per_unit_].by_style[number(style)];
    if (!font) {
        const Metrics metrics = metrics_of(style.face);
        const bool is_title = style.face != Face::Small && style.face != Face::Noxious;
        engine::TtfFont::Options options;
        options.size = metrics.ttf_size;
        options.height = metrics.height;
        options.line_step = metrics.height + metrics.line_gap;
        options.baseline = metrics.baseline;
        options.colour = colour_of(style.ink);
        if (style.ink == Ink::Black) {
            options.outline.a = 0;
        }
        font = open(is_title ? title_file_ : text_file_, options);
    }
    return *font;
}

engine::Font& Fonts::font(TextStyle style, std::string_view text) {
    // The old font has no letters of other languages and no signs like "/". Small and Large have
    // no colours there.
    const auto& old_font = old_fonts_[number(style)];
    const bool is_enough =
        old_font && language_ == l10n::Language::English &&
        std::all_of(text.begin(), text.end(), [&](char character) {
            const auto code = static_cast<unsigned char>(character);
            return code <= ' ' || (code < 0x80 && old_font->has(static_cast<char32_t>(code)));
        });
    return is_enough ? *old_font : new_font(style);
}

float Fonts::draw(engine::Canvas& canvas, TextStyle style, std::string_view text,
                  const SDL_FRect& area, engine::Align align) {
    return engine::draw_text(canvas, font(style, text), text, area, align);
}

}  // namespace ors::app
