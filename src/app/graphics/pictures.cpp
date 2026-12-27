#include "app/graphics/pictures.h"

#include <algorithm>
#include <format>
#include <utility>

#include "app/graphics/blank_menu.h"
#include "core/log.h"
#include "core/text.h"
#include "core/vb.h"
#include "engine/storage.h"

namespace ors::app {
namespace {

constexpr SDL_Color black{0, 0, 0, 255};
constexpr SDL_Color yellow{255, 255, 0, 255};
constexpr SDL_Color red{255, 0, 0, 255};

constexpr double map_size = 0.3;  // 2004:Dt_Main.frm:1081

engine::Picture resized(const engine::Picture& picture, double size) {
    return engine::scaled(picture, core::vb::floor(picture.width() * size),
                          core::vb::floor(picture.height() * size));
}

/// Things lie in the middle of a cell with one of a few sizes. 2004:Dt_Main.frm:13357
SDL_Point item_cell(const engine::Picture& picture) {
    const auto side = [](int size, int largest) {
        return size <= 32 ? 32 : size <= 64 ? 64 : largest;
    };
    return {side(picture.width(), 64), side(picture.height(), 96)};
}

}  // namespace

engine::Picture creature_on_map(const engine::Picture& original) {
    const engine::Picture small =
        engine::scaled(original, core::vb::round(original.width() * map_size),
                       core::vb::round(original.height() * map_size));
    return engine::outlined(small, black);
}

engine::Picture item_on_map(const engine::Picture& original) {
    const SDL_Point cell = item_cell(original);
    return engine::scaled(original, core::vb::round(cell.x / 3.0), core::vb::round(cell.y / 3.0));
}

engine::Picture darkened(const engine::Picture& picture, int percent) {
    engine::Picture result = picture;
    if (percent == 0) {
        return result;
    }
    // 2004:Bitmaps.bas:301
    const auto darker = [&](int colour) {
        return core::vb::round(colour * (100 - percent) / 100.0);
    };
    for (SDL_Color& pixel : result.pixels()) {
        int blue = darker(pixel.b);
        if (percent > 30 && blue != 0) {
            blue = std::min(blue + 25, 255);
        }
        pixel.r = static_cast<Uint8>(darker(pixel.r));
        pixel.g = static_cast<Uint8>(darker(pixel.g));
        pixel.b = static_cast<Uint8>(blue);
    }
    return result;
}

engine::Picture portrait_of(const engine::Picture& creature, int face_left, int face_top) {
    // 2004:Dt_Main.frm:13265
    const int left = std::max(face_left - 6, 0);
    const int top = std::max(face_top - 15, 0);
    const SDL_Rect face{left, top, std::min(creature.width() - left, 53),
                        std::min(creature.height() - top, 61)};
    engine::Picture portrait(Pictures::portrait_width, Pictures::portrait_height);
    engine::put(portrait,
                engine::scaled(engine::cut(creature, face), Pictures::portrait_width,
                               Pictures::portrait_height),
                0, std::max(-face_top - 15, 0));
    return portrait;
}

Shape::Shape(const engine::Picture& picture) : width_(picture.width()) {
    visible_.reserve(picture.pixels().size());
    for (const SDL_Color& pixel : picture.pixels()) {
        visible_.push_back(pixel.a > 0);
    }
}

bool Shape::covers(int x, int y, bool flipped) const {
    if (x < 0 || x >= width_ || y < 0) {
        return false;
    }
    const auto position = static_cast<std::size_t>(y) * static_cast<std::size_t>(width_) +
                          static_cast<std::size_t>(flipped ? width_ - 1 - x : x);
    return position < visible_.size() && visible_[position];
}

Pictures::Pictures(SDL_Renderer* renderer, const core::GameFiles& files)
    : renderer_(renderer), files_(files) {}

void Pictures::set_tome_folder(std::string folder) {
    if (folder != tome_folder_) {
        tome_folder_ = std::move(folder);
        forget_tome();
    }
}

void Pictures::forget_tome() {
    creatures_.clear();
    items_.clear();
    plain_.clear();
    tiles_key_.clear();
}

void Pictures::set_skin(std::string skin) {
    if (skin != skin_) {
        skin_ = std::move(skin);
        windows_.clear();
        pieces_ = {};
        menu_ = {};
    }
}

// 2004:Dt_Main.frm:10185
std::vector<std::string> Pictures::skins() const {
    std::vector<std::string> names = files_.folders_in("Data/Interface");
    std::erase_if(names,
                  [](const std::string& name) { return core::equal_ignoring_case(name, "Dice"); });
    return names;
}

std::vector<std::string> Pictures::dice_sets() const {
    std::vector<std::string> names = files_.files_in("Data/Interface/Dice");
    std::erase_if(names,
                  [](const std::string& name) { return !core::to_lower(name).ends_with(".bmp"); });
    return names;
}

engine::Picture Pictures::read(std::string_view name, engine::Background background) const {
    const auto bytes = files_.read(name);
    if (!bytes) {
        core::log_warning("No picture {}", name);
        return {};
    }
    auto picture = engine::read_picture(*bytes, background);
    if (!picture) {
        core::log_warning("Cannot read {}: {}", name, SDL_GetError());
        return {};
    }
    return std::move(*picture);
}

engine::Picture Pictures::find(core::Asset kind, std::string_view file,
                               engine::Background background) const {
    const std::string name = core::find_asset(files_, kind, tome_folder_, file);
    if (name.empty()) {
        core::log_warning("No picture {}", file);
        return {};
    }
    return read(name, background);
}

std::unique_ptr<engine::Movie> Pictures::movie(std::string_view file) const {
    const std::string name = core::find_asset(files_, core::Asset::Video, tome_folder_, file);
    auto bytes = files_.read(name);
    auto movie = bytes ? engine::Movie::open(std::move(*bytes)) : nullptr;
    if (!movie) {
        core::log_warning("{} {}", name.empty() ? "No film" : "Cannot read", file);
    }
    return movie;
}

const CreaturePicture& Pictures::creature(std::string_view file, std::string_view portrait_file,
                                          int face_left, int face_top) {
    if (file.empty()) {
        file = "bones.bmp";  // 2004:Dt_Main.frm:13056
    }
    const std::string key =
        core::to_lower(std::format("{}|{}|{}|{}", file, portrait_file, face_left, face_top));
    const auto [place, is_new] = creatures_.try_emplace(key);
    CreaturePicture& result = place->second;
    if (!is_new) {
        return result;
    }
    engine::Picture original = find(core::Asset::Creature, file, engine::Background::Transparent);
    if (original.empty()) {
        // Only 2.6.x has it. There it was the portrait, and the figure could not be seen.
        // Dt_Main.frm:14946
        original = find(core::Asset::Creature, "NoSuchFile.bmp", engine::Background::Transparent);
    }
    if (original.empty()) {
        return result;
    }
    const engine::Picture in_battle = resized(original, battle_size);
    result.plain = {renderer_, engine::outlined(in_battle, black)};
    result.active = {renderer_, engine::outlined(in_battle, yellow)};
    result.target = {renderer_, engine::outlined(in_battle, red)};
    result.shape = Shape(in_battle);
    result.on_map = {renderer_, creature_on_map(original)};

    engine::Picture portrait;
    if (!portrait_file.empty()) {
        portrait = find(core::Asset::Creature, portrait_file, engine::Background::Transparent);
    }
    if (portrait.empty()) {
        portrait = portrait_of(original, face_left, face_top);
    } else if (portrait.width() > portrait_width || portrait.height() > portrait_height) {
        const double size = std::min(static_cast<double>(portrait_width) / portrait.width(),
                                     static_cast<double>(portrait_height) / portrait.height());
        portrait = resized(portrait, size);
    }
    engine::Picture framed(portrait_width, portrait_height);
    engine::put(framed, portrait, (portrait_width - portrait.width()) / 2,
                (portrait_height - portrait.height()) / 2);
    result.portrait = {renderer_, framed};
    return result;
}

const ItemPicture& Pictures::item(std::string_view file) {
    const auto [place, is_new] = items_.try_emplace(core::to_lower(file));
    ItemPicture& result = place->second;
    if (!is_new || file.empty()) {
        return result;
    }
    const engine::Picture original = find(core::Asset::Item, file, engine::Background::Transparent);
    if (original.empty()) {
        return result;
    }
    const SDL_Point size = item_cell(original);
    engine::Picture cell(size.x, size.y);
    engine::put(cell, engine::outlined(original, black),
                core::vb::round((cell.width() - original.width()) / 2.0),
                core::vb::round((cell.height() - original.height()) / 2.0));
    result.plain = {renderer_, cell};
    result.on_map = {renderer_, item_on_map(original)};
    return result;
}

const TilePicture& Pictures::tiles(std::string_view file, int darkness) {
    const std::string key = std::format("{}|{}", core::to_lower(file), darkness);
    if (key != tiles_key_) {
        tiles_key_ = key;
        const engine::Picture picture =
            find(core::Asset::Tiles, file, engine::Background::Transparent);
        tiles_.texture = {renderer_, darkened(picture, darkness)};
        tiles_.rows = std::max(picture.height() / 72, 1);
    }
    return tiles_;
}

const TilePicture& Pictures::small_tiles(std::string_view file) {
    const std::string key = core::to_lower(file);
    if (key != small_tiles_key_) {
        small_tiles_key_ = key;
        const engine::Picture picture =
            engine::halved(find(core::Asset::Tiles, file, engine::Background::Transparent));
        small_tiles_ = {.texture = {renderer_, picture},
                        .rows = std::max(picture.height() / 36, 1),
                        .width = 48,
                        .height = 36};
    }
    return small_tiles_;
}

const engine::Texture& Pictures::wallpaper(std::string_view file) {
    const auto [place, is_new] = plain_.try_emplace("wallpaper|" + core::to_lower(file));
    if (is_new) {
        place->second = {renderer_, find(core::Asset::Wallpaper, file, engine::Background::Keep)};
    }
    return place->second;
}

const engine::Texture& Pictures::effect(std::string_view file) {
    const auto [place, is_new] = plain_.try_emplace("effect|" + core::to_lower(file));
    if (is_new) {
        place->second = {
            renderer_,
            resized(find(core::Asset::Effect, file, engine::Background::Transparent), battle_size)};
    }
    return place->second;
}

const engine::Texture& Pictures::scene(std::string_view file) {
    const auto [place, is_new] = plain_.try_emplace("scene|" + core::to_lower(file));
    if (is_new && !file.empty()) {
        place->second = {renderer_, find(core::Asset::CutScene, file, engine::Background::Keep)};
    }
    return place->second;
}

void Pictures::set_dice(std::string file) {
    if (file != dice_file_) {
        dice_file_ = std::move(file);
        dice_ = {};
    }
}

const engine::Texture& Pictures::dice() {
    if (!dice_) {
        dice_ = {renderer_,
                 read("Data/Interface/Dice/" + dice_file_, engine::Background::Transparent)};
    }
    return dice_;
}

const engine::Texture& Pictures::piece(Piece piece) {
    // The picture and its mask lie in one file, the way Windows drew them.
    struct Place {
        const char* file;
        SDL_Rect picture;
        SDL_Point mask;
    };
    static constexpr std::array<Place, piece_count> places{{
        {"DialogFace", {330, 0, portrait_width, portrait_height}, {396, 0}},
        {"DialogFace", {0, 0, portrait_width, portrait_height}, {66, 0}},
        {"Steps", {0, 0, 48, 24}, {0, 24}},
        {"Misc", {0, 121, 25, 25}, {50, 121}},
        {"Misc", {25, 121, 25, 25}, {50, 121}},
        {"Misc", {0, 197, 32, 32}, {96, 197}},
        {"Misc", {32, 197, 32, 32}, {96, 197}},
        {"Misc", {64, 197, 32, 32}, {96, 197}},
    }};
    const auto number = static_cast<std::size_t>(piece);
    engine::Texture& texture = pieces_[number];
    if (!texture) {
        const Place& place = places[number];
        const engine::Picture file = window_picture(place.file);
        const SDL_Rect mask{place.mask.x, place.mask.y, place.picture.w, place.picture.h};
        texture = {renderer_,
                   engine::masked(engine::cut(file, place.picture), engine::cut(file, mask))};
    }
    return texture;
}

engine::Picture Pictures::window_picture(std::string_view name) const {
    // A skin may lack a file, then the one of the main skin is used.
    for (const std::string_view skin : {std::string_view(skin_), std::string_view("WoodWeave")}) {
        const std::string file = files_.find(std::format("Data/Interface/{}/{}.bmp", skin, name));
        if (!file.empty()) {
            return read(file, engine::Background::Keep);
        }
    }
    core::log_warning("No picture {} in the skin {}", name, skin_);
    return {};
}

const engine::Texture& Pictures::window(std::string_view name) {
    const auto [place, is_new] = windows_.try_emplace(core::to_lower(name));
    if (is_new) {
        place->second = {renderer_, window_picture(name)};
    }
    return place->second;
}

const Pictures::Menu& Pictures::menu() {
    if (!menu_.blank) {
        // 2004:Dt_Main.frm:13799
        const BlankMenu menu =
            erase_words(engine::cut(window_picture("MainMenu"), {122, 103, 288, 195}),
                        engine::cut(window_picture("MainMenuRollOver"), {0, 144, 288, 195}));
        menu_ = {{renderer_, menu.picture}, menu.colour, menu.lit_colour};
    }
    return menu_;
}

const engine::Texture& Pictures::file(std::string_view name) {
    const auto [place, is_new] = plain_.try_emplace("file|" + core::to_lower(name));
    if (is_new) {
        place->second = {renderer_, read(name, engine::Background::Keep)};
    }
    return place->second;
}

}  // namespace ors::app
