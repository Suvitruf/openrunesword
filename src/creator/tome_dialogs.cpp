#include "creator/tome_dialogs.h"

#include <SDL3/SDL_time.h>
#include <SDL3/SDL_timer.h>
#include <misc/cpp/imgui_stdlib.h>

#include <algorithm>
#include <cstdint>
#include <format>
#include <utility>

#include "core/game/tomes.h"
#include "core/model/file_format.h"
#include "core/text.h"

namespace ors::creator {
namespace {

using Owner = core::FolderOwner;

/// "Hunt/hunt.tom" for a tome in the folder "Tomes/Hunt".
std::string short_path(const std::string& folder, const std::string& file) {
    return folder.substr(folder.rfind('/') + 1) + "/" + file;
}

std::string time_text(const Gui& gui, std::int64_t seconds) {
    SDL_DateTime date{};
    if (!SDL_TimeToDateTime(seconds * SDL_NS_PER_SECOND, &date, true)) {
        return {};
    }
    return gui.text("unsaved.date", {{"year", date.year},
                                     {"month", std::format("{:02}", date.month)},
                                     {"day", std::format("{:02}", date.day)},
                                     {"time", std::format("{:02}:{:02}", date.hour, date.minute)}});
}

}  // namespace

std::string world_of(const std::string& shelf) {
    return core::is_community(shelf) ? std::string(core::name_of(shelf)) : std::string{};
}

std::vector<TomeOnShelf> list_tomes_on_shelves(const core::GameFiles& files,
                                               const core::PlayerFiles& own) {
    std::vector<TomeOnShelf> tomes;
    for (const std::string& shelf : core::list_shelves(files)) {
        for (const std::string& path : core::list_tome_files(files, shelf)) {
            TomeOnShelf tome{shelf,
                             std::string(core::folder_of(path)),
                             std::string(core::name_of(path)),
                             {},
                             own.read(path).has_value()};
            const auto bytes = files.read(path);
            if (const auto opened = core::open_file<core::Tome>(path, bytes)) {
                tome.name = opened->name.empty() ? tome.file : opened->name;
            }
            tomes.push_back(std::move(tome));
        }
    }
    std::ranges::stable_sort(tomes, std::ranges::greater{}, &TomeOnShelf::is_own);
    return tomes;
}

void OpenDialog::frame(const Gui& gui) {
    const float unit = ImGui::GetFontSize();
    if (ImGui::IsWindowAppearing()) {
        ImGui::SetKeyboardFocusHere();
    }
    ImGui::SetNextItemWidth(unit * 36);
    ImGui::InputTextWithHint("##filter", gui.text("open.filter").c_str(), &filter_);
    gui.note("open.filter");

    const std::string wanted = core::to_lower(filter_);
    std::string shelf_title;
    if (ImGui::BeginChild("tomes", {unit * 36, unit * 24}, ImGuiChildFlags_Borders)) {
        for (std::size_t i = 0; i < tomes_.size(); ++i) {
            const TomeOnShelf& tome = tomes_[i];
            const std::string& name = tome.name.empty() ? tome.file : tome.name;
            const std::string file = short_path(tome.folder, tome.file);
            if (core::to_lower(name).find(wanted) == std::string::npos &&
                core::to_lower(file).find(wanted) == std::string::npos) {
                continue;
            }
            const std::string world = world_of(tome.shelf);
            const std::string title = tome.is_own     ? gui.text("open.own")
                                      : world.empty() ? gui.text("open.game")
                                                      : gui.text("open.world", {{"world", world}});
            if (title != shelf_title) {
                shelf_title = title;
                ImGui::SeparatorText(title.c_str());
            }
            ImGui::PushID(static_cast<int>(i));
            ImGui::BeginDisabled(tome.name.empty());
            if (ImGui::Selectable(name.c_str(), chosen_ == i,
                                  ImGuiSelectableFlags_NoAutoClosePopups |
                                      ImGuiSelectableFlags_AllowDoubleClick)) {
                chosen_ = i;
                if (ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left)) {
                    choice_ = tome;
                    close();
                }
            }
            gui.note("tome " + name);
            const std::string note = tome.name.empty() ? gui.text("open.damaged") : file;
            const float width = ImGui::CalcTextSize(note.c_str()).x;
            ImGui::SameLine();
            const float room = ImGui::GetContentRegionAvail().x - width;
            ImGui::SetCursorPosX(ImGui::GetCursorPosX() + std::max(room, 0.0F));
            ImGui::TextDisabled("%s", note.c_str());
            ImGui::EndDisabled();
            ImGui::PopID();
        }
    }
    ImGui::EndChild();

    ImGui::BeginDisabled(!chosen_);
    if (gui.button("button.open")) {
        choice_ = tomes_[*chosen_];
        close();
    }
    ImGui::EndDisabled();
    ImGui::SameLine();
    if (gui.button("button.cancel")) {
        close();
    }
}

void NewDialog::frame(const Gui& gui) {
    Gui::words(gui.text("new_tome.rules"));
    for (std::size_t i = 0; i < shelves_.size(); ++i) {
        const std::string world = world_of(shelves_[i]);
        const std::string name =
            world.empty() ? gui.text("open.game") : gui.text("open.world", {{"world", world}});
        if (ImGui::RadioButton(name.c_str(), chosen_ == i)) {
            chosen_ = i;
        }
        gui.note("shelf " + shelves_[i]);
    }
    if (gui.button("button.create")) {
        choice_ = shelves_[chosen_];
        close();
    }
    ImGui::SameLine();
    if (gui.button("button.cancel")) {
        close();
    }
}

SaveDialog::SaveDialog(const core::GameFiles& files, const core::PlayerFiles& own,
                       std::string shelf, std::string name)
    : Dialog("save_as.title"),
      files_(files),
      own_(own),
      shelf_(std::move(shelf)),
      name_(std::move(name)) {
    // "The Hunt 2" if this name belongs to the game.
    const std::string first = name_;
    for (int number = 2; owner_of(name_) != Owner::Nobody; ++number) {
        name_ = first + " " + std::to_string(number);
    }
}

Owner SaveDialog::owner_of(const std::string& name) const {
    return core::owner_of_folder(files_, own_, shelf_ + "/" + name);
}

void SaveDialog::frame(const Gui& gui) {
    if (ImGui::IsWindowAppearing()) {
        ImGui::SetKeyboardFocusHere();
    }
    Gui::words(gui.text("save_as.name"));
    ImGui::SetNextItemWidth(ImGui::GetFontSize() * 28);
    const bool entered = ImGui::InputText("##name", &name_, ImGuiInputTextFlags_EnterReturnsTrue);
    gui.note("save_as.name");

    const std::string name(core::trim(name_));
    const std::string file_name = core::file_name_for(name);
    const Owner owner = owner_of(file_name);
    const bool is_right = !name.empty() && owner != Owner::Game;
    const std::string_view remark = owner == Owner::Game     ? "save_as.of_game"
                                    : owner == Owner::Player ? "save_as.taken"
                                                             : "save_as.place";
    Gui::words(
        gui.text(remark, {{"file", file_name + "/" + file_name + ".tom"}, {"name", file_name}}));

    ImGui::BeginDisabled(!is_right);
    if (gui.button(owner == Owner::Player ? "button.replace" : "button.save") ||
        (entered && owner == Owner::Nobody && is_right)) {
        choice_ = file_name;
        close();
    }
    ImGui::EndDisabled();
    ImGui::SameLine();
    if (gui.button("button.cancel")) {
        close();
    }
}

CopiesDialog::CopiesDialog(const core::GameFiles& files,
                           const std::vector<UnsavedCopies::Found>& copies)
    : Dialog("unsaved.title") {
    for (const UnsavedCopies::Found& copy : copies) {
        const UnsavedTome* const tome = copy.tome ? &*copy.tome : nullptr;
        const std::uint32_t now = tome ? sum_of_tome(files, tome->folder, tome->file) : 0;
        lines_.push_back({tome, now != 0 && now != tome->on_disk});
    }
}

void CopiesDialog::frame(const Gui& gui) {
    constexpr std::size_t most_lines = 8;  // the others scroll
    const float letter = ImGui::GetFontSize();
    const float height =
        letter * 1.6F * static_cast<float>(std::min(lines_.size(), most_lines) + 1);
    Gui::words(gui.text("unsaved.copies"));
    constexpr ImGuiTableFlags flags = ImGuiTableFlags_ScrollY | ImGuiTableFlags_RowBg |
                                      ImGuiTableFlags_BordersOuter |
                                      ImGuiTableFlags_SizingStretchProp;
    if (ImGui::BeginTable("copies", 3, flags, {letter * 40, height})) {
        ImGui::TableSetupScrollFreeze(0, 1);
        ImGui::TableSetupColumn(gui.text("unsaved.tome").c_str(), ImGuiTableColumnFlags_None, 4);
        ImGui::TableSetupColumn(gui.text("files.place").c_str(), ImGuiTableColumnFlags_None, 4);
        ImGui::TableSetupColumn(gui.text("unsaved.time").c_str(), ImGuiTableColumnFlags_None, 3);
        ImGui::TableHeadersRow();
        for (std::size_t i = 0; i < lines_.size(); ++i) {
            const UnsavedTome* const tome = lines_[i].tome;
            const std::string name = tome ? tome->name : gui.text("open.damaged");
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            const std::string label = Gui::named(name, "copy " + std::to_string(i));
            if (ImGui::Selectable(label.c_str(), chosen_ == i,
                                  ImGuiSelectableFlags_SpanAllColumns |
                                      ImGuiSelectableFlags_NoAutoClosePopups |
                                      ImGuiSelectableFlags_AllowDoubleClick)) {
                chosen_ = i;
                if (tome && ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left)) {
                    answer_ = "button.open";
                    close();
                }
            }
            gui.note("copy " + name);
            if (tome) {
                ImGui::TableNextColumn();
                ImGui::TextUnformatted((tome->folder.empty() ? gui.text("unsaved.never_saved")
                                                             : short_path(tome->folder, tome->file))
                                           .c_str());
                ImGui::TableNextColumn();
                ImGui::TextUnformatted(time_text(gui, tome->time).c_str());
            }
        }
        ImGui::EndTable();
    }
    if (lines_[chosen_].is_outdated) {
        ImGui::PushStyleColor(ImGuiCol_Text, IM_COL32(244, 206, 70, 255));
        Gui::words(gui.text("unsaved.is_outdated"));
        ImGui::PopStyleColor();
        gui.note("unsaved.is_outdated");
    }
    ImGui::BeginDisabled(!lines_[chosen_].tome);
    if (gui.button("button.open")) {
        answer_ = "button.open";
        close();
    }
    ImGui::SetItemDefaultFocus();
    ImGui::EndDisabled();
    ImGui::SameLine();
    if (gui.button("button.delete")) {
        answer_ = "button.delete";
        close();
    }
    ImGui::SameLine();
    if (gui.button("button.later")) {
        close();
    }
}

}  // namespace ors::creator
