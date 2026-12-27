// Fonts of the game: the pictures of 2004 for English and TTF files for everything else.
#pragma once

#include <array>
#include <map>
#include <memory>
#include <string>
#include <string_view>

#include "engine/font.h"
#include "engine/text.h"
#include "l10n/language.h"

namespace ors::app {

/// Names from the original, see 2004:Dt_Main.frm:992.
enum class Face {
    Small,    // capitals only, for labels on the map and messages
    Noxious,  // for texts
    Elixir,   // for headings and buttons
    Large,    // digits of dice
    Touch,    // for large buttons under a finger, only in the port
};
enum class Ink { White, Gold, Grey, Black };

struct TextStyle {
    Face face = Face::Noxious;
    Ink ink = Ink::White;
};

namespace styles {
inline constexpr TextStyle small{Face::Small, Ink::White};
inline constexpr TextStyle small_black{Face::Small, Ink::Black};
inline constexpr TextStyle text{Face::Noxious, Ink::White};
inline constexpr TextStyle text_gold{Face::Noxious, Ink::Gold};
inline constexpr TextStyle text_grey{Face::Noxious, Ink::Grey};
inline constexpr TextStyle text_black{Face::Noxious, Ink::Black};
inline constexpr TextStyle title{Face::Elixir, Ink::White};
inline constexpr TextStyle title_gold{Face::Elixir, Ink::Gold};
inline constexpr TextStyle title_grey{Face::Elixir, Ink::Grey};
inline constexpr TextStyle title_black{Face::Elixir, Ink::Black};
inline constexpr TextStyle large{Face::Large, Ink::White};
inline constexpr TextStyle touch{Face::Touch, Ink::White};
inline constexpr TextStyle touch_grey{Face::Touch, Ink::Grey};
}  // namespace styles

class Fonts {
public:
    Fonts(SDL_Renderer* renderer, l10n::Language language);

    void set_language(l10n::Language language) { language_ = language; }

    /// The picture with the letters, it is a part of the skin.
    void set_letters(const engine::Picture& picture);

    /// Letters of TTF files are drawn for each size of the window.
    void set_pixels_per_unit(int pixels) { pixels_per_unit_ = pixels; }

    /// Which font fits the string: the old one has only Latin letters.
    engine::Font& font(TextStyle style, std::string_view text);

    /// Large letters for the items of the main menu, in any language.
    engine::Font& menu(SDL_Color colour);

    /// Returns the height of the text.
    float draw(engine::Canvas& canvas, TextStyle style, std::string_view text,
               const SDL_FRect& area, engine::Align align = engine::Align::Left);

private:
    static constexpr int style_count = 20;
    engine::Font& new_font(TextStyle style);
    std::unique_ptr<engine::Font> open(const std::shared_ptr<const std::string>& file,
                                       const engine::TtfFont::Options& options);

    SDL_Renderer* renderer_;
    l10n::Language language_;
    int pixels_per_unit_ = 1;
    engine::Texture letters_;
    std::array<std::unique_ptr<engine::Font>, style_count> old_fonts_;
    /// A small display comes closer to every window and goes back, that must not take time.
    struct NewFonts {
        std::array<std::unique_ptr<engine::Font>, style_count> by_style;
        std::map<Uint32, std::unique_ptr<engine::Font>> menu;  // by colour
    };
    std::map<int, NewFonts> new_fonts_;  // by pixels per unit
    std::shared_ptr<const std::string> text_file_;
    std::shared_ptr<const std::string> title_file_;
};

}  // namespace ors::app
