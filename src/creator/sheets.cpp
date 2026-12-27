#include "creator/sheets.h"

#include <algorithm>
#include <format>
#include <memory>
#include <type_traits>
#include <utility>

#include "creator/commands.h"
#include "creator/labels.h"

namespace ors::creator {
namespace {

/// Always the same for one place, so ImGui knows the window again.
std::string name_of(const Path& place, bool is_drawing) {
    std::string name = is_drawing ? "###drawing" : "###sheet";
    for (const Step& step : place) {
        name += std::format(".{}{}", key_of(step.kind), step.index);
    }
    return name;
}

Kind kind_at(const Path& place) { return place.empty() ? Kind::Tome : place.back().kind; }

}  // namespace

Sheets::Sheet& Sheets::open(const Path& place, bool as_drawing) {
    const auto found = std::ranges::find_if(sheets_, [&](const Sheet& sheet) {
        return sheet.place == place && (sheet.drawing != nullptr) == as_drawing;
    });
    if (found != sheets_.end()) {
        found->comes_forward = true;
        return *found;
    }
    sheets_.push_back({.place = place});
    if (as_drawing) {
        sheets_.back().drawing = std::make_unique<MapWindow>(desk_, place);
    }
    return sheets_.back();
}

std::string Sheets::title_of(const Sheet& sheet, const Object& object) const {
    const bool is_drawing = sheet.drawing != nullptr;
    const std::string label = short_label_of(desk_.gui, object);
    return (is_drawing ? desk_.gui.text("map.window", {{"name", label}}) : label) +
           name_of(sheet.place, is_drawing);
}

void Sheets::frame(ImGuiID middle) {
    for (const Desk::Opening& opening : desk_.take_opened()) {
        open(opening.place, false).line = opening.line;
    }
    for (const Path& place : desk_.take_opened_maps()) {
        open(place, true);
    }
    // The list may grow while it is drawn, but only through the desk.
    for (Sheet& sheet : sheets_) {
        const Object object = desk_.document().find(sheet.place);
        if (!object) {
            sheet.is_open = false;  // somebody has removed it, or undo has
            continue;
        }
        draw(sheet, object, middle);
    }
    std::erase_if(sheets_, [](const Sheet& sheet) { return !sheet.is_open; });
}

void Sheets::draw(Sheet& sheet, const Object& object, ImGuiID middle) {
    ImGui::SetNextWindowDockID(middle, ImGuiCond_Appearing);
    const float width = sheet.drawing ? 60.0F : 40.0F;
    ImGui::SetNextWindowSize({ImGui::GetFontSize() * width, ImGui::GetFontSize() * 32},
                             ImGuiCond_Appearing);  // if the author pulls it out
    if (sheet.comes_forward) {
        sheet.comes_forward = false;
        ImGui::SetNextWindowFocus();
    }
    ImGuiWindowFlags flags = ImGuiWindowFlags_NoSavedSettings;
    if (sheet.drawing) {
        flags |= ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse;
    }
    if (ImGui::Begin(title_of(sheet, object).c_str(), &sheet.is_open, flags)) {
        if (ImGui::Shortcut(ImGuiMod_Ctrl | ImGuiKey_W)) {
            sheet.is_open = false;
        }
        if (const auto map = object.as<core::Map>(); map && sheet.drawing) {
            sheet.drawing->draw(*map);
        } else {
            draw_owners(sheet.place);
            const Fields fields(desk_, sheet.place);
            object.visit([&](auto& part) {
                if constexpr (std::is_same_v<std::remove_cvref_t<decltype(part)>, core::Trigger>) {
                    if (!sheet.script) {
                        sheet.script = std::make_unique<ScriptPage>(desk_, sheet.place);
                    }
                    if (const int line = std::exchange(sheet.line, -1); line >= 0) {
                        sheet.script->show(static_cast<std::size_t>(line));
                    }
                    draw_sheet(fields, part, *sheet.script);
                } else {
                    draw_sheet(fields, part);
                }
            });
        }
    }
    ImGui::End();
}

void Sheets::draw_owners(const Path& place) const {
    const Document& document = desk_.document();
    Path owner;
    for (const Step& step : place) {
        const Kind kind = kind_at(owner);
        const std::string name = short_label_of(desk_.gui, document.find(owner));
        ImGui::PushID(static_cast<int>(owner.size()));
        if (ImGui::TextLink(name.c_str())) {
            desk_.show(owner);
            desk_.open(owner);
        }
        desk_.gui.note("owner " + std::string(key_of(kind)));
        ImGui::PopID();
        ImGui::SameLine();
        ImGui::TextDisabled("/");
        ImGui::SameLine();
        owner = owner / step;
    }
    const Kind kind = kind_at(place);
    const float height = ImGui::GetTextLineHeight();
    draw_icon(*ImGui::GetWindowDrawList(), icon_of(kind), ImGui::GetCursorScreenPos(), height);
    ImGui::Dummy({height, height});
    ImGui::SameLine();
    ImGui::TextUnformatted(desk_.gui.text("kind." + std::string(key_of(kind))).c_str());
    ImGui::Separator();
}

void Sheets::draw_menu() {
    if (desk_.gui.menu_item("menu.close_all", nullptr, !sheets_.empty())) {
        desk_.later([this] { close_all(); });
    }
    if (sheets_.empty()) {
        return;
    }
    ImGui::Separator();
    for (Sheet& sheet : sheets_) {
        if (const Object object = desk_.document().find(sheet.place)) {
            if (ImGui::MenuItem(title_of(sheet, object).c_str())) {
                sheet.comes_forward = true;
            }
        }
    }
}

}  // namespace ors::creator
