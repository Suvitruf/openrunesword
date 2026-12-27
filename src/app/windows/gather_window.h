// The player gathers a party: characters on the left are free, those on the right go into the tome.
#pragma once

#include <optional>
#include <string_view>
#include <vector>

#include "app/ui/list_box.h"
#include "app/ui/window.h"
#include "core/game/gathering.h"

namespace ors::app {

struct GatherRequest {
    enum class Kind { Play, Create, AddReady, Dismiss };
    Kind kind = Kind::Play;
    core::CreaturePtr character{};  // only for Dismiss
};

class GatherWindow : public AskingWindow<GatherRequest> {
public:
    using Request = GatherRequest;
    explicit GatherWindow(core::Gathering& gathering) : gathering_(gathering) {}

    void frame(Ui& ui) override;

    /// Shows the character in the list.
    void choose(std::string_view name);

private:
    struct Drag {
        core::CreaturePtr creature;
        bool from_party = false;
        SDL_FPoint grip;  // the mouse in the picture
        bool moved = false;
    };

    void draw_available(Ui& ui);
    void draw_character(Ui& ui, const core::CreaturePtr& character, const SDL_FRect& area,
                        bool chosen);
    void draw_party(Ui& ui);
    void draw_buttons(Ui& ui);
    void read_drag(Ui& ui);
    void take(Ui& ui, const core::CreaturePtr& creature, const SDL_FRect& face, bool from_party);
    void drop(Ui& ui, SDL_FPoint point);
    core::CreaturePtr chosen() const;

    core::Gathering& gathering_;
    std::vector<core::CreaturePtr> available_;  // as it is in this frame
    ListBox list_;
    std::optional<Drag> drag_;
};

}  // namespace ors::app
