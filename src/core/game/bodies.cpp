#include "core/game/bodies.h"

#include <algorithm>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "core/files.h"
#include "core/game/clock.h"
#include "core/game/items.h"
#include "core/game/place.h"
#include "core/game/turn.h"
#include "core/text.h"
#include "core/vb.h"

namespace ors::core {
namespace {

// Scripts look for these names.
constexpr std::string_view trigger_with_creature = "Dead body";
constexpr std::string_view trigger_of_raised = "Limited duration";

/// The same creature without what lasts for one turn. A copy as the original made it had no
/// portrait, and all bonuses of the last turn stayed for ever.
Creature laid_to_rest(const Creature& dead) {
    Creature creature = dead;
    begin_turn(creature);
    creature.initiative = 0;
    creature.runes.fill(0);
    creature.rune_top = 0;
    creature.rune_limit = 0;
    for (const ItemPtr& item : creature.items) {
        item->set_ready(false);
    }
    return creature;
}

/// For scripts, the player reads describe_body().
std::string comments_on(const Creature& dead) {
    const Creature::Infos& infos = dead.infos;
    if (!infos.killed_by.empty()) {
        return "This is the dead body of " + dead.name + ", killed by " + infos.killed_by +
               " on the fateful " + infos.died_on + ".";
    }
    return "This is the corpse of " + dead.name +
           (infos.died_on.empty()
                ? "."
                : ", who was declared dead on the fateful " + infos.died_on + ".");
}

/// Where a body falls. While the party comes into another place, game.encounter is still the old
/// one, and nobody would find things there.
Encounter& ground_here(Game& game) {
    ensure_encounter(game);
    const auto here = game.map->encounter_at(game.tome.map_x, game.tome.map_y);
    return here && game.encounter->index == 0 ? *here : *game.encounter;
}

/// Dt_Main.frm:10149
void leave_body(Game& game, const Creature& dead) {
    Encounter& ground = ground_here(game);
    Item& body = *ground.items.add();
    body.name = "Dead body of " + dead.name;
    body.comments = comments_on(dead);
    body.set(Item::UseDescription, true);
    body.set(Item::SoftCapacity, true);

    const auto size = dead.body_size();
    int bulk = 0;
    for (const ItemPtr& item : dead.items) {
        Item& copy = *body.items.add();
        copy.copy_from(*item);
        copy.set_ready(false);
        bulk += item->bulk();
    }
    body.capacity = bulk + 1;
    body.own_bulk = bulk;
    body.set_size(size);
    // Whatever lies in the body weighs twice as much, as in the original.
    body.own_weight =
        vb::round(dead.weight() + (18 + 7 * game.random.next()) * static_cast<int>(size));
    const std::string picture = dead.corpse();
    const bool has_picture =
        !find_asset(game.files, Asset::Item, game.tome_folder, picture).empty();
    body.picture = has_picture ? picture : "Dead body.bmp";

    Trigger& trigger = *body.triggers.add();
    trigger.name = trigger_with_creature;
    trigger.comments = "Store " + dead.name + "'s info";
    Creature& kept = *trigger.creatures.add();
    const int index = kept.index;
    kept = laid_to_rest(dead);
    kept.index = index;
    place_item(game, ground, body);
}

}  // namespace

void remember_death(const Game& game, Creature& dead) {
    // For the original whoever had the turn was the killer, even if it was a trap.
    const bool is_killed = game.in_combat() && game.active.get() != &dead;
    Creature::Infos& record = dead.record();
    record.killed_by = is_killed ? with_article(game.active->name) : std::string();
    record.died_on = date_text(game.tome);
    ++record.deaths;
}

bool part_with_the_dead(Game& game) {
    bool somebody_has_left = false;
    for (const CreaturePtr& member : game.tome.creatures.snapshot()) {
        const auto& triggers = member->triggers;
        const bool is_raised = std::any_of(
            triggers.begin(), triggers.end(),
            [](const TriggerPtr& trigger) { return trigger->name == trigger_of_raised; });
        if (!member->is_alive() && !is_raised) {
            leave_body(game, *member);
            game.tome.creatures.remove(member);
            somebody_has_left = true;
        }
    }
    return somebody_has_left;
}

void clear_the_dead(Game& game) {
    const auto here = game.encounter;
    for (const CreaturePtr& creature : here->creatures.snapshot()) {
        if (!creature->is_alive()) {
            leave_body(game, *creature);
            here->creatures.remove(creature);
        }
    }
}

CreaturePtr find_dead_in(const Item& item) {
    for (const TriggerPtr& trigger : item.triggers) {
        if (trigger->name == trigger_with_creature && !trigger->creatures.empty()) {
            return trigger->creatures[0];
        }
    }
    return nullptr;
}

Message describe_body(const Creature& dead) {
    const std::optional<Date> date = read_date(dead.infos.died_on);
    if (!date) {
        return Message::phrase("body.unknown", {{"name", dead.name}});
    }
    std::vector<Message::Value> values{
        {"name", dead.name}, {"day", date->day}, {"moon", date->moon}, {"year", date->year}};
    if (dead.infos.killed_by.empty()) {
        return Message::phrase("body.dated", std::move(values));
    }
    values.push_back({"killer", std::string(without_article(dead.infos.killed_by))});
    return Message::phrase("body.killed", std::move(values));
}

}  // namespace ors::core
