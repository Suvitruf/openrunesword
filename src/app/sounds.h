// Sounds of the game: of the tome, of the windows and of the rules.
#pragma once

#include <cstdint>
#include <map>
#include <string>
#include <string_view>

#include "app/music.h"
#include "app/settings.h"
#include "core/files.h"
#include "engine/audio.h"
#include "engine/movie.h"

namespace ors::app {

class Sounds {
public:
    enum class Click { Button = 1, Menu = 2, Low = 3, Drop = 4 };  // click1.wav ... click4.wav

    /// The seed is for the order of the music.
    Sounds(const core::GameFiles& files, const Settings& settings, engine::Audio::Output output,
           std::uint32_t seed);

    void set_tome_folder(std::string folder);
    /// The files are not the same any more.
    void forget_tome() { loaded_.clear(); }

    /// The player has changed how loud everything is.
    void follow_settings();

    /// A sound that a script or a creature names, for example "growl.wav". Returns a number for
    /// is_playing, zero if there is nothing to hear.
    int play(std::string_view file);
    bool is_playing(int number) const { return number != 0 && audio_.is_playing(number); }
    void stop() { audio_.stop_sounds(); }

    /// The sound of a film, from its beginning. The music is silent until stop_film(). Returns a
    /// number too, zero for a film without sound.
    int play_film(engine::Movie& film);
    void stop_film(int number);

    /// Music that a script names. Nothing changes if there is no such file.
    void play_music(std::string_view file);

    void click(Click kind = Click::Button);
    /// One of the files in Data/Stock: "pass", "cast", "next".
    void signal(std::string_view name);

    Music& music() { return music_; }
    engine::Audio& audio() { return audio_; }

private:
    int play_file(const std::string& name);

    const core::GameFiles& files_;
    const Settings& settings_;
    engine::Audio audio_;
    Music music_;
    bool film_is_heard_ = false;
    std::string tome_folder_;
    std::map<std::string, engine::Sound> loaded_;  // by the full name of the file
};

}  // namespace ors::app
