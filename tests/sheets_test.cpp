// The windows with properties: the robot fills them in, and the tests look at the objects.
#include <doctest/doctest.h>

#include <string>
#include <utility>
#include <vector>

#include "core/game/battlefield.h"
#include "core/model/file_format.h"
#include "core/model/names.h"
#include "data_files.h"
#include "running_editor.h"

namespace core = ors::core;
using namespace ors::creator;
using namespace ors::tests;

using enum Kind;
using core::ItemFamily;

namespace {

/// A new tome with a robot that opens the sheets. The tome begins with one map, "Regular Dungeon
/// I".
struct Author : RunningEditor {
    explicit Author(const std::string& community = {})
        : RunningEditor({}, community),
          area{{Area, tome().areas[0]->index}},
          map(area / Step{Map, tome().areas[0]->plot->maps[0]->index}) {}

    template <class T>
    T& get(const Path& place) {
        const auto object = document().find(place).as<T>();
        REQUIRE(object);
        return *object;
    }
    /// A new object with its window.
    Path add(const Path& owner, Kind kind) {
        const auto place = document().add(owner, kind);
        REQUIRE(place);
        document().commit();
        open(*place);
        return *place;
    }
    void open(const Path& place) {
        desk().open(place);
        play("wait 2");
    }
    void choose(const std::string& field, const std::string& name) {
        play("click " + field + "\nwait 2\nclick \"choice " + name + "\"");
    }
    void choose_file(const std::string& field, const std::string& name) {
        play("click " + field + "\nwait 2\ntype " + name.substr(0, name.find('.')) +
             "\nwait 2\nclick \"file " + name + "\"");
    }

    Path area;
    Path map;
};

}  // namespace

TEST_CASE("The sheet of a tome") {
    Author author;
    author.open({});
    author.play(
        "set field.name Far Away\nset tome.comments Long ago\nset tome.party_size 12\n"
        "set tome.level 3\nset tome.turn 7\nset tome.day 8\nset tome.moon 9\nset tome.year 1234");
    CHECK(author.tome().name == "Far Away");
    CHECK(author.workshop().title() == "Far Away*");
    CHECK(author.tome().comments == "Long ago");
    CHECK(author.tome().party_size == 9);  // there are no more places
    CHECK(author.tome().party_average_level == 3);
    CHECK(author.tome().turn == 7);
    CHECK(author.tome().cycle == 8);
    CHECK(author.tome().moon == 9);
    CHECK(author.tome().year == 1234);

    // The party begins at another door.
    author.choose("way.entry", "Down Staricase (9,27)");
    CHECK(author.tome().entry_index == 2);
    author.shot("sheet_tome");
    author.play("key ctrl+z");
    CHECK(author.tome().entry_index != 2);
    CHECK(author.tome().year == 1234);
    CHECK(author.document().knows_everything());
}

TEST_CASE("Journal entries, factoids and areas have few properties") {
    Author author;
    const Path entry = author.add({}, Journal);
    author.play("set journal.text The king is dead.");
    CHECK(author.get<core::Journal>(entry).text == "The king is dead.");
    const Path factoid = author.add({}, Factoid);
    author.play("set factoid.text Long live the king!");
    CHECK(author.get<core::Factoid>(factoid).text == "Long live the king!");
    author.open(author.area);
    author.play("set field.name The Castle");
    CHECK(author.get<core::Area>(author.area).name == "The Castle");
    author.play("double \"part Regular Dungeon I\"");
    CHECK(author.workshop().sheets().count() == 4);
    author.shot("sheet_from_sheet");
    CHECK(author.document().knows_everything());
}

TEST_CASE("The sheet of a map") {
    Author author;
    author.open(author.map);
    const auto map = [&]() -> core::Map& { return author.get<core::Map>(author.map); };
    const int width = map().last_x();
    const core::Cell corner = map().at(0, 0);

    SUBCASE("has its size") {
        author.play("set field.name Cellar\nset field.comments Dark\nset map.width 12");
        CHECK(map().name == "Cellar");
        CHECK(map().comments == "Dark");
        CHECK(map().last_x() == 11);
        CHECK(map().at(0, 0).bottom == corner.bottom);
        // The first digit of a number is no width yet, so nothing is lost.
        author.play("set map.height 40\nkey ctrl+z\nkey ctrl+z");
        CHECK(map().last_x() == width);
        author.play("set map.width 1000");
        CHECK(map().last_x() == 249);
    }
    SUBCASE("has a picture for its tiles") {
        author.choose("map.kind", "Building");
        CHECK(map().kind() == core::Map::Kind::Building);
        author.choose_file("map.picture", "badlands.bmp");
        CHECK(map().picture == "badlands.bmp");
        author.play("click map.make_tiles");
        CHECK(map().tiles.size() > 20);
        CHECK(map().at(0, 0).bottom == 0);
        author.shot("sheet_map");
        author.play("key ctrl+z\nkey ctrl+z");
        CHECK(map().tiles.size() == 13);
        CHECK(map().at(0, 0).bottom == corner.bottom);
    }
    SUBCASE("has runes") {
        author.play("click page.runes\nset rune.0 11\nset rune.19 12\nclick map.runes");
        CHECK(map().runes[0] == 11);
        CHECK(map().runes[19] == 12);
        CHECK(map().is(core::Map::NoRunes));
    }
    SUBCASE("tells the generator what to make") {
        author.play(
            "click page.generation\nclick map.upon_entry\nclick map.append\n"
            "set map.made_width 21\nset map.made_height 22\nset map.made_encounters 9");
        CHECK(map().is(core::Map::UponEntry));
        CHECK(map().is(core::Map::Append));
        CHECK(map().default_width == 20);
        CHECK(map().default_height == 21);
        CHECK(map().default_encounters == 9);
        author.choose("challenge.party", "7–9 heroes");
        author.choose("challenge.level", "4–6");
        author.choose("map.layout", "Huge Cavern");
        CHECK(map().style == 3 + 1 * 4);
        CHECK(map().default_style == 4);
    }
    CHECK(author.document().knows_everything());
}

TEST_CASE("Sheets of tiles") {
    Author author;
    const Path place = author.add(author.map, Tile);
    const auto tile = [&]() -> core::Tile& { return author.get<core::Tile>(place); };
    author.play(
        "set field.name Gate\nclick tile.picture\nwait 2\nclick \"tile 7\"\n"
        "click \"no_way 0\"\nclick \"no_view 3\"\nset tile.chance 40\nclick \"tile.keys 2\"\n"
        "click tile.swap\nwait 2\nclick \"tile 5\"");
    CHECK(tile().name == "Gate");
    CHECK(tile().picture_index == 7);
    CHECK(tile().blocks_way(0));
    CHECK_FALSE(tile().blocks_way(1));
    CHECK(tile().blocks_view(3));
    CHECK(tile().chance == 40);
    CHECK(tile().keys() == 16);
    CHECK(tile().swap_tile == 5);
    author.choose("tile.terrain", "Swamp");
    author.choose("tile.cost", "3 turns");
    CHECK(tile().terrain_type == 13);
    CHECK(tile().movement_cost() == 30);
    author.choose("tile.style", "Left Door");
    CHECK(tile().style == 5);
    author.shot("sheet_tile");

    const Path tiles = author.add(author.map, TileSet);
    author.play("set field.name In the mud");
    author.choose_file("tile_set.picture", "MudCave.BMP");
    CHECK(author.get<core::TileSet>(tiles).picture == "MudCave.BMP");
    author.shot("sheet_tile_set");
    author.open(place);
    author.choose("tile.set", "In the mud");
    CHECK(tile().tile_set == tiles.back().index);
    CHECK(author.document().knows_everything());
}

TEST_CASE("The sheet of an entry point tells whether it can work") {
    Author author;
    const Path place = author.map / Step{EntryPoint, 1};
    author.open(place);
    const auto entry = [&]() -> core::EntryPoint& { return author.get<core::EntryPoint>(place); };
    CHECK(entry().area_index == 0);
    author.play("set field.name Hatch\nset entry.description It smells.\nclick entry.no_sign");
    CHECK(entry().name == "Hatch");
    CHECK(entry().description == "It smells.");
    CHECK(entry().is(core::EntryPoint::NoExitSign));
    author.choose("entry.style", "Exit down");
    CHECK(entry().style() == 2);
    author.choose("way.area", "Area1");
    CHECK(entry().area_index == 1);
    CHECK(entry().map_index == author.map.back().index);
    CHECK(entry().entry_index == 1);
    author.choose("way.entry", "Down Staricase (9,27)");
    CHECK(entry().entry_index == 2);
    author.shot("sheet_entry");

    // There is a wall in the corner, and the party cannot be outside of the map.
    author.play("set entry.x 0\nset entry.y 99\nclick entry.closed");
    CHECK(entry().map_x == 0);
    CHECK(entry().map_y == author.get<core::Map>(author.map).last_y());

    author.choose("way.area", "Chosen by the wizard of new tomes");
    CHECK(entry().area_index == -1);
    author.choose("entry.kind", "Wilderness");
    CHECK(entry().map_style() == 1);
    author.choose("way.area", "Out of the tome");
    CHECK(entry().area_index == 0);
    CHECK(entry().map_index == 0);
    CHECK(author.document().knows_everything());
}

TEST_CASE("The sheet of an encounter") {
    Author author;
    const Path place = author.add(author.map, Encounter);
    const auto encounter = [&]() -> core::Encounter& { return author.get<core::Encounter>(place); };
    SUBCASE("has texts and habits") {
        author.play(
            "set field.name Old Well\nset encounter.first_entry You hear a voice.\n"
            "set encounter.second_entry It is quiet.\n"
            "click encounter.active\nclick encounter.can_talk\nclick encounter.show_name\n"
            "click encounter.entered\nclick encounter.dark");
        CHECK(encounter().name == "Old Well");
        CHECK(encounter().first_entry == "You hear a voice.");
        CHECK(encounter().second_entry == "It is quiet.");
        CHECK_FALSE(encounter().is_active());
        CHECK(encounter().is(core::Encounter::CanTalk));
        CHECK(encounter().is(core::Encounter::UseHint));
        CHECK(encounter().is(core::Encounter::HaveEntered));
        CHECK(encounter().is(core::Encounter::Dark));
        // Scripts would find only one of them.
        const std::string name = author.get<core::Map>(author.map).encounters[0]->name;
        author.play("set field.name " + name + "\nclick encounter.same_name");
    }
    SUBCASE("has a field for battles") {
        author.play(
            "click page.battle\nclick encounter.can_flee\nset encounter.chance_to_flee 70\n"
            "click field_of_battle.1\nclick \"cell 3,4\"\nclick field_of_battle.2\n"
            "drag \"cell 0,0\" \"cell 0,1\"\nclick field_of_battle.3\nclick \"cell 14,13\"\n"
            "click \"cell 7,7\"\nright \"cell 7,7\"");
        CHECK(encounter().is(core::Encounter::CanFlee) == false);
        CHECK(encounter().chance_to_flee == 70);
        const core::Field field = core::Field::of(encounter());
        CHECK(field.at({3, 4}) == core::Field::Blocked);
        CHECK(field.at({0, 0}) == core::Field::ForParty);
        CHECK(field.at({0, 1}) == core::Field::ForParty);
        CHECK(field.at({14, 13}) == core::Field::ForEnemies);
        CHECK(field.at({7, 7}) == core::Field::Free);
        author.choose_file("encounter.wallpaper", "cavern1.BMP");
        CHECK(encounter().picture() == "cavern1.BMP");
        CHECK(core::Field::of(encounter()).at({3, 4}) == core::Field::Blocked);
        author.shot("sheet_battle");
        author.play("click field_of_battle.clear");
        CHECK(core::Field::of(encounter()).at({3, 4}) == core::Field::Free);
        CHECK(encounter().picture() == "cavern1.BMP");
        // Every click was a step of its own, and the whole way over two cells was one.
        author.play("key ctrl+z\nkey ctrl+z\nkey ctrl+z\nkey ctrl+z\nkey ctrl+z");
        CHECK(core::Field::of(encounter()).at({14, 13}) == core::Field::Free);
        CHECK(core::Field::of(encounter()).at({0, 1}) == core::Field::ForParty);
        author.play("key ctrl+z");
        CHECK(core::Field::of(encounter()).at({0, 0}) == core::Field::Free);
        CHECK(core::Field::of(encounter()).at({3, 4}) == core::Field::Blocked);
    }
    SUBCASE("tells the generator what to make") {
        const Path theme = author.add(author.map, Theme);
        author.play(
            "set field.name Rats\nset field.comments Many\nset theme.encounters 4\n"
            "click theme.quest\nclick theme.major");
        author.choose("challenge.party", "1 hero");
        author.choose("challenge.level", "10 and more");
        const auto& rats = author.get<core::Theme>(theme);
        CHECK(rats.name == "Rats");
        CHECK(rats.comments == "Many");
        CHECK(rats.coverage == 4);
        CHECK(rats.style == 12);
        CHECK(core::has_bit(rats.flags, core::Theme::Quest));
        CHECK(core::has_bit(rats.flags, core::Theme::Major));
        author.shot("sheet_theme");

        author.open(place);
        author.play(
            "click page.generation\nclick encounter.upon_entry\nclick encounter.makes_creatures\n"
            "click encounter.makes_items\nclick encounter.makes_triggers\n"
            "click encounter.makes_text");
        author.choose("encounter.class", "Merchant");
        author.choose("encounter.theme", "Rats");
        CHECK(encounter().is(core::Encounter::GenerateUponEntry));
        CHECK(encounter().is(core::Encounter::RegenCreatures));
        CHECK(encounter().is(core::Encounter::RegenItems));
        CHECK(encounter().is(core::Encounter::RegenTriggers));
        CHECK(encounter().is(core::Encounter::RegenDescription));
        CHECK(encounter().classification == 4);
        CHECK(encounter().parent_theme == theme.back().index);
    }
    CHECK(author.document().knows_everything());
}

TEST_CASE("The sheet of a creature") {
    Author author;
    const Path encounter = *author.document().add(author.map, Encounter);
    const Path place = author.add(encounter, Creature);
    const auto creature = [&]() -> core::Creature& { return author.get<core::Creature>(place); };

    SUBCASE("shows its face") {
        author.play(
            "set creature.name Ida\nset creature.race Bear\nset creature.comments Growls\n"
            "click creature.male\nclick creature.friendly\nclick creature.guard\n"
            "click creature.inanimate\nclick creature.stays_in_tome\nclick creature.on_adventure\n"
            "click creature.by_computer\nclick creature.aggressive");
        CHECK(creature().name == "Ida");
        CHECK(creature().race == "Bear");
        CHECK(creature().comments == "Growls");
        CHECK(creature().is(core::Creature::Friendly));
        CHECK_FALSE(creature().is(core::Creature::Guard));
        CHECK(creature().is(core::Creature::Inanimate));
        CHECK(creature().is(core::Creature::RequiredInTome));
        CHECK(creature().on_adventure());
        CHECK_FALSE(creature().is(core::Creature::DmControlled));
        CHECK_FALSE(creature().is(core::Creature::Aggressive));
        CHECK_FALSE(creature().is(core::Creature::Male));
        author.choose_file("creature.picture", "bear1.BMP");
        CHECK(creature().picture() == "bear1.BMP");
        const int left = creature().face_left;
        author.play("click creature.face");
        CHECK(creature().face_left != left);
        author.shot("sheet_creature");
        author.choose_file("creature.portrait", "bear2.bmp");
        CHECK(creature().picture() == "bear1.BMP");
        CHECK(creature().portrait() == "bear2.bmp");
    }
    SUBCASE("has abilities") {
        author.play(
            "click page.abilities\nset creature.strength 21\nset creature.agility 22\n"
            "set creature.will 23\nset creature.health_max 30\nset creature.health 99\n"
            "set creature.eternium 5\nset creature.level 4\nset creature.points 700\n"
            "set creature.skill_points 8\nclick creature_family.3");
        CHECK(creature().strength == 21);
        CHECK(creature().agility == 22);
        CHECK(creature().will == 23);
        CHECK(creature().hp_max == 30);
        CHECK(creature().hp == 30);
        CHECK(creature().eternium == 5);
        CHECK(creature().level == 4);
        CHECK(creature().experience == 700);
        CHECK(creature().skill_points == 8);
        CHECK(creature().is_family(3));
        author.play("set creature.health_max 12");
        CHECK(creature().hp == 12);
        author.choose("creature.size", "Huge");
        CHECK(creature().body_size() == core::BodySize::Huge);
        author.choose("creature.rank", "In the middle");
        CHECK(creature().combat_rank() == 2);
        if (!creature().is_family(0)) {
            author.play("click creature_family.0");
        }
        author.play(
            "set vice.lunacy 1\nset vice.revelry 2\nset vice.wrath 3\nset vice.pride 4\n"
            "set vice.greed 5\nset vice.lust 6");
        CHECK(creature().lunacy == 1);
        CHECK(creature().revelry == 2);
        CHECK(creature().wrath == 3);
        CHECK(creature().pride == 4);
        CHECK(creature().greed == 5);
        CHECK(creature().lust == 6);
        author.shot("sheet_abilities");
    }
    SUBCASE("has a body") {
        author.play("click page.armor\nset \"protection 8\" -20");
        CHECK(creature().body[7].resistance == -20);
        author.play("click \"part 8\"\nwait 2\nclick \"choice Tentacle\"");
        CHECK(core::body_part_name(creature().body[7].type) == "Tentacle");
        author.choose("damage.4", "Double damage");
        CHECK(creature().resistance_type_bonus(3) == 11);
        author.choose("damage.8", "Immune");
        CHECK(creature().resistance_type_bonus(7) == 10);
        author.shot("sheet_body");
    }
    SUBCASE("has sounds") {
        author.play("click page.sounds");
        author.choose_file("sound.hit", "Hit.wav");
        CHECK(creature().hit_sound == "Hit.wav");
        author.play("click sound.hit.play");
        author.shot("sheet_sounds");
    }
    CHECK(author.document().knows_everything());
}

TEST_CASE("Somebody has something to say") {
    Author author;
    const Path encounter = *author.document().add(author.map, Encounter);
    const Path creature = *author.document().add(encounter, Creature);
    const Path other = *author.document().add(creature, Conversation);
    const Path place = author.add(creature, Conversation);
    author.play(
        "set field.name Gossip\nset conversation.first_talk Who are you?\n"
        "set conversation.second_talk You again?\nclick conversation.current");
    const auto& gossip = author.get<core::Conversation>(place);
    CHECK(gossip.name == "Gossip");
    CHECK(gossip.first_talk == "Who are you?");
    CHECK(gossip.second_talk == "You again?");
    CHECK(author.get<core::Creature>(creature).current_conversation == place.back().index);

    const Path first = author.add(place, Topic);
    author.play("set topic.say Bye.\nset topic.reply Good riddance.\nclick topic.enabled");
    const auto topic = [&]() -> core::Topic& { return author.get<core::Topic>(first); };
    CHECK(topic().say == "Bye.");
    CHECK(topic().reply == "Good riddance.");
    CHECK(topic().enabled == 0);
    author.play("click topic.enabled");
    CHECK(topic().enabled == -1);
    author.choose("topic.action", "The talk ends");
    CHECK(topic().action == static_cast<int>(core::Topic::Action::EndConversation));
    author.choose("topic.action", "Another conversation begins");
    CHECK(topic().action_ref == other.back().index);
    author.choose("topic.goal", "Gossip");
    CHECK(topic().action_ref == place.back().index);
    author.shot("sheet_topic");
    CHECK(author.document().knows_everything());
}

TEST_CASE("The sheet of a thing follows its kind") {
    Author author;
    const Path encounter = *author.document().add(author.map, Encounter);
    const Path place = author.add(encounter, Item);
    const auto item = [&]() -> core::Item& { return author.get<core::Item>(place); };
    author.play(
        "set field.name Thing\nset item.comments Odd\nclick item.use_description\n"
        "click item.can_combine\nset item.count 3\nset item.value 12\nset item.weight 13\n"
        "set item.bulk 14\nset item.capacity 15\nclick item.soft\nclick item.ready");
    CHECK(item().name == "Thing");
    CHECK(item().comments == "Odd");
    CHECK(item().is(core::Item::UseDescription));
    CHECK(item().is(core::Item::CanCombine));
    CHECK(item().count == 3);
    CHECK(item().value == 12);
    CHECK(item().own_weight == 13);
    CHECK(item().own_bulk == 14);
    CHECK(item().capacity == 15);
    CHECK(item().is(core::Item::SoftCapacity));
    CHECK(item().is_ready());
    author.choose_file("item.picture", "AKAmulet02.bmp");
    CHECK(item().picture == "AKAmulet02.bmp");
    author.shot("sheet_item");

    author.play("click page.class");
    author.choose("item.family", "Weapon (Melee)");
    CHECK(item().is_family(ItemFamily::Weapon));
    author.play(
        "set item.attack 5\nset item.action_points 6\nset item.defense 7\nclick item.two_hands\n"
        "set item.damage_bonus -8");
    author.choose("item.range", "Medium");
    author.choose("item.damage_type", "Fire");
    author.choose("item.damage", "2d6");
    CHECK(item().attack_bonus == 5);
    CHECK(item().stored_action_points == 6);
    CHECK(item().defense == 7);
    CHECK(item().wear_type() == core::Item::TwoHands);
    CHECK(item().damage_bonus == -8);
    CHECK(item().range_type() == 1);
    CHECK(item().damage_type() == 4);
    CHECK(core::Dice::from_code(item().damage - 1).text() == "2d6");
    author.shot("sheet_weapon");

    author.choose("item.family", "Weapon (Ranged)");
    author.choose("item.ammunition", "Large bullets");
    CHECK(item().is_shooter());
    CHECK(item().shoot_type() == 5);
    CHECK(item().damage_bonus == -8);
    author.choose("item.family", "Weapon (Ammo)");
    CHECK(item().is_ammo());
    author.shot("sheet_ammunition");

    author.choose("item.family", "Armor");
    CHECK(item().damage_bonus == 0);
    author.choose("item.place", "Boots");
    author.play("set item.resistance 9");
    author.choose("item.protects_from", "Cold");
    author.choose("item.protection", "50 %");
    CHECK(item().wear_type() == core::Item::Boots);
    CHECK(item().resistance == 9);
    CHECK(item().resistance_type() == 3);
    CHECK(item().resistance_bonus() == 5);
    author.shot("sheet_armor");

    author.choose("item.family", "Key");
    author.play("click \"item.keys 1\"\nclick \"item.keys 5\"");
    CHECK(item().keys() == 8 + 128);
    author.shot("sheet_key");
    author.choose("item.family", "Random Gems");
    author.shot("sheet_random");
    CHECK(author.document().knows_everything());
}

TEST_CASE("The sheet of a trigger") {
    Author author;
    const Path place = author.add({}, Trigger);
    const auto trigger = [&]() -> core::Trigger& { return author.get<core::Trigger>(place); };
    author.play("set field.name Dawn\nset trigger.comments Every day\nclick trigger_style.0");
    author.choose("trigger.event", "Post-TurnCycle");
    CHECK(trigger().name == "Dawn");
    CHECK(trigger().comments == "Every day");
    CHECK(trigger().event() == core::Event::PostTurnCycle);
    CHECK(trigger().is(core::Trigger::Curse));

    author.choose("trigger.life", "Several times");
    CHECK(trigger().turns == 2);
    author.play("set trigger.charges 5");
    author.shot("sheet_trigger");
    author.choose("trigger.life", "Several turns");
    CHECK(trigger().turns == 5);
    CHECK(trigger().is(core::Trigger::Timed));
    author.play("set trigger.turns 9\nclick trigger.is_trap\nset trigger.skill_points 4");
    CHECK(trigger().turns == 9);
    CHECK(trigger().is(core::Trigger::Trap));
    CHECK(trigger().skill_points == 4);
    author.choose("trigger.life", "Once");
    CHECK(trigger().turns == 1);
    CHECK_FALSE(trigger().is(core::Trigger::Timed));
    author.choose("trigger.life", "Always");
    CHECK(trigger().turns == 0);

    author.play("click trigger.is_skill\nset trigger.price 10\nset trigger.skill_level 3");
    CHECK(trigger().is(core::Trigger::Skill));
    CHECK(trigger().turns == 10);
    CHECK(trigger().skill_points == 30);
    author.play("set trigger.price 20");  // it still knows three levels
    CHECK(trigger().skill_points == 60);
    author.shot("sheet_skill");
    CHECK(author.document().knows_everything());
}

TEST_CASE("The generator works while the author looks") {
    Author author;
    const auto map = [&]() -> core::Map& { return author.get<core::Map>(author.map); };
    const auto undead = core::open_file<core::Theme>(
        "undead.rsr", author.desk().files().read("Library/Fazzits Games/Undead Fill.rsr"));
    REQUIRE(undead);
    const Path theme = *author.document().insert(author.map, Object(undead));
    author.open(author.map);
    author.play(
        "click page.generation\nset map.made_width 24\nset map.made_height 24\n"
        "set map.made_encounters 6\nclick map.make\nwait 3");
    author.shot("sheet_generator");
    REQUIRE(map().encounters.size() == 6);
    const core::Encounter& first = *map().encounters[0];
    const Path room = author.map / Step{Encounter, first.index};
    CHECK(first.parent_theme == theme.back().index);

    // Others may live in one room, or in all of them.
    const auto life = [&] { return core::to_bytes(author.get<core::Encounter>(room)); };
    std::string former = life();
    author.open(room);
    author.play("click page.generation\nclick encounter.make\nwait 3");
    author.shot("sheet_encounter_made");
    CHECK(life() != former);
    former = life();
    author.open(theme);
    author.shot("sheet_theme_made");
    author.play("click theme.make\nwait 3");
    CHECK(life() != former);
    author.play("key ctrl+z\nwait 3");
    CHECK(life() == former);
    author.play("key ctrl+z\nkey ctrl+z\nwait 3");
    CHECK(map().encounters.size() == 1);

    // Without a corner nothing can be built, and the button does nothing.
    for (const auto& tile : map().tiles) {
        tile->style = tile->style == 2 ? 0 : tile->style;
    }
    author.document().touch(author.map);
    author.open(author.map);
    author.play("click page.generation\nclick map.make\nwait 3");
    author.shot("sheet_generator_poor");
    CHECK(map().encounters.size() == 1);
    CHECK(author.document().knows_everything());
}

TEST_CASE("Something random becomes real") {
    Author author;
    const Path encounter = *author.document().add(author.map, Encounter);
    const Path place = author.add(encounter, Item);
    author.play("click page.class");
    author.choose("item.family", "Random Weapon");
    author.play("click item.make\nwait 3");
    author.shot("sheet_item_made");
    const auto item = [&]() -> core::Item& { return author.get<core::Item>(place); };
    CHECK((item().is_family(ItemFamily::Weapon) || item().is_shooter() || item().is_ammo()));
    CHECK(item().name != "Item1");
    author.play("key ctrl+z\nwait 3");
    CHECK(item().is_family(ItemFamily::RandomWeapon));

    const Path creature = author.add(encounter, Creature);
    author.play("click page.abilities\nset creature.level 4\nclick creature.usual_points");
    CHECK(author.get<core::Creature>(creature).experience == 355);
    author.play("key ctrl+z\nwait 2");
    CHECK(author.get<core::Creature>(creature).experience == 0);
    CHECK(author.document().knows_everything());
}

TEST_CASE("Parts of an object are in its sheet too") {
    Author author;
    const Path place = author.add(author.map, Encounter);
    const auto encounter = [&]() -> core::Encounter& { return author.get<core::Encounter>(place); };
    author.play("click folder.creature\nclick new.creature");
    REQUIRE(encounter().creatures.size() == 1);
    // The new one has a window, its owner is one click away.
    CHECK(author.workshop().sheets().count() == 2);
    const std::string name = encounter().creatures[0]->name;
    author.play("click \"owner encounter\"\nclick \"part " + name + "\"\nkey ctrl+c\nkey ctrl+v");
    CHECK(encounter().creatures.size() == 2);
    author.play("right \"part " + name + "\"\nclick command.delete");
    CHECK(encounter().creatures.size() == 1);
    CHECK(author.workshop().sheets().count() == 1);  // nothing is left of the window either
    author.play("key ctrl+z\nkey ctrl+z\nkey ctrl+z\nkey ctrl+z");
    CHECK(author.document().is_saved());
    CHECK(author.workshop().sheets().count() == 0);

    author.open({});
    author.open(author.map);
    author.play("click menu.windows\nclick menu.close_all");
    CHECK(author.workshop().sheets().count() == 0);
}

TEST_CASE("Every sheet opens in both languages") {
    for (const bool community : {false, true}) {
        if (community && !has_community_data()) {
            continue;
        }
        Author author(community ? ORS_COMMUNITY_DATA : "");
        const Path encounter = *author.document().add(author.map, Encounter);
        const Path creature = *author.document().add(encounter, Creature);
        const Path talk = *author.document().add(creature, Conversation);
        for (const auto& [owner, kind] :
             std::vector<std::pair<Path, Kind>>{{{}, Journal},
                                                {{}, Factoid},
                                                {{}, Trigger},
                                                {author.map, Tile},
                                                {author.map, TileSet},
                                                {author.map, EntryPoint},
                                                {author.map, Theme},
                                                {encounter, Item},
                                                {talk, Topic}}) {
            author.add(owner, kind);
        }
        for (const Path& place : {Path{}, author.area, author.map, encounter, creature, talk}) {
            author.open(place);
        }
        CHECK(author.workshop().sheets().count() == 15);
        author.play("click menu.options\nclick menu.language\nwait 20\nclick \"language ru\"");
        author.play("wait 5");
        CHECK(author.workshop().sheets().count() == 15);
        CHECK(author.document().knows_everything());
    }
}
