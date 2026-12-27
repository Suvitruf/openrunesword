#include "app/music.h"

#include <doctest/doctest.h>

#include <set>
#include <string>

#include "data_files.h"
#include "engine/storage.h"
#include "running_game.h"

using namespace ors;
using app::Music;
using app::Settings;
using Theme = Music::Theme;

TEST_CASE("our music has an author, a licence and a line in every list") {
    const engine::Audio audio(engine::Audio::Output::None);
    const std::filesystem::path sources = ORS_SOURCE_DIR;
    const std::string list = tests::read_file(sources / "assets/README.md");
    const std::string credits = tests::read_file(sources / "src/app/windows/credits_window.cpp");
    int count = 0;
    for (const std::string folder : {"music/menu", "music/map", "music/battle"}) {
        const auto names = engine::list_assets(folder);
        CHECK(!names.empty());
        for (const std::string& name : names) {
            const std::string file = folder + "/" + name;
            CAPTURE(file);
            const auto bytes = engine::read_asset(file);
            REQUIRE(bytes);
            const engine::Sound music = audio.load_music(*bytes);
            REQUIRE(music);
            CHECK(MIX_AudioFramesToMS(music.get(), MIX_GetAudioDuration(music.get())) > 60'000);
            const engine::Tags tags = engine::tags_of(music);
            CHECK(tags.title + ".ogg" == name);
            CHECK(tags.artist == "Kevin MacLeod (incompetech.com)");
            CHECK(tags.copyright == "Licensed under Creative Commons: By Attribution 4.0");
            CHECK(list.find("| `" + file + "` |") != std::string::npos);
            CHECK(credits.find("\\\"" + tags.title + "\\\"") != std::string::npos);
            ++count;
        }
    }
    CHECK(count == 9);
}

TEST_CASE("the music follows the game, and files of the player come first") {
    const std::string sound = tests::read_file(tests::original_data() / "Data/Sounds/Door.wav");
    const core::GameFiles files(
        {"Data/Music/Adventure/calm.wav", "Data/Music/Adventure/Quiet.WAV",
         "Data/Music/Adventure/old.mid", "Data/Music/Combat/loud.wav",
         "Data/Music/Combat/broken.ogg", "Data/Music/spring.wav"},
        [&](const std::string& name) {
            return std::optional(name.ends_with(".ogg") ? std::string("not music") : sound);
        });
    engine::Audio audio(engine::Audio::Output::None);
    Settings settings;
    Music music(files, settings, audio, 1);
    CHECK(music.playing().title.empty());

    music.frame(Theme::Menu);  // the player has nothing for it
    CHECK(music.playing().title == "Long Road Ahead");
    CHECK(audio.music_is_playing());

    const auto next = [&](Theme theme) {
        audio.pass(5);  // the sound is shorter
        CHECK_FALSE(audio.music_is_playing());
        music.frame(theme);
        CHECK(audio.music_is_playing());
        return music.playing().title;
    };
    music.frame(Theme::Map);
    const std::string first = music.playing().title;
    CHECK(std::set{first, next(Theme::Map)} == std::set<std::string>{"calm", "Quiet"});
    CHECK(next(Theme::Map) == first);
    CHECK(next(Theme::Battle) == "loud");
    CHECK(next(Theme::Battle) == "loud");

    music.play("Data/Music/spring.wav");  // as scripts do
    music.frame(Theme::Battle);
    CHECK(music.playing().title == "spring");
    CHECK(next(Theme::Battle) == "loud");

    settings.music = false;
    music.frame(Theme::Battle);
    CHECK_FALSE(audio.music_is_playing());
    CHECK(music.playing().title.empty());
    music.play("Data/Music/spring.wav");
    CHECK_FALSE(audio.music_is_playing());
    settings.music = true;
    music.frame(Theme::Battle);
    CHECK(music.playing().title == "loud");
}

TEST_CASE("the menu and the map have music of their own") {
    {
        tests::RunningGame running("");
        CHECK(running.plays("menu"));
    }
    tests::RunningGame running("The Ninth Mirror");
    CHECK(running.plays("map"));
}
