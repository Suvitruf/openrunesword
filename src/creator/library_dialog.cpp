#include "creator/library_dialog.h"

#include <misc/cpp/imgui_stdlib.h>

#include <algorithm>
#include <set>
#include <utility>

#include "core/files.h"
#include "core/player_files.h"
#include "core/text.h"

namespace ors::creator {

KeepDialog::KeepDialog(const std::vector<LibraryFile>& library, LibraryFile file)
    : Dialog("keep.title"), file_(std::move(file)), name_(file_.name), folder_(file_.folder) {
    std::set<std::string> folders;
    for (const LibraryFile& other : library) {
        if (other.shelf != LibraryFile::Shelf::Own) {
            continue;
        }
        own_.push_back(other);
        for (std::string_view folder = other.folder; !folder.empty();
             folder = core::folder_of(folder)) {
            folders.emplace(folder);
        }
    }
    folders_.assign(folders.begin(), folders.end());
}

bool KeepDialog::is_taken(const LibraryFile& file) const {
    return std::ranges::any_of(own_, [&](const LibraryFile& other) {
        return core::equal_ignoring_case(other.path(), file.path());
    });
}

void KeepDialog::frame(const Gui& gui) {
    const float width = ImGui::GetFontSize() * 28;
    if (ImGui::IsWindowAppearing()) {
        ImGui::SetKeyboardFocusHere();
    }
    Gui::words(gui.text("keep.name"));
    ImGui::SetNextItemWidth(width);
    const bool entered = ImGui::InputText("##name", &name_, ImGuiInputTextFlags_EnterReturnsTrue);
    gui.note("keep.name");
    Gui::words(gui.text("keep.folder"));
    ImGui::SetNextItemWidth(width);
    ImGui::InputText("##folder", &folder_);
    gui.note("keep.folder");
    if (!folders_.empty() &&
        ImGui::BeginChild("folders", {width, ImGui::GetFontSize() * 10}, ImGuiChildFlags_Borders)) {
        for (const std::string& folder : folders_) {
            if (ImGui::Selectable(folder.c_str(), folder == folder_,
                                  ImGuiSelectableFlags_NoAutoClosePopups)) {
                folder_ = folder;
            }
            gui.note("folder " + folder);
        }
    }
    if (!folders_.empty()) {
        ImGui::EndChild();
    }

    LibraryFile file = file_;
    file.folder = folder_name_for(folder_);
    const std::string_view name = core::trim(name_);
    file.name = name.empty() ? std::string()
                             : core::file_name_for(name) + std::string(extension_of(file.kind));
    const bool replaces = is_taken(file);
    if (!name.empty()) {
        Gui::words(gui.text(replaces ? "keep.taken" : "keep.place", {{"file", own_path(file)}}));
    }
    ImGui::BeginDisabled(name.empty());
    if (gui.button(replaces ? "button.replace" : "button.save") ||
        (entered && !name.empty() && !replaces)) {
        choice_ = file;
        close();
    }
    ImGui::EndDisabled();
    ImGui::SameLine();
    if (gui.button("button.cancel")) {
        close();
    }
}

}  // namespace ors::creator
