// Fights every battle of the tomes of 2004 with a simple player.
#include <doctest/doctest.h>

#include <algorithm>
#include <map>
#include <memory>
#include <string>
#include <vector>

#include "core/game/battle.h"
#include "core/game/gathering.h"
#include "core/game/roster.h"
#include "core/game/tomes.h"
#include "core/log.h"
#include "core/model/file_format.h"
#include "core/player_files.h"
#include "core/world.h"
#include "simple_fighter.h"
#include "test_host.h"

using namespace ors::core;
using namespace ors::tests;

namespace {

struct Statistics {
    int battles = 0;
    int won = 0;
    int lost = 0;
    int escaped = 0;  // the enemies are alive, but nobody of the party is on the field
    int actions = 0;
    std::map<std::string, int> warnings;
};

class Fighters {
public:
    Fighters(const GameFiles& files, const World& world, const TomeFile& tome)
        : files_(files),
          folder_(tome.folder),
          tome_(*from_bytes<Tome>(*files.read(tome.folder + "/" + tome.file)).object) {
        FilesInMemory nothing;
        Roster roster(nothing);
        Gathering gathering(tome_, roster);
        vb::Random random(1);
        while (gathering.add_ready(world, random)) {
        }
        REQUIRE(!tome_.creatures.empty());
    }

    void run_map(const std::shared_ptr<Area>& area, const std::shared_ptr<Map>& map,
                 Statistics& statistics) {
        for (const auto& encounter : map->encounters.snapshot()) {
            const auto& creatures = encounter->creatures;
            if (encounter->is(Encounter::CanFight) &&
                std::any_of(creatures.begin(), creatures.end(),
                            [](const CreaturePtr& creature) { return creature->is_alive(); })) {
                run_battle(area, map, encounter, statistics);
            }
        }
    }

private:
    /// Every battle begins with a fresh party.
    void run_battle(const std::shared_ptr<Area>& area, const std::shared_ptr<Map>& map,
                    const std::shared_ptr<Encounter>& encounter, Statistics& statistics) {
        CAPTURE(folder_);
        CAPTURE(map->name);
        CAPTURE(encounter->name);
        TestHost host;
        host.answer = Button::Done;
        Game game(files_, host, static_cast<std::uint32_t>(++statistics.battles));
        game.tome = tome_;
        game.tome_folder = folder_;
        game.area = area;
        game.map = map;
        game.encounter = encounter;
        game.active = game.tome.creatures[0];
        game.tome.area_index = area->index;
        game.tome.map_index = map->index;
        const Point cell = place_of(*map, *encounter);
        game.tome.map_x = cell.x;
        game.tome.map_y = cell.y;
        game.walk.goal = cell;
        game.walk.retreat = cell;
        for (const CreaturePtr& member : game.tome.creatures) {
            member->hp = member->hp_max;
        }

        run(start_battle(game));
        statistics.actions += fight(game);
        CHECK(game.script_depth == 0);
        if (game.state == Game::State::PartyDied) {
            ++statistics.lost;
        } else if (std::none_of(encounter->creatures.begin(), encounter->creatures.end(),
                                [](const CreaturePtr& one) { return one->is_alive(); })) {
            ++statistics.won;
        } else {
            ++statistics.escaped;
        }
    }

    static Point place_of(const Map& map, const Encounter& encounter) {
        for (int x = 0; x <= map.last_x(); ++x) {
            for (int y = 0; y <= map.last_y(); ++y) {
                if (map.at(x, y).encounter == encounter.index) {
                    return {x, y};
                }
            }
        }
        return {};
    }

    const GameFiles& files_;
    std::string folder_;
    Tome tome_;
};

}  // namespace

TEST_CASE("Every battle of 2004 comes to an end") {
    const GameFiles files = original_files();
    const std::vector<World> worlds = load_worlds(files);
    REQUIRE(!worlds.empty());
    static Statistics* current = nullptr;
    int battles = 0;
    for (const TomeFile& tome : list_tomes(files)) {
        Statistics statistics;
        current = &statistics;
        const auto previous = set_log_sink(
            [](LogLevel, std::string_view text) { ++current->warnings[std::string(text)]; });
        Fighters fighters(files, worlds.front(), tome);
        for (const auto& area : tome.tome->areas) {
            const auto bytes = files.read(files.find(tome.folder, area->file_name));
            area->plot = bytes ? from_bytes<Plot>(*bytes).object : nullptr;
            REQUIRE(area->plot);
            for (const auto& map : area->plot->maps) {
                fighters.run_map(area, map, statistics);
            }
        }
        set_log_sink(previous);
        for (const auto& [text, times] : statistics.warnings) {
            FAIL_CHECK(tome.folder << ", " << times << " times: " << text);
        }
        MESSAGE(tome.folder << ": battles " << statistics.battles << ", won " << statistics.won
                            << ", lost " << statistics.lost << ", escaped " << statistics.escaped
                            << ", actions " << statistics.actions);
        CHECK(statistics.won >= statistics.battles / 2);
        battles += statistics.battles;
    }
    CHECK(battles > 100);
}
