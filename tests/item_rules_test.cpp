// What the player does with things: wears, carries, gives, combines, uses, examines and finds them.
#include <doctest/doctest.h>

#include <algorithm>
#include <array>
#include <cstdlib>
#include <optional>
#include <set>
#include <string>
#include <variant>
#include <vector>

#include "core/game/doors.h"
#include "core/game/examine.h"
#include "core/game/inventory.h"
#include "core/game/items.h"
#include "core/game/search.h"
#include "core/game/sight.h"
#include "core/game/treasure.h"
#include "core/model/file_format.h"
#include "l10n/dictionary.h"
#include "russian.h"
#include "test_host.h"

using namespace ors::core;
using namespace ors::tests;

namespace {

using Names = std::vector<std::string>;
using Buttons = std::vector<Button>;

/// A party of two stands in an encounter.
struct World {
    TestHost host;
    GameFiles files{{}, [](const std::string&) { return std::optional<std::string>(); }};
    Game game{files, host, 1};
    std::shared_ptr<Encounter> encounter;
    CreaturePtr hero, friend_;

    World() {
        game.map = std::make_shared<Map>();
        game.map->resize(9, 9);
        game.map->runes.fill(0);
        encounter = game.map->encounters.add();
        for (int x = 2; x < 6; ++x) {
            game.map->at(x, 3).encounter = encounter->index;
        }
        game.encounter = encounter;
        game.tome.map_x = 3;
        game.tome.map_y = 3;
        hero = add_member("Borak");
        friend_ = add_member("Nira");
        game.active = hero;
    }
    CreaturePtr add_member(const char* name) {
        const auto member = add_hero(game.tome, name);
        member->hp = member->hp_max = 20;
        member->strength = 10;  // carries 150
        member->set_action_points(10);
        return member;
    }

    static ItemPtr add(Collection<Item>& items, const char* name, int weight = 1, int bulk = 1) {
        const auto item = items.add();
        item->name = name;
        item->own_weight = weight;
        item->own_bulk = bulk;
        return item;
    }
    static ItemPtr add_chest(Collection<Item>& items, int capacity = 50) {
        const auto chest = add(items, "Chest", 5, 20);
        chest->capacity = capacity;
        return chest;
    }

    /// Moves something of the hero, or something from the ground.
    bool move(const ItemPtr& item, ItemList from, ItemList to, const ItemPtr& onto = nullptr,
              const ItemPtr& container = nullptr) {
        host.clear();
        return run(move_item(game, {.item = item,
                                    .from = from,
                                    .to = to,
                                    .owner = hero,
                                    .receiver = to == ItemList::Friend ? friend_ : hero,
                                    .container = container,
                                    .onto = onto}));
    }
    bool take(const ItemPtr& item, const ItemPtr& container = nullptr) {
        host.clear();
        return run(move_item(game, {.item = item,
                                    .from = container ? ItemList::Container : ItemList::Ground,
                                    .to = ItemList::Bag,
                                    .owner = hero,
                                    .receiver = friend_,
                                    .container = container,
                                    .searching = true}));
    }
    std::string said() const { return host.dialogs.empty() ? "" : host.dialogs.back().text.text; }
};

Names names(const Collection<Item>& items) {
    Names result;
    for (const ItemPtr& item : items) {
        result.push_back(item->title());
    }
    return result;
}

ItemPtr add_worn(World& world, const char* name, ItemFamily family, int wear_type) {
    const ItemPtr item = World::add(world.hero->items, name);
    item->family = static_cast<int>(family);
    item->set_wear_type(wear_type);
    return item;
}

/// A script that says whom and what it is asked about.
void add_name_check(Collection<Trigger>& triggers, Event event) {
    const TriggerPtr trigger = add_sound(triggers, event, "sees");
    Statement speech;
    speech.kind = static_cast<int>(Op::DialogShow);
    speech.text = "DM|[CreatureNow.Name] [ItemNow.Name]";
    trigger->statements.push_back(speech);
}

std::string filled(const Message& message) {
    std::string text;
    for (const Message::Value& value : message.values) {
        text += (text.empty() ? "" : " ") + std::get<std::string>(value.value);
    }
    return text;
}

}  // namespace

TEST_CASE("Each part of the body has its number of places") {
    struct Place {
        int type;
        ItemFamily family;
        int most;
    };
    for (const auto& [type, family, most] :
         {Place{Item::Body, ItemFamily::Armor, 1}, Place{Item::Helm, ItemFamily::Armor, 1},
          Place{Item::Glove, ItemFamily::Armor, 2}, Place{Item::Bracelet, ItemFamily::Armor, 2},
          Place{Item::Backpack, ItemFamily::Armor, 2}, Place{Item::Shield, ItemFamily::Armor, 1},
          Place{Item::Boots, ItemFamily::Armor, 1}, Place{Item::Necklace, ItemFamily::Armor, 1},
          Place{Item::Belt, ItemFamily::Armor, 1}, Place{Item::Ring, ItemFamily::Armor, 8},
          Place{Item::OneHand, ItemFamily::Weapon, 1},
          Place{Item::TwoHands, ItemFamily::Weapon, 1}}) {
        CAPTURE(type);
        World world;
        std::vector<ItemPtr> items;
        for (int i = 0; i <= most; ++i) {
            items.push_back(add_worn(world, "Thing", family, type));
            CHECK(world.move(items.back(), ItemList::Bag, ItemList::Worn));
        }
        // The last one takes the place of the first one.
        CHECK_FALSE(items.front()->is_ready());
        CHECK(std::count_if(items.begin(), items.end(),
                            [](const ItemPtr& item) { return item->is_ready(); }) == most);
        CHECK(world.hero->items.size() == items.size());
    }
}

TEST_CASE("A shield and a weapon for two hands exclude each other") {
    World world;
    const auto sword = add_worn(world, "Sword", ItemFamily::Weapon, Item::OneHand);
    const auto axe = add_worn(world, "Axe", ItemFamily::Weapon, Item::TwoHands);
    const auto shield = add_worn(world, "Shield", ItemFamily::Armor, Item::Shield);
    CHECK(world.move(sword, ItemList::Bag, ItemList::Worn));
    CHECK(world.move(axe, ItemList::Bag, ItemList::Worn));  // instead of the sword
    CHECK_FALSE(sword->is_ready());
    CHECK_FALSE(world.move(shield, ItemList::Bag, ItemList::Worn));
    CHECK(world.move(sword, ItemList::Bag, ItemList::Worn));
    CHECK_FALSE(axe->is_ready());
    CHECK(world.move(shield, ItemList::Bag, ItemList::Worn));
    CHECK_FALSE(world.move(axe, ItemList::Bag, ItemList::Worn));  // two things are in the way
    CHECK(sword->is_ready());
    CHECK(shield->is_ready());
}

TEST_CASE("A cursed thing stays where it is worn") {
    World world;
    const auto ring = add_worn(world, "Ring", ItemFamily::Armor, Item::Ring);
    ring->set_ready(true);
    make_fail(*add_sound(ring->triggers, Event::PreUnReady, "curse"));
    CHECK_FALSE(world.move(ring, ItemList::Worn, ItemList::Bag));
    CHECK(ring->is_ready());
    // The original gave it away to a friend all the same.
    CHECK_FALSE(world.move(ring, ItemList::Worn, ItemList::Friend));
    CHECK(world.friend_->items.empty());
    CHECK(world.host.sounds == Names{"curse"});
}

TEST_CASE("A thing finds its place in the same list") {
    World world;
    const auto torch = World::add(world.hero->items, "Torch");
    CHECK(world.hero->items.size() == 1);
    CHECK(run(move_item(world.game,
                        {.item = torch, .owner = world.hero, .receiver = world.hero, .spot = 60})));
    CHECK(torch->inventory_spot == 60);
    CHECK(world.hero->items[0] == torch);
}

TEST_CASE("Nobody carries more than strength and room allow") {
    World world;
    World::add(world.hero->items, "Anvil", 100, 60);
    const auto stone = World::add(world.encounter->items, "Stone", 51, 1);
    CHECK_FALSE(world.move(stone, ItemList::Ground, ItemList::Bag));
    CHECK(world.said() == "item.too_heavy");
    CHECK(filled(world.host.dialogs[0].text) == "Stone Borak");
    stone->own_weight = 50;
    CHECK(world.move(stone, ItemList::Ground, ItemList::Bag));

    const auto wool = World::add(world.encounter->items, "Wool", 0, 40);
    CHECK_FALSE(world.move(wool, ItemList::Ground, ItemList::Bag));
    CHECK(world.said() == "item.too_bulky");
    wool->own_bulk = 39;
    CHECK(world.move(wool, ItemList::Ground, ItemList::Bag));
    CHECK(names(world.hero->items) == Names{"Anvil", "Stone", "Wool"});
    CHECK(world.encounter->items.empty());

    // Worn things take no room, but they weigh something.
    CHECK(world.hero->bulk() == 100);
    world.hero->items[2]->set_ready(true);
    CHECK(world.hero->bulk() == 61);
    CHECK(world.hero->weight() == 150);
}

TEST_CASE("A thing from the own chest does not count twice") {
    World world;
    const auto chest = World::add_chest(world.hero->items);
    const auto gold = World::add(chest->items, "Gold", 100, 30);
    CHECK(world.hero->weight() == 105);
    CHECK(world.move(gold, ItemList::Container, ItemList::Bag, nullptr, chest));
    CHECK(world.hero->weight() == 105);
    CHECK(world.hero->bulk() == 50);

    // A bag that is as large as its contents
    const auto sack = World::add(world.hero->items, "Sack", 0, 1);
    sack->capacity = 100;
    sack->set(Item::SoftCapacity, true);
    const auto pillow = World::add(sack->items, "Pillow", 10, 50);
    CHECK(world.hero->bulk() == 100);
    CHECK(world.hero->weight() == 105);  // and it hides the weight
    CHECK_FALSE(world.move(pillow, ItemList::Container, ItemList::Bag, nullptr, sack));
    CHECK(world.said() == "item.too_bulky");  // the sack itself takes one more
    pillow->own_bulk = 49;
    CHECK(world.move(pillow, ItemList::Container, ItemList::Bag, nullptr, sack));
    CHECK(world.hero->bulk() == 100);
    CHECK(world.hero->weight() == 115);

    // For another member the thing is new.
    World::add(world.friend_->items, "Anvil", 100);
    CHECK_FALSE(world.take(world.hero->items[1], nullptr));
}

TEST_CASE("A friend gets a thing without questions") {
    World world;
    World::add(world.friend_->items, "Anvil", 150, 100);
    const auto stone = World::add(world.hero->items, "Stone", 50, 50);
    CHECK(world.move(stone, ItemList::Bag, ItemList::Friend));
    CHECK(names(world.friend_->items) == Names{"Anvil", "Stone"});
    CHECK(world.host.dialogs.empty());
}

TEST_CASE("A container has its capacity") {
    World world;
    const auto chest = World::add_chest(world.hero->items, 10);
    const auto book = World::add(world.hero->items, "Book", 1, 6);
    const auto map = World::add(world.hero->items, "Map", 1, 5);
    CHECK(world.move(book, ItemList::Bag, ItemList::Bag, chest));
    CHECK(names(chest->items) == Names{"Book"});
    CHECK_FALSE(world.move(map, ItemList::Bag, ItemList::Bag, chest));
    CHECK(world.said() == "item.does_not_fit");
    CHECK(filled(world.host.dialogs[0].text) == "Map Chest");
    // The window of the container does not ask, as in the original.
    CHECK(world.move(map, ItemList::Bag, ItemList::Container, nullptr, chest));
    CHECK(names(chest->items) == Names{"Book", "Map"});
    CHECK(names(world.hero->items) == Names{"Chest"});
}

TEST_CASE("Nothing vanishes in a container that lies in itself") {
    World world;
    const auto chest = World::add_chest(world.hero->items);
    const auto box = World::add_chest(chest->items);
    CHECK_FALSE(world.move(chest, ItemList::Bag, ItemList::Container, nullptr, chest));
    CHECK_FALSE(world.move(chest, ItemList::Bag, ItemList::Container, nullptr, box));
    // The icon of the open chest does not take anything.
    const auto torch = World::add(world.hero->items, "Torch");
    CHECK_FALSE(world.move(torch, ItemList::Bag, ItemList::Bag, chest, chest));
    CHECK(names(world.hero->items) == Names{"Chest", "Torch"});
}

TEST_CASE("A thing from a chest falls to the ground where nothing was before") {
    World world;
    world.game.tome.map_y = 7;
    world.game.encounter = std::make_shared<Encounter>();
    const auto chest = World::add_chest(world.hero->items);
    const auto torch = World::add(chest->items, "Torch");
    CHECK(world.move(torch, ItemList::Container, ItemList::Ground, nullptr, chest));
    const auto here = world.game.map->encounters.find(world.game.map->at(3, 7).encounter);
    REQUIRE(here);
    CHECK(here == world.game.encounter);
    CHECK(names(here->items) == Names{"Torch"});
    CHECK(Point{here->items[0]->map_x, here->items[0]->map_y} == Point{3, 7});
}

TEST_CASE("The same things make a pile") {
    World world;
    const auto coins = [](Collection<Item>& items, int count) {
        const auto pile = World::add(items, "Gold Coin", count / 10, 0);
        pile->set(Item::CanCombine, true);
        pile->count = count;
        pile->value = count;
        return pile;
    };
    const auto purse = World::add_chest(world.hero->items);
    const auto mine = coins(purse->items, 30);
    CHECK(world.move(coins(world.encounter->items, 20), ItemList::Ground, ItemList::Bag));
    CHECK(names(world.hero->items) == Names{"Chest"});  // the coins are in the chest
    CHECK(mine->count == 50);
    CHECK(mine->value == 50);
    CHECK(mine->own_weight == 5);

    CHECK(world.move(coins(world.encounter->items, 32650), ItemList::Ground, ItemList::Bag) ==
          false);  // too heavy
    const auto many = coins(world.encounter->items, 32650);
    many->own_weight = 0;
    CHECK(world.move(many, ItemList::Ground, ItemList::Bag));
    CHECK(mine->count == 50);  // together they would be too many for a number of 16 bits
    CHECK(world.hero->items.size() == 2);

    const auto apple = World::add(world.encounter->items, "Apple");
    CHECK(world.move(apple, ItemList::Ground, ItemList::Bag));
    CHECK(world.move(World::add(world.encounter->items, "Apple"), ItemList::Ground, ItemList::Bag));
    CHECK(world.hero->items.size() == 4);  // these cannot be combined
}

TEST_CASE("Scripts combine two things") {
    World world;
    const auto flour = World::add(world.hero->items, "Flour");
    const auto water = World::add(world.hero->items, "Water");
    add_sound(flour->triggers, Event::PreCombine, "flour pre");
    add_sound(flour->triggers, Event::OnCombine, "flour on");
    add_sound(flour->triggers, Event::PostCombine, "flour post");
    add_name_check(water->triggers, Event::OnCombine);
    CHECK(world.move(flour, ItemList::Bag, ItemList::Bag, water));
    CHECK(world.host.sounds == Names{"flour pre", "flour on", "sees", "flour post"});
    CHECK(filled(world.host.dialogs[0].text) == "Borak Water");
    CHECK(world.game.globals.item_target == world.hero->items[1]);
    CHECK(names(world.hero->items) == Names{"Water", "Flour"});

    make_fail(*add_sound(water->triggers, Event::PreCombine, "refuses"));
    CHECK(world.move(world.hero->items[1], ItemList::Bag, ItemList::Bag, water));
    CHECK(world.host.sounds == Names{"flour pre", "refuses"});
    CHECK(names(world.hero->items) == Names{"Water", "Flour"});
}

TEST_CASE("Taking a thing asks the place and the thing itself") {
    World world;
    const auto gem = World::add(world.encounter->items, "Gem");
    add_sound(world.encounter->triggers, Event::PreTake, "place");
    add_name_check(gem->triggers, Event::PreTake);
    add_name_check(gem->triggers, Event::PostTake);
    world.game.globals.item_now = std::make_shared<Item>();
    CHECK(world.take(gem));
    CHECK(world.host.sounds == Names{"place", "sees", "sees"});
    // The original showed the weapon in the hand to the script, and there was no Post-Take
    // at all.
    REQUIRE(world.host.dialogs.size() == 2);
    CHECK(filled(world.host.dialogs[0].text) == "Nira Gem");
    CHECK(filled(world.host.dialogs[1].text) == "Nira Gem");
    CHECK(names(world.friend_->items) == Names{"Gem"});
    CHECK(world.game.globals.item_now == world.friend_->items[0]);

    const auto idol = World::add(world.encounter->items, "Idol");
    make_fail(*add_sound(idol->triggers, Event::PreTake, "heavy"));
    CHECK_FALSE(world.take(idol));
    CHECK(names(world.encounter->items) == Names{"Idol"});

    // From a chest too, wherever it is.
    const auto chest = World::add_chest(world.hero->items);
    const auto knife = World::add(chest->items, "Knife");
    add_sound(knife->triggers, Event::PostTake, "found");
    CHECK(world.move(knife, ItemList::Container, ItemList::Bag, nullptr, chest));
    CHECK(world.host.sounds == Names{"found"});
    // But not if it goes back.
    CHECK(world.move(world.hero->items[1], ItemList::Bag, ItemList::Container, nullptr, chest));
    CHECK(world.host.sounds.empty());
}

TEST_CASE("Using a thing runs its first script") {
    World world;
    const auto potion = World::add(world.hero->items, "Potion");
    const auto use = [&](const ItemPtr& item) {
        world.host.clear();
        world.hero->set_action_points(10);
        run(use_item(world.game, item));
        return world.host.sounds;
    };
    CHECK(use(potion).empty());
    CHECK(world.said() == "item.nothing_happens");
    CHECK(world.hero->action_points() == 10);

    add_sound(potion->triggers, Event::OnUseInEncounter, "around");
    CHECK(use(potion) == Names{"around"});
    CHECK(world.hero->action_points() == 5);

    add_sound(potion->triggers, Event::OnUseOnCreature, "drink");
    add_sound(world.friend_->triggers, Event::PostUseOnCreature, "thanks");
    world.host.creature = [&](const auto&) { return world.friend_; };
    CHECK(use(potion) == Names{"drink", "thanks"});
    CHECK(world.game.globals.creature_target == world.friend_);
    world.host.creature = [](const auto&) { return CreaturePtr(); };
    CHECK(use(potion).empty());

    const auto door = World::add(world.encounter->items, "Gate");
    add_sound(potion->triggers, Event::OnUseOnItem, "pour");
    add_sound(door->triggers, Event::PreUseOnItem, "ready");
    add_sound(door->triggers, Event::PostUseOnItem, "wet");
    world.host.item = [&](const auto&) { return door; };
    CHECK(use(potion) == Names{"ready", "pour", "wet"});

    add_sound(world.encounter->triggers, Event::PreUseInEncounter, "before");
    add_sound(world.encounter->triggers, Event::PostUseInEncounter, "after");
    CHECK(use(potion) == Names{"before", "ready", "pour", "wet", "after"});
}

TEST_CASE("A pile is divided, the larger half stays") {
    World world;
    const auto arrows = World::add(world.hero->items, "Arrow", 7, 3);
    arrows->count = 5;
    arrows->value = 11;
    arrows->set_ready(true);
    run(use_item(world.game, arrows));
    CHECK(world.said() == "item.split");
    CHECK(names(world.hero->items) == Names{"3 Arrows", "2 Arrows"});
    const auto& half = world.hero->items[1];
    CHECK(std::array{arrows->value, arrows->own_weight, arrows->own_bulk} == std::array{6, 4, 2});
    CHECK(std::array{half->value, half->own_weight, half->own_bulk} == std::array{5, 3, 1});
    CHECK(arrows->is_ready());
    CHECK_FALSE(half->is_ready());
}

TEST_CASE("Examining tells what a thing is for") {
    World world;
    const auto look = [&](const ItemPtr& item, bool can_use = false) {
        world.host.clear();
        CHECK_FALSE(run(examine_item(world.game, item, can_use)));
        return world.said();
    };
    const auto thing = World::add(world.hero->items, "Thing");
    CHECK(look(thing) == "item.nothing_unusual");
    CHECK(world.host.dialogs[0].item == thing);
    CHECK(world.host.dialogs[0].buttons == Buttons{Button::Done});

    thing->damage = 28;
    CHECK(look(thing) == "item.damage");
    CHECK(filled(world.host.dialogs[0].text) == "Thing 3d4+1");
    thing->family = static_cast<int>(ItemFamily::Weapon);
    thing->set_wear_type(Item::TwoHands);
    CHECK(look(thing) == "item.damage_two_hands");
    thing->family = static_cast<int>(ItemFamily::Armor);
    thing->set_wear_type(Item::Boots);
    CHECK(look(thing) == "item.on_feet");
    thing->set(Item::UseDescription, true);
    thing->comments = "Old boots.";
    CHECK(look(thing) == "Old boots.");
    thing->comments.clear();
    CHECK(look(thing).empty());
    CHECK(world.host.dialogs.size() == 1);  // otherwise nobody could use the thing

    // The buttons of the inventory
    world.host.answer = Button::Done;
    look(thing, true);
    CHECK(world.host.dialogs[0].buttons == Buttons{Button::Use, Button::Done});
    CHECK(world.host.dialogs.size() == 1);
    world.host.answer = Button::Use;
    CHECK(look(thing, true) == "item.nothing_happens");
    thing->count = 2;
    world.host.answer = Button::Split;
    CHECK(look(thing, true) == "item.split");
    CHECK(world.host.returns_to_map == 1);
    CHECK(world.hero->items.size() == 2);

    add_sound(thing->triggers, Event::PreExamine, "pre");
    add_sound(thing->triggers, Event::PostExamine, "post");
    add_sound(world.hero->triggers, Event::PreExamine, "hero pre");
    add_sound(world.hero->triggers, Event::PostExamine, "hero post");
    look(thing);
    CHECK(world.host.sounds == Names{"hero pre", "pre", "post", "hero post"});
    make_fail(*thing->triggers[0]);
    CHECK(look(thing).empty());
    CHECK(world.host.sounds == Names{"hero pre", "pre"});
}

TEST_CASE("A chest is opened with a key, by force or with a skill") {
    World world;
    const auto chest = World::add_chest(world.encounter->items);
    constexpr int key_bits = 0x88;
    const auto lock = [&] {
        chest->family = static_cast<int>(ItemFamily::Locked);
        chest->flags = key_bits;
        world.host.clear();
    };
    const auto open = [&] { return run(examine_item(world.game, chest, false)); };
    const auto is_locked = [&] { return chest->family != 0; };

    CHECK(open());  // it has no lock yet
    CHECK(world.host.dialogs.empty());

    lock();
    world.host.answer = Button::Done;
    CHECK_FALSE(open());
    CHECK(world.said() == "lock.locked");
    CHECK(world.host.dialogs[0].buttons == Buttons{Button::Bash, Button::Done});

    // Any bits of the lock are enough, but every bit of the key has to be there.
    const auto key = World::add(world.hero->items, "Brass Key");
    key->flags = 0x18;
    lock();
    CHECK_FALSE(open());
    key->flags = 0x08;
    lock();
    CHECK(open());
    CHECK(world.said() == "lock.key");
    CHECK_FALSE(is_locked());
    key->capacity = 5;  // another chest with the same lock
    lock();
    CHECK_FALSE(open());
    world.hero->items.clear();

    // Strength 10 breaks it open in 20 cases of 100.
    world.host.answer = Button::Bash;
    int opened = 0;
    for (int i = 0; i < 1000; ++i) {
        lock();
        opened += open() ? 1 : 0;
    }
    CHECK(opened > 160);
    CHECK(opened < 240);

    // A tool gives a chance of 50 %.
    const auto tool = World::add(world.hero->items, "Lockpick");
    tool->set_ready(true);
    const auto skill = tool->triggers.add();
    skill->type = static_cast<int>(Event::PrePickLock);
    Statement let;
    let.kind = static_cast<int>(Op::Let);
    let.b = {28, 68, 0, 29, 50};
    skill->statements.push_back(let);
    world.host.answer = Button::Pick;
    std::set<std::string> results;
    for (int i = 0; i < 100; ++i) {
        lock();
        opened = open() ? 1 : 0;
        CHECK(world.host.dialogs[0].buttons == Buttons{Button::Bash, Button::Pick, Button::Done});
        CHECK((world.said() == "lock.picked") == (opened == 1));
        CHECK((world.said() == "lock.jammed") ==
              (chest->family == static_cast<int>(ItemFamily::JammedShut)));
        results.insert(world.said());
    }
    CHECK(results.size() == 3);
}

TEST_CASE("Force damages what is inside") {
    World world;
    const auto chest = World::add_chest(world.encounter->items);
    world.host.answer = Button::Bash;
    world.hero->strength = 0;  // the lock always holds
    const auto count_damaged = [&](ItemFamily family) {
        int damaged = 0;
        for (int i = 0; i < 1000; ++i) {
            chest->family = static_cast<int>(ItemFamily::Locked);
            chest->items.clear();
            const auto thing = World::add(chest->items, "Vase");
            thing->family = static_cast<int>(family);
            thing->value = 50;
            run(examine_item(world.game, chest, false));
            damaged += thing->name == "Damaged Vase" && thing->value == 1 ? 1 : 0;
        }
        return damaged;
    };
    CHECK(std::abs(count_damaged(ItemFamily::Fragile) - 500) < 60);
    CHECK(std::abs(count_damaged(ItemFamily::None) - 100) < 40);
    CHECK(count_damaged(ItemFamily::Durable) == 0);
    CHECK(count_damaged(ItemFamily::Money) == 0);

    // Here the original never stopped.
    chest->name = "Damaged Chest";
    chest->items.clear();
    World::add(chest->items, "Vase");
    World::add(chest->items, "Cup");
    run(examine_item(world.game, chest, false));
    CHECK(names(chest->items) == Names{"Damaged Junk", "Damaged Junk"});
}

namespace {

/// The door between the cell of the party and the one below on the right.
struct WorldWithDoor : World {
    std::shared_ptr<Tile> door = game.map->tiles.add();

    WorldWithDoor() {
        door->walls = 0xF;
        put();
    }
    int& place() { return game.map->at(3, 4).middle; }
    void put() {
        place() = door->index;
        host.clear();
    }
    bool open() {
        put();
        run(open_door(game));
        return place() == 0;
    }
};

}  // namespace

TEST_CASE("A door is opened with a key, by force or with a skill") {
    WorldWithDoor world;
    CHECK_FALSE(world.open());  // just a wall, and there is no exit either
    CHECK(world.host.dialogs.empty());

    world.door->chance = 100;
    CHECK(world.open());
    CHECK(world.host.sounds == Names{"Door"});
    CHECK(world.host.dialogs.empty());

    // It opens more easily, the higher the number is.
    world.door->chance = 40;  // and strength 10 helps
    int opened = 0;
    for (int i = 0; i < 1000; ++i) {
        const bool open = world.open();
        opened += open ? 1 : 0;
        CHECK(world.said() == (open ? "door.bashed" : "door.stuck"));
        CHECK(world.host.dialogs[0].speaker == (open ? world.hero : nullptr));
    }
    CHECK(std::abs(opened - 500) < 60);

    world.door->key = 0x80;
    CHECK_FALSE(world.open());
    CHECK(world.said() == "door.locked");
    const auto key = World::add(world.hero->items, "Old Key");
    key->flags = 0x80;
    CHECK(world.open());
    CHECK(world.said() == "door.key");
    CHECK(filled(world.host.dialogs[0].text) == "Borak Old Key");
    CHECK(world.host.dialogs[0].speaker == world.hero);
    CHECK(world.host.sounds == Names{"DoorUnlock"});
    world.hero->items.clear();

    const auto skill = world.hero->triggers.add();
    skill->type = static_cast<int>(Event::PrePickLock);
    Statement let;
    let.kind = static_cast<int>(Op::Let);
    let.b = {28, 68, 0, 29, 50};
    skill->statements.push_back(let);
    std::set<std::string> results;
    for (int i = 0; i < 100; ++i) {
        const bool open = world.open();
        CHECK(open == (world.said() == "door.picked"));
        results.insert(world.said());
    }
    CHECK(results.size() == 3);

    // The place can forbid it.
    make_fail(*add_sound(world.encounter->triggers, Event::PreOpen, "alarm"));
    world.hero->triggers.clear();
    world.door->key = 0;
    world.door->chance = 100;
    CHECK_FALSE(world.open());
    CHECK(world.host.sounds == Names{"Door", "alarm"});
}

TEST_CASE("The party sees what is behind an open door") {
    WorldWithDoor world;
    Map& map = *world.game.map;
    const int floor = map.tiles.add()->index;
    for (int y = 0; y <= 9; ++y) {
        map.at(3, y).bottom = floor;
    }
    world.door->chance = 100;
    world.door->walls = 0xF0;
    world.put();
    look_around(map, {3, 3});
    CHECK(map.is_hidden(3, 5));
    CHECK(world.open());
    CHECK_FALSE(map.is_hidden(3, 5));
}

TEST_CASE("Where there is no door, the party may leave through an exit") {
    World world;
    const auto exit = world.game.map->entry_points.add();
    exit->map_x = 3;
    exit->map_y = 3;
    world.host.answer = Button::No;
    run(open_door(world.game));
    CHECK(world.said() == "exit.leave_tome");
}

TEST_CASE("The locked doors of The Ninth Mirror open with their keys") {
    const auto plot = from_bytes<Plot>(
        read_file(original_data() / "Tomes/The Ninth Mirror/The Ninth Mirror1.rsa"));
    REQUIRE(plot.object);
    int doors = 0;
    for (const auto& map : plot.object->maps) {
        for (int x = 0; x <= map->last_x(); ++x) {
            for (int y = 0; y <= map->last_y(); ++y) {
                for (const int number :
                     {map->at(x, y).bottom, map->at(x, y).middle, map->at(x, y).top}) {
                    const auto tile = map->tiles.find(number);
                    if (!tile || (tile->keys() == 0 && tile->chance == 0)) {
                        continue;
                    }
                    World world;
                    world.game.map = map;
                    world.game.tome.map_x = x;
                    world.game.tome.map_y = y;
                    const auto count = [&] {
                        const Cell& cell = map->at(x, y);
                        return (cell.bottom != 0) + (cell.middle != 0) + (cell.top != 0);
                    };
                    const int before = count();
                    if (tile->keys() > 0) {
                        run(open_door(world.game));
                        CHECK(world.said() == "door.locked");
                        World::add(world.hero->items, "Key")->flags = tile->keys();
                    }
                    run(open_door(world.game));
                    CHECK(count() == before - 1);
                    ++doors;
                }
            }
        }
    }
    CHECK(doors > 5);
}

TEST_CASE("Listening is up to the scripts") {
    World world;
    run(listen(world.game));
    CHECK(world.said() == "listen.nothing");
    add_sound(world.game.tome.triggers, Event::OnListen, "wind");
    run(listen(world.game));
    CHECK(world.host.sounds == Names{"wind"});
    add_sound(world.encounter->triggers, Event::OnListen, "steps");
    run(listen(world.game));
    CHECK(world.host.sounds == Names{"wind", "steps"});
    CHECK(world.host.dialogs.size() == 1);
}

TEST_CASE("Searching finds what lies here and what the dead have left") {
    World world;
    CHECK_FALSE(run(search(world.game)));
    CHECK(world.said() == "search.nothing");

    const auto orc = world.encounter->creatures.add();
    orc->name = "Orc";
    orc->hp = orc->hp_max = 10;
    orc->set(Creature::Guard, true);
    World::add(orc->items, "Club")->set_ready(true);
    CHECK_FALSE(run(search(world.game)));
    CHECK(world.said() == "search.guarded");
    CHECK(filled(world.host.dialogs.back().text) == "Orc");

    orc->hp = 0;
    World::add(world.encounter->items, "Torch");
    CHECK(run(search(world.game)));
    CHECK(names(world.encounter->items) == Names{"Torch", "Club"});
    CHECK_FALSE(world.encounter->items[1]->is_ready());
    CHECK(world.game.map->at(world.encounter->items[1]->map_x, 3).encounter == 1);
    CHECK(orc->items.empty());

    const auto secret = add_sound(world.encounter->triggers, Event::PreSearch, "secret");
    add_sound(world.encounter->triggers, Event::PostSearch, "end");
    world.host.clear();
    CHECK(run(search(world.game)));
    run(finish_search(world.game));
    CHECK(world.host.sounds == Names{"secret", "end"});
    make_fail(*secret);
    CHECK_FALSE(run(search(world.game)));
}

TEST_CASE("Searching removes traps") {
    World world;
    const auto count_found = [&](Collection<Trigger>& triggers, const char* phrase) {
        int found = 0;
        for (int i = 0; i < 1000; ++i) {
            triggers.clear();
            add_sound(triggers, Event::PostEnterEncounter, "Spikes")->set(Trigger::Trap, true);
            add_sound(triggers, Event::PostEnterEncounter, "Curtain");
            world.host.clear();
            run(search(world.game));
            const bool removed = triggers.size() == 1;
            CHECK((world.said() == phrase) == removed);
            CHECK(triggers[triggers.size() - 1]->name == "Curtain");
            found += removed ? 1 : 0;
        }
        return found;
    };
    world.hero->agility = 15;
    world.hero->will = 10;
    World::add(world.encounter->items, "Torch");
    CHECK(std::abs(count_found(world.encounter->triggers, "search.trap_here") - 250) < 60);
    world.encounter->triggers.clear();
    const auto chest = World::add_chest(world.encounter->items);
    CHECK(std::abs(count_found(chest->triggers, "search.trap_on_item") - 250) < 60);

    // The skill "Remove Traps" of the roster adds to the chance.
    const auto skill = world.hero->triggers.add();
    skill->type = static_cast<int>(Event::PreSearchTraps);
    Statement let;
    let.kind = static_cast<int>(Op::Let);
    let.b = {28, 70, 0, 29, 100};
    skill->statements.push_back(let);
    CHECK(count_found(chest->triggers, "search.trap_on_item") == 1000);
}

TEST_CASE("Random things are complete") {
    const GameFiles files = original_files();
    const ors::l10n::Dictionary words = russian({"rules"});
    ors::core::vb::Random random(7);
    std::set<std::string> found;
    // Those of 2.6.4 come after those of 2004.
    for (int number = 0; number < 10; ++number) {
        const Ruleset rules = number < 5 ? Ruleset{} : community_rules();
        const int family = 9 + number % 5;
        CAPTURE(number);
        for (int i = 0; i < 2000; ++i) {
            Item item;
            item.family = family;
            item.name = "Random";
            item.map_x = 5;
            make_random_item(random, rules, item);
            CHECK((item.family < 9 || item.family > 13));
            CHECK(item.name != "Random");
            CHECK(item.map_x == 5);
            CHECK(item.count > 0);
            CHECK(item.value >= 0);
            CHECK(item.contents() <= std::max(item.capacity, 0));
            if (found.insert(item.name + "|" + item.picture).second) {
                CAPTURE(item.name);
                CHECK_MESSAGE(files.find("Data/Graphics/Items/" + item.picture) != "",
                              item.picture);
                for (const char* grammar : {"nom", "acc"}) {
                    const auto translation = words.name(item.name, grammar);
                    REQUIRE(translation);
                    CHECK_FALSE(has_latin_letters(*translation));
                }
            }
        }
    }
    Item torch;
    torch.name = "Torch";
    make_random_item(random, {}, torch);
    CHECK(torch.name == "Torch");
}

TEST_CASE("Random things of 2.6.4 have a size") {
    ors::core::vb::Random random(3);
    int count = 0;
    int large = 0;
    std::set<BodySize> sizes;
    const auto make = [&](ItemFamily family, const Ruleset& rules) {
        Item item;
        item.family = static_cast<int>(family);
        make_random_item(random, rules, item);
        return item;
    };
    for (int i = 0; i < 20'000; ++i) {
        const bool is_weapon = i % 2 == 0;
        const Item item =
            make(is_weapon ? ItemFamily::RandomWeapon : ItemFamily::RandomArmor, community_rules());
        CAPTURE(item.name);
        if (is_weapon) {
            CHECK(item.wear_type() == Item::OneHand);
        } else {
            CHECK((item.wear_type() == Item::Body || item.wear_type() == Item::Shield));
        }
        const bool is_sword = item.name.ends_with("Sword");
        if (item.name.starts_with("Short")) {
            CHECK(item.fits_everybody());
        } else if (is_sword) {
            sizes.insert(item.size());
        } else if (!item.name.starts_with("Long")) {
            ++count;
            large += item.fits_everybody() ? 0 : 1;
        }
        if (!is_sword && !item.fits_everybody()) {
            CHECK(item.size() == BodySize::Huge);
        }
    }
    CHECK(sizes.size() == 5);
    CHECK(large > count / 12);
    CHECK(large < count / 8);
    for (int i = 0; i < 500; ++i) {
        CHECK(make(ItemFamily::RandomWeapon, {}).fits_everybody());
        CHECK(make(ItemFamily::RandomTreasure, community_rules()).fits_everybody());
    }
}

TEST_CASE("The treasures of 2.6.4 are the money of the world") {
    ors::core::vb::Random random(3);
    const auto coins = [&](const Ruleset& rules) {
        std::set<std::string> found;
        for (int i = 0; i < 500; ++i) {
            Item item;
            item.family = static_cast<int>(ItemFamily::RandomTreasure);
            make_random_item(random, rules, item);
            if (item.is_money()) {
                found.insert(item.name);
                if (item.name == rules.currency) {
                    CHECK(item.value == item.count);
                    CHECK(item.picture == rules.currency_picture);
                }
            }
        }
        return found;
    };
    using Found = std::set<std::string>;
    CHECK(coins({}) == Found{"Copper Coin", "Gold Coin", "Platnium Coin", "Silver Coin"});
    Ruleset rules = community_rules();
    CHECK(coins(rules) == Found{"Copper Coin", "Gold Coin", "Platinum Coin", "Silver Coin"});
    rules.currency = "Credits";
    rules.currency_picture = "card.bmp";
    rules.money_is_gold = false;
    CHECK(coins(rules) == Found{"Credits"});
}

TEST_CASE("Random weapons are those of the original") {
    // Int(Rnd * n) of the original for a sequence that begins at a known number.
    ors::core::vb::Random random(1);
    ors::core::vb::Random same(1);
    for (int i = 0; i < 500; ++i) {
        Item item;
        item.family = 9;
        make_random_item(random, {}, item);
        const int kind = same.below(9);
        constexpr std::array steps{5, 10, 7, 5, 10, 5, 8, 10, 3};
        constexpr std::array values{10, 3, 8, 5, 5, 1, 3, 5, 3};
        constexpr std::array codes{8, 2, 2, 2, 12, 7, 3, 7, 11};
        int value = same.below(steps[static_cast<std::size_t>(kind)]) +
                    values[static_cast<std::size_t>(kind)];
        int damage = codes[static_cast<std::size_t>(kind)];
        if (kind == 3) {
            CHECK(item.picture == (same.below(2) == 0 ? "staff.bmp" : "staff2.bmp"));
        } else if (kind == 8) {
            CHECK(item.picture == "wand" + std::to_string(same.below(8) + 1) + ".bmp");
        }
        if (same.below(20) > 10) {
            switch (same.below(13)) {
                case 1: damage = damage == 11 ? 6 : damage - 1; break;
                case 2:
                case 10:
                case 11: value *= 2; break;
                case 3: damage += damage < 6 ? 1 : 0; break;
                case 4:
                    ++damage;
                    value *= 3;
                    break;
                case 8:
                    damage = std::max(damage - 5, 0);
                    value /= 2;
                    break;
                case 12:
                    CHECK(item.attack_bonus == same.below(5));
                    damage += same.below(3);
                    value *= 10 + same.below(5);
                    break;
                default: break;
            }
        }
        CHECK(item.value == value);
        CHECK(item.damage == damage);
        REQUIRE(random.state() == same.state());
    }
}
