#include "creator/rules.h"

#include <algorithm>
#include <array>
#include <format>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "core/log.h"
#include "core/script/grammar.h"

namespace ors::creator {
namespace {

using core::Event;

constexpr std::array of_tome{
    Event::None,        Event::PostTurnCycle,   Event::PostEnterTome,
    Event::PreExitTome, Event::PostApplyDamage, Event::PreCombat,
    Event::PostCombat,  Event::OnListen,        Event::OnRealTime,
};

constexpr std::array of_topic{Event::None, Event::PreTopic, Event::PostTopic};

constexpr std::array of_encounter{
    Event::None,
    Event::PostTurnCycle,
    Event::PreEnterEncounter,
    Event::PostEnterEncounter,
    Event::PostStepEncounter,
    Event::OnIgnore,
    Event::OnListen,
    Event::PreSearch,
    Event::PostSearch,
    Event::PreSearchTraps,
    Event::PostSearchTraps,
    Event::PreUnlock,
    Event::PreOpen,
    Event::PreTake,
    Event::PostTake,
    Event::PreUseInEncounter,
    Event::PostUseInEncounter,
    Event::PreCast,
    Event::PreCombat,
    Event::PreCombatStep,
    Event::PostCombatStep,
    Event::PostCombat,
    Event::PreExitTome,
    Event::OnRealTime,
};

constexpr std::array of_item{
    Event::None,
    Event::PostTurnCycle,
    Event::PreTurn,
    Event::PostTurn,
    Event::PreTake,
    Event::PostTake,
    Event::PreDropItem,
    Event::PostDropItem,
    Event::PreExamine,
    Event::PostExamine,
    Event::PreSplit,
    Event::PostSplit,
    Event::PreCombine,
    Event::OnCombine,
    Event::PostCombine,
    Event::PreReady,
    Event::PostReady,
    Event::PreUnReady,
    Event::PostUnReady,
    Event::OnUseOnCreature,
    Event::PreUseOnItem,
    Event::OnUseOnItem,
    Event::PostUseOnItem,
    Event::OnUseInEncounter,
    Event::PreCast,
    Event::PreSearchTraps,
    Event::PostSearchTraps,
    Event::PrePickLock,
    Event::PreUnlock,
    Event::PreSellItem,
    Event::PostSellItem,
    Event::PreBuyItem,
    Event::PostBuyItem,
    Event::PreRollAttack,
    Event::PostRollAttack,
    Event::PreRollArmorChit,
    Event::PostRollArmorChit,
    Event::PreRollDamage,
    Event::PostRollDamage,
    Event::PreApplyDamage,
    Event::PostApplyDamage,
    Event::PreAttacked,
    Event::PostAttacked,
    Event::PostAttack,
    Event::PreCombatMove,
    Event::PostCombatMove,
    Event::PreCombatStep,
    Event::PostCombatStep,
    Event::PreDeath,
    Event::PostDeath,
};

// The last two are only in 2.6.x.
constexpr std::array of_creature{
    Event::None,
    Event::PostTurnCycle,
    Event::PreTurn,
    Event::PostTurn,
    Event::PostNewCharacter,
    Event::OnSkillUse,
    Event::OnSkillTarget,
    Event::PreCast,
    Event::OnCast,
    Event::OnCastTarget,
    Event::OnStatus,
    Event::PreUseOnCreature,
    Event::PostUseOnCreature,
    Event::PreExamine,
    Event::PostExamine,
    Event::PreReady,
    Event::PostReady,
    Event::PreUnReady,
    Event::PostUnReady,
    Event::PreSearchTraps,
    Event::PostSearchTraps,
    Event::PrePickLock,
    Event::PreSellItem,
    Event::PostSellItem,
    Event::PreBuyItem,
    Event::PostBuyItem,
    Event::OnAttack,
    Event::PreRollAttack,
    Event::PostRollAttack,
    Event::PreRollArmorChit,
    Event::PreRollDamage,
    Event::PostRollDamage,
    Event::PreAttacked,
    Event::PostAttacked,
    Event::PostAttack,
    Event::PreCombatStep,
    Event::PostCombatStep,
    Event::PreDeath,
    Event::PostDeath,
    Event::OnRealTime,
    Event::PreApplyDamage,
    Event::PostApplyDamage,
};

constexpr auto all_events = [] {
    std::array<Event, static_cast<std::size_t>(Event::OnRealTime) + 1> events{};
    int number = 0;
    for (Event& event : events) {
        event = static_cast<Event>(number++);
    }
    return events;
}();

// ------------------------------------------------------------------------------ Food

constexpr std::string_view when_taken = "Start countdown";
constexpr std::string_view when_examined = "Best before";
constexpr std::string_view when_eaten = "Check date";  // the original has it, see set_shelf_life()

// The day is counted from the beginning of the year: a sum with years would be too large for the
// numbers of the original. ByteA tells that the work is done.
constexpr std::string_view countdown = R"(If TriggerNow.ByteA = Pos.0
Find TriggerA In TriggerNow Named "Day"
Find TriggerB In TriggerNow Named "Year"
Put Tome.TimeMoon * Pos.50 Into Local.IntegerA
Put Local.IntegerA + Tome.TimeDay Into Local.IntegerA
Put Local.IntegerA + ItemNow.DamageBonus Into TriggerA.Comments
Let TriggerB.Comments = Tome.TimeYear
Let TriggerNow.ByteA = Pos.1
EndIf)";

constexpr std::string_view check = R"(Find TriggerA In ItemNow Named "Start countdown"
If TriggerA.ByteA = Pos.1
If TriggerNow.ByteA = Pos.0
Find TriggerB In TriggerA Named "Year"
Let Local.IntegerB = TriggerB.Comments
Put Tome.TimeYear - Local.IntegerB Into Local.IntegerC
Put Local.IntegerC * Pos.10 Into Local.IntegerC
Put Local.IntegerC + Tome.TimeMoon Into Local.IntegerC
Put Local.IntegerC * Pos.50 Into Local.IntegerC
Put Local.IntegerC + Tome.TimeDay Into Local.IntegerC
Find TriggerB In TriggerA Named "Day"
Let Local.IntegerA = TriggerB.Comments
If Local.IntegerC >= Local.IntegerA
CopyText "Rotten " Into Local.TextA
Put Local.TextA + ItemNow.Name Into ItemNow.Name
Let ItemNow.IsDamageTypeHoly = Pos.1
Let TriggerNow.ByteA = Pos.1
EndIf
EndIf
EndIf)";

void write_script(core::Trigger& trigger, std::string_view text) {
    while (!text.empty()) {
        const std::string_view line = text.substr(0, text.find('\n'));
        text.remove_prefix(std::min(line.size() + 1, text.size()));
        core::script::Parsed parsed = core::script::parse({}, line);
        if (parsed.mistake) {
            core::log_error("There is a mistake in a script of the editor: {}", line);
        }
        parsed.statement.index = static_cast<int>(trigger.statements.size()) + 1;
        trigger.statements.push_back(std::move(parsed.statement));
    }
}

bool belongs_to_shelf_life(const core::Trigger& trigger) {
    return trigger.name == when_taken || trigger.name == when_eaten ||
           trigger.name.starts_with(when_examined);
}

}  // namespace

std::span<const Event> events_of(Kind owner, bool community) {
    constexpr std::size_t new_ones = 2;
    switch (owner) {
        case Kind::Tome: return of_tome;
        case Kind::Topic: return of_topic;
        case Kind::Encounter:
        case Kind::Theme: return of_encounter;
        case Kind::Item: return of_item;
        case Kind::Creature:
            return std::span(of_creature).first(of_creature.size() - (community ? 0 : new_ones));
        default: return all_events;
    }
}

bool ever_happens(Event event, bool community) {
    switch (event) {
        case Event::PreSplit:
        case Event::PostSplit:
        case Event::PreUseOnCreature:
        case Event::PreCast: return false;
        case Event::PreSearchTraps:
        case Event::PostSearchTraps: return community;
        default: return true;
    }
}

bool can_stand(const core::Map& map, core::Point cell) {
    if (!map.contains(cell.x, cell.y) || map.at(cell.x, cell.y).bottom == 0) {
        return false;
    }
    const std::array sides{0, 1, 2, 3};
    return std::ranges::any_of(sides,
                               [&](int side) { return !map.blocks_way(cell.x, cell.y, side); });
}

bool leads_somewhere(const core::Tome& tome, int area, int map, int entry) {
    const auto found = tome.areas.find(area);
    const auto place = found && found->plot ? found->plot->maps.find(map) : nullptr;
    const auto door = place ? place->entry_points.find(entry) : nullptr;
    return door && can_stand(*place, {door->map_x, door->map_y});
}

bool lets_go(const core::Creature& creature) {
    if (!creature.is(core::Creature::Aggressive) || creature.conversations.empty()) {
        return true;
    }
    return std::ranges::any_of(creature.conversations, [](const auto& conversation) {
        return std::ranges::any_of(conversation->topics, [](const auto& topic) {
            return topic->action == static_cast<int>(core::Topic::Action::EndConversation);
        });
    });
}

void set_family(core::Item& item, int family) {
    using core::ItemFamily;
    const auto is_weapon = [](int number) {
        return number >= static_cast<int>(ItemFamily::Weapon) &&
               number <= static_cast<int>(ItemFamily::Thrown);
    };
    const bool was_food = item.is_family(ItemFamily::Food);
    const bool had_type = item.has_damage_type();
    item.family = family;
    if (was_food) {
        set_shelf_life(item, 0);
    }
    if (is_weapon(family)) {
        const bool two_hands = item.wear_type() == core::Item::TwoHands;
        item.set_wear_type(two_hands ? core::Item::TwoHands : core::Item::OneHand);
        item.resistance = 0;
        if (!had_type || was_food) {
            item.damage = 0;
            item.set_damage_type(1);
        }
        return;
    }
    item.set_range_type(0);
    item.attack_bonus = 0;
    item.damage = 0;
    item.damage_bonus = 0;
    item.resistance_types = 0;
    if (item.is_family(ItemFamily::Armor)) {
        item.set_wear_type(core::Item::Body);
        return;
    }
    item.resistance = 0;
    item.defense = 0;
    item.stored_action_points = 0;
    item.set_wear_type(core::Item::OneHand);
    if (item.is_family(ItemFamily::Food)) {
        item.set_damage_type(1);  // no effect
    }
}

void set_shelf_life(core::Item& food, int days) {
    food.damage_bonus = days;
    for (const auto& trigger : food.triggers.snapshot()) {
        if (belongs_to_shelf_life(*trigger)) {
            food.triggers.remove(trigger);
        }
    }
    if (days <= 0) {
        return;
    }
    const auto taken = food.triggers.add();
    taken->name = when_taken;
    taken->type = static_cast<int>(Event::PreTake);
    write_script(*taken, countdown);
    taken->triggers.add()->name = "Day";
    taken->triggers.add()->name = "Year";

    const auto examined = food.triggers.add();
    examined->name = std::format("{} {} {}", when_examined, days, days == 1 ? "day" : "days");
    examined->type = static_cast<int>(Event::PreExamine);
    write_script(*examined, check);
}

void make_tiles(core::Map& map, int pictures) {
    map.tiles.clear();
    for (int x = 0; x <= map.last_x(); ++x) {
        for (int y = 0; y <= map.last_y(); ++y) {
            core::Cell& cell = map.at(x, y);
            cell.bottom = cell.middle = cell.top = 0;
        }
    }
    for (int number = 0; number < pictures; ++number) {
        map.tiles.add()->picture_index = number;
    }
}

}  // namespace ors::creator
