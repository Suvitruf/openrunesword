// Formulas of the rules.
#include "core/model/model.h"
#include "core/model/names.h"
#include "core/ruleset.h"

#include <doctest/doctest.h>

#include <array>
#include <cstddef>

using namespace ors::core;

namespace {

ItemPtr add_item(Creature& creature, std::string name, ItemFamily family) {
    const ItemPtr item = creature.items.add();
    item->name = std::move(name);
    item->family = static_cast<int>(family);
    return item;
}

ItemPtr add_coins(Creature& creature, int count, int value) {
    const ItemPtr item = add_item(creature, "Coin", ItemFamily::Money);
    item->count = count;
    item->value = value;
    item->own_weight = count;
    return item;
}

}  // namespace

TEST_CASE("New objects get the next free number and a name") {
    Collection<Item> items;
    CHECK(items.add()->name == "Item1");
    const ItemPtr second = items.add();
    CHECK(items.add()->index == 3);
    CHECK(items.remove(second));
    CHECK_FALSE(items.remove(second));
    CHECK(items.add()->index == 4);
    CHECK(items.find(2) == nullptr);
    CHECK(items.find(4)->name == "Item4");

    const auto before = std::make_shared<Item>();
    items.insert_before(items[0], before);
    CHECK(items[0] == before);
    CHECK(before->index == 5);
}

TEST_CASE("A copy of a list has its own objects") {
    Creature creature;
    add_item(creature, "Rope", ItemFamily::None);
    const Creature copy = creature;
    creature.items[0]->name = "Knot";
    CHECK(copy.items[0]->name == "Rope");
}

TEST_CASE("A stack has a count in its name") {
    Item torch;
    torch.name = "Torch";
    CHECK(torch.title() == "Torch");
    torch.count = 3;
    CHECK(torch.title() == "3 Torchs");
}

TEST_CASE("Damage dice are packed into one number") {
    const auto check = [](int code, int count, int sides, int bonus) {
        const Dice dice = Dice::from_code(code);
        CHECK(dice.count == count);
        CHECK(dice.sides == sides);
        CHECK(dice.bonus == bonus);
    };
    check(0, 1, 4, 0);
    check(4, 5, 4, 0);
    check(5, 1, 6, 0);
    check(24, 5, 12, 0);
    check(25, 1, 4, 1);
}

TEST_CASE("Strength, agility and level give weight, action points and the price of a step") {
    Creature creature;
    creature.strength = 12;
    creature.agility = 17;
    creature.will = 10;
    creature.level = 2;
    CHECK(creature.weight_max() == 180);
    CHECK(creature.action_points_max() == 15);
    CHECK(creature.movement_cost({}) == 3);
    CHECK(creature.attack_bonus() == 2);
    creature.agility = 8;
    CHECK(creature.attack_bonus() == 0);  // Fix(-2 / 3)
    CHECK(creature.movement_cost({}) == 5);
    creature.agility_bonus = 30;
    CHECK(creature.movement_cost({}) == 1);

    const ItemPtr load = add_item(creature, "Anvil", ItemFamily::None);
    load->own_weight = 172;
    CHECK(creature.movement_cost({}) == 3);
    load->own_weight = 171;
    CHECK(creature.movement_cost({}) == 1);
}

TEST_CASE("The rules of 2.6.4: bulk is a burden too, and a heavy one makes steps longer") {
    const Ruleset rules = community_rules();
    Creature creature;
    creature.strength = 10;
    creature.agility = 10;
    CHECK(creature.bulk_max({}) == 100);
    CHECK(creature.bulk_max(rules) == 80);
    CHECK(creature.movement_cost(rules) == 4);

    const ItemPtr load = add_item(creature, "Feathers", ItemFamily::None);
    load->own_bulk = 61;  // 76 %
    CHECK(creature.movement_cost(rules) == 6);
    CHECK(creature.movement_cost({}) == 4);
    load->own_bulk = 73;  // 91 %
    CHECK(creature.movement_cost(rules) == 10);
    load->own_bulk = 0;
    load->own_weight = 113;  // 75.3 %
    CHECK(creature.movement_cost(rules) == 6);
    CHECK(creature.movement_cost({}) == 4);
}

TEST_CASE("The rules of 2.6.4: things have sizes and levels") {
    Item item;
    CHECK(item.fits_everybody());
    CHECK(item.size() == BodySize::Medium);
    CHECK(item.min_level() == 0);
    item.wear_types = Item::OneHand | Item::ready_bit | 0x100;
    CHECK_FALSE(item.fits_everybody());
    CHECK(item.size() == BodySize::Huge);
    item.wear_types |= 0x200;
    CHECK(item.fits_everybody());
    CHECK(item.size() == BodySize::Huge);
    item.set_size(BodySize::Tiny);
    CHECK_FALSE(item.fits_everybody());
    CHECK(item.size() == BodySize::Tiny);
    CHECK(item.wear_type() == Item::OneHand);
    CHECK(item.is_ready());

    item.set_examined(true);
    item.set_min_level(3);
    CHECK(item.level_bits == 7);
    CHECK(item.is_examined());
    CHECK(item.min_level() == 3);

    Creature creature;
    CHECK(creature.body_size() == BodySize::Medium);  // nobody has said it
    creature.size = 1;
    CHECK(creature.body_size() == BodySize::Tiny);
    creature.size = 2 | 8;
    CHECK(creature.body_size() == BodySize::Large);
}

TEST_CASE("A number stays at the end of the name of a pile") {
    Item item;
    item.name = "Mineral nodule 1";
    CHECK(item.title() == "Mineral nodule 1");
    item.count = 3;
    CHECK(item.title() == "3 Mineral nodules 1");
    item.name = "Torch";
    CHECK(item.title() == "3 Torchs");
    item.name = "7";
    CHECK(item.title() == "3 7s");
}

TEST_CASE("Worn armor costs action points, a weapon in hand does not") {
    Creature creature;
    const int bare = creature.action_points_max();
    const ItemPtr armor = add_item(creature, "Mail", ItemFamily::Armor);
    armor->stored_action_points = 4;
    const ItemPtr sword = add_item(creature, "Sword", ItemFamily::Weapon);
    sword->set_wear_type(Item::OneHand);
    CHECK(creature.action_points_max() == bare);
    armor->set_ready(true);
    sword->set_ready(true);
    CHECK(creature.action_points_max() == bare - 4);
    CHECK(creature.item_in_hand() == sword);
}

TEST_CASE("Defense depends on size, wounds and worn items") {
    Creature creature;
    creature.hp = creature.hp_max = 20;
    CHECK(creature.defense() == 13);
    creature.size = 1;  // tiny
    CHECK(creature.defense() == 17);
    creature.size = 16;  // huge
    CHECK(creature.defense() == 9);
    creature.size = 0;
    creature.hp = 10;  // 3 * 1/2 rounds to 2
    CHECK(creature.defense() == 12);
    const ItemPtr shield = add_item(creature, "Shield", ItemFamily::Armor);
    shield->defense = 5;
    CHECK(creature.defense() == 12);
    shield->set_ready(true);
    CHECK(creature.defense() == 17);
    creature.set_defense_bonus(-40);
    CHECK(creature.defense() == 1);
}

TEST_CASE("Reading a bonus adds agility and size, writing does not take them away") {
    Creature creature;
    creature.agility = 16;
    creature.set_attack_bonus(creature.attack_bonus() + 1);
    CHECK(creature.attack_bonus() == 5);  // 2 + 1 + 2
}

TEST_CASE("Magic is limited with will and 250") {
    Creature creature;
    creature.will = 10;
    creature.set_eternium(100, {});
    CHECK(creature.eternium == 40);
    creature.set_eternium(-5, {});
    CHECK(creature.eternium == 0);
    creature.level = 3;
    creature.extra_eternium = 5;
    CHECK(creature.eternium_max({}) == 40);
    CHECK(creature.eternium_max(community_rules()) == 48);
    creature.will = 100;
    CHECK(creature.eternium_max({}) == 250);
    CHECK(creature.eternium_max(community_rules()) == 250);
}

TEST_CASE("Protection from damage is packed into bits") {
    Creature creature;
    creature.set_resistance_type_bonus(3, 5);
    creature.set_resistance_type_bonus(0, 11);
    creature.set_resistance_type_bonus(7, 12);
    CHECK(creature.resistance_type_bonus(3) == 5);
    CHECK(creature.damage_resistance(4) == 50);
    CHECK(creature.damage_resistance(1) == -100);
    CHECK(creature.damage_resistance(8) == -200);
    CHECK(creature.damage_resistance(0) == 0);

    const ItemPtr cloak = add_item(creature, "Cloak", ItemFamily::Armor);
    cloak->set_resistance_type(4);
    cloak->set_resistance_bonus(3);
    CHECK(creature.damage_resistance(4) == 50);
    cloak->set_ready(true);
    CHECK(creature.damage_resistance(4) == 80);
}

TEST_CASE("The common protection bonus counts twice") {
    Creature creature;
    creature.body[2].resistance = 10;
    creature.resistance_bonus[0] = 5;
    CHECK(creature.body_resistance(2) == 15);
    CHECK(creature.body_resistance_with_armor(2) == 20);

    const ItemPtr helm = add_item(creature, "Helm", ItemFamily::Armor);
    helm->set_wear_type(Item::Helm);
    helm->resistance = 7;
    helm->set_ready(true);
    CHECK(creature.body_resistance_with_armor(2) == 20);
    CHECK(creature.body_resistance_with_armor(6) == 17);
}

TEST_CASE("A bow takes arrows from worn items, then from the others") {
    Creature creature;
    const ItemPtr spare = add_item(creature, "Arrow", ItemFamily::Ammo);
    spare->set_shoot_type(1);
    const ItemPtr quiver = add_item(creature, "Quiver", ItemFamily::Armor);
    const ItemPtr arrows = quiver->items.add();
    arrows->name = "Arrow";
    arrows->family = static_cast<int>(ItemFamily::Ammo);
    arrows->set_shoot_type(1);
    arrows->count = 2;
    arrows->own_bulk = 5;

    CHECK(creature.ammo()->name == "Hand");
    const ItemPtr bow = add_item(creature, "Bow", ItemFamily::Shooter);
    bow->set_shoot_type(1);
    bow->set_wear_type(Item::TwoHands);
    bow->set_ready(true);
    CHECK(creature.ammo() == spare);
    quiver->set_ready(true);
    CHECK(creature.ammo() == arrows);

    creature.use_ammo();
    CHECK(arrows->count == 1);
    CHECK(arrows->own_bulk == 3);
    creature.use_ammo();
    CHECK(quiver->items.empty());
    creature.use_ammo();
    CHECK_FALSE(creature.items.contains(spare));
    CHECK(creature.ammo() == bow);
}

TEST_CASE("Only the living and the free can act") {
    Creature creature;
    creature.hp = creature.hp_max = 5;
    CHECK(creature.can_act());
    creature.hp = 0;
    CHECK_FALSE(creature.can_act());
    creature.hp = 5;
    for (const auto trouble :
         {Creature::Unconscious, Creature::Frozen, Creature::Afraid, Creature::Inanimate}) {
        creature.set(trouble, true);
        CHECK_FALSE(creature.can_act());
        creature.set(trouble, false);
    }
    CHECK(creature.can_act());
}

TEST_CASE("Who has a skill of sorcery is a caster") {
    Creature creature;
    const TriggerPtr trigger = creature.triggers.add();
    trigger->type = static_cast<int>(Event::OnSkillUse);
    CHECK_FALSE(creature.is_spell_caster());
    Statement statement;
    statement.kind = static_cast<int>(Op::Sorcery);
    trigger->statements.push_back(statement);
    CHECK(creature.is_spell_caster());
    trigger->type = static_cast<int>(Event::OnCast);
    CHECK_FALSE(creature.is_spell_caster());
}

TEST_CASE("Strong creatures and good things are worth more experience") {
    Creature creature;
    const std::array<int, 12> points{1, 1, 2, 3, 4, 5, 10, 15, 20, 30, 75, 75};
    for (std::size_t level = 0; level < points.size(); ++level) {
        CAPTURE(level);
        creature.level = static_cast<int>(level);
        CHECK(creature.encounter_points() == points[level]);
    }
    Item item;
    item.value = 40;
    CHECK(item.encounter_points() == 40);
    item.triggers.add()->statements.resize(3);
    item.triggers.add()->statements.resize(2);
    CHECK(item.encounter_points() == 40 + 5 * 5);

    Encounter encounter;
    encounter.creatures.add()->level = 6;
    encounter.items.add()->value = 7;
    CHECK(encounter.encounter_points() == 17);
}

TEST_CASE("Weapons limit the distance") {
    Item weapon;
    struct Range {
        int type, nearest, farthest;
    };
    for (const Range& range : {Range{0, 1, 1}, Range{1, 1, 2}, Range{2, 3, 50}, Range{3, 1, 1}}) {
        CAPTURE(range.type);
        weapon.shoot_types = 0xFC | range.type;  // other bits do not matter
        CHECK(weapon.min_range({}) == range.nearest);
        CHECK(weapon.max_range({}) == range.farthest);
    }
    const Ruleset rules = community_rules();
    for (const Range& range : {Range{0, 1, 1}, Range{1, 2, 4}, Range{2, 4, 50}, Range{3, 1, 1}}) {
        CAPTURE(range.type);
        weapon.shoot_types = range.type;
        CHECK(weapon.min_range(rules) == range.nearest);
        CHECK(weapon.max_range(rules) == range.farthest);
    }
}

TEST_CASE("Money is added to one pile and taken once from all of them") {
    Creature creature;
    creature.set_money(25, {});
    REQUIRE(creature.items.size() == 1);
    const ItemPtr coins = creature.items[0];
    CHECK(coins->title() == "25 Gold Coins");
    creature.set_money(30, {});
    CHECK(coins->count == 30);
    CHECK(creature.weight() == 0);
    CHECK(creature.bulk() == 0);

    add_coins(creature, 10, 100);  // each is worth ten
    CHECK(creature.money() == 130);
    creature.set_money(80, {});
    CHECK(creature.money() == 80);
    REQUIRE(creature.items.size() == 1);
    CHECK(creature.items[0]->count == 8);
    creature.set_money(0, {});
    CHECK(creature.items.empty());
}

TEST_CASE("A copy of a creature loses the portrait and keeps the bonuses") {
    Creature creature;
    creature.pictures = "orc.bmp|orc_face.bmp";
    creature.strength_bonus = 3;
    creature.version = 5;
    creature.map_x = 7;
    creature.items.add_with_index(9)->name = "Club";
    CHECK(creature.portrait() == "orc_face.bmp");

    Creature copy;
    copy.copy_from(creature);
    CHECK(copy.pictures == "orc.bmp");
    CHECK(copy.strength == 13);
    CHECK(copy.map_x == 0);
    REQUIRE(copy.items.size() == 1);
    CHECK(copy.items[0]->index == 1);
    CHECK(copy.items[0]->name == "Club");
}

TEST_CASE("A creature has three pictures in one string") {
    Creature creature;
    creature.set_picture(" wolf.bmp ");
    CHECK(creature.pictures == "wolf.bmp");
    CHECK(creature.portrait().empty());
    CHECK(creature.corpse() == "bones.bmp");
    creature.set_portrait("face.bmp");
    CHECK(creature.pictures == "wolf.bmp|face.bmp");
    CHECK(creature.corpse() == "bones.bmp");
    creature.set_corpse("fur.bmp");
    CHECK(creature.pictures == "wolf.bmp|face.bmp|fur.bmp");
    creature.set_portrait("");
    CHECK(creature.pictures == "wolf.bmp||fur.bmp");
    creature.set_picture("fox.bmp");
    CHECK(creature.picture() == "fox.bmp");
    CHECK(creature.portrait().empty());
    CHECK(creature.corpse() == "fur.bmp");
    creature.set_corpse("");
    CHECK(creature.pictures == "fox.bmp");
}

TEST_CASE("Scripts know the names of all parts of a body") {
    CHECK(body_part_name(0) == "Wing");
    CHECK(body_part_name(10) == "Neck");
    CHECK(body_part_name(24) == "Hull");  // ships and trees are only in 2.6.x
    CHECK(body_part_name(43) == "Lianes");
    CHECK(body_part_name(44) == "<Undefined>");
}

TEST_CASE("A copy of a creature knows the same conversations") {
    Creature creature;
    creature.conversations.add_with_index(2)->name = "Gossip";
    const auto quest = creature.conversations.add_with_index(6);
    quest->name = "Quest";
    creature.current_conversation = quest->index;
    quest->topics.add_with_index(1)->say = "Goodbye";
    const auto secret = quest->topics.add_with_index(5);
    secret->say = "What about the murder?";
    secret->factoids.add()->text = "murder";
    const auto rumour = quest->topics.add_with_index(3);
    rumour->action = static_cast<int>(Topic::Action::AddTopic);
    rumour->action_ref = secret->index;

    Creature copy;
    copy.copy_from(creature);
    const auto same = copy.conversations.find(copy.current_conversation);
    REQUIRE(same);
    CHECK(same->name == "Quest");
    REQUIRE(same->topics.size() == 3);
    const auto next = same->topics.find(same->topics[2]->action_ref);
    REQUIRE(next);
    CHECK(next->say == "What about the murder?");
    REQUIRE(next->factoids.size() == 1);
    CHECK(next->factoids[0]->text == "murder");
}

TEST_CASE("A wall stands on either side of a border") {
    Map map;
    map.resize(2, 1);
    const auto floor = map.tiles.add();
    const auto wall = map.tiles.add();
    wall->walls = 0x1;  // up-left
    for (int x = 0; x <= 2; ++x) {
        map.at(x, 0).bottom = floor->index;
        map.at(x, 1).bottom = floor->index;
    }
    map.at(1, 1).middle = wall->index;
    CHECK(map.blocks_way(1, 1, 0));
    CHECK(map.blocks_way(1, 0, 3));
    CHECK_FALSE(map.blocks_way(1, 1, 1));
    CHECK_FALSE(map.blocks_way(1, 1, 2));
    CHECK(map.blocks_way(1, 1, 3));  // the edge of the map

    map.at(1, 1).set(Cell::FlipMiddle, true);
    CHECK_FALSE(map.blocks_way(1, 1, 0));
    CHECK(map.blocks_way(1, 1, 1));
    CHECK(map.blocks_way(2, 1, 2));

    CHECK_FALSE(map.blocks_view(1, 1, 1));
    wall->walls = 0x10;
    CHECK(map.blocks_view(1, 1, 1));
    CHECK_FALSE(map.blocks_view(1, 1, 3));  // nothing hides the edge

    map.at(0, 0) = Cell{};
    CHECK(map.blocks_way(1, 0, 2));  // an empty cell
}

TEST_CASE("The price of a cell is the average of its layers") {
    Map map;
    const auto road = map.tiles.add();
    const auto swamp = map.tiles.add();
    swamp->movement_cost_code = 10;
    CHECK(road->movement_cost() == 1);
    CHECK(swamp->movement_cost() == 20);
    map.at(3, 4).bottom = road->index;
    CHECK(map.movement_cost(3, 4) == 1);
    map.at(3, 4).top = swamp->index;
    CHECK(map.movement_cost(3, 4) == 10);
    CHECK(map.movement_cost(-1, 4) == 0);
}
