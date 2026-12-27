// Widgets of Dear ImGui with phrases in the language of the author.
#pragma once

#include <imgui.h>

#include <initializer_list>
#include <string>
#include <string_view>

#include "creator/robot.h"
#include "l10n/string_table.h"

namespace ors::creator {

/// Letters of the same width, for scripts.
ImFont* code_font();
/// For everything else.
ImFont* usual_font();

/// Every widget is named by the key of its phrase. The robot finds it by the same name.
class Gui {
public:
    /// Without a robot it is null.
    Gui(const l10n::StringTable& strings, Robot* robot) : strings_(strings), robot_(robot) {}

    std::string text(std::string_view key,
                     std::initializer_list<l10n::Parameter> parameters = {}) const {
        return strings_.text(key, parameters);
    }
    bool has_text(std::string_view key) const { return strings_.contains(key); }
    l10n::Language language() const { return strings_.language(); }

    /// The label for a widget: ImGui shows the phrase and remembers the widget by its key.
    std::string label(std::string_view key) const { return named(text(key), key); }
    static std::string named(std::string_view shown, std::string_view name) {
        return std::string(shown) + "###" + std::string(name);
    }

    /// The last widget has this name for the robot.
    void note(std::string_view name) const {
        if (robot_ != nullptr) {
            robot_->note(name);
        }
    }
    Robot* robot() const { return robot_; }

    bool button(std::string_view key) const;
    /// A triangle to hear or to see something, and a square to stop it.
    bool play_button(std::string_view name, bool is_playing) const;
    /// Then ImGui::EndMenu().
    bool begin_menu(std::string_view key, bool enabled = true) const;
    bool menu_item(std::string_view key, const char* shortcut = nullptr, bool enabled = true,
                   bool checked = false) const;
    /// Then ImGui::EndTabItem().
    bool begin_tab(std::string_view key) const;
    bool checkbox(std::string_view key, bool& on) const;
    void title(std::string_view key) const { ImGui::SeparatorText(text(key).c_str()); }
    /// Some lines of a text for a dialog, whose width depends on what is in it.
    static void words(std::string_view shown);
    /// Appears if the mouse stays over the last widget.
    void hint(std::string_view shown) const;
    /// The same with the phrase "item.bulk.hint" for "item.bulk", if there is one.
    void explain(std::string_view key) const;

private:
    const l10n::StringTable& strings_;
    Robot* robot_;
};

}  // namespace ors::creator
