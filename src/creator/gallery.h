// Pictures and sounds that a tome names, for the windows of the editor.
#pragma once

#include <SDL3/SDL.h>

#include <map>
#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

#include "app/film.h"
#include "app/settings.h"
#include "app/sounds.h"
#include "core/files.h"
#include "engine/audio.h"
#include "engine/canvas.h"
#include "engine/picture.h"

namespace ors::creator {

/// Files of this kind are something to look at. Of a film it is the first frame.
constexpr bool has_picture(core::Asset kind) {
    return kind != core::Asset::Sound && kind != core::Asset::Music;
}
/// They take their time.
constexpr bool can_be_played(core::Asset kind) {
    return !has_picture(kind) || kind == core::Asset::Video;
}
/// The game can show or play a file with these bytes, whatever its name is.
bool is_good_file(core::Asset kind, const std::string& bytes);

/// A picture with tiles, counted from top to bottom and then from left to right.
struct TileSheet {
    static constexpr int tile_width = 96;
    static constexpr int tile_height = 72;

    const engine::Texture& texture;
    int columns = 0;
    int rows = 0;
    // Parts of the texture go from 0 to 1. Two of them are not in the file: a white floor that can
    // get any colour, and the floor of a cell without tiles. One texture for the whole map is a lot
    // quicker than several.
    SDL_FRect floor{};
    SDL_FRect nothing{};

    int count() const { return columns * rows; }
    SDL_FRect part(int number) const;
};

class Gallery {
public:
    struct Settings {
        SDL_Renderer* renderer = nullptr;
        engine::Audio::Output output = engine::Audio::Output::None;
    };
    Gallery(const core::GameFiles& files, Settings settings) : files_(files), settings_(settings) {}

    /// Before the first window of a frame: pictures of the frame before may go away only then. The
    /// seconds are for what plays.
    void begin_frame(const std::string& tome_folder, double seconds = 0);
    /// The files are not the same any more.
    void forget() { is_old_ = true; }

    /// The files that the author can choose from.
    const std::vector<std::string>& names(core::Asset kind);

    /// As it is in the file, but the ground around creatures, things and tiles is transparent.
    /// Without such a file the texture is empty.
    const engine::Texture& picture(core::Asset kind, std::string_view file);
    /// A creature or a thing as small as on a map of the game.
    const engine::Texture& figure(core::Asset kind, std::string_view file);
    TileSheet tiles(std::string_view file);

    /// Sounds and music are heard, and the picture of a film moves. The former one stops.
    void play(core::Asset kind, std::string_view file);
    bool is_playing(core::Asset kind, std::string_view file) const;
    void stop();

private:
    struct Tiles {
        engine::Texture texture;
        int columns = 0;
        int rows = 0;
    };

    std::optional<std::string> read_file(core::Asset kind, std::string_view file) const;
    std::optional<engine::Picture> read(core::Asset kind, std::string_view file) const;
    /// What plays goes on.
    void let_pass(double seconds);

    const core::GameFiles& files_;
    Settings settings_;
    std::string tome_folder_;
    bool is_old_ = false;
    std::map<core::Asset, std::vector<std::string>> names_;
    std::map<std::string, engine::Texture> pictures_;  // by their kinds and names
    std::map<std::string, engine::Texture> figures_;
    std::map<std::string, Tiles> tiles_;
    app::Settings loudness_;
    std::unique_ptr<app::Sounds> sounds_;  // since the first of them
    std::string playing_;                  // the kind and the name, empty if it is quiet
    bool is_music_ = false;
    int sound_ = 0;
    std::unique_ptr<app::Film> film_;
};

}  // namespace ors::creator
