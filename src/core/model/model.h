// Everything a tome consists of: the map, creatures, items and scripts.
//
// The fields repeat the classes of the original.
// Default values are those of Class_Initialize. Fields marked "not saved" live only in memory.
// copy_from() repeats Copy of the original together with what it forgets to copy.
#pragma once

#include <array>
#include <compare>
#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

#include "core/model/collection.h"
#include "core/model/script_types.h"

namespace ors::core {

struct Creature;
struct Item;
struct Ruleset;
struct Topic;
struct Trigger;

using CreaturePtr = std::shared_ptr<Creature>;
using ItemPtr = std::shared_ptr<Item>;
using TriggerPtr = std::shared_ptr<Trigger>;
using TopicPtr = std::shared_ptr<Topic>;

struct Point {
    int x = 0;
    int y = 0;
    friend auto operator<=>(const Point&, const Point&) = default;
};

/// Reads and changes one bit of a number.
constexpr bool has_bit(int flags, int bit) { return (flags & bit) != 0; }
constexpr int with_bit(int flags, int bit, bool on) { return on ? flags | bit : flags & ~bit; }

// ------------------------------------------------------------------------------- Scripts

struct Statement {
    int index = 0;
    int kind = static_cast<int>(Op::Comment);
    std::array<int, 7> b{};  // parameters, their meaning depends on the kind
    std::string text;

    Op op() const { return static_cast<Op>(kind); }
};

struct Trigger {
    static constexpr const char* default_name = "Trigger";

    enum Style : int {
        Skill = 0x1,
        Trap = 0x2,
        PrimarySkill = 0x2,  // the same bit, if the trigger is a skill
        Curse = 0x4,
        Poison = 0x8,
        Evil = 0x10,
        Fear = 0x20,
        Magic = 0x40,
        Timed = 0x80,
        Lunacy = 0x100,
        Revelry = 0x200,
        Wrath = 0x400,
        Pride = 0x800,
        Greed = 0x1000,
        Lust = 0x2000,
        Fish = 0x4000,
        DeadToo = 0x8000,  // only in 2.6.x: runs even if its owner is dead
    };

    int version = 0;
    std::string name;
    int index = 0;
    std::string comments;
    int type = 0;
    int turns = 0;  // charges or duration, for a skill the price of a level
    int var_a = 0;
    int var_b = 0;
    int var_c = 0;
    int skill_points = 0;
    int style = 0;
    std::vector<Statement> statements;
    Collection<Creature> creatures;
    Collection<Item> items;
    Collection<Trigger> triggers;

    int temp_skill = 0;  // not saved: points spent while the skill window is open

    Event event() const { return static_cast<Event>(type); }
    bool is(Style bit) const { return has_bit(style, bit); }
    void set(Style bit, bool on) { style = with_bit(style, bit, on); }

    /// 2004:Trigger.cls:515
    void copy_from(const Trigger& from);
};

// --------------------------------------------------------------------------------- Items

/// Of creatures and, in 2.6.x, of things that they wear.
enum class BodySize { Tiny = 1, Small = 2, Medium = 3, Large = 4, Huge = 5 };

/// 2004:Bd.bas:2135. The random kinds are filled in when an encounter is generated.
enum class ItemFamily {
    None = 0,
    Key = 1,
    Money = 2,
    Food = 3,
    Armor = 4,
    Weapon = 5,
    Ammo = 6,
    Shooter = 7,
    Thrown = 8,
    RandomWeapon = 9,
    RandomArmor = 10,
    RandomGems = 11,
    RandomTreasure = 12,
    RandomJunk = 13,
    Fragile = 14,
    Locked = 15,
    JammedShut = 16,
    Durable = 17,
};

struct Item {
    static constexpr const char* default_name = "Item";

    enum Flag : int { UseDescription = 0x1, SoftCapacity = 0x2, CanCombine = 0x4 };
    static constexpr int key_mask = 0xF8;     // in flags
    static constexpr int ready_bit = 0x4000;  // in wear_types

    // Places to wear an item, wear_type()
    enum Wear : int {
        Body = 0,
        Helm = 1,
        Glove = 2,
        Bracelet = 3,
        Backpack = 4,
        Shield = 5,
        Boots = 6,
        Necklace = 7,
        Belt = 8,
        Ring = 9,
        OneHand = 10,
        TwoHands = 11,
    };

    int version = 0;
    std::string name = "Item";  // without the count, see title()
    int index = 0;
    std::string comments;
    int family = 0;
    int flags = 0;
    int count = 1;
    int value = 0;
    int own_weight = 0;  // without the items inside
    int own_bulk = 0;
    int capacity = 0;
    int damage_bonus = 0;
    int level_bits = 0;        // only in files of 2.6.x: 0x01 examined, 0xFE the minimal level
    int selected = 0;          // not saved
    int shoot_types = 0;       // 0x03 range, 0x70 kind of ammunition, 0x80 selected
    int resistance_types = 0;  // 0x0F type of damage or protection, 0xF0 size of protection
    int inventory_spot = 0;
    int wear_types = 0;  // 0x0F place, 0x1F0 size, 0x200 fits everybody, 0x4000 worn
    int damage = 0;      // 0 or a code of dice plus 1, see Dice
    int attack_bonus = 0;
    int defense = 0;
    int map_x = 0;
    int map_y = 0;
    int stored_action_points = 10;
    int tile_spot = 0;
    int resistance = 0;
    std::string picture;
    Collection<Trigger> triggers;
    Collection<Item> items;

    bool is(Flag bit) const { return has_bit(flags, bit); }
    void set(Flag bit, bool on) { flags = with_bit(flags, bit, on); }
    bool is_family(ItemFamily f) const { return family == static_cast<int>(f); }

    /// Name of the original: "3 Torchs" for a stack. A number stays at the end, "3 Nodules 1", as
    /// in 2.6.4: there are no such stacks in the tomes of 2004. 2004:Item.cls:177, Item.cls:179
    std::string title() const;
    void set_count(int new_count) { count = new_count < 1 ? 1 : new_count; }
    /// One thing less in the pile. False if there is only one. 2004:Monster.cls:463
    bool take_one();

    int keys() const { return flags & key_mask; }
    void set_keys(int keys) { flags = (flags & 0x7) | (keys & 0xFF); }  // Item.cls:576
    bool is_ready() const { return has_bit(wear_types, ready_bit); }
    void set_ready(bool on) { wear_types = with_bit(wear_types, ready_bit, on); }

    /// Where to wear it. Only armor, weapons and ammunition have a place, others go to a hand.
    /// 2004:Item.cls:663
    int wear_type() const;
    void set_wear_type(int type) { wear_types = (wear_types & ~0xF) | (type & 0xF); }
    bool in_hand() const {
        return is_ready() && (wear_type() == OneHand || wear_type() == TwoHands);
    }

    bool is_money() const { return is_family(ItemFamily::Money); }
    bool is_ammo() const { return is_family(ItemFamily::Ammo); }
    bool is_shooter() const { return is_family(ItemFamily::Shooter); }

    /// The kind of ammunition, 0-7. A weapon and its ammunition have the same one.
    int shoot_type() const { return (shoot_types & 0x70) >> 4; }
    void set_shoot_type(int type) { shoot_types = (shoot_types & ~0x70) | ((type & 7) << 4); }
    int range_type() const { return (shoot_types & 3) > 2 ? 2 : shoot_types & 3; }
    void set_range_type(int type);
    int min_range(const Ruleset& rules) const;  // 2004:Item.cls:609
    int max_range(const Ruleset& rules) const;  // 2004:Item.cls:595

    /// The rules of 2004 do not look at the size, at the level of the wearer and at who has
    /// examined the thing. Item.cls:246, Item.cls:704
    BodySize size() const;
    bool fits_everybody() const;
    void set_size(std::optional<BodySize> size);  // without a size it fits everybody
    int min_level() const { return (level_bits & 0xFE) / 2; }
    void set_min_level(int level) { level_bits = (level_bits & 1) | ((level & 0x7F) * 2); }
    bool is_examined() const { return has_bit(level_bits, 1); }
    void set_examined(bool on) { level_bits = with_bit(level_bits, 1, on); }

    /// Types of damage and protection: 0 none, 1 Sharp ... 8 Mind. Food of 2.6.x has them too,
    /// there was none in 2004. Item.cls:829
    bool has_damage_type() const {
        return (family > 4 && family < 9) || is_family(ItemFamily::Food);
    }
    int damage_type() const { return has_damage_type() ? resistance_types & 0xF : 0; }
    void set_damage_type(int type);
    int resistance_type() const {
        return is_family(ItemFamily::Armor) ? resistance_types & 0xF : 0;
    }
    void set_resistance_type(int type);
    /// 0-10 means 0-100 %, 11 double damage, 12 triple damage.
    int resistance_bonus() const { return (resistance_types & 0xF0) >> 4; }
    void set_resistance_bonus(int bonus) {
        resistance_types = (resistance_types & ~0xF0) | ((bonus & 0xF) << 4);
    }

    int action_points() const { return stored_action_points < 0 ? 0 : stored_action_points; }

    /// With the items inside. A container without weight of its own weighs nothing at all.
    /// `without` leaves out one thing that is inside. 2004:Item.cls:308
    int weight(const Item* without = nullptr) const;
    int bulk(const Item* without = nullptr) const;  // 2004:Item.cls:374
    int contents() const;                           // the sum of bulks inside. 2004:Item.cls:324

    int money() const;  // 2004:Item.cls:332
    /// Takes money from this item and from the items inside, reduces the amount by what was
    /// taken. True means that nothing is left of the pile of coins. 2004:Item.cls:343
    bool take_money(int& amount);
    /// Value for generators of encounters. 2004:Item.cls:296
    int encounter_points() const;

    /// 2004:Item.cls:775
    void copy_from(const Item& from);
};

/// Dice packed into one number, for example 2d6+1.
struct Dice {
    int count = 1;
    int sides = 4;
    int bonus = 0;

    /// Takes a code from a script, 0-255. Item::damage holds the code plus 1. 2004:Events.bas:1897
    static Dice from_code(int code);
    static std::optional<Dice> from_text(std::string_view text);
    std::string text() const;  // "2d6+1"
    /// Nothing if a script cannot hold such dice.
    std::optional<int> code() const;
};

// ------------------------------------------------------------------------- Conversations

struct Factoid {
    std::string text;
    int index = 0;
};

struct Journal {
    int version = 0;
    std::string text;
    int index = 0;
};

struct Topic {
    enum class Action {
        None = 0,
        ChangeConversation = 1,
        RemoveTopic = 2,
        AddTopic = 3,
        ReplaceTopic = 4,
        EndConversation = 5,
    };

    int version = 0;
    int index = 0;
    std::string say = "You say....";
    std::string reply = "He/She replies....";
    int action = 0;
    int action_ref = 0;
    int enabled = -1;  // Default of the original
    Collection<Factoid> factoids;
    Collection<Trigger> triggers;

    /// 2004:Topic.cls:144
    void copy_from(const Topic& from);
};

struct Conversation {
    static constexpr const char* default_name = "Convo";
    enum Flag : int { HaveTalked = 0x1 };

    int version = 0;
    int index = 0;
    std::string name = "Undefined";
    std::string first_talk;
    std::string second_talk;
    int flags = 0;
    Collection<Topic> topics;

    bool is(Flag bit) const { return has_bit(flags, bit); }
    void set(Flag bit, bool on) { flags = with_bit(flags, bit, on); }

    /// 2004:Conversation.cls:117
    void copy_from(const Conversation& from);
};

// ----------------------------------------------------------------------------- Creatures

struct Creature {
    static constexpr const char* default_name = "Creature";

    enum Flag : int {
        Aggressive = 0x1,
        Friendly = 0x2,
        DmControlled = 0x4,  // the computer moves it
        Guard = 0x8,
        HadTurn = 0x10,
        ScarletLetter = 0x20,
        Male = 0x40,
        RequiredInTome = 0x80,
    };
    enum Status : int {
        Frozen = 0x1,
        Selected = 0x8,
        Inanimate = 0x10,
        Afraid = 0x40,
        Unconscious = 0x80,
    };
    static constexpr int rank_mask = 0x6;  // in status

    struct BodyPart {
        int resistance = 0;
        int type = 0;
    };

    int version = 0;
    std::string name = "Creature";
    int index = 0;
    std::string comments;
    std::string race;
    std::string home;  // only in files of 2.6.x
    int flags = Aggressive | DmControlled | Guard | Male;
    int status = 0;
    int eternium = 0;      // magic, see set_eternium()
    std::string pictures;  // "sprite|portrait|corpse", see picture(), portrait() and corpse()
    int face_left = 0;
    int face_top = 0;
    int map_x = 0;
    int map_y = 0;
    int tile_spot = 0;
    std::array<BodyPart, 8> body{{{0, 2}, {0, 2}, {0, 2}, {0, 2}, {0, 4}, {0, 4}, {0, 3}, {0, 10}}};
    std::array<int, 4> resistance_bits{};  // see resistance_type_bonus()
    int strength = 10;                     // without bonuses, see strength_now()
    int will = 10;
    int agility = 10;
    int extra_eternium = 0;  // only the rules of 2.6.4 add it to the maximum
    int experience = 0;
    int skill_points = 0;
    int level = 1;
    int hp = 25;
    int hp_max = 25;
    int lunacy = 18;
    int revelry = 18;
    int wrath = 18;
    int pride = 18;
    int greed = 18;
    int lust = 18;
    int combat_action1 = 0;
    int combat_action2 = 0;
    int family = 1;  // bits
    int size = 0;    // bits: tiny, small, medium, large, huge
    std::string move_sound;
    std::string die_sound;
    std::string attack_sound;
    std::string hit_sound;
    int sound_flags = 0;  // sounds to play only once, and 0x20: on an adventure
    Collection<Item> items;
    Collection<Trigger> triggers;
    int current_conversation = 0;
    Collection<Conversation> conversations;

    // Statistics, only in files of 2.6.x. Kept so that the file can be written back.
    struct Infos {
        int version = 0;
        int kills = 0;
        int record_damage = 0;
        int record_xp = 0;
        int hits = 0;
        int misses = 0;
        int battles = 0;
        int spells_cast = 0;
        int spells_failed = 0;
        int deaths = 0;
        int tomes = 0;
        int age = 0;
        std::string killed_by;
        std::string died_on;
    } infos;

    /// The same to write there. Files of 2004 have no place for it, so from now on the creature is
    /// written as 2.6.4 does it.
    Infos& record();
    void set_home(std::string tome);  // only 2.6.x, the same is true for it

    // Not saved. Bonuses are set anew every turn by triggers.
    int strength_bonus = 0;
    int will_bonus = 0;
    int agility_bonus = 0;
    int own_attack_bonus = 0;   // see attack_bonus()
    int own_defense_bonus = 0;  // see defense_bonus()
    int damage_bonus = 0;
    int movement_cost_bonus = 0;
    std::array<int, 9> resistance_bonus{};  // 0 for all body parts, 1-8 for types of damage
    int own_action_points = 0;
    int initiative = 0;
    int combat_attitude = 0;
    bool opportunity_attack = false;
    int column = 0;
    int row = 0;
    int facing = 0;
    std::array<int, 6> runes{};
    int rune_top = 0;
    int rune_limit = 0;
    int temp_skill_set = 0;
    int temp_skill_spend = 0;

    bool is(Flag bit) const { return has_bit(flags, bit); }
    void set(Flag bit, bool on) { flags = with_bit(flags, bit, on); }
    bool is(Status bit) const { return has_bit(status, bit); }
    void set(Status bit, bool on) { status = with_bit(status, bit, on); }
    enum class Sound : int { Move = 0x1, Die = 0x2, Hit = 0x8 };  // 0x4 is never played
    /// The name of the sound that has to be played now, empty if the creature has none of its own.
    /// One that a script gives for one time only is forgotten after that.
    std::string take_sound(Sound sound);

    bool on_adventure() const { return has_bit(sound_flags, 0x20); }
    void set_on_adventure(bool on) { sound_flags = with_bit(sound_flags, 0x20, on); }
    int combat_rank() const { return (status & rank_mask) / 2; }
    void set_combat_rank(int rank) { status = (status & ~rank_mask) | ((rank * 2) & rank_mask); }
    bool is_family(int bit) const { return has_bit(family, 1 << bit); }
    bool is_size(int bit) const { return has_bit(size, 1 << bit); }
    /// The largest one of the bits, medium if there are none.
    BodySize body_size() const;

    std::string picture() const;   // 2004:Monster.cls:934
    std::string portrait() const;  // 2004:Monster.cls:946
    /// What lies there instead of the dead one. Only files of 2.6.x name it. Monster.cls:1042
    std::string corpse() const;
    // Each one leaves the others as they are. Without a corpse there are bones.
    void set_picture(std::string_view file);
    void set_portrait(std::string_view file);
    void set_corpse(std::string_view file);

    int strength_now() const { return strength + strength_bonus; }
    int will_now() const { return will + will_bonus; }
    int agility_now() const { return agility + agility_bonus; }

    /// Reading adds a part that writing does not take away: scripts that raise the bonus
    /// by one count agility or size twice. 2004:Monster.cls:1092, 2004:Monster.cls:1112
    int attack_bonus() const;
    void set_attack_bonus(int bonus) { own_attack_bonus = bonus; }
    int defense_bonus() const;
    void set_defense_bonus(int bonus) { own_defense_bonus = bonus; }

    bool is_alive() const { return hp > 0; }
    void set_hp(int points) { hp = points > hp_max ? hp_max : points; }
    int eternium_max(const Ruleset& rules) const;         // 2004:Monster.cls:903
    void set_eternium(int points, const Ruleset& rules);  // 2004:Monster.cls:891
    void set_level(int new_level) { level = new_level < 1 ? 1 : new_level; }
    int action_points() const { return own_action_points; }
    void set_action_points(int points);  // 2004:Monster.cls:1419
    int action_points_max() const;       // 2004:Monster.cls:1200

    int defense() const;                              // 2004:Monster.cls:1540
    int weight(const Item* without = nullptr) const;  // 2004:Monster.cls:1516
    int weight_max() const { return strength * 15; }
    /// Worn items do not count. 2004:Monster.cls:1529
    int bulk(const Item* without = nullptr) const;
    int bulk_max(const Ruleset& rules) const;
    /// Whether the creature carries more than this part of what it can.
    bool is_loaded(double part, const Ruleset& rules) const;
    int movement_cost(const Ruleset& rules) const;  // 2004:Monster.cls:598

    /// Protection of a body part in percent. 2004:Monster.cls:1066, 2004:Monster.cls:1250
    int body_resistance(int part) const;
    int body_resistance_with_armor(int part) const;
    /// Protection from a type of damage: 0-7, value as in Item::resistance_bonus().
    int resistance_type_bonus(int type) const;  // 2004:Monster.cls:1210
    void set_resistance_type_bonus(int type, int bonus);
    /// The same in percent and with items, types count from 1. 2004:Monster.cls:1276
    int damage_resistance(int type) const;

    ItemPtr item_in_hand() const;  // never null: an empty hand is an item called Hand
    ItemPtr ammo() const;          // 2004:Monster.cls:399
    void use_ammo();               // 2004:Monster.cls:456

    int money() const;
    void set_money(int amount, const Ruleset& rules);  // 2004:Monster.cls:1379

    bool can_act() const;          // AllowedTurn, 2004:Monster.cls:1348
    bool is_spell_caster() const;  // 2004:Monster.cls:1356
    int encounter_points() const;  // 2004:Monster.cls:1472

    /// 2004:Monster.cls:1583
    void copy_from(const Creature& from);
};

// ------------------------------------------------------------------------------ The world

struct Encounter {
    static constexpr const char* default_name = "Encounter";
    static constexpr int combat_columns = 15;
    static constexpr int combat_rows = 14;

    enum Flag : int {
        UseHint = 0x1,
        HaveEntered = 0x2,
        CanFight = 0x4,
        CanTalk = 0x8,
        CanFlee = 0x10,
        GenerateUponEntry = 0x20,
        Dark = 0x40,
        CanRest = 0x80,  // only in 2.6.x
    };
    enum Regenerate : int {
        RegenCreatures = 0x1,
        RegenItems = 0x2,
        RegenTriggers = 0x4,
        RegenDescription = 0x8,
        RegenLocked = 0x10,
        Inactive = 0x20,
    };

    int version = 0;
    std::string name = "BlankEncounter";
    int index = 0;
    std::string first_entry;
    std::string second_entry;
    std::string wallpaper;  // the picture and, after a bar, the field of a battle: see Field::of()
    int flags = CanFight | CanFlee;
    int chance_to_flee = 100;
    int parent_theme = 0;
    int classification = 0;
    int regen_flags = 0;
    Collection<Trigger> triggers;
    Collection<Creature> creatures;
    Collection<Item> items;

    bool is(Flag bit) const { return has_bit(flags, bit); }
    void set(Flag bit, bool on) { flags = with_bit(flags, bit, on); }
    bool is(Regenerate bit) const { return has_bit(regen_flags, bit); }
    void set(Regenerate bit, bool on) { regen_flags = with_bit(regen_flags, bit, on); }
    /// The picture of a battle without the field.
    std::string_view picture() const {
        return std::string_view(wallpaper).substr(0, wallpaper.find('|'));
    }
    bool is_active() const { return !has_bit(regen_flags, Inactive); }
    void set_active(bool on) { regen_flags = with_bit(regen_flags, Inactive, !on); }

    int encounter_points() const;  // 2004:Encounter.cls:215

    /// 2004:Encounter.cls:418
    void copy_from(const Encounter& from);
};

struct Theme {
    static constexpr const char* default_name = "Theme";
    enum Flag : int { Quest = 0x1, Major = 0x8 };

    int version = 0;
    std::string name = "Unnamed";
    std::string comments;
    int coverage = 1;
    int index = 0;
    int skill_points = 0;
    int style = 2;  // how strong enemies are: see points_of(). 2004:Theme.cls:504
    int flags = 0;
    Collection<Encounter> encounters;
    Collection<Creature> creatures;
    Collection<Item> items;
    Collection<Trigger> triggers;
    Collection<Factoid> factoids;
};

struct TileSet {
    static constexpr const char* default_name = "TileSet";

    int index = 0;
    std::string name = "Untitled";
    std::string picture;
};

struct Tile {
    static constexpr const char* default_name = "Tile";
    static constexpr int key_mask = 0xF8;  // in key

    int version = 0;
    std::string name = "Untitled";
    int index = 0;
    int picture_index = 0;
    int walls = 0;  // bits 0-3: closed sides, bits 4-7: sides that hide the view
    int style = 0;
    int key = 0;  // 0x01 mirrored, 0xF8 key number
    int chance = 0;
    int swap_tile = 0;
    int tile_set = 0;
    int movement_cost_code = 0;
    int terrain_type = 0;
    int unused = 0;

    /// Sides: 0 up-left, 1 up-right, 2 down-left, 3 down-right.
    bool blocks_way(int side) const { return has_bit(walls, 1 << side); }
    bool blocks_view(int side) const { return has_bit(walls, 16 << side); }
    int movement_cost() const;  // 2004:Tile.cls:94
    /// Walls, arches and doors come with the sides that they close. 2004:Tile.cls:216
    void set_style(int new_style);
    int keys() const { return key & key_mask; }
    bool is_door() const { return chance > 0 || keys() > 0; }  // 2004:Dt_Main.frm:8787

    /// 2004:Tile.cls:129. Forgets the index, the costs and the terrain.
    void copy_from(const Tile& from);
};

struct EntryPoint {
    static constexpr const char* default_name = "EntryPoint";
    enum Flag : int { Used = 0x100, NoExitSign = 0x200 };

    int version = 0;
    int index = 0;
    std::string name = "Untitled";
    std::string description;
    int map_x = 0;
    int map_y = 0;
    int flags = 0;
    int area_index = 0;  // 0 leads out of the tome, -1 to a random map
    int map_index = 0;
    int entry_index = 0;

    bool is(Flag bit) const { return has_bit(flags, bit); }
    void set(Flag bit, bool on) { flags = with_bit(flags, bit, on); }
    int style() const { return flags & 0xF; }  // 0 exit, 1 up, 2 down
    void set_style(int style) { flags = (flags & ~0xF) | (style & 0xF); }
    /// Which kind of a map it leads to, for the generators.
    int map_style() const { return (flags & 0xF0) / 16; }
    void set_map_style(int style) { flags = (flags & ~0xF0) | ((style & 0xF) * 16); }
};

struct Cell {
    enum Flag : int { Hidden = 0x1, FlipMiddle = 0x8, FlipBottom = 0x10, FlipTop = 0x20 };

    int bottom = 0;  // tile numbers
    int middle = 0;
    int top = 0;
    int flags = Hidden;
    int encounter = 0;

    bool is(Flag bit) const { return has_bit(flags, bit); }
    void set(Flag bit, bool on) { flags = with_bit(flags, bit, on); }
    bool is_empty() const { return bottom == 0 && middle == 0 && top == 0; }
};

struct Map {
    static constexpr const char* default_name = "Map";
    enum Generate : int { UponEntry = 0x1, Append = 0x2, CanRest = 0x4 };
    enum Style : int { NoTiles = 0x20, NoRunes = 0x40 };
    enum class Kind { Town = 0, Wilderness = 1, Building = 2, Dungeon = 3 };

    Map();

    int version = 0;
    std::string name = "Untitled";
    int index = 0;
    std::string comments;
    std::string picture = "bdout2.bmp";
    int left = 0;
    int top = 0;
    int default_style = 0;
    int experience = 0;
    int style = 0;
    int generate = 0;
    int default_width = 31;
    int default_height = 31;
    int default_encounters = 30;
    int wander_interval = 0;  // the next three are only in files of 2.6.x
    int wander_hazard = 0;
    Collection<Creature> wandering_creatures;
    std::array<int, 20> runes{};
    Collection<EntryPoint> entry_points;
    Collection<TileSet> tile_sets;
    Collection<Tile> tiles;
    Collection<Theme> themes;
    Collection<Encounter> encounters;

    /// Width and Height of the original are the last column and row, so a map of
    /// 15 x 63 has 16 x 64 cells.
    int last_x() const { return last_x_; }
    int last_y() const { return last_y_; }
    bool contains(int x, int y) const { return x >= 0 && y >= 0 && x <= last_x_ && y <= last_y_; }
    void resize(int last_x, int last_y);

    Cell& at(int x, int y) { return cells_[position(x, y)]; }
    const Cell& at(int x, int y) const { return cells_[position(x, y)]; }

    Kind kind() const { return static_cast<Kind>((generate & 0xF0) / 16); }
    void set_kind(Kind kind) {
        generate = (generate & ~0xF0) | ((static_cast<int>(kind) & 0xF) * 16);
    }
    bool is_outside() const { return kind() == Kind::Town || kind() == Kind::Wilderness; }
    bool is(Style bit) const { return has_bit(style, bit); }
    void set(Style bit, bool on) { style = with_bit(style, bit, on); }
    bool is(Generate bit) const { return has_bit(generate, bit); }
    void set(Generate bit, bool on) { generate = with_bit(generate, bit, on); }

    /// Outside the map nothing is hidden. 2004:Map.cls:829
    bool is_hidden(int x, int y) const { return contains(x, y) && at(x, y).is(Cell::Hidden); }
    void reveal(int x, int y);

    /// Walls stand on either side of the border, an empty cell and the edge are closed too.
    /// Sides are numbered as in Tile. 2004:Map.cls:961
    bool blocks_way(int x, int y, int side) const;
    bool blocks_view(int x, int y, int side) const;  // 2004:Map.cls:1011
    /// The same as blocks_way(), but a door is not a wall: somebody may open it.
    bool has_wall(int x, int y, int side) const;
    static Point neighbour(int x, int y, int side);
    int movement_cost(int x, int y) const;  // 2004:Map.cls:934

    std::shared_ptr<Encounter> encounter_at(int x, int y) const;
    int encounter_points() const;

private:
    std::size_t position(int x, int y) const {
        return static_cast<std::size_t>(x) * static_cast<std::size_t>(last_y_ + 1) +
               static_cast<std::size_t>(y);
    }
    template <class Check>
    bool any_layer(int x, int y, int side, Check check) const;
    template <class Check>
    bool is_closed(int x, int y, int side, Check check) const;

    int last_x_ = 31;
    int last_y_ = 31;
    std::vector<Cell> cells_;
};

/// All maps of one file .rsa.
struct Plot {
    int version = 0;
    std::string password;
    Collection<Map> maps;
};

struct Area {
    static constexpr const char* default_name = "Area";

    int version = 0;
    std::string name;
    std::string file_name = "Not Saved";
    int index = 0;

    std::shared_ptr<Plot> plot;  // not saved here: null until the file is read
};

struct Tome {
    enum State : int {
        OnAdventure = 0x1,
        Reset = 0x2,
        InPlay = 0x4,
        Persistent = 0x8,  // only in 2.6.x: the player cannot begin it anew. Tome.cls:465
    };

    int version = 0;
    std::string name = "Untitled";
    std::string comments;
    std::string full_path;
    int area_index = 0;
    int map_index = 0;
    int entry_index = 0;
    int map_x = 0;
    int map_y = 0;
    int turn = 100;
    int cycle = 25;
    int moon = 5;
    int year = 5000;
    int party_size = 5;
    int party_average_level = 1;
    int state = 0;
    Collection<Trigger> triggers;
    Collection<Creature> creatures;  // the party
    Collection<Journal> journals;
    Collection<Factoid> factoids;
    Collection<Area> areas;

    bool is(State bit) const { return has_bit(state, bit); }
    void set(State bit, bool on) { state = with_bit(state, bit, on); }
};

}  // namespace ors::core
