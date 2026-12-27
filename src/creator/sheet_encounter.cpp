// The sheets of an encounter and of a theme. Am_EncProp.frm, Am_ThemeProp.frm
#include <algorithm>
#include <cmath>
#include <format>
#include <optional>
#include <string>

#include "core/game/battlefield.h"
#include "core/model/names.h"
#include "creator/generator.h"
#include "creator/labels.h"
#include "creator/sheets.h"

namespace ors::creator {
namespace {

using core::Encounter;
using core::Field;

// ------------------------------------------------------------------- The field of a battle

constexpr ImVec2 whole{768, 471};  // the game stretches every picture to this size
constexpr ImVec2 cell{48, 24};

/// The upper left corner, as the game places it. 2004:Dt_Main.frm:4126
ImVec2 corner_of(core::Point place) {
    const float shift = place.y % 2 == 0 ? 0 : cell.x / 2;
    return {12 + shift + static_cast<float>(place.x) * cell.x,
            447 - static_cast<float>(place.y + 1) * cell.y};
}

std::optional<core::Point> cell_at(ImVec2 point) {
    const int row = static_cast<int>(std::floor((447 - point.y) / cell.y));
    const float left = corner_of({0, row}).x;
    const core::Point place{static_cast<int>(std::floor((point.x - left) / cell.x)), row};
    return Field::contains(place) ? std::optional(place) : std::nullopt;
}

ImU32 colour_of(int ground) {
    switch (ground) {
        case Field::Blocked: return IM_COL32(90, 150, 240, 150);
        case Field::ForParty: return IM_COL32(244, 206, 70, 150);
        case Field::ForEnemies: return IM_COL32(232, 72, 60, 150);
        default: return 0;
    }
}

/// The picture that the game will show. It looks at the cell where the party stands, here this is
/// the first one that belongs to the encounter.
std::string wallpaper_of(const Fields& fields, const Encounter& encounter) {
    if (!encounter.picture().empty()) {
        return std::string(encounter.picture());
    }
    const auto map = fields.desk.document().find(owner_of(fields.place)).as<core::Map>();
    if (!map) {
        return {};  // it belongs to a theme
    }
    for (int y = 0; y <= map->last_y(); ++y) {
        for (int x = 0; x <= map->last_x(); ++x) {
            if (map->at(x, y).encounter == encounter.index) {
                if (const auto here = core::wallpaper_of_tiles(*map, {x, y}); !here.empty()) {
                    return std::string(here);
                }
            }
        }
    }
    return map->tile_sets.empty() ? std::string() : map->tile_sets[0]->picture;
}

/// The left button puts a mark, the right one takes it away. Am_EncProp.frm:740
void draw_field(const Fields& fields, Encounter& encounter) {
    // What the author puts there now, every window remembers it.
    ImGuiStorage& storage = *ImGui::GetStateStorage();
    const ImGuiID tool = ImGui::GetID("tool");
    for (const int ground : {Field::Blocked, Field::ForParty, Field::ForEnemies}) {
        const std::string key = std::format("field_of_battle.{}", ground);
        ImGui::PushStyleColor(ImGuiCol_CheckMark, colour_of(ground) | IM_COL32_A_MASK);
        if (ImGui::RadioButton(fields.gui.label(key).c_str(),
                               storage.GetInt(tool, Field::Blocked) == ground)) {
            storage.SetInt(tool, ground);
        }
        ImGui::PopStyleColor();
        fields.gui.note(key);
        ImGui::SameLine();
    }
    Field field = Field::of(encounter);
    if (fields.gui.button("field_of_battle.clear")) {
        Field().write_to(encounter);
        fields.changed();
    }

    const ImVec2 room = ImGui::GetContentRegionAvail();
    const float scale = std::clamp(room.x / whole.x, 0.5F, 1.5F);
    const ImVec2 size{whole.x * scale, whole.y * scale};
    const ImVec2 corner = ImGui::GetCursorScreenPos();
    const ImVec2 place = ImGui::GetCursorPos();
    ImGui::InvisibleButton("field", size,
                           ImGuiButtonFlags_MouseButtonLeft | ImGuiButtonFlags_MouseButtonRight);
    const bool is_held = ImGui::IsItemActive();
    const bool is_under_mouse = ImGui::IsItemHovered();
    ImGui::SetCursorPos(place);
    const engine::Texture& picture =
        fields.desk.gallery().picture(core::Asset::Wallpaper, wallpaper_of(fields, encounter));
    ImDrawList& list = *ImGui::GetWindowDrawList();
    if (picture) {
        draw_part(picture, {0, 0, 1, 1}, size);
    } else {
        ImGui::Dummy(size);
        list.AddRectFilled(corner, {corner.x + size.x, corner.y + size.y},
                           IM_COL32(40, 60, 40, 255));
    }

    const ImVec2 mouse = ImGui::GetMousePos();
    const auto pointed = cell_at({(mouse.x - corner.x) / scale, (mouse.y - corner.y) / scale});
    if (is_held && pointed) {
        const int ground = ImGui::IsMouseDown(ImGuiMouseButton_Left)
                               ? storage.GetInt(tool, Field::Blocked)
                               : static_cast<int>(Field::Free);
        if (field.at(*pointed) != ground) {
            field.set(*pointed, ground);
            field.write_to(encounter);
            fields.changed();
        }
    }
    Robot* const robot = fields.gui.robot();
    for (int row = 0; row < Field::rows; ++row) {
        for (int column = 0; column < Field::columns; ++column) {
            const core::Point here{column, row};
            const ImVec2 at = corner_of(here);
            const ImVec2 from{corner.x + at.x * scale, corner.y + at.y * scale};
            const ImVec2 to{from.x + cell.x * scale, from.y + cell.y * scale};
            if (const int ground = field.at(here); ground != Field::Free) {
                list.AddRectFilled(from, {to.x - 1, to.y - 1}, colour_of(ground));
            }
            const bool is_pointed = is_under_mouse && pointed == here;
            list.AddRect(from, {to.x, to.y},
                         is_pointed ? IM_COL32(255, 255, 255, 255) : IM_COL32(255, 255, 255, 40));
            if (robot != nullptr && robot->wanted() == std::format("cell {},{}", column, row)) {
                robot->found({(from.x + to.x) / 2, (from.y + to.y) / 2});
            }
        }
    }
}

// --------------------------------------------------------------------------- The pages

// Am_EncProp.frm:872
void draw_general(const Fields& fields, Encounter& encounter) {
    fields.line("field.name", encounter.name);
    const auto map = fields.desk.document().find(owner_of(fields.place)).as<core::Map>();
    if (map && std::ranges::count(map->encounters, encounter.name,
                                  [](const auto& other) { return other->name; }) > 1) {
        fields.warning("encounter.same_name");  // scripts look for it. Am_EncProp.frm:903
    }
    fields.paragraph("encounter.first_entry", encounter.first_entry, 5);
    fields.paragraph("encounter.second_entry", encounter.second_entry, 4);
    const Columns columns("flags", 2);
    bool active = encounter.is_active();
    if (fields.flag("encounter.active", active)) {
        encounter.set_active(active);
    }
    fields.flag("encounter.can_talk", encounter, Encounter::CanTalk);
    fields.flag("encounter.show_name", encounter, Encounter::UseHint);
    columns.next();
    if (fields.desk.document().is_community()) {
        fields.flag("encounter.can_camp", encounter, Encounter::CanRest);
    }
    fields.flag("encounter.entered", encounter, Encounter::HaveEntered);
    fields.flag("encounter.dark", encounter, Encounter::Dark);
}

void draw_battle(const Fields& fields, Encounter& encounter) {
    {
        const Columns columns("battle", 2);
        fields.flag("encounter.can_fight", encounter, Encounter::CanFight);
        columns.next();
        fields.flag("encounter.can_flee", encounter, Encounter::CanFlee);
    }
    fields.number("encounter.chance_to_flee", encounter.chance_to_flee, {0, 100});
    std::string picture(encounter.picture());
    if (fields.file("encounter.wallpaper", picture, core::Asset::Wallpaper, "wallpaper.of_tile")) {
        encounter.wallpaper.replace(0, encounter.picture().size(), picture);
    }
    draw_field(fields, encounter);
}

// "Tiles Locked?" is not here: nobody has ever read this field. Am_EncProp.frm:909
void draw_generation(const Fields& fields, Encounter& encounter) {
    fields.flag("encounter.upon_entry", encounter, Encounter::GenerateUponEntry);
    fields.choice("encounter.class", encounter.classification,
                  terms(fields.gui, "encounter_class", 9, core::encounter_class_name));
    Choices themes{{0, fields.gui.text("encounter.no_theme")}};
    if (const auto map = fields.desk.document().find(owner_of(fields.place)).as<core::Map>()) {
        for (const auto& theme : map->themes) {
            themes.push_back({theme->index, theme->name});
        }
    }
    fields.choice("encounter.theme", encounter.parent_theme, themes);
    fields.gui.title("encounter.makes");
    fields.flag("encounter.makes_creatures", encounter, Encounter::RegenCreatures);
    fields.flag("encounter.makes_items", encounter, Encounter::RegenItems);
    fields.flag("encounter.makes_triggers", encounter, Encounter::RegenTriggers);
    fields.flag("encounter.makes_text", encounter, Encounter::RegenDescription);
    fields.make("encounter.make");
}

}  // namespace

void draw_sheet(const Fields& fields, Encounter& encounter) {
    if (!ImGui::BeginTabBar("pages")) {
        return;
    }
    if (const Page page(fields.gui, "page.general"); page) {
        draw_general(fields, encounter);
    }
    if (const Page page(fields.gui, "page.battle"); page) {
        draw_battle(fields, encounter);
    }
    if (const Page page(fields.gui, "page.generation"); page) {
        draw_generation(fields, encounter);
    }
    for (const Kind kind : {Kind::Creature, Kind::Item, Kind::Trigger}) {
        draw_parts_page(fields, kind);
    }
    ImGui::EndTabBar();
}

// Am_ThemeProp.frm:600
void draw_sheet(const Fields& fields, core::Theme& theme) {
    if (!ImGui::BeginTabBar("pages")) {
        return;
    }
    if (const Page page(fields.gui, "page.general"); page) {
        fields.line("field.name", theme.name);
        fields.paragraph("field.comments", theme.comments, 5);
        fields.number("theme.encounters", theme.coverage, natural_range);
        draw_challenge(fields, theme.style);
        fields.bit("theme.quest", theme.flags, core::Theme::Quest);
        fields.bit("theme.major", theme.flags, core::Theme::Major);
        if (const auto map = fields.desk.document().find(owner_of(fields.place)).as<core::Map>()) {
            fields.make("theme.make");
            const Share share = share_of(*map, theme);
            ImGui::TextWrapped(
                "%s",
                fields.gui.text("theme.share", {{"own", share.own}, {"free", share.free}}).c_str());
        }
    }
    for (const Kind kind :
         {Kind::Encounter, Kind::Creature, Kind::Item, Kind::Trigger, Kind::Factoid}) {
        draw_parts_page(fields, kind);
    }
    ImGui::EndTabBar();
}

}  // namespace ors::creator
