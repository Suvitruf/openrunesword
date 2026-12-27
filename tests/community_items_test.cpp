// Things by the rules of 2.6.4: levels, sizes, bonuses that nobody knows, food, examining and
// doors.
#include <doctest/doctest.h>

#include <algorithm>
#include <array>
#include <memory>
#include <set>
#include <string>
#include <utility>
#include <vector>

#include "arena.h"
#include "core/game/combat.h"
#include "core/game/doors.h"
#include "core/game/examine.h"
#include "core/game/food.h"
#include "core/game/gear.h"
#include "core/game/inventory.h"
#include "core/game/items.h"
#include "core/game/turn.h"

using namespace ors::core;
using namespace ors::tests;

namespace {

using Buttons = std::vector<Button>;

/// Borak and Nira are of level 1, they have an agility of 10 and can carry 80 of the bulk.
struct Household : Camp {
    Household() {
        game.rules = community_rules();
        for (const auto& member : {borak, nira}) {
            member->level = 1;
            member->agility = member->strength = member->will = 10;
        }
    }

    static ItemPtr add(Collection<Item>& items, const char* name, int bulk = 1) {
        const auto item = items.add();
        item->name = name;
        item->own_weight = 1;
        item->own_bulk = bulk;
        return item;
    }
    static ItemPtr add_chest(Collection<Item>& items, int capacity = 50) {
        const auto chest = add(items, "Chest", 5);
        chest->capacity = capacity;
        return chest;
    }
    ItemPtr add_shield(int defense = 0, int level = 0) const {
        const auto shield = add(borak->items, "Shield", 4);
        shield->family = static_cast<int>(ItemFamily::Armor);
        shield->set_wear_type(Item::Shield);
        shield->defense = defense;
        shield->set_min_level(level);
        return shield;
    }
    ItemPtr add_sword(int attack = 0, int damage = 0, int level = 0) const {
        const auto sword = add(borak->items, "Sword", 3);
        sword->family = static_cast<int>(ItemFamily::Weapon);
        sword->set_wear_type(Item::OneHand);
        sword->damage = 1;
        sword->attack_bonus = attack;
        sword->damage_bonus = damage;
        sword->set_min_level(level);
        return sword;
    }
    ItemPtr add_food(int taste, int level = 0, int dice = 1) const {
        const auto food = add(borak->items, "Soup");
        food->family = static_cast<int>(ItemFamily::Food);
        food->set_damage_type(taste);
        food->set_min_level(level);
        food->damage = dice;
        return food;
    }

    bool move(const ItemPtr& item, ItemList from, ItemList to, const ItemPtr& onto = nullptr,
              const ItemPtr& container = nullptr) {
        host.clear();
        return run(move_item(game, {.item = item,
                                    .from = from,
                                    .to = to,
                                    .owner = borak,
                                    .receiver = to == ItemList::Friend ? nira : borak,
                                    .container = container,
                                    .onto = onto}));
    }
    bool wear(const ItemPtr& item) {
        host.clear();
        return run(ready_item(game, borak, item));
    }
    void use(const ItemPtr& item) {
        host.clear();
        run(use_item(game, item));
    }
    /// True if a container opens.
    bool examine(const ItemPtr& item, bool can_use = false) {
        host.clear();
        return run(examine_item(game, item, can_use));
    }
    /// The last thing that the player has read.
    std::string said() const { return host.dialogs.empty() ? "" : host.dialogs.back().text.text; }
    /// Everything that the last window tells.
    Names description() const {
        REQUIRE(!host.dialogs.empty());
        const Dialog& dialog = host.dialogs.back();
        Names lines{dialog.text.text};
        for (const Message& note : dialog.notes) {
            lines.push_back(note.text);
        }
        return lines;
    }
};

void set_locked(Item& item, int keys) {
    item.family = static_cast<int>(ItemFamily::Locked);
    item.flags = keys;
}

}  // namespace

TEST_CASE("Things of 2.6.4 are for a certain level") {
    Household home;
    const auto shield = home.add_shield(0, 3);
    CHECK_FALSE(home.wear(shield));
    CHECK(home.said() == "equip.no_experience");
    CHECK_FALSE(shield->is_ready());
    home.borak->level = 3;
    CHECK(home.wear(shield));
    CHECK(home.host.dialogs.empty());

    // In 2004 nobody looked at the number, and monsters never did.
    home.borak->level = 1;
    shield->set_ready(false);
    home.game.rules = {};
    CHECK(home.wear(shield));
    shield->set_ready(false);
    home.game.rules = community_rules();
    home.borak->set(Creature::DmControlled, true);
    home.borak->set(Creature::Friendly, true);
    CHECK_FALSE(home.wear(shield));  // a friend is no monster
    home.borak->set(Creature::Friendly, false);
    CHECK(home.wear(shield));
}

TEST_CASE("Things of 2.6.4 are for a certain size") {
    Household home;
    const auto shield = home.add_shield();
    const auto try_on = [&](std::optional<BodySize> size) {
        shield->set_ready(false);
        if (size) {
            shield->set_size(*size);
        }
        return home.wear(shield) ? "" : home.said();
    };
    CHECK(try_on({}).empty());                             // it has no size, so it is for everybody
    REQUIRE(home.borak->body_size() == BodySize::Medium);  // neither has the hero, he is medium
    CHECK(try_on(BodySize::Tiny) == "equip.too_small");
    CHECK(try_on(BodySize::Small) == "equip.too_small");
    CHECK(try_on(BodySize::Medium).empty());
    CHECK(try_on(BodySize::Large) == "equip.too_big");
    home.borak->size = 1 << 3;
    CHECK(try_on(BodySize::Large).empty());
    CHECK(try_on(BodySize::Medium) == "equip.too_small");

    constexpr int for_everybody = 512;
    shield->wear_types |= for_everybody;
    CHECK(home.wear(shield));
}

TEST_CASE("The player does not see bonuses that nobody has discovered") {
    Household home;
    const Ruleset& rules = home.game.rules;
    const int attack = known_attack(*home.borak, rules);
    const int defense = known_defense(*home.borak, rules);
    const auto shield = home.add_shield(/*defense=*/2, /*level=*/1);
    const auto sword = home.add_sword(/*attack=*/3, /*damage=*/-1, /*level=*/1);
    REQUIRE(home.wear(shield));
    REQUIRE(home.wear(sword));

    CHECK(home.borak->defense() == defense + 2);
    CHECK(known_defense(*home.borak, rules) == defense);
    CHECK(known_attack(*home.borak, rules) == attack);
    CHECK(hidden_bonuses(*home.borak, rules).damage == -1);

    // The more experience, the smaller is what stays unknown.
    home.borak->level = 2;
    CHECK(hidden_bonuses(*home.borak, rules).damage == 0);
    CHECK(known_defense(*home.borak, rules) == defense);
    home.borak->level = 3;
    CHECK(known_defense(*home.borak, rules) == defense + 2);
    CHECK(known_attack(*home.borak, rules) == attack);
    home.borak->level = 4;
    CHECK(known_attack(*home.borak, rules) == attack + 3);

    // Somebody else has told the hero.
    home.borak->level = 1;
    sword->set_examined(true);
    CHECK(known_attack(*home.borak, rules) == attack + 3);
    CHECK(known_defense(*home.borak, rules) == defense);
    CHECK(known_defense(*home.borak, Ruleset{}) == defense + 2);
}

TEST_CASE("Somebody wonders when a hidden bonus decides") {
    Arena arena;
    arena.game.rules = community_rules();
    arena.game.options.overswing = false;
    const auto sword = arm(arena.borak, ItemFamily::Weapon);
    sword->set_min_level(5);
    const auto club = arm(arena.goblin, ItemFamily::Weapon);
    club->set_min_level(5);
    club->attack_bonus = 100;  // the goblin always hits, and nobody has to explain that
    const auto add_ring = [](const CreaturePtr& creature) {
        const auto ring = creature->items.add();
        ring->name = "Ring";
        ring->family = static_cast<int>(ItemFamily::Armor);
        ring->set_wear_type(Item::Ring);
        ring->set_min_level(5);
        ring->set_ready(true);
        return ring;
    };
    const auto ring_of_borak = add_ring(arena.borak);
    const auto ring_of_goblin = add_ring(arena.goblin);
    arena.start();
    arena.spread();

    const auto strike = [&](const CreaturePtr& attacker, const CreaturePtr& target, int bonus) {
        attacker->set_action_points(100);
        arena.put(attacker, 5, 5);
        arena.put(target, 6, 5);
        arena.give_turn(attacker);
        arena.game.globals.creature_target = target;
        run(roll_attack(arena.game, 0, bonus));
        return arena.lines(attacker);
    };
    CHECK(strike(arena.borak, arena.goblin, 100).empty());
    CHECK(strike(arena.borak, arena.goblin, -100).empty());

    ring_of_goblin->defense = 500;
    CHECK(strike(arena.borak, arena.goblin, 100) == Names{"battle.should_have_hit"});
    ring_of_goblin->set_examined(true);
    CHECK(strike(arena.borak, arena.goblin, 100).empty());
    ring_of_goblin->defense = 0;

    // The bonus of the weapon is a part of the blow, see attack().
    sword->attack_bonus = 100;
    CHECK(strike(arena.borak, arena.goblin, 90) == Names{"battle.lucky_hit"});
    sword->set_examined(true);
    CHECK(strike(arena.borak, arena.goblin, 90).empty());

    CHECK(strike(arena.goblin, arena.borak, 100).empty());
    ring_of_borak->defense = 500;
    CHECK(strike(arena.goblin, arena.borak, 100) == Names{"battle.lucky_me"});

    arena.game.rules = {};
    CHECK(strike(arena.goblin, arena.borak, 100).empty());
}

TEST_CASE("The player reads about the damage without what it does not know") {
    Arena arena;
    arena.game.rules = community_rules();
    arena.orc->hp = arena.orc->hp_max = 10000;
    const auto sword = arm(arena.borak, ItemFamily::Weapon);
    sword->damage_bonus = 40;
    arena.start();
    arena.give_turn(arena.borak);
    const auto damage = [&] {
        arena.give_turn(arena.borak);
        arena.game.globals.creature_target = arena.orc;
        arena.game.globals.attack_roll = 0;
        arena.game.globals.damage_roll = 0;
        const int lost = run(roll_damage(
            arena.game, {.dice = {}, .number = [] { return 100; }, .check_armor = false}));
        const Message line = arena.game.battle->find(arena.borak)->lines.back();
        CHECK(line.text == "combat.hit");
        return lost - std::get<std::int64_t>(line.values.at(0).value);
    };
    CHECK(damage() == 40);
    sword->set_examined(true);
    CHECK(damage() == 0);
}

TEST_CASE("The bag of 2.6.4 needs room for what one takes off") {
    Household home;
    const auto shield = home.add_shield();
    REQUIRE(home.wear(shield));
    const auto wool = home.add(home.borak->items, "Wool", 200);
    CHECK_FALSE(home.move(shield, ItemList::Worn, ItemList::Bag));
    CHECK(home.said() == "item.too_bulky");
    CHECK(shield->is_ready());
    // It leaves the hero, then no room is necessary.
    CHECK(home.move(shield, ItemList::Worn, ItemList::Ground));
    CHECK(home.encounter->items.size() == 1);

    // Monsters throw away what they cannot use, nobody reads about it.
    const auto bow = arm(home.goblin, ItemFamily::Shooter);
    home.add(home.goblin->items, "Rock", 1000);
    CHECK(run(drop_item(home.game, home.goblin, bow)));
    CHECK(home.host.dialogs.empty());
}

TEST_CASE("In 2.6.4 a friend has limits, and one's own hands have none") {
    Household home;
    const auto anvil = home.add(home.encounter->items, "Anvil");
    anvil->own_weight = 5000;
    CHECK(home.move(anvil, ItemList::Ground, ItemList::Bag));
    REQUIRE(home.borak->items.size() == 1);
    CHECK(home.borak->is_loaded(0.9, home.game.rules));
    CHECK_FALSE(home.move(home.borak->items[0], ItemList::Bag, ItemList::Friend));
    CHECK(home.said() == "item.too_heavy");
    home.borak->items[0]->own_weight = 1;
    home.borak->items[0]->own_bulk = 81;
    CHECK_FALSE(home.move(home.borak->items[0], ItemList::Bag, ItemList::Friend));
    CHECK(home.said() == "item.too_bulky");
    home.borak->items[0]->own_bulk = 80;
    CHECK(home.move(home.borak->items[0], ItemList::Bag, ItemList::Friend));

    home.nira->hp = 0;
    const auto coin = home.add(home.borak->items, "Coin");
    CHECK_FALSE(home.move(coin, ItemList::Bag, ItemList::Friend));
    CHECK(home.said() == "item.dead_cannot_take");
    home.game.rules = {};
    CHECK(home.move(coin, ItemList::Bag, ItemList::Friend));
}

TEST_CASE("Containers of 2.6.4 are for things of their size") {
    Household home;
    const auto chest = home.add_chest(home.encounter->items);
    chest->set_size(BodySize::Medium);
    const auto spear = home.add(home.borak->items, "Spear", 10);
    spear->set_size(BodySize::Large);
    const auto put = [&] { return home.move(spear, ItemList::Bag, ItemList::Ground, chest); };
    CHECK_FALSE(put());
    CHECK(home.said() == "item.too_big");
    home.game.rules = {};
    chest->capacity = 9;
    CHECK_FALSE(put());
    CHECK(home.said() == "item.does_not_fit");
    home.game.rules = community_rules();
    spear->set_size(BodySize::Small);
    CHECK_FALSE(put());
    CHECK(home.said() == "item.does_not_fit");

    // The same if it is open.
    const auto put_inside = [&](const ItemPtr& onto = nullptr) {
        return home.move(spear, ItemList::Bag, ItemList::Container, onto, chest);
    };
    CHECK_FALSE(put_inside());
    CHECK(home.said() == "item.does_not_fit");
    spear->set_size(BodySize::Huge);
    CHECK_FALSE(put_inside());
    CHECK(home.said() == "item.too_big");
    spear->set_size(BodySize::Tiny);
    chest->capacity = 10;
    CHECK(put_inside());
    REQUIRE(chest->items.size() == 1);

    // What lies inside can change its place there, although the chest is full.
    const auto pouch = home.add_chest(chest->items, 10);
    pouch->set_size(BodySize::Tiny);
    CHECK(home.move(chest->items[0], ItemList::Container, ItemList::Container, pouch, chest));
    CHECK(pouch->items.size() == 1);

    // Something that is no container never refuses a thing, and in 2004 an open one did not either.
    const auto needle = home.add(home.encounter->items, "Needle");
    needle->set_size(BodySize::Tiny);
    const auto bench = home.add(home.borak->items, "Bench", 60);
    bench->set_size(BodySize::Huge);
    CHECK(home.move(bench, ItemList::Bag, ItemList::Ground, needle));
    CHECK(home.host.dialogs.empty());
    home.game.rules = {};
    const auto table = home.add(home.borak->items, "Table", 60);
    CHECK(home.move(table, ItemList::Bag, ItemList::Container, nullptr, chest));
}

TEST_CASE("Coins make one pile, however they are written") {
    Household home;
    const auto add_pile = [&](const char* name, ItemFamily family) {
        const auto pile = home.add(home.borak->items, name);
        pile->family = static_cast<int>(family);
        pile->set(Item::CanCombine, true);
        pile->count = 5;
        return pile;
    };
    const auto coins = add_pile("Gold Coin", ItemFamily::Money);
    const auto arrows = add_pile("Fire Arrow", ItemFamily::Ammo);
    Item found = *coins;
    found.name = "Gold coin";
    CHECK(add_to_pile(home.borak->items, found) == coins);
    CHECK(coins->count == 10);
    found = *arrows;
    found.name = "Fire arrow";
    CHECK(add_to_pile(home.borak->items, found) == nullptr);
}

TEST_CASE("Whoever uses food of 2.6.4 eats it") {
    Household home;
    CreaturePtr& borak = home.borak;
    borak->eternium = 5;
    enum { Nothing, Plain, Healing, Harmful, Restful, Tiring, Poisonous, Cursed, Random };
    const auto eat = [&](int taste, int level = 0) {
        const int points = borak->action_points();
        borak->hp = 10;
        borak->eternium = 5;
        borak->triggers.clear();
        // 1d4+1
        home.use(home.add_food(taste, level, 26));
        CHECK(borak->items.empty());
        CHECK(home.host.dialogs.empty());
        CHECK(borak->action_points() == points);
        REQUIRE(home.host.brief.size() == 1);
        CHECK(home.host.brief[0].first == borak);
        return home.host.brief[0].second.text;
    };
    CHECK(eat(Plain) == "food.eaten");
    CHECK(borak->hp == 10);
    CHECK(eat(Healing) == "food.healing");
    CHECK(borak->hp >= 12);
    CHECK(borak->hp <= 15);
    CHECK(eat(Harmful) == "food.harmful");
    CHECK(borak->hp <= 8);
    CHECK(borak->hp >= 5);
    CHECK(eat(Restful) == "food.restful");
    CHECK(borak->eternium > 5);
    CHECK(eat(Tiring) == "food.tiring");
    CHECK(borak->eternium < 5);

    CHECK(eat(Poisonous, 3) == "food.poisonous");
    CHECK(borak->hp < 10);
    REQUIRE(borak->triggers.size() == 1);
    CHECK(borak->triggers[0]->is(Trigger::Poison));
    CHECK(borak->triggers[0]->turns == 3);
    // It hurts at the beginning of every turn, three times.
    int lost = 0;
    for (int i = 0; i < 10; ++i) {
        const int before = borak->hp = 20;
        run(pass_turn(home.game));
        lost += before - borak->hp;
    }
    CHECK(lost > 0);
    CHECK(lost <= 30);
    CHECK(borak->triggers.empty());

    const auto turns_of_curse = [&](int level) {
        CHECK(eat(Cursed, level) == "food.cursed");
        CHECK(borak->triggers[0]->is(Trigger::Curse));
        return borak->triggers[0]->turns;
    };
    CHECK(turns_of_curse(2) == 7);
    CHECK(turns_of_curse(7) == 27);
    CHECK(turns_of_curse(15) == 65);
    CHECK(turns_of_curse(30) == 130);
    CHECK(turns_of_curse(0) == 0);  // for ever
    borak->strength_bonus = 0;
    run(fire(home.game, borak, Event::PreTurn));
    CHECK(borak->strength_bonus <= 0);
    CHECK(borak->strength_bonus >= -10);

    // Nobody knows what it is before.
    std::set<std::string> effects;
    for (int i = 0; i < 100; ++i) {
        effects.insert(eat(Random));
    }
    CHECK(effects.size() == 7);

    // One piece of a pile
    borak->triggers.clear();
    const auto bread = home.add_food(Plain);
    bread->count = 3;
    bread->own_weight = 9;
    bread->own_bulk = 6;
    home.use(bread);
    CHECK(bread->count == 2);
    CHECK(bread->own_weight == 6);
    CHECK(bread->own_bulk == 4);
    home.use(bread);
    home.use(bread);
    CHECK(borak->items.empty());

    // A script decides if the author has written one, except if the food has a clear taste.
    const auto carrot = home.add_food(Nothing);
    add_sound(carrot->triggers, Event::OnUseInEncounter, "crunch");
    home.use(carrot);
    CHECK(home.host.sounds == Names{"crunch"});
    CHECK(borak->items.contains(carrot));
    carrot->set_damage_type(Plain);
    home.use(carrot);
    CHECK(home.host.sounds == Names{"crunch"});
    CHECK(borak->items.contains(carrot));
    carrot->set_damage_type(Healing);
    home.use(carrot);
    CHECK(home.host.sounds.empty());
    CHECK(borak->items.empty());

    // In 2004 there was no food.
    home.game.rules = {};
    home.use(home.add_food(Healing));
    CHECK(home.said() == "item.nothing_happens");
    CHECK(borak->items.size() == 1);
}

TEST_CASE("A meal in a battle is told above the fighter") {
    Arena arena;
    arena.game.rules = community_rules();
    arena.start();
    arena.give_turn(arena.borak);
    const auto soup = Household::add(arena.borak->items, "Soup");
    soup->family = static_cast<int>(ItemFamily::Food);
    soup->set_damage_type(2);
    run(use_item(arena.game, soup));
    CHECK(arena.lines(arena.borak) == Names{"food.healing"});
    CHECK(arena.host.brief.empty());
}

TEST_CASE("To use a thing of 2.6.4 one needs experience") {
    Household home;
    const auto wand = home.add(home.borak->items, "Wand");
    add_sound(wand->triggers, Event::OnUseInEncounter, "zap");
    add_sound(home.encounter->triggers, Event::PostUseInEncounter, "boom");
    wand->set_min_level(2);
    const int points = home.borak->action_points();
    home.use(wand);
    CHECK(home.said() == "item.no_experience");
    CHECK(home.host.sounds.empty());
    CHECK(home.borak->action_points() == points);
    home.borak->level = 2;
    home.use(wand);
    CHECK(home.host.dialogs.empty());
    CHECK(home.host.sounds == Names{"zap", "boom"});
    CHECK(home.borak->action_points() == points - 5);

    home.encounter->triggers.clear();
    const auto stone = home.add(home.borak->items, "Stone");
    home.use(stone);
    CHECK(home.said() == "item.nothing_happens");
    // Another button divides a pile.
    stone->count = 5;
    home.use(stone);
    CHECK(home.said() == "item.nothing_happens");
    CHECK(home.borak->items.size() == 2);
}

TEST_CASE("Examining tells what the hero understands") {
    Household home;
    home.host.answer = Button::Done;
    const auto look = [&](const ItemPtr& item) {
        item->set_examined(false);
        CHECK_FALSE(home.examine(item, /*can_use=*/true));
        return home.description();
    };

    const auto stone = home.add(home.borak->items, "Stone");
    CHECK(look(stone) == Names{"item.nothing_unusual"});
    CHECK(home.host.dialogs[0].item == stone);
    CHECK(home.host.dialogs[0].size_matters);
    CHECK(home.host.dialogs[0].buttons == Buttons{Button::Use, Button::Done});
    CHECK(stone->is_examined());
    stone->set_min_level(2);
    CHECK(look(stone) == Names{"item.unknown"});
    CHECK_FALSE(stone->is_examined());
    stone->comments = "It glows.";
    stone->set(Item::UseDescription, true);
    CHECK(look(stone) == Names{"It glows.", "item.unknown"});
    stone->set_min_level(0);
    CHECK(look(stone) == Names{"It glows."});

    const auto shield = home.add_shield(/*defense=*/1, /*level=*/1);
    CHECK(look(shield) == Names{"item.on_arm", "item.more_to_discover"});
    CHECK_FALSE(shield->is_examined());
    home.borak->level = 2;
    CHECK(look(shield) == Names{"item.on_arm", "item.defense_bonus"});
    CHECK(shield->is_examined());
    shield->defense = -1;
    CHECK(look(shield) == Names{"item.on_arm", "item.defense_penalty"});
    shield->set_min_level(3);
    CHECK(look(shield) == Names{"item.worn_on_arm", "item.unknown"});
    shield->set_size(BodySize::Large);
    shield->wear_types |= 512;
    CHECK(look(shield) == Names{"item.worn_on_arm", "item.fits_everybody", "item.unknown"});
    // Somebody has told the hero, so everything is clear.
    shield->set_examined(true);
    home.examine(shield, true);
    CHECK(home.description() ==
          Names{"item.on_arm", "item.fits_everybody", "item.defense_penalty"});

    const auto sword = home.add_sword(/*attack=*/1, /*damage=*/-1, /*level=*/1);
    CHECK(look(sword) == Names{"item.damage", "item.damage_penalty", "item.attack_bonus"});
    sword->set_wear_type(Item::TwoHands);
    sword->attack_bonus = 5;
    CHECK(look(sword) ==
          Names{"item.damage_two_hands", "item.damage_penalty", "item.more_to_discover"});
    sword->set_min_level(3);
    CHECK(look(sword) == Names{"item.two_hands", "item.unknown"});

    CHECK(look(home.add_food(2)) == Names{"item.food"});
    const auto pack = home.add_chest(home.borak->items);
    CHECK(look(pack) == Names{"item.stores"});
}

TEST_CASE("A pile of 2.6.4 can be used and divided") {
    Household home;
    const auto stones = home.add(home.borak->items, "Stone");
    stones->count = 5;
    home.host.answer = Button::Split;
    home.examine(stones, true);
    CHECK(home.host.dialogs[0].buttons == Buttons{Button::Split, Button::Done});
    CHECK(home.said() == "item.split");
    REQUIRE(home.borak->items.size() == 2);
    CHECK(stones->count == 3);
    CHECK(home.borak->items[1]->count == 2);

    add_sound(stones->triggers, Event::OnUseInEncounter, "plop");
    home.host.answer = Button::Use;
    home.examine(stones, true);
    CHECK(home.host.dialogs[0].buttons == Buttons{Button::Use, Button::Split, Button::Done});
    CHECK(home.host.sounds == Names{"plop"});
    CHECK(stones->count == 3);
    home.examine(stones, false);  // it lies on the ground
    CHECK(home.host.dialogs[0].buttons == Buttons{Button::Done});
}

TEST_CASE("The first look at a chest of 2.6.4 is dangerous") {
    Household home;
    const auto chest = home.add_chest(home.encounter->items);
    home.host.answer = Button::No;
    CHECK_FALSE(home.examine(chest));
    REQUIRE(home.host.dialogs.size() == 1);
    CHECK(home.said() == "item.may_be_trapped");
    CHECK(home.host.dialogs[0].buttons == Buttons{Button::Yes, Button::No});
    CHECK_FALSE(chest->is_examined());

    // On the ground it opens at once, without a window of its own.
    home.host.answer = Button::Yes;
    CHECK(home.examine(chest));
    CHECK(home.host.dialogs.size() == 1);
    CHECK(chest->is_examined());
    CHECK(home.examine(chest));
    CHECK(home.host.dialogs.empty());

    // In the bag the player has to use it.
    const auto pack = home.add_chest(home.borak->items);
    home.host.answer = Button::Use;
    CHECK(home.examine(pack, true));
    CHECK(home.host.dialogs.size() == 2);
    CHECK(home.description() == Names{"item.stores"});
    home.host.answer = Button::Done;
    CHECK_FALSE(home.examine(pack, true));

    // Nobody has to ask about other things.
    home.examine(home.add(home.encounter->items, "Stone"));
    CHECK(home.said() == "item.nothing_unusual");
}

TEST_CASE("Before that the hero looks for traps") {
    Household home;
    home.host.answer = Button::Yes;
    const auto chest = home.add_chest(home.encounter->items);
    const auto set_trap = [&] {
        chest->triggers.clear();
        const auto trap = add_sound(chest->triggers, Event::PreExamine, "bang");
        trap->style = Trigger::Trap;
    };
    set_trap();
    home.borak->agility = home.borak->will = 0;
    CHECK(home.examine(chest));
    CHECK(home.host.sounds == Names{"bang"});
    set_trap();
    home.borak->agility = home.borak->will = 50;
    CHECK(home.examine(chest));
    CHECK(home.said() == "search.trap_on_item");
    CHECK(home.host.sounds.empty());

    set_trap();
    home.game.rules = {};
    home.examine(chest);
    CHECK(home.host.sounds == Names{"bang"});
}

TEST_CASE("Examining something in a battle takes the turn") {
    Arena arena;
    arena.game.rules = community_rules();
    arena.start();
    arena.give_turn(arena.borak);
    const auto ring = Household::add(arena.borak->items, "Ring");
    ring->set_min_level(1);
    ring->defense = 9;
    arena.host.answer = Button::No;
    run(examine_item(arena.game, ring, true));
    REQUIRE(arena.host.dialogs.size() == 1);
    CHECK(arena.host.dialogs[0].text.text == "item.examine_in_battle");
    CHECK(arena.borak->action_points() > 0);

    arena.host.clear();
    arena.host.decide = [](const Dialog& dialog) {
        return Answer{.button = dialog.item ? Button::Done : Button::Yes};
    };
    run(examine_item(arena.game, ring, true));
    CHECK(arena.host.dialogs.size() == 2);
    CHECK(arena.borak->action_points() == 0);
    REQUIRE(arena.borak->triggers.size() == 1);
    CHECK(arena.borak->triggers[0]->turns == 2);
    // The hero is easier to hit, and this is forgotten when the battle is over.
    run(fire(arena.game, arena.borak, Event::PreTurn));
    run(fire(arena.game, arena.borak, Event::PreTurn));
    CHECK(arena.borak->defense_bonus() <= 0);
    CHECK(arena.borak->defense_bonus() >= -20);

    // Whoever knows the thing already does not lose time.
    ring->set_examined(true);
    arena.borak->set_action_points(10);
    arena.host.clear();
    run(examine_item(arena.game, ring, true));
    CHECK(arena.host.dialogs.size() == 1);
    CHECK(arena.borak->action_points() == 10);
}

namespace {

/// A door between the cell of the party and the one below on the right.
struct House : Household {
    std::shared_ptr<Tile> door = game.map->tiles.add();

    House() {
        door->walls = 0xF;
        borak->strength = -100;  // it cannot be broken
    }
    std::string open() {
        game.map->at(3, 4).middle = door->index;
        host.clear();
        run(open_door(game));
        return said();
    }
    void learn_to_pick(int percent) const {
        borak->triggers.clear();
        add_script(borak->triggers, Event::PrePickLock,
                   {statement(Op::Let, {28, 68, 0, 29, percent})});
    }
};

}  // namespace

TEST_CASE("A key of 2.6.4 needs everything that the lock of a door has") {
    House house;
    house.door->key = 0x18;
    const auto key = house.add(house.borak->items, "Key");
    key->flags = 0x08;
    CHECK(house.open() == "door.locked");
    key->flags = 0x18;
    CHECK(house.open() == "door.key");
    key->flags = 0xF8;
    CHECK(house.open() == "door.key");
    house.game.rules = {};
    CHECK(house.open() == "door.locked");
    key->flags = 0x08;
    CHECK(house.open() == "door.key");

    // The lock of a chest takes the keys of 2004.
    house.game.rules = community_rules();
    house.host.answer = Button::Done;
    const auto chest = house.add_chest(house.encounter->items);
    chest->set_examined(true);
    set_locked(*chest, 0x18);
    CHECK(house.examine(chest));
    set_locked(*chest, 0x18);
    key->flags = 0xF8;
    CHECK_FALSE(house.examine(chest));
}

TEST_CASE("A door of 2.6.4 whose lock is jammed can be broken") {
    House house;
    std::set<std::string> results;
    for (int i = 0; i < 300; ++i) {
        house.learn_to_pick(1 + i % 60);
        house.door->key = 0x18;
        house.door->chance = 20;
        const std::string said = house.open();
        results.insert(said);
        CAPTURE(said);
        CHECK(house.door->is_door());
        if (said == "door.jammed") {
            CHECK(house.door->keys() == 0);
            CHECK(house.door->chance == 20);
        } else if (said == "door.not_picked") {
            CHECK(house.door->keys() == 0x18);
            CHECK(house.door->chance == 15);
        } else {
            CHECK(said == "door.picked");
        }
    }
    CHECK(results.size() == 3);

    // Most locked doors have no chance at all.
    for (int i = 0; i < 100; ++i) {
        house.learn_to_pick(1 + i % 60);
        house.door->key = 0x18;
        house.door->chance = 0;
        if (house.open() != "door.picked") {
            CHECK(house.door->keys() == 0);
            CHECK(house.door->chance >= 1);
        }
    }
    house.borak->triggers.clear();
    house.borak->strength = 100;
    house.door->key = 0;
    house.door->chance = 1;
    CHECK(house.open() == "door.bashed");
}
