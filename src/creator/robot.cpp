#include "creator/robot.h"

#include <imgui_internal.h>

#include <algorithm>
#include <array>
#include <charconv>
#include <cmath>
#include <utility>
#include <vector>

#include "core/log.h"
#include "core/text.h"

namespace ors::creator {
namespace {

// A window that opens now has all its widgets in a few frames.
constexpr int most_frames = 60;

/// Words are divided by spaces, a word with spaces is in quotation marks.
std::vector<std::string> words_of(std::string_view line) {
    std::vector<std::string> words;
    while (!(line = core::trim(line)).empty()) {
        const bool quoted = line.front() == '"';
        if (quoted) {
            line.remove_prefix(1);
        }
        const std::size_t end = std::min(line.find(quoted ? '"' : ' '), line.size());
        words.emplace_back(line.substr(0, end));
        line.remove_prefix(std::min(end + 1, line.size()));
    }
    return words;
}

constexpr std::array modifier_names{std::pair{"ctrl+", ImGuiMod_Ctrl},
                                    std::pair{"shift+", ImGuiMod_Shift},
                                    std::pair{"alt+", ImGuiMod_Alt}};

/// "ctrl+s", "Delete" or only "shift", zero if there is no such key.
int find_key(std::string_view name) {
    int modifiers = 0;
    for (const auto& [prefix, modifier] : modifier_names) {
        if (core::to_lower(name).starts_with(prefix)) {
            modifiers |= modifier;
            name.remove_prefix(std::string_view(prefix).size());
        }
    }
    for (const auto& [prefix, modifier] : modifier_names) {
        if (core::to_lower(name) + "+" == prefix) {
            return modifiers | modifier;
        }
    }
    for (int key = ImGuiKey_NamedKey_BEGIN; key < ImGuiKey_NamedKey_END; ++key) {
        if (core::equal_ignoring_case(ImGui::GetKeyName(static_cast<ImGuiKey>(key)), name)) {
            return modifiers | key;
        }
    }
    return 0;
}

int number_in(std::string_view text) {
    int number = 0;
    std::from_chars(text.data(), text.data() + text.size(), number);
    return number;
}

void press(ImGuiIO& io, int key, bool down) {
    for (const auto& [modifier, real_key] : {std::pair{ImGuiMod_Ctrl, ImGuiKey_LeftCtrl},
                                             std::pair{ImGuiMod_Shift, ImGuiKey_LeftShift},
                                             std::pair{ImGuiMod_Alt, ImGuiKey_LeftAlt}}) {
        if ((key & modifier) != 0) {
            io.AddKeyEvent(static_cast<ImGuiKey>(modifier), down);
            io.AddKeyEvent(real_key, down);
        }
    }
    io.AddKeyEvent(static_cast<ImGuiKey>(key & ~ImGuiMod_Mask_), down);
}

}  // namespace

bool Robot::add(std::string_view script) {
    using Type = Action::Type;
    std::deque<Action> actions;
    const auto click = [&](const std::string& name, int button, int times) {
        actions.push_back({Type::Go, name});
        for (int i = 0; i < times; ++i) {
            actions.push_back({Type::Button, {}, button, true, i > 0});
            actions.push_back({Type::Button, {}, button, false});
        }
    };
    const auto key = [&](int code) {
        // No hand is so quick: a widget that has just been clicked still takes all keys.
        actions.push_back({Type::Wait, {}, 2});
        actions.push_back({Type::Key, {}, code, true});
        actions.push_back({Type::Key, {}, code, false});
    };
    while (!script.empty()) {
        std::string_view line = script.substr(0, script.find('\n'));
        script.remove_prefix(std::min(line.size() + 1, script.size()));
        line = core::trim(line.substr(0, line.find('\r')));
        if (line.empty() || line.front() == '#') {
            continue;
        }
        const std::vector<std::string> words = words_of(line);
        const std::string& command = words[0];
        const std::string first = words.size() > 1 ? words[1] : "";
        // Everything after the command, or after the widget.
        const auto rest = [&](std::size_t skipped) {
            std::string_view text = line;
            for (std::size_t i = 0; i < skipped; ++i) {
                const std::size_t at = text.find(words[i]) + words[i].size();
                text.remove_prefix(std::min(text.find(' ', at), text.size()));
                text = core::trim(text);
            }
            return std::string(text);
        };
        bool is_right = words.size() == 2;
        if (command == "click") {
            click(first, ImGuiMouseButton_Left, 1);
        } else if (command == "double") {
            click(first, ImGuiMouseButton_Left, 2);
        } else if (command == "right") {
            click(first, ImGuiMouseButton_Right, 1);
        } else if (command == "drag") {
            is_right = words.size() == 3;
            if (is_right) {
                actions.push_back({Type::Go, first});
                actions.push_back({Type::Button, {}, ImGuiMouseButton_Left, true});
                actions.push_back({Type::Go, words[2]});
                actions.push_back({Type::Wait, {}, 2});  // the target sees what comes
                actions.push_back({Type::Button, {}, ImGuiMouseButton_Left, false});
            }
        } else if (command == "set") {
            is_right = words.size() >= 2;
            click(first, ImGuiMouseButton_Left, 1);
            key(ImGuiMod_Ctrl | ImGuiKey_A);
            key(ImGuiKey_Delete);
            actions.push_back({Type::Text, rest(2)});
            // The end of the work with any field, also with one of several lines.
            key(ImGuiMod_Ctrl | ImGuiKey_Enter);
        } else if (command == "type") {
            is_right = words.size() >= 2;
            actions.push_back({Type::Text, rest(1)});
        } else if (command == "key") {
            const int code = find_key(first);
            is_right = is_right && code != 0;
            key(code);
        } else if (command == "hold" || command == "release") {
            const int code = find_key(first);
            is_right = is_right && code != 0;
            actions.push_back({Type::Key, {}, code, command == "hold"});
        } else if (command == "answer") {
            is_right = words.size() >= 2;
            std::string files;
            for (std::size_t i = 1; i < words.size(); ++i) {
                files += words[i] + '\n';
            }
            actions.push_back({Type::Answer, files});
        } else if (command == "point") {
            actions.push_back({Type::Go, first});
        } else if (command == "wheel") {
            const int notches = number_in(first);
            is_right = is_right && notches != 0;
            actions.push_back({Type::Wheel, {}, notches});
        } else if (command == "wait") {
            const int frames = number_in(first);
            is_right = is_right && frames > 0;
            actions.push_back({Type::Wait, {}, frames});
        } else if (command == "shot") {
            actions.push_back({Type::Shot, first});
        } else {
            is_right = false;
        }
        if (!is_right) {
            core::log_error("The robot does not understand: {}", line);
            return false;
        }
    }
    actions_.insert(actions_.end(), actions.begin(), actions.end());
    return true;
}

bool Robot::begin_frame(ImGuiIO& io) {
    screenshot_.clear();
    if (failed_ || actions_.empty()) {
        return false;
    }
    Action& action = actions_.front();
    switch (action.type) {
        case Action::Type::Wait:
            if (--action.number > 0) {
                return true;
            }
            break;
        case Action::Type::Go: {
            const std::optional<ImVec2> place = std::exchange(place_, std::nullopt);
            const std::optional<ImVec2> before = std::exchange(last_place_, place);
            order_ = -1;
            const bool stays = place && before && std::abs(place->x - before->x) < 1 &&
                               std::abs(place->y - before->y) < 1;
            if (!stays) {
                wanted_ = action.text;
                return wait_for(action.text);
            }
            io.AddMousePosEvent(place->x, place->y);
            wanted_.clear();
            last_place_.reset();
            patience_ = 0;
            break;
        }
        case Action::Type::Button:
            if (action.down && !action.repeated) {  // two quick commands are no double click
                io.MouseClickedTime[action.number] = -io.MouseDoubleClickTime * 2;
            }
            io.AddMouseButtonEvent(action.number, action.down);
            break;
        case Action::Type::Key: press(io, action.number, action.down); break;
        case Action::Type::Wheel:
            io.AddMouseWheelEvent(0, static_cast<float>(action.number));
            break;
        case Action::Type::Text: io.AddInputCharactersUTF8(action.text.c_str()); break;
        case Action::Type::Answer: {
            if (file_dialog_ == nullptr || !file_dialog_->is_open()) {
                return wait_for("question about a file");
            }
            engine::FileDialog::Answer answer;
            for (std::string_view rest = action.text; !rest.empty();) {
                const std::string_view file = rest.substr(0, rest.find('\n'));
                rest.remove_prefix(file.size() + 1);
                if (!file.empty()) {
                    answer.files.emplace_back(file);
                }
            }
            file_dialog_->give_answer(std::move(answer));
            patience_ = 0;
            break;
        }
        case Action::Type::Shot: screenshot_ = action.text; break;
    }
    actions_.pop_front();
    return true;
}

void Robot::note(std::string_view name) {
    if (wanted_.empty() || name != wanted_) {
        return;
    }
    const ImVec2 corner = ImGui::GetItemRectMin();
    const ImVec2 end = ImGui::GetItemRectMax();
    // Long lines begin on the left, and the arrow of a tree is not the line.
    const ImVec2 middle(std::min((corner.x + end.x) / 2, corner.x + 200), (corner.y + end.y) / 2);
    const ImRect visible = ImGui::GetCurrentWindow()->ClipRect;
    if (!visible.Contains(middle)) {
        ImGui::SetScrollHereY();
        ImGui::SetScrollHereX();
        return;
    }
    found(middle);
}

void Robot::found(ImVec2 place) {
    const int order = ImGui::GetCurrentWindow()->RootWindow->FocusOrder;
    if (order > order_) {  // of several with one name in the same window the first one counts
        order_ = order;
        place_ = place;
    }
}

bool Robot::wait_for(const std::string& what) {
    if (patience_++ < most_frames) {
        return true;
    }
    fail("There is no " + what);
    return false;
}

void Robot::fail(const std::string& reason) {
    core::log_error("The robot has stopped: {}", reason);
    failed_ = true;
    actions_.clear();
    wanted_.clear();
}

}  // namespace ors::creator
