#include "core/game/experience.h"

#include <algorithm>

#include "core/game/dialog.h"
#include "core/vb.h"

namespace ors::core {
namespace {

/// Points of a level come in two halves, and each of them is rounded. Dt_Main.frm:6062
int in_halves(int points) { return 2 * vb::round(points * 0.5); }

}  // namespace

// The original computes c * Int(c / 2 + 0.5) + (c / 2) * (1 - c Mod 2), the sum of 1 to c.
int experience_for_next_level(int level) { return level * (level + 1) / 2 * 1000; }

Task<> award_party(Game& game, int points, bool for_battle) {
    const auto alive =
        std::count_if(game.tome.creatures.begin(), game.tome.creatures.end(),
                      [](const CreaturePtr& creature) { return creature->is_alive(); });
    if (alive == 0) {
        co_return;
    }
    const int share = points / static_cast<int>(alive);
    co_await tell(game, Message::phrase("experience.party", {{"points", share}}));
    for (const CreaturePtr& creature : game.tome.creatures.snapshot()) {
        co_await award_creature(game, creature, share, for_battle);
    }
}

Task<> award_creature(Game& game, CreaturePtr creature, int points, bool for_battle) {
    if (!creature->is_alive()) {
        co_return;
    }
    const Ruleset& rules = game.rules;
    if (for_battle && rules.deeds_are_counted) {
        int& record = creature->record().record_xp;
        record = std::max(record, points);
    }
    creature->experience += points;
    int level = creature->level;
    while (creature->experience >= experience_for_next_level(level)) {
        ++level;
    }
    const int gained = level - creature->level;
    if (gained == 0) {
        co_return;
    }
    const int skill_points = gained * rules.skill_points_per_level;
    const int health = gained * in_halves(rules.hp_per_level);
    creature->set_level(level);
    creature->skill_points += skill_points;
    // The original raises health first, and health cannot be above the old maximum: a wounded hero
    // is healed by ten points, a healthy one gets only the new maximum.
    creature->set_hp(creature->hp + health);
    creature->hp_max += health;
    if (rules.level_gives_eternium) {
        // By mistake it is the health that the maximum of magic grows by. Dt_Main.frm:6090
        constexpr int most = 255;
        creature->extra_eternium = std::min(creature->extra_eternium + creature->hp_max, most);
        creature->set_eternium(creature->eternium + gained * in_halves(rules.magic_per_level),
                               rules);
    }
    co_await game.host.play_sound("NewLevel", false);
    co_await tell(game, Message::phrase("experience.level", {{"name", creature->name},
                                                             {"level", level},
                                                             {"points", skill_points}}));
}

}  // namespace ors::core
