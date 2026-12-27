#include "core/model/names.h"

#include <algorithm>
#include <array>
#include <cstddef>

#include "core/text.h"

namespace ors::core {
namespace {

constexpr std::array<std::string_view, 78> events{
    "<None>",
    "Post-TurnCycle",
    "Pre-PickLock",
    "Pre-Unlock",
    "Pre-Open",
    "Post-EnterEncounter",
    "Pre-Search",
    "Post-Search",
    "Pre-Take",
    "Post-Take",
    "Pre-ExitTome",
    "Post-EnterTome",
    "Pre-Split",
    "Post-Split",
    "Pre-DropItem",
    "Post-DropItem",
    "Pre-Examine",
    "Post-Examine",
    "Pre-Combine",
    "On-Combine",
    "Post-Combine",
    "Pre-SearchTraps",
    "Post-SearchTraps",
    "Pre-Equip",
    "Post-Equip",
    "Pre-UnEquip",
    "Post-UnEquip",
    "Pre-TargetOfUseOnCreature",
    "On-UseOnCreature",
    "Post-TargetOfUseOnCreature",
    "Pre-TargetOfUseOnItem",
    "On-UseOnItem",
    "Post-TargetOfUseOnItem",
    "Pre-TargetOfUseInEncounter",
    "On-UseInEncounter",
    "Post-TargetOfUseInEncounter",
    "Pre-Topic",
    "Post-Topic",
    "On-Attack",
    "On-SkillUse",
    "On-Ignore",
    "On-Cast",
    "On-Listen",
    "Pre-TargetOfAttack",
    "Post-TargetOfAttack",
    "Pre-RollAttack",
    "Post-RollAttack",
    "Pre-RollArmorChit",
    "Post-RollArmorChit",
    "Pre-RollDamage",
    "Post-RollDamage",
    "Pre-TargetOfApplyDamage",
    "Post-TargetOfApplyDamage",
    "Pre-Death",
    "Post-Death",
    "Pre-CombatMove",
    "Post-CombatMove",
    "Post-StepEncounter",
    "Post-Combat",
    "Pre-Turn",
    "Post-Turn",
    "Pre-EnterEncounter",
    "Pre-RaiseSkill",
    "Post-RaiseSkill",
    "Pre-SellItem",
    "Post-SellItem",
    "Pre-BuyItem",
    "Post-BuyItem",
    "Pre-Combat",
    "Post-NewCharacter",
    "Post-Attack",
    "Pre-CombatStep",
    "Post-CombatStep",
    "On-SkillTarget",
    "On-CastTarget",
    "Pre-Cast",
    "On-Status",
    "On-RealTime",
};

constexpr std::array<std::string_view, 12> tile_styles{
    "<None>",  "Left Wall", "Corner Wall",      "Floor",           "Left Arch",   "Left Door",
    "Exit Up", "Exit Down", "Floor Decoration", "Wall Decoration", "Corner Arch", "Block"};

// Eleven for each family: people, flying creatures, ships and special ones. The release of 2004 has
// only the first eleven, and its files have no others. Bd.bas:2064
constexpr std::array<std::string_view, 44> body_parts{
    "Wing",     "Tail",          "Body",     "Head",      "Arm",        "Leg",      "Antenna",
    "Tentacle", "Abdomen",       "Back",     "Neck",      "Mandible",   "Tail",     "Body",
    "Head",     "Wing",          "Leg",      "Claws",     "Beak",       "Abdomen",  "Back",
    "Neck",     "Wing",          "Rudder",   "Hull",      "Bridge",     "Deck",     "Turret",
    "Masts",    "Crew quarters", "Steering", "Cargo bay", "Forecastle", "Branches", "Roots",
    "Trunk",    "Bark",          "Foliage",  "Tentacle",  "Claws",      "Sting",    "Antenna",
    "Trump",    "Lianes"};

constexpr std::array<std::string_view, 12> wear_types{
    "Body",  "Helm",     "Glove", "Bracelet", "Backpack",  "Shield",
    "Boots", "Necklace", "Belt",  "Ring",     "OneHanded", "TwoHanded"};

constexpr std::array<std::string_view, 18> terrains{
    "<None>",       "Building",      "Dirt Road",      "Paved Road",  "Desert",
    "Rocky Plains", "Grassy Plains", "Rolling Plains", "Light Woods", "Dark Woods",
    "Foot Hills",   "Low Mountains", "High Mountains", "Swamp",       "River",
    "Shoreline",    "Shallow Water", "Deep Water"};

constexpr std::array<std::string_view, 9> encounter_classes{
    "<None>",       "Safe Area",  "Dangerous Area", "Inn/Pub",      "Merchant",
    "Meeting Area", "Guard Area", "Temple Area",    "Dwelling Area"};

constexpr std::array<std::string_view, 18> item_families{"<None>",          "Key",
                                                         "Money",           "Food",
                                                         "Armor",           "Weapon (Melee)",
                                                         "Weapon (Ammo)",   "Weapon (Ranged)",
                                                         "Weapon (Thrown)", "Random Weapon",
                                                         "Random Armor",    "Random Gems",
                                                         "Random Treasure", "Random Junk",
                                                         "Fragile",         "Locked",
                                                         "Jammed Shut",     "Durable"};

template <std::size_t size>
std::string_view name(const std::array<std::string_view, size>& names, int number,
                      std::string_view unknown = {}) {
    return number >= 0 && static_cast<std::size_t>(number) < size
               ? names[static_cast<std::size_t>(number)]
               : unknown;
}

}  // namespace

std::string_view event_name(int event) { return name(events, event); }
std::string_view tile_style_name(int style) { return name(tile_styles, style); }
std::string_view body_part_name(int type) { return name(body_parts, type, "<Undefined>"); }
std::string_view wear_type_name(int type) { return name(wear_types, type, "<Undefined>"); }
std::string_view terrain_name(int type) { return name(terrains, type); }
std::string_view encounter_class_name(int kind) { return name(encounter_classes, kind); }
std::string_view item_family_name(int family) { return name(item_families, family); }

int find_item_family(std::string_view text) {
    const auto found =
        std::find_if(item_families.begin(), item_families.end(),
                     [&](std::string_view family) { return contains_ignoring_case(family, text); });
    return text.size() < 2 || found == item_families.end()
               ? -1
               : static_cast<int>(found - item_families.begin());
}

}  // namespace ors::core
