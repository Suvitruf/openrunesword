// Works instead of a person: for tests and for pictures of the windows. The window is hidden, and
// time goes in equal steps, so the same script always gives the same result.
#pragma once

#include <imgui.h>

#include <deque>
#include <optional>
#include <string>
#include <string_view>

#include "engine/file_dialog.h"

namespace ors::creator {

/// A script has one command per line. Widgets are found by their names: most of them are keys of
/// phrases, see Gui, and lines of the trees have the text that the author sees.
///
///     click menu.file            also `double` and `right`
///     click "line Oh No A Scorpion"
///     drag "line Wolf" "line Cave"
///     set field.strength 20      replaces what is in a field
///     type some words
///     key ctrl+s                 names of ImGui: "Delete", "F3", "DownArrow"
///     hold shift                 until `release shift`
///     point "line Wolf"          only moves the mouse
///     wheel -2                   notches, more than zero is up
///     answer "C:/My Tome.zip"    what the author chooses in a window of the system, or nothing
///     wait 30                    frames
///     shot map.png               saves what the command before has left in the window
///
/// Empty lines and lines that start with # are skipped.
class Robot {
public:
    static constexpr float seconds_per_frame = 1.0F / 60;

    /// These commands come after the others. False if there is a mistake in the script, the log has
    /// the reason, and nothing is added.
    bool add(std::string_view script);

    /// Where the system asks for files.
    void set_file_dialog(engine::FileDialog& dialog) { file_dialog_ = &dialog; }

    /// Moves the mouse and presses buttons. Comes before ImGui::NewFrame(). False if there is
    /// nothing more to do.
    bool begin_frame(ImGuiIO& io);

    /// The last widget has this name.
    void note(std::string_view name);
    /// What the robot looks for now, empty if nothing. For things that are not widgets: whoever
    /// has them tells the place.
    std::string_view wanted() const { return wanted_; }
    void found(ImVec2 place);

    /// The frame that has just been drawn must be saved to this file. Usually empty.
    const std::string& screenshot() const { return screenshot_; }
    /// Something was not there, the log names it.
    bool has_failed() const { return failed_; }

private:
    struct Action {
        enum class Type { Wait, Go, Button, Wheel, Key, Text, Answer, Shot };
        Type type = Type::Wait;
        std::string text{};  // of a widget, a file, or the text to type. Files are lines of it
        int number = 0;      // a button, or a key with modifiers, or how far a wheel turns
        bool down = false;
        bool repeated = false;  // the second half of a double click
    };

    void fail(const std::string& reason);
    /// Something is not there yet. False if the robot has waited too long.
    bool wait_for(const std::string& what);

    std::deque<Action> actions_;
    std::string wanted_;
    std::optional<ImVec2> place_;       // where it has been found in the last frame
    int order_ = -1;                    // of its window: the one in front counts
    std::optional<ImVec2> last_place_;  // in the frame before, windows may still move
    int patience_ = 0;
    std::string screenshot_;
    engine::FileDialog* file_dialog_ = nullptr;
    bool failed_ = false;
};

}  // namespace ors::creator
