// The journal lies on the map: what has happened, quests and a small map. The party can go on
// walking meanwhile.
#pragma once

#include <optional>
#include <vector>

#include "app/ui/ui.h"
#include "core/game/game.h"
#include "core/game/journal.h"

namespace ors::app {

class JournalPanel {
public:
    explicit JournalPanel(const core::Game& game) : game_(game) {}

    /// Opens the page that the player has seen last.
    void open();
    void close() { open_ = false; }
    bool is_open() const { return open_; }

    /// The map below does not get the mouse where the panel lies.
    void frame(Ui& ui);

private:
    enum class Page { Entries, Quests, Map };

    void draw_tabs(Ui& ui);
    void draw_entries(Ui& ui, const std::vector<core::JournalEntry>& entries);
    void draw_map(Ui& ui);
    void read_drag(Ui& ui);
    SDL_FRect at(float x, float y, float w, float h) const {
        return {corner_.x + x, corner_.y + y, w, h};
    }

    const core::Game& game_;
    bool open_ = false;
    Page page_ = Page::Entries;
    int entry_ = 0;
    SDL_FPoint corner_;                 // of the panel on the screen
    std::optional<SDL_FPoint> grip_{};  // the mouse in the panel while the player moves it

    std::optional<SDL_FPoint> map_grip_{};  // the same for the small map
    SDL_FPoint map_shift_{};                // from the party to the middle of the small map
};

}  // namespace ors::app
