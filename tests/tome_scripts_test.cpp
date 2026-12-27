// Runs every script of 2004 while the player gives random answers, and every script of 2.6.x if it
// is there.
#include <doctest/doctest.h>

#include <algorithm>
#include <array>
#include <cstddef>
#include <iterator>
#include <map>
#include <memory>
#include <set>
#include <span>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "core/game/battle.h"
#include "core/game/battle_moves.h"
#include "core/game/party.h"
#include "core/game/tomes.h"
#include "core/game/trade.h"
#include "core/game/turn.h"
#include "core/log.h"
#include "core/model/file_format.h"
#include "core/script/grammar.h"
#include "core/script/interpreter.h"
#include "core/vb.h"
#include "core/world.h"
#include "simple_fighter.h"
#include "test_host.h"

using namespace ors::core;
using namespace ors::tests;

namespace {

/// A player who presses anything.
class RestlessPlayer : public TestHost {
public:
    explicit RestlessPlayer(std::uint32_t seed) : random_(seed) {
        creature = [this](const auto& list) { return choose(list); };
        item = [this](const auto& list) { return choose(list); };
        shop = [this](const Shop& opened) -> Task<> {
            if (const ItemPtr thing = choose(things_for_sale(*opened.goods))) {
                co_await buy(*game, opened, thing);
            }
            if (const ItemPtr thing = choose(things_for_sale(game->active->items))) {
                co_await sell(*game, opened, thing);
            }
            ++deals;
        };
    }
    Task<Answer> show(Dialog dialog) override {
        Answer result;
        result.button = dialog.buttons[below(dialog.buttons.size())];
        if (!dialog.replies.empty()) {
            result.reply = static_cast<int>(below(dialog.replies.size()));
        }
        const char* texts[]{"", "yes", "no", "7", "ghost", "Borak"};
        result.text = texts[below(std::size(texts))];
        ++shown;
        co_return result;
    }

    int shown = 0;
    int deals = 0;

private:
    std::size_t below(std::size_t count) {
        // A script may ask the same thing again and again: the pool of The Hunt goes on until
        // nobody looks into it.
        constexpr int tired = 16;
        const int chosen = random_.below(static_cast<int>(count));
        return game->script_depth > tired ? 0 : static_cast<std::size_t>(chosen);
    }
    template <class T>
    T choose(const std::vector<T>& list) {
        return list.empty() || random_.below(8) == 0 ? nullptr : list[below(list.size())];
    }

    vb::Random random_;
};

struct Statistics {
    std::map<std::string, int> warnings;
    std::set<std::string> unknown;    // scripts that mention what they do not have
    std::set<std::string> misread;    // statements that change if they are written and read again
    std::set<std::string> read_only;  // variables that scripts try to change in vain
    int triggers = 0;
    int succeeded = 0;
    int windows = 0;
    int deals = 0;
    int battles = 0;  // begun by scripts
};
Statistics statistics;

/// Compares what the language of scripts can say. Files also hold remains of older statements in
/// bytes that nobody uses.
bool means_the_same(const Statement& a, const Statement& b) {
    using Kind = script::Piece::Kind;
    if (a.kind != b.kind || a.text != b.text) {
        return false;
    }
    const auto is_equal = [&](std::size_t at, std::size_t count) {
        return std::ranges::equal(std::span(a.b).subspan(at, count),
                                  std::span(b.b).subspan(at, count));
    };
    return std::ranges::all_of(script::syntax_of(a.kind)->parts(), [&](const script::Piece& piece) {
        const auto at = static_cast<std::size_t>(piece.at);
        switch (piece.kind) {
            case Kind::Variable: return is_equal(at, 2);
            case Kind::Cell: return is_equal(0, 2) && is_equal(3, 2);
            case Kind::Runes: return is_equal(0, 6);
            case Kind::Option: return (a.b[at] > 0) == (b.b[at] > 0);
            case Kind::Operation:
            case Kind::Choice:
            case Kind::Ending:
                // The old number of BriefLine becomes the new one.
                return is_equal(at, 1) || (piece.list == script::List::Dialogs && a.b[at] == 5);
            default: return true;
        }
    });
}

/// The templates of new characters make the party.
void add_party(Tome& tome, const World& world) {
    for (const Kingdom& kingdom : world.kingdoms) {
        if (static_cast<int>(tome.creatures.size()) < tome.party_size) {
            tome.creatures.append(std::make_shared<Creature>(*kingdom.character));
        }
    }
}

/// What to do with every script.
enum class Mode { Describe, OnMap, InBattle };

class ScriptRunner {
public:
    ScriptRunner(const GameFiles& files, const World& world, const TomeFile& tome, Mode mode)
        : mode_(mode), player_(1), game_(files, player_, 1) {
        player_.game = &game_;
        game_.rules = world.rules;
        game_.tome = *from_bytes<Tome>(*files.read(tome.folder + "/" + tome.file)).object;
        game_.tome_folder = tome.folder;
        add_party(game_.tome, world);
        for (const CreaturePtr& hero : game_.tome.creatures) {
            heroes_.push_back(*hero);
        }
        game_.active = game_.tome.creatures[0];
    }
    ~ScriptRunner() {
        statistics.windows += player_.shown;
        statistics.deals += player_.deals;
    }
    ScriptRunner(const ScriptRunner&) = delete;
    ScriptRunner& operator=(const ScriptRunner&) = delete;

    /// The party stands in the first encounter of the map.
    void run_tome(std::shared_ptr<Area> area) {
        area_ = std::move(area);
        map_ = area_->plot->maps[0];
        encounter_ = std::make_shared<Encounter>();
        position_ = {};
        creature_ = game_.active;
        run_all(triggers_of(game_.tome));
        for (const CreaturePtr& member : game_.tome.creatures.snapshot()) {
            run_creature(member);
        }
    }

    void run_map(std::shared_ptr<Area> area, std::shared_ptr<Map> map) {
        area_ = std::move(area);
        map_ = std::move(map);
        for (Cursor cursor(map_->encounters); const auto encounter = cursor.next();) {
            position_ = place_of(*encounter);
            run_encounter(encounter);
        }
    }

    /// Things of the library, as if they were in the last encounter of the last map.
    void run_library(const GameFiles& files, const std::string& name) {
        const std::string bytes = *files.read(name);
        const std::string extension = to_lower(name.substr(name.size() - 4));
        if (extension == ".rst") {
            const auto list = std::make_shared<Collection<Trigger>>();
            list->add_as_is(from_bytes<Trigger>(bytes).object);
            run_all(list);
        } else if (extension == ".rsi") {
            Collection<Item> items;
            items.add_as_is(from_bytes<Item>(bytes).object);
            run_items(items);
        } else if (extension == ".rsc") {
            run_creature(from_bytes<Creature>(bytes).object);
        } else if (extension == ".rse") {
            run_encounter(from_bytes<Encounter>(bytes).object);
        } else if (extension == ".rsr") {
            const auto theme = from_bytes<Theme>(bytes).object;
            for (const auto& encounter : theme->encounters) {
                run_encounter(encounter);
            }
            run_items(theme->items);
            for (const auto& creature : theme->creatures) {
                run_creature(creature);
            }
        }
    }

private:
    Point place_of(const Encounter& encounter) const {
        for (int x = 0; x <= map_->last_x(); ++x) {
            for (int y = 0; y <= map_->last_y(); ++y) {
                if (map_->at(x, y).encounter == encounter.index) {
                    return {x, y};
                }
            }
        }
        return {};
    }

    void run_encounter(const std::shared_ptr<Encounter>& encounter) {
        encounter_ = encounter;
        creature_ = game_.active;
        run_all(triggers_of(encounter));
        run_items(encounter->items);
        for (const CreaturePtr& one : encounter->creatures.snapshot()) {
            run_creature(one);
        }
    }

    void run_creature(const CreaturePtr& creature) {
        creature_ = creature;
        run_all(triggers_of(creature));
        run_items(creature->items);
        for (const auto& conversation : creature->conversations) {
            for (const auto& topic : conversation->topics) {
                run_all({topic, &topic->triggers});
            }
        }
        creature_ = game_.active;
    }
    /// Only what is here from the beginning: every battle may leave a body with all its scripts.
    void run_items(Collection<Item>& items) {
        for (const ItemPtr& item : items.snapshot()) {
            item_ = item;
            run_all(triggers_of(item));
            run_items(item->items);
        }
    }

    /// Runs all triggers of a list and what is inside of them.
    void run_all(const TriggerList& triggers) {
        for (Cursor cursor(*triggers); const TriggerPtr trigger = cursor.next();) {
            const auto creature = creature_;
            const auto item = item_;
            CAPTURE(trigger->name);
            switch (mode_) {
                case Mode::Describe: describe_one(trigger); break;
                case Mode::OnMap: fire_one(triggers, trigger); break;
                case Mode::InBattle: fire_in_battle(triggers, trigger); break;
            }
            run_all(triggers_of(trigger));
            run_items(trigger->items);
            for (Cursor creatures(trigger->creatures); const CreaturePtr one = creatures.next();) {
                run_creature(one);
            }
            creature_ = creature;
            item_ = item;
        }
    }

    /// Where the party is, and what the next trigger works with.
    void prepare() {
        player_.clear();
        game_.state = Game::State::Playing;
        game_.area = area_;
        game_.map = map_;
        game_.encounter = encounter_;
        game_.tome.area_index = area_->index;
        game_.tome.map_index = map_->index;
        game_.tome.map_x = position_.x;
        game_.tome.map_y = position_.y;
        game_.walk = {};
        game_.walk.goal = position_;
        auto& party = game_.tome.creatures;
        const auto left = std::count_if(party.begin(), party.end(), [](const CreaturePtr& member) {
            return !member->is(Creature::DmControlled);
        });
        // Scripts have sent some heroes away, or only their bodies are left.
        for (auto i = static_cast<std::size_t>(left); i < heroes_.size(); ++i) {
            party.append(std::make_shared<Creature>(heroes_[i]));
        }
        // Others have brought new friends, and the scripts are not made for a crowd.
        constexpr std::size_t most_members = 7;
        while (party.size() > most_members) {
            party.remove(party[party.size() - 1]);
        }
        for (const CreaturePtr& member : party) {
            member->hp = member->hp_max;
            begin_turn(*member);
        }
        appoint_leader(game_);
        game_.globals.creature_now = creature_;
        game_.globals.creature_target = game_.tome.creatures[0];
        game_.globals.item_now = item_;
    }

    void describe_one(const TriggerPtr& trigger) {
        const script::Scope scope{trigger.get(), area_.get(), &game_.tome};
        for (const Statement& statement : trigger->statements) {
            const std::string text = script::to_text(scope, statement);
            if (text.find(" #") != std::string::npos && statement.op() != Op::Comment) {
                statistics.unknown.insert(trigger->name);
            }
            const script::Parsed parsed = script::parse(scope, text);
            if (parsed.mistake && parsed.mistake->kind == script::Mistake::Kind::ReadOnly) {
                statistics.read_only.insert(parsed.mistake->found);
            } else if (parsed.mistake || !means_the_same(statement, parsed.statement)) {
                statistics.misread.insert(text);
            }
        }
        ++statistics.triggers;
    }

    void fire_one(const TriggerList& triggers, const TriggerPtr& trigger) {
        prepare();
        ++statistics.triggers;
        statistics.succeeded += run(fire_trigger(game_, triggers, trigger)) ? 1 : 0;
        if (game_.in_combat()) {
            ++statistics.battles;
            fight(game_);
        }
        REQUIRE(!game_.in_combat());
        REQUIRE(game_.script_depth == 0);
    }

    /// The same in the middle of a battle. The owner of the trigger has its turn, a member of the
    /// party or an enemy.
    void fire_in_battle(const TriggerList& triggers, const TriggerPtr& trigger) {
        prepare();
        const auto arena = std::make_shared<Encounter>();
        for (int i = 0; i < 3; ++i) {
            const auto enemy = arena->creatures.add();
            enemy->name = "Goblin";
            enemy->set(Creature::DmControlled, false);  // it does nothing by itself
        }
        CreaturePtr owner = creature_;
        if (!game_.tome.creatures.contains(owner)) {
            owner = std::make_shared<Creature>(*owner);
            owner->hp = std::max(owner->hp, 1);
            arena->creatures.append(owner);
        }
        const bool by_computer = owner->is(Creature::DmControlled);
        owner->set(Creature::DmControlled, false);
        game_.encounter = arena;
        run(start_battle(game_));
        for (int i = 0; game_.in_combat() && game_.active != owner && i < 20; ++i) {
            run(next_turn(game_));
        }
        if (game_.in_combat()) {
            ++statistics.triggers;
            choose_target(game_, owner, Motive::Closest);
            game_.globals.creature_now = owner;
            game_.globals.item_now = item_;
            statistics.succeeded += run(fire_trigger(game_, triggers, trigger)) ? 1 : 0;
            REQUIRE(game_.script_depth == 0);
        }
        for (int i = 0; game_.in_combat() && i < 3; ++i) {
            run(next_turn(game_));
        }
        game_.battle = nullptr;
        owner->set(Creature::DmControlled, by_computer);
    }

    Mode mode_;
    RestlessPlayer player_;
    Game game_;
    std::vector<Creature> heroes_;  // as they were at the beginning

    // What the next trigger begins with
    std::shared_ptr<Area> area_;
    std::shared_ptr<Map> map_;
    std::shared_ptr<Encounter> encounter_ = std::make_shared<Encounter>();
    Point position_;
    CreaturePtr creature_;
    ItemPtr item_ = std::make_shared<Item>();
};

/// Scripts of 2.6.x that the original broke off too: one calls itself, others leave the blocks of
/// their conditions with Branch until there is no place for one more.
bool is_known_mistake(std::string_view warning) {
    constexpr std::array scripts{"Check date",   "Telurgy and Self-Awareness",
                                 "StuckOnSpear", "Revivify costs 25",
                                 "Telekenisis",  "Telepathy",
                                 "Teleportation"};
    return std::any_of(scripts.begin(), scripts.end(), [&](std::string_view name) {
        return warning.find(name) != std::string_view::npos;
    });
}

void run_everything(Mode mode, bool community = false) {
    const GameFiles files = community ? files_of_both() : original_files();
    const std::vector<World> worlds = load_worlds(files);
    statistics = {};
    const auto previous = set_log_sink(
        [](LogLevel, std::string_view text) { ++statistics.warnings[std::string(text)]; });
    std::vector<TomeFile> tomes = list_tomes(files);
    std::erase_if(tomes, [&](const TomeFile& t) { return is_community(t.folder) != community; });
    for (const TomeFile& tome : tomes) {
        CAPTURE(tome.folder);
        const World* const world = find_world(worlds, tome.folder);
        REQUIRE(world);
        ScriptRunner runner(files, *world, tome, mode);
        for (const auto& area : tome.tome->areas) {
            const auto bytes = files.read(files.find(tome.folder, area->file_name));
            area->plot = bytes ? from_bytes<Plot>(*bytes).object : nullptr;
            REQUIRE(area->plot);
            runner.run_tome(area);
            for (const auto& map : area->plot->maps) {
                runner.run_map(area, map);
            }
        }
        if (&tome == &tomes.back() && !community) {
            for (const auto& path : all_files()) {
                const std::string name = path.lexically_relative(original_data()).generic_string();
                if (name.starts_with("Library/")) {
                    runner.run_library(files, name);
                }
            }
        }
    }
    set_log_sink(previous);
    for (const auto& [text, times] : statistics.warnings) {
        if (!community || !is_known_mistake(text)) {
            FAIL_CHECK(times << " times: " << text);
        }
    }
}

}  // namespace

TEST_CASE("Statements of all scripts of 2004 make sense") {
    run_everything(Mode::Describe);
    CHECK(statistics.triggers > 4500);
    // Mistakes of the authors, such statements do nothing
    CHECK(statistics.unknown == std::set<std::string>{"Challenged by drunk", "Lunaspell",
                                                      "Wizard Brains", "gem transformer",
                                                      "replenish stocks"});
    CHECK(statistics.misread == std::set<std::string>{});
    CHECK(statistics.read_only == std::set<std::string>{});
}

TEST_CASE("All scripts of 2004 run") {
    run_everything(Mode::OnMap);
    CHECK(statistics.triggers > 5000);
    CHECK(statistics.battles > 0);
    CHECK(statistics.deals > 0);
    MESSAGE("scripts: " << statistics.triggers << ", succeeded: " << statistics.succeeded
                        << ", windows: " << statistics.windows
                        << ", battles: " << statistics.battles << ", deals: " << statistics.deals);
}

TEST_CASE("All scripts of 2004 run in the middle of a battle") {
    run_everything(Mode::InBattle);
    CHECK(statistics.triggers > 4500);
    MESSAGE("scripts: " << statistics.triggers << ", succeeded: " << statistics.succeeded
                        << ", windows: " << statistics.windows);
}

TEST_CASE("All scripts of 2.6.x run" * doctest::skip(!has_community_data())) {
    for (const Mode mode : {Mode::Describe, Mode::OnMap, Mode::InBattle}) {
        run_everything(mode, /*community=*/true);
        CHECK(statistics.triggers > 7000);
        MESSAGE("scripts: " << statistics.triggers << ", succeeded: " << statistics.succeeded
                            << ", windows: " << statistics.windows << ", battles: "
                            << statistics.battles << ", deals: " << statistics.deals);
        CHECK(statistics.misread == std::set<std::string>{});
    }
}
