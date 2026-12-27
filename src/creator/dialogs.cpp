#include "creator/dialogs.h"

namespace ors::creator {

void Question::frame(const Gui& gui) {
    Gui::words(text_);
    ImGui::Spacing();
    for (const std::string& button : buttons_) {
        if (gui.button(button)) {
            answer_ = button;
            close();
        }
        if (&button == &buttons_.front()) {
            ImGui::SetItemDefaultFocus();
        }
        ImGui::SameLine();
    }
    ImGui::NewLine();
}

/// It goes away also when the program ends while a rule waits.
class Dialogs::Opened {
public:
    Opened(Dialogs& dialogs, Dialog& dialog) : dialogs_(dialogs), dialog_(dialog) {
        dialogs_.dialogs_.push_back(&dialog_);
    }
    ~Opened() { std::erase(dialogs_.dialogs_, &dialog_); }
    Opened(const Opened&) = delete;
    Opened& operator=(const Opened&) = delete;

private:
    Dialogs& dialogs_;
    Dialog& dialog_;
};

core::Task<> Dialogs::show(Dialog& dialog) {
    const Opened opened(*this, dialog);
    co_await scheduler_.until([&] { return dialog.is_closed(); });
}

void Dialogs::draw(const Gui& gui, std::size_t number) {
    if (number >= dialogs_.size()) {
        return;
    }
    Dialog& dialog = *dialogs_[number];
    const std::string label = gui.label(dialog.title());
    if (!ImGui::IsPopupOpen(label.c_str())) {
        ImGui::OpenPopup(label.c_str());
    }
    const ImVec2 middle = ImGui::GetMainViewport()->GetCenter();
    ImGui::SetNextWindowPos(middle, ImGuiCond_Appearing, {0.5F, 0.5F});
    bool stays = true;
    if (ImGui::BeginPopupModal(
            label.c_str(), &stays,
            ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoSavedSettings)) {
        dialog.frame(gui);
        const bool is_front = number + 1 == dialogs_.size();
        if (is_front && ImGui::Shortcut(ImGuiKey_Escape)) {
            stays = false;
        }
        draw(gui, number + 1);
        if (dialog.is_closed()) {
            ImGui::CloseCurrentPopup();
        }
        ImGui::EndPopup();
    }
    if (!stays) {
        dialog.cancel();
    }
}

}  // namespace ors::creator
