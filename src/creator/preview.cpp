#include "creator/preview.h"

#include <imgui.h>

#include <format>
#include <utility>

#include "core/game/map_layout.h"
#include "core/model/children.h"
#include "core/text.h"
#include "creator/fields.h"
#include "creator/labels.h"
#include "creator/map_canvas.h"
#include "creator/script_text.h"

namespace ors::creator {

using core::Asset;

namespace {

/// The generator drops all encounters that such a map has now.
bool is_laid_out_anew(const core::Map& map) {
    return map.is(core::Map::UponEntry) && !map.is(core::Map::Append) &&
           map.default_style != static_cast<int>(core::MapStyle::None);
}

}  // namespace

void Preview::show(Object object) {
    object_ = std::move(object);
    script_.clear();
    if (const auto trigger = object_.as<core::Trigger>()) {
        ScriptText script;
        script.read({trigger.get(), nullptr, nullptr}, trigger->statements);
        script_ = script.text();
    }
}

void Preview::draw() {
    begins_line_ = true;
    object_.visit([&](const auto& object) { tell(object); });
    draw_parts(object_);
}

/// The author sees what comes along. Tiles, their sets and entry points are in every map.
void Preview::draw_parts(const Object& owner) {
    owner.visit([&](auto& whole) {
        core::visit_lists(whole, [&](const auto& list) {
            constexpr Kind kind = kind_of<PartOf<decltype(list)>>;
            const auto map = owner.as<core::Map>();
            if (kind == Kind::Encounter && map && is_laid_out_anew(*map)) {
                return;
            }
            if constexpr (kind != Kind::Tile && kind != Kind::TileSet && kind != Kind::EntryPoint) {
                for (const auto& part : list) {
                    const Object object(part);
                    std::string label = label_of(object);
                    if (label.empty()) {
                        label = gui_.text("tree.nameless");
                    }
                    bool has_parts = false;
                    core::visit_lists(
                        *part, [&](const auto& inner) { has_parts = has_parts || !inner.empty(); });
                    ImGui::PushID(part.get());
                    const bool is_open =
                        tree_line("part", icon_of(kind), label,
                                  has_parts ? ImGuiTreeNodeFlags_None : ImGuiTreeNodeFlags_Leaf);
                    if (is_open) {
                        draw_parts(object);
                        ImGui::TreePop();
                    }
                    ImGui::PopID();
                }
            }
        });
    });
}

// -------------------------------------------------------------------------- Every kind

void Preview::tell(const core::Tome& tome) {
    fact("tome.party_size", tome.party_size);
    fact("tome.level", tome.party_average_level);
    words(tome.comments);
}

void Preview::tell(const core::Map& map) {
    fact("map.size", std::format("{} × {}", map.last_x() + 1, map.last_y() + 1));
    words(map.comments);
    if (map.is(core::Map::UponEntry)) {
        words(gui_.text("library.map_upon_entry"));
    }
    draw_small_map(gallery_, map, {ImGui::GetContentRegionAvail().x, ImGui::GetFontSize() * 18});
}

void Preview::tell(const core::Theme& theme) {
    fact("theme.encounters", theme.coverage);
    words(theme.comments);
}

void Preview::tell(const core::Encounter& encounter) {
    picture(Asset::Wallpaper, std::string(encounter.picture()));
    words(encounter.first_entry);
}

void Preview::tell(const core::Creature& creature) {
    picture(Asset::Creature, creature.picture());
    fact("creature.race", creature.race);
    fact("creature.level", creature.level);
    fact("creature.health_max", creature.hp_max);
    fact("creature.strength", creature.strength);
    fact("creature.agility", creature.agility);
    fact("creature.will", creature.will);
    fact("creature.points", creature.experience);
    words(creature.comments);
}

void Preview::tell(const core::Item& item) {
    picture(Asset::Item, item.picture);
    if (item.family > 0) {
        term("item.family", "item_family", item.family);
    }
    if (item.count > 1) {
        fact("item.count", item.count);
    }
    fact("item.value", item.value);
    fact("item.weight", item.own_weight);
    fact("item.bulk", item.own_bulk);
    if (item.capacity > 0) {
        fact("item.capacity", item.capacity);
    }
    if (item.damage > 0) {
        fact("item.damage", core::Dice::from_code(item.damage - 1).text());
    }
    if (item.damage_type() > 0) {
        term("item.damage_type", "damage", item.damage_type());
    }
    if (item.is_family(core::ItemFamily::Armor)) {
        term("item.place", "wear", item.wear_type());
        fact("item.resistance", item.resistance);
    }
    if (item.attack_bonus != 0) {
        fact("item.attack", item.attack_bonus);
    }
    if (item.defense != 0) {
        fact("item.defense", item.defense);
    }
    words(item.comments);
}

void Preview::tell(const core::Trigger& trigger) {
    words(trigger.comments);
    ImGui::PushFont(code_font(), 0);
    const float height = ImGui::CalcTextSize(script_.c_str()).y + ImGui::GetStyle().ScrollbarSize;
    if (ImGui::BeginChild("script", {0, height}, ImGuiChildFlags_None,
                          ImGuiWindowFlags_HorizontalScrollbar)) {
        ImGui::TextUnformatted(script_.c_str());
    }
    ImGui::EndChild();
    ImGui::PopFont();
}

void Preview::tell(const core::Conversation& conversation) { words(conversation.first_talk); }

// ------------------------------------------------------------------------------- Lines

void Preview::picture(Asset kind, const std::string& file) {
    if (const engine::Texture& texture = gallery_.picture(kind, file)) {
        draw_picture(texture, {ImGui::GetContentRegionAvail().x, ImGui::GetFontSize() * 12});
        begins_line_ = true;
    }
}

void Preview::words(const std::string& text) {
    const std::string shown(core::trim(text));
    if (!shown.empty()) {
        ImGui::TextWrapped("%s", shown.c_str());
        begins_line_ = true;
    }
}

void Preview::fact(std::string_view key, const std::string& value) {
    if (value.empty()) {
        return;
    }
    const ImGuiStyle& style = ImGui::GetStyle();
    const std::string name = gui_.text(key);
    if (!std::exchange(begins_line_, false)) {
        const float width = ImGui::CalcTextSize(name.c_str()).x + style.ItemInnerSpacing.x +
                            ImGui::CalcTextSize(value.c_str()).x;
        const float gap = style.ItemSpacing.x * 2;
        const float right = ImGui::GetCursorScreenPos().x + ImGui::GetContentRegionAvail().x;
        if (ImGui::GetItemRectMax().x + gap + width < right) {
            ImGui::SameLine(0, gap);
        }
    }
    ImGui::TextDisabled("%s", name.c_str());
    ImGui::SameLine(0, style.ItemInnerSpacing.x);
    ImGui::TextUnformatted(value.c_str());
}

void Preview::term(std::string_view key, std::string_view terms, int value) {
    const std::string term = std::format("{}.{}", terms, value);
    fact(key, gui_.has_text(term) ? gui_.text(term) : std::to_string(value));
}

}  // namespace ors::creator
