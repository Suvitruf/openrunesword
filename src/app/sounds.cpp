#include "app/sounds.h"

#include <format>
#include <utility>

#include "core/log.h"

namespace ors::app {

Sounds::Sounds(const core::GameFiles& files, const Settings& settings, engine::Audio::Output output,
               std::uint32_t seed)
    : files_(files), settings_(settings), audio_(output), music_(files_, settings_, audio_, seed) {
    follow_settings();
}

void Sounds::set_tome_folder(std::string folder) {
    if (folder != tome_folder_) {
        tome_folder_ = std::move(folder);
        forget_tome();
    }
}

void Sounds::follow_settings() {
    audio_.set_sound_volume(static_cast<float>(settings_.sound_volume) / 100.0F);
    audio_.set_music_volume(film_is_heard_ ? 0.0F
                                           : static_cast<float>(settings_.music_volume) / 100.0F);
}

int Sounds::play_file(const std::string& name) {
    const auto [place, is_new] = loaded_.try_emplace(name);
    if (is_new) {
        const auto bytes = files_.read(name);
        place->second = bytes ? audio_.load_sound(*bytes) : nullptr;
        if (!place->second) {
            core::log_warning("Cannot play {}: {}", name, SDL_GetError());
        }
    }
    return place->second ? audio_.play(place->second) : 0;
}

int Sounds::play(std::string_view file) {
    if (!settings_.sound) {
        return 0;
    }
    const std::string name = core::find_asset(files_, core::Asset::Sound, tome_folder_, file);
    return name.empty() ? 0 : play_file(name);
}

int Sounds::play_film(engine::Movie& film) {
    const engine::Samples samples = settings_.sound ? film.sound() : engine::Samples{};
    const int number = samples.values.empty() ? 0 : audio_.play(audio_.load_samples(samples));
    film_is_heard_ = number != 0;
    follow_settings();
    return number;
}

void Sounds::stop_film(int number) {
    audio_.stop(number);
    film_is_heard_ = false;
    follow_settings();
}

// 2004:Dt.bas:113
void Sounds::play_music(std::string_view file) {
    const std::string name = core::find_asset(files_, core::Asset::Music, tome_folder_, file);
    if (!name.empty()) {
        music_.play(name);
    }
}

// 2004:Dt.bas:75. A skin may lack a file.
void Sounds::click(Click kind) {
    if (!settings_.click_sound) {
        return;
    }
    const std::string name = files_.find(
        std::format("Data/Interface/{}/click{}.wav", settings_.skin, static_cast<int>(kind)));
    if (!name.empty()) {
        play_file(name);
    }
}

void Sounds::signal(std::string_view name) {
    if (!settings_.sound) {
        return;
    }
    const std::string file = files_.find(std::format("Data/Stock/{}.wav", name));
    if (!file.empty()) {
        play_file(file);
    }
}

}  // namespace ors::app
