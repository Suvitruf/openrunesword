// The window where maps are drawn: the robot works with the mouse, and the tests look at the cells.
#include <doctest/doctest.h>

#include <algorithm>
#include <format>
#include <string>
#include <vector>

#include "core/model/model.h"
#include "creator/brush.h"
#include "creator/rules.h"
#include "data_files.h"
#include "running_editor.h"

namespace core = ors::core;
using namespace ors::creator;
using namespace ors::tests;

using enum Kind;
using core::Cell;
using core::Point;

namespace {

/// The Hunt with the window of the map "Den of Disease": a cave with twelve encounters.
struct Painter : RunningEditor {
    explicit Painter(ors::l10n::Language language = ors::l10n::Language::English)
        : RunningEditor("The Hunt", {}, language) {
        const auto& area = tome().areas[0];
        for (const auto& candidate : area->plot->maps) {
            if (candidate->name == "Den of Disease") {
                place = {{Area, area->index}, {Map, candidate->index}};
            }
        }
        REQUIRE(place.size() == 2);
        desk().open_map(place);
        play("wait 6");
    }

    core::Map& map() { return *document().find(place).as<core::Map>(); }
    Cell& at(Point cell) { return map().at(cell.x, cell.y); }
    core::Encounter& encounter(const std::string& name) {
        const auto found = std::ranges::find(map().encounters, name,
                                             [](const auto& candidate) { return candidate->name; });
        REQUIRE(found != map().encounters.end());
        return **found;
    }
    Path path(const core::Encounter& encounter) const {
        return place / Step{Encounter, encounter.index};
    }

    Path place;
};

template <class T>
Point place_of(const T& somebody) {
    return {somebody.map_x, somebody.map_y};
}

constexpr int grass = 5;  // some tile that is nowhere near the monster

}  // namespace

TEST_CASE("The brush draws one tile or many") {
    Painter painter;
    REQUIRE(painter.map().tiles.find(grass));
    const Cell before = painter.at({32, 32});
    painter.play("click \"tile 5\"\nclick \"map 32,32\"");
    CHECK(painter.at({32, 32}).bottom == grass);
    CHECK(painter.at({32, 32}).middle == before.middle);
    CHECK(painter.workshop().title() == "The Hunt*");

    // A line, and one step back for all of it.
    painter.play("drag \"map 30,34\" \"map 34,34\"");
    for (int x = 30; x <= 34; ++x) {
        CHECK(painter.at({x, 34}).bottom == grass);
    }
    painter.play("key ctrl+z");
    CHECK(painter.at({30, 34}).bottom != grass);
    CHECK(painter.at({34, 34}).bottom != grass);
    CHECK(painter.at({32, 32}).bottom == grass);
    painter.play("key ctrl+y");
    CHECK(painter.at({34, 34}).bottom == grass);

    // Other sizes and layers. The layer becomes visible if it was not.
    painter.play("click show.middle\nclick \"width 3\"\nkey 2\nclick \"map 31,30\"");
    for (int y = 29; y <= 31; ++y) {
        for (int x = 30; x <= 32; ++x) {
            CHECK(painter.at({x, y}).middle == grass);
        }
    }
    CHECK(painter.at({33, 30}).middle != grass);
    painter.shot("map_brush");
    painter.play("key RightBracket\nkey 3\nclick \"map 36,30\"");
    CHECK(painter.at({34, 28}).top == grass);
    CHECK(painter.at({38, 32}).top == grass);
    CHECK(painter.at({33, 28}).top == 0);

    // The eraser takes everything that is shown, with Shift only the chosen layer.
    painter.play("click tool.eraser\nhold shift\nclick \"map 32,30\"\nrelease shift");
    CHECK(painter.at({32, 30}).middle == grass);
    CHECK(painter.at({34, 28}).top == 0);
    CHECK(painter.at({35, 28}).top == grass);
    painter.play("click \"width 1\"\nclick \"map 32,30\"");
    CHECK(painter.at({32, 30}).is_empty());
    CHECK(painter.at({31, 30}).middle == grass);
    painter.play("click show.bottom\nclick \"map 31,30\"");
    CHECK(painter.at({31, 30}).middle == 0);
    CHECK(painter.at({31, 30}).bottom != 0);

    // The whole map.
    painter.play("click show.bottom\nhold ctrl\nclick \"map 31,30\"\nrelease ctrl");
    CHECK(cells_with_tile(painter.map(), 0).size() ==
          static_cast<std::size_t>((painter.map().last_x() + 1) * (painter.map().last_y() + 1)));
    CHECK(painter.at({0, 0}).is_empty());
    painter.shot("map_empty");
    painter.play("key ctrl+z");
    CHECK(painter.at({32, 32}).bottom == grass);
    CHECK(painter.document().knows_everything());
}

TEST_CASE("Tiles are turned") {
    Painter painter;
    const auto click = [&] { painter.play("click \"map 32,32\""); };
    const auto is_flipped = [&] { return painter.at({32, 32}).is(Cell::FlipBottom); };
    painter.play("click \"tile 5\"");
    const bool first = core::has_bit(painter.map().tiles.find(grass)->key, 1);
    click();
    CHECK(is_flipped() == first);
    painter.play("key F");
    click();
    CHECK(is_flipped() != first);
    painter.play("double \"tile 5\"");
    click();
    CHECK(is_flipped() == first);
    painter.play("click map.flip");
    click();
    CHECK(is_flipped() != first);

    // The dropper takes the direction too.
    painter.play("click \"tile 6\"\nclick tool.dropper\nclick \"map 32,32\"\nclick \"map 33,32\"");
    CHECK(painter.at({33, 32}).bottom == grass);
    CHECK(painter.at({33, 32}).is(Cell::FlipBottom) != first);
    CHECK(painter.document().knows_everything());
}

TEST_CASE("The dropper, the bucket and the stamp") {
    Painter painter;
    const int ground = painter.at({34, 32}).bottom;
    REQUIRE(ground != 0);

    // The dropper goes to the layer where it has found something.
    painter.play("click layer.top\nclick tool.dropper\nclick \"map 34,32\"\nclick \"map 40,20\"");
    const Piece taken = piece_at(painter.at({34, 32}), Layer::Middle);
    const Layer layer = taken.tile != 0 ? Layer::Middle : Layer::Bottom;
    CHECK(piece_at(painter.at({40, 20}), layer).tile == (taken.tile != 0 ? taken.tile : ground));

    // The bucket.
    const Cells cells = cells_alike(painter.map(), {34, 32}, Layer::Bottom);
    CHECK(cells.size() > 20);
    painter.play("click \"tile 5\"\nclick layer.bottom\nclick tool.fill\nclick \"map 34,32\"");
    CHECK(std::ranges::all_of(cells, [&](Point cell) { return painter.at(cell).bottom == grass; }));
    painter.shot("map_fill");
    painter.play("key ctrl+z");
    CHECK(painter.at({34, 32}).bottom == ground);

    // With Alt every tool is a dropper.
    painter.play(
        "click tool.brush\nhold alt\nclick \"map 34,32\"\nrelease alt\nclick \"map 41,20\"");
    CHECK(painter.at({41, 20}).bottom == ground);
    painter.play("key E\nclick \"map 41,20\"");  // the key Alt has not gone to the menu
    CHECK(painter.at({41, 20}).bottom == 0);

    // The stamp puts the middle under the mouse.
    painter.play("click tool.copy\ndrag \"map 32,30\" \"map 34,32\"\npoint \"map 41,38\"");
    painter.shot("map_stamp");
    std::vector<Cell> wanted;
    for (int y = 30; y <= 32; ++y) {
        for (int x = 32; x <= 34; ++x) {
            wanted.push_back(painter.at({x, y}));
        }
    }
    painter.play("click \"map 41,38\"");
    for (int i = 0; i < 9; ++i) {
        const Cell& cell = painter.at({40 + i % 3, 37 + i / 3});
        const Cell& original = wanted[static_cast<std::size_t>(i)];
        CHECK((original.bottom == 0 || cell.bottom == original.bottom));
        CHECK((original.middle == 0 || cell.middle == original.middle));
        CHECK((original.top == 0 || cell.top == original.top));
    }
    CHECK(painter.document().knows_everything());
}

TEST_CASE("The author hides cells from the player") {
    Painter painter;
    const std::size_t all =
        static_cast<std::size_t>((painter.map().last_x() + 1) * (painter.map().last_y() + 1));
    const auto hidden = [&] {
        std::size_t count = 0;
        for (int y = 0; y <= painter.map().last_y(); ++y) {
            for (int x = 0; x <= painter.map().last_x(); ++x) {
                count += painter.at({x, y}).is(Cell::Hidden) ? 1U : 0U;
            }
        }
        return count;
    };
    painter.play("key H\nhold ctrl\nclick \"map 34,32\"\nrelease ctrl");
    CHECK(hidden() == all);
    painter.play("click tool.reveal\nclick \"width 3\"\nclick \"map 34,32\"");
    CHECK(hidden() == all - 9);
    painter.shot("map_fog");
    painter.play("key ctrl+z\nhold ctrl\nclick \"map 34,32\"\nrelease ctrl");
    CHECK(hidden() == 0);
    // Whatever is drawn stays as the author has left it. The original hid such cells again.
    painter.play("click \"tile 5\"\nclick \"map 34,32\"");
    CHECK(hidden() == 0);
    CHECK(painter.document().knows_everything());
}

TEST_CASE("Encounters get their cells") {
    Painter painter;
    core::Encounter* monster = &painter.encounter("Den Monster");
    const Point home = place_of(*monster->creatures[0]);
    CHECK(home == Point{34, 32});
    const int number = monster->index;

    // Another encounter takes the ground, and the monster goes to a cell that is still its own.
    painter.play(
        "click layer.encounters\nclick \"encounter Tracks\"\nclick tool.brush\n"
        "click \"map 34,32\"");
    CHECK(painter.at({34, 32}).encounter == painter.encounter("Tracks").index);
    const Point now = place_of(*painter.encounter("Den Monster").creatures[0]);
    CHECK(now != home);
    CHECK(painter.at(now).encounter == number);
    painter.play("key ctrl+z");
    CHECK(place_of(*painter.encounter("Den Monster").creatures[0]) == home);
    CHECK(painter.at({34, 32}).encounter == number);

    // The eraser gives cells back, and the bucket takes a whole room.
    painter.play(
        "click \"encounter Den Monster\"\nclick tool.eraser\nclick \"width 5\"\n"
        "click \"map 32,31\"\nclick \"map 34,31\"\nclick \"map 34,34\"\nclick \"map 36,31\"");
    CHECK(cells_of_encounter(painter.map(), number).empty());
    painter.shot("map_strangers");
    const Cells room = room_around(painter.map(), {34, 32});
    painter.play("click tool.fill\nclick \"map 34,32\"");
    CHECK(cells_of_encounter(painter.map(), number).size() == room.size());
    CHECK(is_on_map(painter.map(), painter.encounter("Den Monster"),
                    *painter.encounter("Den Monster").creatures[0]));
    painter.shot("map_encounters");

    // The dropper chooses an encounter.
    painter.play("click tool.dropper\nclick \"map 28,30\"\nclick \"map 40,20\"");
    CHECK(painter.at({40, 20}).encounter == painter.encounter("Blood Stains").index);
    CHECK(painter.desk().chosen().place == painter.path(painter.encounter("Blood Stains")));
    CHECK(painter.document().knows_everything());
}

TEST_CASE("Creatures, things and entry points are moved with the mouse") {
    Painter painter;
    const auto monster = [&]() -> core::Creature& {
        return *painter.encounter("Den Monster").creatures[0];
    };
    painter.play("click \"figure Night Howler\"");
    CHECK(painter.desk().chosen().place ==
          painter.path(painter.encounter("Den Monster")) / Step{Creature, monster().index});
    painter.shot("map_chosen");
    painter.play("drag \"figure Night Howler\" \"map 33,31\"");
    CHECK(place_of(monster()) == Point{33, 31});
    painter.play("key ctrl+z");
    CHECK(place_of(monster()) == Point{34, 32});

    SUBCASE("to a cell that nobody has") {
        painter.at({38, 38}) = painter.at({34, 32});
        painter.at({38, 38}).encounter = 0;
        painter.document().touch(painter.place);
        painter.play("drag \"figure Night Howler\" \"map 38,38\"");
        CHECK(place_of(monster()) == Point{38, 38});
        CHECK(painter.at({38, 38}).encounter == painter.encounter("Den Monster").index);
    }
    SUBCASE("to another encounter") {
        painter.play("drag \"figure Night Howler\" \"map 36,32\"");
        CHECK(painter.encounter("Den Monster").creatures.empty());
        const core::Encounter& tracks = painter.encounter("Tracks");
        REQUIRE(tracks.creatures.size() == 1);
        CHECK(place_of(*tracks.creatures[0]) == Point{36, 32});
        CHECK(painter.desk().chosen().place ==
              painter.path(tracks) / Step{Creature, tracks.creatures[0]->index});
        painter.shot("map_moved");
    }
    SUBCASE("but not out of the map") {
        painter.play(
            "click \"zoom out\"\nclick \"zoom out\"\nclick \"zoom out\"\ndrag \"map 34,32\" \"map "
            "34,60\"");
        CHECK(place_of(monster()) == Point{34, 32});
    }
    SUBCASE("and entry points too") {
        painter.play("drag \"map 6,35\" \"map 8,35\"");
        CHECK(place_of(*painter.map().entry_points[0]) == Point{8, 35});
        CHECK(painter.desk().chosen().place ==
              painter.place / Step{EntryPoint, painter.map().entry_points[0]->index});
    }
    SUBCASE("or from the trees") {
        painter.play("click \"figure Night Howler\"\ndrag \"line Night Howler\" \"map 36,33\"");
        CHECK(painter.encounter("Tracks").creatures.size() == 1);
        painter.play("drag \"line Tracks\" \"map 40,40\"");
        CHECK(painter.at({40, 40}).encounter == painter.encounter("Tracks").index);
        painter.play("hold shift\ndrag \"line Night Howler\" \"map 33,32\"\nrelease shift");
        CHECK(painter.encounter("Tracks").creatures.size() == 1);
        REQUIRE(painter.encounter("Den Monster").creatures.size() == 1);
        CHECK(place_of(monster()) == Point{33, 32});
    }
    CHECK(painter.document().knows_everything());
}

TEST_CASE("New objects stand where the menu was opened") {
    Painter painter;
    const std::size_t encounters = painter.map().encounters.size();
    painter.play("right \"map 33,31\"\nwait 2");
    painter.shot("map_menu");
    painter.play("click new.creature");
    const core::Encounter& monsters = painter.encounter("Den Monster");
    REQUIRE(monsters.creatures.size() == 2);
    CHECK(place_of(*monsters.creatures[1]) == Point{33, 31});
    CHECK(painter.workshop().sheets().count() == 2);  // its properties are open now
    painter.play("key ctrl+w\nright \"map 34,31\"\nclick new.entry_point\nwait 3\nkey ctrl+w");
    REQUIRE(painter.map().entry_points.size() == 2);
    CHECK(place_of(*painter.map().entry_points[1]) == Point{34, 31});

    painter.play("right \"map 40,8\"\nclick new.encounter\nwait 3\nkey ctrl+w");
    REQUIRE(painter.map().encounters.size() == encounters + 1);
    const int number = painter.map().encounters[encounters]->index;
    CHECK(cells_of_encounter(painter.map(), number) == Cells{{40, 8}});

    // Copies come here too, also with the keys: to the cell under the mouse.
    painter.play("click \"figure Night Howler\"\nkey ctrl+c\nclick \"map 40,8\"\nkey ctrl+v");
    const core::Encounter& last = *painter.map().encounters[encounters];
    REQUIRE(last.creatures.size() == 1);
    CHECK(place_of(*last.creatures[0]) == Point{40, 8});
    painter.play("key Delete");
    CHECK(painter.map().encounters[encounters]->creatures.empty());
    CHECK(painter.document().knows_everything());
}

TEST_CASE("The map follows the trees") {
    Painter painter;
    // The robot finds a figure only if the map has been scrolled to it.
    painter.play(
        "click \"line Den of Disease\"\nkey RightArrow\nwait 2\n"
        "click \"line Encounters\"\nkey RightArrow\nwait 2\nclick \"line Ripped Body\"\n"
        "key RightArrow\nwait 2\nclick \"line Glistening Gem\"\nwait 3\n"
        "click \"figure Glistening Gem\"");
    const core::Encounter& body = painter.encounter("Ripped Body");
    CHECK(painter.desk().chosen().place == painter.path(body) / Step{Item, body.items[0]->index});
    painter.shot("map_follows");

    // Zoom keeps the cell under the mouse.
    painter.play("hold ctrl\nwheel -1\nrelease ctrl\nwait 2\nkey B\nclick \"tile 5\"");
    painter.play("click \"zoom in\"\nclick \"zoom in\"\nwait 2");
    painter.shot("map_large");
    painter.play("click \"map 34,24\"");
    CHECK(painter.at({34, 24}).bottom == grass);
    painter.play("key Minus\nkey Minus\nkey Minus\nkey Minus\nkey Minus\nkey Minus\nwait 2");
    painter.shot("map_small");
    painter.play("click \"map 10,10\"");
    CHECK(painter.at({10, 10}).bottom == grass);
    painter.play("key 0\nwait 2");
    painter.shot("map_same");

    // The map vanishes with its window.
    painter.document().remove(painter.place);
    painter.play("wait 2");
    CHECK(painter.workshop().sheets().count() == 0);
}

TEST_CASE("A map is made from nothing") {
    RunningEditor editor;
    const Path area{{Area, editor.tome().areas[0]->index}};
    const Path place = *editor.document().add(area, Map);
    const auto map = [&]() -> core::Map& { return *editor.document().find(place).as<core::Map>(); };
    editor.desk().open(place);
    editor.play(
        "wait 2\nset field.name Hut\nset map.width 9\nset map.height 7\nclick map.picture\n"
        "wait 2\ntype badlands\nwait 2\nclick \"file badlands.bmp\"\n"
        "click map.make_tiles\nwait 2");
    constexpr int floor = 1;
    constexpr int wall = 2;
    REQUIRE(map().tiles.size() > 2);
    map().tiles.find(wall)->walls = 0x88;  // nobody goes from it to the next row
    editor.document().touch(place);

    // The ground, and a wall with a gap from one side of the map to the other.
    editor.play(
        "click command.draw_map\nwait 6\nclick \"tile 1\"\nclick tool.fill\n"
        "click \"map 4,3\"\nclick layer.middle\nclick \"tile 2\"\nclick tool.brush\n"
        "drag \"map 0,3\" \"map 6,3\"");
    CHECK(cells_with_tile(map(), floor).size() == 63);
    CHECK(cells_with_tile(map(), wall).size() == 7);
    CHECK(map().blocks_way(3, 3, 3));
    CHECK_FALSE(map().blocks_way(7, 3, 3));

    // A door to come in, and a guest behind the wall.
    editor.play(
        "click tool.select\nright \"map 1,1\"\nclick new.entry_point\nwait 3\n"
        "set field.name Gate\nkey ctrl+w\n"
        "right \"map 2,5\"\nclick new.encounter\nwait 3\nset field.name Trolls\nkey ctrl+w\n"
        "right \"map 2,5\"\nclick new.creature\nwait 3\nset creature.name Troll\nkey ctrl+w");
    REQUIRE(map().entry_points.size() == 1);
    CHECK(can_stand(map(), place_of(*map().entry_points[0])));
    CHECK(place_of(*map().entry_points[0]) == Point{1, 1});
    REQUIRE(map().encounters.size() == 1);
    REQUIRE(map().encounters[0]->creatures.size() == 1);
    CHECK(place_of(*map().encounters[0]->creatures[0]) == Point{2, 5});

    // The bucket gives them the whole map, because there is a gap. Then the eraser takes one half.
    editor.play(
        "click layer.encounters\nclick \"encounter Trolls\"\nclick tool.fill\n"
        "click \"map 6,5\"");
    CHECK(cells_of_encounter(map(), 1).size() == 63);
    editor.play("click tool.eraser\nclick \"width 5\"\ndrag \"map 0,1\" \"map 8,1\"");
    CHECK(cells_of_encounter(map(), 1).size() == 27);
    CHECK(is_on_map(map(), *map().encounters[0], *map().encounters[0]->creatures[0]));
    editor.shot("map_from_nothing");
    CHECK(editor.document().knows_everything());

    // Nothing of it is left after enough steps back.
    while (editor.document().can_undo()) {
        editor.document().undo();
    }
    CHECK_FALSE(editor.document().find(place));
}

TEST_CASE("Every map of a tome is shown") {
    for (const auto language : {ors::l10n::Language::English, ors::l10n::Language::Russian}) {
        Painter painter(language);
        for (const auto& map : painter.tome().areas[0]->plot->maps) {
            painter.desk().open_map({painter.place[0], {Map, map->index}});
            painter.play("wait 5\nclick show.walls\nclick layer.encounters\nwait 2");
            painter.shot(std::format("map_{}_{}", map->index,
                                     language == ors::l10n::Language::English ? "en" : "ru"));
        }
        CHECK(painter.workshop().sheets().count() == painter.tome().areas[0]->plot->maps.size());
        CHECK(painter.document().is_saved());
        CHECK(painter.document().knows_everything());
    }
}
