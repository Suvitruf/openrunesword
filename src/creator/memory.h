// What the editor remembers till the next time. Kept in the folder of the player, the settings of
// the game are in another file.
#pragma once

#include <optional>
#include <string>
#include <string_view>
#include <vector>

#include "core/player_files.h"
#include "l10n/language.h"

namespace ors::creator {

struct Memory {
    std::optional<l10n::Language> language;  // empty: the same as in the game
    std::vector<std::string> recent;         // tomes, the last one is the first: "Tomes/A/A.tom"
    bool sorted = false;                     // the trees are in alphabetical order
    bool library = false;                    // its window is open
    int width = 0;                           // of the window. 0: it fits the display
    int height = 0;
    bool maximized = true;
    std::string folder;  // where the author has taken a file from, or put one, the last time
    std::string layout;  // of the windows inside, in the format of ImGui

    /// This tome was the last one that the author has worked on.
    void remember_tome(const std::string& name);
    void forget_tome(const std::string& name);

    static Memory from_json(std::string_view json);
    std::string to_json() const;

    static Memory load(const core::PlayerFiles& files);
    bool save(core::PlayerFiles& files) const;

    friend bool operator==(const Memory&, const Memory&) = default;
};

}  // namespace ors::creator
