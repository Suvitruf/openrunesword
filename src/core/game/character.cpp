#include "core/game/character.h"

#include <algorithm>
#include <array>
#include <cstddef>
#include <iterator>
#include <optional>
#include <string_view>
#include <utility>

#include "core/game/experience.h"
#include "core/game/items.h"
#include "core/game/name_sets.h"
#include "core/game/silent_host.h"
#include "core/game/skills.h"
#include "core/log.h"
#include "core/script/interpreter.h"
#include "core/text.h"

namespace ors::core {
namespace {

template <std::size_t size>
std::string pick(vb::Random& random, const std::array<std::string_view, size>& words) {
    return std::string(random.one_of(words));
}

std::string make_syllables(vb::Random& random) {
    // The last one is never taken.
    constexpr std::array<std::string_view, 21> consonants{"ch", "th", "cr", "l", "br", "d",  "f",
                                                          "g",  "j",  "k",  "m", "n",  "p",  "r",
                                                          "s",  "t",  "v",  "w", "z",  "tr", "st"};
    constexpr std::array<std::string_view, 6> vowels{"a", "e", "i", "o", "u", "y"};
    std::string name;
    for (int word = 0; word < 2; ++word) {
        const std::string first = pick(random, consonants);
        name += word == 0 ? "" : " ";
        name += static_cast<char>(first.front() - 'a' + 'A');
        name += pick(random, vowels);
        name += pick(random, consonants);
        if (random.below(100) > 80) {
            name += pick(random, vowels);
            name += pick(random, consonants);
        }
    }
    return name;
}

/// Who can go on an adventure at once. This is an addition of the port, the original has nothing
/// like that.
struct ReadyCharacter {
    std::string_view kingdom;  // the name of the template
    std::size_t picture;
    std::array<std::string_view, 5> skills;  // for 60 points
    /// What to raise with the points of the next levels, again and again.
    std::array<std::string_view, 5> raised;
};

/// The first three make a good small party: a fighter, a healer and a thief. One of the quests of
/// The Land Beyond is only for a party with a thief.
constexpr std::array<ReadyCharacter, 9> ready_characters{{
    {"Talanta",
     7,
     {"Sword", "Battle Armor", "Body Building", "Critical Strike", "Perfect Hit"},
     {"Body Building", "Critical Strike", "Perfect Hit", "Sword", "Battle Armor"}},
    {"Andoria",
     0,
     {"Revelspell", "Healing Hands", "Revive", "Wizardry", "Arcane Lore"},
     {"Healing Hands", "Wizardry", "Revive", "Arcane Lore"}},
    {"Xal",
     0,
     {"Dagger", "Backstab", "Pick Locks", "Remove Traps"},
     {"Remove Traps", "Pick Locks", "Pick Locks", "Dagger"}},
    {"Northlander",
     0,
     {"Bow", "Healing Hands", "Remove Traps", "Perfect Hit"},
     {"Healing Hands", "Bow", "Perfect Hit", "Remove Traps"}},
    {"Islander",
     0,
     {"Axe", "Wrathspell", "Pick Locks", "Critical Strike"},
     {"Wrathspell", "Axe", "Pick Locks", "Critical Strike"}},
    {"Jafra",
     0,
     {"Sword", "Health", "Leadership", "Battle Armor"},
     {"Health", "Sword", "Battle Armor", "Leadership"}},
    {"Argos", 0, {"Lustspell", "Greedspell", "Healing Hands"}, {"Healing Hands", "Lustspell"}},
    {"Kyparissia",
     2,
     {"Lunaspell", "Pridespell", "Wizardry", "Evasion", "Fine Arts"},
     {"Wizardry", "Evasion", "Fine Arts", "Lunaspell"}},
    {"Gaul",
     0,
     {"Bow", "Revive", "Pick Locks", "Evasion", "Taunt"},
     {"Pick Locks", "Evasion", "Taunt", "Bow"}},
}};

/// The same for any world. Names of skills live as long as the kingdom.
struct Plan {
    const Kingdom* kingdom = nullptr;
    Kingdom::Picture picture{};
    std::vector<std::string_view> skills{};
    std::vector<std::string_view> raised{};
};

/// Nobody has thought about the parties of other worlds than Eternia, so everybody learns what
/// they can pay for, in random order.
Plan make_plan(const Kingdom& kingdom, vb::Random& random) {
    Plan plan{.kingdom = &kingdom};
    if (!kingdom.pictures.empty()) {
        plan.picture = random.one_of(kingdom.pictures);
    }
    std::vector<TriggerPtr> skills = skills_of(kingdom);
    random.shuffle(skills);
    int points = kingdom.character->skill_points;
    for (const TriggerPtr& skill : skills) {
        if (skill->turns <= points) {
            points -= skill->turns;
            plan.skills.push_back(skill->name);
        }
    }
    plan.raised = plan.skills;
    return plan;
}

std::vector<Plan> make_plans(const World& world, vb::Random& random) {
    std::vector<Plan> plans;
    for (const ReadyCharacter& ready : ready_characters) {
        const auto found = std::find_if(
            world.kingdoms.begin(), world.kingdoms.end(),
            [&](const Kingdom& kingdom) { return kingdom.character->name == ready.kingdom; });
        if (found != world.kingdoms.end()) {
            Plan plan{.kingdom = &*found};
            if (!found->pictures.empty()) {
                plan.picture = found->pictures[std::min(ready.picture, found->pictures.size() - 1)];
            }
            const auto is_named = [](std::string_view name) { return !name.empty(); };
            std::copy_if(ready.skills.begin(), ready.skills.end(), std::back_inserter(plan.skills),
                         is_named);
            std::copy_if(ready.raised.begin(), ready.raised.end(), std::back_inserter(plan.raised),
                         is_named);
            plans.push_back(std::move(plan));
        }
    }
    if (plans.empty() && !world.kingdoms.empty()) {
        for (std::size_t i = 0; i < ready_characters.size(); ++i) {
            plans.push_back(make_plan(world.kingdoms[i % world.kingdoms.size()], random));
        }
    }
    return plans;
}

/// The first letter of every word becomes a capital. 2004:Bd.bas:1697
std::string capitalize(std::string_view name) {
    std::string result;
    bool begins = true;
    while (!name.empty()) {
        const std::string_view letter = first_characters(name, 1);
        result += begins ? to_upper(letter) : std::string(letter);
        begins = letter == " ";
        name.remove_prefix(letter.size());
    }
    return result;
}

std::string free_name(vb::Random& random, const World& world, int name_set, const Tome& tome,
                      const std::vector<std::string>& taken) {
    std::string name;
    const auto is_same = [&](const std::string& other) { return equal_ignoring_case(name, other); };
    do {
        name = make_name(random, world, name_set);
    } while (std::any_of(taken.begin(), taken.end(), is_same) ||
             std::any_of(tome.creatures.begin(), tome.creatures.end(),
                         [&](const CreaturePtr& creature) { return is_same(creature->name); }));
    return name;
}

/// The character comes to the level at once, but learns by the usual rules.
Task<> go_up(Game& game, const World& world, CreaturePtr creature,
             std::vector<std::string_view> skills, int level) {
    const int gained = level - creature->level;
    if (gained <= 0) {
        co_return;
    }
    creature->experience = experience_for_next_level(level - 1);
    creature->set_level(level);
    creature->skill_points += gained * world.rules.skill_points_per_level;
    creature->hp_max += gained * world.rules.hp_per_level;

    begin_raising(*creature);
    for (bool raised = true; raised;) {
        raised = false;
        for (const std::string_view name : skills) {
            for (const TriggerPtr& skill : creature->triggers.snapshot()) {
                if (skill->name == name && can_raise(*creature, *skill)) {
                    const int points = creature->skill_points;
                    co_await raise_skill(game, creature, skill);
                    raised = raised || creature->skill_points < points;
                }
            }
        }
    }
    co_await finish_raising(game, creature);
    creature->set_hp(creature->hp_max);
}

/// Everybody has got a dagger, those who have learned to fight have a better weapon as well.
Task<> take_weapon(Game& game, CreaturePtr creature) {
    ItemPtr best;
    for (const ItemPtr& item : creature->items) {
        const bool is_weapon = item->is_family(ItemFamily::Weapon) || item->is_shooter();
        if (is_weapon && (!best || best->name == "Dagger")) {
            best = item;
        }
    }
    if (best) {
        co_await ready_item(game, creature, best);
    }
}

bool has_picture(const Tome& tome, const Kingdom::Picture& picture) {
    return std::any_of(
        tome.creatures.begin(), tome.creatures.end(), [&](const CreaturePtr& member) {
            return equal_ignoring_case(member->picture(), picture.file) &&
                   member->face_left == picture.face_left && member->face_top == picture.face_top;
        });
}

Task<CreaturePtr> make_ready(Game& game, const World& world, Plan plan, std::string name,
                             int level) {
    NewCharacter wanted{
        .name = std::move(name), .picture = plan.picture, .male = plan.picture.male.value_or(true)};
    for (const TriggerPtr& skill : skills_of(*plan.kingdom)) {
        if (std::find(plan.skills.begin(), plan.skills.end(), skill->name) != plan.skills.end()) {
            wanted.skills.push_back(skill);
        }
    }
    const CreaturePtr creature = co_await create_character(game, *plan.kingdom, std::move(wanted));
    co_await go_up(game, world, creature, std::move(plan.raised), level);
    co_await take_weapon(game, creature);
    co_return creature;
}

/// Random.bas:901
std::string make_name(vb::Random& random, const NameSet& set) {
    const auto pick = [&](const std::vector<std::string>& words) {
        // The last one is never taken.
        const int count = std::max(static_cast<int>(words.size()) - 1, 1);
        return words[static_cast<std::size_t>(random.below(count))];
    };
    std::string name = pick(set.names);
    const bool has_title = random.below(100) >= 80 && !set.titles.empty();
    const bool has_nickname = random.below(100) >= 80 && !set.nicknames.empty();
    if (!has_title && !has_nickname) {
        return pick(set.names) + " " + name;
    }
    if (has_title) {
        name = pick(set.titles) + " " + name;
    }
    return has_nickname ? name + " " + pick(set.nicknames) : name;
}

}  // namespace

std::string make_name(vb::Random& random, const World& world, int name_set) {
    if (name_set == 0) {
        return {};
    }
    if (const auto own = world.name_sets.find(name_set);
        own != world.name_sets.end() && !own->second.names.empty()) {
        return make_name(random, own->second);
    }
    if (!world.name_sets.empty() || name_set < 0 || name_set > static_cast<int>(name_sets.size())) {
        return make_syllables(random);
    }
    const auto& names = name_sets[static_cast<std::size_t>(name_set - 1)];
    const auto one = [&] { return pick(random, names); };
    const auto two = [&] {
        const std::string first = one();
        return first + " " + one();
    };
    switch (name_set) {
        case 2:
        case 3:
        case 13: return one();
        case 8: {
            // "Duke" is in the list of the original, but it is never taken.
            const std::string title =
                pick(random, std::array<std::string_view, 3>{"Lord", "Baron", "Sir"});
            return title + " " + one();
        }
        case 10: {
            const int kind = random.below(100);
            if (kind > 85) {
                return one();
            }
            if (kind <= 50) {
                return two();
            }
            const std::string first = one();
            return first + " " +
                   pick(random,
                        std::array<std::string_view, 10>{
                            "the Dark", "the Wise", "the Elder", "the Grey", "the White",
                            "the Black", "the Sage", "the True", "the Faithful", "the Kind"});
        }
        case 12:
            if (random.below(100) < 20) {
                const std::string title = pick(
                    random,
                    std::array<std::string_view, 5>{"Bishop", "Saint", "Cleric", "Elder", "Friar"});
                return title + " " + one();
            }
            return two();
        default: return two();
    }
}

std::vector<TriggerPtr> skills_of(const Kingdom& kingdom) {
    std::vector<TriggerPtr> skills;
    std::copy_if(kingdom.character->triggers.begin(), kingdom.character->triggers.end(),
                 std::back_inserter(skills),
                 [](const TriggerPtr& trigger) { return trigger->is(Trigger::Skill); });
    std::stable_sort(skills.begin(), skills.end(), [](const TriggerPtr& a, const TriggerPtr& b) {
        return to_lower(a->name) < to_lower(b->name);
    });
    return skills;
}

Task<CreaturePtr> create_character(Game& game, const Kingdom& kingdom, NewCharacter wanted) {
    const auto creature = std::make_shared<Creature>(*kingdom.character);
    creature->set(Creature::Male, wanted.male);
    if (!wanted.picture.file.empty()) {
        creature->set_picture(wanted.picture.file);
        creature->face_left = wanted.picture.face_left;
        creature->face_top = wanted.picture.face_top;
    }

    int points = 0;
    const std::vector<TriggerPtr> triggers = creature->triggers.snapshot();
    for (std::size_t i = 0; i < triggers.size(); ++i) {
        const TriggerPtr& original = kingdom.character->triggers[i];
        if (std::find(wanted.skills.begin(), wanted.skills.end(), original) !=
            wanted.skills.end()) {
            points += original->turns;
        } else if (original->event() != Event::PostNewCharacter) {
            creature->triggers.remove(triggers[i]);
        }
    }

    const auto name_it = [&] {
        creature->skill_points -= points;
        creature->name = capitalize(wanted.name);
    };
    if (game.rules.newcomers_have_names) {
        name_it();
    }
    game.globals.creature_now = creature;
    co_await fire(game, creature, Event::PostNewCharacter);
    for (Cursor cursor(creature->triggers); const TriggerPtr trigger = cursor.next();) {
        game.globals.creature_now = creature;
        co_await fire(game, trigger, Event::PostNewCharacter);
    }
    if (!game.rules.newcomers_have_names) {
        name_it();
    }
    co_return creature;
}

// 2004:Dt_Main.frm:5845
int places_in_party(const Tome& tome) {
    constexpr int usual = 5;
    constexpr int most = 9;
    return std::min(tome.party_size == 0 ? usual : tome.party_size, most);
}

void add_ready_characters(Tome& tome, const World& world, const std::vector<std::string>& taken,
                          vb::Random& random) {
    const GameFiles no_files;
    SilentHost nobody;
    Game game{no_files, nobody, random.state()};
    game.rules = world.rules;
    const std::vector<Plan> plans = make_plans(world, random);
    const auto add = [&](bool twins) {
        for (const Plan& plan : plans) {
            if (static_cast<int>(tome.creatures.size()) >= places_in_party(tome) ||
                has_picture(tome, plan.picture) != twins) {
                continue;
            }
            const std::string name = free_name(random, world, plan.kingdom->name_set, tome, taken);
            Task<CreaturePtr> making =
                make_ready(game, world, plan, name, tome.party_average_level);
            making.start();
            if (making.done()) {
                tome.creatures.append(making.result());
            } else {
                log_error("{} is not ready", name);  // a script waits, though nobody is there
            }
        }
    };
    add(false);
    add(true);  // two members look the same only if there is nobody else
}

}  // namespace ors::core
