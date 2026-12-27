// Leads a party through a tome like a person who knows the way: fights, heals wounds, camps, picks
// up weapons, and after a defeat loads the last saved game.
#pragma once

#include <doctest/doctest.h>

#include <algorithm>
#include <array>
#include <cstddef>
#include <functional>
#include <iterator>
#include <limits>
#include <map>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#include "core/game/battle_moves.h"
#include "core/game/battlefield.h"
#include "core/game/bodies.h"
#include "core/game/gear.h"
#include "core/game/path.h"
#include "core/game/skills.h"
#include "core/text.h"
#include "player.h"
#include "route.h"

namespace ors::tests {

class Leader {
public:
    explicit Leader(Player& player) : player_(player) { player.leave_only_at(std::nullopt); }

    /// The party is dead, it has left the tome, or it cannot win any more. Then nothing happens.
    bool is_over() { return failed_ || player_.state() != core::Game::State::Playing; }

    // Only while the party is in the tome
    core::Game& game() { return player_.game(); }
    core::Point position() { return game().position(); }
    std::ptrdiff_t count_dead() {
        const auto& party = game().tome.creatures;
        return std::count_if(party.begin(), party.end(),
                             [](const auto& member) { return !member->is_alive(); });
    }
    std::vector<core::CreaturePtr> living() {
        std::vector<core::CreaturePtr> team;
        const auto& party = game().tome.creatures;
        std::copy_if(party.begin(), party.end(), std::back_inserter(team),
                     [](const auto& member) { return member->is_alive(); });
        return team;
    }
    /// Those who have been alive and are dead now. By the rules of 2.6.4 they are not in the party
    /// any more, and whoever comes back to life is another object with the same name.
    std::ptrdiff_t count_lost(const std::vector<core::CreaturePtr>& team) {
        return std::count_if(team.begin(), team.end(), [&](const auto& member) {
            return !member->is_alive() && !find_member([&](const core::Creature& other) {
                return other.name == member->name;
            });
        });
    }

    bool has_quest(const std::string& name) {
        const auto& journals = game().tome.journals;
        return std::any_of(journals.begin(), journals.end(), [&](const auto& journal) {
            return core::contains_ignoring_case(journal->text, name);
        });
    }

    /// One part of the story. If somebody dies for good, it begins again from the place where it
    /// began. The longer it takes, the more losses the party agrees with.
    void play(const std::function<void()>& part) {
        const bool can_come_back = !rules().dead_become_bodies;
        const int most_attempts = can_come_back ? 15 : 30;
        const int patience = can_come_back ? 3 : 10;
        constexpr int attempts_before_rest = 3;
        act([] {});  // a tome may begin with a battle
        REQUIRE_FALSE(is_over());
        player_.save();
        player_.load();  // the player goes on with it on another day
        const std::vector<std::string> weapons = weapons_;
        bool has_rested = false;
        for (int attempt = 1; attempt <= most_attempts; ++attempt) {
            if (attempt >= attempts_before_rest && !has_rested) {
                has_rested = rest();
            }
            const auto team = living();
            player_.prepare_answers({});
            act([] {});  // somebody may wait where the party has slept
            part();
            if (player_.state() == core::Game::State::LeftTome ||
                (!is_over() && count_lost(team) <= attempt / patience)) {
                return;
            }
            note("defeat " + std::to_string(attempt));
            player_.load();  // with other luck
            failed_ = false;
            weapons_ = weapons;
        }
        FAIL("the party cannot win here");
    }
    /// Bad luck with the dice of a script: another attempt will bring something else.
    void insist(bool is_fine, const std::string& reason) {
        if (!is_over() && !is_fine) {
            give_up(reason);
        }
    }
    /// What has happened so far, a line for every event.
    const std::string& story() const { return story_; }

    /// Who has this thing, null for nobody
    core::CreaturePtr owner_of(const std::string& thing) {
        const auto owner = std::find_if(party().begin(), party().end(), [&](const auto& member) {
            return find_thing(member->items, thing) != nullptr;
        });
        return owner == party().end() ? nullptr : *owner;
    }

    /// Comes to the cell and fights on the way. Some cells move the party to another place or are
    /// exits.
    void go(core::Point cell) { go(cell, cell); }
    void go(core::Point cell, core::Point arrival) {
        prepare();
        note("to " + std::to_string(cell.x) + "," + std::to_string(cell.y));
        CAPTURE(cell.x);
        CAPTURE(cell.y);
        constexpr int most_walks = 50;
        player_.leave_only_at(cell);
        for (int i = 0; i < most_walks && !is_over() && position() != arrival; ++i) {
            walk(cell);
        }
        player_.leave_only_at(std::nullopt);
        if (!is_over()) {
            REQUIRE(position().x == arrival.x);
            REQUIRE(position().y == arrival.y);
        }
    }

    /// Goes any distance on this map to the nearest cell of the place with this name, and opens the
    /// doors on the way. On a map from the generator every place is somewhere else each time.
    void travel(const std::string& place) {
        come_to(place, [&](const core::Encounter& encounter) { return encounter.name == place; });
    }
    /// The same for a place with this number, others may have the same name.
    void travel(int place) {
        come_to("place " + std::to_string(place),
                [&](const core::Encounter& encounter) { return encounter.index == place; });
    }
    /// Comes to a place from where the story takes the party to another map.
    void travel(const std::string& place, const std::string& next_map) {
        const std::string map = is_over() ? "" : game().map->name;
        const auto is_there = [&](Point cell) {
            const auto encounter = game().map->encounter_at(cell.x, cell.y);
            return encounter && encounter->name == place;
        };
        travel(place, is_there);
        if (!is_over() && game().map->name == map) {
            give_up("nobody has taken the party away");
        }
        if (!is_over()) {
            REQUIRE(game().map->name == next_map);
        }
    }
    /// The same if the story takes the party to this cell of the same map. The first time may be
    /// not enough.
    void travel(const std::string& place, core::Point arrival) {
        const auto is_there = [&](Point cell) {
            const auto encounter = game().map->encounter_at(cell.x, cell.y);
            return encounter && encounter->name == place;
        };
        for (int i = 0; i < 3 && !is_over() && position() != arrival; ++i) {
            if (is_there(position())) {
                go_out();
            }
            travel(place, [&](Point cell) { return cell == arrival || is_there(cell); });
        }
        if (!is_over() && position() != arrival) {
            give_up("nobody has taken the party away");
        }
    }
    /// Comes to people who are ready to attack, but talks with them.
    void visit(const std::string& place) {
        player_.prefer(core::Button::Talk);
        travel(place);
        player_.prefer(std::nullopt);
    }
    /// Leaves the place and comes back: those who are there may have something new to say.
    void come_again(const std::string& place) {
        go_out();
        travel(place);
    }
    /// Attacks those who would let the party go.
    void attack(const std::string& place) {
        player_.prefer(core::Button::Fight);
        travel(place);
        player_.prefer(std::nullopt);
    }
    /// Follows an enemy that runs from place to place until it is dead.
    void chase(const std::string& enemy) {
        const auto is_there = [&](const auto& place) {
            return std::any_of(place->creatures.begin(), place->creatures.end(),
                               [&](const CreaturePtr& creature) {
                                   return creature->name == enemy && creature->is_alive();
                               });
        };
        for (int i = 0; i < 100 && !is_over(); ++i) {
            const auto& places = game().map->encounters;
            const auto place = std::find_if(places.begin(), places.end(), is_there);
            if (place == places.end()) {
                return;
            }
            if (*place == game().encounter) {
                go_out();  // it fights when the party comes in again
            }
            travel(std::string((*place)->name));
        }
    }
    /// Enters the place with this thing in the hand and gives these answers, until the thing stays
    /// there. Wandering monsters may come first.
    void bring(const std::string& thing, const std::string& place,
               const std::vector<std::string>& answers) {
        for (int i = 0; i < 10 && !is_over() && owner_of(thing); ++i) {
            answer(answers);
            travel(place);
            const Point there = is_over() ? Point{} : position();
            go_out();
            if (hold(thing)) {
                CreaturePtr bearer = game().active;
                if (is_cursed(*bearer->item_in_hand())) {
                    bearer = find_member([](const core::Creature& member) {
                        return !is_cursed(*member.item_in_hand());
                    });
                    if (!bearer) {
                        give_up("nobody can take it in the hand");
                        return;
                    }
                    hand_over(game().active, thing, bearer);
                }
                act(bearer, [&] { player_.put_on(thing); });
                answer(answers);
                walk(there);
            }
        }
        if (!is_over()) {
            REQUIRE_FALSE(owner_of(thing));
        }
    }
    /// Goes to another map, or out of the tome.
    void leave_through(const std::string& exit) {
        leave_by(exit, [&](const core::EntryPoint& entry) { return entry.name == exit; });
    }
    /// The same for an exit with this number.
    void leave_through(int exit) {
        leave_by("exit " + std::to_string(exit),
                 [&](const core::EntryPoint& entry) { return entry.index == exit; });
    }
    /// Waits until the tome itself brings the party to this map.
    void wait_for(const std::string& map) {
        prepare();
        CAPTURE(map);
        const auto has_come = [&] { return game().map->name == map; };
        if (!is_over()) {
            pass_time(has_come);
        }
        if (!is_over()) {
            REQUIRE(has_come());
        }
    }

    /// Walks to and fro until wandering enemies have left this thing to the party.
    void wait_for_loot(const std::string& thing) {
        prepare();
        if (!is_over()) {
            pass_time([&] { return owner_of(thing) != nullptr; }, /*may_sleep=*/false);
        }
        if (!is_over() && !owner_of(thing)) {
            give_up("nobody has brought it");
        }
    }

    /// The party may have to look for it more than once, and not everybody can carry it.
    void find(const std::string& thing) {
        CAPTURE(thing);
        for (int i = 0; i < 100 && !is_over() && !owner_of(thing); ++i) {
            inherit_keys();
            meet_guards();
            if (!is_over()) {
                act(party()[static_cast<std::size_t>(i) % party().size()],
                    [&] { player_.search({thing}); });
            }
        }
        if (!is_over() && !owner_of(thing) && has_enemies(*game().map, position())) {
            give_up("the thing is guarded");
        }
        if (!is_over()) {
            REQUIRE(owner_of(thing));
            finds_.push_back(thing);
        }
    }

    /// Everybody in turn takes one of these things until there are none.
    void share(const std::string& thing) {
        bool is_there = true;
        for (std::size_t i = 0; is_there && !is_over(); ++i) {
            REQUIRE(i < 100);
            act(party()[i % party().size()], [&] { player_.search({thing}); });
            is_there = !is_over() && find_in_bag(game().encounter->items, thing);
        }
    }

    /// What the party says to the next questions of the tome, every answer once.
    void answer(const std::vector<std::string>& answers) { player_.prepare_answers(answers); }

    /// Its owner uses it, also on itself if the thing asks for somebody.
    void use(const std::string& thing) {
        if (!hold(thing)) {
            return;
        }
        const CreaturePtr user = game().active;
        const auto& triggers = find_thing(user->items, thing)->triggers;
        const bool needs_target =
            std::any_of(triggers.begin(), triggers.end(), [](const core::TriggerPtr& trigger) {
                return trigger->event() == core::Event::OnUseOnCreature;
            });
        if (act([&] { player_.use(thing, needs_target ? user : nullptr); })) {
            prepare();
        }
    }
    /// The party says these topics one after another.
    void talk(const std::string& partner, const std::vector<std::string>& topics) {
        act([&] { player_.talk(partner, topics, nullptr); });
    }
    /// Everybody buys such things while there are any and the money is enough. The shop opens after
    /// the topic.
    void buy(const std::string& merchant, const std::string& topic,
             const std::vector<std::string>& wanted) {
        if (!pool_money()) {
            return;
        }
        trade(merchant, topic, [&](const core::Shop& shop) -> std::optional<Deal> {
            for (const ItemPtr& item : *shop.goods) {
                if (std::find(wanted.begin(), wanted.end(), item->name) == wanted.end()) {
                    continue;
                }
                for (const CreaturePtr& member : party()) {
                    if (member->is_alive() && member->money() >= shop.price_of(*item)) {
                        return Deal{.member = member, .buy = item};
                    }
                }
            }
            return std::nullopt;
        });
    }

    /// The party buys such clothes and weapons for everybody who becomes stronger with them, as
    /// long as somebody has enough money for one more. The first things are more important.
    void equip(const std::string& merchant, const std::string& topic,
               const std::vector<std::string>& things) {
        if (!pool_money()) {
            return;
        }
        const auto needs = [&](const core::Creature& member, const ItemPtr& thing) {
            if (!member.is_alive() || !can_carry(member, *thing)) {
                return false;
            }
            if (thing->damage > 0) {
                return !is_cursed(*member.item_in_hand()) && gain(member, thing) > 1;
            }
            return has_place(member, *thing) && can_wear(member, *thing);
        };
        trade(merchant, topic, [&](const core::Shop& shop) -> std::optional<Deal> {
            for (const std::string& name : things) {
                const ItemPtr thing = find_in_bag(*shop.goods, name);
                if (!thing) {
                    continue;
                }
                std::ptrdiff_t missing =
                    std::count_if(party().begin(), party().end(),
                                  [&](const CreaturePtr& member) { return needs(*member, thing); });
                for (const CreaturePtr& member : party()) {
                    missing -= count_spare(*member, name);
                }
                if (const CreaturePtr buyer = find_member([&](const core::Creature& member) {
                        return member.money() >= shop.price_of(*thing);
                    });
                    buyer && missing > 0) {
                    return Deal{.member = buyer, .buy = thing};
                }
            }
            return std::nullopt;
        });
        for (const std::string& name : things) {
            for (const CreaturePtr& member : members()) {
                const CreaturePtr owner =
                    is_over() ? nullptr : find_member([&](const core::Creature& one) {
                        return count_spare(one, name) > 0;
                    });
                if (!owner) {
                    break;
                }
                if (needs(*member, find_in_bag(owner->items, name))) {
                    if (member != owner) {
                        hand_over(owner, name, member);
                    }
                    act(member, [&] { player_.put_on(name); });
                }
            }
        }
    }
    /// The richest member gets the money of the others. Returns null if there is nobody any more.
    core::CreaturePtr pool_money() {
        core::CreaturePtr cashier;
        if (is_over()) {
            return cashier;
        }
        for (const CreaturePtr& member : party()) {
            if (member->is_alive() && (!cashier || member->money() > cashier->money())) {
                cashier = member;
            }
        }
        for (const CreaturePtr& member : members()) {
            for (const ItemPtr& coins : member->items.snapshot()) {
                if (cashier && member != cashier && coins->is_money() && !is_over()) {
                    hand_over(member, coins->name, cashier);
                }
            }
        }
        return cashier;
    }
    void sell(const std::string& merchant, const std::string& topic,
              const std::vector<std::string>& things) {
        trade(merchant, topic, [&](const core::Shop&) -> std::optional<Deal> {
            for (const std::string& name : things) {
                for (const CreaturePtr& member : party()) {
                    const ItemPtr thing = find_in_bag(member->items, name);
                    if (thing && !thing->is_ready() && member->is_alive()) {
                        return Deal{.member = member, .sell = thing};
                    }
                }
            }
            return std::nullopt;
        });
    }
    /// From now on the party goes over a cell in one step and not in three. Whatever happens on
    /// every step happens less often.
    void hurry() { player_.hurry(); }

    /// The party sleeps in a quiet place and stays there until it can camp again on the way.
    void rest_well() {
        const auto can_camp = [&] { return this->can_camp(); };
        pass_time(can_camp);
        if (!is_over()) {
            camp();
        }
        pass_time(can_camp);
    }

    /// From now on everybody spends the points on these skills up to these levels, the first ones
    /// are more important.
    struct Lesson {
        std::string skill;
        int level = 100;
    };
    void learn(const std::vector<Lesson>& lessons) {
        lessons_ = lessons;
        prepare();
    }
    /// From now on the party takes such things from the places of its battles.
    void collect(const std::vector<std::string>& valuables) { valuables_ = valuables; }
    /// From now on these things heal their owners too when much health is lost.
    void heal_with(const std::vector<std::string>& things) {
        remedies_.insert(remedies_.end(), things.begin(), things.end());
    }
    /// From now on everybody puts such things on, if they lie at the places of the battles.
    void wear(const std::vector<std::string>& clothes) { clothes_ = clothes; }
    /// Nothing else kills these enemies.
    void fight_with(const std::vector<std::string>& weapons, const std::string& enemy) {
        only_weapons_[enemy] = weapons;
    }
    /// The party has only a few such weapons and does not waste them on others.
    void save_for(const std::string& enemy, const std::string& weapon) {
        saved_weapons_[weapon] = enemy;
    }
    /// From now on the owner of this skill uses it against at least so many enemies.
    void strike_crowds_with(const std::string& skill, int least_enemies) {
        crowd_skill_ = skill;
        crowd_ = least_enemies;
    }
    /// From now on the owner of this thing uses it as soon as it meets such an enemy.
    void strike_with(const std::string& thing, const std::string& enemy) {
        strikes_[thing] = enemy;
    }
    /// One blow of this weapon is enough for an enemy, the poison does the rest.
    void poison_with(const std::string& weapon) {
        poison_ = weapon;
        weapons_.push_back(weapon);
    }

    /// Comes to an enemy who must stay alive. The thing catches it as soon as less than a quarter
    /// of its health is left.
    void hunt(core::Point cell, const std::string& prey, const std::string& trap) {
        prey_ = prey;
        trap_ = trap;
        go(cell);
        prey_.clear();
        if (!is_over() && owner_of(trap)) {
            give_up("the prey is dead");
        }
    }
    void combine(const std::string& thing, const std::string& onto) {
        if (hold(thing)) {
            const core::CreaturePtr owner = game().active;
            if (!find_thing(owner->items, onto) && hold(onto)) {
                hand_over(game().active, onto, owner);
            }
            act(owner, [&] { player_.combine(thing, onto); });
        }
    }
    /// The strongest member breaks the lock of a chest from a bag. It may take time.
    void break_open(const std::string& chest) {
        const CreaturePtr fighter = is_over() ? nullptr : find_fighter(/*anybody=*/true);
        if (fighter && hold(chest) && game().active != fighter) {
            hand_over(game().active, chest, fighter);
        }
        const auto is_locked = [&] {
            const core::ItemPtr item = find_in_bag(game().active->items, chest);
            return item && item->family != static_cast<int>(core::ItemFamily::None);
        };
        for (int i = 0; i < 100 && hold(chest) && is_locked(); ++i) {
            act([&] { player_.bash(chest); });
        }
    }
    void open_door(const std::string& key) {
        if (hold(key)) {
            act([&] { player_.open_door(); });
        }
    }

    /// Takes a weapon for those enemies whom others do not hurt. The strongest member who has
    /// none yet carries it, the first weapon of all may take the place of another one.
    void take_weapon(const std::string& weapon, bool is_main = false) {
        if (is_over()) {
            return;
        }
        if (is_main) {
            weapons_.insert(weapons_.begin(), weapon);
        } else {
            weapons_.push_back(weapon);
        }
        find(weapon);
        const core::CreaturePtr owner = owner_of(weapon);
        const core::CreaturePtr fighter = find_fighter(is_main);
        if (fighter && fighter != owner && hold(weapon)) {
            hand_over(game().active, weapon, fighter);
        }
    }

private:
    using Point = core::Point;
    using CreaturePtr = core::CreaturePtr;
    using ItemPtr = core::ItemPtr;

    const core::Ruleset& rules() { return game().rules; }
    const core::Collection<core::Creature>& party() { return game().tome.creatures; }
    /// Those that lie in this place, also on the bodies of the dead.
    std::vector<ItemPtr> things_here() {
        std::vector<ItemPtr> things;
        for (const ItemPtr& item : game().encounter->items) {
            things.push_back(item);
            if (core::find_dead_in(*item)) {
                things.insert(things.end(), item->items.begin(), item->items.end());
            }
        }
        return things;
    }
    ItemPtr find_here(const std::string& name) {
        for (const ItemPtr& item : things_here()) {
            if (is_called(*item, name)) {
                return item;
            }
        }
        return nullptr;
    }
    /// The same people for a loop in which anything may happen, nobody after the end.
    std::vector<CreaturePtr> members() {
        return is_over() ? std::vector<CreaturePtr>{} : party().snapshot();
    }

    /// This attempt cannot succeed any more.
    void give_up(const std::string& reason) {
        note(reason);
        failed_ = true;
    }

    // ----------------------------------------------------------------------------------- Ways

    static bool has_cell(const core::Map& map, const std::function<bool(Point)>& fits) {
        for (int x = 0; x <= map.last_x(); ++x) {
            for (int y = 0; y <= map.last_y(); ++y) {
                if (fits({x, y})) {
                    return true;
                }
            }
        }
        return false;
    }

    void come_to(const std::string& place,
                 const std::function<bool(const core::Encounter&)>& is_it) {
        const auto is_there = [&](Point cell) {
            const auto encounter = game().map->encounter_at(cell.x, cell.y);
            return encounter && is_it(*encounter);
        };
        // Whoever stops at an exit leaves the map, so another cell of the place is better.
        const auto is_inside = [&](Point cell) { return is_there(cell) && !is_exit(cell); };
        const bool has_inside = !is_over() && has_cell(*game().map, is_inside);
        travel(place, has_inside ? std::function<bool(Point)>(is_inside) : is_there);
        if (!is_over() && !is_there(position())) {
            give_up("the party is somewhere else");
        }
    }
    void leave_by(const std::string& exit,
                  const std::function<bool(const core::EntryPoint&)>& is_it) {
        if (is_over()) {
            return;
        }
        CAPTURE(exit);
        const auto& entries = game().map->entry_points;
        const auto entry = std::find_if(entries.begin(), entries.end(),
                                        [&](const auto& one) { return is_it(*one); });
        REQUIRE(entry != entries.end());
        const Point cell{(*entry)->map_x, (*entry)->map_y};
        const auto is_in = [this](int area, int map) {
            return game().tome.area_index == area && game().map->index == map;
        };
        const int area = game().tome.area_index;
        const int map = game().map->index;
        // Some exits lead to another cell of the same map.
        const auto other_side = is_in((*entry)->area_index, (*entry)->map_index)
                                    ? entries.find((*entry)->entry_index)
                                    : nullptr;
        const auto is_there = [&](Point there) {
            return other_side && there == Point{other_side->map_x, other_side->map_y};
        };
        const auto has_left = [&] {
            return is_over() || (other_side ? is_there(position())
                                            : is_in((*entry)->area_index, (*entry)->map_index));
        };
        player_.leave_only_at(cell);
        for (int i = 0; i < 5 && !has_left() && is_in(area, map); ++i) {
            if (position() == cell) {
                prepare();
                act([&] { player_.open_door(); });  // without a door the game asks about the exit
            } else {
                travel(exit, [&](Point there) { return there == cell || is_there(there); });
            }
        }
        player_.leave_only_at(std::nullopt);
        if (!has_left()) {
            give_up("this is another map");
        }
    }

    void travel(const std::string& goal, const std::function<bool(Point)>& is_goal) {
        prepare();
        note("to " + goal);
        CAPTURE(goal);
        constexpr int most_walks = 500;
        const auto map = is_over() ? nullptr : game().map;
        const auto has_come = [&] { return game().map != map || is_goal(position()); };
        for (int i = 0; i < most_walks && !is_over() && !has_come(); ++i) {
            const std::vector<Point> route = find_route(
                *map, position(), is_goal, [&](const core::Tile& door) { return price_of(door); });
            if (route.empty()) {
                give_up("there is no way");  // nobody can open a door, for example
                return;
            }
            const Point here = position();
            if (hurts(here) || hurts(route.front())) {
                brace_for(route);
            }
            if (is_over() || game().map != map || position() != here) {
                continue;
            }
            const auto doors = doors_to(*map, position(), side_of(route.front()));
            if (doors.empty()) {
                walk(last_direct(route));
            } else if (act(find_doorman(*doors.front()), [&] { player_.open_door(); })) {
                prepare();
            }
        }
        if (!is_over()) {
            REQUIRE(has_come());
        }
    }
    /// Those who have fled from the battle still guard their things. They fight when the party
    /// comes in again.
    void meet_guards() {
        for (int i = 0; i < 20 && !is_over() && has_enemies(*game().map, position()); ++i) {
            const auto guarded = game().map->encounter_at(position().x, position().y);
            for (const CreaturePtr& guard : guarded->creatures) {
                const auto only = only_weapons_.find(guard->name);
                if (guard->is_alive() && only != only_weapons_.end() &&
                    !find_member([&](const core::Creature& member) {
                        return find_first(member.items, only->second) != nullptr;
                    })) {
                    give_up("the only good weapon lies among the guards");
                    return;
                }
            }
            go_out();
            travel("guards",
                   [&](Point cell) { return game().map->encounter_at(cell.x, cell.y) == guarded; });
        }
    }
    /// Leaves the place, but not the map.
    void go_out() {
        if (!is_over()) {
            const auto place = game().map->encounter_at(position().x, position().y);
            travel("the way out",
                   [&](Point cell) { return game().map->encounter_at(cell.x, cell.y) != place; });
        }
    }
    int side_of(Point neighbour) {
        const Point here = position();
        for (int side = 0; side < 4; ++side) {
            if (core::Map::neighbour(here.x, here.y, side) == neighbour) {
                return side;
            }
        }
        FAIL("the way has a gap");
        return 0;
    }
    /// The last cell of the way that the party finds by itself without meeting anybody else.
    /// It does not stop at an exit that it only passes. Through heat it goes cell by cell.
    Point last_direct(const std::vector<Point>& route) {
        const core::Map& map = *game().map;
        if (hurts(route.front())) {
            return route.front();
        }
        for (auto goal = route.rbegin(); goal != route.rend(); ++goal) {
            if (goal != route.rbegin() && is_exit(*goal)) {
                continue;
            }
            const std::vector<Point> path = core::find_path(map, position(), *goal);
            const auto is_fine = [&](Point cell) {
                return !hurts(cell) &&
                       (std::find(route.begin(), route.end(), cell) != route.end() ||
                        (!has_enemies(map, cell) && landing(map, cell) == cell));
            };
            if (!path.empty() && path.back() == *goal &&
                std::all_of(path.begin(), path.end(), is_fine)) {
                return *goal;
            }
        }
        return route.front();
    }

    /// How many steps are worth a walk around this door. Less than 0 if nobody can open it.
    int price_of(const core::Tile& door) {
        if (door.keys() == 0) {
            return 5;
        }
        return find_owner_of_key(door) ? 10 : find_thief() ? 30 : -1;
    }
    CreaturePtr find_doorman(const core::Tile& door) {
        CreaturePtr doorman = find_owner_of_key(door);
        if (!doorman && door.keys() > 0) {
            doorman = find_thief();
        }
        return doorman ? doorman : find_member([](const core::Creature&) { return true; });
    }
    CreaturePtr find_owner_of_key(const core::Tile& door) {
        return find_member([&](const core::Creature& member) {
            return std::any_of(member.items.begin(), member.items.end(), [&](const ItemPtr& item) {
                const int needed = rules().doors_wear_out ? door.keys() : item->keys();
                return item->keys() > 0 && (item->keys() & door.keys()) == needed;
            });
        });
    }
    CreaturePtr find_thief() {
        return find_member([](const core::Creature& member) {
            return find_skill(member, "Pick Locks") != nullptr;
        });
    }
    CreaturePtr find_member(const std::function<bool(const core::Creature&)>& fits) {
        const auto found = std::find_if(
            party().begin(), party().end(),
            [&](const CreaturePtr& member) { return member->is_alive() && fits(*member); });
        return found == party().end() ? nullptr : *found;
    }

    // ------------------------------------------------------------------------------- Battles

    /// Every action takes time, and wandering monsters may come. The party fights them at once, so
    /// nobody else has to expect a battle. Returns true if there was one.
    bool act(const std::function<void()>& action) {
        if (!is_over()) {
            action();
        }
        const bool has_battle = is_fighting();
        if (has_battle) {
            fight();
        }
        return has_battle;
    }
    /// The dead do nothing.
    bool act(const CreaturePtr& member, const std::function<void()>& action) {
        return act([&] {
            if (member->is_alive()) {
                player_.choose(member);
                action();
            }
        });
    }
    void walk(Point goal) {
        if (act([&] { player_.walk(goal); })) {
            prepare();
        }
    }
    void trade(const std::string& merchant, const std::string& topic, const Trader& trader) {
        act([&] { player_.talk(merchant, {topic}, trader); });
    }
    /// The dead can give everything away.
    void hand_over(const CreaturePtr& owner, const std::string& thing,
                   const CreaturePtr& receiver) {
        act([&] {
            player_.choose(owner);
            player_.give(thing, receiver);
        });
    }

    bool is_fighting() { return !is_over() && game().in_combat(); }

    void fight() {
        std::map<std::string, int> enemies;
        for (const core::Fighter& fighter : game().battle->fighters) {
            enemies[fighter.creature->name] +=
                core::are_enemies(*party()[0], *fighter.creature) && fighter.creature->is_alive()
                    ? 1
                    : 0;
        }
        std::string event = "battle with";
        for (const auto& [name, count] : enemies) {
            event += count > 0 ? " " + std::to_string(count) + " " + name + "," : "";
        }
        note(event);
        int turns = 0;
        while (is_fighting()) {
            REQUIRE(++turns < 2000);
            const CreaturePtr me = game().active;
            const auto battle = game().battle;
            heal(/*level=*/50);
            if (!core::keeps_turn(game(), battle, me) || drink(/*level=*/35)) {
                continue;
            }
            if (const CreaturePtr prey = weak_prey(); prey && find_in_bag(me->items, trap_)) {
                player_.use(trap_, prey);
                continue;
            }
            if (use_strike()) {
                continue;
            }
            if (find_skill(*me, crowd_skill_) && me->hp * 2 > me->hp_max &&
                me->action_points() == me->action_points_max() && enemies_left() >= crowd_) {
                player_.use_skill(crowd_skill_, make_plan().enemy);
                continue;
            }
            const Point cell = core::cell_of(*me);
            const int points = me->action_points();
            const Plan plan = make_plan();
            const ItemPtr held = me->item_in_hand();
            if (plan.weapon && plan.weapon != held) {
                player_.put_on(plan.weapon->name);
            } else if (plan.enemy && !plan.weapon && held->is_ready()) {
                player_.take_off(held->name);
            }
            if (plan.enemy) {
                player_.attack(plan.enemy);
            }
            if (is_fighting() && core::keeps_turn(game(), battle, me) &&
                me->action_points() == points && core::cell_of(*me) == cell) {
                player_.defend();  // there is nothing else to do
            }
        }
        note("after " + std::to_string(turns) + " actions");
    }

    /// See strike_with().
    bool use_strike() {
        for (const auto& [thing, enemy] : strikes_) {
            const ItemPtr item = find_in_bag(game().active->items, thing);
            for (const core::Fighter& fighter : game().battle->fighters) {
                const CreaturePtr target = fighter.creature;
                if (item && !item->triggers.empty() && target->name == enemy &&
                    target->is_alive()) {
                    player_.use(thing, target);
                    return true;
                }
            }
        }
        return false;
    }

    int enemies_left() {
        const auto& fighters = game().battle->fighters;
        return static_cast<int>(
            std::count_if(fighters.begin(), fighters.end(), [&](const core::Fighter& fighter) {
                return fighter.creature->is_alive() &&
                       core::are_enemies(*game().active, *fighter.creature);
            }));
    }

    struct Plan {
        CreaturePtr enemy;
        ItemPtr weapon;  // null for bare hands
        double turns = std::numeric_limits<double>::max();
        double use = 0;  // how much damage of the enemy one of these turns prevents
    };

    /// Kills the most dangerous enemies first, but also those who will be dead soon.
    Plan make_plan() {
        const CreaturePtr me = game().active;
        const CreaturePtr prey = weak_prey();
        Plan best;
        for (const core::Fighter& fighter : game().battle->fighters) {
            const CreaturePtr& enemy = fighter.creature;
            if (!core::are_enemies(*me, *enemy) || !enemy->is_alive() || enemy == prey) {
                continue;
            }
            const auto only = only_weapons_.find(enemy->name);
            const ItemPtr weapon = only == only_weapons_.end()
                                       ? best_weapon(*me, enemy.get())
                                       : find_first(me->items, only->second);
            if (only != only_weapons_.end() && !weapon) {
                continue;
            }
            const int reach = weapon ? weapon->max_range(game().rules) : 1;
            const int steps = std::max(core::combat_range(*me, *enemy) - reach, 0);
            const double points = std::max(me->action_points_max(), 1);
            const double walk = steps * me->movement_cost(game().rules) / points;
            const double blows = enemy->hp / std::max(damage(*me, weapon, enemy.get()), 0.01);
            Plan plan{enemy, weapon, walk + blows};
            if (const ItemPtr dagger = find_in_bag(me->items, poison_);
                dagger && only == only_weapons_.end()) {
                plan = {enemy, dagger, walk + (is_poisoned(*enemy) ? 10 : 1)};
            }
            const ItemPtr claws = enemy->item_in_hand();
            constexpr double usual_danger = 10;  // of those whose attacks are in the scripts
            const double danger =
                claws->is_ready() ? damage(*enemy, claws, me.get()) : usual_danger;
            plan.use = danger / plan.turns;
            if (plan.use > best.use) {
                best = plan;
            }
        }
        return best;
    }

    static bool is_poisoned(const core::Creature& creature) {
        return std::any_of(
            creature.triggers.begin(), creature.triggers.end(),
            [](const core::TriggerPtr& trigger) { return trigger->is(core::Trigger::Poison); });
    }

    static ItemPtr find_first(const core::Collection<core::Item>& items,
                              const std::vector<std::string>& names) {
        for (const std::string& name : names) {
            if (const ItemPtr item = find_in_bag(items, name)) {
                return item;
            }
        }
        return nullptr;
    }

    /// Nobody may strike it any more, see hunt().
    CreaturePtr weak_prey() {
        for (const core::Fighter& fighter : game().battle->fighters) {
            const CreaturePtr& creature = fighter.creature;
            if (creature->name == prey_ && creature->is_alive() &&
                creature->hp < creature->hp_max / 4) {
                return creature;
            }
        }
        return nullptr;
    }

    // ------------------------------------------------------------------------------ Weapons

    /// Nobody can put it away.
    static bool is_cursed(const core::Item& item) {
        return std::any_of(item.triggers.begin(), item.triggers.end(),
                           [](const core::TriggerPtr& trigger) {
                               return trigger->is(core::Trigger::Curse) ||
                                      trigger->event() == core::Event::PreUnReady;
                           });
    }

    /// The average damage of one turn next to the enemy, or next to somebody without armour.
    static double damage(const core::Creature& me, const ItemPtr& weapon,
                         const core::Creature* enemy) {
        const ItemPtr used = weapon && weapon->is_shooter() ? me.ammo() : weapon;
        const core::Dice dice = core::Dice::from_code(used ? std::max(used->damage - 1, 0) : 0);
        double damage = dice.count * (dice.sides + 1) / 2.0 + dice.bonus;
        damage += (me.strength_now() - 10) / 3.0;
        int to_hit = me.attack_bonus();
        int cost = 0;
        if (weapon) {
            const int skill = 2 * level_with(me, *weapon);
            damage += weapon->damage_bonus + used->damage_bonus + skill;
            to_hit += weapon->attack_bonus + skill;
            cost = weapon->action_points();
        }
        if (enemy) {
            damage *= 1 - enemy->damage_resistance(used ? used->damage_type() : 0) / 100.0;
            damage *= 1 - armor_of(*enemy);
        }

        constexpr int usual_defense = 13;
        const int least = (enemy ? enemy->defense() : usual_defense) - to_hit;  // on the die
        constexpr int usual_cost = 10;
        cost = cost == 0 ? usual_cost : cost;
        double hits = 0;
        for (int points = me.action_points_max(); points > 0; points -= cost) {
            const int lack = std::max(cost - points, 0);  // the last blow is worse
            hits += std::clamp(21 - least - lack, 1, 20) / 20.0;
        }
        return hits * damage;
    }
    /// Skills in weapons are called like the weapons: "Sword", "Dagger".
    static int level_with(const core::Creature& me, const core::Item& weapon) {
        int level = 0;
        for (const core::TriggerPtr& skill : me.triggers) {
            if (skill->event() == core::Event::PreRollAttack &&
                core::contains_ignoring_case(weapon.name, skill->name)) {
                level += core::level_of(*skill).value_or(0);
            }
        }
        return level;
    }
    /// Which part of the damage it takes away.
    static double armor_of(const core::Creature& creature) {
        constexpr int body_parts = 8;
        double sum = 0;
        for (int part = 0; part < body_parts; ++part) {
            sum += std::clamp(creature.body_resistance_with_armor(part), 0, 100) / 100.0;
        }
        return sum / body_parts;
    }

    bool is_weapon(const core::Creature& me, const ItemPtr& item, const core::Creature* enemy) {
        const auto saved = saved_weapons_.find(item->name);
        if ((saved != saved_weapons_.end() && (!enemy || enemy->name != saved->second)) ||
            core::why_not_wear(me, *item, rules())) {
            return false;
        }
        if (item->is_shooter()) {
            return item->is_ready() && !core::lacks_ammo(me);
        }
        const int place = item->wear_type();
        return !item->is_ammo() && item->damage > 0 && !is_cursed(*item) &&
               (place == core::Item::OneHand ||
                (place == core::Item::TwoHands && !wears(me, core::Item::Shield)));
    }

    /// Out of the bag. Null if bare hands are the best weapon.
    ItemPtr best_weapon(const core::Creature& me, const core::Creature* enemy) {
        const ItemPtr hand = me.item_in_hand();
        if (is_cursed(*hand)) {
            return hand;
        }
        ItemPtr best = hand->is_ready() && is_weapon(me, hand, enemy) ? hand : nullptr;
        for (const ItemPtr& item : me.items) {
            if (is_weapon(me, item, enemy) && damage(me, item, enemy) > damage(me, best, enemy)) {
                best = item;
            }
        }
        return best;
    }

    /// How much stronger this one becomes with the weapon.
    double gain(const core::Creature& me, const ItemPtr& weapon) {
        return !is_weapon(me, weapon, nullptr)
                   ? 0
                   : damage(me, weapon, nullptr) - damage(me, best_weapon(me, nullptr), nullptr);
    }

    bool is_chosen_weapon(const core::Item& item) {
        return std::find(weapons_.begin(), weapons_.end(), item.name) != weapons_.end();
    }

    /// The strongest one who has no chosen weapon yet, or just the strongest one.
    CreaturePtr find_fighter(bool anybody) {
        CreaturePtr best;
        for (const CreaturePtr& member : party()) {
            const auto& items = member->items;
            const bool has_weapon =
                std::any_of(items.begin(), items.end(),
                            [&](const ItemPtr& item) { return is_chosen_weapon(*item); });
            if (member->is_alive() && (anybody || !has_weapon) &&
                (!best || member->strength > best->strength)) {
                best = member;
            }
        }
        return best;
    }

    /// The dead open no doors.
    void inherit_keys() {
        for (const CreaturePtr& member : members()) {
            for (const ItemPtr& item : member->items.snapshot()) {
                if (!is_over() && !member->is_alive() && item->keys() > 0) {
                    hold(item->name);
                }
            }
        }
    }

    /// Weapons fall out of the hands in a battle, and the dead leave better ones.
    void arm() {
        for (const std::string& weapon : weapons_) {
            if (is_over() || owner_of(weapon) || !find_here(weapon)) {
                continue;
            }
            const CreaturePtr fighter = find_fighter(weapon == weapons_.front());
            act(fighter ? fighter : find_fighter(/*anybody=*/true),
                [&] { player_.search({weapon}); });
        }
        for (int i = 0; i < 20 && !is_over() && take_better_weapon(); ++i) {
        }
        for (const CreaturePtr& member : members()) {
            if (is_over() || !member->is_alive()) {
                continue;
            }
            if (const ItemPtr best = best_weapon(*member, nullptr); best && !best->is_ready()) {
                act(member, [&] { player_.put_on(best->name); });
            }
        }
    }
    /// The one who becomes the strongest with it gets a weapon that nobody needs: it lies here or
    /// in a bag of somebody else.
    bool take_better_weapon() {
        CreaturePtr member;
        CreaturePtr owner;
        ItemPtr weapon;
        double most = 0.5;  // for less than that nobody takes the trouble
        const auto consider = [&](const auto& items, const CreaturePtr& keeper) {
            const ItemPtr needed = keeper ? best_weapon(*keeper, nullptr) : nullptr;
            for (const ItemPtr& item : items) {
                if (item->is_ready() || item == needed || is_chosen_weapon(*item)) {
                    continue;
                }
                for (const CreaturePtr& one : party()) {
                    if (one != keeper && one->is_alive() && !is_cursed(*one->item_in_hand()) &&
                        can_carry(*one, *item) && gain(*one, item) > most) {
                        most = gain(*one, item);
                        member = one;
                        owner = keeper;
                        weapon = item;
                    }
                }
            }
        };
        consider(things_here(), nullptr);
        for (const CreaturePtr& one : party()) {
            if (one->is_alive()) {
                consider(one->items, one);
            }
        }
        if (!weapon) {
            return false;
        }
        const std::string name = weapon->name;
        if (owner) {
            hand_over(owner, name, member);
        } else {
            act(member, [&] { player_.search({name}); });
        }
        return !is_over() && find_in_bag(member->items, name);
    }

    /// Without skill heavy armour takes too many action points. The numbers are from the scripts of
    /// the skill "Battle Armor".
    bool can_wear(const core::Creature& me, const core::Item& item) {
        if (core::why_not_wear(me, item, rules())) {
            return false;
        }
        const core::TriggerPtr skill = find_skill(me, "Battle Armor");
        constexpr std::array most_points{0, 5, 8, 12, 15};
        const std::size_t level =
            skill ? static_cast<std::size_t>(skill->skill_points / skill->turns) : 0;
        return item.action_points() <= most_points[std::min(level, most_points.size() - 1)];
    }
    static bool wears(const core::Creature& me, int type) {
        return std::any_of(me.items.begin(), me.items.end(), [&](const ItemPtr& item) {
            return item->is_ready() && item->wear_type() == type;
        });
    }
    /// How many such things nobody wears.
    static std::ptrdiff_t count_spare(const core::Creature& owner, const std::string& name) {
        return std::count_if(owner.items.begin(), owner.items.end(), [&](const ItemPtr& item) {
            return is_called(*item, name) && !item->is_ready();
        });
    }
    /// The place for it is free, or something worse is there.
    static bool has_place(const core::Creature& me, const core::Item& item) {
        const int type = item.wear_type();
        const auto lets = [&](const ItemPtr& worn) {
            return !worn->is_ready() || worn->wear_type() != type ||
                   (worn->resistance < item.resistance && !is_cursed(*worn));
        };
        return std::all_of(me.items.begin(), me.items.end(), lets) &&
               (type != core::Item::Shield || !wears(me, core::Item::TwoHands));
    }
    void dress_up() {
        for (const std::string& name : clothes_) {
            for (const CreaturePtr& member : members()) {
                const ItemPtr thing = is_over() ? nullptr : find_here(name);
                if (!thing) {
                    break;
                }
                if (member->is_alive() && can_wear(*member, *thing) && has_place(*member, *thing) &&
                    can_carry(*member, *thing)) {
                    act(member, [&] { player_.search({name}); });
                    if (find_in_bag(member->items, name)) {
                        act(member, [&] { player_.put_on(name); });
                    }
                }
            }
        }
    }

    bool can_carry(const core::Creature& me, const core::Item& item) {
        // By the rules of 2.6.4 much luggage makes everybody slow.
        const int part = rules().agility_limits_bulk ? 75 : 100;
        return (me.weight() + item.weight()) * 100 <= me.weight_max() * part &&
               (me.bulk() + item.bulk()) * 100 <= me.bulk_max(rules()) * part;
    }
    /// Dead enemies keep their things until somebody looks for them.
    void search_the_dead() {
        const auto& creatures = game().encounter->creatures;
        const bool has_things =
            std::any_of(creatures.begin(), creatures.end(), [](const CreaturePtr& creature) {
                return !creature->is_alive() && !creature->items.empty();
            });
        if (has_things && !has_enemies(*game().map, position())) {
            act([&] { player_.search({}); });
        }
    }
    /// By the rules of 2.6.4 the dead of the party leave their bags behind. The story may need
    /// something out of them.
    void inherit_finds() {
        const auto lies_on_a_body = [&](const std::string& name) {
            const auto& things = game().encounter->items;
            return std::any_of(things.begin(), things.end(), [&](const ItemPtr& body) {
                return core::find_dead_in(*body) && find_thing(body->items, name);
            });
        };
        for (const std::string& name : finds_) {
            for (const CreaturePtr& member : members()) {
                if (!is_over() && member->is_alive() && !owner_of(name) && lies_on_a_body(name)) {
                    act(member, [&] { player_.search({name}); });
                }
            }
        }
    }
    void take_valuables() {
        for (const std::string& name : valuables_) {
            for (int i = 0; i < 10 && !is_over(); ++i) {
                const ItemPtr thing = find_here(name);
                const CreaturePtr porter =
                    !thing ? nullptr : find_member([&](const core::Creature& member) {
                        return can_carry(member, *thing);
                    });
                if (!porter) {
                    break;
                }
                act(porter, [&] { player_.search({name}); });
            }
        }
    }

    void raise_skills() {
        for (const CreaturePtr& member : members()) {
            for (const auto& [name, level] : lessons_) {
                const core::TriggerPtr skill = find_skill(*member, name);
                const auto can_raise = [&] {
                    const auto limit = limits_.find({member->name, name});
                    return core::can_raise(*member, *skill) &&
                           core::level_of(*skill).value_or(0) < level &&
                           (limit == limits_.end() || skill->skill_points < limit->second);
                };
                while (!is_over() && skill && member->is_alive() && can_raise()) {
                    const int points = member->skill_points;
                    act(member, [&] { player_.raise_skill(name); });
                    if (member->skill_points == points) {  // nobody can do that any better
                        limits_[{member->name, name}] = skill->skill_points;
                    }
                }
            }
        }
    }

    // ------------------------------------------------------------------------------- Health

    /// Everything that the party needs before it goes on.
    void prepare() {
        if (is_over()) {
            return;
        }
        raise_skills();
        if (!is_over()) {
            search_the_dead();
        }
        inherit_keys();
        inherit_finds();
        arm();
        dress_up();
        take_valuables();
        revive();
        for (const CreaturePtr& member : members()) {
            if (find_skill(*member, "Healing Hands")) {
                act(member, [&] { heal(/*level=*/80); });
            }
        }
        share_remedies();
        treat_all([](const core::Creature& member) { return member.hp * 2 < member.hp_max; });
        if (is_over()) {
            return;
        }
        bool is_weak = false;
        int health = 0;
        int full_health = 0;
        for (const CreaturePtr& member : party()) {
            if (member->is_alive()) {
                is_weak = is_weak || member->hp * 2 < member->hp_max;
                health += member->hp;
                full_health += member->hp_max;
            }
        }
        is_weak = is_weak || (can_camp() && health * 4 < full_health * 3);
        is_weak = is_weak && !hurts(position());  // see brace_for()
        if (is_weak) {
            camp();
        }
        if (is_weak && !is_over()) {  // poison kills at night too
            revive();
            inherit_keys();
        }
    }

    /// The active member lays hands on those who have less than this percent of their health, six
    /// times a day.
    void heal(int level) {
        constexpr int most_times = 6;
        for (int i = 0; i < most_times && !is_over() && can_heal(*game().active); ++i) {
            CreaturePtr patient;
            for (const CreaturePtr& member : party()) {
                if (member->is_alive() && member->hp * 100 < member->hp_max * level &&
                    (!patient || member->hp < patient->hp)) {
                    patient = member;
                }
            }
            if (!patient) {
                return;
            }
            player_.use_skill("Healing Hands", patient);
        }
    }

    /// The name of something that heals. A thing without charges has no scripts any more.
    std::optional<std::string> find_remedy(const core::Creature& owner) {
        for (const std::string& name : remedies_) {
            if (const ItemPtr item = find_in_bag(owner.items, name);
                item && !item->triggers.empty()) {
                return name;
            }
        }
        return std::nullopt;
    }

    /// In a battle everybody drinks only what is in the own bag.
    void share_remedies() {
        const auto is_remedy = [&](const ItemPtr& item) {
            return !item->triggers.empty() &&
                   std::any_of(remedies_.begin(), remedies_.end(),
                               [&](const auto& name) { return is_called(*item, name); });
        };
        const auto count = [&](const CreaturePtr& member) {
            return std::count_if(member->items.begin(), member->items.end(), is_remedy);
        };
        for (int i = 0; i < 100 && !is_over(); ++i) {
            CreaturePtr rich;
            CreaturePtr poor;
            for (const CreaturePtr& member : party()) {
                if (!rich || count(member) > count(rich)) {
                    rich = member;
                }
                if (member->is_alive() && (!poor || count(member) < count(poor))) {
                    poor = member;
                }
            }
            const auto remedy = find_remedy(*rich);
            if (!poor || !remedy || !can_carry(*poor, *find_in_bag(rich->items, *remedy)) ||
                (rich->is_alive() && count(rich) - count(poor) < 2)) {
                return;
            }
            hand_over(rich, *remedy, poor);
        }
    }

    /// The active member drinks one of its potions if it has less than this percent of its health.
    bool drink(int level) {
        const CreaturePtr me = game().active;
        const auto potion = find_remedy(*me);
        if (me->hp * 100 >= me->hp_max * level || !potion) {
            return false;
        }
        player_.use(*potion, me);
        return true;
    }

    /// Heat takes health away from everybody there, three times on the way through every cell
    /// unless the party hurries.
    bool hurts(Point cell) {
        const auto place = game().map->encounter_at(cell.x, cell.y);
        return place && std::any_of(place->triggers.begin(), place->triggers.end(),
                                    [](const core::TriggerPtr& trigger) {
                                        return trigger->event() == core::Event::PostStepEncounter &&
                                               tells_about(*trigger, "heat damage");
                                    });
    }
    static bool tells_about(const core::Trigger& trigger, std::string_view words) {
        return std::any_of(trigger.statements.begin(), trigger.statements.end(),
                           [&](const core::Statement& statement) {
                               return core::contains_ignoring_case(statement.text, words);
                           });
    }
    /// The rest of a hot way takes some health.
    void brace_for(const std::vector<Point>& route) {
        const auto cells =
            std::count_if(route.begin(), route.end(), [&](Point cell) { return hurts(cell); });
        const auto is_weak = [&](const core::Creature& member) {
            constexpr int usual_harm = 6;
            return member.hp < std::min(static_cast<int>(cells) * usual_harm, member.hp_max - 10);
        };
        treat_all(is_weak);
        if (!is_over() && find_member(is_weak) && !hurts(position())) {
            camp();
        }
        if (!is_over() && !find_member([](const core::Creature&) { return true; })) {
            give_up("nobody has survived the heat");  // the game notices it only after a battle
        }
    }
    void treat_all(const std::function<bool(const core::Creature&)>& is_weak) {
        while (!is_over() && find_member(is_weak) && treat(find_member(is_weak))) {
        }
    }
    /// Somebody heals this one a little. False if that did not help: not every potion heals.
    bool treat(const CreaturePtr& patient) {
        const int health = patient->hp;
        const auto has_helped = [&] { return !is_over() && patient->hp > health; };
        const CreaturePtr healer =
            find_member([&](const core::Creature& member) { return can_heal(member); });
        if (healer) {
            act(healer, [&] { player_.use_skill("Healing Hands", patient); });
            return has_helped();
        }
        for (const CreaturePtr& member : members()) {
            const auto remedy = find_remedy(*member);
            if (member->is_alive() && remedy) {
                act(member, [&] { player_.use(*remedy, patient); });
                return has_helped();
            }
        }
        return false;
    }
    bool can_heal(const core::Creature& healer) {
        constexpr int times_a_day = 6;
        const core::TriggerPtr skill = find_skill(healer, "Healing Hands");
        return healer.can_act() && skill &&
               (skill->var_a != game().tome.cycle || skill->var_b < times_a_day);
    }

    /// Those who are not too dead can be brought back.
    void revive() {
        for (const CreaturePtr& healer : members()) {
            const core::TriggerPtr skill = find_skill(*healer, "Revive");
            const int level = skill ? skill->skill_points / skill->turns : 0;
            for (const CreaturePtr& member : members()) {
                const bool can_help = skill && healer->can_act() &&
                                      (skill->var_a != game().tome.cycle || skill->var_b < level);
                if (can_help && !member->is_alive() && member->hp >= -5 * level) {
                    act(healer, [&] { player_.use_skill("Revive", member); });
                }
            }
        }
    }

    bool is_exit(Point cell) { return tests::is_exit(*game().map, cell); }
    /// Nothing happens there on a step. In a small house friendly people are always near.
    bool is_safe(Point cell, bool with_friends) {
        if (is_exit(cell)) {
            return false;
        }
        const auto place = game().map->encounter_at(cell.x, cell.y);
        if (!place) {
            return true;
        }
        const auto fires = [&](core::Event event) {
            return std::any_of(
                place->triggers.begin(), place->triggers.end(),
                [&](const core::TriggerPtr& trigger) { return trigger->event() == event; });
        };
        const bool is_here = place == game().encounter;  // nobody greets the party again
        const bool has_people =
            fires(core::Event::PostEnterEncounter) ||
            std::any_of(place->creatures.begin(), place->creatures.end(),
                        [](const CreaturePtr& creature) { return creature->is_alive(); });
        return !fires(core::Event::PostStepEncounter) &&
               (is_here || !has_people || (with_friends && !has_enemies(*game().map, cell)));
    }

    /// The nearest two cells where the party can walk to and fro. Empty if there are none.
    std::vector<Point> find_safe_place(bool with_friends = false) {
        std::vector<Point> cells{position()};
        for (std::size_t i = 0; i < cells.size(); ++i) {
            const Point here = cells[i];
            for (int side = 0; side < 4; ++side) {
                if (game().map->blocks_way(here.x, here.y, side)) {
                    continue;
                }
                const Point next = core::Map::neighbour(here.x, here.y, side);
                if (is_safe(here, with_friends) && is_safe(next, with_friends)) {
                    return {here, next};
                }
                if (std::find(cells.begin(), cells.end(), next) == cells.end()) {
                    cells.push_back(next);
                }
            }
        }
        return with_friends ? std::vector<Point>{} : find_safe_place(/*with_friends=*/true);
    }

    void pass_time(const std::function<bool()>& is_enough, bool may_sleep = true) {
        std::shared_ptr<core::Map> map;
        std::vector<Point> place;
        for (int i = 0; i < 2000 && !is_over() && !is_enough(); ++i) {
            if (may_sleep && rules().party_can_camp && can_camp()) {
                act([&] { player_.camp(); });
                continue;
            }
            // The story may have moved the party.
            if (game().map != map ||
                std::find(place.begin(), place.end(), position()) == place.end()) {
                map = game().map;
                place = find_safe_place();
                if (place.empty()) {
                    give_up("there is no safe place");
                    return;
                }
            }
            act([&] { player_.walk(position() == place[0] ? place[1] : place[0]); });
        }
    }

    /// Before a hard part. The next attempts begin after the rest too, unless somebody has died.
    bool rest() {
        const auto team = living();
        prepare();
        const auto is_fine = [](const CreaturePtr& member) {
            return !member->is_alive() || member->hp * 10 > member->hp_max * 9;
        };
        if (!is_over() && !std::all_of(party().begin(), party().end(), is_fine)) {
            camp();
        }
        const bool has_helped = !is_over() && count_lost(team) == 0;
        if (has_helped) {
            player_.save();
        } else {
            player_.load();
            failed_ = false;
        }
        return has_helped;
    }
    /// Tomes let a party camp only when it is tired.
    CreaturePtr find_guide() {
        return find_member(
            [](const core::Creature& member) { return find_skill(member, "Camp") != nullptr; });
    }
    /// By the rules of 2.6.4 it is the place that lets the party camp.
    bool lets_camp(Point cell) {
        const core::Map& map = *game().map;
        const auto place = map.encounter_at(cell.x, cell.y);
        return core::has_bit(map.generate, core::Map::CanRest) ||
               (place && place->is(core::Encounter::CanRest));
    }
    bool can_camp() {
        return rules().party_can_camp ? lets_camp(position()) && game().rest.turns_awake <= 0
                                      : find_guide() != nullptr;
    }
    void camp() {
        if (rules().party_can_camp) {
            camp_or_wait();
            return;
        }
        const auto map = game().map;
        const Point place = position();
        pass_time([&] { return can_camp(); });
        if (is_over()) {
            return;
        }
        const CreaturePtr guide = find_guide();
        if (!guide) {
            give_up("nobody can camp");
            return;
        }
        act(guide, [&] {
            player_.use_skill("Camp", nullptr);
            note("camp");
        });
        const auto is_away = [&] { return game().map == map && position() != place; };
        for (int i = 0; i < 10 && !is_over() && is_away() && !is_exit(place); ++i) {
            act([&] { player_.walk(place); });
        }
    }

    /// Where nobody can sleep, the healers need another day.
    void camp_or_wait() {
        if (is_looking_for_camp_) {
            return;
        }
        is_looking_for_camp_ = true;
        const auto is_camp = [&](Point cell) { return lets_camp(cell) && !is_exit(cell); };
        if (lets_camp(position())) {
            pass_time([&] { return can_camp(); });
            act([&] {
                player_.camp();
                note("camp");
            });
        } else if (has_cell(*game().map, is_camp)) {
            travel("a camp", is_camp);
            is_looking_for_camp_ = false;
            if (!is_over() && lets_camp(position())) {
                camp_or_wait();
            }
            return;
        } else if (find_member([](const core::Creature& member) {
                       return find_skill(member, "Healing Hands") != nullptr;
                   })) {
            for (int i = 0; i < 10 && !is_over() && find_member(is_hurt); ++i) {
                pass_time([&] {
                    return find_member([&](const core::Creature& one) { return can_heal(one); }) !=
                           nullptr;
                });
                treat_all(is_hurt);
            }
        }
        is_looking_for_camp_ = false;
    }
    static bool is_hurt(const core::Creature& member) { return member.hp * 4 < member.hp_max * 3; }

    // ------------------------------------------------------------------------------- Things

    /// Its owner becomes active. The dead cannot use what they have, so somebody else takes it.
    bool hold(const std::string& thing) {
        if (is_over()) {
            return false;
        }
        CAPTURE(thing);
        const CreaturePtr owner = owner_of(thing);
        if (!owner && rules().dead_become_bodies) {
            give_up("somebody has died with this thing");
            return false;
        }
        REQUIRE(owner);
        CreaturePtr user = owner;
        if (!owner->is_alive()) {
            user = *std::max_element(
                party().begin(), party().end(),
                [](const CreaturePtr& a, const CreaturePtr& b) { return a->hp < b->hp; });
            hand_over(owner, thing, user);
        }
        if (is_over()) {
            return false;
        }
        player_.choose(user);
        REQUIRE(find_thing(user->items, thing));
        return true;
    }

    void note(const std::string& event) {
        if (is_over()) {
            story_ += event + "\n";
            return;
        }
        story_ += event + " at " + std::to_string(position().x) + "," +
                  std::to_string(position().y) + " on turn " + std::to_string(game().tome.turn) +
                  " of day " + std::to_string(game().tome.cycle) + ":";
        for (const CreaturePtr& member : party()) {
            story_ += " " + std::to_string(member->hp) + "/" + std::to_string(member->hp_max) +
                      " " + member->item_in_hand()->name;
        }
        story_ += "\n";
    }

    Player& player_;
    bool failed_ = false;
    bool is_looking_for_camp_ = false;
    std::string prey_;  // see hunt()
    std::string trap_;
    std::vector<std::string> weapons_;                           // see take_weapon()
    std::vector<Lesson> lessons_;                                // see learn()
    std::map<std::pair<std::string, std::string>, int> limits_;  // of a member and its skill
    std::vector<std::string> finds_;                             // see find()
    std::vector<std::string> valuables_;
    std::vector<std::string> remedies_{"Healing Potion", "Amberheal Potion"};
    std::vector<std::string> clothes_;
    std::map<std::string, std::vector<std::string>> only_weapons_;  // against some enemies
    std::map<std::string, std::string> saved_weapons_;              // see save_for()
    std::map<std::string, std::string> strikes_;                    // see strike_with()
    std::string poison_;                                            // see poison_with()
    std::string crowd_skill_;                                       // see strike_crowds_with()
    int crowd_ = 0;
    std::string story_;
};

}  // namespace ors::tests
