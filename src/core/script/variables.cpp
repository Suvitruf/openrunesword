#include "core/script/variables.h"

#include <algorithm>
#include <array>
#include <charconv>
#include <cmath>
#include <cstddef>
#include <format>
#include <initializer_list>
#include <span>
#include <system_error>
#include <utility>

#include "core/game/bodies.h"
#include "core/model/names.h"
#include "core/text.h"
#include "core/vb.h"

namespace ors::core::script {
namespace {

// ------------------------------------------------------------------------------ The names

struct Name {
    int number;
    std::string_view name;
};

// 2004:Bd.bas:1286. Numbers without a name are reserved. The new variables of 2.6.4 are here too,
// tomes of 2004 do not use these numbers.
constexpr Name tome_names[]{
    {0, "PartyCount"},    {1, "Comments"},     {2, "Factoids"},     {4, "MapX"},
    {5, "MapY"},          {6, "MoveToX"},      {7, "MoveToY"},      {8, "Name"},
    {9, "WorldCurrency"}, {10, "TimeDay"},     {11, "TimeMoon"},    {12, "TimeTurn"},
    {13, "TimeYear"},     {14, "RealSeconds"}, {15, "RealMinutes"}, {16, "RealHours"},
    {17, "RealDays"},
};
constexpr Name map_names[]{
    {0, "Comments"},
    {1, "RandEncounterCount"},
    {2, "RandMapHeight"},
    {3, "RandMapStyle"},
    {4, "RandMapWidth"},
    {5, "RandDifficulty"},
    {6, "RandExperiencePoints"},
    {7, "Height"},
    {8, "Left"},
    {9, "Name"},
    {10, "RandGenerateUponEntry"},
    {11, "RuneBlood"},
    {12, "RuneBile"},
    {13, "RuneOil"},
    {14, "RuneNectar"},
    {15, "RuneFire"},
    {16, "RuneEarth"},
    {17, "RuneWater"},
    {18, "RuneAir"},
    {19, "RuneTime"},
    {20, "RuneMoon"},
    {21, "RuneSun"},
    {22, "RuneSpace"},
    {23, "RuneInsect"},
    {24, "RuneMan"},
    {25, "RuneAnimal"},
    {26, "RuneFish"},
    {27, "RuneTwilight"},
    {28, "RuneAbyss"},
    {29, "RuneEternium"},
    {30, "RuneDreams"},
    {31, "Top"},
    {32, "Width"},
    {33, "IsOutsideMap"},
    {34, "MapStyle"},
    {35, "CanCamp"},
};
constexpr Name tile_names[]{
    {0, "CanSeeDown"},    {1, "CanSeeLeft"},    {2, "CanSeeRight"},   {3, "CanSeeUp"},
    {4, "ChanceToOpen"},  {6, "IsBlockedDown"}, {7, "IsBlockedLeft"}, {8, "IsBlockedRight"},
    {9, "IsBlockedUp"},   {10, "Key"},          {16, "Name"},         {17, "Style"},
    {18, "DoorTileName"}, {19, "MovementCost"}, {20, "TerrainType"},
};
constexpr Name encounter_names[]{
    {0, "CanFight"},
    {1, "CanFlee"},
    {2, "CanTalk"},
    {3, "ChanceToFlee"},
    {4, "Classification"},
    {5, "FirstEntry"},
    {6, "HaveEntered"},
    {7, "CanCamp"},
    {8, "IsDark"},
    {9, "Name"},
    {10, "RandThemeName"},
    {11, "RandAddCreatures"},
    {12, "RandAddItems"},
    {13, "RandAddTriggers"},
    {14, "RandDescription"},
    {15, "RandGenerateUponEntry"},
    {16, "SecondEntry"},
    {17, "ShowHint"},
    {18, "CreatureCount"},
    {19, "ItemCount"},
    {is_active_variable, "IsActive"},
};
constexpr Name creature_names[]{
    {0, "BodyPart1"},
    {1, "BodyPart2"},
    {2, "BodyPart3"},
    {3, "BodyPart4"},
    {4, "BodyPart5"},
    {5, "BodyPart6"},
    {6, "BodyPart7"},
    {7, "BodyPart8"},
    {8, "Protection1%"},
    {9, "Protection2%"},
    {10, "Protection3%"},
    {11, "Protection4%"},
    {12, "Protection5%"},
    {13, "Protection6%"},
    {14, "Protection7%"},
    {15, "Protection8%"},
    {16, "Col"},
    {17, "Comments"},
    {18, "ActionPoints"},
    {19, "ExperiencePoints"},
    {20, "ExperienceLevel"},
    {21, "Home"},
    {22, "Greed"},
    {23, "Health"},
    {24, "HealthMax"},
    {25, "Lunacy"},
    {26, "Lust"},
    {28, "IsAgressive"},
    {29, "IsComputerControlled"},
    {30, "IsFriendly"},
    {31, "IsGuarding"},
    {32, "ProtectSharp%"},
    {33, "ProtectBlunt%"},
    {34, "ProtectCold%"},
    {35, "ProtectFire%"},
    {36, "ProtectEvil%"},
    {37, "ProtectHoly%"},
    {38, "ProtectMagic%"},
    {39, "ProtectMind%"},
    {40, "AgeYear"},
    {41, "AgeMoon"},
    {42, "AgeCycle"},
    {43, "AgeTurn"},
    {46, "IsTypeAnimal"},
    {47, "IsTypeBird"},
    {48, "IsTypeBlob"},
    {49, "IsTypeAquatic"},
    {50, "IsTypeHuge"},
    {51, "IsTypeSentient"},
    {52, "IsTypeInsect"},
    {53, "IsTypeLarge"},
    {54, "IsTypeMagical"},
    {55, "IsTypeMedium"},
    {56, "IsTypeReptile"},
    {57, "IsTypeSmall"},
    {58, "IsTypeTiny"},
    {59, "IsTypeVeggie"},
    {60, "IsTypeUndead"},
    {75, "Eternium"},
    {76, "MapX"},
    {77, "MapY"},
    {78, "Name"},
    {79, "Strength"},
    {80, "Pride"},
    {81, "Race"},
    {82, "Revelry"},
    {83, "Row"},
    {84, "RuneQue1"},
    {85, "RuneQue2"},
    {86, "RuneQue3"},
    {87, "RuneQue4"},
    {88, "RuneQue5"},
    {89, "RuneQue6"},
    {90, "ScarletLetter"},
    {91, "Agility"},
    {92, "SkillPoints"},
    {93, "Status"},
    {95, "Defense"},
    {96, "Intelligence"},
    {97, "Wrath"},
    {98, "IsMale"},
    {99, "IsUnconscious"},
    {100, "IsFrozen"},
    {101, "RangeToTarget"},
    {103, "ProtectSharpBonus%"},
    {104, "ProtectBluntBonus%"},
    {105, "ProtectColdBonus%"},
    {106, "ProtectFireBonus%"},
    {107, "ProtectEvilBonus%"},
    {108, "ProtectHolyBonus%"},
    {109, "ProtectMagicBonus%"},
    {110, "ProtectMindBonus%"},
    {111, "ProtectBonus%"},
    {133, "EterniumMax"},
    {134, "WeightMax"},
    {135, "Weight"},
    {136, "Bulk"},
    {137, "StrengthBonus"},
    {138, "AgilityBonus"},
    {139, "IntelligenceBonus"},
    {140, "AttackBonus"},
    {141, "DamageBonus"},
    {142, "DefenseBonus"},
    {143, "ArmorBonus"},
    {144, "IsSpellCaster"},
    {145, "Money"},
    {146, "ActionPointsMax"},
    {147, "IsAfraid"},
    {148, "IsInanimate"},
    {150, "CombatRank"},
    {151, "PronounHeShe"},
    {152, "PronounHimHer"},
    {153, "PronounHisHer"},
    {154, "MovementCost"},
    {155, "MovementCostBonus"},
    {156, "Index"},
    {157, "PictureFile"},
    {158, "FaceLeft"},
    {159, "FaceTop"},
    {160, "Initiative"},
    {161, "Facing"},
};
constexpr Name item_names[]{
    {0, "Protection%"},
    {1, "Bulk"},
    {2, "CanCombine"},
    {3, "ArmorType"},
    {4, "IsTiny"},
    {5, "IsSmall"},
    {6, "IsNormalSize"},
    {7, "IsLarge"},
    {8, "IsHuge"},
    {9, "FitsAllSizes"},
    {10, "Level"},
    {16, "Capacity"},
    {18, "Comments"},
    {19, "Count"},
    {20, "DamageDice"},
    {21, "DamageBonus"},
    {22, "IsWeaponMelee"},
    {23, "IsWeaponRanged"},
    {24, "IsEquipped"},
    {25, "IsWeaponThrown"},
    {26, "Key"},
    {27, "ProtectionBonusType"},
    {28, "ProtectionBonus%"},
    {29, "IsWeaponAmmo"},
    {31, "IsRangeLong"},
    {32, "IsRangeMedium"},
    {33, "IsRangeShort"},
    {36, "IsSoftBulk"},
    {37, "IsDamageTypeSharp"},
    {38, "IsDamageTypeBlunt"},
    {39, "IsDamageTypeCold"},
    {40, "IsDamageTypeFire"},
    {41, "IsDamageTypeHoly"},
    {42, "IsDamageTypeEvil"},
    {43, "IsDamageTypeMagic"},
    {44, "IsDamageTypeMind"},
    {50, "MapX"},
    {51, "MapY"},
    {52, "Name"},
    {53, "DefenseBonus"},
    {55, "AttackBonus"},
    {56, "UseAsDescription"},
    {57, "Value"},
    {58, "Weight"},
    {59, "RequiresTwoHands"},
    {60, "IsInHand"},
    {61, "AmmoType"},
    {64, "Family"},
    {65, "ActionPoints"},
};
constexpr Name trigger_names[]{
    {0, "ByteA"},        {1, "ByteB"},        {2, "ByteC"},     {3, "Comments"},    {5, "IsTimed"},
    {6, "IsCurse"},      {7, "IsEvil"},       {8, "IsFear"},    {9, "IsFish"},      {10, "IsGreed"},
    {11, "IsLunacy"},    {12, "IsLust"},      {13, "IsPoison"}, {14, "IsPride"},    {15, "IsMagic"},
    {16, "IsSkill"},     {17, "IsRevelry"},   {18, "IsTrap"},   {19, "IsWrath"},    {20, "Name"},
    {21, "SkillPoints"}, {22, "TriggerType"}, {23, "Turns"},    {24, "SkillLevel"},
};
constexpr Name local_names[]{
    {0, "Abort"},    {1, "ByteA"},    {2, "ByteB"},    {3, "ByteC"},    {4, "Fail"},
    {5, "IntegerA"}, {6, "IntegerB"}, {7, "IntegerC"}, {8, "StopExit"}, {9, "TextA"},
    {10, "TextB"},   {11, "TextC"},   {12, "Random"},  {13, "FoundIt"},
};
constexpr Name global_names[]{
    {0, "False"},
    {1, "True"},
    {2, "InCombat"},
    {3, "DieRollType"},
    {4, "DieRollCount"},
    {5, "ArmorRoll"},
    {6, "AttackRoll"},
    {7, "DamageRoll"},
    {8, "Offer"},
    {9, "RuneBlood"},
    {10, "RuneBile"},
    {11, "RuneOil"},
    {12, "RuneNectar"},
    {13, "RuneFire"},
    {14, "RuneEarth"},
    {15, "RuneWater"},
    {16, "RuneAir"},
    {17, "RuneTime"},
    {18, "RuneMoon"},
    {19, "RuneSuns"},
    {20, "RuneSpace"},
    {21, "RuneInsect"},
    {22, "RuneMan"},
    {23, "RuneFish"},
    {24, "RuneAnimal"},
    {25, "RuneTwilight"},
    {26, "RuneAbyss"},
    {27, "RuneDreams"},
    {28, "RuneEternium"},
    {29, "SkillLevel"},
    {30, "IsAttackAir"},
    {31, "IsAttackBlunt"},
    {32, "IsAttackEarth"},
    {33, "IsAttackFire"},
    {34, "IsAttackHoly"},
    {35, "IsAttackDisease"},
    {36, "IsAttackMagic"},
    {37, "IsAttackSharp"},
    {38, "IsAttackEvil"},
    {39, "IsAttackCold"},
    {40, "IsAttackIllusion"},
    {41, "IsAttackWater"},
    {42, "IsAttackFear"},
    {58, "IntegerA"},
    {59, "IntegerB"},
    {60, "IntegerC"},
    {61, "TextA"},
    {62, "TextB"},
    {63, "TextC"},
    {64, "TimeDayName"},
    {65, "TimeMoonName"},
    {66, "TimeYearName"},
    {67, "TimeTurnName"},
    {68, "PickLockChance"},
    {70, "RemoveTrapChance"},
    {71, "HitLocation"},
    {72, "SpellFizzleChance"},
    {73, "Ticks"},
};

struct ContextNames {
    int context;  // the first number
    std::string_view name;
    std::span<const Name> variables;
};

constexpr ContextNames single_contexts[]{
    {TomeContext, "Tome", tome_names},
    {MapContext, "Map", map_names},
    {LocalContext, "Local", local_names},
    {GlobalContext, "Global", global_names},
};
constexpr ContextNames object_contexts[]{
    {TileContext, "Tile", tile_names},
    {EncounterContext, "Encounter", encounter_names},
    {CreatureContext, "Creature", creature_names},
    {ItemContext, "Item", item_names},
    {TriggerContext, "Trigger", trigger_names},
};
constexpr std::string_view slots[]{"Now", "A", "B", "C", "Target"};

/// Only one byte for the number of a variable.
constexpr int most_variables = 256;

struct FoundContext {
    std::string name;
    std::span<const Name> variables;
};

FoundContext describe_context(int context) {
    for (const ContextNames& names : single_contexts) {
        if (names.context == context) {
            return {std::string(names.name), names.variables};
        }
    }
    for (const ContextNames& names : object_contexts) {
        if (context >= names.context && context < names.context + 5) {
            const auto slot = static_cast<std::size_t>(context - names.context);
            return {std::string(names.name).append(slots[slot]), names.variables};
        }
    }
    switch (context) {
        case PositiveContext: return {"Pos", {}};
        case NegativeContext: return {"Neg", {}};
        case DiceContext: return {"Dice", {}};
        case RandomContext: return {"Random", {}};
        default: return {};
    }
}

/// "5", "2d6+1": names of variables that are numbers themselves.
std::string number_name(int context, int number) {
    switch (context) {
        case PositiveContext:
        case NegativeContext: return std::to_string(number);
        case RandomContext: return std::to_string(number + 1);
        case DiceContext: {
            const Dice dice = Dice::from_code(number);
            return dice.bonus > 0 ? std::format("{}d{}+{}", dice.count, dice.sides, dice.bonus)
                                  : std::format("{}d{}", dice.count, dice.sides);
        }
        default: return {};
    }
}

// ----------------------------------------------------------------------------- Reading

int flag(bool on) { return on ? 1 : 0; }

/// Properties of the original that a script sees without Abs are -1 when they are true.
int vb_flag(bool on) { return on ? -1 : 0; }

std::string joined(const Map& map, const Cell& cell, std::string_view (*name)(const Tile&)) {
    std::string text;
    for (const int layer : {cell.bottom, cell.middle, cell.top}) {
        if (const auto tile = map.tiles.find(layer)) {
            text.append("|").append(name(*tile));
        }
    }
    return text;
}

/// The door of a cell is the first tile with another tile behind it.
std::shared_ptr<Tile> door_of(const Map& map, const Cell& cell) {
    for (const int layer : {cell.top, cell.middle, cell.bottom}) {
        const auto tile = map.tiles.find(layer);
        if (tile && tile->swap_tile > 0) {
            return tile;
        }
    }
    return nullptr;
}

Value get_tome(const Game& game, int number) {
    const Tome& tome = game.tome;
    switch (number) {
        case 0: return static_cast<int>(tome.creatures.size());
        case 1: return tome.comments;
        case 2: {
            std::string text;
            for (const auto& factoid : tome.factoids) {
                text.append("|").append(factoid->text);
            }
            return text;
        }
        case 4: return tome.map_x;
        case 5: return tome.map_y;
        case 6: return game.walk.goal.x;
        case 7: return game.walk.goal.y;
        case 8: return tome.name;
        case 9: return game.rules.currency;
        case 10: return tome.cycle;
        case 11: return tome.moon;
        case 12: return tome.turn;
        case 13: return tome.year;
        case 14: return game.real_time.seconds;
        case 15: return game.real_time.minutes;
        case 16: return game.real_time.hours;
        case 17: return game.real_time.days;
        default: return {};
    }
}

Value get_map(const Map& map, int number) {
    constexpr int first_rune = 11;
    constexpr int last_rune = 30;
    if (number >= first_rune && number <= last_rune) {
        return map.runes[static_cast<std::size_t>(number - first_rune)];
    }
    switch (number) {
        case 0: return map.comments;
        case 1: return map.default_encounters;
        case 2: return map.default_height;
        case 3: return map.default_style;
        case 4: return map.default_width;
        case 6: return map.experience;
        case 7: return map.last_y();
        case 8: return map.left;
        case 9: return map.name;
        case 10: return vb_flag(has_bit(map.generate, Map::UponEntry));
        case 31: return map.top;
        case 32: return map.last_x();
        case 33: return flag(map.is_outside());
        case 35: return flag(has_bit(map.generate, Map::CanRest));
        case 34:
            switch (map.kind()) {
                case Map::Kind::Town: return "Town";
                case Map::Kind::Wilderness: return "Wilderness";
                case Map::Kind::Building: return "Building";
                case Map::Kind::Dungeon: return "Dungeon";
            }
            return {};
        default: return {};
    }
}

Value get_tile(const Map& map, Point point, int number) {
    if (!map.contains(point.x, point.y)) {
        return {};
    }
    const Cell& cell = map.at(point.x, point.y);
    switch (number) {
        // The names say the opposite: "can see" is 1 if something hides the view.
        case 0:
        case 1:
        case 2:
        case 3: return flag(map.blocks_view(point.x, point.y, 3 - number));
        case 4: {
            const auto door = door_of(map, cell);
            return door ? door->chance : 0;
        }
        case 6:
        case 7:
        case 8:
        case 9: return flag(map.blocks_way(point.x, point.y, 9 - number));
        case 10: {
            const auto door = door_of(map, cell);
            return door ? door->keys() : 0;
        }
        case 16:
            return joined(map, cell,
                          [](const Tile& tile) -> std::string_view { return tile.name; });
        case 17:
            return joined(map, cell, [](const Tile& tile) { return tile_style_name(tile.style); });
        case 18: {
            const auto door = door_of(map, cell);
            const auto behind = door ? map.tiles.find(door->swap_tile) : nullptr;
            return behind ? behind->name : "<None>";
        }
        case 19: return map.movement_cost(point.x, point.y);
        case 20:
            return joined(map, cell,
                          [](const Tile& tile) { return terrain_name(tile.terrain_type); });
        default: return {};
    }
}

Value get_encounter(const Game& game, const Encounter& encounter, int number) {
    const auto regenerates = [&](int bit) { return flag(has_bit(encounter.regen_flags, bit)); };
    switch (number) {
        case 0: return flag(encounter.is(Encounter::CanFight));
        case 1: return flag(encounter.is(Encounter::CanFlee));
        case 2: return flag(encounter.is(Encounter::CanTalk));
        case 3: return encounter.chance_to_flee;
        case 4: return std::string(encounter_class_name(encounter.classification));
        case 5: return encounter.first_entry;  // stopped the original
        case 6: return flag(encounter.is(Encounter::HaveEntered));
        case 7: return flag(encounter.is(Encounter::CanRest));
        case 8: return flag(encounter.is(Encounter::Dark));
        case 9: return encounter.name;
        case 10: {
            const auto theme = game.map->themes.find(encounter.parent_theme);
            return theme ? theme->name : "<None>";
        }
        case 11: return regenerates(Encounter::RegenCreatures);
        case 12: return regenerates(Encounter::RegenItems);
        case 13: return regenerates(Encounter::RegenTriggers);
        case 14: return regenerates(Encounter::RegenDescription);
        case 15: return flag(encounter.is(Encounter::GenerateUponEntry));
        case 16:
            return game.rules.second_entry_is_text
                       ? Value(encounter.second_entry)
                       : Value(flag(encounter.is(Encounter::HaveEntered)));
        case 17: return flag(encounter.is(Encounter::UseHint));
        case 18: return static_cast<int>(encounter.creatures.size());
        case 19: return static_cast<int>(encounter.items.size());
        default: return {};  // is_active_variable too: it can only be written
    }
}

std::string status_text(const Creature& creature) {
    if (!creature.is_alive()) {
        return "Dead";
    }
    if (creature.is(Creature::Unconscious)) {
        return "Unconscious";
    }
    if (creature.is(Creature::Frozen)) {
        return "Frozen";
    }
    return creature.action_points() < 1 ? "Exhausted" : "Ok";
}

/// Which bit of family or size the variables 46-60 mean. 2004:Events.bas:1485
struct TypeBit {
    int number;
    bool is_size;
    int bit;
};
constexpr TypeBit type_bits[]{
    {46, false, 4}, {47, false, 6}, {48, false, 3}, {49, false, 8}, {50, true, 4},
    {51, false, 0}, {52, false, 2}, {53, true, 3},  {54, false, 9}, {55, true, 2},
    {56, false, 1}, {57, true, 1},  {58, true, 0},  {59, false, 5}, {60, false, 7},
};

const TypeBit* find_type_bit(int number) {
    const auto* found = std::find_if(std::begin(type_bits), std::end(type_bits),
                                     [&](const TypeBit& type) { return type.number == number; });
    return found == std::end(type_bits) ? nullptr : found;
}

/// How long the creature has been on adventures, in years, moons, days and turns.
int age_of(const Creature& creature, int unit) {
    constexpr int turns_in_day = 200;
    constexpr int days_in_moon = 50;
    constexpr int moons_in_year = 10;
    const int days = creature.infos.age / turns_in_day;
    switch (unit) {
        case 0: return days / days_in_moon / moons_in_year;
        case 1: return days / days_in_moon % moons_in_year;
        case 2: return days % days_in_moon;
        default: return creature.infos.age % turns_in_day;
    }
}

Value get_creature(const Creature& creature, const Creature& target, const Ruleset& rules,
                   int number) {
    if (number >= 0 && number <= 7) {
        return creature.body[static_cast<std::size_t>(number)].type;
    }
    if (number >= 8 && number <= 15) {
        return creature.body_resistance_with_armor(number - 8);
    }
    if (number >= 32 && number <= 39) {
        return creature.damage_resistance(number - 31);
    }
    if (number >= 40 && number <= 43) {
        return age_of(creature, number - 40);
    }
    if (const TypeBit* type = find_type_bit(number)) {
        return flag(type->is_size ? creature.is_size(type->bit) : creature.is_family(type->bit));
    }
    if (number >= 84 && number <= 89) {
        return creature.runes[static_cast<std::size_t>(number - 84)];
    }
    if (number >= 103 && number <= 110) {
        return creature.resistance_bonus[static_cast<std::size_t>(number - 102)];
    }
    const bool male = creature.is(Creature::Male);
    switch (number) {
        case 16: return creature.column;
        case 17: return creature.comments;
        case 18: return creature.action_points();
        case 19: return creature.experience;
        case 20: return creature.level;
        case 21: return creature.home;
        case 22: return creature.greed;
        case 23: return creature.hp;
        case 24: return creature.hp_max;
        case 25: return creature.lunacy;
        case 26: return creature.lust;
        case 28: return flag(creature.is(Creature::Aggressive));
        case 29: return flag(creature.is(Creature::DmControlled));
        case 30: return flag(creature.is(Creature::Friendly));
        case 31: return flag(creature.is(Creature::Guard));
        case 75: return creature.eternium;
        case 76: return creature.map_x;
        case 77: return creature.map_y;
        case 78: return creature.name;
        case 79: return creature.strength_now();
        case 80: return creature.pride;
        case 81: return creature.race;
        case 82: return creature.revelry;
        case 83: return creature.row;
        case 90: return vb_flag(creature.is(Creature::ScarletLetter));
        case 91: return creature.agility_now();
        case 92: return creature.skill_points;
        case 93: return status_text(creature);
        case 95: return creature.defense();
        case 96: return creature.will_now();
        case 97: return creature.wrath;
        case 98: return vb_flag(male);
        case 99: return vb_flag(creature.is(Creature::Unconscious));
        case 100: return vb_flag(creature.is(Creature::Frozen));
        case 101:
            return vb::floor(
                std::hypot(creature.column - target.column, creature.row - target.row));
        case 102: return creature.action_points_max();
        case 111: return creature.resistance_bonus[0];
        case 133: return creature.eternium_max(rules);
        case 134: return creature.weight_max();
        case 135: return creature.weight();
        case 136: return creature.bulk();
        case 137: return creature.strength_bonus;
        case 138: return creature.agility_bonus;
        case 139: return creature.will_bonus;
        case 140: return creature.attack_bonus();
        case 141: return creature.damage_bonus;
        case 142: return creature.defense_bonus();
        case 144: return flag(creature.is_spell_caster());
        case 145: return creature.money();
        case 146: return creature.action_points_max();
        case 147: return flag(creature.is(Creature::Afraid));
        case 148: return flag(creature.is(Creature::Inanimate));
        case 150: return creature.combat_rank();
        case 151: return male ? "he" : "she";
        case 152: return male ? "him" : "her";
        case 153: return male ? "his" : "her";
        case 154: return creature.movement_cost(rules);
        case 155: return creature.movement_cost_bonus;
        case 156: return creature.index;
        case 157: return creature.picture();
        case 158: return creature.face_left;
        case 159: return creature.face_top;
        case 160: return creature.initiative;
        case 161: return creature.facing;
        default: return {};  // 143, ArmorBonus, stopped the original
    }
}

/// Types of damage of the variables 37-44. Evil and Holy change places.
constexpr std::array<int, 8> damage_types{1, 2, 3, 4, 6, 5, 7, 8};

Value get_item(const Item& item, int number) {
    if (number >= 37 && number <= 44) {
        return flag(item.damage_type() == damage_types[static_cast<std::size_t>(number - 37)]);
    }
    if (number >= 4 && number <= 8) {
        return flag(static_cast<int>(item.size()) == number - 3);
    }
    switch (number) {
        case 0: return item.resistance;
        case 1: return item.bulk();
        case 2: return flag(item.is(Item::CanCombine));
        case 3: return std::string(wear_type_name(item.wear_type()));
        case 9: return flag(item.fits_everybody());
        case 10: return item.min_level();
        case 16: return item.capacity;
        case 18: return item.comments;
        case 19: return item.count;
        case 20: return item.damage;
        case 21: return item.damage_bonus;
        case 22: return flag(item.is_family(ItemFamily::Weapon));
        case 23: return flag(item.is_shooter());
        case 24: return flag(item.is_ready());
        case 25: return flag(item.is_family(ItemFamily::Thrown));
        case 26: return item.keys();
        case 27: return item.resistance_type();
        case 28: return item.resistance_bonus();
        case 29: return flag(item.is_ammo());
        case 31: return flag(item.range_type() == 2);
        case 32: return flag(item.range_type() == 1);
        case 33: return flag(item.range_type() == 0);
        case 36: return flag(item.is(Item::SoftCapacity));
        case 50: return item.map_x;
        case 51: return item.map_y;
        case 52: return item.name;
        case 53: return item.defense;
        case 55: return item.attack_bonus;
        case 56: return flag(item.is(Item::UseDescription));
        case 57: return item.value;
        case 58: return item.weight();
        case 59: return flag(item.wear_type() == Item::TwoHands);
        case 60: return flag(item.in_hand());
        case 61: return item.shoot_type();
        case 64: return std::string(item_family_name(item.family));
        case 65: return item.action_points();
        default: return {};
    }
}

struct StyleBit {
    int number;
    Trigger::Style bit;
};
constexpr StyleBit style_bits[]{
    {5, Trigger::Timed},    {6, Trigger::Curse},  {7, Trigger::Evil},    {8, Trigger::Fear},
    {9, Trigger::Fish},     {10, Trigger::Greed}, {11, Trigger::Lunacy}, {12, Trigger::Lust},
    {13, Trigger::Poison},  {14, Trigger::Pride}, {15, Trigger::Magic},  {16, Trigger::Skill},
    {17, Trigger::Revelry}, {18, Trigger::Trap},  {19, Trigger::Wrath},
};

const StyleBit* find_style_bit(int number) {
    const auto* found = std::find_if(std::begin(style_bits), std::end(style_bits),
                                     [&](const StyleBit& style) { return style.number == number; });
    return found == std::end(style_bits) ? nullptr : found;
}

Value get_trigger(const Trigger& trigger, int number) {
    if (const StyleBit* style = find_style_bit(number)) {
        return flag(trigger.is(style->bit));
    }
    switch (number) {
        case 0: return trigger.var_a;
        case 1: return trigger.var_b;
        case 2: return trigger.var_c;
        case 3: return trigger.comments;
        case 20: return trigger.name;
        case 21: return trigger.skill_points;
        case 22: return std::string(event_name(trigger.type));
        case 23: return trigger.turns;
        case 24:
            return trigger.skill_points > 0 && trigger.turns > 0
                       ? trigger.skill_points / trigger.turns
                       : 0;
        default: return {};
    }
}

Value get_local(const Frame& frame, int number) {
    switch (number) {
        case 0: return frame.abort;
        case 1:
        case 2:
        case 3: return frame.bytes[static_cast<std::size_t>(number - 1)];
        case 4: return frame.fail;
        case 5:
        case 6:
        case 7: return frame.integers[static_cast<std::size_t>(number - 5)];
        case 8: return frame.stop;
        case 9:
        case 10:
        case 11: return frame.texts[static_cast<std::size_t>(number - 9)];
        case 12: return frame.random;
        case 13: return frame.found;
        default: return {};
    }
}

/// Bits of damage_style for the variables 30-42. The rules store a number from 1 to 8 there, so
/// most of these variables make no sense, in the original too. 2004:Events.bas:1833
constexpr std::array<int, 13> attack_bits{0x200, 0x800, 0x100, 0x80, 0x8,  0x2, 0x20,
                                          0x400, 0x4,   0x1,   0x20, 0x80, 0x10};

Value get_global(const Game& game, int number) {
    const Globals& globals = game.globals;
    if (number >= 9 && number <= 28) {
        return game.map->runes[static_cast<std::size_t>(number - 9)];
    }
    if (number >= 30 && number <= 42) {
        return flag(
            has_bit(globals.damage_style, attack_bits[static_cast<std::size_t>(number - 30)]));
    }
    switch (number) {
        case 0: return 0;
        case 1: return 1;
        case 2: return flag(game.in_combat());
        case 3: return globals.die_sides;
        case 4: return globals.die_count;
        case 5: return globals.armor_roll;
        case 6: return globals.attack_roll;
        case 7: return globals.damage_roll;
        case 8: return globals.offer;
        case 29: return globals.skill_level;
        case 58:
        case 59:
        case 60: return globals.integers[static_cast<std::size_t>(number - 58)];
        case 61:
        case 62:
        case 63: return globals.texts[static_cast<std::size_t>(number - 61)];
        case 64:
        case 65:
        case 66:
        case 67: return globals.time_names[static_cast<std::size_t>(number - 64)];
        case 68: return globals.pick_lock_chance;
        case 70: return globals.remove_trap_chance;
        case 71: return globals.hit_location;
        case 72: return globals.spell_fizzle_chance;
        case 73: return globals.ticks;
        default: return {};
    }
}

int throw_dice(vb::Random& random, int code) {
    const Dice dice = Dice::from_code(code);
    int sum = dice.bonus;
    for (int i = 0; i < dice.count; ++i) {
        sum += random.die(dice.sides);
    }
    return sum;
}

// ----------------------------------------------------------------------------- Writing

/// The three forms of a value, 2004:Events.bas:1916.
struct Written {
    int byte = 0;
    int integer = 0;
    bool on = false;
    std::string text;

    explicit Written(const Value& value) {
        const double number = value.number().value_or(0);
        byte = vb::round(std::clamp(number, 0.0, 255.0));
        integer = vb::round(std::clamp(number, -32000.0, 32000.0));
        on = integer != 0;
        text = trim(value.text());
    }
};

void put_tome(Game& game, int number, const Written& value) {
    Tome& tome = game.tome;
    switch (number) {
        case 1: tome.comments = value.text; break;
        case 2: tome.factoids.add()->text = value.text; break;
        case 6: game.walk.goal.x = value.byte; break;
        case 7: game.walk.goal.y = value.byte; break;
        case 8: tome.name = value.text; break;
        case 10: tome.cycle = value.byte; break;
        case 11: tome.moon = value.byte; break;
        case 12: tome.turn = value.byte; break;
        case 13: tome.year = value.integer; break;
        default: break;
    }
}

void put_map(Map& map, int number, const Written& value) {
    constexpr int first_rune = 11;
    constexpr int last_rune = 30;
    if (number >= first_rune && number <= last_rune) {
        map.runes[static_cast<std::size_t>(number - first_rune)] = value.integer;
        return;
    }
    switch (number) {
        case 0: map.comments = value.text; break;
        case 1: map.default_encounters = value.integer; break;
        case 2: map.default_height = value.integer; break;
        case 3: map.default_style = value.byte; break;
        case 4: map.default_width = value.integer; break;
        case 6: map.experience = value.integer; break;
        case 9: map.name = value.text; break;
        case 10: map.generate = with_bit(map.generate, Map::UponEntry, value.on); break;
        case 35: map.generate = with_bit(map.generate, Map::CanRest, value.on); break;
        default: break;
    }
}

void put_tile(const Map& map, Point point, int number, const Written& value) {
    if (!map.contains(point.x, point.y)) {
        return;
    }
    const auto door = door_of(map, map.at(point.x, point.y));
    if (!door) {
        return;
    }
    if (number == 4) {
        door->chance = value.byte;
    } else if (number == 10) {
        door->key = value.byte;
    }
}

void put_encounter(const Game& game, Encounter& encounter, int number, const Written& value) {
    const bool texts = game.rules.second_entry_is_text;
    const auto regenerate = [&](int bit) {
        encounter.regen_flags = with_bit(encounter.regen_flags, bit, value.on);
    };
    switch (number) {
        case 0: encounter.set(Encounter::CanFight, value.on); break;
        case 1: encounter.set(Encounter::CanFlee, value.on); break;
        case 2: encounter.set(Encounter::CanTalk, value.on); break;
        case 3: encounter.chance_to_flee = value.integer; break;
        // The original of 2004 stores "True" or "False" as the text.
        case 5: encounter.first_entry = texts ? value.text : value.on ? "True" : "False"; break;
        case 6: encounter.set(Encounter::HaveEntered, value.on); break;
        case 7: encounter.set(Encounter::CanRest, value.on); break;
        case 8: encounter.set(Encounter::Dark, value.on); break;
        case 9: encounter.name = value.text; break;
        case 10:
            for (const auto& theme : game.map->themes) {
                if (contains_ignoring_case(theme->name, value.text)) {
                    encounter.parent_theme = theme->index;
                }
            }
            break;
        case 11: regenerate(Encounter::RegenCreatures); break;
        case 12: regenerate(Encounter::RegenItems); break;
        case 13: regenerate(Encounter::RegenTriggers); break;
        case 14: regenerate(Encounter::RegenDescription); break;
        case 15: encounter.set(Encounter::GenerateUponEntry, value.on); break;
        case 16:
            if (texts) {
                encounter.second_entry = value.text;
            } else {
                encounter.set(Encounter::HaveEntered, value.on);
            }
            break;
        case 17: encounter.set(Encounter::UseHint, value.on); break;
        case is_active_variable: encounter.set_active(value.on); break;
        default: break;
    }
}

void put_creature(const Game& game, Creature& creature, int number, const Written& value) {
    if (const TypeBit* type = find_type_bit(number)) {
        int& bits = type->is_size ? creature.size : creature.family;
        bits = with_bit(bits, 1 << type->bit, value.on);
        return;
    }
    if (number >= 84 && number <= 89) {
        creature.runes[static_cast<std::size_t>(number - 84)] = value.byte;
        return;
    }
    if (number >= 103 && number <= 110) {
        creature.resistance_bonus[static_cast<std::size_t>(number - 102)] = value.integer;
        return;
    }
    switch (number) {
        case 16: creature.column = std::min(value.byte, Encounter::combat_columns - 1); break;
        case 17: creature.comments = value.text; break;
        case 18: creature.set_action_points(value.integer); break;
        case 21: creature.set_home(value.text); break;
        case 22: creature.greed = value.byte; break;
        case 23: {
            const bool was_alive = creature.is_alive();
            creature.set_hp(value.integer);
            if (was_alive && !creature.is_alive() && game.rules.dead_become_bodies) {
                remember_death(game, creature);
            }
            break;
        }
        case 24: creature.hp_max = value.integer; break;
        case 25: creature.lunacy = value.byte; break;
        case 26: creature.lust = value.byte; break;
        case 28: creature.set(Creature::Aggressive, value.on); break;
        case 29: creature.set(Creature::DmControlled, value.on); break;
        case 30: creature.set(Creature::Friendly, value.on); break;
        case 31: creature.set(Creature::Guard, value.on); break;
        case 75: creature.set_eternium(value.byte, game.rules); break;
        case 78: creature.name = value.text; break;
        case 79: creature.strength = value.byte; break;
        case 80: creature.pride = value.byte; break;
        case 81: creature.race = value.text; break;
        case 82: creature.revelry = value.byte; break;
        case 83: creature.row = std::min(value.byte, Encounter::combat_rows - 1); break;
        case 91: creature.agility = value.byte; break;
        case 92: creature.skill_points = value.integer; break;
        case 96: creature.will = value.byte; break;
        case 97: creature.wrath = value.byte; break;
        case 98: creature.set(Creature::Male, value.on); break;
        case 99: creature.set(Creature::Unconscious, value.on); break;
        case 100: creature.set(Creature::Frozen, value.on); break;
        case 111: creature.resistance_bonus[0] = value.integer; break;
        case 137: creature.strength_bonus = value.integer; break;
        case 138: creature.agility_bonus = value.integer; break;
        case 139: creature.will_bonus = value.integer; break;
        case 140: creature.set_attack_bonus(value.integer); break;
        case 141: creature.damage_bonus = value.integer; break;
        case 142: creature.set_defense_bonus(value.integer); break;
        case 145: creature.set_money(value.integer, game.rules); break;
        case 147: creature.set(Creature::Afraid, value.on); break;
        case 148: creature.set(Creature::Inanimate, value.on); break;
        case 150: creature.set_combat_rank(std::clamp(value.integer, 0, 3)); break;
        case 155: creature.movement_cost_bonus = value.integer; break;
        case 157:
            if (!find_asset(game.files, Asset::Creature, game.tome_folder, value.text).empty()) {
                creature.set_picture(value.text);
            }
            break;
        case 158: creature.face_left = value.integer; break;
        case 159: creature.face_top = value.integer; break;
        case 160: creature.initiative = value.integer; break;
        case 161: creature.facing = value.integer > 0 ? 1 : 0; break;
        default: break;
    }
}

void put_item(Item& item, int number, const Written& value) {
    if (number >= 37 && number <= 44) {
        item.set_damage_type(damage_types[static_cast<std::size_t>(number - 37)]);
        return;
    }
    switch (number) {
        case 0: item.resistance = value.integer; break;
        case 1: item.own_bulk = value.integer; break;
        case 2: item.set(Item::CanCombine, value.on); break;
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:  // the size itself, whatever the name says. Events.bas:2618
            if (value.integer >= 1 && value.integer <= 5) {
                item.set_size(static_cast<BodySize>(value.integer));
            }
            break;
        case 10: item.set_min_level(value.integer); break;
        case 16: item.capacity = value.integer; break;
        case 18: item.comments = value.text; break;
        case 19: item.set_count(value.integer); break;
        case 20: item.damage = value.integer; break;
        case 21: item.damage_bonus = value.integer; break;
        case 24: item.set_ready(value.on); break;
        case 26: item.set_keys(value.byte); break;
        case 27: item.set_resistance_type(value.byte); break;
        case 28: item.set_resistance_bonus(value.integer); break;
        case 31: item.set_range_type(2); break;
        case 32: item.set_range_type(1); break;
        case 33: item.set_range_type(0); break;
        case 36: item.set(Item::SoftCapacity, value.on); break;
        case 52: item.name = value.text; break;
        case 53: item.defense = value.integer; break;
        case 55: item.attack_bonus = value.integer; break;
        case 56: item.set(Item::UseDescription, value.on); break;
        case 57: item.value = value.integer; break;
        case 58: item.own_weight = value.integer; break;
        case 61: item.set_shoot_type(value.byte); break;
        case 64:
            if (const int family = find_item_family(value.text); family >= 0) {
                item.family = family;
            }
            break;
        case 65: item.stored_action_points = value.integer; break;
        default: break;  // 59, RequiresTwoHands, stopped the original
    }
}

void put_trigger(Trigger& trigger, int number, const Written& value) {
    if (const StyleBit* style = find_style_bit(number)) {
        trigger.set(style->bit, value.on);
        return;
    }
    switch (number) {
        case 0: trigger.var_a = value.byte; break;
        case 1: trigger.var_b = value.byte; break;
        case 2: trigger.var_c = value.byte; break;
        case 3: trigger.comments = value.text; break;
        case 20: trigger.name = value.text; break;
        case 21: trigger.skill_points = value.integer; break;
        case 23: trigger.turns = value.byte; break;
        default: break;
    }
}

void put_local(Frame& frame, int number, const Written& value) {
    switch (number) {
        case 0: frame.abort = value.integer; break;
        case 1:
        case 2:
        case 3: frame.bytes[static_cast<std::size_t>(number - 1)] = value.byte; break;
        case 4: frame.fail = value.integer; break;
        case 5:
        case 6:
        case 7: frame.integers[static_cast<std::size_t>(number - 5)] = value.integer; break;
        case 8: frame.stop = value.integer; break;
        case 9:
        case 10:
        case 11: frame.texts[static_cast<std::size_t>(number - 9)] = value.text; break;
        case 12: frame.random = value.integer; break;
        case 13: frame.found = value.integer; break;
        default: break;
    }
}

void put_global(Game& game, int number, const Written& value) {
    Globals& globals = game.globals;
    if (number >= 9 && number <= 28) {
        game.map->runes[static_cast<std::size_t>(number - 9)] = value.integer;
        return;
    }
    switch (number) {
        case 5: globals.armor_roll = std::clamp(value.integer, 1, 8); break;
        case 6: globals.attack_roll = value.integer; break;
        case 7: globals.damage_roll = value.integer; break;
        case 29: globals.skill_level = value.integer; break;
        case 58:
        case 59:
        case 60: globals.integers[static_cast<std::size_t>(number - 58)] = value.integer; break;
        case 61:
        case 62:
        case 63: globals.texts[static_cast<std::size_t>(number - 61)] = value.text; break;
        case 64:
        case 65:
        case 66:
        case 67: globals.time_names[static_cast<std::size_t>(number - 64)] = value.text; break;
        case 68: globals.pick_lock_chance = value.integer; break;
        case 70: globals.remove_trap_chance = value.integer; break;
        case 72: globals.spell_fizzle_chance = value.integer; break;
        case 73: globals.ticks = value.integer; break;
        default: break;
    }
}

}  // namespace

Value get(Game& game, Frame& frame, Variable variable) {
    const auto [context, number] = variable;
    if (context == TomeContext) {
        return get_tome(game, number);
    }
    if (context == MapContext) {
        return get_map(*game.map, number);
    }
    if (context < EncounterContext) {
        const auto slot = static_cast<std::size_t>(context - TileContext);
        return get_tile(*game.map, frame.tiles[slot], number);
    }
    if (context < CreatureContext) {
        return get_encounter(game, *frame.encounters[context - EncounterContext], number);
    }
    if (context < ItemContext) {
        return get_creature(*frame.creatures[context - CreatureContext],
                            *frame.creatures[Frame::target], game.rules, number);
    }
    if (context < TriggerContext) {
        return get_item(*frame.items[context - ItemContext], number);
    }
    if (context < LocalContext) {
        return get_trigger(*frame.triggers[context - TriggerContext], number);
    }
    switch (context) {
        case LocalContext: return get_local(frame, number);
        case GlobalContext: return get_global(game, number);
        case PositiveContext: return number;
        case NegativeContext: return -number;
        case DiceContext: return throw_dice(game.random, number);
        case RandomContext: return game.random.die(number + 1);
        default: return 0;
    }
}

void put(Game& game, Frame& frame, Variable variable, const Value& value) {
    const auto [context, number] = variable;
    const Written written(value);
    if (context == TomeContext) {
        put_tome(game, number, written);
    } else if (context == MapContext) {
        put_map(*game.map, number, written);
    } else if (context < EncounterContext) {
        const auto slot = static_cast<std::size_t>(context - TileContext);
        put_tile(*game.map, frame.tiles[slot], number, written);
    } else if (context < CreatureContext) {
        put_encounter(game, *frame.encounters[context - EncounterContext], number, written);
    } else if (context < ItemContext) {
        put_creature(game, *frame.creatures[context - CreatureContext], number, written);
    } else if (context < TriggerContext) {
        put_item(*frame.items[context - ItemContext], number, written);
    } else if (context < LocalContext) {
        put_trigger(*frame.triggers[context - TriggerContext], number, written);
    } else if (context == LocalContext) {
        put_local(frame, number, written);
    } else if (context == GlobalContext) {
        put_global(game, number, written);
    }
}

int passing_bonus(Frame& frame, Variable variable) {
    if (variable.context < CreatureContext || variable.context >= ItemContext) {
        return 0;
    }
    const Creature& creature = *frame.creatures[variable.context - CreatureContext];
    switch (variable.number) {
        case 79: return creature.strength_bonus;
        case 91: return creature.agility_bonus;
        default: return 0;
    }
}

std::string name_of(Variable variable) {
    const std::string number = number_name(variable.context, variable.number);
    if (!number.empty()) {
        return variable.context == NegativeContext ? "-" + number
               : variable.context == RandomContext ? "Random." + number
                                                   : number;
    }
    const FoundContext context = describe_context(variable.context);
    for (const Name& name : context.variables) {
        if (name.number == variable.number) {
            return std::format("{}.{}", context.name, name.name);
        }
    }
    return std::format("{}.{}", context.name.empty() ? "?" : context.name, variable.number);
}

std::string context_name(int context) { return describe_context(context).name; }

std::vector<NamedVariable> variables_of(int context) {
    std::vector<NamedVariable> result;
    for (const Name& name : describe_context(context).variables) {
        result.push_back({name.number, std::string(name.name)});
    }
    for (int i = 0; context >= PositiveContext && context <= RandomContext && i < most_variables;
         ++i) {
        result.push_back({i, number_name(context, i)});
    }
    return result;
}

bool is_read_only(Variable variable) {
    const auto [context, number] = variable;
    const auto is_in = [number](std::initializer_list<std::pair<int, int>> ranges) {
        return std::ranges::any_of(ranges, [number](const std::pair<int, int>& range) {
            return number >= range.first && number <= range.second;
        });
    };
    if (context == TomeContext) {
        return is_in({{0, 0}, {4, 5}, {14, 17}});
    }
    if (context == MapContext) {
        return is_in({{7, 8}, {31, 34}});
    }
    if (context < EncounterContext) {
        return is_in({{0, 3}, {6, 9}, {16, 20}});
    }
    if (context < CreatureContext) {
        return is_in({{4, 4}, {18, 19}});
    }
    if (context < ItemContext) {
        return is_in({{0, 15},
                      {19, 20},
                      {32, 43},
                      {76, 77},
                      {90, 90},
                      {95, 95},
                      {101, 102},
                      {133, 136},
                      {144, 144},
                      {146, 146},
                      {151, 154},
                      {156, 156}});
    }
    if (context < TriggerContext) {
        return is_in({{3, 3}, {22, 23}, {25, 25}, {50, 51}, {60, 60}});
    }
    if (context < LocalContext) {
        return is_in({{22, 22}, {24, 24}});
    }
    if (context == GlobalContext) {
        return is_in({{0, 1}, {3, 4}, {8, 8}, {71, 71}});
    }
    return context != LocalContext;
}

int find_context(std::string_view name) {
    for (int context = TomeContext; context <= RandomContext; ++context) {
        if (equal_ignoring_case(describe_context(context).name, name)) {
            return context;
        }
    }
    return -1;
}

std::optional<int> find_variable_number(int context, std::string_view name) {
    const FoundContext found = describe_context(context);
    for (const Name& variable : found.variables) {
        if (equal_ignoring_case(variable.name, name)) {
            return variable.number;
        }
    }
    if (context == DiceContext) {
        const auto dice = Dice::from_text(name);
        return dice ? dice->code() : std::nullopt;
    }
    int number = 0;
    const char* const end = name.data() + name.size();
    const auto [stop, error] = std::from_chars(name.data(), end, number);
    number -= context == RandomContext ? 1 : 0;  // from 1 to 256
    return error == std::errc() && stop == end && number >= 0 && number < most_variables
               ? std::optional(number)
               : std::nullopt;
}

std::optional<Variable> find_variable(std::string_view context, std::string_view name) {
    for (int number = TomeContext; number <= RandomContext; ++number) {
        const FoundContext found = describe_context(number);
        if (found.name != context) {
            continue;
        }
        for (const Name& variable : found.variables) {
            if (variable.name == name) {
                return Variable{number, variable.number};
            }
        }
        for (int i = 0; found.variables.empty() && i < most_variables; ++i) {
            if (number_name(number, i) == name) {
                return Variable{number, i};
            }
        }
        break;
    }
    return std::nullopt;
}

}  // namespace ors::core::script
