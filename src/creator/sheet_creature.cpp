// The sheet of a creature. Am_MonsProp.frm
#include <algorithm>
#include <array>
#include <cfloat>
#include <format>
#include <string>
#include <string_view>

#include "app/graphics/pictures.h"
#include "core/model/names.h"
#include "creator/generator.h"
#include "creator/labels.h"
#include "creator/rules.h"
#include "creator/sheets.h"

namespace ors::creator {
namespace {

using core::Asset;
using core::Creature;

// ---------------------------------------------------------------------------- The pictures

/// The face goes to the panels of the party. It is somewhat larger than the frame of the original:
/// this is what the player sees. 2004:Dt_Main.frm:13265
struct Face {
    static constexpr float width = 53;
    static constexpr float height = 61;
    static constexpr int left_of_place = 6;  // the place in the file is inside of the frame
    static constexpr int top_of_place = 15;

    float left = 0;
    float top = 0;
};

Face face_of(const Creature& creature) {
    return {static_cast<float>(std::max(creature.face_left - Face::left_of_place, 0)),
            static_cast<float>(std::max(creature.face_top - Face::top_of_place, 0))};
}

/// The author takes the frame with the mouse. Am_MonsProp.frm:2221
void draw_face(const Fields& fields, Creature& creature) {
    const engine::Texture& picture =
        fields.desk.gallery().picture(Asset::Creature, creature.picture());
    if (!picture) {
        return;
    }
    const ImVec2 corner = ImGui::GetCursorScreenPos();
    const ImVec2 place = ImGui::GetCursorPos();
    const float room = ImGui::GetFontSize() * 16;
    const float scale = draw_picture(picture, {ImGui::GetContentRegionAvail().x, room});
    ImGui::SetCursorPos(place);
    ImGui::InvisibleButton("face", {picture.width() * scale, picture.height() * scale});
    fields.gui.note("creature.face");
    fields.gui.explain("creature.face");
    if (ImGui::IsItemActive()) {
        const ImVec2 mouse = ImGui::GetMousePos();
        const auto along = [&](float at, float size, float whole) {
            return static_cast<int>(
                std::clamp(at / scale - size / 2, 0.0F, std::max(whole - size, 0.0F)));
        };
        const int left = along(mouse.x - corner.x, Face::width, picture.width());
        const int top = along(mouse.y - corner.y, Face::height, picture.height());
        const int new_left = left + Face::left_of_place;
        const int new_top = top + Face::top_of_place;
        if (new_left != creature.face_left || new_top != creature.face_top) {
            creature.face_left = new_left;
            creature.face_top = new_top;
            fields.changed();
        }
    }
    const Face face = face_of(creature);
    const ImVec2 from{corner.x + face.left * scale, corner.y + face.top * scale};
    ImGui::GetWindowDrawList()->AddRect(
        from, {from.x + Face::width * scale, from.y + Face::height * scale},
        IM_COL32(244, 206, 70, 255));
    // A small picture is stretched.
    const float width = std::min(Face::width, picture.width() - face.left);
    const float height = std::min(Face::height, picture.height() - face.top);
    ImGui::SameLine();
    draw_part(picture,
              {face.left / picture.width(), face.top / picture.height(), width / picture.width(),
               height / picture.height()},
              {app::Pictures::portrait_width, app::Pictures::portrait_height});
}

void draw_pictures(const Fields& fields, Creature& creature) {
    const bool community = fields.desk.document().is_community();
    std::string picture = creature.picture();
    if (fields.file("creature.picture", picture, Asset::Creature)) {
        creature.set_picture(picture);
    }
    std::string portrait = creature.portrait();
    if (fields.file("creature.portrait", portrait, Asset::Creature, "creature.face_as_portrait")) {
        creature.set_portrait(portrait);
        if (community) {
            // Without a third name the original takes the second one for the picture of the dead.
            creature.set_corpse(creature.corpse());
        }
    }
    if (community) {
        std::string corpse = creature.corpse();
        if (fields.file("creature.corpse", corpse, Asset::Creature)) {
            creature.set_corpse(corpse);
        }
    }
    if (creature.portrait().empty()) {
        draw_face(fields, creature);
    } else {
        draw_picture(fields.desk.gallery().picture(Asset::Creature, creature.portrait()),
                     {ImGui::GetContentRegionAvail().x, ImGui::GetFontSize() * 16});
    }
}

// ------------------------------------------------------------------------------- The pages

void draw_general(const Fields& fields, Creature& creature) {
    const Columns columns("general", 2);
    fields.line("creature.name", creature.name);
    fields.line("creature.race", creature.race);
    if (fields.desk.document().is_community()) {
        std::string home = creature.home;
        if (fields.line("creature.home", home)) {
            creature.set_home(home);
        }
    }
    fields.paragraph("creature.comments", creature.comments, 5);
    fields.flag("creature.male", creature, Creature::Male);
    fields.flag("creature.friendly", creature, Creature::Friendly);
    fields.flag("creature.by_computer", creature, Creature::DmControlled);
    fields.flag("creature.aggressive", creature, Creature::Aggressive);
    if (!lets_go(creature)) {
        fields.warning("conversation.never_ends");
    }
    fields.flag("creature.guard", creature, Creature::Guard);
    fields.flag("creature.inanimate", creature, Creature::Inanimate);
    fields.flag("creature.stays_in_tome", creature, Creature::RequiredInTome);
    bool on_adventure = creature.on_adventure();
    if (fields.flag("creature.on_adventure", on_adventure)) {
        creature.set_on_adventure(on_adventure);
    }
    columns.next();
    draw_pictures(fields, creature);
}

/// A creature has one size, in 2004 the boxes let it have several.
void draw_size(const Fields& fields, Creature& creature) {
    constexpr int all = 0x1F;
    Choices sizes{{0, fields.gui.text("size.none")}};
    for (int size = 1; size <= 5; ++size) {
        sizes.push_back({size, fields.gui.text(std::format("size.{}", size))});
    }
    int size = (creature.size & all) == 0 ? 0 : static_cast<int>(creature.body_size());
    if (fields.choice("creature.size", size, sizes)) {
        creature.size = (creature.size & ~all) | (size == 0 ? 0 : 1 << (size - 1));
    }
}

/// Am_MonsProp.frm:2032
void draw_usual_points(const Fields& fields, Creature& creature) {
    constexpr std::string_view key = "creature.usual_points";
    const int usual = usual_experience(creature.level);
    ImGui::BeginDisabled(usual == creature.experience);
    if (ImGui::Button(Gui::named(fields.gui.text(key, {{"points", usual}}), key).c_str())) {
        creature.experience = usual;
        fields.changed();
    }
    ImGui::EndDisabled();
    fields.gui.note(key);
    fields.gui.explain(key);
}

void draw_abilities(const Fields& fields, Creature& creature) {
    const core::Ruleset& rules = fields.desk.rules();
    const Columns columns("abilities", 2);
    fields.gui.title("creature.experience");
    if (int level = creature.level; fields.number("creature.level", level, {1, 255})) {
        creature.set_level(level);
    }
    fields.number("creature.points", creature.experience, {0, 2'000'000'000});
    draw_usual_points(fields, creature);
    fields.number("creature.skill_points", creature.skill_points, natural_range);
    fields.gui.title("creature.strength_and_health");
    fields.number("creature.strength", creature.strength, byte_range);
    fields.number("creature.agility", creature.agility, byte_range);
    if (fields.number("creature.will", creature.will, byte_range)) {
        creature.set_eternium(creature.eternium, rules);
    }
    fields.number("creature.eternium", creature.eternium, {0, creature.eternium_max(rules)});
    if (fields.number("creature.health_max", creature.hp_max, natural_range)) {
        creature.set_hp(creature.hp);
    }
    fields.number("creature.health", creature.hp, {-32768, creature.hp_max});
    fields.fact("creature.action_points", std::to_string(creature.action_points_max()));
    fields.fact("creature.movement_cost", std::to_string(creature.movement_cost(rules)));

    columns.next();
    fields.gui.title("creature.kind");
    draw_size(fields, creature);
    if (int rank = creature.combat_rank();
        fields.choice("creature.rank", rank, terms(fields.gui, "rank", 4))) {
        creature.set_combat_rank(rank);
    }
    {
        const Columns families("families", 2);
        for (int row = 0; row < 5; ++row) {
            for (const int family : {row, row + 5}) {
                fields.bit(std::format("creature_family.{}", family), creature.family, 1 << family);
                families.next();
            }
        }
    }
    // Only those who think have vices. Am_MonsProp.frm:2436
    fields.gui.title("creature.vices");
    ImGui::BeginDisabled(!creature.is_family(0));
    fields.number("vice.lunacy", creature.lunacy, byte_range);
    fields.number("vice.revelry", creature.revelry, byte_range);
    fields.number("vice.wrath", creature.wrath, byte_range);
    fields.number("vice.pride", creature.pride, byte_range);
    fields.number("vice.greed", creature.greed, byte_range);
    fields.number("vice.lust", creature.lust, byte_range);
    ImGui::EndDisabled();
}

// Eleven names for each kind of a body, only 2.6.x has more than one. Bd.bas:2049
constexpr int names_of_body = 11;

void draw_body(const Fields& fields, Creature& creature) {
    const Gui& gui = fields.gui;
    gui.title("creature.body");
    int body = creature.body[0].type / names_of_body;
    if (fields.desk.document().is_community() &&
        fields.choice("creature.body_kind", body, terms(gui, "body", 4))) {
        for (Creature::BodyPart& part : creature.body) {
            part.type = body * names_of_body + part.type % names_of_body;
        }
    }
    Choices names;
    for (const Choice& name : terms(gui, "body_part", names_of_body * 4, core::body_part_name)) {
        if (name.value / names_of_body == body) {
            names.push_back(name);
        }
    }
    if (!ImGui::BeginTable("parts of the body", 4, ImGuiTableFlags_SizingFixedFit)) {
        return;
    }
    const float letter = ImGui::GetFontSize();
    for (const float width : {2.0F, 14.0F, 8.0F, 10.0F}) {
        ImGui::TableSetupColumn("", ImGuiTableColumnFlags_WidthFixed, width * letter);
    }
    for (const char* const title :
         {"body.number", "body.part", "body.protection", "body.covered_by"}) {
        ImGui::TableNextColumn();
        ImGui::TextUnformatted(gui.text(title).c_str());
    }
    for (std::size_t i = 0; i < creature.body.size(); ++i) {
        ImGui::TableNextColumn();
        ImGui::AlignTextToFramePadding();
        ImGui::Text("%d", static_cast<int>(i) + 1);
        ImGui::TableNextColumn();
        ImGui::SetNextItemWidth(-FLT_MIN);
        fields.choose(std::format("part {}", i + 1), creature.body[i].type, names);
        ImGui::TableNextColumn();
        ImGui::SetNextItemWidth(-FLT_MIN);
        fields.type_number(std::format("protection {}", i + 1), creature.body[i].resistance,
                           whole_range);
        ImGui::TableNextColumn();
        ImGui::AlignTextToFramePadding();
        // What somebody wears protects these parts. 2004:Monster.cls:1250
        const char* const cover = i < 4    ? "armor.body"
                                  : i < 6  ? "armor.shield"
                                  : i == 6 ? "armor.helm"
                                           : "armor.nothing";
        ImGui::TextUnformatted(gui.text(cover).c_str());
    }
    ImGui::EndTable();
}

void draw_protection(const Fields& fields, Creature& creature) {
    fields.gui.title("creature.protection");
    const Columns columns("protection", 2);
    for (int row = 0; row < 4; ++row) {
        for (const int type : {row, row + 4}) {
            int bonus = creature.resistance_type_bonus(type);
            if (fields.choice(std::format("damage.{}", type + 1), bonus, protections(fields.gui))) {
                creature.set_resistance_type_bonus(type, bonus);
            }
            columns.next();
        }
    }
}

// The game has never played the sound of an attack, but the files have it. Am_MonsProp.frm:2263
void draw_sounds(const Fields& fields, Creature& creature) {
    struct Sound {
        const char* key;
        std::string Creature::* file;
        int once;
    };
    for (const Sound& sound : {Sound{"sound.move", &Creature::move_sound, 0x1},
                               Sound{"sound.hit", &Creature::hit_sound, 0x8},
                               Sound{"sound.die", &Creature::die_sound, 0x2},
                               Sound{"sound.attack", &Creature::attack_sound, 0x4}}) {
        fields.file(sound.key, creature.*sound.file, Asset::Sound, "sound.usual");
        ImGui::Indent();
        ImGui::PushID(sound.key);
        fields.bit("sound.once", creature.sound_flags, sound.once);
        ImGui::PopID();
        ImGui::Unindent();
    }
}

}  // namespace

void draw_sheet(const Fields& fields, Creature& creature) {
    if (!ImGui::BeginTabBar("pages")) {
        return;
    }
    if (const Page page(fields.gui, "page.general"); page) {
        draw_general(fields, creature);
    }
    if (const Page page(fields.gui, "page.abilities"); page) {
        draw_abilities(fields, creature);
    }
    if (const Page page(fields.gui, "page.armor"); page) {
        draw_body(fields, creature);
        draw_protection(fields, creature);
    }
    if (const Page page(fields.gui, "page.sounds"); page) {
        draw_sounds(fields, creature);
    }
    for (const Kind kind : {Kind::Item, Kind::Conversation, Kind::Trigger}) {
        draw_parts_page(fields, kind);
    }
    ImGui::EndTabBar();
}

}  // namespace ors::creator
