// Films: the four of The Hunt, one with a sound, and the window that shows them.
#include "engine/movie.h"

#include <doctest/doctest.h>

#include <algorithm>
#include <cstdlib>
#include <string>

#include "app/film.h"
#include "data_files.h"
#include "engine/storage.h"
#include "running_game.h"
#include "small_world.h"
#include "temp_folder.h"

using namespace ors;
using ors::tests::RunningGame;

namespace {

std::string read_film(const std::string& name) {
    const auto bytes = engine::read_asset("video/" + name + ".mpg");
    REQUIRE(bytes);
    return *bytes;
}

/// A red picture for 12 frames and a blue one for 13, and a tone that goes on for half a second
/// after them. It is made with ffmpeg out of nothing.
std::string film_with_sound() {
    return tests::read_file(std::string(ORS_SOURCE_DIR) + "/tests/films/tone.mpg");
}

bool has_light(const engine::Picture& picture) {
    const auto& pixels = picture.pixels();
    return std::any_of(pixels.begin(), pixels.end(), [](SDL_Color c) { return c.g > 100; });
}
bool is_solid(const engine::Picture& picture) {
    const auto& pixels = picture.pixels();
    return std::all_of(pixels.begin(), pixels.end(), [](SDL_Color c) { return c.a == 255; });
}

}  // namespace

TEST_CASE("the films of The Hunt last six seconds") {
    for (const std::string name : {"chest", "potion", "scroll", "walking"}) {
        CAPTURE(name);
        const auto movie = engine::Movie::open(read_film(name));
        REQUIRE(movie);
        CHECK(movie->play(0));
        CHECK(movie->frame().width() == 640);
        CHECK(movie->frame().height() == 480);
        const engine::Picture first = movie->frame();
        CHECK_FALSE(movie->play(0.01));  // it is still the same frame

        int frames = 1;
        while (!movie->has_ended()) {
            frames += movie->play(1.0 / 30) ? 1 : 0;
            REQUIRE(frames < 1000);
        }
        CHECK(frames == 180);  // the decoder drops the last one
        CHECK(has_light(movie->frame()));
        CHECK(is_solid(movie->frame()));
        const auto& pixels = movie->frame().pixels();
        CHECK_FALSE(std::equal(pixels.begin(), pixels.end(), first.pixels().begin(),
                               [](SDL_Color a, SDL_Color b) { return a.r == b.r && a.g == b.g; }));
    }
}

TEST_CASE("a slow computer does not see every frame") {
    const auto movie = engine::Movie::open(read_film("chest"));
    REQUIRE(movie);
    int frames = 0;
    for (int second = 0; !movie->has_ended(); ++second) {
        REQUIRE(second < 10);
        frames += movie->play(1) ? 1 : 0;
    }
    CHECK(frames == 6);
}

TEST_CASE("a film can have a sound") {
    const auto movie = engine::Movie::open(film_with_sound());
    REQUIRE(movie);
    REQUIRE(movie->play(0));
    const SDL_Color red = movie->frame().at(32, 24);
    CHECK(red.r > red.b + 100);
    CHECK(movie->play(0.6));
    // It is the same in the middle of the film.
    const engine::Samples sound = movie->sound();
    CHECK(sound.rate == 32000);
    CHECK(sound.values.size() == 48384 * 2);  // pieces of 1152
    CHECK(std::any_of(sound.values.begin(), sound.values.end(),
                      [](int value) { return std::abs(value) > 3000; }));
    CHECK_FALSE(movie->play(0));
    CHECK(movie->play(0.1));
    const SDL_Color blue = movie->frame().at(32, 24);
    CHECK(blue.b > blue.r + 100);

    CHECK(engine::Movie::open(read_film("chest"))->sound().values.empty());
}

TEST_CASE("the picture of a film does not fall behind its sound") {
    const core::GameFiles files;
    app::Settings settings;
    app::Sounds sounds(files, settings, engine::Audio::Output::None, 1);
    const float usual = sounds.audio().music_volume();
    REQUIRE(usual > 0);
    {
        app::Film film(engine::Movie::open(film_with_sound()), sounds);
        CHECK(sounds.audio().music_volume() == 0);
        sounds.follow_settings();
        CHECK(sounds.audio().music_volume() == 0);
        CHECK(film.play(0));
        sounds.audio().pass(0.7);  // the computer had something else to do
        CHECK(film.play(0.1));
        CHECK(film.frame().at(32, 24).b > 100);
        sounds.audio().pass(0.6);
        film.play(0.1);
        CHECK_FALSE(film.is_over());  // the picture stands still
        sounds.audio().pass(0.6);
        film.play(0.1);
        CHECK(film.is_over());
    }
    CHECK(sounds.audio().music_volume() == usual);

    settings.sound = false;
    app::Film silent(engine::Movie::open(film_with_sound()), sounds);
    CHECK(sounds.audio().music_volume() == usual);
    silent.play(0);
    silent.play(2);
    CHECK(silent.is_over());
}

TEST_CASE("other files are not films") {
    CHECK_FALSE(engine::Movie::open(""));
    CHECK_FALSE(engine::Movie::open("BM"));
    CHECK_FALSE(engine::Movie::open(std::string(100'000, '\0')));
    CHECK_FALSE(engine::Movie::open(std::string(100'000, '\x01')));
    CHECK_FALSE(engine::Movie::open(read_film("chest").substr(0, 10)));
    std::string later = film_with_sound();
    later[4] = '\x44';  // so MPEG-2 begins
    CHECK_FALSE(engine::Movie::open(later));
}

TEST_CASE("a film goes on until the end or until the player has seen enough") {
    RunningGame running("The Hunt");
    running.skip_introduction();
    const auto play = [&] { return running.start(running.adventure().play_video("chest.avi")); };

    const core::Task<> whole = play();
    running.play("wait 180");
    CHECK(running.window_is_open());
    running.shot("movie");
    running.play("wait 200");
    CHECK_FALSE(running.window_is_open());
    CHECK(whole.done());

    const core::Task<> skipped = play();
    running.play("wait 10\nkey Escape\nwait 2");
    CHECK_FALSE(running.window_is_open());
    CHECK(skipped.done());

    // The original waited for ever here.
    core::Task<> missing = running.adventure().play_video("no such film.avi");
    missing.start();
    CHECK(missing.done());
}

TEST_CASE("a tome shows films of its own") {
    const tests::TempFolder disk("movie");
    app::Options options;
    options.player_folder = disk.path("player");
    options.seed = 1;
    {
        RunningGame menu(options);
        for (const auto& [name, bytes] : tests::small_tome("Tomes/Beach", "Beach")) {
            menu.player_files().write(name, bytes);
        }
        menu.player_files().write("Tomes/Beach/Waves.mpg", film_with_sound());
        menu.player_files().write("Tomes/Beach/old.avi", "RIFF");
    }
    options.tome = "Tomes/Beach";
    options.trial = true;
    RunningGame running(options);
    const auto play = [&](const char* name) {
        return running.start(running.adventure().play_video(name));
    };
    // The author has written it for the original and has put another film beside the old one.
    const core::Task<> whole = play("waves.avi");
    running.play("wait 70");  // 60 of them have pictures
    CHECK(running.window_is_open());
    running.shot("movie_with_sound");
    running.play("wait 30");
    CHECK_FALSE(running.window_is_open());
    CHECK(whole.done());

    running.settings().sound = false;
    const core::Task<> silent = play("waves.mpg");
    running.play("wait 70");
    CHECK(silent.done());

    core::Task<> unreadable = running.adventure().play_video("old.avi");
    unreadable.start();
    CHECK(unreadable.done());
}
