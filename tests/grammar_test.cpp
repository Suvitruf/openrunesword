#include <doctest/doctest.h>

#include <algorithm>
#include <initializer_list>
#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "core/script/grammar.h"
#include "core/script/variables.h"

using namespace ors::core;
using namespace ors::core::script;

namespace {

/// A tome with two areas. The script has things of its own.
struct Place {
    Tome tome;
    std::shared_ptr<Area> area = tome.areas.add();
    std::shared_ptr<Map> map;
    Trigger trigger;

    Place() {
        area->name = "Village";
        area->plot = std::make_shared<Plot>();
        area->plot->maps.add()->name = "Market";
        map = area->plot->maps.add();
        map->name = "Old Mill";
        map->encounters.add()->name = "Gate";
        map->encounters.add()->name = "Cellar";
        const auto forest = tome.areas.add();
        forest->name = "Forest";
        forest->plot = std::make_shared<Plot>();
        trigger.creatures.add()->name = "Wolf";
        trigger.creatures.add()->name = "Wolf";
        trigger.items.add()->name = "Rope";
        trigger.items.add()->name = "\"Long\" Bow";
        trigger.triggers.add()->name = "Wake up";
    }

    Scope scope() const { return {&trigger, area.get(), &tome}; }

    std::string words(Op op, std::initializer_list<int> bytes, std::string text = {}) const {
        Statement statement;
        statement.kind = static_cast<int>(op);
        std::ranges::copy(bytes, statement.b.begin());
        statement.text = std::move(text);
        return to_text(scope(), statement);
    }

    /// A line after reading and writing it.
    std::string again(std::string_view line) const {
        const Parsed parsed = parse(scope(), line);
        return parsed.mistake ? "mistake: " + parsed.mistake->found
                              : to_text(scope(), parsed.statement);
    }

    std::optional<Mistake> mistake(std::string_view line) const {
        return parse(scope(), line).mistake;
    }
};

}  // namespace

TEST_CASE("Statements in words") {
    const Place place;
    constexpr int local = LocalContext;
    constexpr int pos = PositiveContext;
    CHECK(place.words(Op::ForEach, {3, 0}) == "ForEach ItemA In EncounterNow");
    CHECK(place.words(Op::ForEach, {0, 10}) == "ForEach CreatureA In Party");
    CHECK(place.words(Op::Destroy, {12, 20}) == "Destroy ItemTarget In CreatureTarget");
    CHECK(place.words(Op::Set, {10, 4}) == "Set ItemNow = ItemTarget");
    CHECK(place.words(Op::CopyItem, {1, 5}) == "CopyItem \"Rope\" Into EncounterNow");
    CHECK(place.words(Op::CopyItem, {0, 19}) == "CopyItem \"None\" Into TriggerTarget");
    CHECK(place.words(Op::CopyTrigger, {3, 15}) == "CopyTrigger #3 Into Party");
    CHECK(place.words(Op::Runes, {5, 20, 0, 0, 0, 0, 3}) == "Runes (Fire, Eternium) FailSave");
    CHECK(place.words(Op::TargetCreature, {3, 1, 1, pos, 6}) ==
          "TargetCreature CreatureTarget In Party Within 6 Dead");
    CHECK(place.words(Op::DialogDice, {local, 5, 25}, "Fate|Roll!") ==
          "DialogDice \"Fate\" 1d20 Says \"Roll!\" Into Local.IntegerA");
    CHECK(place.words(Op::MoveItem, {1, 2, 1, 19}) ==
          "MoveItem ItemA From CreatureB To TriggerTarget Copy");
    CHECK(place.words(Op::PlaySFX, {1, 3, 0, 8}, "fire.bmp") ==
          "PlaySFX \"fire.bmp\" As Center BurstThere Fast Frames 8");
    CHECK(place.words(Op::CombatRollDamage, {DiceContext, 1, 1, 0, 0, 4}) ==
          "CombatRollDamage Fire Damaged 2d4 Check");
    CHECK(place.words(Op::MoveParty, {pos, 3, 0, NegativeContext, 4, 2}) ==
          "MoveParty To \"Old Mill\" At (3, -4)");
    CHECK(place.words(Op::MovePartyMapName, {pos, 3, 2, pos, 4}, "Glade") ==
          "MovePartyMapName To \"Glade\" \"Forest\" At (3, 4)");
    CHECK(place.words(Op::TargetEncounterInArea, {0, 1, 1}) ==
          "TargetEncounterInArea \"Village\" Map \"Old Mill\" Named \"Cellar\"");
    CHECK(place.words(Op::Comment, {}, "What now?") == "' What now?");
    CHECK(place.words(static_cast<Op>(80), {}) == "Statement 80");
}

TEST_CASE("Statements of the old manuals can be read") {
    const Place place;
    // As in the manuals of the original: letter case and zeros do not matter.
    CHECK(place.again("If CreatureNow.Health < CreatureNow.HealthMax") ==
          "If CreatureNow.Health < CreatureNow.HealthMax");
    CHECK(place.again("let local.integera = pos.5") == "Let Local.IntegerA = 5");
    CHECK(place.again("Put Dice.2d6+1 + Neg.3 Into Global.IntegerB") ==
          "Put 2d6+1 + -3 Into Global.IntegerB");
    CHECK(place.again("  Put   Random.100 -  -3  Into Local.IntegerA ") ==
          "Put Random.100 - -3 Into Local.IntegerA");
    CHECK(place.again("PlaySFX \"fire.bmp\" As Head Fling Slow Frames 08") ==
          "PlaySFX \"fire.bmp\" As Head Fling Slow Frames 8");
    CHECK(place.again("CopyTile \"Pit\" Level Bottom At (Tome.MapX,Pos.7)") ==
          "CopyTile \"Pit\" Level Bottom At (Tome.MapX, 7)");
    CHECK(place.again("QueRunes (Blood,Bile ,  Man) Check") == "QueRunes (Blood, Bile, Man) Check");
    CHECK(place.again("Runes (Blood)") == "Runes (Blood)");
    CHECK(place.again("Exit trigger") == "Exit Trigger");
    CHECK(place.again("MoveCreature CreatureA From EncounterNow To Party") ==
          "MoveCreature CreatureA From EncounterNow To Party");
    CHECK(place.again("IfText CreatureNow.Name Like \"wolf\"") ==
          "IfText CreatureNow.Name Like \"wolf\"");
    CHECK(place.again("Let CreatureNow.27 = 1") == "Let CreatureNow.27 = 1");
    CHECK(place.again("'nothing") == "' nothing");
    CHECK(place.again("") == "");
    CHECK(place.again("   ") == "");
}

TEST_CASE("Texts in a line keep everything") {
    const Place place;
    for (const char* text :
         {"", "\"Go!\", he says.", "\"", "two\r\nlines", "C:\\new\\tome\\", "\\\"", "  spaces  ",
          "a|b", "Кто там?", "\\\\", "100% (sure), really"}) {
        CAPTURE(text);
        for (const Op op : {Op::DialogReply, Op::Comment}) {
            const Parsed parsed = parse(place.scope(), place.words(op, {}, text));
            CHECK(!parsed.mistake);
            CHECK(parsed.statement.op() == op);
            CHECK(parsed.statement.text == text);
        }
    }
    CHECK(place.words(Op::DialogReply, {}, "\"Go!\", he\r\nsays.") ==
          "DialogReply \"\"\"Go!\"\", he\\nsays.\"");
    const Parsed said = parse(place.scope(), "DialogShow \"DM\" Normal Says \"Well... \"");
    CHECK(said.statement.text == "DM|Well... ");
}

TEST_CASE("Names that occur twice keep their numbers") {
    const Place place;
    CHECK(place.words(Op::CopyCreature, {1, 0}) == "CopyCreature \"Wolf\" Into EncounterNow");
    CHECK(place.words(Op::CopyCreature, {2, 0}) == "CopyCreature \"Wolf\"#2 Into EncounterNow");
    CHECK(place.words(Op::CopyItem, {2, 0}) == "CopyItem \"\"\"Long\"\" Bow\" Into CreatureNow");
    for (const int number : {0, 1, 2, 3, 200}) {
        const std::string line = place.words(Op::CopyCreature, {number, 5});
        CAPTURE(line);
        const Parsed parsed = parse(place.scope(), line);
        CHECK(!parsed.mistake);
        CHECK(parsed.statement.b[0] == number);
    }
    CHECK(place.again("ExecTrigger \"wake UP\"") == "ExecTrigger \"Wake up\"");
}

TEST_CASE("Mistakes are found where they are") {
    using Kind = Mistake::Kind;
    const Place place;
    const auto check = [&](std::string_view line, Kind kind, std::string_view found,
                           std::size_t at) {
        CAPTURE(line);
        const auto mistake = place.mistake(line);
        REQUIRE(mistake);
        CHECK(static_cast<int>(mistake->kind) == static_cast<int>(kind));
        CHECK(mistake->found == found);
        CHECK(mistake->at == at);
    };
    check("Iff Local.IntegerA = 1", Kind::UnknownStatement, "Iff", 0);
    check("If CreatureNo.Health = 1", Kind::UnknownObject, "CreatureNo", 3);
    check("If CreatureNow.Helth = 1", Kind::UnknownProperty, "Helth", 3);
    check("Let Tome.PartyCount = 1", Kind::ReadOnly, "Tome.PartyCount", 4);
    check("If CreatureNow.Health is 1", Kind::UnknownOperation, "is", 22);
    check("Exit Script", Kind::UnknownChoice, "Script", 5);
    check("CopyItem \"Rop\" Into EncounterNow", Kind::UnknownChoice, "Rop", 9);
    check("Let Local.IntegerA = 256", Kind::TooLarge, "256", 21);
    check("If CreatureNow.Name = \"Borak\"", Kind::VariableExpected, "\"Borak\"", 22);
    check("Put 1 + 2 In Local.ByteA", Kind::WordExpected, "In", 10);
    check("DialogReply Yes", Kind::TextExpected, "Yes", 12);
    check("DialogReply \"Yes", Kind::TextNotClosed, "\"Yes", 12);
    check("TargetTile At 1, 2", Kind::ParenthesisExpected, "1,", 14);
    check("TargetTile At (1, 2", Kind::ParenthesisNotClosed, "", 19);
    check("DialogShow \"A|B\" Normal Says \"C\"", Kind::BarInText, "", 11);
    check("Next one", Kind::TooLong, "one", 5);
    check("Let Local.IntegerA =", Kind::TooShort, "", 20);
    check("CopyItem \"None\" Into EncounterNow From Party", Kind::TooLong, "From Party", 34);
    check("Runes (Fire, Ice, Air)", Kind::UnknownChoice, "Ice", 13);
    check("MoveParty To \"Nowhere\" At (Tome.MapZ, 5) now", Kind::UnknownChoice, "Nowhere", 13);
    CHECK(place.mistake("Put 1 + 2")->expected == "Into");
    CHECK_FALSE(place.mistake("Let Tome.MoveToX = 1"));
}

TEST_CASE("A name that does not exist does not spoil the rest of the line") {
    const Place place;
    const auto read = [&](std::string_view line) {
        const Parsed parsed = parse(place.scope(), line);
        CHECK(parsed.mistake);
        return parsed.statement;
    };
    const Statement move = read("MoveParty To \"Nowhere\" At (Tome.MapX, 5)");
    CHECK(move.b[5] == unknown_code);
    CHECK(name_of({move.b[0], move.b[1]}) == "Tome.MapX");
    CHECK(name_of({move.b[3], move.b[4]}) == "5");
    const Statement put = read("Put CreatureNow.Helth + 5 Into Local.IntegerB");
    CHECK(context_name(put.b[0]) == "CreatureNow");
    CHECK(put.b[1] == unknown_code);
    CHECK(name_of({put.b[3], put.b[4]}) == "5");
    CHECK(name_of({put.b[5], put.b[6]}) == "Local.IntegerB");
    const Statement half = read("If Local.IntegerA");
    CHECK(half.b[2] == unknown_code);
    CHECK(half.b[3] == unknown_code);
    const Statement runes = read("Runes (Fire, Ice, Air) Fail");
    CHECK(runes.b[0] > 0);
    CHECK(runes.b[1] == 0);
    CHECK(runes.b[2] > 0);
    CHECK(runes.b[6] == 1);
}

TEST_CASE("A line that is not finished tells what could come next") {
    const Place place;
    const auto look = [&](std::string_view line) { return suggest(place.scope(), line); };
    /// What comes behind this word, "no" if nobody suggests it.
    const auto after = [&](std::string_view line, std::string_view name) {
        CAPTURE(line);
        for (const Suggestions::Word& word : look(line).words) {
            if (word.name == name) {
                return word.after;
            }
        }
        return std::string("no");
    };

    CHECK(look("").from == 0);
    CHECK(after("  Mo", "MoveParty") == " To ");
    CHECK(look("  Mo").from == 2);
    CHECK(after("", "PlaySound") == " \"");
    CHECK(after("", "Runes") == " (");
    CHECK(after("", "EndIf").empty());
    CHECK(after("", "CombatAttack") == "no");  // too old

    CHECK(look("Let ").words.front().name == "Local");
    CHECK(after("Let ", "CreatureNow") == ".");
    CHECK(after("Let ", "Random") == "no");
    CHECK(after("If ", "Random") == ".");
    CHECK(after("If ", "Dice") == "no");
    CHECK(look("Let CreatureNow.He").from == 16);
    CHECK(after("Let CreatureNow.", "Health") == " = ");
    CHECK(after("Let CreatureNow.", "IsSpellCaster") == "no");
    CHECK(after("Let Local.ByteA = CreatureNow.", "IsSpellCaster").empty());
    CHECK(look("Let Local.ByteA = 2d").words.size() == look("If ").words.size());

    CHECK(after("Put 1 ", "+") == " ");
    CHECK(after("Put 1 + 2 ", "Into") == " ");
    CHECK(look("Put 1 + 2 In").from == 10);
    CHECK(after("CopyCreature ", "\"Wolf\"#2") == " Into ");
    CHECK(look("CopyCreature \"Wo").from == 13);
    CHECK(after("CopyCreature \"Wo", "\"Wolf\"") == " Into ");
    CHECK(after("MoveItem ItemA From CreatureNow To ItemA ", "Copy").empty());
    CHECK(after("Runes (Fi", "Fire").empty());
    CHECK(look("Runes (Air, Fi").from == 12);
    CHECK(after("Runes (Air) ", "FailSave").empty());

    CHECK(after("TargetTile At ", "(").empty());
    CHECK(after("TargetTile At (", "Tome") == ".");
    CHECK(after("TargetTile At (Tome.Ma", "MapX") == ", ");
    CHECK(after("TargetTile At (Tome.MapX, ", "Tome") == ".");
    CHECK(after("TargetTile At (Tome.MapX, Tome.Ma", "MapY") == ")");
    CHECK(look("TargetTile At (Tome.MapX, Tome.Ma").from == 31);

    const Suggestions sound = look("PlaySound \"dra");
    CHECK(sound.subject == Subject::Sound);
    CHECK(sound.from == 10);
    CHECK(sound.after.empty());
    CHECK(after("PlaySound \"dragon.wav\" ", "Pause").empty());
    const Suggestions picture = look("CutScene \"Dawn\" Picture ");
    CHECK(picture.subject == Subject::Picture);
    CHECK(picture.after == " As ");
    CHECK(picture.statement.op() == Op::CutScene);

    // Here nobody can help.
    for (const char* line : {"PlaySound \"dragon.wav\"", "Iff ", "' Let ", "Let Tome.PartyCount ! ",
                             "Next ", "If Dice.", "If Nobody."}) {
        CAPTURE(line);
        CHECK(look(line).words.empty());
        CHECK_FALSE(look(line).subject);
    }
}

TEST_CASE("Texts with two parts") {
    Statement statement;
    statement.kind = static_cast<int>(Op::DialogShow);
    const Syntax& syntax = *syntax_of(statement.kind);
    const Piece& speaker = syntax.parts().front();
    const Piece& words = syntax.parts().back();
    put_text_at(statement, words, "Go away!");
    CHECK(statement.text == "|Go away!");
    put_text_at(statement, speaker, "D|M");
    CHECK(statement.text == "DM|Go away!");
    CHECK(text_at(statement, speaker) == "DM");
    CHECK(text_at(statement, words) == "Go away!");

    statement.kind = static_cast<int>(Op::DialogReply);
    const Piece& reply = syntax_of(statement.kind)->parts().front();
    put_text_at(statement, reply, "Yes|No");
    CHECK(statement.text == "Yes|No");
    CHECK(text_at(statement, reply) == "Yes|No");
}

TEST_CASE("Every variable has one name") {
    for (int context = TomeContext; context <= RandomContext; ++context) {
        const std::string name = context_name(context);
        CAPTURE(name);
        CHECK(find_context(name) == context);
        const auto variables = variables_of(context);
        CHECK(!variables.empty());
        for (const NamedVariable& variable : variables) {
            CAPTURE(variable.name);
            CHECK(find_variable_number(context, variable.name) == variable.number);
        }
        for (int number = 0; number < 256; ++number) {
            Statement statement;
            statement.kind = static_cast<int>(Op::Label);
            statement.b[0] = context;
            statement.b[1] = number;
            const Parsed parsed = parse({}, to_text({}, statement));
            CHECK(!parsed.mistake);
            CHECK(parsed.statement.b == statement.b);
        }
    }
    CHECK(context_name(33).empty());
    CHECK(find_context("Creature") < 0);
}

TEST_CASE("What a loop finds decides where it can look") {
    const Syntax& loop = *syntax_of(static_cast<int>(Op::ForEach));
    const auto places = [&](int element) {
        Statement statement;
        statement.kind = static_cast<int>(Op::ForEach);
        statement.b[0] = element;
        std::vector<std::string> names;
        for (const Choice& choice : choices({}, statement, loop.parts()[2])) {
            names.push_back(choice.name);
        }
        return names;
    };
    const auto has = [&](int element, std::string_view name) {
        const auto names = places(element);
        return std::ranges::find(names, name) != names.end();
    };
    CHECK(has(0, "Party"));
    CHECK_FALSE(has(0, "CreatureNow"));
    CHECK_FALSE(has(3, "Party"));
    CHECK(has(3, "CreatureNow"));
    CHECK(has(6, "Party"));
    CHECK(has(6, "ItemTarget"));
}
