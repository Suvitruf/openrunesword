#include "core/model/model.h"

#include <algorithm>
#include <bit>
#include <charconv>
#include <cstddef>
#include <system_error>
#include <utility>

#include "core/ruleset.h"
#include "core/text.h"
#include "core/vb.h"

namespace ors::core {
namespace {

/// BreakText of the original gives the second part if there is no third one, so a portrait would
/// lie there instead of a corpse.
std::string_view third_part(std::string_view text) {
    return std::count(text.begin(), text.end(), '|') < 2 ? std::string_view() : part_of(text, 3);
}

/// "sprite|portrait|corpse", without empty parts at the end.
std::string joined(std::string_view picture, std::string_view portrait, std::string_view corpse) {
    std::string result(picture);
    if (!portrait.empty() || !corpse.empty()) {
        result.append("|").append(portrait);
    }
    if (!corpse.empty()) {
        result.append("|").append(corpse);
    }
    return result;
}

/// Copy of the original numbers the elements again: 1, 2, 3...
template <class T>
Collection<T> renumbered_copy(const Collection<T>& from) {
    Collection<T> result;
    for (const auto& element : from) {
        result.add()->copy_from(*element);
    }
    return result;
}

/// The same, but the numbers stay.
template <class T>
Collection<T> numbered_copy(const Collection<T>& from) {
    Collection<T> result;
    for (const auto& element : from) {
        result.add_with_index(element->index)->copy_from(*element);
    }
    return result;
}

/// 0-10 means 0-100 %, 11 double damage, 12 triple damage. Larger codes mean nothing.
int percent_from_code(int code) {
    if (code <= 10) {
        return code * 10;
    }
    return code == 11 ? -100 : code == 12 ? -200 : 0;
}

constexpr int highest_byte = 255;

}  // namespace

// ------------------------------------------------------------------------------- Scripts

void Trigger::copy_from(const Trigger& from) {
    name = from.name;
    comments = from.comments;
    type = from.type;
    turns = from.turns;
    var_a = from.var_a;
    var_b = from.var_b;
    var_c = from.var_c;
    skill_points = from.skill_points;
    style = from.style;
    temp_skill = from.temp_skill;
    statements = from.statements;
    creatures = numbered_copy(from.creatures);
    for (std::size_t i = 0; i < creatures.size(); ++i) {
        // The hero in a body that somebody carries does not lose the face.
        creatures[i]->pictures = from.creatures[i]->pictures;
    }
    items = numbered_copy(from.items);
    triggers = numbered_copy(from.triggers);
}

// --------------------------------------------------------------------------------- Items

std::string Item::title() const {
    if (count <= 1) {
        return name;
    }
    const auto number = name.find_last_not_of(" 0123456789") + 1;  // 0 if there is nothing else
    const bool is_numbered = number > 0 && number < name.size();
    const std::string_view stem =
        std::string_view(name).substr(0, is_numbered ? number : name.size());
    return std::to_string(count).append(" ").append(stem).append("s").append(name, stem.size(),
                                                                             std::string::npos);
}

int Item::wear_type() const {
    if (family <= 3 || family >= 9) {
        return OneHand;
    }
    const int type = wear_types & 0xF;
    return type > TwoHands ? static_cast<int>(OneHand) : type;
}

void Item::set_range_type(int type) {
    shoot_types = (shoot_types & ~0x3) | (type == 1 || type == 2 ? type : 0);
}

int Item::min_range(const Ruleset& rules) const {
    switch (shoot_types & 0x3) {
        case 1: return rules.longer_ranges ? 2 : 1;
        case 2: return rules.longer_ranges ? 4 : 3;
        default: return 1;
    }
}

int Item::max_range(const Ruleset& rules) const {
    switch (shoot_types & 0x3) {
        case 1: return rules.longer_ranges ? 4 : 2;
        case 2: return 50;
        default: return 1;
    }
}

namespace {
constexpr int for_everybody = 0x200;
constexpr int size_mask = 0x1F0;
constexpr unsigned first_size = 0x10;
}  // namespace

BodySize Item::size() const {
    const auto bits = static_cast<unsigned>(wear_types & size_mask);
    return std::has_single_bit(bits) ? static_cast<BodySize>(std::bit_width(bits / first_size))
                                     : BodySize::Medium;
}

bool Item::fits_everybody() const {
    return has_bit(wear_types, for_everybody) ||
           !std::has_single_bit(static_cast<unsigned>(wear_types & size_mask));
}

void Item::set_size(std::optional<BodySize> size) {
    wear_types &= ~(size_mask | for_everybody);
    if (size) {
        wear_types |= 0x10 << (static_cast<int>(*size) - 1);
    }
}

void Item::set_damage_type(int new_type) {
    resistance_types &= ~0xF;
    if (has_damage_type()) {
        resistance_types |= new_type & 0xF;
    }
}

void Item::set_resistance_type(int new_type) {
    resistance_types &= ~0xF;
    if (is_family(ItemFamily::Armor)) {
        resistance_types |= new_type & 0xF;
    }
}

bool Item::take_one() {
    if (count <= 1) {
        return false;
    }
    const auto share = [&](int whole) { return vb::floor(static_cast<double>(whole) / count); };
    own_bulk = bulk() - share(bulk());
    own_weight = weight() - share(weight());
    value -= share(value);
    set_count(count - 1);
    return true;
}

int Item::weight(const Item* without) const {
    int total = own_weight;
    if (own_weight > 0) {
        for (const ItemPtr& item : items) {
            total += item.get() == without ? 0 : item->weight(without);
        }
    }
    return total;
}

int Item::bulk(const Item* without) const {
    int result = std::max(own_bulk, 0);
    if (is(SoftCapacity)) {
        for (const ItemPtr& item : items) {
            result = std::max(result, item.get() == without ? 0 : item->bulk(without));
        }
    }
    return result;
}

int Item::contents() const {
    int total = 0;
    for (const ItemPtr& item : items) {
        total += item->bulk();
    }
    return total;
}

int Item::money() const {
    int total = is_money() ? value : 0;
    for (const ItemPtr& item : items) {
        total += item->money();
    }
    return total;
}

bool Item::take_money(int& amount) {
    for (const ItemPtr& item : items.snapshot()) {
        if (item->take_money(amount)) {
            items.remove(item);
        }
    }
    if (!is_money()) {
        return false;
    }
    if (amount > 0 && value > 0) {
        const int taken = std::min(amount, value);
        const int coins = vb::floor(taken / (static_cast<double>(value) / count));
        own_bulk -= own_bulk > 0 ? coins * (own_bulk / count) : 0;
        own_weight -= own_weight > 0 ? coins * (own_weight / count) : 0;
        count -= coins;
        value -= taken;
        amount -= taken;
    }
    return value < 1;
}

int Item::encounter_points() const {
    int points = value;
    for (const TriggerPtr& trigger : triggers) {
        points += 5 * static_cast<int>(trigger->statements.size());
    }
    return points;
}

void Item::copy_from(const Item& from) {
    name = from.name;
    comments = from.comments;
    family = from.family;
    flags = from.flags;
    count = from.count;
    value = from.value;
    own_weight = from.own_weight;
    own_bulk = from.own_bulk;
    capacity = from.capacity;
    selected = from.selected;
    resistance_types = from.resistance_types;
    resistance = from.resistance;
    defense = from.defense;
    shoot_types = from.shoot_types;
    stored_action_points = from.action_points();
    wear_types = from.wear_types;
    damage = from.damage;
    attack_bonus = from.attack_bonus;
    damage_bonus = from.damage_bonus;
    picture = from.picture;
    triggers = renumbered_copy(from.triggers);
    items = renumbered_copy(from.items);
}

Dice Dice::from_code(int code) { return {code % 5 + 1, code % 25 / 5 * 2 + 4, code / 25}; }

std::optional<Dice> Dice::from_text(std::string_view text) {
    Dice dice;
    const char* const end = text.data() + text.size();
    const auto count = std::from_chars(text.data(), end, dice.count);
    if (count.ec != std::errc() || count.ptr == end || (*count.ptr != 'd' && *count.ptr != 'D')) {
        return std::nullopt;
    }
    auto last = std::from_chars(count.ptr + 1, end, dice.sides);
    if (last.ec == std::errc() && last.ptr != end && *last.ptr == '+') {
        last = std::from_chars(last.ptr + 1, end, dice.bonus);
    }
    return last.ec == std::errc() && last.ptr == end ? std::optional(dice) : std::nullopt;
}

std::optional<int> Dice::code() const {
    constexpr int most_codes = 256;
    const bool fits = count >= 1 && count <= 5 && sides >= 4 && sides <= 12 && sides % 2 == 0 &&
                      bonus >= 0 && bonus <= 10;
    const int code = count - 1 + (sides - 4) / 2 * 5 + bonus * 25;
    return fits && code < most_codes ? std::optional(code) : std::nullopt;
}

std::string Dice::text() const {
    const std::string dice = std::to_string(count) + "d" + std::to_string(sides);
    return bonus > 0 ? dice + "+" + std::to_string(bonus) : dice;
}

// ------------------------------------------------------------------------- Conversations

void Topic::copy_from(const Topic& from) {
    say = from.say;
    reply = from.reply;
    action = from.action;
    action_ref = from.action_ref;
    enabled = from.enabled;
    factoids = from.factoids;  // the original lost them: its loop counts the wrong list
    triggers = renumbered_copy(from.triggers);
}

void Conversation::copy_from(const Conversation& from) {
    name = from.name;
    first_talk = from.first_talk;
    second_talk = from.second_talk;
    flags = from.flags;
    topics = numbered_copy(from.topics);  // other topics refer to these numbers
}

// ----------------------------------------------------------------------------- Creatures

std::string Creature::picture() const {
    // BreakText gives nothing for a second part of a string without bars, but a first part
    // is there in any case.
    return std::string(trim(part_of(pictures, 1)));
}

std::string Creature::portrait() const { return std::string(trim(part_of(pictures, 2))); }

std::string Creature::corpse() const {
    const std::string_view own = trim(third_part(pictures));
    return std::string(own.empty() ? "bones.bmp" : own);
}

void Creature::set_picture(std::string_view file) {
    pictures = joined(trim(file), part_of(pictures, 2), third_part(pictures));
}

void Creature::set_portrait(std::string_view file) {
    pictures = joined(part_of(pictures, 1), trim(file), third_part(pictures));
}

void Creature::set_corpse(std::string_view file) {
    pictures = joined(part_of(pictures, 1), part_of(pictures, 2), trim(file));
}

Creature::Infos& Creature::record() {
    constexpr int newest_creature = 260;
    constexpr int newest_infos = 261;
    version = std::max(version, newest_creature);
    infos.version = newest_infos;
    return infos;
}

void Creature::set_home(std::string tome) {
    constexpr int first_with_home = 249;
    version = std::max(version, first_with_home);
    home = std::move(tome);
}

int Creature::attack_bonus() const {
    return own_attack_bonus + vb::fix((agility_now() - 10) / 3.0);
}

int Creature::defense_bonus() const {
    int bonus = own_defense_bonus;
    for (int bit = 0; bit <= 4; ++bit) {
        bonus += is_size(bit) ? (2 - bit) * 2 : 0;
    }
    return bonus;
}

int Creature::eternium_max(const Ruleset& rules) const {
    const int more = rules.level_gives_eternium ? level + extra_eternium : 0;
    return std::min(will * 4 + more, 250);
}

void Creature::set_eternium(int points, const Ruleset& rules) {
    eternium = std::clamp(points, 0, eternium_max(rules));
}

BodySize Creature::body_size() const {
    const auto bits = static_cast<unsigned>(size & 0x1F);
    return bits == 0 ? BodySize::Medium : static_cast<BodySize>(std::bit_width(bits));
}

std::string Creature::take_sound(Sound sound) {
    std::string& file = sound == Sound::Move  ? move_sound
                        : sound == Sound::Die ? die_sound
                                              : hit_sound;
    const int once = static_cast<int>(sound);
    if (file.empty() || !has_bit(sound_flags, once)) {
        return file;
    }
    sound_flags = with_bit(sound_flags, once, false);
    return std::exchange(file, {});
}

void Creature::set_action_points(int points) {
    own_action_points = std::clamp(points, 0, highest_byte);
}

int Creature::action_points_max() const {
    int points = vb::fix((will + agility + strength) / 3.0) + level;
    for (const ItemPtr& item : items) {
        if (item->is_ready() && !item->in_hand()) {
            points -= item->action_points();
        }
    }
    return points;
}

int Creature::defense() const {
    int result = 13 + defense_bonus();
    if (hp > 0 && hp < hp_max) {
        result = result - 3 + vb::round(static_cast<double>(hp) / hp_max * 3);
    }
    for (const ItemPtr& item : items) {
        result += item->is_ready() ? item->defense : 0;
    }
    return result < 0 ? 1 : result;
}

int Creature::weight(const Item* without) const {
    int total = 0;
    for (const ItemPtr& item : items) {
        total += item.get() == without ? 0 : item->weight(without);
    }
    return total;
}

int Creature::bulk(const Item* without) const {
    int total = 0;
    for (const ItemPtr& item : items) {
        total += item.get() == without || item->is_ready() ? 0 : item->bulk(without);
    }
    return total;
}

int Creature::bulk_max(const Ruleset& rules) const {
    return rules.agility_limits_bulk ? agility_now() * 8 : 100;
}

bool Creature::is_loaded(double part, const Ruleset& rules) const {
    return weight() > weight_max() * part ||
           (rules.agility_limits_bulk && bulk() > bulk_max(rules) * part);
}

int Creature::movement_cost(const Ruleset& rules) const {
    const int agility_value = agility_now();
    int cost = agility_value >= 0 && agility_value <= 24 ? 6 - agility_value / 5 : 1;
    if (is_loaded(rules.agility_limits_bulk ? 0.75 : 0.95, rules)) {
        cost += 2;
    }
    if (rules.agility_limits_bulk && is_loaded(0.9, rules)) {
        cost = cost * 3 / 2 + 1;
    }
    return std::max(cost - movement_cost_bonus, 1);
}

int Creature::body_resistance(int part) const {
    return body[static_cast<std::size_t>(part)].resistance + resistance_bonus[0];
}

int Creature::body_resistance_with_armor(int part) const {
    // The bonus is counted twice, here and in body_resistance(), as in the original.
    int result = body_resistance(part) + resistance_bonus[0];
    const int place = part <= 3   ? static_cast<int>(Item::Body)
                      : part <= 5 ? static_cast<int>(Item::Shield)
                      : part == 6 ? static_cast<int>(Item::Helm)
                                  : -1;
    for (const ItemPtr& item : items) {
        if (item->is_ready() && item->wear_type() == place) {
            result += item->resistance;
        }
    }
    return result;
}

int Creature::resistance_type_bonus(int type) const {
    int bonus = 0;
    for (std::size_t i = 0; i < resistance_bits.size(); ++i) {
        bonus += has_bit(resistance_bits[i], 1 << type) ? 1 << i : 0;
    }
    return bonus;
}

void Creature::set_resistance_type_bonus(int type, int bonus) {
    for (std::size_t i = 0; i < resistance_bits.size(); ++i) {
        const bool on = bonus >= 0 && bonus <= 15 && has_bit(bonus, 1 << i);
        resistance_bits[i] = with_bit(resistance_bits[i], 1 << type, on);
    }
}

int Creature::damage_resistance(int type) const {
    if (type < 1 || type > 8) {
        return 0;
    }
    int result = percent_from_code(resistance_type_bonus(type - 1));
    result += resistance_bonus[static_cast<std::size_t>(type)];
    for (const ItemPtr& item : items) {
        if (item->is_ready() && item->resistance_type() == type) {
            result += percent_from_code(item->resistance_bonus());
        }
    }
    return result;
}

ItemPtr Creature::item_in_hand() const {
    for (const ItemPtr& item : items) {
        if (item->in_hand()) {
            return item;
        }
    }
    auto hand = std::make_shared<Item>();
    hand->name = "Hand";
    hand->damage = 1;
    return hand;
}

ItemPtr Creature::ammo() const {
    const ItemPtr weapon = item_in_hand();
    if (!weapon->is_shooter()) {
        return weapon;
    }
    const auto fits = [&](const ItemPtr& item) {
        return item->is_ammo() && item->shoot_type() == weapon->shoot_type();
    };
    for (const bool ready : {true, false}) {
        for (const ItemPtr& item : items) {
            if (item->is_ready() != ready) {
                continue;
            }
            if (fits(item)) {
                return item;
            }
            const auto found = std::find_if(item->items.begin(), item->items.end(), fits);
            if (found != item->items.end()) {
                return *found;
            }
        }
    }
    return weapon;
}

void Creature::use_ammo() {
    const ItemPtr used = ammo();
    if (used->is_ammo()) {
        if (used->take_one() || items.remove(used)) {
            return;
        }
        for (const ItemPtr& item : items) {
            if (item->items.remove(used)) {
                return;
            }
        }
    } else if (used->is_family(ItemFamily::Thrown)) {
        if (used->count > 1) {
            used->set_count(used->count - 1);
        } else {
            items.remove(used);
        }
    }
}

int Creature::money() const {
    int total = 0;
    for (const ItemPtr& item : items) {
        total += item->money();
    }
    return total;
}

void Creature::set_money(int amount, const Ruleset& rules) {
    int change = amount - money();
    if (change > 0) {
        for (const ItemPtr& item : items) {
            if (item->is_money() && item->value == item->count) {
                item->value += change;
                item->count += change;
                return;
            }
        }
        const ItemPtr coins = items.add();
        coins->name = rules.currency;
        coins->family = static_cast<int>(ItemFamily::Money);
        coins->value = change;
        coins->count = change;
        coins->own_weight = 0;  // like all coins in the tomes. The original made them heavy
        coins->own_bulk = 0;
        coins->set(Item::CanCombine, true);
        coins->picture = rules.currency_picture;
    } else if (change < 0) {
        // The original took the whole price from every pile of coins.
        int price = -change;
        for (const ItemPtr& item : items.snapshot()) {
            if (item->take_money(price)) {
                items.remove(item);
            }
        }
    }
}

bool Creature::can_act() const {
    return is_alive() && !is(Unconscious) && !is(Frozen) && !is(Afraid) && !is(Inanimate);
}

bool Creature::is_spell_caster() const {
    return std::any_of(triggers.begin(), triggers.end(), [](const TriggerPtr& trigger) {
        return trigger->event() == Event::OnSkillUse &&
               std::any_of(trigger->statements.begin(), trigger->statements.end(),
                           [](const Statement& s) { return s.op() == Op::Sorcery; });
    });
}

int Creature::encounter_points() const {
    switch (level) {
        case 0:
        case 1: return 1;
        case 2:
        case 3:
        case 4:
        case 5: return level;
        case 6: return 10;
        case 7: return 15;
        case 8: return 20;
        case 9: return 30;
        default: return 75;
    }
}

void Creature::copy_from(const Creature& from) {
    name = from.name;
    comments = from.comments;
    race = from.race;
    flags = from.flags;
    status = from.status;
    eternium = from.eternium;
    pictures = from.picture();  // the portrait is lost
    face_left = from.face_left;
    face_top = from.face_top;
    for (int part = 0; part < 8; ++part) {
        auto& target_part = body[static_cast<std::size_t>(part)];
        target_part.resistance = from.body_resistance(part);
        target_part.type = from.body[static_cast<std::size_t>(part)].type;
    }
    resistance_bits = from.resistance_bits;
    strength = from.strength_now();  // the bonuses become permanent
    will = from.will_now();
    agility = from.agility_now();
    own_action_points = from.own_action_points;
    experience = from.experience;
    skill_points = from.skill_points;
    level = from.level;
    hp = from.hp;
    hp_max = from.hp_max;
    lunacy = from.lunacy;
    revelry = from.revelry;
    wrath = from.wrath;
    pride = from.pride;
    greed = from.greed;
    lust = from.lust;
    combat_action2 = from.combat_action2;
    move_sound = from.move_sound;
    die_sound = from.die_sound;
    attack_sound = from.attack_sound;
    hit_sound = from.hit_sound;
    constexpr int one_time_sounds = 0xF;
    sound_flags = (sound_flags & ~one_time_sounds) | (from.sound_flags & one_time_sounds);
    constexpr int known_families = 0x3FF;
    constexpr int known_sizes = 0x1F;
    family = (family & ~known_families) | (from.family & known_families);
    size = (size & ~known_sizes) | (from.size & known_sizes);
    items = renumbered_copy(from.items);
    current_conversation = from.current_conversation;
    triggers = renumbered_copy(from.triggers);
    conversations = numbered_copy(from.conversations);  // topics refer to them
    version = std::max(version, from.version);
    home = from.home;
    infos = from.infos;
}

// ------------------------------------------------------------------------------ The world

int Encounter::encounter_points() const {
    int points = 0;
    for (const CreaturePtr& creature : creatures) {
        points += creature->encounter_points();
    }
    for (const ItemPtr& item : items) {
        points += item->encounter_points();
    }
    return points;
}

void Encounter::copy_from(const Encounter& from) {
    name = from.name;
    first_entry = from.first_entry;
    second_entry = from.second_entry;
    wallpaper = from.wallpaper;
    flags = from.flags;
    chance_to_flee = from.chance_to_flee;
    parent_theme = from.parent_theme;
    classification = from.classification;
    regen_flags = from.regen_flags;
    triggers = renumbered_copy(from.triggers);
    creatures = renumbered_copy(from.creatures);
    items = renumbered_copy(from.items);
}

int Tile::movement_cost() const {
    const int code = movement_cost_code;
    if (code <= 9) {
        return code + 1;
    }
    if (code <= 13) {
        return (code - 8) * 10;
    }
    if (code <= 18) {
        return (code - 13) * 100;
    }
    if (code == 19) {
        return 1000;
    }
    return code <= 24 ? (code - 19) * 200 : 0;
}

void Tile::set_style(int new_style) {
    style = new_style;
    constexpr int up_left = 0x11;  // closed for legs and for eyes
    constexpr int up_right = 0x22;
    switch (new_style) {
        case 1: walls = up_left; break;             // a wall
        case 2: walls = up_left | up_right; break;  // the corner of two walls
        case 3:                                     // a floor
        case 4: walls = 0; break;                   // an arch
        case 5:                                     // a door
            walls = up_left;
            chance = 100;
            break;
        case 10: walls = up_right; break;  // an arch in a corner
        case 11: walls = 0xFF; break;      // a block
        default: break;
    }
}

void Tile::copy_from(const Tile& from) {
    name = from.name;
    picture_index = from.picture_index;
    walls = from.walls;
    style = from.style;
    key = from.key;
    chance = from.chance;
    swap_tile = from.swap_tile;
    tile_set = from.tile_set;
}

Map::Map() {
    for (std::size_t i = 0; i < runes.size(); ++i) {
        runes[i] = i % 4 == 0 ? 1 : i % 4 == 3 ? 3 : 2;
    }
    top = -3;
    cells_.resize(32 * 32);
}

void Map::resize(int last_x, int last_y) {
    std::vector<Cell> cells(static_cast<std::size_t>(last_x + 1) *
                            static_cast<std::size_t>(last_y + 1));
    for (int x = 0; x <= std::min(last_x, last_x_); ++x) {
        for (int y = 0; y <= std::min(last_y, last_y_); ++y) {
            cells[static_cast<std::size_t>(x) * static_cast<std::size_t>(last_y + 1) +
                  static_cast<std::size_t>(y)] = at(x, y);
        }
    }
    cells_ = std::move(cells);
    last_x_ = last_x;
    last_y_ = last_y;
}

void Map::reveal(int x, int y) {
    if (contains(x, y)) {
        at(x, y).set(Cell::Hidden, false);
    }
}

template <class Check>
bool Map::any_layer(int x, int y, int side, Check check) const {
    const Cell& cell = at(x, y);
    const auto layer = [&](int number, bool flipped) {
        const auto tile = tiles.find(number);
        // A mirrored tile swaps left and right: 0 with 1, 2 with 3.
        return tile && check(*tile, flipped ? side ^ 1 : side);
    };
    return layer(cell.top, cell.is(Cell::FlipTop)) ||
           layer(cell.middle, cell.is(Cell::FlipMiddle)) ||
           layer(cell.bottom, cell.is(Cell::FlipBottom));
}

Point Map::neighbour(int x, int y, int side) {
    switch (side) {
        case 0: return {x, y - 1};
        case 1: return {x + 1, y};
        case 2: return {x - 1, y};
        default: return {x, y + 1};
    }
}

template <class Check>
bool Map::is_closed(int x, int y, int side, Check check) const {
    const Point next = neighbour(x, y, side);
    return any_layer(x, y, side, check) || !contains(next.x, next.y) ||
           at(next.x, next.y).is_empty() || any_layer(next.x, next.y, 3 - side, check);
}

bool Map::blocks_way(int x, int y, int side) const {
    return is_closed(x, y, side,
                     [](const Tile& tile, int tile_side) { return tile.blocks_way(tile_side); });
}

bool Map::has_wall(int x, int y, int side) const {
    return is_closed(x, y, side, [](const Tile& tile, int tile_side) {
        return !tile.is_door() && tile.blocks_way(tile_side);
    });
}

bool Map::blocks_view(int x, int y, int side) const {
    const auto opaque = [](const Tile& tile, int tile_side) { return tile.blocks_view(tile_side); };
    const Point next = neighbour(x, y, side);
    return contains(next.x, next.y) &&
           (any_layer(x, y, side, opaque) || any_layer(next.x, next.y, 3 - side, opaque));
}

int Map::movement_cost(int x, int y) const {
    if (!contains(x, y)) {
        return 0;
    }
    int cost = 0;
    int layers = 0;
    for (const int number : {at(x, y).top, at(x, y).middle, at(x, y).bottom}) {
        if (const auto tile = tiles.find(number)) {
            cost += tile->movement_cost();
            ++layers;
        }
    }
    return layers > 0 ? cost / layers : 0;
}

std::shared_ptr<Encounter> Map::encounter_at(int x, int y) const {
    return contains(x, y) && at(x, y).encounter > 0 ? encounters.find(at(x, y).encounter) : nullptr;
}

int Map::encounter_points() const {
    int points = 0;
    for (const auto& encounter : encounters) {
        points += encounter->encounter_points();
    }
    return points;
}

}  // namespace ors::core
