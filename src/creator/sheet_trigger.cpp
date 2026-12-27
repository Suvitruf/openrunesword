// The sheet of a trigger. Its script is a page of its own, see ScriptPage. frmTriggerProp.frm
#include <algorithm>
#include <array>
#include <format>
#include <string>

#include "core/model/names.h"
#include "creator/rules.h"
#include "creator/sheets.h"

namespace ors::creator {
namespace {

using core::Trigger;

Choices events(const Fields& fields, int now) {
    const bool community = fields.desk.document().is_community();
    const Kind owner = fields.place.size() < 2 ? Kind::Tome : owner_of(fields.place).back().kind;
    const Choices all =
        terms(fields.gui, "event", static_cast<int>(core::Event::OnRealTime) + 1, core::event_name);
    Choices choices;
    for (const core::Event event : events_of(owner, community)) {
        choices.push_back(all[static_cast<std::size_t>(event)]);
    }
    // Somebody may have moved the trigger to another owner.
    if (std::ranges::find(choices, now, &Choice::value) == choices.end() && now >= 0 &&
        now < static_cast<int>(all.size())) {
        choices.push_back(all[static_cast<std::size_t>(now)]);
    }
    return choices;
}

/// How long a trigger lives. The file has one number for it and one bit. frmTriggerProp.frm:762
enum Life : int { Forever, Once, Charges, Turns };

Life life_of(const Trigger& trigger) {
    return trigger.is(Trigger::Timed) ? Turns
           : trigger.turns == 0       ? Forever
           : trigger.turns == 1       ? Once
                                      : Charges;
}

void draw_life(const Fields& fields, Trigger& trigger) {
    int life = life_of(trigger);
    if (fields.choice("trigger.life", life, terms(fields.gui, "life", 4))) {
        trigger.set(Trigger::Timed, life == Turns);
        trigger.turns = life == Forever ? 0 : life == Once ? 1 : std::max(trigger.turns, 2);
    }
    if (life == Charges) {
        fields.number("trigger.charges", trigger.turns, {2, 255});
    } else if (life == Turns) {
        fields.number("trigger.turns", trigger.turns, {0, 255});
    }
}

/// The points in a skill are a multiple of its price: so many levels are known already. A skill
/// without a price is a weakness, nobody can change it. frmTriggerProp.frm:869
void draw_skill(const Fields& fields, Trigger& trigger) {
    int level = trigger.turns > 0 ? trigger.skill_points / trigger.turns : 0;
    if (fields.number("trigger.price", trigger.turns, byte_range) && trigger.turns > 0) {
        trigger.skill_points = std::min(level * trigger.turns, 32767);
    }
    if (trigger.turns == 0) {
        fields.number("trigger.skill_points", trigger.skill_points, natural_range);
    } else if (fields.number("trigger.skill_level", level, {0, 32767 / trigger.turns})) {
        trigger.skill_points = level * trigger.turns;
    }
}

void draw_general(const Fields& fields, Trigger& trigger) {
    fields.choice("trigger.event", trigger.type, events(fields, trigger.type));
    if (!ever_happens(trigger.event(), fields.desk.document().is_community())) {
        fields.warning("trigger.never_happens");
    }
    fields.line("field.name", trigger.name);
    fields.paragraph("trigger.comments", trigger.comments, 5);
    fields.flag("trigger.is_skill", trigger, Trigger::Skill);
    if (trigger.is(Trigger::Skill)) {
        draw_skill(fields, trigger);
    } else {
        draw_life(fields, trigger);
        fields.flag("trigger.is_trap", trigger, Trigger::Trap);
        fields.number("trigger.skill_points", trigger.skill_points, natural_range);
    }
    if (fields.desk.document().is_community()) {
        fields.flag("trigger.dead_too", trigger, Trigger::DeadToo);
    }
    fields.gui.title("trigger.style");
    constexpr std::array styles{Trigger::Curse, Trigger::Poison, Trigger::Evil,    Trigger::Fear,
                                Trigger::Magic, Trigger::Lunacy, Trigger::Revelry, Trigger::Wrath,
                                Trigger::Pride, Trigger::Greed,  Trigger::Lust,    Trigger::Fish};
    const Columns columns("styles", 3);
    int number = 0;
    for (const Trigger::Style style : styles) {
        fields.flag(std::format("trigger_style.{}", number++), trigger, style);
        columns.next();
    }
}

}  // namespace

void draw_sheet(const Fields& fields, Trigger& trigger, ScriptPage& script) {
    if (!ImGui::BeginTabBar("pages")) {
        return;
    }
    if (const Page page(fields.gui, "page.general"); page) {
        draw_general(fields, trigger);
    }
    const ImGuiTabItemFlags first =
        script.comes_first(trigger) ? ImGuiTabItemFlags_SetSelected : ImGuiTabItemFlags_None;
    if (const Page page(fields.gui, "page.script", trigger.statements.size(), first); page) {
        script.draw(trigger);
    }
    for (const Kind kind : {Kind::Creature, Kind::Item, Kind::Trigger}) {
        draw_parts_page(fields, kind);
    }
    ImGui::EndTabBar();
}

}  // namespace ors::creator
