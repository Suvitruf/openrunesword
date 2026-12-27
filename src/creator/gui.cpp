#include "creator/gui.h"

#include <cmath>

namespace ors::creator {

// See Editor::load_fonts().
ImFont* code_font() { return ImGui::GetIO().Fonts->Fonts.back(); }
ImFont* usual_font() { return ImGui::GetIO().Fonts->Fonts.front(); }

bool Gui::button(std::string_view key) const {
    const bool pressed = ImGui::Button(label(key).c_str());
    note(key);
    return pressed;
}

bool Gui::play_button(std::string_view name, bool is_playing) const {
    const std::string id = named("", name);
    const float side = ImGui::GetFrameHeight();
    const ImVec2 corner = ImGui::GetCursorScreenPos();
    bool pressed = false;
    if (is_playing) {
        pressed = ImGui::Button(id.c_str(), {side, side});
        const float margin = std::floor(side * 0.3F);
        ImGui::GetWindowDrawList()->AddRectFilled(
            {corner.x + margin, corner.y + margin},
            {corner.x + side - margin, corner.y + side - margin},
            ImGui::GetColorU32(ImGuiCol_Text));
    } else {
        pressed = ImGui::ArrowButton(id.c_str(), ImGuiDir_Right);
    }
    note(name);
    return pressed;
}

bool Gui::begin_menu(std::string_view key, bool enabled) const {
    const bool open = ImGui::BeginMenu(label(key).c_str(), enabled);
    if (!open) {
        note(key);  // of an open one the last widget is something else
    }
    return open;
}

bool Gui::menu_item(std::string_view key, const char* shortcut, bool enabled, bool checked) const {
    const bool chosen = ImGui::MenuItem(label(key).c_str(), shortcut, checked, enabled);
    note(key);
    return chosen;
}

bool Gui::begin_tab(std::string_view key) const {
    const bool open = ImGui::BeginTabItem(label(key).c_str());
    note(key);
    return open;
}

bool Gui::checkbox(std::string_view key, bool& on) const {
    const bool changed = ImGui::Checkbox(label(key).c_str(), &on);
    note(key);
    return changed;
}

void Gui::words(std::string_view shown) {
    ImGui::PushTextWrapPos(ImGui::GetFontSize() * 28);
    ImGui::TextUnformatted(shown.data(), shown.data() + shown.size());
    ImGui::PopTextWrapPos();
}

void Gui::hint(std::string_view shown) const {
    if (ImGui::IsItemHovered(ImGuiHoveredFlags_ForTooltip) && ImGui::BeginTooltip()) {
        words(shown);
        ImGui::EndTooltip();
    }
}

void Gui::explain(std::string_view key) const {
    if (ImGui::IsItemHovered(ImGuiHoveredFlags_ForTooltip)) {
        const std::string hint_key = std::string(key) + ".hint";
        if (has_text(hint_key)) {
            hint(text(hint_key));
        }
    }
}

}  // namespace ors::creator
