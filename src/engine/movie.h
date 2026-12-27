// Films: MPEG-1 video and MP2 sound inside an MPEG program stream. AVI and MPEG-2 cannot be read.
#pragma once

#include <memory>
#include <string>

#include "engine/audio.h"
#include "engine/picture.h"

struct plm_t;

namespace ors::engine {

class Movie {
public:
    /// Null if the bytes are not a film.
    static std::unique_ptr<Movie> open(std::string bytes);

    /// Lets the time pass. True if there is another frame to see now, the first call has one.
    bool play(double seconds);
    /// How long it has been playing, in seconds.
    double time() const { return time_; }
    /// The last frame has been seen long enough.
    bool has_ended() const { return ended_; }
    const Picture& frame() const { return frame_; }

    /// All that can be heard, empty if the film is silent.
    Samples sound();

private:
    explicit Movie(std::string bytes);

    struct Close {
        void operator()(plm_t* film) const;
    };
    using Film = std::unique_ptr<plm_t, Close>;
    Film new_film();

    std::string bytes_;  // the decoder reads them all the time
    Film film_;
    double time_ = 0;
    int frames_ = 0;  // how many have been decoded
    bool ended_ = false;
    Picture frame_;
};

}  // namespace ors::engine
