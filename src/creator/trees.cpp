#include "creator/trees.h"

#include <imgui_internal.h>

#include <algorithm>
#include <array>
#include <cstddef>
#include <format>
#include <span>
#include <utility>

#include "creator/commands.h"

namespace ors::creator {
namespace {

/// In the order of the original, Am_mdi.Frm:3569-3750.
std::span<const Kind> shown_parts(Kind owner) {
    using enum Kind;
    static constexpr std::array in_theme{Encounter, Trigger, Creature, Item, Factoid};
    static constexpr std::array in_encounter{Trigger, Creature, Item};
    static constexpr std::array in_creature{Trigger, Item, Conversation};
    static constexpr std::array in_trigger{Creature, Item, Trigger};
    switch (owner) {
        case Theme: return in_theme;
        case Encounter: return in_encounter;
        case Creature: return in_creature;
        case Trigger: return in_trigger;
        case Area: return {};  // its maps are in the other tree
        default: return parts_of(owner);
    }
}

bool has_folders(Kind owner) { return owner == Kind::Tome || owner == Kind::Map; }

bool has_parts(const Object& object, Kind owner) {
    bool found = false;
    for (const Kind kind : shown_parts(owner)) {
        with_list(object, kind, [&](const auto& list) { found = found || !list.empty(); });
    }
    return found;
}

}  // namespace

void Trees::frame() {
    lines_ = 0;
    const Gui& gui = desk_.gui;
    const auto tome = desk_.document().tome();
    const std::string tome_title = gui.text("tree.tome", {{"name", tome->name}}) + tome_window;
    if (ImGui::Begin(tome_title.c_str())) {
        ImGui::PushID(desk_.origin().c_str());  // every tome has open lines of its own
        take_keys(desk_);
        draw_object({}, Object(tome));
        draw_menu();
        ImGui::PopID();
    }
    ImGui::End();

    auto area = tome->areas.find(desk_.area());
    if (!area && !tome->areas.empty()) {
        area = tome->areas[0];
        desk_.open_area(area->index);
    }
    const std::string area_title =
        gui.text("tree.area", {{"name", area ? area->name : std::string()}}) + area_window;
    if (ImGui::Begin(area_title.c_str()) && area) {
        ImGui::PushID(desk_.origin().c_str());
        take_keys(desk_);
        if (area->plot) {
            const Line maps{{{Kind::Area, area->index}}, Kind::Map};
            draw_parts(maps.place, Object(area), Kind::Map);
            if (ImGui::IsWindowHovered() && !ImGui::IsAnyItemHovered() &&
                ImGui::IsMouseReleased(ImGuiMouseButton_Right)) {
                desk_.choose(maps);  // an area has no line of its own here
                opens_menu_ = true;
            }
            draw_menu();
        } else {
            ImGui::TextWrapped("%s", gui.text("tree.damaged", {{"file", area->file_name}}).c_str());
        }
        ImGui::PopID();
    }
    ImGui::End();
    desk_.forget_shown();
    if (!ImGui::IsDragDropActive()) {
        desk_.carried.reset();
    }
}

void Trees::draw_menu() {
    if (std::exchange(opens_menu_, false)) {
        ImGui::OpenPopup("menu");
    }
    if (ImGui::BeginPopup("menu")) {
        draw_commands(desk_, desk_.chosen());
        ImGui::EndPopup();
    }
}

std::string Trees::folder_name(Kind owner, Kind kind) const {
    const std::string key = owner == Kind::Tome && kind == Kind::Creature ? "party"
                            : owner == Kind::Map && kind == Kind::Creature
                                ? "wanderers"
                                : std::string(key_of(kind));
    return desk_.gui.text("folder." + key);
}

void Trees::draw_folder(const Path& owner, const Object& object, Kind kind) {
    bool is_empty = true;
    with_list(object, kind, [&](const auto& list) { is_empty = list.empty(); });
    const Line line{owner, kind};
    const Kind of = owner.empty() ? Kind::Tome : owner.back().kind;
    if (begin_line(line, folder_name(of, kind), Icon::Folder, !is_empty)) {
        const auto top = std::exchange(top_, {});
        draw_parts(owner, object, kind);
        end_line(top);
    }
}

void Trees::draw_parts(const Path& owner, const Object& object, Kind kind) {
    with_list(object, kind, [&](const auto& list) {
        for (const std::size_t number : order_of(object, kind, desk_.memory.sorted)) {
            const auto& part = list[number];
            draw_object(owner / Step{kind, part->index}, Object(part));
        }
    });
}

void Trees::draw_object(const Path& place, const Object& object) {
    Kind kind = Kind::Tome;
    object.visit([&]<class T>(const T&) { kind = kind_of<T>; });
    std::string label = label_of(object);
    if (label.empty()) {
        label = desk_.gui.text("tree.nameless");
    }
    if (!begin_line({place}, label, icon_of(kind), has_parts(object, kind) || has_folders(kind))) {
        return;
    }
    const auto top = std::exchange(top_, {});
    if (kind == Kind::Map && begin_line({.place = place, .is_picture = true},
                                        desk_.gui.text("tree.picture"), Icon::Map, false)) {
        end_line({});
    }
    for (const Kind part : shown_parts(kind)) {
        if (!has_folders(kind)) {
            draw_parts(place, object, part);
        } else if (desk_.document().can_add(place, part)) {
            draw_folder(place, object, part);
        }
    }
    end_line(top);
}

/// What is in a line that has just been opened can be seen, as far as there is room for it below
/// the line itself.
void Trees::end_line(std::optional<float> top) {
    ImGui::TreePop();
    if (top) {
        const ImRect& room = ImGui::GetCurrentWindow()->InnerClipRect;
        const float hidden = ImGui::GetCursorScreenPos().y - room.Max.y;
        if (hidden > 0) {
            ImGui::SetScrollY(ImGui::GetScrollY() + std::min(hidden, *top - room.Min.y));
        }
    }
}

bool Trees::begin_line(const Line& line, const std::string& label, Icon icon, bool has_parts) {
    ++lines_;
    const std::optional<Path>& shown = desk_.shown();
    // The shown object is deeper in this branch.
    const bool leads = shown && shown->size() > line.place.size() &&
                       is_inside(*shown, line.place) &&
                       (!line.folder || (*shown)[line.place.size()].kind == line.folder);
    if (all_open_ || (leads && has_parts)) {
        ImGui::SetNextItemOpen(true);
    } else if (line.place.empty() && !line.folder) {
        ImGui::SetNextItemOpen(true, ImGuiCond_Once);
    }
    ImGuiTreeNodeFlags flags = ImGuiTreeNodeFlags_OpenOnArrow |
                               ImGuiTreeNodeFlags_NavLeftJumpsToParent |
                               ImGuiTreeNodeFlags_DrawLinesToNodes;
    if (line.folder) {
        flags |= ImGuiTreeNodeFlags_OpenOnDoubleClick;
    }
    if (!has_parts) {
        flags |= ImGuiTreeNodeFlags_Leaf;
    }
    if (line == desk_.chosen()) {
        flags |= ImGuiTreeNodeFlags_Selected;
    }
    const Step step = line.place.empty() ? Step{} : line.place.back();
    const std::string id = line.is_picture ? "picture"
                           : line.folder   ? std::string(key_of(*line.folder))
                                           : std::format("{} {}", key_of(step.kind),
                                                         step.index);  // among its neighbours
    // ImGui keeps clicks with modifiers for a choice of many lines. Here Shift means a copy, and
    // the author may hold it before the mouse has taken the line.
    bool& shift = ImGui::GetIO().KeyShift;
    const bool has_shift = std::exchange(shift, false);
    const bool open = tree_line(id.c_str(), icon, label, flags);
    if (open && ImGui::IsItemToggledOpen()) {
        top_ = ImGui::GetItemRectMin().y;
    }
    shift = has_shift;
    desk_.gui.note("line " + label);

    // Keys move the focus, and the mouse does it too.
    if (ImGui::IsItemFocused() && focused_ != line) {
        focused_ = line;
        desk_.choose(line);
    }
    if (ImGui::IsItemClicked()) {
        desk_.choose(line);
    }
    if (ImGui::IsItemHovered() && ImGui::IsMouseReleased(ImGuiMouseButton_Right)) {
        desk_.choose(line);
        opens_menu_ = true;
    }
    const bool is_object = !line.folder && !line.is_picture;
    if (shown == line.place && is_object) {
        ImGui::SetScrollHereY();
    }
    if (shown == line.place && is_object && line == desk_.chosen()) {
        focused_ = line;
        if (ImGui::IsWindowFocused()) {
            ImGui::FocusItem();
        } else {  // the author works in another window, and the keys are needed there
            ImGuiWindow& window = *ImGui::GetCurrentWindow();
            window.NavLastIds[ImGuiNavLayer_Main] = ImGui::GetItemID();
        }
    }
    if (!line.folder && ImGui::IsItemHovered() &&
        ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left)) {
        if (line.is_picture) {
            desk_.open_map(line.place);
        } else if (!line.place.empty() && line.place.back().kind == Kind::Area) {
            desk_.open_area(line.place.back().index);
        } else {
            desk_.open(line.place);
        }
    }
    if (!line.is_picture) {
        carry(line);
        drop(line);
    }
    return open;
}

void Trees::carry(const Line& line) {
    if (line.folder || line.place.empty() || !ImGui::BeginDragDropSource()) {
        return;
    }
    desk_.carried = {.kind = line.place.back().kind, .place = line.place};
    ImGui::SetDragDropPayload("object", nullptr, 0);
    ImGui::TextUnformatted(label_of(desk_.document().find(line.place)).c_str());
    ImGui::EndDragDropSource();
}

/// The upper part of a line means "in front of it", if both are in the same list. Otherwise the
/// object goes inside.
std::optional<Trees::Target> Trees::target_of(const Line& line, Kind kind) const {
    const Document& document = desk_.document();
    if (line.folder) {
        return line.folder == kind ? std::optional(Target{line.place, {}}) : std::nullopt;
    }
    const bool inside = document.can_add(line.place, kind);
    const bool beside = !line.place.empty() && line.place.back().kind == kind;
    const float upper = ImGui::GetMousePos().y - ImGui::GetItemRectMin().y;
    if (beside && (!inside || upper < ImGui::GetItemRectSize().y / 3)) {
        return Target{owner_of(line.place), line.place.back().index};
    }
    return inside ? std::optional(Target{line.place, {}}) : std::nullopt;
}

/// Moves, or copies with Shift. What comes from the library is always a copy. Am_Project.frm:987
void Trees::drop(const Line& line) {
    if (!desk_.carried || !ImGui::BeginDragDropTarget()) {
        return;
    }
    const Cargo& cargo = *desk_.carried;
    const auto target = target_of(line, cargo.kind);
    if (target && (cargo.guest || !is_inside(target->owner, cargo.place))) {
        const ImGuiPayload* const payload =
            ImGui::AcceptDragDropPayload("object", ImGuiDragDropFlags_AcceptBeforeDelivery |
                                                       ImGuiDragDropFlags_AcceptNoDrawDefaultRect);
        ImDrawList& list = *ImGui::GetForegroundDrawList();
        const ImVec2 corner = ImGui::GetItemRectMin();
        const ImVec2 end = ImGui::GetItemRectMax();
        const ImU32 colour = ImGui::GetColorU32(ImGuiCol_DragDropTarget);
        if (target->next) {
            list.AddLine(corner, {end.x, corner.y}, colour, 2);
        } else {
            list.AddRect(corner, end, colour, 0, 2);
        }
        if (payload != nullptr && payload->IsDelivery()) {
            const bool copy = ImGui::GetIO().KeyShift;
            desk_.later([&desk = desk_, copy, from = cargo, to = *target] {
                Document& document = desk.document();
                const auto place = from.guest ? desk.insert(to.owner, *from.guest, {}, to.next)
                                   : copy     ? document.paste(to.owner, document.find(from.place))
                                              : document.move(from.place, to.owner, to.next);
                if (place) {
                    desk.show(*place);
                }
            });
        }
    }
    ImGui::EndDragDropTarget();
}

}  // namespace ors::creator
