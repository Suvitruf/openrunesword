#include "core/game/sorcery.h"

#include <algorithm>
#include <cstddef>

#include "core/game/combat.h"
#include "core/game/dialog.h"
#include "core/script/interpreter.h"

namespace ors::core {
namespace {

constexpr int queue_size = 6;
constexpr int rune_kinds = std::tuple_size_v<decltype(Map::runes)>;

int at(const Runes& runes, int position) { return runes[static_cast<std::size_t>(position)]; }

/// Runes that have to be added to the queue: from first to last in the spell.
struct Missing {
    int first = 0;
    int last = 0;
};

/// The end of the queue may already be the beginning of the spell.
Missing find_missing(const Creature& caster, const Runes& runes) {
    int last = 0;
    for (int i = 0; i < queue_size; ++i) {
        if (at(runes, i) > 0) {
            last = i;
        }
    }
    for (int start = 0; start < caster.rune_limit && start + last < queue_size; ++start) {
        int i = 0;
        while (i <= last &&
               (at(caster.runes, start + i) == at(runes, i) || at(caster.runes, start + i) == 0)) {
            ++i;
        }
        if (i > last) {
            return {caster.rune_limit - start, last};
        }
    }
    return {0, last};
}

/// Whether the runes on top of the queue are those of the spell. The queue is read from its end,
/// the top is the number of runes that count now.
bool matches(const Creature& caster, const Runes& spell, int top) {
    std::array<int, queue_size> queue{};
    for (int i = 0; i < top; ++i) {
        queue[static_cast<std::size_t>(i)] = at(caster.runes, top - 1 - i);
    }
    std::array<int, queue_size> wanted{};
    int length = 0;
    for (int i = queue_size - 1; i >= 0; --i) {
        if (at(spell, i) > 0) {
            wanted[static_cast<std::size_t>(length++)] = at(spell, i);
        }
    }
    const auto starts_at = [&](int position) {
        return position + length <= top &&
               std::equal(wanted.begin(), wanted.begin() + length, queue.begin() + position);
    };
    return length > 0 && (starts_at(0) || starts_at(1));
}

/// Looks through the spells of an object and of everything inside its triggers.
Task<> cast_from(Game& game, CreaturePtr caster, TriggerList triggers);

Task<> try_spell(Game& game, CreaturePtr caster, TriggerList owner, TriggerPtr spell) {
    if (spell->statements.empty() || spell->statements.front().op() != Op::Runes) {
        co_return;
    }
    enum Flag : int { MayFizzle = 0x1, TargetMaySave = 0x2 };
    const Statement& description = spell->statements.front();
    Runes runes{};
    std::copy_n(description.b.begin(), runes.size(), runes.begin());
    const int flags = description.b[6];

    for (int top = queue_size; top >= caster->rune_top; top -= 2) {
        if (top < 1 || !matches(*caster, runes, top)) {
            continue;
        }
        if (top - caster->rune_top >= 2) {
            show_line(game, Message::phrase("magic.invoking", {{"spell", spell->name}}));
            continue;
        }
        show_line(game, Message::phrase("magic.casting", {{"spell", spell->name}}));
        Globals& globals = game.globals;
        const bool is_counted = game.rules.deeds_are_counted;
        if (is_counted) {
            ++caster->record().spells_cast;
        }
        if (game.random.below(100) + 1 < globals.spell_fizzle_chance && has_bit(flags, MayFizzle)) {
            if (is_counted) {
                ++caster->record().spells_failed;
            }
            const Message fizzles = Message::phrase("magic.fizzles", {{"spell", spell->name}});
            if (game.in_combat()) {
                report(game, fizzles);
            } else {
                co_await tell(game, fizzles);
            }
            continue;
        }
        globals.save_style = has_bit(flags, TargetMaySave) ? spell->style : 0;
        globals.creature_now = game.active;
        globals.item_now = game.active->item_in_hand();
        const Fighter* const fighter = game.battle ? game.battle->find(game.active) : nullptr;
        if (fighter != nullptr && fighter->spell_target) {
            globals.creature_target = fighter->spell_target;
        }
        co_await fire_trigger(game, owner, spell);
        globals.save_style = 0;
    }
}

Task<> cast_from(Game& game, CreaturePtr caster, TriggerList triggers) {
    for (Cursor cursor(*triggers); const TriggerPtr trigger = cursor.next();) {
        if (trigger->event() == Event::OnCast || trigger->event() == Event::OnCastTarget) {
            co_await try_spell(game, caster, triggers, trigger);
        }
        co_await cast_from(game, caster, triggers_of(trigger));
    }
}

}  // namespace

RuneResult can_take_runes(const Game& game, const Creature& caster, const Runes& runes) {
    const Missing missing = find_missing(caster, runes);
    if (game.in_combat() && caster.action_points() < 10) {
        return RuneResult::NoActionPoints;
    }
    // The original forgot that a spell may need two equal runes, and the turn was lost.
    decltype(Map::runes) on_map = game.map->runes;
    for (int i = missing.first; i <= missing.last; ++i) {
        const int rune = at(runes, i);
        if (rune < 1 || rune > rune_kinds || on_map[static_cast<std::size_t>(rune - 1)]-- < 1) {
            return RuneResult::NotOnMap;
        }
    }
    return RuneResult::Taken;
}

bool take_rune(Game& game, Creature& caster, int rune) {
    if (rune < 0 || rune >= rune_kinds) {
        return false;
    }
    int place = caster.rune_limit;
    while (place < queue_size && at(caster.runes, place) != 0) {
        ++place;
    }
    int& on_map = game.map->runes[static_cast<std::size_t>(rune)];
    if (on_map < 1 || place >= queue_size) {
        game.host.refuse();
        return false;
    }
    game.host.light_runes({rune});
    caster.runes[static_cast<std::size_t>(place)] = rune + 1;
    --on_map;
    return true;
}

Task<RuneResult> take_runes(Game& game, CreaturePtr caster, Runes runes) {
    const Missing missing = find_missing(*caster, runes);
    if (game.in_combat() && caster->action_points() < 10) {
        co_return RuneResult::NoActionPoints;
    }
    caster->set_action_points(0);
    RuneResult result = RuneResult::Taken;
    for (int i = missing.first; i <= missing.last && result == RuneResult::Taken; ++i) {
        if (!take_rune(game, *caster, at(runes, i) - 1)) {
            result = RuneResult::NotOnMap;
        }
    }
    co_await game.host.show_moment(Moment::RunesTaken);
    for (int i = queue_size - 1; i >= 0; --i) {
        if (at(caster->runes, i) > 0) {
            caster->rune_limit = i + 1;
            break;
        }
    }
    if (caster->rune_top == 0) {
        caster->rune_top = game.in_combat() ? 2 : std::min(caster->rune_limit, queue_size);
        co_await cast(game, caster);
    }
    co_return result;
}

Task<> cast(Game& game, CreaturePtr caster) {
    co_await cast_from(game, caster, triggers_of(caster));
    for (Cursor cursor(caster->items); const ItemPtr item = cursor.next();) {
        if (item->is_ready()) {
            co_await cast_from(game, caster, triggers_of(item));
        }
    }
    if (!game.in_combat() || (caster->rune_top >= caster->rune_limit && caster->rune_top > 2)) {
        caster->runes.fill(0);
        caster->rune_top = 0;
        caster->rune_limit = 0;
    }
}

Task<> go_on_casting(Game& game, CreaturePtr caster) {
    if (caster->rune_top > 0) {
        caster->rune_top += 2;
        co_await cast(game, caster);
    }
}

}  // namespace ors::core
