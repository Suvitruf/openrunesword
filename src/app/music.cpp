#include "app/music.h"

#include <algorithm>
#include <cstddef>
#include <format>
#include <optional>
#include <random>
#include <string_view>
#include <utility>

#include "core/log.h"
#include "core/text.h"
#include "engine/storage.h"

namespace ors::app {

Music::Music(const core::GameFiles& files, const Settings& settings, engine::Audio& audio,
             std::uint32_t seed)
    : files_(files), settings_(settings), audio_(audio) {
    // Not the dice of the game: music must not change what happens in it.
    std::minstd_rand random(seed);
    for (const Theme theme : {Theme::Menu, Theme::Map, Theme::Battle}) {
        std::vector<Piece> pieces = pieces_of(theme);
        std::shuffle(pieces.begin(), pieces.end(), random);
        lists_[theme].pieces = std::move(pieces);
    }
}

// 2004:Dt_Main.frm:4806 and 10156
std::vector<Music::Piece> Music::pieces_of(Theme theme) const {
    std::vector<Piece> pieces;
    if (theme == Theme::Menu) {
        const std::string file = files_.find("Data/Music/VerdiDestinoA.mp3");
        if (!file.empty()) {
            pieces.push_back({file});
        }
    } else {
        const std::string folder =
            theme == Theme::Battle ? "Data/Music/Combat" : "Data/Music/Adventure";
        for (const std::string& name : files_.files_in(folder)) {
            if (core::is_readable(core::Asset::Music, name)) {
                pieces.push_back({std::format("{}/{}", folder, name)});
            }
        }
    }
    if (pieces.empty()) {
        const std::string folder = theme == Theme::Battle ? "music/battle"
                                   : theme == Theme::Map  ? "music/map"
                                                          : "music/menu";
        for (const std::string& name : engine::list_assets(folder)) {
            pieces.push_back({std::format("{}/{}", folder, name), true});
        }
    }
    return pieces;
}

void Music::frame(Theme theme) {
    if (!settings_.music) {
        theme = Theme::None;
    }
    if (theme != theme_ || !audio_.music_is_playing()) {
        theme_ = theme;
        play_next();
    }
}

void Music::play(const std::string& file) {
    if (settings_.music) {
        start({file});
    }
}

void Music::play_next() {
    stop();
    List& list = lists_[theme_];
    while (!list.pieces.empty()) {
        list.next %= list.pieces.size();
        if (start(list.pieces[list.next])) {
            ++list.next;
            return;
        }
        // It would not play the next time either.
        list.pieces.erase(list.pieces.begin() + static_cast<std::ptrdiff_t>(list.next));
    }
}

bool Music::start(const Piece& piece) {
    const std::optional<std::string> bytes =
        piece.is_ours ? engine::read_asset(piece.file) : files_.read(piece.file);
    const engine::Sound music = bytes ? audio_.load_music(*bytes) : nullptr;
    if (!music || !audio_.play_music(music)) {
        core::log_warning("Cannot play {}: {}", piece.file, SDL_GetError());
        return false;
    }
    playing_ = engine::tags_of(music);
    if (playing_.title.empty()) {
        const std::string_view name = core::name_of(piece.file);
        playing_.title = name.substr(0, name.rfind('.'));
    }
    return true;
}

void Music::stop() {
    audio_.stop_music();
    playing_ = {};
}

}  // namespace ors::app
