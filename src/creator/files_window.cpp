#include "creator/files_window.h"

#include <misc/cpp/imgui_stdlib.h>

#include <algorithm>
#include <array>
#include <cfloat>
#include <format>

#include "core/text.h"
#include "creator/fields.h"
#include "creator/labels.h"

namespace ors::creator {
namespace {

using Show = FilesWindow::Show;

constexpr std::array shows{
    std::pair(Show::All, "files.all"), std::pair(Show::Troubles, "files.troubles"),
    std::pair(Show::Own, "files.own"), std::pair(Show::Unused, "files.unused")};

constexpr ImU32 trouble = IM_COL32(244, 206, 70, 255);

/// In the order of core::Asset.
constexpr std::array kind_names{"file_kind.creature",  "file_kind.item",   "file_kind.tiles",
                                "file_kind.wallpaper", "file_kind.effect", "file_kind.scene",
                                "file_kind.sound",     "file_kind.music",  "file_kind.video"};

/// Nobody knows what a picture is for as long as nothing in the tome needs it.
std::string_view kind_name(const FileOfTome& file) {
    if (!file.kind) {
        return "file_kind.other";
    }
    return file.uses.empty() && !can_be_played(*file.kind)
               ? "file_kind.picture"
               : kind_names.at(static_cast<std::size_t>(*file.kind));
}

}  // namespace

void FilesWindow::open(bool on) { is_open_ = comes_forward_ = on; }

void FilesWindow::open(Show show) {
    open(true);
    show_ = show;
    filter_.clear();
}

void FilesWindow::look() {
    if (state_ == desk_.state() && version_ == desk_.files_version()) {
        return;
    }
    state_ = desk_.state();
    version_ = desk_.files_version();
    const auto& added = desk_.added_files();
    files_ = files_of_tome(desk_.files(), desk_.document(), desk_.folder(),
                           {added.begin(), added.end()});
}

bool FilesWindow::is_in_tome(const FileOfTome& file) const {
    return !file.is_missing() &&
           core::equal_ignoring_case(file.path, desk_.files().find(desk_.folder(), file.name));
}

bool FilesWindow::is_wanted(const FileOfTome& file) const {
    if (!core::contains_ignoring_case(file.name, filter_)) {
        return false;
    }
    switch (show_) {
        case Show::All: return true;
        case Show::Troubles: return file.is_trouble();
        case Show::Own: return is_in_tome(file);
        case Show::Unused: return file.uses.empty();
    }
    return true;
}

std::string FilesWindow::place_of(const FileOfTome& file) const {
    const Gui& gui = desk_.gui;
    return gui.text(file.is_missing()  ? "files.nowhere"
                    : is_in_tome(file) ? (desk_.is_brought(std::string(core::name_of(file.path)))
                                              ? "files.waits"
                                              : "files.in_tome")
                    : core::is_community(file.path) ? "files.in_community"
                                                    : "files.in_game");
}

void FilesWindow::frame(ImGuiID middle) {
    if (!is_open_) {
        return;
    }
    const float letter = ImGui::GetFontSize();
    ImGui::SetNextWindowDockID(middle, ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowSize({letter * 48, letter * 32}, ImGuiCond_FirstUseEver);
    if (std::exchange(comes_forward_, false)) {
        ImGui::SetNextWindowFocus();
    }
    const std::string title = desk_.gui.text("files.title") + window;
    if (ImGui::Begin(title.c_str(), &is_open_)) {
        if (ImGui::Shortcut(ImGuiMod_Ctrl | ImGuiKey_W)) {
            is_open_ = false;
        }
        look();
        draw_tools();
        draw_table();
        const auto file = std::ranges::find(files_, chosen_, &FileOfTome::name);
        if (file != files_.end() && is_wanted(*file)) {
            draw_file(*file);
        } else {
            ImGui::TextDisabled("%s", desk_.gui.text("files.choose").c_str());
        }
    }
    ImGui::End();
}

void FilesWindow::draw_tools() {
    const Gui& gui = desk_.gui;
    if (gui.button("files.add")) {
        desk_.ask_for_file({});
    }
    ImGui::SameLine();
    if (gui.button("menu.pack")) {
        wish_ = {Wish::Kind::Pack, {}};
    }
    const float letter = ImGui::GetFontSize();
    ImGui::SameLine();
    ImGui::SetNextItemWidth(letter * 11);
    const auto now = std::ranges::find(shows, show_, &std::pair<Show, const char*>::first);
    if (ImGui::BeginCombo("##show", gui.text(now->second).c_str())) {
        for (const auto& [show, key] : shows) {
            if (ImGui::Selectable(gui.text(key).c_str(), show == show_)) {
                show_ = show;
            }
            gui.note(key);
        }
        ImGui::EndCombo();
    } else {
        gui.note("files.show");
    }
    ImGui::SameLine();
    ImGui::SetNextItemWidth(-1);
    ImGui::InputTextWithHint("##filter", gui.text("list.filter").c_str(), &filter_);
    gui.note("files filter");
}

void FilesWindow::draw_table() {
    const Gui& gui = desk_.gui;
    std::vector<const FileOfTome*> wanted;
    for (const FileOfTome& file : files_) {
        if (is_wanted(file)) {
            wanted.push_back(&file);
        }
    }
    const float letter = ImGui::GetFontSize();
    const float height = std::max(ImGui::GetContentRegionAvail().y - letter * 13, letter * 8);
    constexpr ImGuiTableFlags flags = ImGuiTableFlags_ScrollY | ImGuiTableFlags_RowBg |
                                      ImGuiTableFlags_BordersOuter | ImGuiTableFlags_Resizable |
                                      ImGuiTableFlags_SizingStretchProp;
    if (!ImGui::BeginTable("files", 4, flags, {0, height})) {
        return;
    }
    ImGui::TableSetupScrollFreeze(0, 1);
    ImGui::TableSetupColumn(gui.text("files.name").c_str(), ImGuiTableColumnFlags_None, 3);
    ImGui::TableSetupColumn(gui.text("files.kind").c_str(), ImGuiTableColumnFlags_None, 2);
    ImGui::TableSetupColumn(gui.text("files.place").c_str(), ImGuiTableColumnFlags_None, 2);
    ImGui::TableSetupColumn(gui.text("files.uses").c_str(), ImGuiTableColumnFlags_None, 1);
    ImGui::TableHeadersRow();
    ImGuiListClipper clipper;
    clipper.Begin(static_cast<int>(wanted.size()));
    while (clipper.Step()) {
        for (int i = clipper.DisplayStart; i < clipper.DisplayEnd; ++i) {
            const FileOfTome& file = *wanted[static_cast<std::size_t>(i)];
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            if (file.is_trouble()) {
                ImGui::PushStyleColor(ImGuiCol_Text, trouble);
            }
            if (ImGui::Selectable(
                    Gui::named(file.name, "file " + file.name).c_str(), file.name == chosen_,
                    ImGuiSelectableFlags_SpanAllColumns | ImGuiSelectableFlags_SelectOnNav)) {
                chosen_ = file.name;
            }
            gui.note("row " + file.name);
            ImGui::TableNextColumn();
            ImGui::TextUnformatted(gui.text(kind_name(file)).c_str());
            ImGui::TableNextColumn();
            ImGui::TextUnformatted(place_of(file).c_str());
            if (file.is_trouble()) {
                ImGui::PopStyleColor();
            }
            ImGui::TableNextColumn();
            ImGui::TextUnformatted(file.uses.empty() ? "\u2014"
                                                     : std::to_string(file.uses.size()).c_str());
        }
    }
    ImGui::EndTable();
}

void FilesWindow::draw_file(const FileOfTome& file) {
    const Gui& gui = desk_.gui;
    const ImVec2 all = ImGui::GetContentRegionAvail();
    const float side = std::min(all.y * 1.2F, all.x * 0.4F);
    if (ImGui::BeginChild("preview", {side, 0}, ImGuiChildFlags_Borders)) {
        if (file.is_trouble()) {
            ImGui::TextWrapped(
                "%s",
                gui.text(file.is_missing() ? "files.is_missing" : "files.is_unreadable").c_str());
            if (gui.button("files.find")) {
                desk_.ask_for_file({.kind = file.kind, .name = file.name});
            }
        } else if (!file.instead.empty()) {
            const std::string other(core::name_of(file.instead));
            ImGui::TextWrapped("%s", gui.text("files.is_replaced", {{"file", other}}).c_str());
        } else if (file.kind && !file.is_old()) {
            draw_contents(*file.kind, file.name);
        }
        if (is_in_tome(file)) {
            const bool is_own = desk_.is_own() || desk_.is_brought(file.name);
            ImGui::BeginDisabled(!is_own);
            if (gui.button("files.remove")) {
                wish_ = {Wish::Kind::Remove, file};
            }
            ImGui::EndDisabled();
        }
    }
    ImGui::EndChild();
    ImGui::SameLine();
    if (ImGui::BeginChild("uses", {}, ImGuiChildFlags_Borders)) {
        draw_uses(file);
    }
    ImGui::EndChild();
}

void FilesWindow::draw_contents(core::Asset kind, const std::string& name) {
    const Gui& gui = desk_.gui;
    Gallery& gallery = desk_.gallery();
    if (has_picture(kind)) {
        const float lines = can_be_played(kind) ? 2 : 1;  // of buttons below it
        ImVec2 room = ImGui::GetContentRegionAvail();
        room.y -= ImGui::GetFrameHeightWithSpacing() * lines;
        draw_picture(gallery.picture(kind, name), room);
    }
    if (!can_be_played(kind)) {
        return;
    }
    if (gallery.is_playing(kind, name)) {
        if (gui.button("files.stop")) {
            gallery.stop();
        }
    } else if (gui.button("files.play")) {
        gallery.play(kind, name);
    }
}

/// Who needs it. Each of them can be seen in the trees or opened.
void FilesWindow::draw_uses(const FileOfTome& file) {
    const Gui& gui = desk_.gui;
    if (file.uses.empty()) {
        ImGui::TextWrapped("%s", gui.text("files.not_used").c_str());
        return;
    }
    ImGuiListClipper clipper;
    clipper.Begin(static_cast<int>(file.uses.size()));
    while (clipper.Step()) {
        for (int i = clipper.DisplayStart; i < clipper.DisplayEnd; ++i) {
            const FileOfTome::Use& use = file.uses[static_cast<std::size_t>(i)];
            const Object object = desk_.document().find(use.place);
            const Kind kind = use.place.empty() ? Kind::Tome : use.place.back().kind;
            ImGui::PushID(i);
            const ImVec2 corner = ImGui::GetCursorScreenPos();
            const float height = ImGui::GetTextLineHeight();
            if (ImGui::Selectable("##use", desk_.chosen() == Line{use.place},
                                  ImGuiSelectableFlags_AllowDoubleClick)) {
                desk_.show(use.place);
                if (ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left)) {
                    desk_.open(use.place, use.line);
                }
            }
            gui.note(std::format("use {}", i + 1));
            ImDrawList& list = *ImGui::GetWindowDrawList();
            draw_icon(list, icon_of(kind), corner, height);
            const std::string label = short_label_of(gui, object);
            const float left = corner.x + height * 1.4F;
            list.AddText({left, corner.y}, ImGui::GetColorU32(ImGuiCol_Text), label.c_str());
            const std::string field =
                use.line < 0 ? gui.text(use.key)
                             : gui.text("files.script_line", {{"number", use.line + 1}});
            list.AddText({left + ImGui::CalcTextSize(label.c_str()).x + height, corner.y},
                         ImGui::GetColorU32(ImGuiCol_TextDisabled), field.c_str());
            ImGui::PopID();
        }
    }
}

}  // namespace ors::creator
