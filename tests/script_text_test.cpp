// The script of a trigger as a text: what the author writes, what the trigger gets, and what looks
// wrong.
#include <doctest/doctest.h>

#include <algorithm>
#include <cstddef>
#include <initializer_list>
#include <memory>
#include <string>
#include <string_view>
#include <type_traits>
#include <vector>

#include "core/game/tomes.h"
#include "core/model/children.h"
#include "core/model/model.h"
#include "core/script/grammar.h"
#include "creator/document.h"
#include "creator/script_names.h"
#include "creator/script_text.h"
#include "data_files.h"

namespace core = ors::core;
using namespace ors::creator;
using namespace ors::tests;

using core::Op;
using core::script::Suggestions;

namespace {

/// A trigger with a wolf inside, and its text.
struct Script {
    core::Trigger trigger;
    ScriptText text;

    Script() { trigger.creatures.add()->name = "Wolf"; }
    explicit Script(std::string_view lines) : Script() { write(lines); }

    ScriptText::Scope scope() const { return {.trigger = &trigger}; }
    void write(std::string_view lines) {
        text.write(scope(), lines);
        trigger.statements = text.statements();
    }
    /// Closes the window of the script and opens it again.
    void reopen() {
        text = {};
        text.read(scope(), trigger.statements);
    }
    const ScriptLine& line(std::size_t number) const { return text.lines()[number]; }
};

}  // namespace

TEST_CASE("The text shows what is inside of what") {
    Script script(
        "forEach creatureA in party\n"
        "if creatureA.Health<1\n"
        "And CreatureA.IsFriendly = 1\n"
        "Select Local.ByteA\n"
        "Case 1\n"
        "' nobody\n"
        "\n"
        "Case 2\n"
        "Exit Loop\n"
        "EndSelect\n"
        "Else\n"
        "Let Local.ByteA = 2\n"
        "EndIf\n"
        "Next");
    script.reopen();
    CHECK(script.text.text() ==
          "ForEach CreatureA In Party\n"
          "  If CreatureA.Health < 1\n"
          "  And CreatureA.IsFriendly = 1\n"
          "    Select Local.ByteA\n"
          "      Case 1\n"
          "        ' nobody\n"
          "\n"
          "      Case 2\n"
          "        Exit Loop\n"
          "    EndSelect\n"
          "  Else\n"
          "    Let Local.ByteA = 2\n"
          "  EndIf\n"
          "Next");
    for (const ScriptLine& line : script.text.lines()) {
        CAPTURE(line.text);
        CHECK_FALSE(line.mistake);
        CHECK_FALSE(line.flaw);
    }
    CHECK(script.text.begin_of(2) == 53);
    CHECK(script.text.line_at(0) == 0);
    CHECK(script.text.line_at(52) == 1);
    CHECK(script.text.line_at(53) == 2);
    CHECK(script.text.line_at(10000) == 13);
}

TEST_CASE("Lines that stay the same keep their statements") {
    Script script("Exit Loop\nExit Trigger\nExit Abort");
    for (core::Statement& statement : script.trigger.statements) {
        statement.b[5] = 77;  // left over from something else, it has no words
    }
    script.reopen();
    CHECK(same_statements(script.text.statements(), script.trigger.statements));

    script.write("Exit Loop\nExit Trigger\nDialogHide\nExit Abort");
    REQUIRE(script.trigger.statements.size() == 4);
    CHECK(script.trigger.statements[1].b[5] == 77);
    CHECK(script.trigger.statements[2].op() == Op::DialogHide);
    CHECK(script.trigger.statements[3].b[5] == 77);
    CHECK(script.trigger.statements[3].index == 4);

    script.write("Exit Loop\nDialogHide\nExit Abort");
    REQUIRE(script.trigger.statements.size() == 3);
    CHECK(script.trigger.statements[0].b[5] == 77);
    CHECK(script.trigger.statements[2].b[5] == 77);

    script.write("Exit Loop\nDialogHide\nExit Trigger");
    CHECK(script.trigger.statements[2].b[5] == 0);
    CHECK(script.trigger.statements[2].b[0] == 0);
}

TEST_CASE("Empty lines are kept, but not at the end") {
    Script script("\nDialogHide\n\n  \nMapRefresh\n\n\n");
    CHECK(script.text.lines().size() == 8);
    REQUIRE(script.trigger.statements.size() == 5);
    CHECK(script.trigger.statements[0].op() == Op::None);
    CHECK(script.trigger.statements[3].op() == Op::None);
    script.reopen();
    CHECK(script.text.text() == "\nDialogHide\n\n\nMapRefresh");

    script.write("");
    CHECK(script.trigger.statements.empty());
    CHECK(script.text.lines().size() == 1);
    script.reopen();
    CHECK(script.text.text().empty());
    CHECK(script.text.line_at(0) == 0);
}

TEST_CASE("A line that is not finished waits as a comment") {
    Script script("If Local.ByteA = 1\n  copycreature \"Bear\" into encounternow \nEndIf");
    CHECK(script.line(1).is_broken());
    CHECK(script.line(1).mistake->found == "Bear");
    REQUIRE(script.trigger.statements.size() == 3);
    CHECK(script.trigger.statements[1].op() == Op::Comment);
    CHECK(script.trigger.statements[1].text == "?? copycreature \"Bear\" into encounternow");
    CHECK_FALSE(script.line(0).flaw);

    script.reopen();
    CHECK(script.line(1).is_broken());
    CHECK(script.text.text() ==
          "If Local.ByteA = 1\n  copycreature \"Bear\" into encounternow\nEndIf");

    // The bear has come: now it is a statement.
    script.trigger.creatures.add()->name = "Bear";
    script.reopen();
    CHECK_FALSE(script.line(1).is_broken());
    CHECK(script.line(1).text == "  CopyCreature \"Bear\" Into EncounterNow");
    CHECK(script.text.statements()[1].op() == Op::CopyCreature);
    CHECK(script.text.statements()[1].b[0] == 2);

    // An unfinished If still belongs to its EndIf.
    script.write("If Local.ByteA =\nDialogHide\nEndIf");
    CHECK(script.line(0).is_broken());
    CHECK_FALSE(script.line(2).flaw);
    CHECK(script.line(1).depth == 1);

    // Scripts should not write there, but the statement is one.
    script.write("Let Tome.PartyCount = 1");
    CHECK(script.line(0).mistake);
    CHECK_FALSE(script.line(0).is_broken());
    CHECK(script.trigger.statements[0].op() == Op::Let);
}

TEST_CASE("What a script does not do as it looks") {
    using Kind = Flaw::Kind;
    struct Example {
        const char* script;
        std::size_t line;
        Kind kind;
        const char* word = "";
    };
    const std::string deep = [] {
        std::string script;
        for (int i = 0; i < 16; ++i) {
            script += "If 1 = 1\n";
        }
        for (int i = 0; i < 16; ++i) {
            script += "EndIf\n";
        }
        return script;
    }();
    for (const Example& example : std::initializer_list<Example>{
             {"DialogHide\nEndIf", 1, Kind::NoBeginning, "If"},
             {"Else", 0, Kind::NoBeginning, "If"},
             {"Select 1\nEndSelect\nEndSelect", 2, Kind::NoBeginning, "Select"},
             {"If 1 = 1\nCase 1\nEndIf", 1, Kind::NoBeginning, "Select"},
             {"Next", 0, Kind::NoBeginning, "ForEach"},
             {"If 1 = 1\n' or\nOr 1 = 2\nEndIf", 2, Kind::OrIsElse},
             {"IfText Tome.Name = \"a\"\nIf 1 = 1\nEndIf", 0, Kind::NoEnd, "EndIf"},
             {"Select 1\nCase 1", 0, Kind::NoEnd, "EndSelect"},
             {"While 1 = 1\nDialogHide", 0, Kind::NoEnd, "Next"},
             {"While 1 = 1\nIf 1 = 1\nNext\nEndIf", 2, Kind::NextInIf},
             {"While 1 = 1\nIf 1 = 1\nForEach ItemA In CreatureNow\nNext\nEndIf\nNext", 2,
              Kind::LoopInIf},
             {"Label 1\nBranch 2", 1, Kind::NoLabel},
             {"CopyCreature #7 Into Party", 0, Kind::Lost},
             {"MapAnimation \"a.bmp\" Frames 2 Level Top At (1, 1)", 0, Kind::Useless},
             {deep.c_str(), 15, Kind::TooDeep}}) {
        CAPTURE(example.script);
        const Script script(example.script);
        std::size_t flaws = 0;
        for (const ScriptLine& line : script.text.lines()) {
            CAPTURE(line.text);
            CHECK_FALSE(line.is_broken());
            flaws += line.flaw ? 1 : 0;
        }
        CHECK(flaws == 1);
        REQUIRE(script.line(example.line).flaw);
        CHECK(static_cast<int>(script.line(example.line).flaw->kind) ==
              static_cast<int>(example.kind));
        CHECK(script.line(example.line).flaw->word == example.word);
    }

    // All of this is right.
    for (const char* lines :
         {"Label -1\nBranch -1", "Label Local.ByteA\nBranch 7", "Branch Local.ByteA",
          "If 1 = 1\nForEach ItemA In CreatureNow\nNext\nEndIf",
          "Select 1\nCase 1\nElse\nEndSelect", "CopyCreature \"None\" Into Party",
          "If 1 = 1\nDialogHide\nOr 1 = 2\nEndIf", "MoveParty To #3 At (1, 1)"}) {
        CAPTURE(lines);
        const Script script(lines);
        for (const ScriptLine& line : script.text.lines()) {
            CHECK_FALSE(line.is_broken());
            CHECK_FALSE(line.flaw);
        }
    }
}

TEST_CASE("Whole lines come, go and change places") {
    Script script("If 1 = 1\nDialogHide\nEndIf");
    const auto statement = [&](std::string_view line) {
        return core::script::parse(script.scope(), line).statement;
    };
    script.text.insert(script.scope(), 1, statement("MapRefresh"));
    CHECK(script.text.text() == "If 1 = 1\n  MapRefresh\n  DialogHide\nEndIf");
    script.text.lift(2);
    CHECK(script.text.text() == "If 1 = 1\n  DialogHide\n  MapRefresh\nEndIf");
    script.text.replace(script.scope(), 2, statement("Exit Trigger"));
    script.text.remove(1);
    CHECK(script.text.text() == "If 1 = 1\n  Exit Trigger\nEndIf");
    CHECK(script.text.statements().size() == 3);
    script.text.insert(script.scope(), 3, core::Statement{.kind = 0, .text = {}});
    CHECK(script.text.lines().size() == 4);
    CHECK(script.text.statements().size() == 3);
    script.text.insert(script.scope(), 100, statement("DialogHide"));
    CHECK(script.text.statements().size() == 5);

    // The rest of the script moves together with the condition.
    script.text.remove(0);
    CHECK(script.text.text() == "Exit Trigger\nEndIf\n\nDialogHide");
    CHECK(script.line(1).flaw);
    while (script.text.lines().size() > 1) {
        script.text.remove(0);
    }
    script.text.remove(0);
    CHECK(script.text.lines().size() == 1);
    CHECK(script.text.text().empty());
    CHECK(script.text.statements().empty());
}

TEST_CASE("What has just been typed becomes tidy") {
    Script script("while local.bytea<5\nput local.bytea+1 into local.bytea\nnext");
    CHECK(script.line(1).is_typed);
    CHECK(script.text.proper(script.scope(), 1) == "  Put Local.ByteA + 1 Into Local.ByteA");
    script.text.tidy(script.scope());
    CHECK_FALSE(script.line(1).is_typed);
    CHECK(script.text.text() ==
          "While Local.ByteA < 5\n  Put Local.ByteA + 1 Into Local.ByteA\nNext");
    script.write("While Local.ByteA < 5\nMapRefresh\nNext");
    CHECK(script.line(1).is_typed);
    CHECK_FALSE(script.line(2).is_typed);

    // The line where the author is keeps its words, and an empty one waits at its depth.
    script.write("If 1=1\nif 2=2\n\nendif\nEndIf");
    script.text.tidy(script.scope(), 1);
    CHECK(script.text.text() == "If 1 = 1\n  if 2=2\n\n  EndIf\nEndIf");
    script.text.tidy(script.scope(), 2);
    CHECK(script.text.text() == "If 1 = 1\n  If 2 = 2\n    \n  EndIf\nEndIf");
    CHECK(script.text.statements().size() == 5);
    CHECK(script.text.statements()[2].op() == Op::None);
}

TEST_CASE("A new statement is complete") {
    Script script;
    script.trigger.items.add()->name = "Rope";
    script.trigger.triggers.add()->name = "Curse";
    for (int kind = 1; kind < core::script::statement_kinds; ++kind) {
        const core::script::Syntax& syntax = *core::script::syntax_of(kind);
        if (syntax.retired) {
            continue;
        }
        const core::Statement statement = new_statement(script.scope(), static_cast<Op>(kind));
        const std::string line = core::script::to_text(script.scope(), statement);
        CAPTURE(line);
        CHECK(statement.kind == kind);
        const core::script::Parsed parsed = core::script::parse(script.scope(), line);
        CHECK_FALSE(parsed.mistake);
        CHECK(parsed.statement.b == statement.b);
    }
    const auto line = [&](Op op) {
        return core::script::to_text(script.scope(), new_statement(script.scope(), op));
    };
    CHECK(line(Op::If) == "If Local.ByteA = 0");
    CHECK(line(Op::CopyCreature) == "CopyCreature \"Wolf\" Into EncounterNow");
    CHECK(line(Op::ExecTrigger) == "ExecTrigger \"Curse\"");
    CHECK(line(Op::PlaySFX) == "PlaySFX \"\" As Center BurstThere Medium Frames 4");
    CHECK(line(Op::MoveParty) == "MoveParty To \"None\" At (1, 1)");
}

TEST_CASE("A script gets what it has been waiting for") {
    const auto document = Document::create([](const std::string&) { return std::nullopt; }, false);
    const Path trigger =
        *document->add({{Kind::Area, 1}, {Kind::Map, 1}}, Kind::Encounter) / Step{Kind::Trigger, 1};
    REQUIRE(document->add(owner_of(trigger), Kind::Trigger) == trigger);
    const auto script = [&] { return document->find(trigger).as<core::Trigger>(); };
    ScriptText text;
    text.write({.trigger = script().get()}, "copycreature \"Bear\" into party");
    script()->statements = text.statements();
    document->touch(trigger);
    CHECK(document->commit());
    CHECK(script()->statements[0].op() == Op::Comment);

    const Path bear = *document->add(trigger, Kind::Creature);
    CHECK(script()->statements[0].op() == Op::Comment);
    document->find(bear).as<core::Creature>()->name = "Bear";
    document->touch(bear);
    CHECK(document->commit());
    REQUIRE(script()->statements[0].op() == Op::CopyCreature);
    CHECK(script()->statements[0].b[0] == bear.back().index);
    CHECK(script()->statements[0].index == 1);
    CHECK(document->knows_everything());

    document->undo();
    CHECK(script()->statements[0].op() == Op::Comment);
    document->redo();
    CHECK(script()->statements[0].op() == Op::CopyCreature);
}

TEST_CASE("Colours of a line") {
    const auto kinds = [](std::string_view line) {
        std::string result;
        for (const Token& token : tokens_of(line)) {
            result += "SWOVNTC,"[static_cast<int>(token.kind)];
            result += line.substr(token.from, token.to - token.from);
            result += ' ';
        }
        return result;
    };
    CHECK(kinds("  Put Local.ByteA + -5 Into Local.ByteB") ==
          "SPut VLocal.ByteA ,+ N-5 WInto VLocal.ByteB ");
    CHECK(kinds("If 2d6+1 - 3<=Random.100") == "SIf N2d6+1 ,- N3 ,< ,= VRandom.100 ");
    CHECK(kinds("DialogReply \"\"\"Go!\"\" he says\"") == "SDialogReply T\"\"\"Go!\"\" he says\" ");
    CHECK(kinds("DialogReply \"never closed") == "SDialogReply T\"never closed ");
    CHECK(kinds("CopyItem \"Rope\"#2 Into ItemA") == "SCopyItem T\"Rope\" ,# N2 WInto OItemA ");
    CHECK(kinds("TargetTile At (1, Tome.MapY)") == "STargetTile WAt ,( N1 ,, VTome.MapY ,) ");
    CHECK(kinds("  ' a \"remark\"") == "C' a \"remark\" ");
    CHECK(kinds("   ").empty());
}

TEST_CASE("Suggestions follow what is typed") {
    const std::vector<Suggestions::Word> words{{"EndIf"}, {"If"}, {"IfText"}, {"ElseIf"}};
    const auto names = [&](std::string_view typed) {
        std::string result;
        for (const Suggestions::Word& word : fitting(words, typed)) {
            result += word.name + ' ';
        }
        return result;
    };
    CHECK(names("") == "EndIf If IfText ElseIf ");
    CHECK(names("i") == "If IfText EndIf ElseIf ");
    CHECK(names("el") == "ElseIf ");
    CHECK(names("IF").empty());  // it is there already
    CHECK(names("z").empty());

    const std::vector<Suggestions::Word> texts{{"\"Old sword\""}, {"\"Sword\""}};
    CHECK(fitting(texts, "\"").size() == 2);
    REQUIRE(fitting(texts, "\"sw").size() == 2);
    CHECK(fitting(texts, "\"sw")[0].name == "\"Sword\"");
    CHECK(fitting(texts, "\"o").size() == 2);
    CHECK(fitting(texts, "\"old").size() == 1);
}

TEST_CASE("Names for the texts of a script") {
    using core::script::Subject;
    const core::GameFiles files = original_files();
    const auto document = Document::open([&](const std::string& name) { return files.read(name); },
                                         "Tomes/The Hunt", "The Hunt.tom");
    REQUIRE(document);
    const auto area = document->tome()->areas[0];
    const auto map = area->plot->maps[0];
    const Path encounter{{Kind::Area, area->index},
                         {Kind::Map, map->index},
                         {Kind::Encounter, map->encounters[0]->index}};
    const Path trigger = encounter / Step{Kind::Trigger, 1};
    const auto has = [](const std::vector<std::string>& names, std::string_view name) {
        return std::ranges::find(names, name) != names.end();
    };
    const auto names = [&](Subject subject, const std::string& line = "") {
        return names_for(subject, *document, trigger, core::script::parse({}, line).statement);
    };
    CHECK(names(Subject::Words).empty());
    CHECK(names(Subject::Sound).empty());
    CHECK(has(names(Subject::Map), "Morga's Crypt"));
    CHECK(std::ranges::is_sorted(names(Subject::Map)));
    CHECK(names(Subject::Encounter).size() > 40);
    CHECK_FALSE(names(Subject::Tile).empty());
    CHECK(has(names(Subject::Name, "Find CreatureA In EncounterNow Named \"\""), "Night Howler"));
    CHECK_FALSE(has(names(Subject::Name, "Find ItemA In CreatureNow Named \"\""), "Night Howler"));

    map->encounters[0]->creatures.add()->name = "Borak";
    const std::vector<std::string> speakers = names(Subject::Speaker);
    CHECK(speakers[0] == "DM");
    CHECK(has(speakers, "Borak"));
}

namespace {

struct Count {
    int scripts = 0;
    int flaws = 0;
};

/// Every script becomes a text and comes back.
Count check_all_scripts(const core::GameFiles& files, bool community) {
    Count count;
    for (const core::TomeFile& file : core::list_tomes(files)) {
        if (core::is_community(file.folder) != community) {
            continue;
        }
        CAPTURE(file.file);
        const auto document = Document::open(
            [&](const std::string& name) { return files.read(name); }, file.folder, file.file);
        REQUIRE(document);
        const core::Area* area = nullptr;  // where the script is
        core::visit_all(*document->tome(), [&](auto& object) {
            using Class = std::remove_cvref_t<decltype(object)>;
            if constexpr (std::is_same_v<Class, core::Area>) {
                area = &object;
            }
            if constexpr (std::is_same_v<Class, core::Trigger>) {
                CAPTURE(object.name);
                const ScriptText::Scope scope{&object, area, document->tome().get()};
                ScriptText text;
                text.read(scope, object.statements);
                CHECK(same_statements(text.statements(), object.statements));
                const std::string words = text.text();
                text.write(scope, words + "\nNext");
                text.write(scope, words);
                CHECK(same_statements(text.statements(), object.statements));
                CHECK(text.text() == words);
                for (const ScriptLine& line : text.lines()) {
                    CHECK_FALSE(line.is_broken());
                    count.flaws += line.flaw ? 1 : 0;
                }
                ++count.scripts;
            }
        });
    }
    MESSAGE(count.scripts, " scripts, ", count.flaws, " flaws");
    return count;
}

}  // namespace

TEST_CASE("The scripts of all tomes stay what they are") {
    const Count count = check_all_scripts(original_files(), false);
    CHECK(count.scripts > 1000);
    CHECK(count.flaws > 0);
}

TEST_CASE("The scripts of 2.6.x stay what they are" * doctest::skip(!has_community_data())) {
    const Count count = check_all_scripts(files_of_both(), true);
    CHECK(count.scripts > 1000);
    CHECK(count.flaws > 0);
}
