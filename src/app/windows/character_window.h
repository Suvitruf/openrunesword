// A new character: where from, what they can do, how they look and what they are called.
#pragma once

#include <array>
#include <string>
#include <vector>

#include "app/ui/list_box.h"
#include "app/ui/text_field.h"
#include "app/ui/window.h"
#include "core/game/character.h"

namespace ors::app {

struct CharacterRequest {
    const core::Kingdom* kingdom = nullptr;  // null if the player wants to see the next world
    core::NewCharacter character{};
};

/// Asks to save the character in the end.
class CharacterWindow : public AskingWindow<CharacterRequest> {
public:
    using Request = CharacterRequest;
    CharacterWindow(const core::World& world, core::vb::Random& random, bool may_change_world)
        : world_(&world), random_(random), may_change_world_(may_change_world) {}

    void frame(Ui& ui) override;

    /// The player begins anew there.
    void show_world(const core::World& world);

private:
    enum class Page { Kingdom, Skills, Look, Name };

    void draw_kingdom(Ui& ui);
    void draw_skills(Ui& ui);
    void draw_look(Ui& ui);
    void draw_name(Ui& ui);
    /// How the character looks and what they are, on the paper.
    void draw_figure(Ui& ui);
    /// The buttons to the previous page and to the next one.
    void draw_buttons(Ui& ui, std::string_view back, std::string_view next);
    void open_previous();
    void open_next(Ui& ui);

    void suggest_names(Ui& ui);
    void turn_skill(Ui& ui, std::size_t skill);
    int points_left() const;
    void choose_sex(bool male);
    const core::Kingdom& kingdom() const { return world_->kingdoms[kingdom_]; }
    core::Kingdom::Picture picture() const;

    const core::World* world_;
    core::vb::Random& random_;
    bool may_change_world_;
    Page page_ = Page::Kingdom;

    std::size_t kingdom_ = 0;
    std::vector<core::TriggerPtr> skills_;  // of the kingdom
    std::vector<bool> has_skill_;
    ListBox skill_list_;
    std::vector<core::Kingdom::Picture> pictures_;  // for a man or for a woman
    std::size_t picture_ = 0;
    bool male_ = true;
    std::array<std::string, 12> names_;
    ListBox name_list_;
    TextField name_{20};
};

}  // namespace ors::app
