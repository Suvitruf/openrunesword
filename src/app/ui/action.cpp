#include "app/ui/action.h"

namespace ors::app {

Action action_for(const Key& key) {
    if (key.ctrl) {
        switch (key.code) {
            case SDLK_S: return Action::Save;
            case SDLK_L: return Action::Load;
            case SDLK_M: return Action::Music;
            case SDLK_W: return Action::Sound;
            case SDLK_Z: return Action::Speed;
            case SDLK_Q:
            case SDLK_X: return Action::Quit;
            case SDLK_D: return Action::Debug;
            default: return Action::None;
        }
    }
    if (key.shift) {
        switch (key.code) {
            case SDLK_LEFT: return Action::ScrollLeft;
            case SDLK_RIGHT: return Action::ScrollRight;
            case SDLK_UP: return Action::ScrollUp;
            case SDLK_DOWN: return Action::ScrollDown;
            default: break;
        }
    }
    switch (key.code) {
        case SDLK_LEFT: return Action::StepLeft;
        case SDLK_RIGHT: return Action::StepRight;
        case SDLK_UP: return Action::StepUp;
        case SDLK_DOWN: return Action::StepDown;
        case SDLK_E:
        case SDLK_I: return Action::Equip;
        case SDLK_Z: return Action::Status;
        case SDLK_S: return Action::Search;
        case SDLK_T: return Action::Talk;
        case SDLK_K: return Action::Skills;
        case SDLK_L: return Action::Listen;
        case SDLK_O: return Action::Open;
        case SDLK_C: return Action::Camp;  // the original had no key for it
        case SDLK_J: return Action::Journal;
        case SDLK_LEFTBRACKET: return Action::PreviousMember;  // new
        case SDLK_RIGHTBRACKET: return Action::NextMember;
        case SDLK_D: return Action::Defend;  // the same
        case SDLK_G: return Action::Guard;
        case SDLK_W: return Action::Wait;
        case SDLK_ESCAPE: return Action::Menu;
        case SDLK_F2: return Action::Save;
        case SDLK_F3: return Action::Load;
        case SDLK_F6: return Action::Music;
        case SDLK_F7: return Action::Sound;
        case SDLK_F8: return Action::Speed;
        case SDLK_F9: return Action::Debug;
        default: return Action::None;
    }
}

bool is_about_program(Action action) {
    switch (action) {
        case Action::Menu:
        case Action::Save:
        case Action::Load:
        case Action::Quit: return true;
        default: return false;
    }
}

bool is_setting(Action action) {
    switch (action) {
        case Action::Music:
        case Action::Sound:
        case Action::Speed:
        case Action::Debug: return true;
        default: return false;
    }
}

}  // namespace ors::app
