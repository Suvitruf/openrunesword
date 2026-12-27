#include "creator/commands.h"

#include <algorithm>
#include <cstddef>
#include <iterator>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#include "creator/labels.h"
#include "creator/library.h"

namespace ors::creator {
namespace {

bool is_object(const Line& line) { return !line.folder && !line.is_picture && !line.place.empty(); }

/// Where a copy goes: into the object, or beside it if it cannot hold such parts.
std::optional<Path> place_for(const Desk& desk, const Document& document, const Line& line) {
    const std::optional<Kind> kind = desk.copied_kind();
    if (!kind || (line.folder && line.folder != kind)) {
        return std::nullopt;
    }
    if (document.can_add(line.place, *kind)) {
        return line.place;
    }
    if (is_object(line) && document.can_add(owner_of(line.place), *kind)) {
        return owner_of(line.place);
    }
    return std::nullopt;
}

void paste(Desk& desk, const Path& owner, const WantedCell& cell) {
    desk.later([&desk, owner, cell, copy = desk.copies().front()] {
        if (const auto place = desk.paste(owner, copy, cell)) {
            desk.show(*place);
        }
    });
}

/// What the trees show after this object, or before it if it is the last one.
std::optional<Path> neighbour_of(const Desk& desk, const Path& place) {
    std::optional<Path> neighbour;
    const Path owner = owner_of(place);
    const Step self = place.back();
    const Object object = desk.document().find(owner);
    const auto order = order_of(object, self.kind, desk.memory.sorted);
    with_list(object, self.kind, [&](const auto& list) {
        const auto found = std::ranges::find(
            order, self.index, [&](std::size_t number) { return list[number]->index; });
        if (found != order.end() && order.size() > 1) {
            const auto next = std::next(found) == order.end() ? std::prev(found) : std::next(found);
            neighbour = owner / Step{self.kind, list[*next]->index};
        }
    });
    return neighbour;
}

/// Then the next one is chosen, so that the same key can take several objects away.
void remove(Desk& desk, const Path& place) {
    desk.later([&desk, place] {
        const auto neighbour = neighbour_of(desk, place);
        if (!desk.document().remove(place)) {
            return;
        }
        if (neighbour) {
            desk.show(*neighbour);
        } else {
            desk.choose({owner_of(place), place.back().kind});
        }
    });
}

/// What can be made here. A map stands beside others, its area has no line of its own there.
std::vector<std::pair<Path, Kind>> new_parts(const Document& document, const Line& line) {
    std::vector<std::pair<Path, Kind>> parts;
    if (line.folder) {
        parts.emplace_back(line.place, *line.folder);
    } else if (const Object object = document.find(line.place)) {
        object.visit([&]<class T>(const T&) {
            if constexpr (std::is_same_v<T, core::Map>) {
                parts.emplace_back(owner_of(line.place), Kind::Map);
            } else if constexpr (!std::is_same_v<T, core::Tome> && !std::is_same_v<T, core::Area>) {
                for (const Kind kind : parts_of(kind_of<T>)) {
                    parts.emplace_back(line.place, kind);
                }
            }
        });
    }
    std::erase_if(parts,
                  [&](const auto& part) { return !document.can_add(part.first, part.second); });
    return parts;
}

/// Am_mdi.Frm:3995
void draw_areas(Desk& desk, const Path& map) {
    if (!desk.gui.begin_menu("command.move_to_area", desk.document().tome()->areas.size() > 1)) {
        return;
    }
    for (const auto& area : desk.document().tome()->areas) {
        const Path place{{Kind::Area, area->index}};
        const std::string name = "area " + area->name;
        ImGui::PushID(area->index);
        if (ImGui::MenuItem(area->name.c_str(), nullptr, false,
                            area->plot && place != owner_of(map))) {
            desk.later([&desk, map, place] {
                if (const auto moved = desk.document().move(map, place)) {
                    desk.show(*moved);
                }
            });
        }
        desk.gui.note(name);
        ImGui::PopID();
    }
    ImGui::EndMenu();
}

}  // namespace

void add_part(Desk& desk, const Path& owner, Kind kind, const WantedCell& cell) {
    desk.later([&desk, owner, kind, cell] {
        if (const auto place = desk.document().add(owner, kind, cell)) {
            desk.show(*place);
            desk.open(*place);
        }
    });
}

void draw_insert(Desk& desk, const Line& line, const WantedCell& cell) {
    if (desk.gui.menu_item("command.insert_from_library")) {
        desk.choose(line);
        desk.open_library({cell});
    }
}

void draw_paste(Desk& desk, const Line& line, const WantedCell& cell) {
    const auto place = place_for(desk, desk.document(), line);
    if (desk.gui.menu_item("command.paste", "Ctrl+V", place.has_value())) {
        paste(desk, *place, cell);
    }
}

void draw_commands(Desk& desk, const Line& line, const WantedCell& cell) {
    const Gui& gui = desk.gui;
    const Document& document = desk.document();
    if (!line.folder && document.find(line.place).as<core::Map>() &&
        gui.menu_item("command.draw_map")) {
        desk.open_map(line.place);
    }
    if (line.is_picture) {
        return;
    }
    if (gui.menu_item("command.properties", "Alt+Enter",
                      !line.folder && document.find(line.place))) {
        desk.open(line.place);
    }
    if (const auto parts = new_parts(document, line); !parts.empty()) {
        for (const auto& [owner, kind] : parts) {
            if (gui.menu_item("new." + std::string(key_of(kind)))) {
                add_part(desk, owner, kind, cell);
            }
        }
    }
    draw_insert(desk, line, cell);
    ImGui::Separator();
    const bool has_object = is_object(line) && document.find(line.place);
    if (gui.menu_item("command.cut", "Ctrl+X", has_object)) {
        desk.copy(line.place);
        remove(desk, line.place);
    }
    if (gui.menu_item("command.copy", "Ctrl+C", has_object)) {
        desk.copy(line.place);
    }
    draw_paste(desk, line, cell);
    if (gui.menu_item("command.delete", "Delete", has_object)) {
        remove(desk, line.place);
    }
    if (!has_object || extension_of(line.place.back().kind).empty()) {
        return;
    }
    ImGui::Separator();
    if (gui.menu_item("command.save_to_library")) {
        desk.keep(line.place);
    }
    if (line.place.back().kind == Kind::Map) {
        draw_areas(desk, line.place);
    }
}

void take_keys(Desk& desk, const WantedCell& cell) {
    const Line line = desk.chosen();
    const bool has_object = is_object(line) && desk.document().find(line.place);
    if (line.is_picture) {
        return;
    }
    if (ImGui::Shortcut(ImGuiMod_Alt | ImGuiKey_Enter) && !line.folder) {
        desk.open(line.place);
    }
    if (ImGui::Shortcut(ImGuiMod_Ctrl | ImGuiKey_X) && has_object) {
        desk.copy(line.place);
        remove(desk, line.place);
    }
    if (ImGui::Shortcut(ImGuiMod_Ctrl | ImGuiKey_C) && has_object) {
        desk.copy(line.place);
    }
    if (ImGui::Shortcut(ImGuiMod_Ctrl | ImGuiKey_V)) {
        if (const auto place = place_for(desk, desk.document(), line)) {
            paste(desk, *place, cell);
        }
    }
    if (ImGui::Shortcut(ImGuiKey_Delete) && has_object) {
        remove(desk, line.place);
    }
}

}  // namespace ors::creator
