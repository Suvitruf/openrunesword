// A picture and a text on the empty screen. Any key or a click goes on.
#pragma once

#include "app/ui/window.h"
#include "core/game/host.h"

namespace ors::app {

class SceneWindow : public Window {
public:
    explicit SceneWindow(core::Scene scene) : scene_(std::move(scene)) {}

    void frame(Ui& ui) override;
    bool hides_others() const override { return true; }

private:
    core::Scene scene_;
};

}  // namespace ors::app
