// The library of objects, the files that objects need, and what comes from the library into a tome.
#include "creator/library.h"

#include <doctest/doctest.h>

#include <algorithm>
#include <map>
#include <memory>
#include <optional>
#include <set>
#include <string>
#include <utility>
#include <vector>

#include "core/files.h"
#include "core/model/file_format.h"
#include "core/model/model.h"
#include "core/player_files.h"
#include "creator/document.h"
#include "creator/needs.h"
#include "data_files.h"

namespace core = ors::core;
using namespace ors::creator;
using namespace ors::tests;

using enum Kind;
using core::Asset;
using core::Op;
using Shelf = LibraryFile::Shelf;

namespace {

/// Files that hold their own names.
core::GameFiles disk(const std::vector<std::string>& names) {
    return {names, [](const std::string& name) { return std::optional("bytes of " + name); }};
}

void say(core::Trigger& trigger, Op op, std::string text, int b0 = 0) {
    core::Statement statement;
    statement.kind = static_cast<int>(op);
    statement.text = std::move(text);
    statement.b[0] = b0;
    trigger.statements.push_back(std::move(statement));
}

std::unique_ptr<Document> empty_tome(bool community = false) {
    return Document::create([](const std::string&) { return std::nullopt; }, community);
}

/// How many files of every shelf there are.
int count(const std::vector<LibraryFile>& files, Shelf shelf) {
    return static_cast<int>(std::ranges::count(files, shelf, &LibraryFile::shelf));
}

}  // namespace

TEST_CASE("The library has the objects of the game, of 2.6.x and of the author") {
    core::FilesInMemory own;
    own.write("Library/Wolf.rsc", "mine");
    own.write("Library/Wolves/Grey/Old Wolf.RSC", "mine too");
    own.write("Library/Wolves/wolf.bmp", "a picture");
    core::GameFiles files =
        disk({"Library/Notes.txt", "Library/Wolf.rsc", "Library/Basic Set/Items/Egg.rsi",
              "Library/Calm Village/Calm Village.tom", "Library/Calm Village/Calm Village1.rsa",
              "Community/Library/Triggers/Heal.rst", "Tomes/The Hunt/hunt.tom"});
    add_own_library(files, own);
    const std::vector<LibraryFile> library = list_library(files);
    CHECK(library == std::vector<LibraryFile>{
                         {Shelf::Own, "", "Wolf.rsc", Creature},
                         {Shelf::Own, "Wolves/Grey", "Old Wolf.RSC", Creature},
                         {Shelf::Game, "", "Wolf.rsc", Creature},
                         {Shelf::Game, "Basic Set/Items", "Egg.rsi", Item},
                         {Shelf::Game, "Calm Village", "Calm Village.tom", Tome},
                         {Shelf::Game, "Calm Village", "Calm Village1.rsa", Area},
                         {Shelf::Community, "Triggers", "Heal.rst", Trigger},
                     });
    CHECK(library[1].title() == "Old Wolf");
    CHECK(library[1].path() == "Own/Library/Wolves/Grey/Old Wolf.RSC");
    CHECK(own_path(library[1]) == "Library/Wolves/Grey/Old Wolf.RSC");
    CHECK(library[6].path() == "Community/Library/Triggers/Heal.rst");
    // Both wolves are there, and each one has its own bytes.
    CHECK(files.read(library[0].path()) == "mine");
    CHECK(files.read(library[2].path()) == "bytes of Library/Wolf.rsc");
}

TEST_CASE("Every object of the library can be read") {
    const bool has_both = has_community_data();
    const core::GameFiles original = original_files();
    const core::GameFiles& files = has_both ? files_of_both() : original;
    const std::vector<LibraryFile> library = list_library(files);
    CHECK(count(library, Shelf::Own) == 0);
    CHECK(count(library, Shelf::Game) == 103);
    CHECK(count(library, Shelf::Community) == (has_both ? 563 : 0));
    std::vector<std::string> damaged;
    for (const LibraryFile& file : library) {
        const Object object = read_library(files, file);
        if (!object) {
            damaged.push_back(file.path());
            continue;
        }
        CAPTURE(file.path());
        object.visit([&]<class T>(const T&) { CHECK(kind_of<T> == file.kind); });
        if (const auto area = object.as<core::Area>()) {
            CHECK(area->name == file.title());
            CHECK(area->index == 1);
            CHECK(!area->plot->maps.empty());
        }
    }
    CHECK(damaged == (has_both ? std::vector<std::string>{"Community/Library/Triggers/Healing.rst"}
                               : std::vector<std::string>{}));
}

TEST_CASE("An object goes to the library and comes back") {
    core::FilesInMemory own;
    const auto wolf = std::make_shared<core::Creature>();
    wolf->name = "Wolf";
    wolf->items.add()->name = "Fang";
    const LibraryFile file{Shelf::Own, "Wolves", "Grey.rsc", Creature};
    REQUIRE(write_library(own, file, wolf));
    CHECK(own.list("Library") == std::vector<std::string>{"Wolves/Grey.rsc"});
    core::GameFiles files;
    add_own_library(files, own);
    const auto back = read_library(files, file).as<core::Creature>();
    REQUIRE(back);
    CHECK(core::to_bytes(*back) == core::to_bytes(*wolf));

    // An area is its maps there.
    const auto document = empty_tome();
    const LibraryFile village{Shelf::Own, "", "Village.rsa", Area};
    REQUIRE(write_library(own, village, document->find({{Area, 1}})));
    CHECK(own.read("Library/Village.rsa") ==
          core::to_bytes(*document->find({{Area, 1}}).as<core::Area>()->plot));
    CHECK_FALSE(write_library(own, village, std::make_shared<core::Tile>()));
}

TEST_CASE("Objects need pictures, sounds and films") {
    const auto encounter = std::make_shared<core::Encounter>();
    encounter->wallpaper = "cave.bmp|field";
    const auto wolf = encounter->creatures.add();
    wolf->set_picture("wolf.bmp");
    wolf->set_portrait("wolf face.bmp");
    wolf->move_sound = "paws";
    wolf->hit_sound = " bite.wav ";
    wolf->items.add()->picture = "fang.bmp";
    const auto trigger = wolf->triggers.add();
    say(*trigger, Op::PlaySound, "howl.wav");
    say(*trigger, Op::PlayMusic, "night.mp3");
    say(*trigger, Op::PlayVideo, "moon.avi");
    say(*trigger, Op::PlaySFX, "flame.bmp");
    say(*trigger, Op::CombatAnimation, "bite.bmp");
    say(*trigger, Op::CutScene, "A wolf comes|wolf.jpg");
    say(*trigger, Op::CopyText, "Werewolf.BMP", 12);  // into CreatureA.PictureFile
    say(*trigger, Op::CopyText, "claw.bmp", 17);      // into ItemA.PictureFile
    say(*trigger, Op::CopyText, "It howls");
    CHECK(needs_of(encounter) == std::set<Need>{
                                     {Asset::Creature, "Werewolf.BMP"},
                                     {Asset::Creature, "bones.bmp"},
                                     {Asset::Creature, "wolf face.bmp"},
                                     {Asset::Creature, "wolf.bmp"},
                                     {Asset::Item, "claw.bmp"},
                                     {Asset::Item, "fang.bmp"},
                                     {Asset::Wallpaper, "cave.bmp"},
                                     {Asset::Effect, "bite.bmp"},
                                     {Asset::Effect, "flame.bmp"},
                                     {Asset::CutScene, "wolf.jpg"},
                                     {Asset::Sound, "bite.wav"},
                                     {Asset::Sound, "howl.wav"},
                                     {Asset::Sound, "paws"},
                                     {Asset::Music, "night.mp3"},
                                     {Asset::Video, "moon.avi"},
                                 });
    const auto map = std::make_shared<core::Map>();
    map->picture = "caves.bmp";
    map->tile_sets.add()->picture = "rocks.bmp";
    CHECK(needs_of(map) ==
          std::set<Need>{{Asset::Tiles, "caves.bmp"}, {Asset::Wallpaper, "rocks.bmp"}});
}

TEST_CASE("Files that a tome cannot find come along with an object") {
    const core::GameFiles files = disk({
        "Data/Graphics/Creatures/bones.bmp",
        "Data/Graphics/Creatures/wolf.bmp",
        "Community/Data/Graphics/Creatures/wolf.bmp",
        "Community/Data/Graphics/Creatures/old bear.bmp",
        "Community/Data/Sounds/Growl.wav",
        "Library/Beasts/lion.bmp",
        "Tomes/Zoo/lion.bmp",
    });
    using Taken = std::map<std::string, std::string>;
    const std::set<Need> needs{{Asset::Creature, "wolf.bmp"}, {Asset::Creature, "old_bear.bmp"},
                               {Asset::Creature, "lion.bmp"}, {Asset::Creature, "nobody.bmp"},
                               {Asset::Sound, "growl"},       {Asset::Creature, "../secret.bmp"}};
    CHECK(files_to_take(files, needs, "Community/Library/Beasts", "Tomes/Forest") ==
          Taken{{"growl.wav", "Community/Data/Sounds/Growl.wav"},
                {"old_bear.bmp", "Community/Data/Graphics/Creatures/old bear.bmp"}});
    // Another tome of 2.6.x has the same common files.
    CHECK(files_to_take(files, needs, "Community/Library/Beasts", "Community/Tomes/Eternia/A") ==
          Taken{});
    CHECK(files_to_take(files, needs, "Library/Beasts", "Tomes/Forest") ==
          Taken{{"lion.bmp", "Library/Beasts/lion.bmp"}});
    CHECK(files_to_take(files, needs, "Library/Beasts", "Tomes/Zoo") == Taken{});
}

TEST_CASE("What comes from the library keeps its name and can come first") {
    const auto document = empty_tome();
    const Path map{{Area, 1}, {Map, 1}};
    const Path cave = map / Step{Encounter, 1};
    const auto wolf = std::make_shared<core::Creature>();
    wolf->name = "Wolf";
    const auto names = [&] {
        std::vector<std::string> result;
        for (const auto& creature : document->find(cave).as<core::Encounter>()->creatures) {
            result.push_back(creature->name);
        }
        return result;
    };
    const Path first = *document->insert(cave, wolf);
    CHECK(document->insert(cave, wolf));
    wolf->name = "Alpha";
    const Path alpha = *document->insert(cave, wolf, {}, first.back().index);
    CHECK(names() == std::vector<std::string>{"Alpha", "Wolf", "Wolf"});
    document->undo();
    CHECK(names() == std::vector<std::string>{"Wolf", "Wolf"});
    document->redo();
    CHECK(document->find(alpha).as<core::Creature>()->name == "Alpha");

    // On the cell that the author has pointed at.
    const auto den = std::make_shared<core::Encounter>();
    den->name = "Den";
    CHECK(document->owner_on(Encounter, map, {4, 7}) == map);
    CHECK_FALSE(document->owner_on(Creature, map, {4, 7}));  // nobody has the cell
    const Path place = *document->insert(map, den, core::Point{4, 7});
    CHECK(document->owner_on(Creature, map, {4, 7}) == place);
    CHECK_FALSE(document->owner_on(Trigger, map, {4, 7}));
    CHECK_FALSE(document->owner_on(Encounter, map, {-1, 7}));
    const Path guard = *document->insert(place, wolf, core::Point{4, 7});
    const auto creature = document->find(guard).as<core::Creature>();
    CHECK(core::Point{creature->map_x, creature->map_y} == core::Point{4, 7});
}

TEST_CASE("Ways inside of an area stay there when it gets another number") {
    // Two maps with a door between them, and scripts that know the number of the area.
    const auto village = std::make_shared<core::Area>();
    village->name = "Village";
    village->index = 1;
    village->plot = std::make_shared<core::Plot>();
    const auto street = village->plot->maps.add();
    village->plot->maps.add();
    const auto door = street->entry_points.add();
    door->area_index = 1;
    door->map_index = 2;
    const auto exit = street->entry_points.add();
    exit->area_index = 0;  // out of the tome
    const auto trigger = street->encounters.add()->triggers.add();
    say(*trigger, Op::MovePartyMapName, "Map2");
    trigger->statements.back().b[2] = 1;
    say(*trigger, Op::TargetEncounterInArea, "", 0);
    say(*trigger, Op::MovePartyMapName, "Far away");
    trigger->statements.back().b[2] = 7;

    const auto document = empty_tome();  // it has an area already
    const Path place = *document->insert({}, village);
    REQUIRE(place == Path{{Area, 2}});
    const auto inserted = document->find(place).as<core::Area>()->plot->maps[0];
    CHECK(inserted->entry_points[0]->area_index == 2);
    CHECK(inserted->entry_points[1]->area_index == 0);
    const auto& script = inserted->encounters[0]->triggers[0]->statements;
    CHECK(script[0].b[2] == 2);
    CHECK(script[1].b[0] == 1);  // it counts from 0
    CHECK(script[2].b[2] == 7);
    CHECK(document->knows_everything());
    // The object in the library has not changed.
    CHECK(street->entry_points[0]->area_index == 1);

    // In a new area the number 0 of an entry point still means the way out.
    const auto valley = std::make_shared<core::Area>();
    valley->plot = std::make_shared<core::Plot>();
    valley->plot->maps.add()->entry_points.add()->area_index = 0;
    const Path fresh = *document->insert({}, valley);
    CHECK(document->find(fresh).as<core::Area>()->plot->maps[0]->entry_points[0]->area_index == 0);

    // A copy inside of the tome is no different.
    const Path copy = *document->paste({}, document->find(place));
    CHECK(document->find(copy).as<core::Area>()->plot->maps[0]->entry_points[0]->area_index == 4);
}

TEST_CASE("Everything from the library fits into a tome of its own version") {
    const bool has_both = has_community_data();
    const core::GameFiles original = original_files();
    const core::GameFiles& files = has_both ? files_of_both() : original;
    for (const LibraryFile& file : list_library(files)) {
        const Object object = read_library(files, file);
        if (!object || file.kind == Tome) {
            continue;
        }
        CAPTURE(file.path());
        for (const bool community : {false, true}) {
            const auto document = empty_tome(community);
            const Path map{{Area, 1}, {Map, 1}};
            const Path encounter = map / Step{Encounter, 1};
            const Path creature = *document->add(encounter, Creature);
            const Path owner = file.kind == Area                              ? Path{}
                               : file.kind == Map                             ? Path{{Area, 1}}
                               : file.kind == Theme || file.kind == Encounter ? map
                               : file.kind == Conversation                    ? creature
                                                                              : encounter;
            const auto place = document->insert(owner, object);
            REQUIRE(place);
            CHECK(document->knows_everything());
            CHECK(document->undo());
            CHECK_FALSE(document->find(*place));
        }
    }
}
