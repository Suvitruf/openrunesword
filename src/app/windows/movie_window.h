// A film on the empty screen. It goes away at the end, or when the player has seen enough.
#pragma once

#include <memory>
#include <utility>

#include "app/film.h"
#include "app/ui/window.h"

namespace ors::app {

class MovieWindow : public Window {
public:
    MovieWindow(std::unique_ptr<engine::Movie> movie, Sounds& sounds)
        : film_(std::move(movie), sounds) {}

    void frame(Ui& ui) override;
    bool hides_others() const override { return true; }

private:
    Film film_;
    engine::Texture picture_;
};

}  // namespace ors::app
