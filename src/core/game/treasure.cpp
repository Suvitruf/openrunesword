#include "core/game/treasure.h"

#include <algorithm>
#include <array>
#include <cstddef>
#include <optional>
#include <string>
#include <string_view>

namespace ors::core {
namespace {

struct WeaponKind {
    const char* name;
    int value;  // from this one, with so many steps
    int value_steps;
    int weight;
    int bulk;
    const char* picture;
    int damage_type;
    int damage;
    int action_points;
};
constexpr int sharp = 1;
constexpr int blunt = 2;
constexpr std::array weapons{
    WeaponKind{"Sword", 10, 5, 5, 5, "sword.bmp", sharp, 8, 10},
    WeaponKind{"Club", 3, 10, 5, 5, "club.bmp", blunt, 2, 9},
    WeaponKind{"Axe", 8, 7, 7, 5, "hatchet.bmp", sharp, 2, 11},
    // The original asked for staff1.bmp, there is no such file.
    WeaponKind{"Staff", 5, 5, 3, 7, "staff.bmp", blunt, 2, 8},
    WeaponKind{"Spear", 5, 10, 6, 10, "spear.bmp", sharp, 12, 12},
    WeaponKind{"Dagger", 1, 5, 2, 2, "knife.bmp", sharp, 7, 7},
    WeaponKind{"Mace", 3, 8, 5, 5, "mace.bmp", blunt, 3, 10},
    WeaponKind{"Hammer", 5, 10, 5, 5, "hammer.bmp", blunt, 7, 10},
    WeaponKind{"Rod", 3, 3, 4, 4, "wand1.bmp", blunt, 11, 7},
};

/// The original wrote the size over the bits of the place where the thing is worn: some of the
/// short weapons needed two hands, the largest size became the smallest one, and the others were
/// lost. Here the place stays as it is, large things are really large, and the rest is still for
/// everybody. Random.bas:2119
void give_size(vb::Random& random, const Ruleset& rules, Item& item, int huge_per_cent) {
    if (rules.things_have_limits) {
        const bool is_huge = random.below(100) < huge_per_cent;
        item.set_size(is_huge ? std::optional(BodySize::Huge) : std::nullopt);
    }
}
constexpr int usually_huge = 10;

/// The author of 2004 did not know how to write it.
std::string platinum(const Ruleset& rules) {
    return rules.worlds_have_money ? "Platinum" : "Platnium";
}

// 2004:Random.bas:2047
void make_unusual(vb::Random& random, const Ruleset& rules, Item& item) {
    constexpr std::array words{"Long",    "Short",  "War",    "Spiked", "Battle", "Iron",   "Steel",
                               "Studded", "Wooden", "Silver", "Holy",   "Unholy", "Ancient"};
    const int word = random.below(static_cast<int>(words.size()));
    item.name = words[static_cast<std::size_t>(word)] + (" " + item.name);
    switch (word) {
        case 0:
            ++item.stored_action_points;
            give_size(random, rules, item, 25);
            break;
        case 1:
            item.damage = item.damage == 11 ? 6 : item.damage - 1;
            give_size(random, rules, item, 0);
            break;
        case 2:
            item.attack_bonus = 1;
            item.value *= 2;
            break;
        case 3: item.damage += item.damage < 6 ? 1 : 0; break;
        case 4:
            item.attack_bonus = 2;
            ++item.damage;
            item.value *= 3;
            ++item.stored_action_points;
            break;
        case 8:
            item.set_damage_type(blunt);
            item.damage = std::max(item.damage - 5, 0);
            --item.stored_action_points;
            item.value /= 2;
            break;
        case 9:
            item.set_damage_type(3);  // cold
            --item.stored_action_points;
            break;
        case 10:
            item.set_damage_type(6);  // good
            item.value *= 2;
            break;
        case 11:
            item.set_damage_type(5);  // evil
            item.value *= 2;
            break;
        case 12:
            item.attack_bonus = random.below(5);
            item.damage += random.below(3);
            item.value *= 10 + random.below(5);
            break;
        default: break;
    }
}

void make_weapon(vb::Random& random, const Ruleset& rules, Item& item) {
    give_size(random, rules, item, usually_huge);
    const WeaponKind& kind = random.one_of(weapons);
    item.family = static_cast<int>(ItemFamily::Weapon);
    item.set_wear_type(Item::OneHand);
    item.name = kind.name;
    item.value = kind.value + random.below(kind.value_steps);
    item.own_weight = kind.weight;
    item.own_bulk = kind.bulk;
    item.picture = kind.picture;
    if (item.name == "Staff" && random.below(2) != 0) {
        item.picture = "staff2.bmp";
    } else if (item.name == "Rod") {
        item.picture = "wand" + std::to_string(random.die(8)) + ".bmp";
    }
    item.set_damage_type(kind.damage_type);
    item.damage = kind.damage;
    item.stored_action_points = kind.action_points;
    if (rules.things_have_limits && item.name == "Sword" && random.below(100) < 72) {
        item.set_size(static_cast<BodySize>(random.die(5)));  // the only right one. Random.bas:2157
    }
    if (random.below(20) > 10) {
        make_unusual(random, rules, item);
    }
}

// 2004:Random.bas:2093
void make_armor(vb::Random& random, const Ruleset& rules, Item& item) {
    struct Kind {
        const char* name;
        int place;
        const char* picture;
        int resistance;
        int defense;
        int action_points;
        int value;
        int weight;
        int bulk;
    };
    constexpr std::array kinds{
        Kind{"Leather Armor", Item::Body, "armor2.bmp", 25, -1, 6, 50, 8, 25},
        Kind{"Chain Mail Armor", Item::Body, "armor1.bmp", 50, -2, 8, 100, 24, 30},
        Kind{"Wooden Shield", Item::Shield, "shield2.bmp", 50, -2, 8, 100, 24, 30},
        Kind{"Iron Shield", Item::Shield, "shield1.bmp", 50, -2, 8, 100, 24, 30},
    };
    give_size(random, rules, item, usually_huge);
    const Kind& kind = random.one_of(kinds);
    item.family = static_cast<int>(ItemFamily::Armor);
    item.name = kind.name;
    item.set_wear_type(kind.place);
    item.picture = kind.picture;
    item.resistance = kind.resistance;
    item.defense = kind.defense;
    item.stored_action_points = kind.action_points;
    item.value = kind.value;
    item.own_weight = kind.weight;
    item.own_bulk = kind.bulk;
}

// 2004:Random.bas:773, 2004:Random.bas:2135
void make_gems(vb::Random& random, const Ruleset& rules, Item& item) {
    constexpr std::array names{
        "Bloodstone", "Tigereye", "Quartz",  "Jasper",     "Moonstone",   "Star Rose",  "Crystal",
        "Onyx",       "Sard",     "Sardony", "Chalcedony", "Yellow",      "Sunstone",   "Jade",
        "Topaz",      "White",    "Garnet",  "Amber",      "Alexandrite", "Aquamarine", "Coral",
        "Peridot",    "Spinel",   "Crystal", "Gold",       "Silver",      "",           "Copper",
        "Blue",       "Red",      "Yellow",  "White",      "Black",       "Purple",     "Green",
        "Crystal",    "Glass"};
    constexpr std::array pictures{"gem1.bmp", "gem2.bmp", "gem3.bmp",
                                  "gem4.bmp", "gem5.bmp", "gems.bmp"};
    item.family = static_cast<int>(ItemFamily::None);
    const std::string_view kind = random.one_of(names);
    item.name = (kind.empty() ? platinum(rules) : std::string(kind)) + " Gem";
    item.picture = random.one_of(pictures);
    int value = 5;
    do {
        value += random.below(20);
    } while (random.below(20) >= 10);
    item.count = random.die(20);
    item.value = value * item.count;
    item.own_weight = 0;
    item.own_bulk = 0;
    item.set(Item::CanCombine, true);
}

// 2004:Random.bas:2167
void make_coins(vb::Random& random, const Ruleset& rules, Item& item) {
    struct Kind {
        std::string name;
        int value;
        int divisor;
        std::string picture;
    };
    const std::array kinds{Kind{"Gold Coin", 1, 1, "gold1.bmp"},
                           Kind{"Silver Coin", 1, 2, "silver1.bmp"},
                           Kind{"Copper Coin", 1, 5, "gold1.bmp"},
                           Kind{platinum(rules) + " Coin", 3, 1, "silver1.bmp"}};
    const Kind kind = rules.worlds_have_money && !rules.money_is_gold
                          ? Kind{rules.currency, 1, 1, rules.currency_picture}
                          : random.one_of(kinds);
    item.family = static_cast<int>(ItemFamily::Money);
    item.name = kind.name;
    item.picture = kind.picture;
    int more = 0;
    do {
        more = random.below(30);
        item.count += more;
    } while (more >= 20);
    item.value = vb::round(static_cast<double>(kind.value * item.count) / kind.divisor);
    item.set(Item::CanCombine, true);
}

// 2004:Random.bas:2199
void make_chest(vb::Random& random, const Ruleset& rules, Item& item) {
    item.family = static_cast<int>(ItemFamily::None);
    item.name = "Wooden Chest";
    item.own_weight = 10;
    item.own_bulk = 25;
    item.value = random.below(25) + 5;
    item.capacity = 25;
    item.picture = "chest1.bmp";
    int bulk = 0;
    while (random.below(100) >= 25) {
        Item content;
        content.family = static_cast<int>(ItemFamily::RandomWeapon) + random.below(5);
        make_random_item(random, rules, content);
        if (content.bulk() + bulk >= item.capacity) {
            break;
        }
        bulk += content.bulk();
        item.items.add()->copy_from(content);
    }
}

// 2004:Random.bas:2219
void make_junk(vb::Random& random, Item& item) {
    struct Kind {
        const char* name;
        int weight;
        int bulk;
        const char* picture;
        bool several = false;
    };
    constexpr std::array kinds{
        Kind{"Rock", 1, 1, "rock.bmp"},
        Kind{"Stone", 2, 3, "stone.bmp"},
        Kind{"Bottle", 1, 2, "flask4.bmp"},
        Kind{"Worthless Gem", 0, 0, "gem1.bmp"},
        Kind{"Metal Tray", 1, 1, "tray.bmp"},
        Kind{"Blank Parchment", 0, 2, "scroll.bmp"},
        Kind{"Book", 1, 1, "book.bmp"},
        Kind{"Worthless Gem", 0, 0, "gem5.bmp", true},
        Kind{"Worthless Gem", 0, 0, "gem4.bmp", true},
        Kind{"Block of Wood", 1, 1, "wood.bmp"},
    };
    const Kind& kind = random.one_of(kinds);
    item.family = static_cast<int>(ItemFamily::None);
    item.name = kind.name;
    item.own_weight = kind.weight;
    item.own_bulk = kind.bulk;
    item.picture = kind.picture;
    if (kind.several) {
        item.set_count(random.below(10));
    }
    if (item.name == "Bottle") {
        item.stored_action_points = 8;
        item.damage = 2;
    }
    item.value = random.die(5);
}

}  // namespace

bool is_random(const Item& item) {
    const auto family = static_cast<ItemFamily>(item.family);
    return family >= ItemFamily::RandomWeapon && family <= ItemFamily::RandomJunk;
}

void make_random_item(vb::Random& random, const Ruleset& rules, Item& item) {
    if (!is_random(item)) {
        return;
    }
    const auto family = static_cast<ItemFamily>(item.family);
    item.copy_from(Item{});
    switch (family) {
        case ItemFamily::RandomWeapon: make_weapon(random, rules, item); break;
        case ItemFamily::RandomArmor: make_armor(random, rules, item); break;
        case ItemFamily::RandomGems: make_gems(random, rules, item); break;
        case ItemFamily::RandomTreasure:
            switch (random.below(3)) {
                case 0: make_gems(random, rules, item); break;
                case 1: make_coins(random, rules, item); break;
                default: make_chest(random, rules, item); break;
            }
            break;
        default: make_junk(random, item); break;
    }
}

}  // namespace ors::core
