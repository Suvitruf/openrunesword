#include "core/script/interpreter.h"

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <format>
#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <tuple>
#include <type_traits>
#include <utility>
#include <vector>

#include "core/game/battle.h"
#include "core/game/battle_moves.h"
#include "core/game/combat.h"
#include "core/game/dialog.h"
#include "core/game/encounter.h"
#include "core/game/experience.h"
#include "core/game/place.h"
#include "core/game/saves.h"
#include "core/game/sorcery.h"
#include "core/game/targets.h"
#include "core/game/themes.h"
#include "core/game/trade.h"
#include "core/game/travel.h"
#include "core/log.h"
#include "core/model/names.h"
#include "core/script/frame.h"
#include "core/script/grammar.h"
#include "core/script/objects.h"
#include "core/script/value.h"
#include "core/script/variables.h"
#include "core/text.h"
#include "core/vb.h"

namespace ors::core {
namespace {

using script::Element;
using script::Frame;
using script::Order;
using script::Owner;
using script::References;
using script::Value;
using script::Variable;

/// InStr without letter case. Any text contains an empty one, an empty text contains nothing.
bool contains(std::string_view text, std::string_view part) {
    return !text.empty() && contains_ignoring_case(text, part);
}

/// Like of VB6 with its two simple patterns, letter case matters.
bool is_like(std::string_view text, std::string_view pattern) {
    if (pattern.empty()) {
        return text.empty();
    }
    if (pattern.front() == '*') {
        return is_like(text, pattern.substr(1)) ||
               (!text.empty() && is_like(text.substr(1), pattern));
    }
    return !text.empty() && (pattern.front() == '?' || pattern.front() == text.front()) &&
           is_like(text.substr(1), pattern.substr(1));
}

/// The element of a list that a script means: with the same number and the same name.
template <class T>
std::shared_ptr<T> find_same(const std::shared_ptr<Collection<T>>& list, const T& wanted) {
    const auto found = list ? list->find(wanted.index) : nullptr;
    return found && found->name == wanted.name ? found : nullptr;
}

/// The lists of an object. Those that it does not have are null.
struct Container {
    std::shared_ptr<Collection<Creature>> creatures;
    std::shared_ptr<Collection<Item>> items;
    TriggerList triggers;
    std::shared_ptr<Encounter> encounter;  // if it is one
};

class Interpreter {
public:
    Interpreter(Game& game, TriggerList list, TriggerPtr trigger);
    Task<bool> run();

private:
    // How a block of If or Select goes. 2004:Bd.bas:55
    enum class Block { Skip, Process, End };
    static constexpr int most_levels = 15;

    struct Loop {
        int statement = 0;  // where it begins, 0 when it is over
        int next = 0;       // the number of the next element, 0 for the first one, -1 for none
    };

    // The four steps of one statement
    bool prepare();
    bool run_flow(const Statement& statement);
    bool run_data(const Statement& statement);
    Task<> run_waiting(const Statement& statement);

    const Statement& statement_at(int number) const {
        return trigger_->statements[static_cast<std::size_t>(number - 1)];
    }

    Value value(const Statement& statement, int at) {
        return script::get(game_, frame_, variable(statement, at));
    }
    static Variable variable(const Statement& statement, int at) {
        return {statement.b[static_cast<std::size_t>(at)],
                statement.b[static_cast<std::size_t>(at) + 1]};
    }
    /// A whole number from a variable. Without one the script breaks off, the original stopped.
    std::optional<int> number(const Statement& statement, int at);
    std::optional<Point> cell(const Statement& statement);
    std::optional<Value> compare(const Statement& statement, const std::string* text = nullptr);
    bool is_true(const Statement& statement, const std::string* text = nullptr);
    bool holds(const Statement& statement);

    Task<> assign(Variable variable, Value value);

    /// The value of what stands in brackets in a text.
    Value value_of(std::string_view place);
    std::string fill(std::string_view text);
    Message message(std::string_view text);

    void set_block(bool process) {
        blocks_[top(block_)] = process ? Block::Process : Block::Skip;
        note(process ? "yes" : "no");
    }
    bool begin_loop();
    void end_loop();
    void go_to_next(const Statement& statement);
    template <class T>
    bool take_next(const std::shared_ptr<Collection<T>>& list, References<T>& references, int slot);
    void go_to_label(const Statement& statement);
    void set_reference(int to, int from);

    Container container(Order order, int code);
    void copy_creature(const Statement& statement);
    void place_newcomer(const Container& into, Creature& creature);
    void renew_battle(const Container& list);
    void copy_item(const Statement& statement);
    void copy_trigger(const Statement& statement);
    void copy_tile(const Statement& statement);
    void destroy(const Statement& statement);
    Task<> move_item(const Statement& statement);
    void move_creature(const Statement& statement);
    void find(const Statement& statement);
    template <class T>
    bool find_in(const std::shared_ptr<Collection<T>>& list, References<T>& references, int slot,
                 std::string_view name);
    void find_encounter(const std::string& pattern);
    void find_encounter_in_area(const Statement& statement);
    void remove_topic(const std::string& text);
    void find_tile(const Statement& statement);

    DamageRoll damage_roll(const Statement& statement, int at);
    Task<> attack(const Statement& statement);
    Task<> show_dialog(const Statement& statement);
    Task<> open_shop(const Statement& statement);
    Task<Answer> show_prepared();
    Task<> move_party(const Statement& statement);

    void fail(std::string_view reason);
    void note(std::string_view result);
    std::vector<std::string> beginning_of_trace();

    static std::size_t top(int level) { return static_cast<std::size_t>(level); }

    Game& game_;
    TriggerList list_;
    TriggerPtr trigger_;
    Frame frame_;
    int now_ = 1;  // the number of the statement, from 1
    int ticks_ = 0;

    // Level 0 is outside of all blocks. Statements without a beginning write there.
    std::array<Block, most_levels + 1> blocks_{};
    std::array<int, most_levels + 1> selected_{};  // values of Select
    int block_ = 0;
    std::array<Loop, most_levels + 1> loops_{};
    int loop_ = 0;

    Dialog prepared_;                 // a question that waits for DialogAccept
    std::vector<std::string> trace_;  // empty if nobody asked for it
};

Interpreter::Interpreter(Game& game, TriggerList list, TriggerPtr trigger)
    : game_(game), list_(std::move(list)), trigger_(std::move(trigger)) {
    const Globals& globals = game.globals;
    frame_.encounters.set(Frame::now, game.encounter);
    const auto ahead = game.map->contains(game.walk.goal.x, game.walk.goal.y)
                           ? game.map->encounter_at(game.walk.goal.x, game.walk.goal.y)
                           : nullptr;
    frame_.encounters.set(Frame::target, ahead ? ahead : game.encounter);
    frame_.creatures.set(Frame::now, globals.creature_now);
    frame_.creatures.set(Frame::target, globals.creature_target);
    frame_.items.set(Frame::now, globals.item_now);
    frame_.items.set(Frame::target, globals.item_target);
    frame_.triggers.set(Frame::now, trigger_);
    frame_.triggers.set(Frame::target, trigger_);
    frame_.tiles[Frame::now] = game.position();
    frame_.tiles[Frame::target] = game.walk.goal;
    if (trigger_->is(Trigger::Skill)) {
        game.globals.skill_level = trigger_->skill_points > 0 && trigger_->turns > 0
                                       ? trigger_->skill_points / trigger_->turns
                                       : 1;
    }
}

Task<bool> Interpreter::run() {
    constexpr int most_ticks = 5000;
    const bool traced = game_.options.trace;
    if (traced) {
        trace_ = beginning_of_trace();
    }
    while (frame_.stop == 0) {
        ++ticks_;
        if (prepare()) {
            const Statement& statement = statement_at(now_);
            if (traced) {
                trace_.push_back(
                    script::to_text({trigger_.get(), game_.area.get(), &game_.tome}, statement));
            }
            if (!run_flow(statement) && !run_data(statement)) {
                co_await run_waiting(statement);
            }
        }
        ++now_;
        if (now_ > static_cast<int>(trigger_->statements.size())) {
            frame_.stop = -1;
        }
        if (ticks_ > most_ticks) {
            fail("it never ends");
        }
    }
    if (traced && game_.options.trace) {
        game_.options.trace = co_await game_.host.show_trace(
            std::format("{} * {}", event_name(static_cast<int>(trigger_->event())), trigger_->name),
            std::move(trace_));
    }
    if (trigger_->turns > 0 && !trigger_->is(Trigger::Skill) && !trigger_->is(Trigger::Timed) &&
        --trigger_->turns < 1) {
        list_->remove(trigger_);
    }
    co_return frame_.abort != -1 && frame_.fail == 0;
}

void Interpreter::fail(std::string_view reason) {
    log_warning("Script \"{}\", statement {}: {}", trigger_->name, now_, reason);
    note(std::format("stopped, {}", reason));
    frame_.break_off();
}

/// Adds what has come out of the statement to the trace.
/// What the script works with: "CreatureNow: Wolf, CreatureTarget: Xal".
std::vector<std::string> Interpreter::beginning_of_trace() {
    const auto line = [](std::string_view kind, auto& list) {
        return std::format("{0}Now: {1}, {0}Target: {2}", kind, list[Frame::now]->name,
                           list[Frame::target]->name);
    };
    return {line("Encounter", frame_.encounters), line("Creature", frame_.creatures),
            line("Item", frame_.items)};
}

void Interpreter::note(std::string_view result) {
    if (!trace_.empty()) {
        trace_.back() += std::format(" -> {}", result);
    }
}

// ------------------------------------------------------------------------- Order of statements

/// Decides whether the current statement runs. Conditions inside skipped blocks are checked too,
/// and Else looks only at the innermost block. Next goes back to the beginning of its loop.
/// 2004:Events.bas:82
bool Interpreter::prepare() {
    const auto turn_over = [this] {
        Block& block = blocks_[top(block_)];
        if (block_ > 0 && block != Block::End) {
            block = block == Block::Process ? Block::End : Block::Process;
        }
        return block_ == 0 || block == Block::Process;
    };
    switch (statement_at(now_).op()) {
        case Op::If:
        case Op::IfText:
        case Op::Select:
            if (block_ == most_levels) {
                fail("too many conditions inside each other");
                return false;
            }
            blocks_[top(++block_)] = Block::Process;
            return true;
        case Op::Case: turn_over(); return true;
        case Op::Else:
        case Op::ElseIf:
        case Op::Or: return turn_over();
        case Op::EndIf:
        case Op::EndSelect: block_ = std::max(block_ - 1, 0); return true;
        case Op::Next:
            if (loop_ > 0) {
                if (loops_[top(loop_)].statement > 0) {
                    now_ = loops_[top(loop_)].statement;
                } else {
                    --loop_;
                }
            }
            return true;
        default:
            return (loop_ == 0 || loops_[top(loop_)].statement > 0) &&
                   std::all_of(blocks_.begin() + 1, blocks_.begin() + 1 + block_,
                               [](Block block) { return block == Block::Process; });
    }
}

/// Conditions and loops. False if the statement is something else.
bool Interpreter::run_flow(const Statement& statement) {
    switch (statement.op()) {
        case Op::None:
        case Op::Label:
        case Op::Else:
        case Op::EndIf:
        case Op::Next:
        case Op::EndSelect:
        case Op::Comment:
        case Op::Runes: return true;
        case Op::If:
        case Op::ElseIf:
        case Op::And:
        case Op::Or: set_block(holds(statement)); return true;
        case Op::IfText: {
            const std::string text = fill(statement.text);
            set_block(is_true(statement, &text));
            return true;
        }
        case Op::Select:
            selected_[top(block_)] = vb::round(value(statement, 0).number().value_or(0));
            return true;
        case Op::Case:
            set_block(value(statement, 0).number() == selected_[top(block_)]);
            return true;
        case Op::While:
            if (begin_loop() && !is_true(statement)) {
                end_loop();
            }
            return true;
        case Op::ForEach:
            if (begin_loop()) {
                go_to_next(statement);
            }
            return true;
        case Op::Branch: go_to_label(statement); return true;
        case Op::Exit:
            if (statement.b[0] == 0) {
                frame_.stop = -1;
            } else if (statement.b[0] == 1) {
                loops_[top(loop_)].statement = 0;
            } else if (statement.b[0] == 2) {
                frame_.break_off();
            }
            return true;
        default: return false;
    }
}

/// The first pass through a loop. False if there are too many of them.
bool Interpreter::begin_loop() {
    if (loops_[top(loop_)].statement == now_) {
        return true;
    }
    if (loop_ == most_levels) {
        fail("too many loops inside each other");
        return false;
    }
    loops_[top(++loop_)] = {.statement = now_, .next = 0};
    return true;
}

void Interpreter::go_to_next(const Statement& statement) {
    const Container from = container(script::order_of_search, statement.b[1]);
    const Element element = script::element_of(statement.b[0]);
    bool found = false;
    switch (element.kind) {
        case Element::Kind::Creature:
            found = take_next(from.creatures, frame_.creatures, element.slot);
            break;
        case Element::Kind::Item: found = take_next(from.items, frame_.items, element.slot); break;
        case Element::Kind::Trigger:
            found = take_next(from.triggers, frame_.triggers, element.slot);
            break;
    }
    if (!found) {
        end_loop();
    }
}

/// The body of the loop is skipped. If there is another loop inside, the script of 2004 wakes up
/// behind the Next of that one, later versions look for the right Next.
void Interpreter::end_loop() {
    loops_[top(loop_)].statement = 0;
    const int count = static_cast<int>(trigger_->statements.size());
    if (!game_.rules.loops_know_their_end || now_ >= count) {
        return;
    }
    for (int depth = 1; depth > 0 && now_ < count;) {
        switch (statement_at(++now_).op()) {
            case Op::While:
            case Op::ForEach: ++depth; break;
            case Op::Next: --depth; break;
            default: break;
        }
    }
    --now_;  // the Next itself is still to come
}

/// The loop remembers the number of the next element. If it is removed on the way, the loop ends
/// early. 2004:Events.bas:203
template <class T>
bool Interpreter::take_next(const std::shared_ptr<Collection<T>>& list, References<T>& references,
                            int slot) {
    if (!list) {
        fail("the object has no such list");
        return false;
    }
    int& next = loops_[top(loop_)].next;
    if (next == 0 && !list->empty()) {
        next = (*list)[0]->index;
    }
    const auto found = std::find_if(list->begin(), list->end(),
                                    [&](const auto& element) { return element->index == next; });
    if (found == list->end()) {
        return false;
    }
    references.set(slot, *found);
    next = found + 1 == list->end() ? -1 : (*(found + 1))->index;
    return true;
}

/// Goes to the first label with this value. A label may be a variable.
void Interpreter::go_to_label(const Statement& statement) {
    const int count = static_cast<int>(trigger_->statements.size());
    for (int i = 1; i <= count; ++i) {
        const Statement& label = statement_at(i);
        if (label.op() != Op::Label) {
            continue;
        }
        const auto equal =
            calculate(script::Operation::Equal, value(label, 0), value(statement, 0), game_.rules);
        if (equal && equal->number() == 1) {
            now_ = i - 1;
            return;
        }
    }
}

// ------------------------------------------------------------------------------------- Values

std::optional<int> Interpreter::number(const Statement& statement, int at) {
    const auto number = value(statement, at).number();
    if (!number) {
        fail(std::format("{} is not a number", script::name_of(variable(statement, at))));
        return std::nullopt;
    }
    return vb::round(*number);
}

/// Many statements have a cell in the same parameters.
std::optional<Point> Interpreter::cell(const Statement& statement) {
    const auto x = number(statement, 0);
    const auto y = x ? number(statement, 3) : std::nullopt;
    return y ? std::optional(Point{*x, *y}) : std::nullopt;
}

std::optional<Value> Interpreter::compare(const Statement& statement, const std::string* text) {
    const auto operation = static_cast<script::Operation>(statement.b[2]);
    const Value first = value(statement, 0);
    const Value second = text ? Value(*text) : value(statement, 3);
    auto result = calculate(operation, first, second, game_.rules);
    if (!result) {
        fail(std::format("\"{}\" and \"{}\" are not numbers", first.text(), second.text()));
    }
    return result;
}

bool Interpreter::is_true(const Statement& statement, const std::string* text) {
    const auto result = compare(statement, text);
    return result && result->number().value_or(0) > 0;
}

/// The condition of If. In 2.6.4 any number but zero is true there.
bool Interpreter::holds(const Statement& statement) {
    if (!game_.rules.negative_is_true) {
        return is_true(statement);
    }
    const auto result = compare(statement);
    return result && result->number().value_or(0) != 0;
}

Task<> Interpreter::assign(Variable variable, Value value) {
    note(value.text());
    const bool is_switch = variable.context >= script::EncounterContext &&
                           variable.context < script::CreatureContext &&
                           variable.number == script::is_active_variable;
    if (is_switch) {
        const bool active = vb::round(value.number().value_or(0)) != 0;
        co_await set_active(game_, frame_.encounters[variable.context - script::EncounterContext],
                            active);
    } else {
        script::put(game_, frame_, variable, value);
    }
}

Value Interpreter::value_of(std::string_view place) {
    const auto dot = place.find('.');
    const std::string_view name = dot == std::string_view::npos ? "Name" : place.substr(dot + 1);
    const auto variable = script::find_variable(place.substr(0, dot), name);
    return variable ? script::get(game_, frame_, *variable) : Value("");
}

std::string Interpreter::fill(std::string_view text) {
    return fill_in(std::string(text),
                   [this](std::string_view place) { return value_of(place).text(); });
}

/// The text goes to the player as it is in the file, together with the values, because it has to
/// be translated before they are filled in.
Message Interpreter::message(std::string_view text) {
    Message message = Message::from_tome(std::string(text));
    fill_in(message.text, [&](std::string_view place) {
        const Value value = value_of(place);
        const std::string shown = value.text();
        const auto number = value.is_text() ? std::nullopt : value.number();
        if (number && !value.is_empty() && *number == vb::floor(*number)) {
            message.values.push_back({std::string(place), static_cast<std::int64_t>(*number)});
        } else {
            message.values.push_back({std::string(place), shown});
        }
        return shown;
    });
    return message;
}

// ------------------------------------------------------------------------ Objects of the world

Container Interpreter::container(Order order, int code) {
    const script::Place place = script::place_of(order, code);
    if (place.slot < 0) {
        return {};
    }
    const auto list = [](const auto& object, auto member) {
        return std::shared_ptr<std::remove_reference_t<decltype((*object).*member)>>(
            object, &((*object).*member));
    };
    switch (place.owner) {
        case Owner::Creature: {
            const CreaturePtr& creature = frame_.creatures[place.slot];
            return {nullptr, list(creature, &Creature::items), list(creature, &Creature::triggers),
                    nullptr};
        }
        case Owner::Encounter: {
            const auto& encounter = frame_.encounters[place.slot];
            return {list(encounter, &Encounter::creatures), list(encounter, &Encounter::items),
                    list(encounter, &Encounter::triggers), encounter};
        }
        case Owner::Item: {
            const ItemPtr& item = frame_.items[place.slot];
            return {nullptr, list(item, &Item::items), list(item, &Item::triggers), nullptr};
        }
        case Owner::Trigger: {
            const TriggerPtr& trigger = frame_.triggers[place.slot];
            return {list(trigger, &Trigger::creatures), list(trigger, &Trigger::items),
                    list(trigger, &Trigger::triggers), nullptr};
        }
        case Owner::Tome: break;
    }
    const std::shared_ptr<Tome> tome(std::shared_ptr<void>(), &game_.tome);
    return {list(tome, &Tome::creatures), nullptr, list(tome, &Tome::triggers), nullptr};
}

/// Statements that change the world at once. False if the statement is something else.
bool Interpreter::run_data(const Statement& statement) {
    Tome& tome = game_.tome;
    switch (statement.op()) {
        case Op::Set: set_reference(statement.b[0], statement.b[1]); return true;
        case Op::CopyCreature: copy_creature(statement); return true;
        case Op::CopyItem: copy_item(statement); return true;
        case Op::CopyTrigger: copy_trigger(statement); return true;
        case Op::CopyTile: copy_tile(statement); return true;
        case Op::Destroy: destroy(statement); return true;
        case Op::MoveCreature: move_creature(statement); return true;
        case Op::Find: find(statement); return true;
        case Op::TargetEncounter: find_encounter(fill(statement.text)); return true;
        case Op::TargetTile: find_tile(statement); return true;
        case Op::AddFactoid: tome.factoids.add()->text = fill(statement.text); return true;
        case Op::AddJournalEntry: tome.journals.add()->text = fill(statement.text); return true;
        case Op::AddQuest: tome.journals.add()->text = "Quest|" + fill(statement.text); return true;
        case Op::DestroyFactoid: {
            const std::string text = fill(statement.text);
            for (const auto& factoid : tome.factoids.snapshot()) {
                if (contains(factoid->text, text)) {
                    tome.factoids.remove(factoid);
                }
            }
            return true;
        }
        case Op::RemoveQuest: {
            const std::string text = fill(statement.text);
            for (const auto& journal : tome.journals.snapshot()) {
                if (contains(journal->text, part_of(text, 1))) {
                    tome.journals.remove(journal);
                }
            }
            return true;
        }
        case Op::Sorcery:
            game_.globals.spell_fizzle_chance = vb::round(value(statement, 0).number().value_or(0));
            return true;
        case Op::RandomizeEncounter:
            for (const auto& encounter : game_.map->encounters.snapshot()) {
                if (contains(encounter->name, fill(statement.text))) {
                    make_encounter(game_.random, game_.rules, *game_.map, *encounter);
                }
            }
            return true;
        case Op::RandomTheme:
            for (const auto& theme : game_.map->themes.snapshot()) {
                if (contains(theme->name, fill(statement.text))) {
                    spread_theme(game_.random, game_.rules, *game_.map, *theme);
                }
            }
            return true;
        case Op::RemoveTopic: remove_topic(fill(statement.text)); return true;
        case Op::TargetEncounterInArea: find_encounter_in_area(statement); return true;
        case Op::MapAnimation:  // nothing in all versions
        case Op::MapRefresh: return true;
        default: return false;
    }
}

/// CreatureNow and CreatureTarget are also what the next triggers get. The same holds for items,
/// but there the original takes one for the other. 2004:Events.bas:285
void Interpreter::set_reference(int to, int from) {
    Globals& globals = game_.globals;
    if (to < 5) {
        const CreaturePtr creature = frame_.creatures[from];
        frame_.creatures.set(to, creature);
        if (to == Frame::now) {
            globals.creature_now = creature;
        } else if (to == Frame::target) {
            globals.creature_target = creature;
        }
    } else if (to < 10) {
        frame_.encounters.set(to - 5, frame_.encounters[from]);
    } else if (to < 15) {
        const ItemPtr item = frame_.items[from];
        frame_.items.set(to - 10, item);
        if (to - 10 == Frame::now) {
            globals.item_target = item;
        } else if (to - 10 == Frame::target) {
            globals.item_now = item;
        }
    } else if (to < 20) {
        const auto last = frame_.tiles.size() - 1;
        frame_.tiles[static_cast<std::size_t>(to - 15)] =
            frame_.tiles[std::min(static_cast<std::size_t>(from), last)];
    } else if (to < 25) {
        frame_.triggers.set(to - 20, frame_.triggers[from]);
    }
}

void Interpreter::copy_creature(const Statement& statement) {
    const Container into = container(script::order_of_creatures, statement.b[1]);
    if (!into.creatures) {
        return;
    }
    const CreaturePtr copy = into.creatures->add();
    if (const CreaturePtr pattern = trigger_->creatures.find(statement.b[0])) {
        copy->copy_from(*pattern);
    }
    place_newcomer(into, *copy);
}

/// In a battle the newcomer gets a place on the field, otherwise on the map. In 2004 a new member
/// of the party stood in the corner of the map until the next step.
void Interpreter::place_newcomer(const Container& into, Creature& creature) {
    if (!game_.in_combat() && into.encounter) {
        place_creature(game_, *into.encounter, creature);
    } else if (into.creatures.get() == &game_.tome.creatures) {
        creature.map_x = game_.tome.map_x;
        creature.map_y = game_.tome.map_y;
    }
    renew_battle(into);
}

/// Creatures have come to one of these lists or have left it.
void Interpreter::renew_battle(const Container& list) {
    if (game_.in_combat() && (list.encounter || list.creatures.get() == &game_.tome.creatures)) {
        gather_fighters(game_);
    }
}

void Interpreter::copy_item(const Statement& statement) {
    const Container into = container(script::order_of_move, statement.b[1]);
    if (!into.items) {
        return;
    }
    const ItemPtr copy = into.items->add();
    if (const ItemPtr pattern = trigger_->items.find(statement.b[0])) {
        copy->copy_from(*pattern);
        copy->set_ready(false);
    }
    if (into.encounter) {
        place_new_items(game_, *into.encounter);
    }
}

void Interpreter::copy_trigger(const Statement& statement) {
    const Container into = container(script::order_of_triggers, statement.b[1]);
    if (!into.triggers) {
        return;
    }
    const TriggerPtr copy = into.triggers->add();
    if (const TriggerPtr pattern = trigger_->triggers.find(statement.b[0])) {
        copy->copy_from(*pattern);
    }
}

void Interpreter::copy_tile(const Statement& statement) {
    const auto at = cell(statement);
    if (!at || !game_.map->contains(at->x, at->y)) {
        return;
    }
    const std::string name = fill(statement.text);
    const auto& tiles = game_.map->tiles;
    const auto tile = std::find_if(tiles.begin(), tiles.end(),
                                   [&](const auto& candidate) { return candidate->name == name; });
    if (tile == tiles.end()) {
        return;
    }
    struct Layer {
        int Cell::* tile;
        Cell::Flag flip;
    };
    constexpr std::array<Layer, 3> layers{{{&Cell::bottom, Cell::FlipBottom},
                                           {&Cell::middle, Cell::FlipMiddle},
                                           {&Cell::top, Cell::FlipTop}}};
    const int level = statement.b[2];
    if (level < 6) {
        const Layer& layer = layers[static_cast<std::size_t>(level / 2)];
        Cell& target = game_.map->at(at->x, at->y);
        target.*layer.tile = (*tile)->index;
        target.set(layer.flip, level % 2 == 1);
    }
}

/// Elements are found by their numbers, so the wrong one may go if it came from another list.
void Interpreter::destroy(const Statement& statement) {
    const Container from = container(script::order_of_search, statement.b[1]);
    const Element element = script::element_of(statement.b[0]);
    const auto remove = [&](const auto& list, auto& references) {
        if (!list) {
            fail("the object has no such list");
        } else if (const auto found = list->find(references[element.slot]->index)) {
            list->remove(found);
        }
    };
    switch (element.kind) {
        case Element::Kind::Creature:
            remove(from.creatures, frame_.creatures);
            renew_battle(from);
            break;
        case Element::Kind::Item: remove(from.items, frame_.items); break;
        case Element::Kind::Trigger: remove(from.triggers, frame_.triggers); break;
    }
}

Task<> Interpreter::move_item(const Statement& statement) {
    const Container from = container(script::order_of_move, statement.b[1]);
    const Container into = container(script::order_of_move, statement.b[3]);
    const ItemPtr item = find_same(from.items, *frame_.items[statement.b[0]]);
    if (!item || !into.items) {
        co_return;
    }
    const ItemPtr copy = into.items->add();
    copy->copy_from(*item);
    copy->set_ready(false);
    if (into.encounter) {
        place_new_items(game_, *into.encounter);
    }
    if (statement.b[2] == 0) {
        from.items->remove(item);
    }

    // The party has taken it, even if with the help of magic like the rod of The Hunt.
    const auto& party = game_.tome.creatures;
    const auto receiver = std::find_if(party.begin(), party.end(), [&](const CreaturePtr& member) {
        return &member->items == into.items.get();
    });
    if (from.encounter && receiver != party.end()) {
        Globals& globals = game_.globals;
        const auto before =
            std::tuple(globals.creature_now, globals.creature_target, globals.item_now);
        globals.creature_now = *receiver;
        globals.creature_target = *receiver;
        globals.item_now = copy;
        co_await fire(game_, copy, Event::PostTake);
        std::tie(globals.creature_now, globals.creature_target, globals.item_now) = before;
    }
}

void Interpreter::move_creature(const Statement& statement) {
    const Container from = container(script::order_of_move, statement.b[1]);
    const Container into = container(script::order_of_move, statement.b[3]);
    const CreaturePtr creature = find_same(from.creatures, *frame_.creatures[statement.b[0]]);
    if (!creature) {
        return;
    }
    const CreaturePtr copy = into.creatures ? into.creatures->add() : nullptr;
    if (copy) {
        copy->copy_from(*creature);
        copy->initiative = creature->initiative;
        copy->row = creature->row;
        copy->column = creature->column;
        if (game_.rules.dead_become_bodies) {
            copy->pictures = creature->pictures;  // whoever comes back to life has a face
        }
    }
    // Things have no creatures inside. The original failed when a lamp had to hold a dragon, here
    // the dragon is not seen any more.
    if (statement.b[2] == 0) {
        from.creatures->remove(creature);
    }
    if (copy) {
        place_newcomer(into, *copy);
    }
    renew_battle(from);
}

void Interpreter::find(const Statement& statement) {
    const Container from = container(script::order_of_search, statement.b[1]);
    const Element element = script::element_of(statement.b[0]);
    const std::string name = fill(statement.text);
    bool found = false;
    switch (element.kind) {
        case Element::Kind::Creature:
            found = find_in(from.creatures, frame_.creatures, element.slot, name);
            break;
        case Element::Kind::Item:
            found = find_in(from.items, frame_.items, element.slot, name);
            break;
        case Element::Kind::Trigger:
            found = find_in(from.triggers, frame_.triggers, element.slot, name);
            break;
    }
    frame_.found = found ? 1 : 0;
}

/// Either name may be a part of the other one.
template <class T>
bool Interpreter::find_in(const std::shared_ptr<Collection<T>>& list, References<T>& references,
                          int slot, std::string_view name) {
    if (!list) {
        fail("the object has no such list");
        return false;
    }
    const auto found = std::find_if(list->begin(), list->end(), [&](const auto& element) {
        std::string its_name = element->name;
        if constexpr (requires { element->title(); }) {
            its_name = element->title();
        }
        return contains(its_name, name) || contains(name, its_name);
    });
    if (found == list->end()) {
        return false;
    }
    references.set(slot, *found);
    return true;
}

/// On all maps of the area. If a map is not made up yet, its encounters wait in the themes, where
/// the original did not look.
void Interpreter::find_encounter(const std::string& pattern) {
    const auto look_in = [&](const Collection<Encounter>& encounters) {
        const auto found =
            std::find_if(encounters.begin(), encounters.end(),
                         [&](const auto& encounter) { return is_like(encounter->name, pattern); });
        if (found == encounters.end()) {
            return false;
        }
        frame_.encounters.set(Frame::target, *found);
        return true;
    };
    if (game_.area && game_.area->plot) {
        const auto& maps = game_.area->plot->maps;
        for (const auto& map : maps) {
            if (look_in(map->encounters)) {
                return;
            }
        }
        for (const auto& map : maps) {
            for (const auto& theme : map->themes) {
                if (has_bit(map->generate, Map::UponEntry) && look_in(theme->encounters)) {
                    return;
                }
            }
        }
    }
    frame_.fail = 1;
}

/// Only tomes of 2.6.x have it. The original took the encounter from the file of the tome and put
/// it on the map when the party came there, here all areas stay in memory. Events.bas:732
void Interpreter::find_encounter_in_area(const Statement& statement) {
    const auto area = open_area(game_, statement.b[0] + 1);
    const auto map = area ? area->plot->maps.find(statement.b[1] + 1) : nullptr;
    const auto encounter = map ? map->encounters.find(statement.b[2] + 1) : nullptr;
    if (encounter) {
        frame_.encounters.set(Frame::target, encounter);
    } else {
        frame_.fail = 1;
    }
}

/// Only tomes of 2.6.x have it. The original looks for the phrase in all conversations, but takes
/// the topic with this number away from the one that goes on. Events.bas:872
void Interpreter::remove_topic(const std::string& text) {
    const CreaturePtr creature = game_.globals.creature_target;
    const auto now = creature->conversations.find(creature->current_conversation);
    if (!now) {
        return;
    }
    for (const auto& conversation : creature->conversations) {
        for (const auto& topic : conversation->topics.snapshot()) {
            if (contains(topic->say, part_of(text, 1))) {
                if (const auto unwanted = now->topics.find(topic->index)) {
                    now->topics.remove(unwanted);
                }
            }
        }
    }
}

void Interpreter::find_tile(const Statement& statement) {
    constexpr int slot_c = 3;
    const int slot = game_.rules.finds_target_tile ? Frame::target : slot_c;
    const auto at = cell(statement);
    const bool found = at && game_.map->contains(at->x, at->y);
    frame_.tiles[static_cast<std::size_t>(slot)] = found ? *at : game_.position();
    frame_.fail = found ? 0 : 1;
}

// ------------------------------------------------------------------------ Statements that wait

Task<> Interpreter::run_waiting(const Statement& statement) {
    const auto& b = statement.b;
    Globals& globals = game_.globals;
    switch (statement.op()) {
        case Op::Put:
            if (auto result = compare(statement)) {
                const Variable into = variable(statement, 5);
                // "Put Strength + 1 Into Strength" under a curse: the original wrote down what the
                // curse had taken for a time, and the creature never got it back.
                const int bonus = script::passing_bonus(frame_, into);
                if (bonus != 0 && variable(statement, 0) == into) {
                    result = result->number().value_or(0) - bonus;
                }
                co_await assign(into, std::move(*result));
            }
            break;
        case Op::Let: co_await assign(variable(statement, 0), value(statement, 3)); break;
        case Op::CopyText: co_await assign(variable(statement, 0), fill(statement.text)); break;

        case Op::MoveItem: co_await move_item(statement); break;

        case Op::CombatApplyDamage:
            if (const auto damage = number(statement, 3)) {
                co_await apply_damage(game_, frame_.creatures[b[0]], *damage);
            }
            break;
        case Op::CombatRollAttack:
            if (const auto bonus = number(statement, 0)) {
                if (!co_await roll_attack(game_, b[5], *bonus)) {
                    frame_.fail = 1;
                }
            }
            break;
        case Op::CombatRollDamage: {
            DamageRoll roll = damage_roll(statement, 0);
            roll.style = b[5];
            roll.check_armor = b[2] > 0;
            // The original keeps the damage where others keep a failure, so any wound is one.
            frame_.fail = co_await roll_damage(game_, std::move(roll));
            break;
        }

        case Op::TargetCreature: {
            constexpr int far_away = 11;
            const auto range = value(statement, 3).number();
            const CreaturePtr target =
                co_await target_creature(game_, range ? vb::round(*range) : far_away,
                                         static_cast<TargetKind>(b[1]), b[2] > 0);
            if (!target) {
                frame_.break_off();
                break;
            }
            frame_.creatures.set(b[0] + 1, target);
            if (b[0] + 1 == Frame::target) {
                globals.creature_target = target;
            }
            break;
        }
        case Op::TargetItem:
            if (const ItemPtr item = co_await target_item(game_)) {
                frame_.items.set(b[0] + 1, item);
            } else {
                frame_.break_off();
            }
            break;

        case Op::PlaySound: co_await game_.host.play_sound(statement.text, b[0] > 0); break;
        case Op::PlayMusic: game_.host.play_music(statement.text); break;
        case Op::PlayVideo: co_await game_.host.play_video(statement.text); break;
        case Op::CutScene: {
            Scene scene;
            scene.style = static_cast<Scene::Style>(std::clamp(b[0], 0, 5));
            scene.text = message(part_of(statement.text, 1));
            scene.picture = fill(part_of(statement.text, 2));
            co_await game_.host.show_scene(std::move(scene));
            break;
        }

        case Op::DialogShow: co_await show_dialog(statement); break;
        case Op::DialogReply: {
            constexpr std::size_t most_replies = 16;
            if (prepared_.replies.size() < most_replies) {
                prepared_.replies.push_back(message(statement.text));
            }
            break;
        }
        case Op::DialogAccept: {
            const Answer answer = co_await show_prepared();
            co_await assign(variable(statement, 0), answer.reply + 1);
            break;
        }
        case Op::DialogAcceptText: {
            const Answer answer = co_await show_prepared();
            if (answer.text.empty()) {
                frame_.fail = 1;
            }
            co_await assign(variable(statement, 0), answer.text);
            break;
        }
        case Op::DialogDice: {
            const int sum =
                co_await roll_openly(game_, find_speaker(game_, part_of(statement.text, 1)),
                                     message(part_of(statement.text, 2)), b[2]);
            co_await assign(variable(statement, 0), sum);
            break;
        }
        case Op::DialogHide: break;  // windows close as soon as they are answered
        case Op::DialogBuySell: co_await open_shop(statement); break;

        case Op::QueRunes: {
            Runes runes{};
            std::copy_n(b.begin(), runes.size(), runes.begin());
            const RuneResult result =
                b[6] == 0 ? co_await take_runes(game_, frame_.creatures[Frame::now], runes)
                          : can_take_runes(game_, *frame_.creatures[Frame::now], runes);
            if (result != RuneResult::Taken && frame_.fail == 0) {
                frame_.fail = 1;
            }
            break;
        }

        case Op::ExecTrigger:
            if (const TriggerPtr nested = trigger_->triggers.find(b[0])) {
                const bool succeeded = co_await fire_trigger(game_, triggers_of(trigger_), nested);
                frame_.fail = succeeded ? 0 : -1;
            }
            break;
        case Op::CallTrigger: {
            const Container from = container(script::order_of_triggers, b[1]);
            if (from.triggers) {
                const bool succeeded =
                    co_await fire_trigger(game_, from.triggers, frame_.triggers[b[0]]);
                frame_.fail = succeeded ? 0 : -1;
            }
            break;
        }

        case Op::AwardExperience:
            if (const auto points = number(statement, 5)) {
                if (b[0] == 0) {
                    co_await award_party(game_, *points);
                } else {
                    co_await award_creature(game_, frame_.creatures[b[0] - 1], *points);
                }
            }
            break;
        case Op::MoveParty:
        case Op::MovePartyMapName: co_await move_party(statement); break;

        case Op::CombatStart: co_await start_battle(game_); break;
        case Op::CombatMove:
            if (game_.in_combat()) {
                co_await move_active(game_, static_cast<Heading>(b[0]), static_cast<Motive>(b[1]));
            } else {
                frame_.break_off();
            }
            break;
        case Op::CombatTarget:
            if (game_.in_combat()) {
                frame_.creatures.set(
                    Frame::target,
                    choose_target(game_, frame_.creatures[Frame::now], static_cast<Motive>(b[0])));
            } else {
                frame_.break_off();
            }
            break;
        case Op::CombatAttack: co_await attack(statement); break;
        case Op::CombatAttackWithWeapon: co_await attack_with_weapon(game_); break;
        case Op::CombatAttackWithSpecial:
            co_await attack_with_body(game_, message(statement.text), damage_roll(statement, 5));
            break;
        case Op::PlaySFX:
            if (game_.in_combat()) {
                co_await game_.host.play_effect(
                    {.picture = statement.text,
                     .frames = std::max(b[3], 1),
                     .style = static_cast<Effect::Style>(std::clamp(b[1], 0, 4)),
                     .slowness = std::clamp(b[2], 0, 2),
                     .from_head = b[0] == 0,
                     .from = game_.active,
                     .to = globals.creature_target});
            }
            break;
        case Op::CombatAnimation:
            if (const CreaturePtr creature = frame_.creatures[b[0]];
                creature && game_.in_combat()) {
                constexpr int fewest = 2;
                co_await game_.host.animate(creature, statement.text, b[1] + fewest);
            }
            break;

        default:
            log_warning("Script \"{}\": statement {} is not ready", trigger_->name, statement.kind);
            break;
    }
}

/// Dice, or a variable that is read only after the triggers before the throw.
DamageRoll Interpreter::damage_roll(const Statement& statement, int at) {
    DamageRoll roll;
    if (statement.b[top(at)] == script::DiceContext) {
        roll.dice = Dice::from_code(statement.b[top(at) + 1]);
    } else {
        roll.number = [this, &statement, at] {
            return vb::round(value(statement, at).number().value_or(0));
        };
    }
    return roll;
}

// 2004:Dt_Main.frm:3654
Task<> Interpreter::attack(const Statement& statement) {
    switch (statement.b[0]) {
        case 0:
        case 1:
        case 10:
            co_await attack_with_body(game_, message(statement.text), damage_roll(statement, 3));
            break;
        case 11: {
            Dialog dialog;
            dialog.speaker = game_.active;
            dialog.text = message(statement.text);
            co_await game_.host.show(std::move(dialog));
            break;
        }
        case 12: co_await attack_with_weapon(game_, fill(statement.text)); break;
        default: break;
    }
}

// 2004:Events.bas:580
Task<> Interpreter::show_dialog(const Statement& statement) {
    enum Style : int { Ask, Brief, WithReplies, WithText };
    const std::string speaker = fill(part_of(statement.text, 1));
    Dialog dialog;
    dialog.speaker = find_speaker(game_, speaker);
    dialog.text = message(part_of(statement.text, 2));
    switch (statement.b[0]) {
        case Ask: co_await game_.host.show(std::move(dialog)); break;
        case Brief:
            // Here the original does not know this name and shows the Game Master.
            if (speaker == "CreatureNow") {
                dialog.speaker = nullptr;
            }
            game_.host.show_brief(std::move(dialog.speaker), std::move(dialog.text));
            break;
        case WithReplies:
        case WithText:
            dialog.kind = statement.b[0] == WithText ? Dialog::Kind::Text : Dialog::Kind::Replies;
            prepared_ = std::move(dialog);
            break;
        default: show_line(game_, std::move(dialog.text)); break;
    }
}

/// Asks the question that is ready. The replies stay, a script may ask it once more.
Task<Answer> Interpreter::show_prepared() {
    Dialog dialog = prepared_;
    if (dialog.kind == Dialog::Kind::Replies && dialog.replies.empty()) {
        dialog.kind = Dialog::Kind::Message;
    }
    co_return co_await game_.host.show(std::move(dialog));
}

/// The things belong to CreatureTarget, to EncounterNow or to this trigger.
/// 2004:Dt_Main.frm:11055
Task<> Interpreter::open_shop(const Statement& statement) {
    const auto goods_of = [](const auto& owner) {
        return owner ? std::shared_ptr<Collection<Item>>(owner, &owner->items) : nullptr;
    };
    Shop shop;
    shop.merchant = game_.globals.creature_target;
    switch (statement.b[2]) {
        case 0: shop.goods = goods_of(shop.merchant); break;
        case 1: shop.goods = goods_of(game_.encounter); break;
        case 2: shop.goods = goods_of(trigger_); break;
        default: break;
    }
    if (!shop.merchant || !shop.goods) {
        log_warning("Script \"{}\": nobody sells anything here", trigger_->name);
        co_return;
    }
    shop.rate = vb::round(value(statement, 0).number().value_or(0));
    co_await game_.host.show_shop(shop);
}

Task<> Interpreter::move_party(const Statement& statement) {
    const auto at = cell(statement);
    if (!at) {
        co_return;
    }
    Destination to{.area = game_.tome.area_index, .entry = -1, .cell = *at};
    if (statement.op() == Op::MovePartyMapName) {
        to.area = statement.b[2];
        to.name = statement.text;
        const auto area = game_.tome.areas.find(to.area);
        if (!area) {
            co_return;
        }
        // The original says nothing if this area has no such map.
        const auto has_name = [&](const auto& map) { return map->name == to.name; };
        if (area == game_.area && area->plot &&
            std::none_of(area->plot->maps.begin(), area->plot->maps.end(), has_name)) {
            co_return;
        }
    } else {
        to.map = statement.b[5];
        if (!game_.area || !game_.area->plot || !game_.area->plot->maps.find(to.map)) {
            co_return;
        }
    }
    co_await go_to_map(game_, to);
}

/// How many triggers run inside each other now. They use the stack of the program, so a script
/// that calls itself has to be stopped in time.
class Depth {
public:
    explicit Depth(int& depth) : depth_(depth) { ++depth_; }
    ~Depth() { --depth_; }
    Depth(const Depth&) = delete;
    Depth& operator=(const Depth&) = delete;

    static constexpr int deepest = 64;

private:
    int& depth_;
};

}  // namespace

Task<bool> fire_trigger(Game& game, TriggerList list, TriggerPtr trigger) {
    if (trigger->statements.empty()) {
        co_return true;
    }
    if (game.script_depth >= Depth::deepest) {
        log_warning("Script \"{}\" does not run: too many triggers inside each other",
                    trigger->name);
        co_return false;
    }
    const Depth depth(game.script_depth);
    Interpreter interpreter(game, std::move(list), std::move(trigger));
    co_return co_await interpreter.run();
}

Task<bool> fire(Game& game, TriggerList triggers, Event event) {
    bool succeeded = true;
    for (Cursor cursor(*triggers); const TriggerPtr trigger = cursor.next();) {
        if (trigger->event() == event) {
            succeeded = co_await fire_trigger(game, triggers, trigger) && succeeded;
        }
    }
    co_return succeeded;
}

}  // namespace ors::core
