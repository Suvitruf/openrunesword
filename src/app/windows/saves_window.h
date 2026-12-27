// Saved games: the player goes on with one of them, or saves the game that is played now.
#pragma once

#include <optional>
#include <string>
#include <vector>

#include "app/ui/list_box.h"
#include "app/ui/text_field.h"
#include "app/ui/window.h"
#include "core/game/saves.h"

namespace ors::app {

struct SavesRequest {
    enum class Kind { Load, Save, Replace, Delete };
    Kind kind = Kind::Load;
    core::SavedGame game{};  // not for Save
    std::string name{};      // for Save and Replace
};

class SavesWindow : public AskingWindow<SavesRequest> {
public:
    using Request = SavesRequest;

    /// To load. The list may change while a request is carried out.
    SavesWindow(const core::PlayerFiles& files, const std::vector<core::SavedGame>& games)
        : files_(files), games_(games) {}
    /// To save: how the game will look in the list, and a PNG file with its picture.
    SavesWindow(const core::PlayerFiles& files, const std::vector<core::SavedGame>& games,
                core::SavedGame current, std::string picture);

    void frame(Ui& ui) override;

private:
    void draw_list(Ui& ui);
    void draw_paper(Ui& ui);
    void draw_buttons(Ui& ui);
    /// Null if none.
    const core::SavedGame* chosen() const;

    const core::PlayerFiles& files_;
    const std::vector<core::SavedGame>& games_;
    std::optional<core::SavedGame> current_;
    std::string current_picture_;
    ListBox list_;
    bool opened_ = false;  // with a double click
    TextField name_{30};

    std::optional<int> shown_;  // whose picture is below, the number of the saved game
    engine::Texture picture_;
};

}  // namespace ors::app
