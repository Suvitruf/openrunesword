#include "creator/library_window.h"

#include <imgui.h>
#include <misc/cpp/imgui_stdlib.h>

#include <algorithm>
#include <array>
#include <set>
#include <string_view>

#include "core/text.h"
#include "creator/labels.h"
#include "creator/needs.h"

namespace ors::creator {
namespace {

/// In the order of the list.
constexpr std::array library_kinds{Kind::Creature, Kind::Item,         Kind::Encounter,
                                   Kind::Trigger,  Kind::Theme,        Kind::Map,
                                   Kind::Area,     Kind::Conversation, Kind::Tome};

std::string name_of(Kind kind) { return "folder." + std::string(key_of(kind)); }

}  // namespace

void LibraryWindow::open(bool on) {
    desk_.memory.library = on;
    comes_forward_ = on;
}

void LibraryWindow::show(const LibraryFile& file) {
    open(true);
    filter_.clear();
    kind_.reset();
    only_fitting_ = false;
    next_ = file;
    shown_ = file;
}

void LibraryWindow::begin_frame() {
    if (const auto request = desk_.take_library_request()) {
        open(true);
        filter_.clear();
        kind_.reset();
        only_fitting_ = true;
        cell_ = request->cell;
        line_ = desk_.chosen();
    }
    if (desk_.chosen() != line_) {
        cell_.reset();
    }
    if (version_ != desk_.files_version()) {
        version_ = desk_.files_version();
        gallery_.forget();
        const auto& files = desk_.library();
        if (chosen_ && std::ranges::find(files, *chosen_) == files.end()) {
            chosen_.reset();
            preview_.show({});
        } else if (!next_) {
            next_ = chosen_;  // there may be something else in the file now
        }
    }
    if (next_) {
        read(*std::exchange(next_, {}));
    }
    if (desk_.folder() != folder_) {
        look_at_luggage();
    }
    gallery_.begin_frame(chosen_ ? chosen_->place() : std::string());
}

void LibraryWindow::read(const LibraryFile& file) {
    chosen_ = file;
    preview_.show(read_library(desk_.files(), file));
    look_at_luggage();
}

void LibraryWindow::look_at_luggage() {
    folder_ = desk_.folder();
    luggage_.clear();
    if (!chosen_ || chosen_->kind == Kind::Tome) {
        return;  // a tome keeps its files
    }
    for (const auto& [name, file] : files_to_take(desk_.files(), needs_of(preview_.object()),
                                                  chosen_->place(), desk_.folder())) {
        luggage_.push_back(name);
    }
}

void LibraryWindow::take() {
    if (!chosen_ || !preview_.object()) {
        return;
    }
    if (chosen_->kind == Kind::Tome) {
        wish_ = {Wish::Kind::OpenTome, *chosen_};
        return;
    }
    const auto owner = desk_.place_for(chosen_->kind);
    if (!owner) {
        return;
    }
    desk_.later(
        [this, owner = *owner, cell = cell_, guest = Guest{preview_.object(), chosen_->place()}] {
            if (const auto place = desk_.insert(owner, guest, cell)) {
                desk_.reveal(*place);
                look_at_luggage();
            }
        });
    if (chosen_->kind == Kind::Encounter) {
        cell_.reset();  // the next one would take the cell away
    }
}

// ------------------------------------------------------------------------------ Window

void LibraryWindow::frame() {
    bool& is_open = desk_.memory.library;
    if (!is_open) {
        return;
    }
    const float letter = ImGui::GetFontSize();
    ImGui::SetNextWindowSize({letter * 24, letter * 40}, ImGuiCond_FirstUseEver);
    if (std::exchange(comes_forward_, false)) {
        ImGui::SetNextWindowFocus();
    }
    const std::string title = desk_.gui.text("library.title") + window;
    if (ImGui::Begin(title.c_str(), &is_open)) {
        if (ImGui::Shortcut(ImGuiMod_Ctrl | ImGuiKey_W)) {
            is_open = false;
        }
        draw_filter();
        draw_files();
        draw_way();
        draw_object();
    }
    ImGui::End();
}

void LibraryWindow::draw_filter() {
    const Gui& gui = desk_.gui;
    const ImGuiStyle& style = ImGui::GetStyle();
    const float button = ImGui::CalcTextSize(gui.text("library.add").c_str()).x +
                         style.FramePadding.x * 2 + style.ItemSpacing.x;
    ImGui::SetNextItemWidth(-button);
    ImGui::InputTextWithHint("##filter", gui.text("list.filter").c_str(), &filter_);
    gui.note("library filter");
    ImGui::SameLine();
    if (gui.button("library.add")) {
        wish_ = {Wish::Kind::Add, {}};
    }
    gui.explain("library.add");

    const std::string shown = only_fitting_ ? "library.fitting"
                              : kind_       ? name_of(*kind_)
                                            : std::string("library.all");
    ImGui::SetNextItemWidth(-1);
    const bool is_open =
        ImGui::BeginCombo("##kind", gui.text(shown).c_str(), ImGuiComboFlags_HeightLargest);
    gui.note("library kind");
    if (!is_open) {
        return;
    }
    const auto offer = [&](const std::string& key, std::optional<Kind> kind, bool fitting) {
        if (ImGui::Selectable(gui.text(key).c_str(), key == shown)) {
            kind_ = kind;
            only_fitting_ = fitting;
        }
        gui.note(key);
    };
    offer("library.all", {}, false);
    offer("library.fitting", {}, true);
    for (const Kind kind : library_kinds) {
        offer(name_of(kind), kind, false);
    }
    ImGui::EndCombo();
}

LibraryWindow::Files LibraryWindow::wanted_files() const {
    std::set<Kind> kinds(library_kinds.begin(), library_kinds.end());
    std::erase_if(kinds, [&](Kind kind) {
        return (kind_ && *kind_ != kind) ||
               (only_fitting_ && (kind == Kind::Tome || !desk_.place_for(kind)));
    });
    Files files;
    for (const LibraryFile& file : desk_.library()) {
        if (kinds.contains(file.kind) && core::contains_ignoring_case(file.title(), filter_)) {
            files.push_back(&file);
        }
    }
    return files;
}

void LibraryWindow::draw_files() {
    const Gui& gui = desk_.gui;
    const Files files = wanted_files();
    const float height = ImGui::GetContentRegionAvail().y * 0.5F;
    const bool is_seen =
        ImGui::BeginChild("files", {0, height}, ImGuiChildFlags_Borders | ImGuiChildFlags_ResizeY);
    if (is_seen && !filter_.empty()) {
        for (const LibraryFile* const file : files) {
            draw_file(*file, true);
        }
        if (files.empty()) {
            ImGui::TextDisabled("%s", gui.text("library.not_found").c_str());
        }
    } else if (is_seen) {
        constexpr std::array shelves{std::pair(Shelf::Own, "library.own"),
                                     std::pair(Shelf::Game, "library.game"),
                                     std::pair(Shelf::Community, "library.community")};
        for (const auto& [shelf, name] : shelves) {
            Branch root;
            for (const LibraryFile* const file : files) {
                if (file->shelf != shelf) {
                    continue;
                }
                Branch* branch = &root;
                std::string_view rest = file->folder;
                while (!rest.empty()) {
                    const std::string_view folder = rest.substr(0, rest.find('/'));
                    rest.remove_prefix(std::min(folder.size() + 1, rest.size()));
                    auto& inside = branch->branches;
                    // The files come in the order of their folders.
                    if (inside.empty() || inside.back().name != folder) {
                        inside.push_back({.name = std::string(folder)});
                    }
                    branch = &inside.back();
                }
                branch->files.push_back(file);
            }
            const bool is_empty = root.branches.empty() && root.files.empty();
            if (is_empty && shelf != Shelf::Own) {
                continue;
            }
            if (shown_ && shown_->shelf == shelf) {
                ImGui::SetNextItemOpen(true);
            }
            const bool is_open =
                tree_line(name, Icon::Folder, gui.text(name), ImGuiTreeNodeFlags_DefaultOpen);
            gui.note(name);
            if (!is_open) {
                continue;
            }
            if (is_empty) {
                ImGui::PushStyleColor(ImGuiCol_Text,
                                      ImGui::GetStyle().Colors[ImGuiCol_TextDisabled]);
                ImGui::TextWrapped("%s", gui.text("library.own_empty").c_str());
                ImGui::PopStyleColor();
            }
            draw_branch(root, {});
            ImGui::TreePop();
        }
    }
    ImGui::EndChild();
}

/// All of it is in this folder of the shelf, that ends with "/" if it is not the shelf itself.
void LibraryWindow::draw_branch(const Branch& branch, const std::string& folder) {
    for (const Branch& inner : branch.branches) {
        const std::string place = folder + inner.name + "/";
        if (shown_ && (shown_->folder + "/").starts_with(place)) {
            ImGui::SetNextItemOpen(true);
        }
        const bool is_open =
            tree_line(inner.name.c_str(), Icon::Folder, inner.name, ImGuiTreeNodeFlags_None);
        desk_.gui.note("folder " + inner.name);
        if (is_open) {
            draw_branch(inner, place);
            ImGui::TreePop();
        }
    }
    for (const LibraryFile* const file : branch.files) {
        draw_file(*file, false);
    }
}

void LibraryWindow::draw_file(const LibraryFile& file, bool with_folder) {
    const std::string title(file.title());
    const bool is_chosen = chosen_ == file;
    ImGui::PushID(file.path().c_str());
    const float height = ImGui::GetTextLineHeight();
    const ImVec2 corner = ImGui::GetCursorScreenPos();
    const float right = corner.x + ImGui::GetContentRegionAvail().x;
    // Under the pictures of the folders that lie beside it.
    const float icon = corner.x + (with_folder ? 0 : ImGui::GetTreeNodeToLabelSpacing());
    const float left = icon + height * 1.4F;
    const float end = left + ImGui::CalcTextSize(title.c_str()).x;
    const float folder = right - ImGui::CalcTextSize(file.folder.c_str()).x;
    const bool has_room = with_folder ? folder > end + height : right > end;
    if (ImGui::Selectable(
            "##file", is_chosen,
            ImGuiSelectableFlags_AllowDoubleClick | ImGuiSelectableFlags_SelectOnNav)) {
        next_ = file;
        if (is_chosen && (ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left) ||
                          ImGui::IsKeyPressed(ImGuiKey_Enter))) {
            take();
        }
    }
    desk_.gui.note("library " + title);
    if (shown_ == file) {
        ImGui::SetScrollHereY();
        shown_.reset();
    }
    if (!has_room) {
        ImGui::SetItemTooltip("%s\n%s", title.c_str(), file.folder.c_str());
    }
    if (file.kind != Kind::Tome && ImGui::BeginDragDropSource()) {
        if (!is_chosen) {
            next_ = file;
        } else if (preview_.object()) {
            desk_.carried = {.kind = file.kind, .guest = Guest{preview_.object(), file.place()}};
        }
        ImGui::SetDragDropPayload("object", nullptr, 0);
        ImGui::TextUnformatted(title.c_str());
        ImGui::EndDragDropSource();
    }

    ImDrawList& list = *ImGui::GetWindowDrawList();
    draw_icon(list, icon_of(file.kind), {icon, corner.y}, height);
    list.AddText({left, corner.y}, ImGui::GetColorU32(ImGuiCol_Text), title.c_str());
    if (with_folder && has_room) {
        const ImU32 colour = is_chosen ? ImGui::GetColorU32(ImGuiCol_Text, 0.75F)
                                       : ImGui::GetColorU32(ImGuiCol_TextDisabled);
        list.AddText({folder, corner.y}, colour, file.folder.c_str());
    }
    ImGui::PopID();
}

/// Where the object goes, and the button for that.
void LibraryWindow::draw_way() {
    const Gui& gui = desk_.gui;
    if (!chosen_) {
        ImGui::TextDisabled("%s", gui.text("library.choose").c_str());
        return;
    }
    if (!preview_.object()) {
        ImGui::TextWrapped("%s", gui.text("library.damaged").c_str());
        return;
    }
    if (chosen_->kind == Kind::Tome) {
        if (gui.button("button.open")) {
            take();
        }
        return;
    }
    const auto owner = desk_.place_for(chosen_->kind);
    ImGui::BeginDisabled(!owner);
    if (gui.button("library.insert")) {
        take();
    }
    ImGui::EndDisabled();
    if (chosen_->shelf == Shelf::Own) {
        ImGui::SameLine();
        if (gui.button("library.remove")) {
            wish_ = {Wish::Kind::Remove, *chosen_};
        }
    }
    if (owner) {
        const std::string name = short_label_of(gui, desk_.document().find(*owner));
        ImGui::TextWrapped("%s", gui.text("library.where", {{"name", name}}).c_str());
    } else {
        const std::string reason = "library.nowhere." + std::string(key_of(chosen_->kind));
        ImGui::TextWrapped("%s", gui.text(reason).c_str());
    }
}

void LibraryWindow::draw_object() {
    if (ImGui::BeginChild("object", {}, ImGuiChildFlags_Borders)) {
        if (!luggage_.empty()) {
            std::string files;
            for (const std::string& name : luggage_) {
                files += (files.empty() ? "" : ", ") + name;
            }
            ImGui::TextWrapped("%s", desk_.gui.text("library.luggage", {{"files", files}}).c_str());
        }
        preview_.draw();
    }
    ImGui::EndChild();
}

}  // namespace ors::creator
