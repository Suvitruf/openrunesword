#include "engine/movie.h"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <span>
#include <utility>

#include <pl_mpeg/pl_mpeg.h>  // it needs <cstddef>

namespace ors::engine {

void Movie::Close::operator()(plm_t* film) const { plm_destroy(film); }

Movie::Movie(std::string bytes) : bytes_(std::move(bytes)), film_(new_film()) {}

Movie::Film Movie::new_film() {
    return Film(plm_create_with_memory(reinterpret_cast<std::uint8_t*>(bytes_.data()),
                                       bytes_.size(), /*free_when_done=*/0));
}

std::unique_ptr<Movie> Movie::open(std::string bytes) {
    std::unique_ptr<Movie> movie(new Movie(std::move(bytes)));
    plm_t* const film = movie->film_.get();
    if (film == nullptr || plm_has_headers(film) == 0 || plm_get_num_video_streams(film) == 0 ||
        plm_get_framerate(film) <= 0) {
        return nullptr;
    }
    plm_set_audio_enabled(film, 0);
    movie->frame_ = Picture(plm_get_width(film), plm_get_height(film), {0, 0, 0, 255});
    return movie;
}

bool Movie::play(double seconds) {
    time_ += seconds;
    const int wanted = static_cast<int>(time_ * plm_get_framerate(film_.get())) + 1;
    plm_frame_t* newest = nullptr;
    while (frames_ < wanted && !ended_) {
        if (plm_frame_t* const next = plm_decode_video(film_.get())) {
            newest = next;
            ++frames_;
        } else {
            ended_ = true;
        }
    }
    if (newest == nullptr) {
        return false;
    }
    plm_frame_to_rgba(newest, reinterpret_cast<std::uint8_t*>(frame_.pixels().data()),
                      frame_.width() * static_cast<int>(sizeof(SDL_Color)));
    return true;
}

Samples Movie::sound() {
    // The other decoder is somewhere in the middle of the film.
    const Film film = new_film();
    if (!film || plm_get_num_audio_streams(film.get()) == 0) {
        return {};
    }
    plm_set_video_enabled(film.get(), 0);
    Samples sound{.rate = plm_get_samplerate(film.get()), .values = {}};
    // A small file may have hours of silence. Nobody waits for the end of such a film.
    const std::size_t most = static_cast<std::size_t>(sound.rate) * 2 * 60 * 20;
    while (sound.values.size() < most) {
        const plm_samples_t* const piece = plm_decode_audio(film.get());
        if (piece == nullptr) {
            break;
        }
        for (const float value : std::span(piece->interleaved).first(piece->count * 2)) {
            sound.values.push_back(
                static_cast<std::int16_t>(std::clamp(value, -1.0F, 1.0F) * 32767.0F));
        }
    }
    return sound;
}

}  // namespace ors::engine
