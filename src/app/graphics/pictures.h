// Pictures of the game, ready to be drawn. Each file is read once.
#pragma once

#include <array>
#include <map>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

#include "core/files.h"
#include "engine/canvas.h"
#include "engine/movie.h"
#include "engine/picture.h"

namespace ors::app {

/// Which pixels of a picture can be seen, to find out what is under the mouse.
class Shape {
public:
    Shape() = default;
    explicit Shape(const engine::Picture& picture);

    bool covers(int x, int y, bool flipped) const;

private:
    int width_ = 0;
    std::vector<bool> visible_;
};

/// Creatures look to the left. To the right: draw with SDL_FLIP_HORIZONTAL.
struct CreaturePicture {
    engine::Texture plain;     // for the battle, with a black outline
    engine::Texture active;    // yellow outline: its turn now
    engine::Texture target;    // red outline: can be attacked
    Shape shape;               // of the three above
    engine::Texture on_map;    // half as large
    engine::Texture portrait;  // 66 x 76
};

struct ItemPicture {
    engine::Texture plain;  // in the middle of a cell of 32 or 64 by 32, 64 or 96
    engine::Texture on_map;
};

/// Tiles, counted from top to bottom and then from left to right.
struct TilePicture {
    engine::Texture texture;
    int rows = 1;
    int width = 96;
    int height = 72;

    SDL_FRect tile(int number) const {
        return {static_cast<float>(number / rows * width),
                static_cast<float>(number % rows * height), static_cast<float>(width),
                static_cast<float>(height)};
    }
};

/// Night: colours fade by this percent, and blue ones are left a little brighter.
engine::Picture darkened(const engine::Picture& picture, int percent);

/// How somebody or something looks on a map, from the picture in the file.
engine::Picture creature_on_map(const engine::Picture& original);
engine::Picture item_on_map(const engine::Picture& original);

/// The picture inside a frame of 66 x 76 without a separate file: a part of the figure.
engine::Picture portrait_of(const engine::Picture& creature, int face_left, int face_top);

class Pictures {
public:
    static constexpr int portrait_width = 66;
    static constexpr int portrait_height = 76;
    static constexpr double battle_size = 0.6;  // of creatures in a battle, 2004:Dt_Main.frm:10130

    Pictures(SDL_Renderer* renderer, const core::GameFiles& files);

    /// Files of the tome are looked for first, so pictures of the previous one are forgotten.
    void set_tome_folder(std::string folder);
    /// The files are not the same any more.
    void forget_tome();
    void set_skin(std::string skin);
    const std::string& skin() const { return skin_; }
    /// What the player can choose from: "WoodWeave", "Standard".
    std::vector<std::string> skins() const;

    const CreaturePicture& creature(std::string_view file, std::string_view portrait_file,
                                    int face_left, int face_top);
    const ItemPicture& item(std::string_view file);
    const TilePicture& tiles(std::string_view file, int darkness);
    /// The same tiles, half as large and always in the light of the day.
    const TilePicture& small_tiles(std::string_view file);
    const engine::Texture& wallpaper(std::string_view file);
    /// A film strip, transparent around the figure.
    const engine::Texture& effect(std::string_view file);

    /// Pictures of a cut scene are only in the folder of the tome.
    const engine::Texture& scene(std::string_view file);

    /// Null if there is no such film, or if it cannot be read.
    std::unique_ptr<engine::Movie> movie(std::string_view file) const;

    /// Eight dice in a row, see windows/dice.cpp.
    void set_dice(std::string file);
    /// Files that the player can choose from: "Bone White.BMP".
    std::vector<std::string> dice_sets() const;
    const engine::Texture& dice();

    /// Small pictures of the skin that are not rectangles.
    enum class Piece {
        Selection,  // over a portrait: this creature is chosen
        Hatch,      // over a portrait: it cannot act
        Step,       // on the field of a battle
        FullBall,   // an action point
        EmptyBall,
        WoodenShield,
        SilverShield,
        GoldenShield,
    };
    const engine::Texture& piece(Piece piece);
    const engine::Texture& selection() { return piece(Piece::Selection); }
    const engine::Texture& hatch() { return piece(Piece::Hatch); }

    /// A window of the skin, for example "DialogShow".
    const engine::Texture& window(std::string_view name);
    engine::Picture window_picture(std::string_view name) const;

    /// The five items of the main menu without their English words.
    struct Menu {
        engine::Texture blank;
        SDL_Color colour{};
        SDL_Color lit_colour{};
    };
    const Menu& menu();

    /// Any other picture without transparent places, by the full name of the file.
    const engine::Texture& file(std::string_view name);
    engine::Picture read(std::string_view name, engine::Background background) const;

    SDL_Renderer* renderer() const { return renderer_; }

private:
    engine::Picture find(core::Asset kind, std::string_view file,
                         engine::Background background) const;

    SDL_Renderer* renderer_;
    const core::GameFiles& files_;
    std::string tome_folder_;
    std::string skin_ = "WoodWeave";

    // Objects of a map never move, so references stay valid until the map is cleared.
    std::map<std::string, CreaturePicture, std::less<>> creatures_;
    std::map<std::string, ItemPicture, std::less<>> items_;
    std::map<std::string, engine::Texture, std::less<>> plain_;    // of the tome
    std::map<std::string, engine::Texture, std::less<>> windows_;  // of the skin
    static constexpr std::size_t piece_count = 8;
    std::array<engine::Texture, piece_count> pieces_;
    Menu menu_;
    std::string dice_file_ = "Bone White.bmp";
    engine::Texture dice_;
    std::string tiles_key_;
    TilePicture tiles_;
    std::string small_tiles_key_;
    TilePicture small_tiles_;
};

}  // namespace ors::app
