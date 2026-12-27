// What a key means. Screens know actions and not keys, so other devices can be added.
#pragma once

#include "app/ui/input.h"

namespace ors::app {

enum class Action {
    None,
    // Cells lie along diagonals: left on the keyboard is down-left on the screen, and so on.
    StepLeft,
    StepRight,
    StepUp,
    StepDown,
    ScrollLeft,
    ScrollRight,
    ScrollUp,
    ScrollDown,
    Equip,
    Status,
    Search,
    Talk,
    Skills,
    QuickSkill,  // the one that the player has given to the right button of the mouse
    Listen,
    Open,
    Camp,
    Journal,
    PreviousMember,
    NextMember,
    Defend,
    Guard,
    Wait,
    Flee,
    Menu,
    Save,
    Load,
    Music,
    Sound,
    Speed,
    Quit,
    Debug,
};

/// Keys of the original, 2004:Dt_Main.frm:8902. A browser takes some combinations with Ctrl
/// for itself, so these actions have a second key.
Action action_for(const Key& key);

/// The player may have pressed this at any moment, and it has to be done as soon as possible.
bool is_about_program(Action action);

/// Changes a setting. That works at any moment, even while others have their turns.
bool is_setting(Action action);

}  // namespace ors::app
