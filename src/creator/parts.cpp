// The tabs with parts of an object. They work like the trees: the same menu and the same keys.
#include <imgui.h>

#include <string>

#include "creator/commands.h"
#include "creator/labels.h"
#include "creator/sheets.h"

namespace ors::creator {
namespace {

std::string page_of(Kind owner, Kind kind) {
    if (kind == Kind::Creature && owner == Kind::Tome) {
        return "folder.party";
    }
    if (kind == Kind::Creature && owner == Kind::Map) {
        return "folder.wanderers";
    }
    return "folder." + std::string(key_of(kind));
}

/// The creature begins with this conversation. Am_MonsProp.frm:2316
bool is_current(const Object& owner, const Object& part) {
    const auto creature = owner.as<core::Creature>();
    const auto conversation = part.as<core::Conversation>();
    return creature && conversation && creature->current_conversation == conversation->index;
}

/// Returns true if the author wants the menu of this part.
bool draw_part_line(const Fields& fields, const Object& owner, const Object& part,
                    const Path& place) {
    Desk& desk = fields.desk;
    const float height = ImGui::GetTextLineHeight();
    std::string name = label_of(part);
    if (name.empty()) {
        name = fields.gui.text("tree.nameless");
    }
    ImGui::PushID(place.back().index);
    const ImVec2 corner = ImGui::GetCursorScreenPos();
    if (ImGui::Selectable("##part", desk.chosen().place == place && !desk.chosen().folder,
                          ImGuiSelectableFlags_AllowDoubleClick)) {
        desk.choose({place});
        if (ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left)) {
            desk.show(place);
            desk.open(place);
        }
    }
    fields.gui.note("part " + name);
    const bool wants_menu =
        ImGui::IsItemHovered() && ImGui::IsMouseReleased(ImGuiMouseButton_Right);
    ImDrawList& list = *ImGui::GetWindowDrawList();
    draw_icon(list, icon_of(place.back().kind), corner, height);
    if (is_current(owner, part)) {
        name = fields.gui.text("conversation.current_one", {{"name", name}});
    }
    list.AddText({corner.x + height * 1.4F, corner.y}, ImGui::GetColorU32(ImGuiCol_Text),
                 name.c_str());
    ImGui::PopID();
    return wants_menu;
}

}  // namespace

void draw_parts_page(const Fields& fields, Kind kind) {
    Desk& desk = fields.desk;
    const Object owner = desk.document().find(fields.place);
    if (!desk.document().can_add(fields.place, kind)) {
        return;
    }
    const Kind of = fields.place.empty() ? Kind::Tome : fields.place.back().kind;
    with_list(owner, kind, [&](const auto& parts) {
        const Page page(fields.gui, page_of(of, kind), parts.size());
        if (!page) {
            return;
        }
        if (fields.gui.button("new." + std::string(key_of(kind)))) {
            add_part(desk, fields.place, kind);
        }
        ImGui::BeginChild("parts", {}, ImGuiChildFlags_Borders);
        const Path& chosen = desk.chosen().place;
        if (!desk.chosen().folder && chosen.size() == fields.place.size() + 1 &&
            chosen.back().kind == kind && is_inside(chosen, fields.place)) {
            take_keys(desk);
        }
        bool wants_menu = false;
        for (const auto& part : parts) {
            const Path place = fields.place / Step{kind, part->index};
            if (draw_part_line(fields, owner, Object(part), place)) {
                desk.choose({place});
                wants_menu = true;
            }
        }
        if (ImGui::IsWindowHovered() && !ImGui::IsAnyItemHovered() &&
            ImGui::IsMouseReleased(ImGuiMouseButton_Right)) {
            desk.choose({fields.place, kind});
            wants_menu = true;
        }
        if (wants_menu) {
            ImGui::OpenPopup("menu");
        }
        if (ImGui::BeginPopup("menu")) {
            draw_commands(desk, desk.chosen());
            ImGui::EndPopup();
        }
        ImGui::EndChild();
    });
}

}  // namespace ors::creator
