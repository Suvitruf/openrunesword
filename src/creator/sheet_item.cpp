// The sheet of a thing. Am_item.Frm
#include <algorithm>
#include <optional>
#include <string>

#include "core/model/names.h"
#include "creator/rules.h"
#include "creator/sheets.h"

namespace ors::creator {
namespace {

using core::Item;
using core::ItemFamily;

// ------------------------------------------------------------------------------- Choices

/// "1d4", "2d6+1": files hold them as one number. Am_item.Frm:1156
Choices dice(const Gui& gui) {
    constexpr int most = 255;
    Choices choices{{0, gui.text("dice.none")}};
    for (int code = 0; code < most; ++code) {
        choices.push_back({code + 1, core::Dice::from_code(code).text()});
    }
    return choices;
}

/// Types of damage, from 1 on.
Choices damages(const Gui& gui, bool with_none) {
    Choices choices = terms(gui, "damage", 9);
    if (!with_none) {
        choices.erase(choices.begin());
    }
    return choices;
}

// Coins of a world without gold are only in 2.6.4. Bd.bas:2235
Choices families(const Gui& gui, bool community) {
    return terms(gui, "item_family", community ? 19 : 18, [](int family) {
        constexpr int no_money = 18;
        return family == no_money ? std::string_view("Worthless currency")
                                  : core::item_family_name(family);
    });
}

// ------------------------------------------------------------------------------- The pages

void draw_general(const Fields& fields, Item& item) {
    fields.line("field.name", item.name);
    fields.paragraph("item.comments", item.comments, 5);
    fields.flag("item.use_description", item, Item::UseDescription);
    fields.flag("item.can_combine", item, Item::CanCombine);
    const Columns columns("general", 2);
    if (int count = item.count; fields.number("item.count", count, {1, 32767})) {
        item.set_count(count);
    }
    fields.number("item.value", item.value, natural_range);
    fields.number("item.weight", item.own_weight, natural_range);
    fields.number("item.bulk", item.own_bulk, natural_range);
    fields.number("item.capacity", item.capacity, natural_range);
    fields.flag("item.soft", item, Item::SoftCapacity);
    if (bool ready = item.is_ready(); fields.flag("item.ready", ready)) {
        item.set_ready(ready);
    }
    columns.next();
    fields.file("item.picture", item.picture, core::Asset::Item);
    draw_picture(fields.desk.gallery().picture(core::Asset::Item, item.picture),
                 {ImGui::GetContentRegionAvail().x, ImGui::GetFontSize() * 12});
}

void draw_two_hands(const Fields& fields, Item& item) {
    bool two_hands = item.wear_type() == Item::TwoHands;
    if (fields.flag("item.two_hands", two_hands)) {
        item.set_wear_type(two_hands ? Item::TwoHands : Item::OneHand);
    }
}

void draw_range(const Fields& fields, Item& item) {
    int range = item.range_type();
    if (fields.choice("item.range", range, terms(fields.gui, "range", 3))) {
        item.set_range_type(range);
    }
}

void draw_ammunition(const Fields& fields, Item& item) {
    int type = item.shoot_type();
    if (fields.choice("item.ammunition", type, terms(fields.gui, "ammunition", 8))) {
        item.set_shoot_type(type);
    }
}

void draw_damage(const Fields& fields, Item& item) {
    int type = item.damage_type();
    if (fields.choice("item.damage_type", type, damages(fields.gui, false))) {
        item.set_damage_type(type);
    }
    fields.choice("item.damage", item.damage, dice(fields.gui));
}

// Am_item.Frm:1325
void draw_weapon(const Fields& fields, Item& item) {
    const bool is_ammo = item.is_ammo();
    fields.number("item.attack", item.attack_bonus, whole_range);
    if (!is_ammo) {
        fields.number("item.action_points", item.stored_action_points, natural_range);
        fields.number("item.defense", item.defense, whole_range);
        draw_range(fields, item);
        draw_two_hands(fields, item);
    }
    fields.gui.title("item.what_damage");
    if (item.is_shooter()) {
        draw_ammunition(fields, item);
    } else {
        draw_damage(fields, item);
    }
    fields.number("item.damage_bonus", item.damage_bonus, whole_range);
    if (is_ammo) {
        draw_ammunition(fields, item);
    }
}

void draw_armor(const Fields& fields, Item& item) {
    constexpr int places = 10;  // hands are for weapons
    int place = item.wear_type();
    if (fields.choice("item.place", place,
                      terms(fields.gui, "wear", places, core::wear_type_name))) {
        item.set_wear_type(place);
    }
    fields.number("item.resistance", item.resistance, whole_range);
    fields.number("item.defense", item.defense, whole_range);
    fields.number("item.action_points", item.stored_action_points, natural_range);
    int type = item.resistance_type();
    if (fields.choice("item.protects_from", type, damages(fields.gui, true))) {
        item.set_resistance_type(type);
    }
    int bonus = item.resistance_bonus();
    if (fields.choice("item.protection", bonus, protections(fields.gui))) {
        item.set_resistance_bonus(bonus);
    }
}

/// Only in 2.6.x: in 2004 food does what its scripts do. Dt_Main.frm:3062
void draw_food(const Fields& fields, Item& item) {
    Choices effects = terms(fields.gui, "taste", 8);
    for (Choice& effect : effects) {
        ++effect.value;  // a type of damage
    }
    effects.insert(effects.begin(), {0, fields.gui.text("taste.by_scripts")});
    int effect = item.damage_type();
    if (fields.choice("item.effect", effect, effects)) {
        item.set_damage_type(effect);
    }
    fields.choice("item.strength_of_effect", item.damage, dice(fields.gui));
    if (int days = item.damage_bonus; fields.patient_number("item.shelf_life", days, {0, 500})) {
        set_shelf_life(item, days);
    }
}

/// The rules of 2004 do not look at it. Am_item.Frm:1739
void draw_user(const Fields& fields, Item& item) {
    fields.gui.title("item.who_can_use");
    if (int level = item.min_level(); fields.number("item.min_level", level, {0, 127})) {
        item.set_min_level(level);
    }
    if (bool examined = item.is_examined(); fields.flag("item.examined", examined)) {
        item.set_examined(examined);
    }
    Choices sizes{{0, fields.gui.text("size.everybody")}};
    for (int size = 1; size <= 5; ++size) {
        sizes.push_back({size, fields.gui.text("size." + std::to_string(size))});
    }
    int size = item.fits_everybody() ? 0 : static_cast<int>(item.size());
    if (fields.choice("item.size", size, sizes)) {
        item.set_size(size == 0 ? std::nullopt : std::optional(static_cast<core::BodySize>(size)));
    }
}

void draw_class(const Fields& fields, Item& item) {
    const bool community = fields.desk.document().is_community();
    if (int family = item.family;
        fields.choice("item.family", family, families(fields.gui, community))) {
        set_family(item, family);
    }
    switch (static_cast<ItemFamily>(item.family)) {
        case ItemFamily::Key:
        case ItemFamily::Locked:
            if (int keys = item.keys(); fields.keys("item.keys", keys)) {
                item.set_keys(keys);
            }
            break;
        case ItemFamily::Food:
            if (community) {
                draw_food(fields, item);
            }
            break;
        case ItemFamily::Armor: draw_armor(fields, item); break;
        case ItemFamily::Weapon:
        case ItemFamily::Ammo:
        case ItemFamily::Shooter:
        case ItemFamily::Thrown: draw_weapon(fields, item); break;
        case ItemFamily::RandomWeapon:
        case ItemFamily::RandomArmor:
        case ItemFamily::RandomGems:
        case ItemFamily::RandomTreasure:
        case ItemFamily::RandomJunk:
            ImGui::TextWrapped("%s", fields.gui.text("item.is_random").c_str());
            fields.make("item.make");
            break;
        default: break;
    }
    if (community) {
        draw_user(fields, item);
    }
}

}  // namespace

void draw_sheet(const Fields& fields, Item& item) {
    if (!ImGui::BeginTabBar("pages")) {
        return;
    }
    if (const Page page(fields.gui, "page.general"); page) {
        draw_general(fields, item);
    }
    if (const Page page(fields.gui, "page.class"); page) {
        draw_class(fields, item);
    }
    draw_parts_page(fields, Kind::Item);
    draw_parts_page(fields, Kind::Trigger);
    ImGui::EndTabBar();
}

}  // namespace ors::creator
