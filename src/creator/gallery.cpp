#include "creator/gallery.h"

#include <algorithm>
#include <cstdint>
#include <utility>

#include "app/graphics/pictures.h"
#include "core/log.h"
#include "core/text.h"

namespace ors::creator {
namespace {

constexpr int floor_height = TileSheet::tile_width / 2;

std::string key_of(core::Asset kind, std::string_view file) {
    return std::to_string(static_cast<int>(kind)) + "|" + core::to_lower(core::trim(file));
}

/// Rows of 2, 6, 10... points, so that neighbours neither overlap nor leave a gap.
void draw_floor(engine::Picture& sheet, int top, SDL_Color inside, SDL_Color upper_sides) {
    constexpr int middle = TileSheet::tile_width / 2;
    for (int y = 0; y < floor_height; ++y) {
        const int half = std::min(y, floor_height - 1 - y) * 2 + 1;
        for (int x = middle - half; x < middle + half; ++x) {
            const bool is_side =
                y < floor_height / 2 && (x < middle - half + 2 || x >= middle + half - 2);
            sheet.at(x, top + y) = is_side ? upper_sides : inside;
        }
    }
}

/// A part of a texture that is given in points.
SDL_FRect share(const engine::Texture& texture, int left, int top, int width, int height) {
    return {static_cast<float>(left) / texture.width(), static_cast<float>(top) / texture.height(),
            static_cast<float>(width) / texture.width(),
            static_cast<float>(height) / texture.height()};
}

}  // namespace

bool is_good_file(core::Asset kind, const std::string& bytes) {
    switch (kind) {
        case core::Asset::Sound:
            return engine::Audio(engine::Audio::Output::None).load_sound(bytes) != nullptr;
        case core::Asset::Music:
            return engine::Audio(engine::Audio::Output::None).load_music(bytes) != nullptr;
        case core::Asset::Video: {
            const auto film = engine::Movie::open(bytes);
            return film && film->play(0);
        }
        default: return engine::read_picture(bytes, engine::Background::Keep).has_value();
    }
}

SDL_FRect TileSheet::part(int number) const {
    if (number < 0 || number >= count()) {
        return {};
    }
    return share(texture, number / rows * tile_width, number % rows * tile_height, tile_width,
                 tile_height);
}

void Gallery::begin_frame(const std::string& tome_folder, double seconds) {
    constexpr std::size_t most = 300;  // the author may look through all files of the game
    let_pass(seconds);
    if (!is_old_ && tome_folder == tome_folder_ && pictures_.size() <= most) {
        return;
    }
    stop();
    is_old_ = false;
    tome_folder_ = tome_folder;
    names_.clear();
    pictures_.clear();
    figures_.clear();
    tiles_.clear();
    if (sounds_) {
        sounds_->set_tome_folder(tome_folder);
        sounds_->forget_tome();
    }
}

const std::vector<std::string>& Gallery::names(core::Asset kind) {
    const auto [place, is_new] = names_.try_emplace(kind);
    if (is_new) {
        place->second = core::list_assets(files_, kind, tome_folder_);
    }
    return place->second;
}

std::optional<std::string> Gallery::read_file(core::Asset kind, std::string_view file) const {
    const std::string name = core::find_asset(files_, kind, tome_folder_, file);
    return name.empty() ? std::nullopt : files_.read(name);
}

std::optional<engine::Picture> Gallery::read(core::Asset kind, std::string_view file) const {
    auto bytes = read_file(kind, file);
    if (!bytes) {
        return std::nullopt;
    }
    std::optional<engine::Picture> picture;
    if (kind == core::Asset::Video) {
        const auto film = engine::Movie::open(std::move(*bytes));
        picture = film && film->play(0) ? std::optional(film->frame()) : std::nullopt;
    } else {
        const bool has_ground = kind == core::Asset::Wallpaper || kind == core::Asset::CutScene;
        picture = engine::read_picture(
            *bytes, has_ground ? engine::Background::Keep : engine::Background::Transparent);
    }
    if (!picture) {
        core::log_warning("Cannot read {}", file);
    }
    return picture;
}

const engine::Texture& Gallery::picture(core::Asset kind, std::string_view file) {
    const auto [place, is_new] = pictures_.try_emplace(key_of(kind, file));
    if (is_new) {
        if (const auto picture = read(kind, file)) {
            place->second = engine::Texture(settings_.renderer, *picture);
        }
    }
    return place->second;
}

const engine::Texture& Gallery::figure(core::Asset kind, std::string_view file) {
    const auto [place, is_new] = figures_.try_emplace(key_of(kind, file));
    if (is_new) {
        if (const auto picture = read(kind, file)) {
            place->second = engine::Texture(settings_.renderer, kind == core::Asset::Creature
                                                                    ? app::creature_on_map(*picture)
                                                                    : app::item_on_map(*picture));
        }
    }
    return place->second;
}

TileSheet Gallery::tiles(std::string_view file) {
    const auto [place, is_new] = tiles_.try_emplace(key_of(core::Asset::Tiles, file));
    Tiles& tiles = place->second;
    if (is_new) {
        const engine::Picture original = read(core::Asset::Tiles, file).value_or(engine::Picture());
        tiles.columns = original.width() / TileSheet::tile_width;
        tiles.rows = original.height() / TileSheet::tile_height;
        engine::Picture sheet(std::max(original.width(), TileSheet::tile_width),
                              original.height() + floor_height * 2);
        engine::put(sheet, original, 0, 0);
        constexpr SDL_Color white{255, 255, 255, 255};
        draw_floor(sheet, original.height(), white, white);
        draw_floor(sheet, original.height() + floor_height, {14, 14, 18, 255}, {52, 52, 60, 255});
        tiles.texture = engine::Texture(settings_.renderer, sheet);
    }
    const engine::Texture& texture = tiles.texture;
    const int below = static_cast<int>(texture.height()) - floor_height * 2;
    const auto floor = [&](int top) {
        return share(texture, 0, top, TileSheet::tile_width, floor_height);
    };
    return {.texture = texture,
            .columns = tiles.columns,
            .rows = tiles.rows,
            .floor = floor(below),
            .nothing = floor(below + floor_height)};
}

void Gallery::play(core::Asset kind, std::string_view file) {
    stop();
    if (!sounds_) {
        sounds_ =
            std::make_unique<app::Sounds>(files_, loudness_, settings_.output, std::uint32_t{1});
        sounds_->set_tome_folder(tome_folder_);
    }
    playing_ = key_of(kind, file);
    is_music_ = kind == core::Asset::Music;
    if (is_music_) {
        sounds_->play_music(file);
    } else if (kind == core::Asset::Video) {
        auto bytes = read_file(kind, file);
        if (auto movie = bytes ? engine::Movie::open(std::move(*bytes)) : nullptr) {
            film_ = std::make_unique<app::Film>(std::move(movie), *sounds_);
        }
    } else {
        sound_ = sounds_->play(file);
    }
}

bool Gallery::is_playing(core::Asset kind, std::string_view file) const {
    return !playing_.empty() && playing_ == key_of(kind, file);
}

void Gallery::stop() {
    playing_.clear();
    sound_ = 0;
    film_.reset();
    if (sounds_) {
        sounds_->stop();
        sounds_->audio().stop_music();
    }
}

void Gallery::let_pass(double seconds) {
    if (playing_.empty()) {
        return;
    }
    sounds_->audio().pass(seconds);
    if (film_ && film_->play(seconds)) {
        const auto place = pictures_.find(playing_);
        if (place != pictures_.end() && place->second) {
            place->second.change(film_->frame());
        }
    }
    const bool goes_on = film_       ? !film_->is_over()
                         : is_music_ ? sounds_->audio().music_is_playing()
                                     : sounds_->is_playing(sound_);
    if (!goes_on) {
        stop();
    }
}

}  // namespace ors::creator
