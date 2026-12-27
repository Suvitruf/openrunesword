#include "engine/audio.h"

#include <doctest/doctest.h>

#include <cstdlib>
#include <filesystem>
#include <string>
#include <utility>

#include "app/game_folder.h"
#include "app/sounds.h"
#include "data_files.h"
#include "engine/storage.h"

using namespace ors::engine;

TEST_CASE("every sound of 2004 can be read and played") {
    Audio audio(Audio::Output::None);
    const auto files = ors::tests::files_with(".wav");
    // Some are not in the public repository, see original/README.md.
    const bool is_whole =
        std::filesystem::exists(ors::tests::original_data() / "Data/Sounds/Magic.wav");
    CHECK(files.size() == (is_whole ? 101 : 88));
    for (const auto& path : files) {
        CAPTURE(path);
        const Sound sound = audio.load_sound(ors::tests::read_file(path));
        REQUIRE_MESSAGE(sound, std::string(SDL_GetError()));
        CHECK(MIX_GetAudioDuration(sound.get()) > 0);
        const int number = audio.play(sound);
        CHECK(number != 0);
        CHECK(audio.is_playing(number));
    }
    audio.stop_sounds();
}

TEST_CASE("replacement sounds play under their old names and keep the script waits") {
    const auto files = ors::app::open_game_folder({});
    const auto list =
        ors::tests::read_file(std::filesystem::path(ORS_SOURCE_DIR) / "assets/README.md");
    ors::app::Settings settings;
    settings.skin = "Standard";
    ors::app::Sounds sounds(files, settings, Audio::Output::None, 1);
    const auto check = [&](const std::string& path, int milliseconds) {
        CAPTURE(path);
        const auto bytes = read_asset(path);
        REQUIRE(bytes);
        CHECK(files.read(ors::core::to_lower(path)) == bytes);
        CHECK(list.find("| `" + path + "` |") != std::string::npos);
        const Sound sound = sounds.audio().load_sound(*bytes);
        REQUIRE(sound);
        const auto length = MIX_AudioFramesToMS(sound.get(), MIX_GetAudioDuration(sound.get()));
        CHECK(std::abs(length - milliseconds) <= 1);
    };
    const std::pair<std::string, int> effects[] = {
        {"Magic.wav", 1385},  {"Magic2.wav", 1706}, {"Magic3.wav", 1834}, {"Magic4.wav", 2040},
        {"Magic5.wav", 1506}, {"Magic6.wav", 1496}, {"Magic7.wav", 2685}, {"Zap11.wav", 910},
        {"Zap12.wav", 1388},  {"Zap13.wav", 1324},  {"Step3.WAV", 1138},  {"Step4.WAV", 1138}};
    for (const auto& [name, ms] : effects) {
        check("Data/Sounds/" + name, ms);
        CHECK(sounds.is_playing(sounds.play(ors::core::to_lower(name))));
    }
    CHECK(files.read("Data/Sounds/step3.wav") == files.read("Data/Sounds/step4.wav"));
    check("Data/Interface/Standard/click4.WAV", 284);
    sounds.click(ors::app::Sounds::Click::Drop);
    for (const std::string skin : {"WoodWeave", "Radioactive"}) {
        const std::string path = "Data/Interface/" + skin + "/click4.WAV";
        CHECK(files.read(path) == ors::tests::read_file(ors::tests::original_data() / path));
    }
}

TEST_CASE("a sound can come from another decoder") {
    Audio audio(Audio::Output::None);
    Samples samples{.rate = 8000, .values = {}};
    for (int i = 0; i < 8000; ++i) {
        samples.values.insert(samples.values.end(), {1000, -1000});  // one second
    }
    const int number = audio.play(audio.load_samples(samples));
    REQUIRE(number != 0);
    audio.pass(0.25);
    CHECK(audio.position(number) == doctest::Approx(0.25).epsilon(0.05));
    audio.pass(0.5);
    CHECK(audio.position(number) == doctest::Approx(0.75).epsilon(0.05));
    CHECK(audio.is_playing(number));
    audio.pass(0.5);
    CHECK_FALSE(audio.is_playing(number));
    CHECK(audio.position(number) == 0);

    const int first = audio.play(audio.load_samples(samples));
    const int second = audio.play(audio.load_samples(samples));
    audio.stop(first);
    CHECK_FALSE(audio.is_playing(first));
    CHECK(audio.is_playing(second));
    audio.stop(0);
    CHECK(audio.is_playing(second));
}

TEST_CASE("sounds take turns, and music plays beside them") {
    Audio audio(Audio::Output::None);
    CHECK(!audio.load_sound("not a sound"));
    CHECK(audio.play(nullptr) == 0);
    CHECK(!audio.is_playing(0));

    const Sound sound = audio.load_sound(
        ors::tests::read_file(ors::tests::original_data() / "Data/Sounds/Door.wav"));
    REQUIRE(sound);
    const int first = audio.play(sound);
    const int second = audio.play(sound);
    CHECK(first != second);
    CHECK(audio.is_playing(first));
    CHECK(audio.is_playing(second));
    for (int i = 0; i < 20; ++i) {
        CHECK(audio.play(sound) != 0);
    }
    CHECK(!audio.is_playing(first));  // its voice was needed

    CHECK(!audio.play_music(nullptr));
    CHECK(audio.play_music(sound));
    CHECK(audio.music_is_playing());
    audio.set_music_volume(0);
    audio.set_sound_volume(0.5F);
    audio.stop_music();
    CHECK(!audio.music_is_playing());
    CHECK(audio.play_music(sound));
    audio.pass(5);
    CHECK(!audio.music_is_playing());  // it plays once
}
