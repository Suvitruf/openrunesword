#include "engine/audio.h"

#include <algorithm>

#include "core/log.h"

namespace ors::engine {
namespace {

constexpr SDL_AudioSpec test_format{SDL_AUDIO_F32, 2, 44100};

}  // namespace

Tags tags_of(const Sound& music) {
    const SDL_PropertiesID tags = MIX_GetAudioProperties(music.get());
    return {.title = SDL_GetStringProperty(tags, MIX_PROP_METADATA_TITLE_STRING, ""),
            .artist = SDL_GetStringProperty(tags, MIX_PROP_METADATA_ARTIST_STRING, ""),
            .copyright = SDL_GetStringProperty(tags, MIX_PROP_METADATA_COPYRIGHT_STRING, "")};
}

Audio::Audio(Output output) : output_(output) {
    if (!MIX_Init()) {
        core::log_warning("No sound: {}", SDL_GetError());
        return;
    }
    if (output == Output::Device) {
        mixer_ = MIX_CreateMixerDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, nullptr);
        if (mixer_ == nullptr) {
            core::log_warning("No sound: {}", SDL_GetError());
            return;
        }
    } else {
        mixer_ = MIX_CreateMixer(&test_format);
    }
    for (Voice& voice : voices_) {
        voice.track = MIX_CreateTrack(mixer_);
    }
    music_track_ = MIX_CreateTrack(mixer_);
}

Audio::~Audio() {
    for (Voice& voice : voices_) {
        MIX_DestroyTrack(voice.track);
        voice.sound.reset();
    }
    MIX_DestroyTrack(music_track_);
    music_.reset();
    MIX_DestroyMixer(mixer_);
    MIX_Quit();
}

void Audio::pass(double seconds) {
    if (output_ == Output::Device || mixer_ == nullptr) {
        return;
    }
    const auto frames = static_cast<std::size_t>(seconds * test_format.freq + 0.5);
    silence_.resize(frames * static_cast<std::size_t>(test_format.channels));
    MIX_Generate(mixer_, silence_.data(), static_cast<int>(silence_.size() * sizeof(float)));
}

Sound Audio::load(std::string_view bytes, bool decode_now) const {
    // The mixer keeps its own copy of the bytes.
    SDL_IOStream* stream = SDL_IOFromConstMem(bytes.data(), bytes.size());
    if (stream == nullptr) {
        return nullptr;
    }
    MIX_Audio* audio = MIX_LoadAudio_IO(mixer_, stream, decode_now, true);
    return audio != nullptr ? Sound(audio, MIX_DestroyAudio) : nullptr;
}

Sound Audio::load_sound(std::string_view bytes) const {
    if (Sound sound = load(bytes, true)) {
        return sound;
    }
    // The mixer refuses a WAV with garbage after the sound, like Miss.wav of 2004.
    // SDL itself reads such files.
    SDL_AudioSpec format{};
    Uint8* samples = nullptr;
    Uint32 size = 0;
    if (!SDL_LoadWAV_IO(SDL_IOFromConstMem(bytes.data(), bytes.size()), true, &format, &samples,
                        &size)) {
        return nullptr;
    }
    MIX_Audio* audio = MIX_LoadRawAudio(mixer_, samples, size, &format);
    SDL_free(samples);
    return audio != nullptr ? Sound(audio, MIX_DestroyAudio) : nullptr;
}

Sound Audio::load_music(std::string_view bytes) const { return load(bytes, false); }

Sound Audio::load_samples(const Samples& samples) const {
    const SDL_AudioSpec format{SDL_AUDIO_S16, 2, samples.rate};
    MIX_Audio* audio = MIX_LoadRawAudio(mixer_, samples.values.data(),
                                        samples.values.size() * sizeof(std::int16_t), &format);
    return audio != nullptr ? Sound(audio, MIX_DestroyAudio) : nullptr;
}

int Audio::play(const Sound& sound) {
    if (!sound || mixer_ == nullptr) {
        return 0;
    }
    // A free voice, or the one that has been playing longest.
    Voice* chosen = &voices_.front();
    for (Voice& voice : voices_) {
        if (!MIX_TrackPlaying(voice.track)) {
            chosen = &voice;
            break;
        }
        if (voice.number < chosen->number) {
            chosen = &voice;
        }
    }
    MIX_StopTrack(chosen->track, 0);
    if (!MIX_SetTrackAudio(chosen->track, sound.get()) || !MIX_PlayTrack(chosen->track, 0)) {
        core::log_warning("Cannot play a sound: {}", SDL_GetError());
        return 0;
    }
    chosen->sound = sound;
    chosen->number = ++last_number_;
    return chosen->number;
}

const Audio::Voice* Audio::voice(int number) const {
    const auto found = std::find_if(voices_.begin(), voices_.end(), [&](const Voice& voice) {
        return number != 0 && voice.number == number && MIX_TrackPlaying(voice.track);
    });
    return found == voices_.end() ? nullptr : &*found;
}

bool Audio::is_playing(int number) const { return voice(number) != nullptr; }

double Audio::position(int number) const {
    const Voice* const found = voice(number);
    if (found == nullptr) {
        return 0;
    }
    const Sint64 frames = MIX_GetTrackPlaybackPosition(found->track);
    return static_cast<double>(std::max<Sint64>(MIX_TrackFramesToMS(found->track, frames), 0)) /
           SDL_MS_PER_SECOND;
}

void Audio::stop(int number) {
    if (const Voice* const found = voice(number)) {
        MIX_StopTrack(found->track, 0);
    }
}

void Audio::stop_sounds() {
    for (const Voice& voice : voices_) {
        MIX_StopTrack(voice.track, 0);
    }
}

bool Audio::play_music(const Sound& music) {
    stop_music();
    if (!MIX_SetTrackAudio(music_track_, music.get()) || !MIX_PlayTrack(music_track_, 0)) {
        return false;
    }
    music_ = music;
    return true;
}

bool Audio::music_is_playing() const {
    return music_track_ != nullptr && MIX_TrackPlaying(music_track_);
}

void Audio::stop_music() { MIX_StopTrack(music_track_, 0); }

void Audio::set_sound_volume(float volume) {
    for (const Voice& voice : voices_) {
        MIX_SetTrackGain(voice.track, volume);
    }
}

void Audio::set_music_volume(float volume) { MIX_SetTrackGain(music_track_, volume); }

float Audio::music_volume() const { return MIX_GetTrackGain(music_track_); }

}  // namespace ors::engine
