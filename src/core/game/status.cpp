#include "core/game/status.h"

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <string>
#include <utility>

#include "core/game/clock.h"
#include "core/game/experience.h"
#include "core/script/interpreter.h"
#include "core/text.h"

namespace ors::core {
namespace {

/// The higher the number, the harder it is to resist. 2004:Dt_Main.frm:2117
Message self_control(int vice) {
    const char* grade = vice <= 14   ? "status.superb"
                        : vice <= 16 ? "status.great"
                        : vice == 17 ? "status.good"
                        : vice == 18 ? "status.average"
                        : vice == 19 ? "status.weak"
                                     : "status.uncontrolled";
    return Message::phrase(grade);
}

/// Curses, poison and other magic that lasts.
bool is_effect(const Trigger& trigger) {
    constexpr int harm =
        Trigger::Curse | Trigger::Poison | Trigger::Evil | Trigger::Fear | Trigger::Magic;
    return (trigger.style & harm) != 0 && trigger.event() != Event::OnCast;
}

bool is_statistic(const Trigger& trigger) { return trigger.event() == Event::OnStatus; }

/// A part of all attempts in percent, nothing if there were none. 2.6.4 clsInfos.cls:86
Message share(int part, int all) {
    return all > 0 ? Message::phrase("status.share", {{"percent", 100 * part / all}})
                   : Message::phrase("status.no_share");
}

class Page {
public:
    /// Begins a part of the page.
    void heading(const char* phrase) {
        if (!lines_.empty()) {
            lines_.push_back({StatusLine::Kind::Gap, {}, {}});
        }
        lines_.push_back({StatusLine::Kind::Heading, Message::phrase(phrase), {}});
    }
    void add(Message text, Message value = {}) {
        lines_.push_back({StatusLine::Kind::Text, std::move(text), std::move(value)});
    }
    void add(const char* phrase, std::int64_t number) {
        add(Message::phrase(phrase), Message::phrase("status.number", {{"number", number}}));
    }
    std::vector<StatusLine> take() { return std::move(lines_); }

private:
    std::vector<StatusLine> lines_;
};

/// Everything that the creature has done, if somebody has counted it. Dt_Main.frm:2520
void add_deeds(Page& page, const Creature::Infos& infos) {
    if (infos.version == 0) {
        return;
    }
    page.heading("status.deeds");
    page.add("status.battles", infos.battles);
    page.add("status.kills", infos.kills);
    page.add("status.record_xp", infos.record_xp);
    page.add("status.record_damage", infos.record_damage);
    page.add("status.hits", infos.hits);
    page.add("status.misses", infos.misses);
    page.add(Message::phrase("status.accuracy"), share(infos.hits, infos.hits + infos.misses));
    page.add("status.spells_cast", infos.spells_cast);
    page.add("status.spells_failed", infos.spells_failed);
    page.add(Message::phrase("status.aptitude"),
             share(infos.spells_cast - infos.spells_failed, infos.spells_cast));
    page.add("status.deaths", infos.deaths);
    if (!infos.killed_by.empty()) {
        page.add(Message::phrase("status.killed_by"),
                 Message::phrase("status.name",
                                 {{"name", std::string(without_article(infos.killed_by))}}));
    }
    if (const auto date = read_date(infos.died_on)) {
        page.add(Message::phrase("status.died_on"),
                 Message::phrase("status.date",
                                 {{"day", date->day}, {"moon", date->moon}, {"year", date->year}}));
    }
    page.add("status.tomes", infos.tomes);

    constexpr int day = 200;
    constexpr int moon = 50 * day;
    constexpr int year = 10 * moon;
    page.add(Message::phrase("status.age"),
             Message::phrase("status.time", {{"years", infos.age / year},
                                             {"moons", infos.age % year / moon},
                                             {"days", infos.age % moon / day}}));
}

}  // namespace

std::vector<StatusLine> status_lines(const Creature& creature) {
    Page page;
    const auto add_triggers = [&](const char* title, bool (*belongs)(const Trigger&)) {
        bool begun = false;
        for (const TriggerPtr& trigger : creature.triggers) {
            if (!belongs(*trigger)) {
                continue;
            }
            if (!std::exchange(begun, true)) {
                page.heading(title);
            }
            page.add(Message::from_tome(trigger->name),
                     is_statistic(*trigger) ? Message::from_tome(std::to_string(trigger->var_a))
                                            : Message());
        }
    };
    add_triggers("status.effects", is_effect);

    page.heading("status.vices");
    const std::array<std::pair<const char*, int>, 6> vices{{{"status.lunacy", creature.lunacy},
                                                            {"status.revelry", creature.revelry},
                                                            {"status.wrath", creature.wrath},
                                                            {"status.pride", creature.pride},
                                                            {"status.greed", creature.greed},
                                                            {"status.lust", creature.lust}}};
    for (const auto& [phrase, vice] : vices) {
        page.add(Message::phrase(phrase), self_control(vice));
    }

    add_triggers("status.statistics", is_statistic);

    page.heading("status.experience");
    page.add(Message::phrase("status.points_now", {{"points", creature.experience}}));
    page.add(Message::phrase("status.points_next",
                             {{"points", experience_for_next_level(creature.level)}}));
    page.add(Message::phrase("status.skill_points", {{"points", creature.skill_points}}));

    page.heading("status.resistances");
    constexpr std::array resistances{"status.sharp",  "status.blunt", "status.cold",
                                     "status.heat",   "status.evil",  "status.holy",
                                     "status.energy", "status.mind"};
    int type = 1;
    for (const char* phrase : resistances) {
        page.add(Message::phrase(phrase, {{"percent", creature.damage_resistance(type)}}));
        ++type;
    }
    add_deeds(page, creature.infos);
    return page.take();
}

Task<> update_status(Game& game) {
    const CreaturePtr creature = game.active;
    for (const TriggerPtr& trigger : creature->triggers.snapshot()) {
        if (is_statistic(*trigger)) {
            game.globals.creature_now = creature;
            game.globals.item_now = creature->item_in_hand();
            co_await fire_trigger(game, triggers_of(creature), trigger);
        }
    }
}

}  // namespace ors::core
