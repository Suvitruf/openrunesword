// Casts every spell of 2004, on the map and in a battle.
#include <doctest/doctest.h>

#include <algorithm>
#include <array>
#include <map>
#include <memory>
#include <string>
#include <tuple>
#include <vector>

#include "camp.h"
#include "core/game/battle.h"
#include "core/game/skills.h"
#include "core/game/sorcery.h"
#include "core/game/tomes.h"
#include "core/model/file_format.h"
#include "core/world.h"
#include "test_host.h"

using namespace ors::core;
using namespace ors::tests;

namespace {

/// Finds spells in objects and in everything inside them. Each one is there once.
class SpellBook {
public:
    std::vector<TriggerPtr> spells() const {
        std::vector<TriggerPtr> result;
        for (const auto& [key, spell] : spells_) {
            result.push_back(spell);
        }
        return result;
    }

    template <class T>
    void look_into(const Collection<T>& list) {
        for (const auto& one : list) {
            look_into(*one);
        }
    }
    void look_into(const Trigger& trigger) {
        if (is_spell(trigger)) {
            const auto runes = runes_of(trigger);
            REQUIRE(runes);
            spells_.emplace(std::tuple(trigger.name, trigger.type, runes->b),
                            std::make_shared<Trigger>(trigger));
        }
        look_into(trigger.triggers);
        look_into(trigger.creatures);
        look_into(trigger.items);
    }
    void look_into(const Item& item) {
        look_into(item.triggers);
        look_into(item.items);
    }
    void look_into(const Creature& creature) {
        look_into(creature.triggers);
        look_into(creature.items);
        for (const auto& conversation : creature.conversations) {
            for (const auto& topic : conversation->topics) {
                look_into(topic->triggers);
            }
        }
    }
    void look_into(const Encounter& encounter) {
        look_into(encounter.triggers);
        look_into(encounter.creatures);
        look_into(encounter.items);
    }
    void look_into(const Theme& theme) {
        look_into(theme.triggers);
        look_into(theme.encounters);
        look_into(theme.creatures);
        look_into(theme.items);
    }
    void look_into(const Map& map) {
        look_into(map.encounters);
        look_into(map.themes);
    }
    void look_into(const Tome& tome) {
        look_into(tome.triggers);
        look_into(tome.creatures);
    }

private:
    std::map<std::tuple<std::string, int, decltype(Statement::b)>, TriggerPtr> spells_;
};

/// Everything in the tomes, in the library and in the skills of new characters.
std::vector<TriggerPtr> all_spells() {
    SpellBook book;
    const GameFiles files = original_files();
    for (const World& world : load_worlds(files)) {
        for (const Kingdom& kingdom : world.kingdoms) {
            book.look_into(*kingdom.character);
        }
    }
    for (const auto& path : all_files()) {
        const std::string bytes = read_file(path);
        const std::string extension = to_lower(path.extension().string());
        if (extension == ".tom") {
            book.look_into(*from_bytes<Tome>(bytes).object);
        } else if (extension == ".rsa") {
            book.look_into(from_bytes<Plot>(bytes).object->maps);
        } else if (extension == ".rst") {
            book.look_into(*from_bytes<Trigger>(bytes).object);
        } else if (extension == ".rsi") {
            book.look_into(*from_bytes<Item>(bytes).object);
        } else if (extension == ".rsc") {
            book.look_into(*from_bytes<Creature>(bytes).object);
        } else if (extension == ".rse") {
            book.look_into(*from_bytes<Encounter>(bytes).object);
        } else if (extension == ".rsr") {
            book.look_into(*from_bytes<Theme>(bytes).object);
        }
    }
    return book.spells();
}

/// A caster with one spell and a lot of health. Its spell is heard when it begins.
struct Tower : Camp {
    explicit Tower(const Trigger& example) {
        game.tome.creatures.remove(nira);
        game.map->runes.fill(9);
        for (const CreaturePtr& creature : {borak, goblin, orc}) {
            creature->hp = creature->hp_max = 30000;
        }
        goblin->set(Creature::Aggressive, true);
        spell = borak->triggers.add();
        spell->copy_from(example);
        Statement& runes = spell->statements.front();
        runes.b[6] = 0;  // never fails
        length = static_cast<int>(
            std::count_if(runes.b.begin(), runes.b.begin() + 6, [](int rune) { return rune > 0; }));
        spell->statements.insert(spell->statements.begin() + 1,
                                 statement(Op::PlaySound, {}, "the spell"));
    }

    bool is_heard() const {
        return std::count(host.sounds.begin(), host.sounds.end(), "the spell") > 0;
    }

    TriggerPtr spell;
    int length = 0;
};

}  // namespace

TEST_CASE("Every spell of 2004 can be cast") {
    const std::vector<TriggerPtr> spells = all_spells();
    std::array<int, 7> lengths{};
    for (const TriggerPtr& spell : spells) {
        CAPTURE(spell->name);
        Tower on_map(*spell);
        CAPTURE(on_map.length);
        ++lengths[static_cast<std::size_t>(on_map.length)];
        run(use_skill(on_map.game, {on_map.spell}, on_map.goblin));
        CHECK(on_map.is_heard());

        // Two runes in a turn: those of one or two work at once.
        Tower in_battle(*spell);
        Game& game = in_battle.game;
        run(start_battle(game));
        REQUIRE(game.active == in_battle.borak);
        add_sound(in_battle.borak->triggers, Event::PreTurn, "a turn");
        in_battle.host.sounds.clear();
        run(use_skill(game, {in_battle.spell}, in_battle.goblin));
        for (int i = 0; i < 5 && game.in_combat() && !in_battle.is_heard(); ++i) {
            run(defend(game));
        }
        REQUIRE(in_battle.is_heard());
        const auto& sounds = in_battle.host.sounds;
        CHECK(std::count(sounds.begin(), std::find(sounds.begin(), sounds.end(), "the spell"),
                         "a turn") == (in_battle.length + 1) / 2 - 1);
    }
    MESSAGE("spells: " << spells.size() << ", with 1-2 runes: " << lengths[1] + lengths[2]
                       << ", 3-4: " << lengths[3] + lengths[4]
                       << ", 5-6: " << lengths[5] + lengths[6]);
}
