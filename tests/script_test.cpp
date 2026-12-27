#include <doctest/doctest.h>

#include <algorithm>
#include <array>
#include <format>
#include <initializer_list>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "core/game/turn.h"
#include "core/model/names.h"
#include "core/script/grammar.h"
#include "core/script/interpreter.h"
#include "core/script/value.h"
#include "core/script/variables.h"
#include "core/vb.h"
#include "test_host.h"

using namespace ors::core;
using namespace ors::core::script;
using namespace ors::tests;

namespace {

/// A small world: an encounter 1 with a creature and an item under the party of two.
struct World {
    TestHost host;
    GameFiles files{{}, [](const std::string&) { return std::optional<std::string>(); }};
    Game game{files, host, 1};
    TriggerPtr trigger = std::make_shared<Trigger>();
    std::shared_ptr<Encounter> encounter;
    CreaturePtr hero, friend_, enemy;
    ItemPtr thing;

    World() {
        game.map = std::make_shared<Map>();
        game.map->resize(9, 9);
        game.map->name = "The Yard";
        encounter = game.map->encounters.add();
        encounter->name = "Gate";
        encounter->set(Encounter::HaveEntered, true);
        for (int x = 2; x < 6; ++x) {
            game.map->at(x, 3).encounter = encounter->index;
        }
        game.encounter = encounter;
        game.tome.map_x = 3;
        game.tome.map_y = 3;
        hero = add_hero(game.tome, "Borak");
        hero->hp = hero->hp_max = 20;
        hero->set(Creature::Male, true);
        friend_ = add_hero(game.tome, "Nira");
        friend_->hp = friend_->hp_max = 10;
        enemy = encounter->creatures.add();
        enemy->name = "Goblin";
        enemy->hp = enemy->hp_max = 7;
        thing = encounter->items.add();
        thing->name = "Torch";
        game.active = hero;
        game.globals.creature_now = hero;
        game.globals.creature_target = enemy;
        game.globals.item_now = thing;
        game.walk.goal = game.position();
        trigger->name = "Test";
    }

    void add(Op op, std::initializer_list<int> parameters = {}, std::string text = {}) {
        Statement statement;
        statement.kind = static_cast<int>(op);
        std::copy(parameters.begin(), parameters.end(), statement.b.begin());
        statement.text = std::move(text);
        trigger->statements.push_back(std::move(statement));
    }
    bool run_trigger() {
        const auto list = std::make_shared<Collection<Trigger>>();
        list->add_as_is(trigger);
        return run(fire_trigger(game, list, trigger));
    }
    int& a() { return game.globals.integers[0]; }
    int& b() { return game.globals.integers[1]; }
    int& c() { return game.globals.integers[2]; }
    std::string& text_a() { return game.globals.texts[0]; }
};

// Variables that the scripts below use
constexpr int local = LocalContext;
constexpr int global = GlobalContext;
constexpr int pos = PositiveContext;
constexpr int integer_a = 58;  // of Global
constexpr int integer_b = 59;
constexpr int integer_c = 60;
constexpr int text_a = 61;
constexpr int equal = 0, plus = 1, less = 6;

/// Names from a function of the original editor, which is a long Select Case.
class OriginalNames {
public:
    explicit OriginalNames(std::string_view function) {
        std::istringstream lines(read_file(original_data() / "Source" / "Bd.bas"));
        std::map<std::string, int> constants;
        std::vector<int> contexts{0}, numbers;
        bool inside = false;
        for (std::string line; std::getline(lines, line);) {
            std::istringstream words(line.substr(0, line.find('\'')));
            std::string word;
            words >> word;
            if (word == "Public") {
                std::string kind, name, as, type, sign;
                int number = 0;
                words >> kind >> name >> as >> type >> sign >> number;
                constants[name] = number;
                inside = name.starts_with(std::string(function) + "(");
            } else if (inside && word == "Case") {
                numbers.clear();
                bool range = false;
                bool ends = false;
                while (!ends && words >> word) {
                    ends = word.back() == ':';
                    if (ends || word.back() == ',') {
                        word.pop_back();
                    }
                    if (word == "To") {
                        range = true;
                        continue;
                    }
                    const auto constant = constants.find(word);
                    const int number =
                        constant == constants.end() ? std::stoi(word) : constant->second;
                    numbers.push_back(number);
                    for (; range && numbers[numbers.size() - 2] < numbers.back() - 1;) {
                        numbers.insert(numbers.end() - 1, numbers[numbers.size() - 2] + 1);
                    }
                }
                if (!ends && function == "VarToText") {
                    contexts = numbers;
                }
                words >> word;
            }
            const auto quote = line.find('"');
            if (inside && word == function && quote != std::string::npos) {
                const std::string name = line.substr(quote + 1, line.rfind('"') - quote - 1);
                for (const int context : contexts) {
                    for (const int number : numbers) {
                        names_[{context, number}] = name == "<Reserved>" ? "" : name;
                    }
                }
            }
        }
    }

    /// Empty if there is no name.
    std::string name(int context, int number) const {
        const auto found = names_.find({context, number});
        return found == names_.end() ? "" : found->second;
    }
    std::string name(int number) const { return name(0, number); }
    std::size_t count() const { return names_.size(); }

private:
    std::map<std::pair<int, int>, std::string> names_;
};

}  // namespace

// --------------------------------------------------------------------------------- Variables

/// Variables that came after 2004. Bd.bas:1318
std::string new_name(int context, int number) {
    struct Name {
        int first_context, last_context, number;
        const char* name;
    };
    constexpr int tome = TomeContext, map = MapContext, encounter = EncounterContext;
    constexpr int creature = CreatureContext, item = ItemContext;
    constexpr Name names[]{
        {tome, tome, 9, "WorldCurrency"},
        {map, map, 35, "CanCamp"},
        {encounter, encounter + 4, 7, "CanCamp"},
        {creature, creature + 4, 21, "Home"},
        {creature, creature + 4, 40, "AgeYear"},
        {creature, creature + 4, 41, "AgeMoon"},
        {creature, creature + 4, 42, "AgeCycle"},
        {creature, creature + 4, 43, "AgeTurn"},
        {item, item + 4, 4, "IsTiny"},
        {item, item + 4, 5, "IsSmall"},
        {item, item + 4, 6, "IsNormalSize"},
        {item, item + 4, 7, "IsLarge"},
        {item, item + 4, 8, "IsHuge"},
        {item, item + 4, 9, "FitsAllSizes"},
        {item, item + 4, 10, "Level"},
    };
    for (const Name& name : names) {
        if (context >= name.first_context && context <= name.last_context &&
            number == name.number) {
            return name.name;
        }
    }
    return "";
}

TEST_CASE("Variables and events have the names of the original editor") {
    const OriginalNames contexts("ContextToText");
    const OriginalNames variables("VarToText");
    CHECK(contexts.count() == 33);
    int compared = 0;
    for (int context = 0; context <= RandomContext; ++context) {
        for (int number = 0; number < 256 && context < PositiveContext; ++number) {
            const std::string added = new_name(context, number);
            const std::string name = added.empty() ? variables.name(context, number) : added;
            const std::string ours = name_of({context, number});
            const std::string expected =
                contexts.name(context) + "." + (name.empty() ? std::to_string(number) : name);
            if (ours != expected) {
                FAIL_CHECK(ours << " instead of " << expected);
            }
            if (!name.empty()) {
                ++compared;
                // Several numbers may have the same name, the first one counts.
                const auto found = find_variable(contexts.name(context), name);
                CHECK((found && found->context == context && found->number <= number));
            }
        }
    }
    CHECK(compared > 900);
    CHECK(name_of({PositiveContext, 200}) == "200");
    CHECK(name_of({NegativeContext, 5}) == "-5");
    CHECK(name_of({DiceContext, 26}) == "2d4+1");
    CHECK(name_of({RandomContext, 99}) == "Random.100");
    CHECK(!find_variable("CreatureNow", "Nonsense"));
    CHECK(!find_variable("Nobody", "Name"));

    const OriginalNames events("TriggerName");
    CHECK(events.count() == 78);
    for (int i = 0; i < 78; ++i) {
        CHECK(event_name(i) == events.name(i));
    }
}

TEST_CASE("Every variable can be read and written") {
    World world;
    Frame frame;
    frame.tiles.fill({3, 3});
    frame.tiles[4] = {-1, -1};
    frame.creatures.set(0, world.hero);
    const Value values[]{0, 1, 77, -5, 3.5, "text", "12", Value()};
    for (int context = 0; context < 40; ++context) {
        for (int number = 0; number < 256; ++number) {
            for (const Value& value : values) {
                put(world.game, frame, {context, number}, value);
                get(world.game, frame, {context, number});
            }
        }
    }
}

TEST_CASE("Values of variables have limits and types") {
    World world;
    Frame frame;
    const auto written = [&](Variable variable, const Value& value) {
        put(world.game, frame, variable, value);
        return get(world.game, frame, variable);
    };
    const Variable byte_a{local, 1}, integer{local, 5}, text{local, 9};
    CHECK(written(byte_a, 300).number() == 255);
    CHECK(written(byte_a, -1).number() == 0);
    CHECK(written(byte_a, 2.5).number() == 2);
    CHECK(written(byte_a, 3.5).number() == 4);
    CHECK(written(byte_a, "17").number() == 17);
    CHECK(written(byte_a, "many").number() == 0);
    CHECK(written(integer, 40000).number() == 32000);
    CHECK(written(integer, -40000).number() == -32000);
    CHECK(written(text, "  two words ").text() == "two words");
    CHECK(written(text, 2.5).text() == "2.5");

    // Some properties are -1 when they are true, others are 1.
    frame.creatures.set(0, world.hero);
    CHECK(get(world.game, frame, *find_variable("CreatureNow", "IsMale")).number() == -1);
    CHECK(get(world.game, frame, *find_variable("CreatureNow", "IsFriendly")).number() == 0);
    CHECK(get(world.game, frame, *find_variable("CreatureNow", "PronounHeShe")).text() == "he");
    CHECK(get(world.game, frame, {NegativeContext, 7}).number() == -7);
    CHECK(get(world.game, frame, *find_variable("Tome", "PartyCount")).number() == 2);
}

TEST_CASE("The variables of 2.6.4") {
    World world;
    world.game.rules = community_rules();
    world.game.rules.currency = "Credit";
    Frame frame;
    frame.creatures.set(0, world.hero);
    frame.encounters.set(0, world.encounter);
    frame.items.set(0, world.thing);
    const auto read = [&](std::string_view context, std::string_view name) {
        return get(world.game, frame, *find_variable(context, name));
    };
    const auto write = [&](std::string_view context, std::string_view name, const Value& value) {
        put(world.game, frame, *find_variable(context, name), value);
    };
    CHECK(read("Tome", "WorldCurrency").text() == "Credit");
    CHECK(read("Map", "CanCamp").number() == 0);
    write("Map", "CanCamp", 1);
    CHECK(read("Map", "CanCamp").number() == 1);
    CHECK(read("EncounterNow", "CanCamp").number() == 0);
    write("EncounterNow", "CanCamp", 1);
    CHECK(world.encounter->is(Encounter::CanRest));

    write("EncounterNow", "FirstEntry", "A dark room");
    write("EncounterNow", "SecondEntry", "The same room");
    CHECK(world.encounter->first_entry == "A dark room");
    CHECK(read("EncounterNow", "SecondEntry").text() == "The same room");
    CHECK(world.encounter->is(Encounter::HaveEntered));

    write("CreatureNow", "Home", "Home.tom");
    CHECK(read("CreatureNow", "Home").text() == "Home.tom");
    world.hero->infos.age = ((3 * 10 + 4) * 50 + 5) * 200 + 6;
    CHECK(read("CreatureNow", "AgeYear").number() == 3);
    CHECK(read("CreatureNow", "AgeMoon").number() == 4);
    CHECK(read("CreatureNow", "AgeCycle").number() == 5);
    CHECK(read("CreatureNow", "AgeTurn").number() == 6);

    CHECK(read("ItemNow", "IsNormalSize").number() == 1);
    CHECK(read("ItemNow", "FitsAllSizes").number() == 1);
    write("ItemNow", "IsTiny", 5);
    CHECK(read("ItemNow", "IsHuge").number() == 1);
    CHECK(read("ItemNow", "IsTiny").number() == 0);
    CHECK(read("ItemNow", "FitsAllSizes").number() == 0);
    write("ItemNow", "Level", 4);
    CHECK(read("ItemNow", "Level").number() == 4);
    write("ItemNow", "Key", 0x18);
    CHECK(read("ItemNow", "Key").number() == 0x18);
    write("ItemNow", "Family", "food");
    CHECK(read("ItemNow", "Family").text() == "Food");
    write("ItemNow", "Family", "nothing like this");
    CHECK(read("ItemNow", "Family").text() == "Food");
}

// -------------------------------------------------------------------------------- Operations

TEST_CASE("Operations work like in VB6") {
    const auto number = [](Operation operation, const Value& x, const Value& y) {
        const auto result = calculate(operation, x, y);
        REQUIRE(result);
        REQUIRE(!result->is_text());
        return *result->number();
    };
    CHECK(number(Operation::Equal, 5, 5) == 1);
    CHECK(number(Operation::Equal, "Abc", "aBC") == 1);
    CHECK(number(Operation::Equal, "5", 5) == 0);  // a number is always less than a text
    CHECK(number(Operation::Less, 5, "0") == 1);
    CHECK(number(Operation::Greater, "a", 100) == 1);
    CHECK(number(Operation::Equal, "", 0) == 0);
    CHECK(number(Operation::Equal, Value(), 0) == 1);
    CHECK(number(Operation::NotEqual, "a", "A") == 1);  // letter case matters here

    CHECK(number(Operation::Add, 2, 3) == 5);
    CHECK(calculate(Operation::Add, "2", "3")->text() == "23");
    CHECK(calculate(Operation::Add, "red", "door")->text() == "red door");
    CHECK(calculate(Operation::Add, "door", 5)->text() == "door 5");
    CHECK(number(Operation::Divide, 7, 2) == 3.5);
    CHECK(number(Operation::Divide, 7, 0) == 0);
    CHECK(number(Operation::Multiply, "3", 4) == 12);

    CHECK(number(Operation::And, 1, 2) == 0);  // bit by bit
    CHECK(number(Operation::Or, 1, 2) == 1);
    CHECK(number(Operation::Or, -1, 0) == 0);  // -1 is not more than zero
    CHECK(number(Operation::Xor, 1, 1) == 0);

    CHECK(number(Operation::Like, "Rusty Key", "key") == 1);
    CHECK(number(Operation::Like, "key", "Rusty Key") == 1);
    CHECK(number(Operation::Like, "", "key") == 0);

    // 2.6.4 compares with every part of the first text, but then letter case matters.
    const Ruleset later = community_rules();
    const auto are_equal = [](const Value& x, const Value& y, const Ruleset& rules) {
        return *calculate(Operation::Equal, x, y, rules)->number();
    };
    CHECK(are_equal("Quest|Key|Sword", "Key", {}) == 0);
    CHECK(are_equal("Quest|Key|Sword", "Key", later) == 1);
    CHECK(are_equal("Quest|Key|Sword", "Sword", later) == 1);
    CHECK(are_equal("Quest|Key|Sword", "key", later) == 0);
    CHECK(are_equal("Key", "Quest|Key", later) == 0);
    CHECK(are_equal("Abc", "aBC", later) == 1);
    CHECK(are_equal("", "", later) == 1);
    CHECK(are_equal(1, -1, {}) == 0);
    CHECK(are_equal(1, -1, later) == -1);
    CHECK(are_equal(-1, 1, later) == -1);
    CHECK(are_equal(-1, -1, later) == 1);

    CHECK(!calculate(Operation::Subtract, "abc", 1));
    CHECK(calculate(static_cast<Operation>(14), 1, 1)->number() == 0);
}

TEST_CASE("A text may be a number") {
    const auto number = [](const char* text) { return Value(text).number(); };
    CHECK(number("12") == 12);
    CHECK(number(" -3 ") == -3);
    CHECK(number("+4") == 4);
    CHECK(number("0.1") == 0.1);
    CHECK(number("-12.75") == -12.75);
    CHECK(number(".5") == 0.5);
    CHECK(number("5.") == 5);
    CHECK(number("1e3") == 1000);
    CHECK(number("1.5E+3") == 1500);
    CHECK(number("25e-1") == 2.5);
    CHECK(number("123456789012345") == 123456789012345);

    for (const char* text : {"", " ", "-", ".", "+-4", "--4", "1e", "e5", "1e400", "12 GP", "1,5",
                             "1.2.3", "0x10", "inf", "nan"}) {
        CAPTURE(text);
        CHECK(!number(text));
    }
    for (const double value : {1 / 3.0, -2.5e20, 1e-7, 100.0}) {
        const std::string text = Value(value).text();
        CAPTURE(text);
        CHECK(Value(*number(text.c_str())).text() == text);
    }
}

// -------------------------------------------------------------------- The order of statements

TEST_CASE("If, Else and ElseIf choose one block") {
    for (int value = 1; value <= 4; ++value) {
        World world;
        world.a() = value;
        world.add(Op::If, {global, integer_a, equal, pos, 1});
        world.add(Op::Let, {global, integer_b, 0, pos, 10});
        world.add(Op::ElseIf, {global, integer_a, equal, pos, 2});
        world.add(Op::Let, {global, integer_b, 0, pos, 20});
        world.add(Op::ElseIf, {global, integer_a, equal, pos, 3});
        world.add(Op::Let, {global, integer_b, 0, pos, 30});
        world.add(Op::Else);
        world.add(Op::Let, {global, integer_b, 0, pos, 40});
        world.add(Op::EndIf);
        world.add(Op::Let, {global, integer_c, 0, pos, 1});
        CHECK(world.run_trigger());
        CHECK(world.b() == value * 10);
        CHECK(world.c() == 1);
    }
}

TEST_CASE("And stands in the block of the condition before it") {
    for (int value = 0; value < 4; ++value) {
        World world;
        world.a() = value & 1;
        world.c() = value >> 1;
        world.add(Op::If, {global, integer_a, equal, pos, 1});
        world.add(Op::And, {global, integer_c, equal, pos, 1});
        world.add(Op::Let, {global, integer_b, 0, pos, 1});
        world.add(Op::EndIf);
        world.run_trigger();
        CHECK(world.b() == (value == 3 ? 1 : 0));
    }
}

TEST_CASE("Or works only if the first condition is false") {
    // The original skips the block when the first condition holds, and scripts live with it.
    for (int value = 1; value <= 3; ++value) {
        World world;
        world.a() = value;
        world.add(Op::If, {global, integer_a, equal, pos, 1});
        world.add(Op::Or, {global, integer_a, equal, pos, 2});
        world.add(Op::Let, {global, integer_b, 0, pos, 1});
        world.add(Op::Else);
        world.add(Op::Let, {global, integer_b, 0, pos, 2});
        world.add(Op::EndIf);
        world.run_trigger();
        CHECK(world.b() == (value == 1 ? 0 : value == 2 ? 1 : 2));
    }
}

TEST_CASE("Conditions inside of each other") {
    // Else looks only at its own block, so it runs even if the outer condition does not hold, but
    // the statements inside look at all of them.
    World world;
    world.add(Op::If, {pos, 0, equal, pos, 1});
    world.add(Op::If, {pos, 0, equal, pos, 1});
    world.add(Op::Let, {global, integer_a, 0, pos, 1});
    world.add(Op::Else);
    world.add(Op::Let, {global, integer_a, 0, pos, 2});
    world.add(Op::EndIf);
    world.add(Op::Else);
    world.add(Op::Let, {global, integer_b, 0, pos, 3});
    world.add(Op::EndIf);
    CHECK(world.run_trigger());
    CHECK(world.a() == 0);
    CHECK(world.b() == 3);
}

TEST_CASE("Select runs the matching Case") {
    for (int value = 1; value <= 3; ++value) {
        World world;
        world.a() = value;
        world.add(Op::Select, {global, integer_a});
        world.add(Op::Case, {pos, 1});
        world.add(Op::Let, {global, integer_b, 0, pos, 10});
        world.add(Op::Case, {pos, 2});
        world.add(Op::Let, {global, integer_b, 0, pos, 20});
        world.add(Op::Else);
        world.add(Op::Let, {global, integer_c, 0, pos, 30});
        world.add(Op::EndSelect);
        world.run_trigger();
        CHECK(world.b() == (value == 3 ? 0 : value * 10));
        // Else looks only at the Case before it. An oddity of the original.
        CHECK(world.c() == (value == 2 ? 0 : 30));
    }
}

TEST_CASE("While goes on as long as its condition holds") {
    World world;
    world.add(Op::While, {global, integer_a, less, pos, 5});
    world.add(Op::Put, {global, integer_a, plus, pos, 1, global, integer_a});
    world.add(Op::Put, {global, integer_b, plus, global, integer_a, global, integer_b});
    world.add(Op::Next);
    world.add(Op::Let, {global, integer_c, 0, pos, 1});
    CHECK(world.run_trigger());
    CHECK(world.a() == 5);
    CHECK(world.b() == 15);
    CHECK(world.c() == 1);
}

TEST_CASE("Loops inside of each other run again") {
    World world;
    world.add(Op::While, {global, integer_a, less, pos, 3});
    world.add(Op::Put, {global, integer_a, plus, pos, 1, global, integer_a});
    world.add(Op::Let, {local, 5, 0, pos, 0});
    world.add(Op::While, {local, 5, less, pos, 4});
    world.add(Op::Put, {local, 5, plus, pos, 1, local, 5});
    world.add(Op::Put, {global, integer_b, plus, pos, 1, global, integer_b});
    world.add(Op::Next);
    world.add(Op::Next);
    CHECK(world.run_trigger());
    CHECK(world.a() == 3);
    CHECK(world.b() == 12);
}

TEST_CASE("A loop that is over: 2004 goes on behind the first Next, 2.6.4 behind its own") {
    for (const bool later : {false, true}) {
        CAPTURE(later);
        World world;
        world.game.rules = later ? community_rules() : Ruleset();
        world.add(Op::While, {global, integer_a, less, pos, 2});
        world.add(Op::Put, {global, integer_a, plus, pos, 1, global, integer_a});
        world.add(Op::ForEach, {0, 0});  // CreatureNow in EncounterNow
        world.add(Op::Next);
        world.add(Op::Put, {global, integer_b, plus, pos, 1, global, integer_b});
        world.add(Op::Next);
        world.add(Op::Let, {global, integer_c, 0, pos, 1});
        CHECK(world.run_trigger());
        CHECK(world.a() == 2);
        CHECK(world.b() == (later ? 2 : 3));
        CHECK(world.c() == 1);
    }
}

TEST_CASE("Loops that never begin are left out in both versions") {
    for (const bool later : {false, true}) {
        CAPTURE(later);
        World world;
        world.game.rules = later ? community_rules() : Ruleset();
        world.add(Op::While, {pos, 1, equal, pos, 2});
        world.add(Op::While, {pos, 1, equal, pos, 2});
        world.add(Op::Let, {global, integer_a, 0, pos, 1});
        world.add(Op::Next);
        world.add(Op::Let, {global, integer_b, 0, pos, 1});
        world.add(Op::Next);
        world.add(Op::Let, {global, integer_c, 0, pos, 1});
        CHECK(world.run_trigger());
        CHECK(world.a() == 0);
        CHECK(world.b() == (later ? 0 : 1));
        CHECK(world.c() == 1);

        World endless;  // there is no Next at all
        endless.game.rules = world.game.rules;
        endless.add(Op::While, {pos, 1, equal, pos, 2});
        endless.add(Op::Let, {global, integer_a, 0, pos, 1});
        CHECK(endless.run_trigger());
        CHECK(endless.a() == 0);
    }
}

TEST_CASE("If: 2.6.4 takes numbers below zero for true, While does not") {
    constexpr int minus = 2;
    for (const bool later : {false, true}) {
        CAPTURE(later);
        World world;
        world.game.rules = later ? community_rules() : Ruleset();
        world.add(Op::If, {pos, 1, minus, pos, 3});
        world.add(Op::Let, {global, integer_a, 0, pos, 1});
        world.add(Op::EndIf);
        world.add(Op::While, {pos, 1, minus, pos, 3});
        world.add(Op::Let, {global, integer_b, 0, pos, 1});
        world.add(Op::Next);
        CHECK(world.run_trigger());
        CHECK(world.a() == (later ? 1 : 0));
        CHECK(world.b() == 0);
    }
}

TEST_CASE("Exit leaves a loop, a script or everything") {
    World loop;
    loop.add(Op::While, {pos, 1, equal, pos, 1});
    loop.add(Op::Put, {global, integer_a, plus, pos, 1, global, integer_a});
    loop.add(Op::If, {global, integer_a, equal, pos, 3});
    loop.add(Op::Exit, {1});
    loop.add(Op::EndIf);
    loop.add(Op::Next);
    loop.add(Op::Let, {global, integer_b, 0, pos, 1});
    CHECK(loop.run_trigger());
    CHECK(loop.a() == 3);
    CHECK(loop.b() == 1);

    World script;
    script.add(Op::Exit, {0});
    script.add(Op::Let, {global, integer_a, 0, pos, 1});
    CHECK(script.run_trigger());
    CHECK(script.a() == 0);

    World abort;
    abort.add(Op::Exit, {2});
    CHECK(!abort.run_trigger());
}

TEST_CASE("A script that never ends is stopped") {
    World world;
    world.add(Op::While, {pos, 1, equal, pos, 1});
    world.add(Op::Next);
    CHECK(!world.run_trigger());
}

TEST_CASE("ForEach goes over the party, a creature in it may be removed") {
    // Codes: creature A is 0, trigger B is 7, creature Now is 9. The tome is container 10.
    World world;
    world.add(Op::ForEach, {0, 10});
    world.add(Op::CopyText, {global, text_a}, "[Global.TextA] [CreatureA.Name]");
    world.add(Op::Next);
    CHECK(world.run_trigger());
    CHECK(world.text_a() == "Borak Nira");

    World removal;
    const auto third = add_hero(removal.game.tome, "Quint");
    removal.add(Op::ForEach, {0, 10});
    removal.add(Op::IfText, {13, 78, equal}, "Borak");
    removal.add(Op::Destroy, {0, 10});
    removal.add(Op::EndIf);
    removal.add(Op::CopyText, {global, text_a}, "[Global.TextA] [CreatureA.Name]");
    removal.add(Op::Next);
    CHECK(removal.run_trigger());
    CHECK(removal.text_a() == "Borak Nira Quint");
    CHECK(removal.game.tome.creatures.size() == 2);
}

TEST_CASE("Branch goes to a label") {
    World world;
    world.add(Op::Branch, {pos, 2});
    world.add(Op::Let, {global, integer_a, 0, pos, 1});
    world.add(Op::Label, {pos, 1});
    world.add(Op::Let, {global, integer_b, 0, pos, 1});
    world.add(Op::Exit, {0});
    world.add(Op::Label, {pos, 2});
    world.add(Op::Let, {global, integer_c, 0, pos, 1});
    world.add(Op::Branch, {pos, 1});
    CHECK(world.run_trigger());
    CHECK(world.a() == 0);
    CHECK(world.b() == 1);
    CHECK(world.c() == 1);
}

// --------------------------------------------------------------------------------- Triggers

TEST_CASE("Charges of a trigger run out") {
    World world;
    const auto list = std::make_shared<Collection<Trigger>>();
    const auto trigger = list->add();
    trigger->type = static_cast<int>(Event::PostTake);
    trigger->turns = 2;
    trigger->statements = {{}};
    CHECK(run(fire(world.game, list, Event::PostTake)));
    CHECK(trigger->turns == 1);
    CHECK(run(fire(world.game, list, Event::PreTake)));
    CHECK(trigger->turns == 1);
    CHECK(run(fire(world.game, list, Event::PostTake)));
    CHECK(list->empty());

    // Those of skills and timed ones are something else.
    const auto skill = list->add();
    skill->type = static_cast<int>(Event::PostTake);
    skill->turns = 1;
    skill->set(Trigger::Skill, true);
    skill->statements = {{}};
    run(fire(world.game, list, Event::PostTake));
    CHECK(list->size() == 1);
}

TEST_CASE("An event fails if one of the scripts fails, the others run all the same") {
    World world;
    const auto list = std::make_shared<Collection<Trigger>>();
    for (const int exit : {2, 0}) {
        const auto trigger = list->add();
        trigger->type = static_cast<int>(Event::PreTake);
        Statement count, leave;
        count.kind = static_cast<int>(Op::Put);
        count.b = {global, integer_a, plus, pos, 1, global, integer_a};
        leave.kind = static_cast<int>(Op::Exit);
        leave.b = {exit};
        trigger->statements = {count, leave};
    }
    CHECK(!run(fire(world.game, list, Event::PreTake)));
    CHECK(world.a() == 2);
}

TEST_CASE("A nested trigger has its own variables and reports a failure") {
    World world;
    const auto nested = world.trigger->triggers.add();
    Statement let, leave;
    let.kind = static_cast<int>(Op::Let);
    let.b = {local, 5, 0, pos, 99};
    leave.kind = static_cast<int>(Op::Exit);
    leave.b = {2};
    nested->statements = {let, leave};
    world.add(Op::Let, {local, 5, 0, pos, 7});
    world.add(Op::ExecTrigger, {nested->index});
    world.add(Op::Let, {global, integer_a, 0, local, 5});
    world.add(Op::Let, {global, integer_b, 0, local, 4});
    CHECK(!world.run_trigger());  // Local.Fail stays
    CHECK(world.a() == 7);
    CHECK(world.b() == -1);

    // The texts after it keep the variables of the outer trigger.
    World text;
    const auto inner = text.trigger->triggers.add();
    inner->statements = {let};
    text.add(Op::Let, {local, 5, 0, pos, 7});
    text.add(Op::ExecTrigger, {inner->index});
    text.add(Op::CopyText, {global, text_a}, "[Local.IntegerA]");
    CHECK(text.run_trigger());
    CHECK(text.text_a() == "7");
}

TEST_CASE("Triggers that call each other without an end are stopped") {
    World world;
    world.add(Op::CallTrigger, {0, 16});  // TriggerNow in TriggerNow
    world.run_trigger();
    CHECK(world.game.script_depth == 0);
}

TEST_CASE("A skill knows its level") {
    World world;
    world.trigger->set(Trigger::Skill, true);
    world.trigger->skill_points = 7;
    world.trigger->turns = 2;
    world.add(Op::Let, {global, integer_a, 0, global, 29});
    world.run_trigger();
    CHECK(world.a() == 3);
    CHECK(world.trigger->turns == 2);
}

TEST_CASE("A wrong type breaks off only one script") {
    World world;
    world.text_a() = "abc";
    world.add(Op::Put, {global, text_a, 2, pos, 1, global, integer_a});  // "abc" - 1
    world.add(Op::Let, {global, integer_b, 0, pos, 1});
    CHECK(!world.run_trigger());
    CHECK(world.b() == 0);
}

TEST_CASE("a bonus that passes does not become a part of the strength") {
    constexpr int now = CreatureContext;
    constexpr int strength = 79;
    constexpr int agility = 91;
    constexpr int minus = 2;
    World world;
    world.hero->strength = 19;
    world.hero->strength_bonus = -46;  // the touch of a ghoul
    world.hero->agility = 12;
    world.hero->agility_bonus = 12;
    world.add(Op::Put, {now, strength, plus, pos, 1, now, strength});
    world.add(Op::Put, {now, agility, minus, pos, 2, now, agility});
    world.add(Op::Put, {now, strength, plus, pos, 0, global, integer_a});
    CHECK(world.run_trigger());
    CHECK(world.hero->strength == 20);
    CHECK(world.hero->strength_now() == -26);
    CHECK(world.hero->agility == 10);
    CHECK(world.a() == -26);  // scripts still read the strength of this moment
}

// ----------------------------------------------------------------------------- The statements

TEST_CASE("Set changes what the next triggers get") {
    World world;
    world.add(Op::Set, {4, 0});  // CreatureTarget = CreatureNow
    world.add(Op::Set, {6, 0});  // EncounterA = EncounterNow
    world.add(Op::Let, {global, text_a, 0, EncounterContext + 1, 9});
    CHECK(world.run_trigger());
    CHECK(world.game.globals.creature_target == world.hero);
    CHECK(world.text_a() == "Gate");

    // The original takes one item for the other.
    World items;
    const auto other = std::make_shared<Item>();
    items.game.globals.item_target = other;
    items.add(Op::Set, {10, 1});  // ItemNow = ItemA
    items.run_trigger();
    CHECK(items.game.globals.item_now == items.thing);
    CHECK(items.game.globals.item_target != other);
}

TEST_CASE("Texts are filled with values") {
    World world;
    world.thing->count = 3;
    world.add(
        Op::CopyText, {global, text_a},
        "[CreatureNow.Name] hits [CreatureTarget.Name] with \"[ItemNow]\".\\nYes[Nobody.Name]");
    CHECK(world.run_trigger());
    CHECK(world.text_a() == "Borak hits Goblin with \"Torch\".\nYes");
}

TEST_CASE("CopyCreature, CopyItem and CopyTrigger put copies from the trigger into the world") {
    World world;
    const auto wolf = world.trigger->creatures.add();
    wolf->name = "Wolf";
    const auto sword = world.trigger->items.add();
    sword->name = "Sword";
    sword->set_ready(true);
    const auto curse = world.trigger->triggers.add();
    curse->name = "Curse";
    world.add(Op::CopyCreature, {wolf->index, 0});   // EncounterNow
    world.add(Op::CopyCreature, {wolf->index, 5});   // the party
    world.add(Op::CopyItem, {sword->index, 0});      // CreatureNow
    world.add(Op::CopyItem, {sword->index, 5});      // EncounterNow
    world.add(Op::CopyTrigger, {curse->index, 4});   // CreatureTarget
    world.add(Op::CopyTrigger, {curse->index, 15});  // the tome
    CHECK(world.run_trigger());

    REQUIRE(world.encounter->creatures.size() == 2);
    const auto copy = world.encounter->creatures[1];
    CHECK(copy->name == "Wolf");
    CHECK(copy != wolf);
    CHECK(world.game.map->at(copy->map_x, copy->map_y).encounter == world.encounter->index);
    REQUIRE(world.game.tome.creatures.size() == 3);
    CHECK(world.game.tome.creatures[2]->map_x == 3);  // it stands where the party is
    CHECK(world.game.tome.creatures[2]->map_y == 3);
    REQUIRE(world.hero->items.size() == 1);
    CHECK(world.hero->items[0]->name == "Sword");
    CHECK(!world.hero->items[0]->is_ready());
    REQUIRE(world.encounter->items.size() == 2);
    const auto on_ground = world.encounter->items[1];
    CHECK(world.game.map->at(on_ground->map_x, on_ground->map_y).encounter ==
          world.encounter->index);
    REQUIRE(world.enemy->triggers.size() == 1);
    CHECK(world.enemy->triggers[0]->name == "Curse");
    CHECK(world.game.tome.triggers.size() == 1);
}

TEST_CASE("MoveItem and MoveCreature move or copy") {
    World world;
    world.hero->items.add()->name = "Bread";
    world.game.globals.item_now = world.hero->items[0];
    world.add(Op::MoveItem, {0, 0, 1, 5});  // copy ItemNow from CreatureNow to EncounterNow
    world.add(Op::MoveItem, {0, 0, 0, 4});  // to CreatureTarget
    CHECK(world.run_trigger());
    CHECK(world.hero->items.empty());
    CHECK(world.encounter->items.size() == 2);
    CHECK(world.enemy->items.size() == 1);

    World join;
    join.enemy->row = 5;
    join.add(Op::MoveCreature, {4, 5, 0, 20});  // the goblin joins the party
    CHECK(join.run_trigger());
    CHECK(join.encounter->creatures.empty());
    REQUIRE(join.game.tome.creatures.size() == 3);
    CHECK(join.game.tome.creatures[2]->name == "Goblin");
    CHECK(join.game.tome.creatures[2]->row == 5);
}

TEST_CASE("a thing knows that a script has given it to the party") {
    World world;
    const auto rod = world.encounter->items.add();
    rod->name = "Rod";
    const auto taken = rod->triggers.add();
    taken->type = static_cast<int>(Event::PostTake);
    taken->statements.push_back({.kind = static_cast<int>(Op::CopyText),
                                 .b = {global, text_a},
                                 .text = "[CreatureNow.Name] has [ItemNow]"});
    const ItemPtr before = world.game.globals.item_now;
    world.add(Op::Find, {3, 0}, "rod");     // ItemA in EncounterNow
    world.add(Op::MoveItem, {1, 5, 1, 4});  // a copy for the goblin does not count
    CHECK(world.run_trigger());
    CHECK(world.text_a().empty());
    world.add(Op::MoveItem, {1, 5, 0, 0});
    CHECK(world.run_trigger());
    CHECK(world.text_a() == "Borak has Rod");
    CHECK(world.hero->items.size() == 1);
    CHECK(world.game.globals.item_now == before);
}

TEST_CASE("a creature disappears inside a thing") {
    World world;
    const auto lamp = world.hero->items.add();
    world.game.globals.item_now = lamp;
    world.add(Op::MoveCreature, {4, 5, 1, 10});  // nobody sees a copy
    CHECK(world.run_trigger());
    CHECK(world.encounter->creatures.contains(world.enemy));
    world.add(Op::MoveCreature, {4, 5, 0, 10});
    CHECK(world.run_trigger());
    CHECK(world.encounter->creatures.empty());
}

TEST_CASE("Find looks for a part of the name") {
    World world;
    world.thing->name = "Rusty Iron Key";
    world.thing->count = 1;
    world.add(Op::Find, {3, 0}, "iron");  // ItemA in EncounterNow
    world.add(Op::Let, {global, integer_a, 0, local, 13});
    world.add(Op::Let, {global, text_a, 0, ItemContext + 1, 52});
    world.add(Op::Find, {3, 0}, "Gold");
    world.add(Op::Let, {global, integer_b, 0, local, 13});
    CHECK(world.run_trigger());
    CHECK(world.a() == 1);
    CHECK(world.text_a() == "Rusty Iron Key");
    CHECK(world.b() == 0);
}

TEST_CASE("CopyTile changes the map") {
    World world;
    const auto floor = world.game.map->tiles.add();
    floor->name = "Floor";
    world.add(Op::CopyTile, {pos, 4, 1, pos, 3}, "Floor");
    world.add(Op::CopyTile, {pos, 4, 2, pos, 3}, "Floor");
    world.add(Op::CopyTile, {pos, 4, 4, pos, 3}, "floor");  // letter case matters
    world.add(Op::CopyTile, {pos, 40, 4, pos, 3}, "Floor");
    CHECK(world.run_trigger());
    const Cell& cell = world.game.map->at(4, 3);
    CHECK(cell.bottom == floor->index);
    CHECK(cell.is(Cell::FlipBottom));
    CHECK(cell.middle == floor->index);
    CHECK(!cell.is(Cell::FlipMiddle));
    CHECK(cell.top == 0);
}

TEST_CASE("Facts and quests come and go") {
    World world;
    world.add(Op::AddFactoid, {}, "The king is dead");
    world.add(Op::AddFactoid, {}, "The queen is alive");
    world.add(Op::DestroyFactoid, {}, "KING");
    world.add(Op::AddJournalEntry, {}, "Day one|It rains");
    world.add(Op::AddQuest, {}, "Find the ring|It is lost");
    world.add(Op::AddQuest, {}, "Kill the rat|It is big");
    world.add(Op::RemoveQuest, {}, "Find the ring|done");
    CHECK(world.run_trigger());
    REQUIRE(world.game.tome.factoids.size() == 1);
    CHECK(world.game.tome.factoids[0]->text == "The queen is alive");
    REQUIRE(world.game.tome.journals.size() == 2);
    CHECK(world.game.tome.journals[0]->text == "Day one|It rains");
    CHECK(world.game.tome.journals[1]->text == "Quest|Kill the rat|It is big");
}

TEST_CASE("A dialog with replies gives the number of the reply") {
    World world;
    world.host.reply = 1;
    world.add(Op::DialogShow, {2}, "CreatureTarget|Who are you, [CreatureNow.Name]?");
    world.add(Op::DialogReply, {}, "A friend");
    world.add(Op::DialogReply, {}, "An enemy of [CreatureTarget.Name]");
    world.add(Op::DialogAccept, {global, integer_a});
    world.add(Op::DialogHide);
    CHECK(world.run_trigger());
    CHECK(world.a() == 2);
    REQUIRE(world.host.dialogs.size() == 1);
    const Dialog& dialog = world.host.dialogs[0];
    CHECK(dialog.speaker == world.enemy);
    // The text goes out untouched, because it has to be translated before the names are put in.
    CHECK(dialog.text.text == "Who are you, [CreatureNow.Name]?");
    CHECK(dialog.text.english() == "Who are you, Borak?");
    REQUIRE(dialog.replies.size() == 2);
    CHECK(dialog.replies[1].english() == "An enemy of Goblin");
}

TEST_CASE("The player types a text, an empty one is a failure") {
    World world;
    world.host.text = "silver";
    world.add(Op::DialogShow, {3}, "DM|What is the word?");
    world.add(Op::DialogAcceptText, {global, text_a});
    CHECK(world.run_trigger());
    CHECK(world.text_a() == "silver");
    CHECK(world.host.dialogs[0].kind == Dialog::Kind::Text);
    CHECK(world.host.dialogs[0].speaker == nullptr);

    world.host.text.clear();
    CHECK(!world.run_trigger());
}

TEST_CASE("Other kinds of dialogs") {
    World world;
    world.add(Op::DialogShow, {0}, "Goblin|Hello");
    world.add(Op::DialogShow, {1}, "Goblin|Psst!");
    world.add(Op::DialogShow, {4}, "|A line");
    world.add(Op::DialogDice, {global, integer_a, 7}, "CreatureNow|Roll");  // 3d6
    world.add(Op::CutScene, {1}, "The end|castle.bmp");
    CHECK(world.run_trigger());
    REQUIRE(world.host.dialogs.size() == 3);
    CHECK(world.host.dialogs[0].speaker == world.enemy);
    REQUIRE(world.host.brief.size() == 1);
    CHECK(world.host.brief[0].second.english() == "Psst!");
    REQUIRE(world.host.lines.size() == 1);
    CHECK(world.host.lines[0].english() == "A line");
    CHECK(world.host.dialogs[1].buttons == std::vector{Button::Roll});
    CHECK(world.host.dialogs[2].kind == Dialog::Kind::Dice);
    const auto& dice = world.host.dialogs[2].dice;
    REQUIRE(dice.size() == 3);
    CHECK(world.a() == dice[0] + dice[1] + dice[2]);
    REQUIRE(world.host.scenes.size() == 1);
    CHECK(world.host.scenes[0].style == Scene::Style::PictureRight);
    CHECK(world.host.scenes[0].text.english() == "The end");
    CHECK(world.host.scenes[0].picture == "castle.bmp");
}

TEST_CASE("TargetCreature and TargetItem let the player choose, a refusal stops the script") {
    World world;
    world.host.creature = [](const auto& list) { return list.back(); };
    world.add(Op::TargetCreature, {3, 1, 0, pos, 11});  // CreatureTarget in the party
    CHECK(world.run_trigger());
    REQUIRE(world.host.creature_choices.size() == 1);
    CHECK(world.host.creature_choices[0].size() == 2);
    CHECK(world.game.globals.creature_target == world.friend_);

    world.host.creature = [](const auto&) { return nullptr; };
    world.add(Op::Let, {global, integer_a, 0, pos, 1});
    CHECK(!world.run_trigger());
    CHECK(world.a() == 0);

    World items;
    items.hero->items.add()->name = "Rope";
    items.add(Op::TargetItem, {0});
    items.add(Op::Let, {global, text_a, 0, ItemContext + 1, 52});
    CHECK(items.run_trigger());
    CHECK(items.text_a() == "Rope");
}

TEST_CASE("TargetEncounter and TargetTile find a place") {
    World world;
    world.game.area = std::make_shared<Area>();
    world.game.area->plot = std::make_shared<Plot>();
    const auto map = world.game.area->plot->maps.add();
    map->encounters.add()->name = "Old Tower";
    world.add(Op::TargetEncounter, {}, "Old*");
    world.add(Op::Let, {global, text_a, 0, EncounterContext + 4, 9});
    world.add(Op::TargetTile, {pos, 5, 0, pos, 6});
    world.add(Op::Let, {global, integer_a, 0, local, 4});
    world.add(Op::TargetTile, {pos, 50, 0, pos, 6});
    world.add(Op::Let, {global, integer_b, 0, local, 4});
    CHECK(!world.run_trigger());
    CHECK(world.text_a() == "Old Tower");
    CHECK(world.a() == 0);
    CHECK(world.b() == 1);

    World nothing;
    nothing.add(Op::TargetEncounter, {}, "old*");
    CHECK(!nothing.run_trigger());
}

TEST_CASE("The statements of 2.6.4") {
    World world;
    world.game.rules = community_rules();
    world.game.area = std::make_shared<Area>();
    world.game.area->plot = std::make_shared<Plot>();
    world.game.area->plot->maps.add();
    const auto map = world.game.area->plot->maps.add();
    map->encounters.add();
    map->encounters.add()->name = "Old Tower";
    const auto area = world.game.tome.areas.add();
    area->plot = world.game.area->plot;
    world.game.area = area;
    constexpr int in_tile = TileContext + 4, map_x = 4;
    world.add(Op::TargetEncounterInArea, {0, 1, 1});  // the second one on the second map
    world.add(Op::Let, {global, text_a, 0, EncounterContext + 4, 9});
    world.add(Op::TargetTile, {pos, 5, 0, pos, 6});
    world.add(Op::Let, {global, integer_a, 0, in_tile, map_x});
    CHECK(world.run_trigger());
    CHECK(world.text_a() == "Old Tower");

    World nowhere;
    nowhere.game.rules = community_rules();
    nowhere.add(Op::TargetEncounterInArea, {0, 1, 1});
    CHECK(!nowhere.run_trigger());

    World talk;
    const auto first = talk.enemy->conversations.add();
    first->topics.add()->say = "Who are you?";
    first->topics.add()->say = "Goodbye.";
    const auto second = talk.enemy->conversations.add();
    second->topics.add()->say = "Where is the key?";
    talk.enemy->current_conversation = first->index;
    talk.add(Op::RemoveTopic, {}, "Who are");
    CHECK(talk.run_trigger());
    REQUIRE(first->topics.size() == 1);
    CHECK(first->topics[0]->say == "Goodbye.");
    CHECK(second->topics.size() == 1);
}

TEST_CASE("TargetEncounter knows who will live on a map that is not made up yet") {
    World world;
    world.game.area = std::make_shared<Area>();
    world.game.area->plot = std::make_shared<Plot>();
    const auto map = world.game.area->plot->maps.add();
    const auto trolls = map->themes.add()->encounters.add();
    trolls->name = "Trolls";
    trolls->set_active(false);
    world.add(Op::TargetEncounter, {}, "Trolls");
    world.add(Op::Let, {EncounterContext + 4, 20, 0, global, 1});  // IsActive = True

    CHECK(!world.run_trigger());  // everything on this map has its place already
    CHECK(!trolls->is_active());
    map->generate = Map::UponEntry;
    CHECK(world.run_trigger());
    CHECK(trolls->is_active());

    // Those who are there already go first.
    trolls->set_active(false);
    const auto others = world.game.area->plot->maps.add()->encounters.add();
    others->name = "Trolls";
    others->set_active(false);
    CHECK(world.run_trigger());
    CHECK(!trolls->is_active());
    CHECK(others->is_active());
}

TEST_CASE("RandomizeEncounter and RandomTheme call new inhabitants") {
    World world;
    Map& map = *world.game.map;
    const auto theme = map.themes.add();
    theme->name = "Wild beasts";
    theme->creatures.add()->name = "Wolf";
    for (const char* name : {"Forest", "Old forest", "River"}) {
        const auto encounter = map.encounters.add();
        encounter->name = name;
        encounter->parent_theme = theme->index;
        encounter->regen_flags = Encounter::RegenCreatures;
    }
    theme->style = 0xC;  // so many points that there is always somebody
    world.add(Op::RandomizeEncounter, {}, "FOREST");
    CHECK(world.run_trigger());
    const auto count = [&](const char* name) {
        for (const auto& encounter : map.encounters) {
            if (encounter->name == name) {
                return encounter->creatures.size();
            }
        }
        return std::size_t{99};
    };
    CHECK(count("Forest") > 0);
    CHECK(count("Old forest") > 0);
    CHECK(count("River") == 0);

    theme->coverage = 3;
    theme->encounters.add()->name = "Cave";
    world.trigger->statements.clear();
    world.add(Op::RandomTheme, {}, "beasts");
    CHECK(world.run_trigger());
    CHECK(count("Cave") == 0);
    CHECK(count("Forest") == 99);
}

TEST_CASE("AwardExperience shares the points among the party") {
    World world;
    world.a() = 100;
    world.add(Op::AwardExperience, {0, 0, 0, 0, 0, global, integer_a});
    CHECK(world.run_trigger());
    CHECK(world.hero->experience > 0);
    CHECK(world.hero->experience == world.friend_->experience);
    CHECK(!world.host.dialogs.empty());
}

TEST_CASE("Sounds, music and videos go to the screen") {
    World world;
    world.add(Op::PlaySound, {1}, "growl");
    world.add(Op::PlayMusic, {}, "theme.mid");
    world.add(Op::PlayVideo, {}, "intro.avi");
    CHECK(world.run_trigger());
    CHECK(world.host.sounds == std::vector<std::string>{"growl"});
    CHECK(world.host.music == std::vector<std::string>{"theme.mid"});
    CHECK(world.host.videos == std::vector<std::string>{"intro.avi"});
}

TEST_CASE("Real time goes on while the game waits for the player") {
    World world;
    Game& game = world.game;
    const ItemPtr sword = game.active->items.add();
    sword->name = "Sword";
    sword->set_ready(true);
    // Everybody writes down whom the event means.
    const auto listen = [](Collection<Trigger>& triggers, char number) {
        Trigger& trigger = *triggers.add();
        trigger.type = static_cast<int>(Event::OnRealTime);
        const auto add = [&](const std::string& line) {
            const Parsed parsed = parse({.trigger = &trigger}, line);
            REQUIRE_FALSE(parsed.mistake);
            trigger.statements.push_back(parsed.statement);
        };
        add(std::format("Put Global.Integer{0} + 1 Into Global.Integer{0}", number));
        add("Put CreatureNow.Name + ItemNow.Name Into Global.TextA");
    };
    listen(game.tome.triggers, 'A');
    listen(world.encounter->triggers, 'B');
    listen(world.hero->triggers, 'C');
    listen(world.friend_->triggers, 'C');  // it does not act now
    const auto wait = [&](int tenths) {
        for (int i = 0; i < tenths; ++i) {
            run(pass_real_time(game));
        }
    };
    wait(10);
    CHECK(game.globals.integers == std::array{10, 10, 10});
    CHECK(game.globals.texts[0] == "Borak Sword");
    CHECK(game.globals.ticks == 10);
    CHECK(game.real_time.seconds == 1);

    game.tome.triggers.clear();
    world.encounter->triggers.clear();
    world.hero->triggers.clear();
    wait(589);
    CHECK(game.real_time.seconds == 59);
    CHECK(game.real_time.minutes == 0);
    wait(1);
    CHECK(game.real_time.seconds == 1);
    CHECK(game.real_time.minutes == 1);
    game.real_time = {.tenths = 9, .seconds = 59, .minutes = 59, .hours = 23, .days = 2};
    wait(1);
    CHECK(game.real_time.seconds == 1);
    CHECK(game.real_time.minutes == 1);
    CHECK(game.real_time.hours == 1);
    CHECK(game.real_time.days == 3);
    game.globals.ticks = 9999;
    wait(1);
    CHECK(game.globals.ticks == 0);
}

TEST_CASE("The author of a tome sees what a script has done") {
    World world;
    world.add(Op::Let, {global, integer_a, 0, pos, 7});
    world.add(Op::If, {global, integer_a, less, pos, 5});
    world.add(Op::DialogHide);
    world.add(Op::EndIf);
    world.add(Op::CopyText, {global, text_a}, "[CreatureNow.Name] \"the Brave\"");
    CHECK(world.run_trigger());
    CHECK(world.host.traces.empty());

    world.game.options.trace = true;
    CHECK(world.run_trigger());
    REQUIRE(world.host.traces.size() == 1);
    CHECK(world.host.traces[0].first == "<None> * Test");
    CHECK(world.host.traces[0].second ==
          std::vector<std::string>{
              "EncounterNow: Gate, EncounterTarget: Gate",
              "CreatureNow: Borak, CreatureTarget: Goblin", "ItemNow: Torch, ItemTarget: Item",
              "Let Global.IntegerA = 7 -> 7", "If Global.IntegerA < 5 -> no", "EndIf",
              "CopyText \"[CreatureNow.Name] \"\"the Brave\"\"\" Into Global.TextA -> "
              "Borak \"the Brave\""});
}

TEST_CASE("Damaged scripts do no harm") {
    vb::Random random(7);
    for (int i = 0; i < 400; ++i) {
        World world;
        world.game.area = std::make_shared<Area>();
        world.game.area->plot = std::make_shared<Plot>();
        world.game.area->plot->maps.add_as_is(world.game.map);
        world.trigger->creatures.add()->name = "Wolf";
        world.trigger->items.add()->name = "Sword";
        const auto nested = world.trigger->triggers.add();
        for (int j = 0; j < 40; ++j) {
            Statement statement;
            statement.kind = random.below(75);
            for (int& parameter : statement.b) {
                parameter = random.below(random.below(4) == 0 ? 256 : 33);
            }
            statement.text = random.below(2) == 0 ? "[CreatureNow.Name]|x" : "|";
            (j < 30 ? *world.trigger : *nested).statements.push_back(statement);
        }
        world.run_trigger();
    }
}
