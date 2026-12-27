// Skills and spells of the active creature.
#pragma once

#include <optional>

#include "app/party_panel.h"
#include "app/ui/list_box.h"
#include "app/ui/window.h"
#include "core/game/skills.h"

namespace ors::app {

struct SkillsRequest {
    enum class Kind { Raise, Lower, ChooseMember };
    Kind kind = Kind::Raise;
    core::TriggerPtr skill{};
    core::CreaturePtr member{};
};

class SkillsWindow : public AskingWindow<SkillsRequest> {
public:
    using Request = SkillsRequest;

    SkillsWindow(const core::Game& game, PartyPanel& party_panel)
        : game_(game), party_panel_(party_panel) {}

    void frame(Ui& ui) override;

    /// What to use after the window is closed. Nothing if the player just looked.
    const std::optional<core::Skill>& used() const { return used_; }

private:
    void draw_skill(Ui& ui, const core::Skill& skill);
    void draw_runes(Ui& ui, const core::Trigger& spell);
    void read_keys(Ui& ui, const core::Skill* skill);

    const core::Game& game_;
    PartyPanel& party_panel_;
    core::CreaturePtr shown_;  // whose skills the list has
    ListBox list_;
    std::optional<core::Skill> used_;
};

}  // namespace ors::app
