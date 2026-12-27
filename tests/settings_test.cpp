#include "app/settings.h"

#include <SDL3/SDL.h>
#include <doctest/doctest.h>

using ors::app::Settings;

TEST_CASE("settings survive writing and reading") {
    Settings settings;
    settings.language = ors::l10n::Language::Russian;
    settings.skin = "Radioactive";
    settings.music = false;
    settings.speed = 20;
    settings.debug = true;
    CHECK(Settings::from_json(settings.to_json()) == settings);
    CHECK(Settings::from_json(Settings{}.to_json()) == Settings{});
}

TEST_CASE("in the game mode of Steam the game takes the whole display") {
    CHECK_FALSE(Settings{}.full_screen);
    REQUIRE(SDL_SetHint("SteamGamepadUI", "1"));
    CHECK(Settings{}.full_screen);
    CHECK_FALSE(Settings::from_json(R"({"full_screen": false})").full_screen);
    SDL_ResetHint("SteamGamepadUI");
}

TEST_CASE("strange settings do not break the game") {
    CHECK(Settings::from_json("") == Settings{});
    CHECK(Settings::from_json("[1, 2") == Settings{});
    const Settings settings = Settings::from_json(
        R"({"speed": 1000, "music_volume": -5, "sound": "loud", "language": "xx", "new": {}})");
    CHECK(settings.speed == 20);
    CHECK(settings.music_volume == 0);
    CHECK(settings.sound);
    CHECK(!settings.language);
}
