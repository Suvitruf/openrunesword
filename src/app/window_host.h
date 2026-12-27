// Answers the rules with windows. The game and the menu before it have this in common.
#pragma once

#include <string>
#include <vector>

#include "app/brief_messages.h"
#include "app/settings.h"
#include "app/ui/window.h"
#include "core/game/host.h"

namespace ors::app {

class WindowHost : public core::Host {
public:
    const WindowStack& windows() const { return windows_; }
    const BriefMessages& brief() const { return brief_; }

    core::Task<core::Answer> show(core::Dialog dialog) override;
    core::Task<> show_scene(core::Scene scene) override;
    core::Task<core::CreaturePtr> choose_creature(
        std::vector<core::CreaturePtr> creatures) override;
    core::Task<core::ItemPtr> choose_item(std::vector<core::ItemPtr> items) override;
    void show_brief(core::CreaturePtr speaker, core::Message text) override;
    void refuse() override;
    core::Task<> play_sound(std::string name, bool wait) override;
    void play_music(std::string name) override;
    core::Task<> play_video(std::string name) override;
    core::Task<bool> show_trace(std::string title, std::vector<std::string> lines) override;

    // There is no map and there are no battles.
    void show_map() override {}
    core::Task<> show_ground() override { co_return; }
    core::Task<> show_talk(core::Talk& /*talk*/) override { co_return; }
    core::Task<> show_shop(const core::Shop& /*shop*/) override { co_return; }
    core::Task<> show_moment(core::Moment /*moment*/) override { co_return; }
    core::Task<> play_effect(core::Effect /*effect*/) override { co_return; }
    core::Task<> animate(core::CreaturePtr /*creature*/, std::string /*film*/,
                         int /*frames*/) override {
        co_return;
    }
    void show_line(const core::Message& /*message*/) override {}
    void light_runes(std::vector<int> /*runes*/) override {}

protected:
    WindowHost(Ui& ui, Settings& settings);

    /// Goes on with the rules and draws everything. Call it once per frame.
    void draw_frame();

    void forget_brief() { brief_.clear(); }

    Ui& ui_;
    Settings& settings_;
    core::Scheduler scheduler_;
    WindowStack windows_;
    double clock_ = 0;  // seconds

private:
    BriefMessages brief_;
};

}  // namespace ors::app
