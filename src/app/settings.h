// What the player has chosen. Kept in the folder of the player.
#pragma once

#include <optional>
#include <string>
#include <string_view>

#include "core/player_files.h"
#include "engine/platform.h"
#include "l10n/language.h"

namespace ors::app {

/// The meaning of each one is explained to the player on the screen of options,
/// the defaults are those of 2004:Dt_Main.frm:8457.
struct Settings {
    static constexpr int fastest = 20;

    std::optional<l10n::Language> language;  // empty: the language of the system
    bool full_screen = engine::has_whole_display();
    std::string skin = "WoodWeave";
    std::string dice = "Bone White.bmp";
    bool sound = true;
    bool music = true;
    int sound_volume = 100;  // percent
    int music_volume = 60;
    int speed = 12;           // from 1 to the fastest
    bool show_dice = true;    // rolls of dice are shown in a fight
    bool overswing = true;    // an attack is allowed when action points run out
    bool click_sound = true;  // buttons click
    bool auto_end_turn = false;
    bool fast_move = false;
    bool skills_on_right_click = true;
    bool debug = false;
    std::string world = "Roster";  // where new tomes and characters are, see core::World::folder
    std::string community;         // the folder of an installed 2.6.x. Empty: the usual places

    /// Unknown names and wrong values are skipped, so old and new versions understand each other.
    static Settings from_json(std::string_view json);
    std::string to_json() const;

    static Settings load(const core::PlayerFiles& files);
    bool save(core::PlayerFiles& files) const;

    friend bool operator==(const Settings&, const Settings&) = default;
};

}  // namespace ors::app
