// Music: of the menu, of the map, of battles and what scripts play.
#pragma once

#include <cstddef>
#include <cstdint>
#include <map>
#include <string>
#include <vector>

#include "app/settings.h"
#include "core/files.h"
#include "engine/audio.h"

namespace ors::app {

/// Files of the player in Data/Music are played instead of ours, like in the original.
class Music {
public:
    enum class Theme { None, Menu, Map, Battle };

    Music(const core::GameFiles& files, const Settings& settings, engine::Audio& audio,
          std::uint32_t seed);

    /// Call it once per frame. A new theme begins with the next piece of its own list, and after
    /// the end of a piece comes another one.
    void frame(Theme theme);

    /// The full name of a file that a script plays. After it the theme goes on.
    void play(const std::string& file);

    /// Empty if nothing plays.
    const engine::Tags& playing() const { return playing_; }

private:
    struct Piece {
        std::string file;
        bool is_ours = false;  // an asset of the port, not a file of the game
    };
    struct List {
        std::vector<Piece> pieces;  // in random order
        std::size_t next = 0;
    };
    std::vector<Piece> pieces_of(Theme theme) const;
    void play_next();
    bool start(const Piece& piece);
    void stop();

    const core::GameFiles& files_;
    const Settings& settings_;
    engine::Audio& audio_;
    std::map<Theme, List> lists_;
    Theme theme_ = Theme::None;
    engine::Tags playing_;
};

}  // namespace ors::app
