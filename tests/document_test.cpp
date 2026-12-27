// What the editor does with whole objects of a tome: new ones, copies, order, undo and files.
#include <doctest/doctest.h>

#include <algorithm>
#include <cstddef>
#include <memory>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#include "core/files.h"
#include "core/game/tomes.h"
#include "core/model/children.h"
#include "core/model/file_format.h"
#include "core/player_files.h"
#include "core/vb.h"
#include "creator/document.h"
#include "creator/objects.h"
#include "data_files.h"

namespace core = ors::core;
using namespace ors::creator;
using namespace ors::tests;

using enum Kind;

namespace {

Document::ReadFile reader(const core::GameFiles& files) {
    return [&files](const std::string& name) { return files.read(name); };
}

std::unique_ptr<Document> empty_tome(bool community = false) {
    return Document::create([](const std::string&) { return std::nullopt; }, community);
}

const Path first_area{{Area, 1}};
const Path first_map{{Area, 1}, {Map, 1}};
const Path first_encounter{{Area, 1}, {Map, 1}, {Encounter, 1}};

template <class T>
std::shared_ptr<T> get(const Document& document, const Path& place) {
    return document.find(place).as<T>();
}

std::vector<Path> places_in(const Document& document) {
    std::vector<Path> places;
    visit_places(document.tome(), {},
                 [&](const Path& place, const Object& /*object*/) { places.push_back(place); });
    return places;
}

/// The contents of all files, as they would be saved.
std::vector<std::string> contents(const Document& document) {
    std::vector<std::string> result{core::to_bytes(*document.tome())};
    for (const auto& area : document.tome()->areas) {
        result.push_back(area->plot ? core::to_bytes(*area->plot) : "closed");
    }
    return result;
}

}  // namespace

TEST_CASE("The table of parts knows the same lists as the model") {
    const auto document = empty_tome(true);
    const auto check = [&](const Object& object, Kind owner) {
        std::vector<Kind> lists;
        object.visit([&](auto& real) {
            core::visit_lists(
                real, [&](const auto& list) { lists.push_back(kind_of<PartOf<decltype(list)>>); });
        });
        CAPTURE(static_cast<int>(owner));
        CHECK(lists.size() == parts_of(owner).size());
        CHECK(std::ranges::all_of(lists, [&](Kind part) { return can_hold(owner, part); }));
    };
    check(document->tome(), Tome);
    check(document->find(first_area), Area);
    check(document->find(first_map), Map);
    check(Object(std::make_shared<core::TileSet>()), TileSet);
    check(Object(std::make_shared<core::Tile>()), Tile);
    check(Object(std::make_shared<core::EntryPoint>()), EntryPoint);
    check(Object(std::make_shared<core::Theme>()), Theme);
    check(Object(std::make_shared<core::Encounter>()), Encounter);
    check(Object(std::make_shared<core::Creature>()), Creature);
    check(Object(std::make_shared<core::Item>()), Item);
    check(Object(std::make_shared<core::Trigger>()), Trigger);
    check(Object(std::make_shared<core::Conversation>()), Conversation);
    check(Object(std::make_shared<core::Topic>()), Topic);
    check(Object(std::make_shared<core::Factoid>()), Factoid);
    check(Object(std::make_shared<core::Journal>()), Journal);
}

TEST_CASE("A new tome") {
    const core::GameFiles files = original_files();
    SUBCASE("Like in the original") {
        const auto document = Document::create(reader(files), false);
        CHECK(document->tome()->name == "Untitled");
        CHECK(document->folder().empty());
        CHECK(get<core::Map>(*document, {{Area, 1}, {Map, 2}})->name == "Regular Dungeon I");
        CHECK(document->is_saved());
    }
    SUBCASE("Without its file") {
        const auto document = empty_tome();
        const auto& tome = *document->tome();
        const auto map = get<core::Map>(*document, first_map);
        CHECK(std::vector{tome.area_index, tome.map_index, tome.entry_index} ==
              std::vector{1, 1, 1});
        CHECK(map->entry_points.size() == 1);
        CHECK(map->encounters.size() == 1);
        CHECK(map->version == 0);
        CHECK(get<core::Map>(*empty_tome(true), first_map)->version == 260);
    }
}

TEST_CASE("New objects have names and numbers of their own") {
    const auto document = empty_tome();
    const auto before = contents(*document);

    const Path wolf = *document->add(first_encounter, Creature);
    CHECK(wolf == first_encounter / Step{Creature, 1});
    CHECK(get<core::Creature>(*document, wolf)->name == "Creature1");
    const Path talk = *document->add(wolf, Conversation);
    const Path topic = *document->add(talk, Topic);
    CHECK(get<core::Conversation>(*document, talk)->name == "Convo1");
    CHECK(get<core::Topic>(*document, topic)->say == "You say....");
    CHECK(document->add(topic, Factoid));
    CHECK(document->add(first_encounter, Creature)->back().index == 2);
    CHECK(document->knows_everything());

    // An area is new together with a map and a place to enter it.
    const Path area = *document->add({}, Area);
    CHECK(area == Path{{Area, 2}});
    CHECK(get<core::Area>(*document, area)->name == "Area2");
    CHECK(get<core::EntryPoint>(*document, area / Step{Map, 1} / Step{EntryPoint, 1}));

    // Not everything can be everywhere.
    CHECK_FALSE(document->add(wolf, Encounter));
    CHECK_FALSE(document->add(topic / Step{Factoid, 1}, Trigger));
    CHECK_FALSE(document->add(first_encounter / Step{Creature, 9}, Item));

    CHECK_FALSE(document->is_saved());
    while (document->can_undo()) {
        document->undo();
    }
    CHECK(contents(*document) == before);
    CHECK(document->is_saved());
}

TEST_CASE("Versions of new objects") {
    for (const bool community : {false, true}) {
        CAPTURE(community);
        const auto document = empty_tome(community);
        const auto creature =
            get<core::Creature>(*document, *document->add(first_encounter, Creature));
        CHECK(creature->version == (community ? 260 : 0));
        CHECK(creature->infos.version == (community ? 261 : 0));
        CHECK(creature->is(core::Creature::RequiredInTome) == community);
        const auto map = get<core::Map>(*document, *document->add(first_area, Map));
        CHECK(map->version == (community ? 260 : 0));
        // Wandering creatures are only in files of 2.6.x.
        CHECK(document->add(first_map, Creature).has_value() == community);
    }
}

TEST_CASE("The first free number of a tile set") {
    const auto document = empty_tome();
    for (int i = 0; i < 3; ++i) {
        document->add(first_map, TileSet);
    }
    document->remove(first_map / Step{TileSet, 2});
    CHECK(*document->add(first_map, TileSet) == first_map / Step{TileSet, 2});
    CHECK(*document->add(first_map, TileSet) == first_map / Step{TileSet, 4});
}

TEST_CASE("Copies") {
    const auto document = empty_tome();
    const Path wolf = *document->add(first_encounter, Creature);
    document->add(wolf, Item);
    get<core::Creature>(*document, wolf)->name = "Wolf";
    document->touch(wolf);
    CHECK(document->commit());
    CHECK_FALSE(document->commit());

    const Object clip = copy_of(document->find(wolf));
    const auto name = [&](const std::optional<Path>& place) {
        return get<core::Creature>(*document, *place)->name;
    };
    CHECK(name(document->paste(first_encounter, clip)) == "Wolf 1");
    CHECK(name(document->paste(first_encounter, clip)) == "Wolf 2");
    CHECK(name(document->insert(first_encounter, clip)) == "Wolf");
    // It is a copy with everything inside: the first one may change.
    get<core::Item>(*document, wolf / Step{Item, 1})->name = "Fang";
    document->touch(wolf);
    document->commit();
    const Path third = first_encounter / Step{Creature, 3};
    CHECK(get<core::Item>(*document, third / Step{Item, 1})->name == "Item1");
    CHECK_FALSE(document->paste(wolf, clip));
    CHECK(document->knows_everything());

    // The copy of an area has maps of its own. In the original it was the same map twice.
    const Path area = *document->paste({}, copy_of(document->find(first_area)));
    CHECK(get<core::Area>(*document, area)->name == "Area1 1");
    get<core::Map>(*document, area / Step{Map, 1})->name = "Another";
    CHECK(get<core::Map>(*document, first_map)->name == "Map1");
}

TEST_CASE("Something new in an encounter stands on its cells") {
    const auto document = empty_tome();
    const auto map = get<core::Map>(*document, first_map);
    map->at(7, 9).encounter = map->at(8, 9).encounter = 1;
    document->touch(first_map);
    std::vector<std::pair<int, int>> spots;
    for (int i = 0; i < 10; ++i) {
        const auto wolf = get<core::Creature>(*document, *document->add(first_encounter, Creature));
        CHECK((wolf->map_x == 7 || wolf->map_x == 8));
        CHECK(wolf->map_y == 9);
        spots.emplace_back(wolf->map_x, wolf->tile_spot);
    }
    std::ranges::sort(spots);
    CHECK(std::ranges::adjacent_find(spots) == spots.end());
    const auto sword = get<core::Item>(*document, *document->add(first_encounter, Item));
    CHECK(sword->map_y == 9);
}

TEST_CASE("Something comes to a cell of a map") {
    const auto document = empty_tome();
    const auto map = get<core::Map>(*document, first_map);
    const Path wolves = *document->add(first_map, Encounter, core::Point{3, 3});
    const Path bears = *document->add(first_map, Encounter, core::Point{5, 5});
    const Path wolf = *document->add(wolves, Creature);
    const auto place_of = [](const auto& somebody) {
        return core::Point{somebody->map_x, somebody->map_y};
    };
    CHECK(map->at(3, 3).encounter == wolves.back().index);
    CHECK(place_of(get<core::Creature>(*document, wolf)) == core::Point{3, 3});

    SUBCASE("that belongs to nobody") {
        const auto creature = get<core::Creature>(*document, wolf);
        CHECK(document->owner_on(wolf, first_map, {4, 3}) == wolves);
        CHECK(document->bring(wolf, first_map, {4, 3}, 2) == wolf);
        CHECK(place_of(creature) == core::Point{4, 3});
        CHECK(creature->tile_spot == 2);
        CHECK(map->at(4, 3).encounter == wolves.back().index);
        CHECK(map->at(3, 3).encounter == wolves.back().index);
        document->undo();  // in one step
        CHECK(place_of(get<core::Creature>(*document, wolf)) == core::Point{3, 3});
        CHECK(get<core::Map>(*document, first_map)->at(4, 3).encounter == 0);
    }
    SUBCASE("of another encounter") {
        CHECK(document->owner_on(wolf, first_map, {5, 5}) == bears);
        const auto place = document->bring(wolf, first_map, {5, 5}, 1);
        REQUIRE(place);
        CHECK(owner_of(*place) == bears);
        CHECK(place_of(get<core::Creature>(*document, *place)) == core::Point{5, 5});
        CHECK(get<core::Encounter>(*document, wolves)->creatures.empty());
        document->undo();
        CHECK(get<core::Encounter>(*document, bears)->creatures.empty());
        CHECK(get<core::Encounter>(*document, wolves)->creatures.size() == 1);
    }
    SUBCASE("from somewhere else") {
        const Path wand = *document->add(wolf, Item);
        CHECK_FALSE(document->owner_on(wand, first_map, {7, 7}));  // whose cell would it be?
        const auto place = document->bring(wand, first_map, {5, 5});
        REQUIRE(place);
        CHECK(owner_of(*place) == bears);
        CHECK(get<core::Creature>(*document, wolf)->items.empty());

        const Path other_map = *document->add(first_area, Map);
        const Path guest = *document->bring(wolves, other_map, {1, 1});
        CHECK(owner_of(guest) == other_map);
        CHECK(get<core::Map>(*document, other_map)->at(1, 1).encounter == guest.back().index);
        CHECK(get<core::Map>(*document, first_map)->at(3, 3).encounter == 0);
        const auto traveller = get<core::Encounter>(*document, guest)->creatures[0];
        CHECK(place_of(traveller) == core::Point{1, 1});
    }
    SUBCASE("as an entry point or an encounter") {
        const Path door = *document->add(first_map, EntryPoint);
        CHECK(document->bring(door, first_map, {5, 5}) == door);
        CHECK(place_of(get<core::EntryPoint>(*document, door)) == core::Point{5, 5});
        CHECK(map->at(5, 5).encounter == bears.back().index);
        CHECK(document->bring(wolves, first_map, {5, 5}) == wolves);
        CHECK(map->at(5, 5).encounter == wolves.back().index);
    }
    SUBCASE("only if there is one") {
        CHECK_FALSE(document->bring(wolf, first_map, {-1, 0}));
        CHECK_FALSE(document->bring(wolf, first_area, {1, 1}));
        CHECK_FALSE(document->bring({}, first_map, {1, 1}));
        const Path trigger = *document->add(wolf, Trigger);
        CHECK_FALSE(document->bring(trigger, first_map, {5, 5}));
        document->remove(wolf);
        CHECK_FALSE(document->bring(wolf, first_map, {5, 5}));
    }
    CHECK(document->knows_everything());
}

TEST_CASE("Order and other owners") {
    const auto document = empty_tome();
    const auto names = [&](const Path& owner) {
        std::string result;
        document->find(owner).visit([&](auto& object) {
            if constexpr (requires { object.triggers; }) {
                for (const auto& trigger : object.triggers) {
                    result += trigger->name + " ";
                }
            }
        });
        return result;
    };
    for (int i = 0; i < 3; ++i) {
        document->add(first_encounter, Trigger);
    }
    const auto trigger = [&](int index) { return first_encounter / Step{Trigger, index}; };
    CHECK(*document->move(trigger(3), first_encounter, 1) == trigger(3));
    CHECK(names(first_encounter) == "Trigger3 Trigger1 Trigger2 ");
    CHECK(*document->move(trigger(3), first_encounter) == trigger(3));
    CHECK(names(first_encounter) == "Trigger1 Trigger2 Trigger3 ");

    const Path wolf = *document->add(first_encounter, Creature);
    document->add(wolf, Trigger);
    CHECK(*document->move(trigger(1), wolf) == wolf / Step{Trigger, 2});
    CHECK(names(first_encounter) == "Trigger2 Trigger3 ");
    CHECK(names(wolf) == "Trigger1 Trigger1 1 ");
    CHECK(*document->move(trigger(3), wolf, 1) == wolf / Step{Trigger, 3});
    CHECK(names(wolf) == "Trigger3 Trigger1 Trigger1 1 ");
    CHECK(document->knows_everything());

    // Nothing goes into itself.
    const Path outer = *document->add(first_encounter, Trigger);
    const Path inner = *document->add(outer, Trigger);
    CHECK_FALSE(document->move(outer, inner));
    CHECK_FALSE(document->move(outer, outer));
    CHECK_FALSE(document->move({}, first_encounter));
    CHECK(document->move(inner, first_encounter));
    CHECK(get<core::Trigger>(*document, outer)->triggers.empty());
}

TEST_CASE("A map in another area is found again") {
    const auto document = empty_tome();
    const Path second = *document->add(first_area, Map);
    const auto entry = get<core::EntryPoint>(*document, *document->add(second, EntryPoint));
    entry->area_index = entry->map_index = entry->entry_index = 1;
    document->touch(second);
    const Path area = *document->add({}, Area);

    const Path moved = *document->move(first_map, area);
    CHECK(moved == area / Step{Map, 2});
    CHECK(entry->area_index == 2);
    CHECK(entry->map_index == 2);
    CHECK(document->tome()->area_index == 2);
    CHECK(document->tome()->map_index == 2);
    CHECK(document->knows_everything());

    // The last map cannot leave an area without any.
    const Path rest = *document->move(second, area);
    CHECK(rest == area / Step{Map, 3});
    CHECK(get<core::Map>(*document, first_map)->entry_points.size() == 1);
    CHECK(document->knows_everything());
}

TEST_CASE("Nothing on a map refers to what is gone") {
    const auto document = empty_tome();
    const Path pictures = *document->add(first_map, TileSet);
    const Path grass = *document->add(first_map, Tile);
    const Path door = *document->add(first_map, Tile);
    const Path theme = *document->add(first_map, Theme);
    const auto map = get<core::Map>(*document, first_map);
    map->tiles[0]->tile_set = map->tiles[1]->tile_set = 1;
    map->tiles[1]->swap_tile = 1;
    map->encounters[0]->parent_theme = 1;
    core::Cell& cell = map->at(3, 4);
    cell.bottom = cell.middle = 1;
    cell.top = 2;
    cell.encounter = 1;
    document->touch(first_map);
    document->commit();

    CHECK(document->remove(pictures));
    CHECK(map->tiles[1]->tile_set == 0);
    CHECK(document->remove(theme));
    CHECK(map->encounters[0]->parent_theme == 0);
    CHECK(document->remove(grass));
    CHECK(map->tiles[0]->swap_tile == 0);
    CHECK(std::vector{cell.bottom, cell.middle, cell.top} == std::vector{0, 0, 2});
    CHECK(document->remove(first_encounter));
    CHECK(cell.encounter == 0);
    CHECK_FALSE(document->remove(first_encounter));
    CHECK_FALSE(document->remove({}));
    CHECK(document->knows_everything());

    // A tile that goes to another map leaves its pictures here.
    map->tiles[0]->tile_set = 5;
    const Path other = *document->add(first_area, Map);
    const auto moved = get<core::Tile>(*document, *document->move(door, other));
    CHECK(moved->tile_set == 0);
    CHECK(cell.top == 0);

    // Something is always there.
    CHECK(document->remove(first_map));
    CHECK(document->remove(other));
    CHECK(get<core::Map>(*document, first_map)->entry_points.size() == 1);
    CHECK(document->remove(first_area));
    CHECK(get<core::Map>(*document, first_map)->entry_points.size() == 1);
    CHECK(document->knows_everything());
}

TEST_CASE("Rules of 2004 get no fields of 2.6.x") {
    const auto newer = empty_tome(true);
    newer->add(first_map, Creature);
    const Path wolf = *newer->add(first_encounter, Creature);
    newer->tome()->areas[0]->plot->maps[0]->wander_hazard = 10;
    CHECK(get<core::Creature>(*newer, wolf)->version == 260);

    const auto document = empty_tome();
    const Path map = *document->insert(first_area, newer->find(first_map));
    CHECK(get<core::Map>(*document, map)->version == 0);
    CHECK(get<core::Map>(*document, map)->wandering_creatures.empty());
    CHECK(get<core::Creature>(*document, map / Step{Encounter, 1} / Step{Creature, 1})->version ==
          0);
}

TEST_CASE("Everything can be undone") {
    const core::GameFiles files = original_files();
    const auto document =
        Document::open(reader(files), "Tomes/The Land Beyond", "The Land Beyond.tom");
    REQUIRE(document);
    const auto beginning = contents(*document);
    core::vb::Random random(26);

    std::vector<std::vector<std::string>> states{beginning};
    std::vector<Object> clips{copy_of(document->find(first_encounter))};
    for (int i = 0; i < 60; ++i) {
        const std::vector<Path> places = places_in(*document);
        const Path& place = random.one_of(places);
        const Path& other = random.one_of(places);
        const Object object = document->find(place);
        switch (random.below(6)) {
            case 0:
                if (const auto parts = parts_of(place.empty() ? Tome : place.back().kind);
                    !parts.empty()) {
                    document->add(place, random.one_of(parts));
                }
                break;
            case 1:
                clips.push_back(copy_of(object));
                document->paste(place, random.one_of(clips));
                break;
            case 2: document->move(place, other); break;
            case 3: document->move(place, owner_of(place), random.die(5)); break;
            case 4: document->remove(place); break;
            default:
                object.visit([&](auto& real) {
                    if constexpr (requires { real.name; }) {
                        real.name += "!";
                    }
                });
                document->touch(place);
                document->commit();
        }
        CHECK(document->knows_everything());
        if (auto now = contents(*document); now != states.back()) {
            states.push_back(std::move(now));
        }
    }
    MESSAGE("different states: " << states.size());
    CHECK(states.size() > 30);
    for (auto state = states.rbegin() + 1; state != states.rend(); ++state) {
        REQUIRE(document->undo());
        CHECK(contents(*document) == *state);
    }
    CHECK_FALSE(document->can_undo());
    CHECK_FALSE(document->undo());
    CHECK(document->is_saved());
    for (auto state = states.begin() + 1; state != states.end(); ++state) {
        REQUIRE(document->redo());
        CHECK(contents(*document) == *state);
    }
    CHECK_FALSE(document->can_redo());
    CHECK(document->knows_everything());

    // A new change forgets those that have been undone, and with them the way to what is saved.
    document->undo();
    document->add({}, Journal);
    CHECK_FALSE(document->can_redo());
}

TEST_CASE("Tomes are the same after they have been opened and saved") {
    const core::GameFiles original = original_files();
    const core::GameFiles& files = has_community_data() ? files_of_both() : original;
    int tomes = 0;
    for (const core::TomeFile& file : core::list_tomes(files)) {
        CAPTURE(file.folder);
        const auto document = Document::open(reader(files), file.folder, file.file);
        REQUIRE(document);
        CHECK(document->is_community() == core::is_community(file.folder));
        const auto before = contents(*document);

        core::FilesInMemory disk;
        REQUIRE(document->save(disk, file.folder, file.file));
        CHECK(document->is_saved());
        const auto again = Document::open([&](const std::string& name) { return disk.read(name); },
                                          file.folder, file.file);
        REQUIRE(again);
        auto after = contents(*again);
        // Only names of files are new: they are made of the name of the tome.
        for (std::size_t i = 0; i < again->tome()->areas.size(); ++i) {
            again->tome()->areas[i]->file_name = document->tome()->areas[i]->file_name;
        }
        after[0] = core::to_bytes(*again->tome());
        CHECK(after == before);
        ++tomes;
    }
    CHECK(tomes >= 5);
}

TEST_CASE("A copy has what the author still writes") {
    const auto document = empty_tome();
    document->add({}, Area);
    document->commit();
    document->mark_unsaved("Tomes/My Tome", "My Tome.tom");
    CHECK(document->folder() == "Tomes/My Tome");
    CHECK(document->file() == "My Tome.tom");
    CHECK_FALSE(document->is_saved());
    const auto before = document->files_as("Mine.tom");
    std::vector<std::string> names;
    for (const auto& [name, bytes] : before) {
        names.push_back(name);
    }
    CHECK(names == std::vector<std::string>{"Mine.tom", "Mine1.rsa", "Mine2.rsa"});

    const int moment = document->moment();
    const int version = document->version();
    document->tome()->name = "Mine";
    document->touch({});
    document->tome()->areas[1]->plot->maps.add()->name = "Cellar";
    document->touch({{Area, 2}});
    CHECK_FALSE(document->is_finished());
    CHECK(document->version() == version);
    CHECK(document->moment() == moment + 2);
    const auto now = document->files_as("Mine.tom");
    CHECK(now.at("Mine1.rsa") == before.at("Mine1.rsa"));
    const auto read = [&](const std::string& name) -> std::optional<std::string> {
        const auto file = now.find(std::string(core::name_of(name)));
        return file == now.end() ? std::nullopt : std::optional(file->second);
    };
    const auto copy = Document::open(read, "Tomes/My Tome", "Mine.tom");
    REQUIRE(copy);
    CHECK(copy->tome()->name == "Mine");
    CHECK(copy->tome()->areas[1]->plot->maps[1]->name == "Cellar");
    CHECK(document->commit());
    CHECK(document->is_finished());
    CHECK(document->files_as("Mine.tom") == now);
}

TEST_CASE("Files of a tome") {
    const auto document = empty_tome();
    document->add({}, Area);
    document->tome()->name = "Мой том";
    document->touch({});
    core::FilesInMemory files;
    REQUIRE(document->save(files, "Tomes/My Tome", "My Tome.tom"));
    CHECK(files.list("Tomes") == std::vector<std::string>{"My Tome/My Tome.tom",
                                                          "My Tome/My Tome1.rsa",
                                                          "My Tome/My Tome2.rsa"});
    CHECK(document->folder() == "Tomes/My Tome");
    CHECK(document->is_saved());

    // The file of an area goes together with the area. Other files stay.
    files.write("Tomes/My Tome/hero.bmp", "a picture");
    document->remove({{Area, 2}});
    CHECK_FALSE(document->is_saved());
    REQUIRE(document->save(files, "Tomes/My Tome", "My Tome.tom"));
    CHECK(files.list("Tomes") == std::vector<std::string>{"My Tome/My Tome.tom",
                                                          "My Tome/My Tome1.rsa",
                                                          "My Tome/hero.bmp"});

    const auto read = [&](const std::string& name) { return files.read(name); };
    CHECK(Document::open(read, "Tomes/My Tome", "My Tome.tom")->tome()->name == "Мой том");
    CHECK_FALSE(Document::open(read, "Tomes/My Tome", "Another.tom"));

    // An area that nobody can read keeps its file and its place.
    document->undo();
    REQUIRE(document->save(files, "Tomes/My Tome", "My Tome.tom"));
    files.write("Tomes/My Tome/My Tome1.rsa", "damaged");
    const auto damaged = Document::open(read, "Tomes/My Tome", "My Tome.tom");
    REQUIRE(damaged);
    CHECK_FALSE(damaged->add(first_area, Map));
    CHECK(damaged->add({{Area, 2}}, Map));
    REQUIRE(damaged->save(files, "Tomes/My Tome", "My Tome.tom"));
    CHECK(files.read("Tomes/My Tome/My Tome1.rsa") == "damaged");
    CHECK(damaged->tome()->areas.size() == 2);
}
