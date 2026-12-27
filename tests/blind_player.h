// A player who needs no screen: calls the same rules as the windows.
#pragma once

#include <algorithm>
#include <cstdint>
#include <memory>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#include "core/game/battle.h"
#include "core/game/doors.h"
#include "core/game/examine.h"
#include "core/game/inventory.h"
#include "core/game/rest.h"
#include "core/game/saves.h"
#include "core/game/search.h"
#include "core/game/skills.h"
#include "core/game/talk.h"
#include "core/game/tome_wizard.h"
#include "core/game/trade.h"
#include "core/game/turn.h"
#include "player.h"
#include "session.h"

namespace ors::tests {

class BlindPlayer : public Player {
public:
    /// Begins the tome with the ready characters. A tome of 2.6.x has a folder instead of a name.
    explicit BlindPlayer(const std::string& tome, std::uint32_t seed = 1) : seed_(seed) {
        begin(core::is_community(tome) ? community_tome(tome) : original_tome(tome));
    }
    /// The same, but the tome is a new one.
    explicit BlindPlayer(const NewTome& order, std::uint32_t seed = 1) : seed_(seed) {
        const core::GameFiles& files = files_for(order.world);
        const core::World world = world_in(order.world);
        const auto stories = core::list_stories(files, world);
        const auto story = std::find_if(stories.begin(), stories.end(), [&](const auto& file) {
            return file.tome->name == order.story;
        });
        REQUIRE(story != stories.end());
        core::vb::Random random(seed);
        const auto tome = core::make_tome(files, world, random, *story->tome, order.wish);
        auto file = core::keep_own_tome(files_, world.folder, *tome, /*time=*/1);
        REQUIRE(file);
        begin(std::move(*file));
    }

    /// A tome among files that nobody else knows. They must stay there until the party has left it.
    BlindPlayer(const core::GameFiles& files, const std::string& folder, std::uint32_t seed = 1)
        : own_files_(&files), seed_(seed) {
        const std::vector<core::TomeFile> tomes = core::list_tomes(files);
        const auto found = std::ranges::find(tomes, folder, &core::TomeFile::folder);
        REQUIRE(found != tomes.end());
        begin(*found);
    }

    core::Game::State state() override { return session_->game.state; }
    core::Game& game() override { return session_->game; }
    /// The folder of the player: saved games and the roster.
    core::PlayerFiles& files() { return files_; }

    void walk(core::Point cell) override {
        session_->walk_to(cell);
        read();
    }

    void open_door() override {
        run(core::open_door(game()));
        read();
    }

    void search(const std::vector<std::string>& wanted) override {
        wanted_ = wanted;
        run(core::search_here(game()));
        wanted_.clear();
        run(core::finish_action(game()));
        read();
    }

    void choose(core::CreaturePtr member) override {
        REQUIRE_FALSE(game().in_combat());  // the portraits are not there
        game().active = std::move(member);
    }

    void talk(const std::string& partner, const std::vector<std::string>& topics,
              const Trader& trader) override {
        CAPTURE(partner);
        auto next = topics.begin();
        host().partner = partner;
        host().topic = [&](const core::Talk& talk) -> core::TopicPtr {
            CHECK(talk.partner->name == partner);
            return next == topics.end() ? find_farewell(talk) : find_topic(talk, *next++);
        };
        host().shop = [&](const core::Shop& shop) { return trade(shop, trader); };
        run(core::talk(game()));
        CHECK(next == topics.end());
        host().partner.clear();
        host().topic = nullptr;
        host().shop = nullptr;
        read();
    }

    void use(const std::string& thing, core::CreaturePtr target) override {
        const core::ItemPtr item = take_out(thing);
        host().answer = core::Button::Yes;
        host().creature = [&](const std::vector<core::CreaturePtr>&) { return target; };
        run(core::examine_item(game(), item, /*can_use=*/true));
        host().creature = nullptr;
        host().answer = core::Button::Done;
        read();
    }

    void combine(const std::string& thing, const std::string& onto) override {
        const core::ItemPtr item = take_out(thing);
        const core::ItemPtr target = take_out(onto);
        CHECK(move({.item = item, .onto = target, .spot = target->inventory_spot}));
        read();
    }

    void bash(const std::string& chest) override {
        const core::ItemPtr item = find_in_bag(game().active->items, chest);
        REQUIRE(item);
        host().answer = core::Button::Bash;
        run(core::examine_item(game(), item, /*can_use=*/false));
        host().answer = core::Button::Done;
        read();
    }

    void put_on(const std::string& thing) override {
        const core::ItemPtr item = take_out(thing);
        move({.item = item, .to = core::ItemList::Worn});
        CAPTURE(thing);
        CAPTURE(game().active->name);
        CHECK(item->is_ready());
    }

    void take_off(const std::string& thing) override {
        const core::ItemPtr item = game().active->item_in_hand();
        CHECK(is_called(*item, thing));
        move({.item = item, .from = core::ItemList::Worn});
        CHECK_FALSE(item->is_ready());
    }

    void give(const std::string& thing, core::CreaturePtr receiver) override {
        const core::ItemPtr item = take_out(thing);
        move({.item = item,
              .from = item->is_ready() ? core::ItemList::Worn : core::ItemList::Bag,
              .to = core::ItemList::Friend,
              .receiver = std::move(receiver)});
    }

    void use_skill(const std::string& name, core::CreaturePtr target) override {
        CAPTURE(name);
        for (const core::Skill& skill : core::skills_of(*game().active)) {
            if (skill.trigger->name == name) {
                host().creature = [&](const std::vector<core::CreaturePtr>&) { return target; };
                run(core::use_skill(game(), skill));
                host().creature = nullptr;
                read();
                return;
            }
        }
        FAIL("there is no such skill");
    }

    void raise_skill(const std::string& name) override {
        const core::CreaturePtr me = game().active;
        const core::TriggerPtr skill = find_skill(*me, name);
        REQUIRE(skill);
        core::begin_raising(*me);
        run(core::raise_skill(game(), me, skill));
        run(core::finish_raising(game(), me));
        read();
    }

    void camp() override {
        run(core::camp(game()));
        read();
    }

    void hurry() override {
        hurries_ = true;
        game().options.fast_move = true;
    }

    void attack(core::CreaturePtr enemy) override {
        run(core::attack(game(), std::move(enemy)));
        read();
    }
    void defend() override {
        run(core::defend(game()));
        read();
    }

    void save() override { REQUIRE(core::save_game(game(), "Test", ++saved_, "")); }
    void load() override {
        auto file = core::load_game(files_, core::list_saved_games(files_).at(0));
        REQUIRE(file);
        ++seed_;  // other dice, like in the program
        open(std::move(*file));
        run(core::start_tome(game()));
        CHECK(host().dialogs.empty());
    }

private:
    void begin(core::TomeFile file) {
        open(std::move(file));
        session_->add_ready_party();
        run(core::start_tome(game()));
        read();
    }
    TestHost& host() { return session_->host; }

    void open(core::TomeFile file) {
        const core::GameFiles& files = own_files_ != nullptr ? *own_files_ : files_for(file.folder);
        session_ = std::make_unique<Session>(files_, std::move(file), seed_, files);
        game().options.fast_move = hurries_;
        host().game = &game();
        host().ground = [this] { return take_wanted(); };
        host().decide = [this](const core::Dialog& dialog) {
            core::Answer answer = answer_to(dialog);
            const auto& buttons = dialog.buttons;
            if (std::count(buttons.begin(), buttons.end(), host().answer) > 0) {
                answer.button = host().answer;
            }
            return answer;
        };
    }

    /// The host has answered everything already.
    void read() { host().clear(); }

    bool move(core::ItemMove change) {
        change.owner = game().active;
        change.receiver = change.receiver ? change.receiver : game().active;
        return run(core::move_item(game(), std::move(change)));
    }

    core::Task<> trade(const core::Shop& shop, const Trader& trader) {
        while (const std::optional<Deal> deal = trader ? trader(shop) : std::nullopt) {
            game().active = deal->member;
            if (deal->buy) {
                co_await core::buy(game(), shop, deal->buy);
            } else {
                co_await core::sell(game(), shop, deal->sell);
            }
        }
    }

    core::Task<> take_wanted() {
        for (const std::string& name : wanted_) {
            for (const core::ItemPtr& item : game().encounter->items.snapshot()) {
                if (is_called(*item, name)) {
                    co_await take(item, nullptr);
                    break;
                }
                const core::ItemPtr inside = find_thing(item->items, name);
                if (inside && co_await core::examine_item(game(), item, /*can_use=*/false)) {
                    co_await take(inside, item);
                    break;
                }
            }
        }
    }
    core::Task<> take(core::ItemPtr item, core::ItemPtr container) {
        co_await core::move_item(
            game(), {.item = item,
                     .from = container ? core::ItemList::Container : core::ItemList::Ground,
                     .to = core::ItemList::Bag,
                     .owner = game().active,
                     .receiver = game().active,
                     .container = container,
                     .searching = true});
    }

    /// Something that lies in the bag, or in a chest there.
    core::ItemPtr take_out(const std::string& name) {
        CAPTURE(name);
        const auto& bag = game().active->items;
        if (const core::ItemPtr item = find_in_bag(bag, name)) {
            return item;
        }
        for (const core::ItemPtr& chest : bag.snapshot()) {
            if (const core::ItemPtr inside = find_thing(chest->items, name)) {
                if (game().rules.things_have_limits) {
                    host().answer = core::Button::Use;  // or the chest stays closed
                }
                REQUIRE(run(core::examine_item(game(), chest, /*can_use=*/true)));
                host().answer = core::Button::Done;
                move({.item = inside, .from = core::ItemList::Container, .container = chest});
                const core::ItemPtr item = find_in_bag(bag, name);
                REQUIRE(item);
                return item;
            }
        }
        FAIL("there is no such thing");
        return nullptr;
    }

    core::FilesInMemory files_;
    const core::GameFiles* own_files_ = nullptr;
    std::uint32_t seed_;
    bool hurries_ = false;
    std::unique_ptr<Session> session_;
    std::vector<std::string> wanted_;
    int saved_ = 0;
};

}  // namespace ors::tests
