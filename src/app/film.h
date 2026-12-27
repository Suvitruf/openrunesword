// A film together with its sound.
#pragma once

#include <memory>

#include "app/sounds.h"
#include "engine/movie.h"

namespace ors::app {

/// Its sound begins at once, and the music is silent as long as this object lives.
class Film {
public:
    Film(std::unique_ptr<engine::Movie> movie, Sounds& sounds);
    ~Film();
    Film(const Film&) = delete;
    Film& operator=(const Film&) = delete;

    /// Lets the time pass. True if there is another frame to see now.
    bool play(double seconds);
    const engine::Picture& frame() const { return movie_->frame(); }
    /// There is nothing more to see or to hear.
    bool is_over() const;

private:
    std::unique_ptr<engine::Movie> movie_;
    Sounds& sounds_;
    int sound_;
    bool has_begun_ = false;
};

}  // namespace ors::app
