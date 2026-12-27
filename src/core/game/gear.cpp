#include "core/game/gear.h"

#include <cstdlib>

namespace ors::core {

bool is_experienced_enough(const Creature& creature, const Item& item, const Ruleset& rules) {
    return !rules.things_have_limits || creature.level >= item.min_level();
}

std::optional<Message> why_not_wear(const Creature& creature, const Item& item,
                                    const Ruleset& rules) {
    const bool is_monster = creature.is(Creature::DmControlled) && !creature.is(Creature::Friendly);
    if (!rules.things_have_limits || is_monster) {
        return std::nullopt;
    }
    const char* reason = nullptr;
    if (!is_experienced_enough(creature, item, rules)) {
        reason = "equip.no_experience";
    } else if (!item.fits_everybody() && item.size() != creature.body_size()) {
        // Whoever has no size is a medium creature everywhere, only here the original took it for
        // a tiny one, and it could not wear anything.
        reason = item.size() < creature.body_size() ? "equip.too_small" : "equip.too_big";
    }
    if (reason == nullptr) {
        return std::nullopt;
    }
    return Message::phrase(reason, {{"name", creature.name}, {"item", item.title()}});
}

bool knows_bonus(const Creature& creature, const Item& item, int bonus) {
    return item.is_examined() || creature.level >= item.min_level() + std::abs(bonus);
}

const char* size_phrase(BodySize size) {
    switch (size) {
        case BodySize::Tiny: return "size.tiny";
        case BodySize::Small: return "size.small";
        case BodySize::Medium: break;
        case BodySize::Large: return "size.large";
        case BodySize::Huge: return "size.huge";
    }
    return "size.medium";
}

GearBonuses hidden_bonuses(const Creature& creature, const Ruleset& rules) {
    GearBonuses hidden;
    if (!rules.things_have_limits) {
        return hidden;
    }
    const auto unknown = [&](const Item& item, int bonus) {
        return knows_bonus(creature, item, bonus) ? 0 : bonus;
    };
    // Of all bonuses for attack and damage the dice count those of the weapon only.
    const ItemPtr weapon = creature.item_in_hand();
    hidden.attack = unknown(*weapon, weapon->attack_bonus);
    hidden.damage = unknown(*weapon, weapon->damage_bonus);
    for (const ItemPtr& item : creature.items) {
        hidden.defense += item->is_ready() ? unknown(*item, item->defense) : 0;
    }
    return hidden;
}

int known_attack(const Creature& creature, const Ruleset& rules) {
    return creature.attack_bonus() + creature.item_in_hand()->attack_bonus -
           hidden_bonuses(creature, rules).attack;
}

int known_defense(const Creature& creature, const Ruleset& rules) {
    return creature.defense() - hidden_bonuses(creature, rules).defense;
}

}  // namespace ors::core
