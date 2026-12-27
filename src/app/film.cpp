#include "app/film.h"

#include <algorithm>
#include <utility>

namespace ors::app {

Film::Film(std::unique_ptr<engine::Movie> movie, Sounds& sounds)
    : movie_(std::move(movie)), sounds_(sounds), sound_(sounds.play_film(*movie_)) {}

Film::~Film() { sounds_.stop_film(sound_); }

bool Film::play(double seconds) {
    if (!has_begun_) {
        has_begun_ = true;
        return movie_->play(0);
    }
    // The sound goes on even if nobody could draw for a while.
    const double behind = sounds_.audio().position(sound_) - movie_->time();
    return movie_->play(std::max(seconds, behind));
}

bool Film::is_over() const { return movie_->has_ended() && !sounds_.is_playing(sound_); }

}  // namespace ors::app
