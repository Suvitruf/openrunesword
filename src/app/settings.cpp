#include "app/settings.h"

#include <algorithm>

#include "core/json.h"
#include "core/log.h"

namespace ors::app {
namespace {

using core::read;

constexpr const char* file_name = "settings.json";

void read(const core::Json& json, const char* name, int& value, int lowest, int highest) {
    read(json, name, value);
    value = std::clamp(value, lowest, highest);
}

}  // namespace

Settings Settings::from_json(std::string_view text) {
    Settings settings;
    const core::Json json = core::parse_json(text);
    if (!json.is_object()) {
        core::log_warning("The settings are damaged, the usual ones are used");
        return settings;
    }
    std::string language;
    read(json, "language", language);
    settings.language = l10n::find_language(language);
    read(json, "full_screen", settings.full_screen);
    read(json, "skin", settings.skin);
    read(json, "dice", settings.dice);
    read(json, "sound", settings.sound);
    read(json, "music", settings.music);
    read(json, "sound_volume", settings.sound_volume, 0, 100);
    read(json, "music_volume", settings.music_volume, 0, 100);
    read(json, "speed", settings.speed, 1, fastest);
    read(json, "show_dice", settings.show_dice);
    read(json, "overswing", settings.overswing);
    read(json, "click_sound", settings.click_sound);
    read(json, "auto_end_turn", settings.auto_end_turn);
    read(json, "fast_move", settings.fast_move);
    read(json, "skills_on_right_click", settings.skills_on_right_click);
    read(json, "debug", settings.debug);
    read(json, "world", settings.world);
    read(json, "community", settings.community);
    return settings;
}

std::string Settings::to_json() const {
    core::Json json;
    if (language) {
        json["language"] = l10n::language_code(*language);
    }
    json["full_screen"] = full_screen;
    json["skin"] = skin;
    json["dice"] = dice;
    json["sound"] = sound;
    json["music"] = music;
    json["sound_volume"] = sound_volume;
    json["music_volume"] = music_volume;
    json["speed"] = speed;
    json["show_dice"] = show_dice;
    json["overswing"] = overswing;
    json["click_sound"] = click_sound;
    json["auto_end_turn"] = auto_end_turn;
    json["fast_move"] = fast_move;
    json["skills_on_right_click"] = skills_on_right_click;
    json["debug"] = debug;
    json["world"] = world;
    json["community"] = community;
    return core::to_text(json);
}

Settings Settings::load(const core::PlayerFiles& files) {
    const auto json = files.read(file_name);
    return json ? from_json(*json) : Settings{};
}

bool Settings::save(core::PlayerFiles& files) const { return files.write(file_name, to_json()); }

}  // namespace ors::app
