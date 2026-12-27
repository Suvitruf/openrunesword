// Nobody looks at the screen: windows are not shown, their first button is pressed.
#pragma once

#include <string>
#include <utility>
#include <vector>

#include "core/game/host.h"

namespace ors::core {

class SilentHost : public Host {
public:
    Task<Answer> show(Dialog dialog) override {
        co_return Answer{.button = dialog.buttons.front(), .text = {}};
    }
    Task<> show_scene(Scene) override { co_return; }
    Task<CreaturePtr> choose_creature(std::vector<CreaturePtr>) override { co_return nullptr; }
    Task<ItemPtr> choose_item(std::vector<ItemPtr>) override { co_return nullptr; }
    void show_map() override {}
    Task<> show_ground() override { co_return; }
    Task<> show_talk(Talk&) override { co_return; }
    Task<> show_shop(const Shop&) override { co_return; }
    Task<> show_moment(Moment) override { co_return; }
    Task<> play_effect(Effect) override { co_return; }
    Task<> animate(CreaturePtr, std::string, int) override { co_return; }
    void show_line(const Message&) override {}
    void show_brief(CreaturePtr, Message) override {}
    void light_runes(std::vector<int>) override {}
    void refuse() override {}
    Task<> play_sound(std::string, bool) override { co_return; }
    void play_music(std::string) override {}
    Task<> play_video(std::string) override { co_return; }
    Task<bool> show_trace(std::string, std::vector<std::string>) override { co_return true; }
};

}  // namespace ors::core
