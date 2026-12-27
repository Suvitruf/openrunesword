#include "core/game/targets.h"

#include <algorithm>
#include <iterator>
#include <string>
#include <utility>
#include <vector>

#include "core/game/battlefield.h"
#include "core/game/dialog.h"

namespace ors::core {
namespace {

struct Vice {
    Trigger::Style style;
    int Creature::* value;
    const char* phrase;
};
constexpr Vice vices[]{
    {Trigger::Lunacy, &Creature::lunacy, "vice.lunacy"},
    {Trigger::Revelry, &Creature::revelry, "vice.revelry"},
    {Trigger::Wrath, &Creature::wrath, "vice.wrath"},
    {Trigger::Pride, &Creature::pride, "vice.pride"},
    {Trigger::Greed, &Creature::greed, "vice.greed"},
    {Trigger::Lust, &Creature::lust, "vice.lust"},
};

/// A creature that the computer controls takes one of those within range.
CreaturePtr choose_by_itself(Game& game, int range, TargetKind kind, bool allow_dead) {
    const auto fits = [&](const CreaturePtr& creature) {
        return combat_range(*game.active, *creature) <= range &&
               (creature->is_alive() || allow_dead);
    };
    CreaturePtr chosen;
    const auto choose = [&](const Collection<Creature>& creatures, bool any) {
        for (const CreaturePtr& creature : creatures) {
            if (fits(creature) && (!chosen || (any && game.random.below(2) < 1))) {
                chosen = creature;
            }
        }
    };
    if (kind != TargetKind::Encounter) {
        choose(game.tome.creatures, kind == TargetKind::Anybody);
    }
    if (kind != TargetKind::Party && !chosen) {
        choose(game.encounter->creatures, kind == TargetKind::Anybody);
    }
    return chosen;
}

std::vector<CreaturePtr> candidates(const Game& game, TargetKind kind, bool allow_dead) {
    std::vector<CreaturePtr> found;
    const auto add = [&](const Collection<Creature>& creatures) {
        std::copy_if(
            creatures.begin(), creatures.end(), std::back_inserter(found),
            [&](const CreaturePtr& creature) { return creature->is_alive() || allow_dead; });
    };
    if (kind != TargetKind::Party) {
        add(game.encounter->creatures);
    }
    if (kind != TargetKind::Encounter) {
        add(game.tome.creatures);
    }
    return found;
}

}  // namespace

Task<bool> resists(Game& game, CreaturePtr target) {
    constexpr int sentient = 0;
    if (!target->is_family(sentient)) {
        co_return false;
    }
    for (const Vice& vice : vices) {
        if (!has_bit(game.globals.save_style, vice.style)) {
            continue;
        }
        constexpr int d20 = 25;
        const int roll =
            target->is(Creature::DmControlled)
                ? game.random.die(20)
                : co_await roll_openly(game, target, Message::phrase(vice.phrase), d20);
        if (roll > (*target).*vice.value) {
            co_await tell(game, Message::phrase("vice.saved", {{"name", target->name}}));
            co_return true;
        }
    }
    co_return false;
}

Task<CreaturePtr> target_creature(Game& game, int range, TargetKind kind, bool allow_dead) {
    CreaturePtr target;
    if (game.active->is(Creature::DmControlled)) {
        target = choose_by_itself(game, range, kind, allow_dead);
    } else {
        target = co_await game.host.choose_creature(candidates(game, kind, allow_dead));
    }
    if (target && co_await resists(game, target)) {
        co_return nullptr;
    }
    co_return target;
}

Task<ItemPtr> target_item(Game& game) {
    const Encounter& here = *game.encounter;
    std::vector<ItemPtr> items = game.globals.creature_now->items.snapshot();
    const bool guarded =
        std::any_of(here.creatures.begin(), here.creatures.end(), [](const CreaturePtr& creature) {
            return creature->is(Creature::Guard) && creature->can_act();
        });
    if (!guarded) {
        items.insert(items.end(), here.items.begin(), here.items.end());
    }
    co_return co_await game.host.choose_item(std::move(items));
}

}  // namespace ors::core
