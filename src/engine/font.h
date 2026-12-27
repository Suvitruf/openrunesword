// Letters. There are two kinds of fonts: letters cut from a picture and TTF files.
#pragma once

#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>

#include <memory>
#include <optional>
#include <string>
#include <unordered_map>
#include <vector>

#include "engine/canvas.h"

namespace ors::engine {

struct Glyph {
    SDL_Texture* texture = nullptr;  // nothing to draw for a space
    SDL_FRect source{};
    SDL_FRect place{};  // relative to the pen and to the top of the line, in logical units
    float advance = 0;
};

/// Sizes are in units of the logical screen.
class Font {
public:
    virtual ~Font() = default;

    virtual bool has(char32_t character) const = 0;

    /// Null if the font has no such character.
    virtual const Glyph* glyph(char32_t character) = 0;

    /// The change of the distance between two letters.
    virtual float kerning(char32_t /*left*/, char32_t /*right*/) { return 0; }

    /// Letters are painted with this colour. White leaves them as they are.
    virtual SDL_Color colour() const { return {255, 255, 255, 255}; }

    float height() const { return height_; }
    float line_step() const { return line_step_; }  // from the top of a line to the next top

protected:
    float height_ = 0;
    float line_step_ = 0;
};

/// Letters from a picture. The picture has to live longer than the font.
class PictureFont final : public Font {
public:
    struct Letter {
        char32_t character;
        SDL_FRect source;
    };
    PictureFont(const Texture& sheet, const std::vector<Letter>& letters, float space, float height,
                float line_step);

    bool has(char32_t character) const override { return glyphs_.contains(character); }
    const Glyph* glyph(char32_t character) override;

private:
    std::unordered_map<char32_t, Glyph> glyphs_;
};

/// Letters of a TTF file with a dark outline, drawn for the real size of the window.
/// They appear in the memory of the video card when they are needed for the first time.
class TtfFont final : public Font {
public:
    struct Options {
        float size = 14;       // of the font, in logical units
        float height = 14;     // of a line
        float line_step = 16;  // see Font
        float baseline = 11;   // from the top of a line
        SDL_Color colour{255, 255, 255, 255};
        SDL_Color outline{0, 0, 0, 255};  // transparent: no outline
    };

    /// `file` is the content of the TTF file, it is shared by fonts of different sizes.
    /// On failure returns null, SDL_GetError() has the reason.
    static std::unique_ptr<TtfFont> create(SDL_Renderer* renderer,
                                           std::shared_ptr<const std::string> file,
                                           const Options& options, int pixels_per_unit);
    ~TtfFont() override;
    TtfFont(const TtfFont&) = delete;
    TtfFont& operator=(const TtfFont&) = delete;

    bool has(char32_t character) const override;
    const Glyph* glyph(char32_t character) override;
    float kerning(char32_t left, char32_t right) override;
    SDL_Color colour() const override { return options_.colour; }

private:
    TtfFont(SDL_Renderer* renderer, std::shared_ptr<const std::string> file, const Options& options,
            int pixels_per_unit);
    std::optional<SDL_Rect> find_place(int width, int height);
    void add_glyph(char32_t character, Glyph& glyph);

    SDL_Renderer* renderer_;
    std::shared_ptr<const std::string> file_;
    Options options_;
    float pixels_per_unit_;
    TTF_Font* font_ = nullptr;
    std::unordered_map<char32_t, Glyph> glyphs_;

    // Letters are packed into large textures in rows, so a page of text is one draw call.
    std::vector<SdlPtr<SDL_Texture>> pages_;
    SDL_Point next_place_{};
    int row_height_ = 0;
};

}  // namespace ors::engine
