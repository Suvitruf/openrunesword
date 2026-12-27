// What the player can change in the game. Everything acts at once, see App::follow_settings().
#pragma once

#include <vector>

#include "app/settings.h"
#include "app/ui/list_box.h"
#include "app/ui/window.h"
#include "core/world.h"

namespace ors::app {

/// The system has to ask the player for the folder of RuneSword 2.6.
struct FolderRequest {};

class OptionsWindow : public AskingWindow<FolderRequest> {
public:
    using Request = FolderRequest;

    /// The worlds are null if the player cannot connect RuneSword 2.6 now: a tome that goes on
    /// may need its files, and on a phone nobody can choose a folder.
    explicit OptionsWindow(Settings& settings, const std::vector<core::World>* worlds = nullptr)
        : settings_(settings), worlds_(worlds) {}

    void frame(Ui& ui) override;

private:
    void draw_paper(Ui& ui);
    void draw_community(Ui& ui, float y);

    Settings& settings_;
    const std::vector<core::World>* worlds_;
    ListBox list_;
};

}  // namespace ors::app
