// Sounds and music.
#pragma once

#include <SDL3_mixer/SDL_mixer.h>

#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

namespace ors::engine {

/// A decoded sound or a melody. Formats: WAV, OGG Vorbis, MP3.
using Sound = std::shared_ptr<MIX_Audio>;

/// A sound that something else has decoded: a value for the left ear, one for the right ear, and
/// so on.
struct Samples {
    int rate = 0;  // pairs per second
    std::vector<std::int16_t> values;
};

/// What a file of music tells about itself. Any of them may be empty.
struct Tags {
    std::string title;
    std::string artist;
    std::string copyright;
};
Tags tags_of(const Sound& music);

/// Without a sound device everything works too, only in silence.
class Audio {
public:
    enum class Output { Device, None };  // None: for tests, sounds are read but not heard
    explicit Audio(Output output = Output::Device);
    ~Audio();
    Audio(const Audio&) = delete;
    Audio& operator=(const Audio&) = delete;

    /// Without a device nobody takes the sounds away, so they end only when time passes here.
    void pass(double seconds);

    /// Null if the file is damaged, SDL_GetError() has the reason.
    Sound load_sound(std::string_view bytes) const;
    /// Music is decoded while it plays.
    Sound load_music(std::string_view bytes) const;
    Sound load_samples(const Samples& samples) const;

    /// Several sounds can be heard at once. Returns a number for is_playing.
    int play(const Sound& sound);
    bool is_playing(int number) const;
    /// How much of it has been heard, in seconds. Zero if it does not play.
    double position(int number) const;
    void stop(int number);
    void stop_sounds();

    /// Replaces the previous melody, plays once. False if nothing can be heard,
    /// SDL_GetError() has the reason.
    bool play_music(const Sound& music);
    bool music_is_playing() const;
    void stop_music();

    /// From 0, silence, to 1.
    void set_sound_volume(float volume);
    void set_music_volume(float volume);
    float music_volume() const;

private:
    Sound load(std::string_view bytes, bool decode_now) const;

    static constexpr int voice_count = 8;
    struct Voice {
        MIX_Track* track = nullptr;
        Sound sound;
        int number = 0;
    };
    /// Null if this sound is over.
    const Voice* voice(int number) const;

    Output output_;
    MIX_Mixer* mixer_ = nullptr;
    std::array<Voice, voice_count> voices_{};
    MIX_Track* music_track_ = nullptr;
    Sound music_;
    int last_number_ = 0;
    std::vector<float> silence_;  // what would be heard
};

}  // namespace ors::engine
