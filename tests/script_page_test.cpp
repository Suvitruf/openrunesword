// The script of a trigger: the robot writes statements and chooses them from lists, and the tests
// look at the trigger.
#include <doctest/doctest.h>

#include <algorithm>
#include <format>
#include <map>
#include <string>
#include <string_view>
#include <vector>

#include "core/script/grammar.h"
#include "core/text.h"
#include "creator/script_editor.h"
#include "creator/script_names.h"
#include "creator/script_text.h"
#include "engine/storage.h"
#include "running_editor.h"

namespace core = ors::core;
using namespace ors::creator;
using namespace ors::tests;

using enum Kind;
using core::Op;
using Lines = std::vector<std::string>;

namespace {

/// A new tome with a map and an encounter. The trigger of the encounter is open, and the cursor is
/// in its script.
struct Writer : RunningEditor {
    explicit Writer(ors::l10n::Language language = ors::l10n::Language::English)
        : RunningEditor({}, {}, language) {
        const Path area{{Area, tome().areas[0]->index}};
        map = area / Step{Map, tome().areas[0]->plot->maps[0]->index};
        encounter = add(map, Encounter);
        place = add(encounter, Trigger);
        document().commit();
        desk().open(place);
        play("wait 2\nclick page.script\nclick \"script text\"");
    }

    Path add(const Path& owner, Kind kind) {
        const auto added = document().add(owner, kind);
        REQUIRE(added);
        return *added;
    }
    core::Trigger& trigger() {
        const auto found = document().find(place).as<core::Trigger>();
        REQUIRE(found);
        return *found;
    }
    /// What the file would hold, in the words of the language.
    Lines script() {
        const core::script::Scope scope = scope_of(document(), place, trigger(), 0);
        Lines lines;
        for (const core::Statement& statement : trigger().statements) {
            lines.push_back(core::script::to_text(scope, statement));
        }
        return lines;
    }
    void write(const Lines& lines) {
        for (std::size_t i = 0; i < lines.size(); ++i) {
            play((i > 0 ? "key Enter\ntype " : "type ") + lines[i]);
        }
    }
    void choose(const std::string& field, const std::string& name) {
        play("click \"" + field + "\"\nwait 2\nclick \"choice " + name + "\"");
    }

    Path map;
    Path encounter;
    Path place;
};

}  // namespace

TEST_CASE("Every statement, mistake and flaw has words in both languages") {
    for (const auto language : {ors::l10n::Language::English, ors::l10n::Language::Russian}) {
        Writer writer(language);
        const Gui& gui = writer.desk().gui;
        for (int kind = 1; kind < core::script::statement_kinds; ++kind) {
            CHECK(gui.has_text(std::format("statement.{}", kind)));
        }
        std::map<std::string, int> found;
        for (int kind = 0; kind <= static_cast<int>(core::script::Mistake::Kind::TooShort);
             ++kind) {
            ScriptLine line{.text = "x"};
            line.mistake = {static_cast<core::script::Mistake::Kind>(kind), "Wolf", "Into"};
            ++found[trouble_of(gui, line)];
        }
        for (int kind = 0; kind <= static_cast<int>(Flaw::Kind::Useless); ++kind) {
            ScriptLine line{.text = "x"};
            line.flaw = {static_cast<Flaw::Kind>(kind), "EndIf"};
            ++found[trouble_of(gui, line)];
        }
        CHECK(found.size() == 16 + 9);
        for (const auto& [words, count] : found) {
            CAPTURE(words);
            CHECK(words.size() > 10);
            CHECK_FALSE(words.starts_with("mistake."));
            CHECK_FALSE(words.starts_with("flaw."));
            CHECK(words.find('{') == std::string::npos);
        }
        CHECK(trouble_of(gui, {.text = "Next"}).empty());
    }
}

TEST_CASE("The list of statements has each of them once") {
    std::map<Op, int> found;
    for (const StatementGroup& group : statement_groups()) {
        for (const Op op : group.statements) {
            ++found[op];
        }
    }
    for (int kind = 1; kind < core::script::statement_kinds; ++kind) {
        CAPTURE(kind);
        CHECK(found[static_cast<Op>(kind)] == (core::script::syntax_of(kind)->retired ? 0 : 1));
    }
}

TEST_CASE("A script is written by hand") {
    Writer writer;
    const Lines lines{"If CreatureNow.Health < 5", R"(DialogShow "DM" Normal Says "Run!")",
                      "EndIf"};
    writer.write({"if creaturenow.health   < 5", R"(dialogshow "DM" normal says "Run!")", "endif"});
    CHECK(writer.script() == lines);
    writer.shot("script_written");
    // The last line is still being written, the others are steps of the tome.
    writer.play("key ctrl+z");
    CHECK(writer.script() == Lines{lines[0], lines[1]});
    writer.play("key ctrl+z");
    CHECK(writer.script() == Lines{lines[0]});
    writer.play("key ctrl+y\nkey ctrl+y");
    CHECK(writer.script() == lines);
    CHECK(writer.document().knows_everything());

    // A text of several lines comes from the clipboard as a whole.
    ImGui::SetClipboardText("Let Local.IntegerA = 1\r\nLet Local.IntegerB = 2");
    writer.play("key ctrl+a\nkey ctrl+v\nclick page.general");
    CHECK(writer.script() == Lines{"Let Local.IntegerA = 1", "Let Local.IntegerB = 2"});
    writer.play("key ctrl+z");
    CHECK(writer.script() == lines);
}

TEST_CASE("The first letters of a word are enough") {
    Writer writer;
    writer.play("type let\nkey Tab\ntype local\nkey Tab\ntype integera\nkey Tab\ntype 5");
    CHECK(writer.script() == Lines{"Let Local.IntegerA = 5"});
    // One step back is a word, or what a suggestion has added.
    writer.play("key ctrl+z");
    CHECK(writer.script()[0] == "' ?? Let Local.IntegerA =");
    writer.play("key ctrl+z\nkey ctrl+z\nkey ctrl+z\nkey ctrl+z\nkey ctrl+z");
    CHECK(writer.script() == Lines{"' ?? let"});
    writer.play("key ctrl+y\nkey ctrl+y\nkey ctrl+y\nkey ctrl+y\nkey ctrl+y\nkey ctrl+y");
    CHECK(writer.script() == Lines{"Let Local.IntegerA = 5"});

    // The arrows choose another one, and Enter takes it then.
    writer.play("key Enter\ntype Dialog\nwait 2\nkey DownArrow\nwait 2");
    writer.shot("script_suggestions");
    writer.play("key Enter\ntype Yes\"");
    CHECK(writer.script().back() == R"(DialogReply "Yes")");
    // So does the mouse.
    writer.play(
        "key Enter\ntype Exi\nwait 2\nclick \"suggestion Exit\"\nwait 2\n"
        "click \"suggestion Loop\"");
    CHECK(writer.script().back() == "Exit Loop");
    // Whoever writes the dot after a word all the same gets only one.
    writer.play("key Enter\ntype If Creature\nkey Tab\ntype .\ntype Health > 0");
    CHECK(writer.script().back() == "If CreatureNow.Health > 0");
    // Escape closes the list, and then it leaves the text. Nothing is lost.
    writer.play("key Enter\ntype End\nwait 2\nkey Escape\nkey Enter\ntype EndIf\nkey Escape");
    CHECK(writer.script().back() == "EndIf");
    CHECK(writer.script()[writer.script().size() - 2] == "' ?? End");
    writer.play("key Delete");  // nobody listens
    CHECK(writer.script().size() == 6);
}

TEST_CASE("Names come from the tome and from the files of the game") {
    Writer writer;
    writer.tome().areas[0]->plot->maps[0]->name = "Old Cave";
    writer.play("type PlaySound \"\nwait 2\nkey Tab");
    const std::string sound = writer.trigger().statements.at(0).text;
    CAPTURE(sound);
    const auto& sounds = writer.desk().gallery().names(core::Asset::Sound);
    CHECK(std::ranges::find(sounds, sound) != sounds.end());
    writer.play("key Enter\ntype MoveParty To Old\nwait 2\nkey Tab\ntype 1, 2)");
    CHECK(writer.script().back() == R"(MoveParty To "Old Cave" At (1, 2))");
    writer.play(
        "key Enter\ntype MovePartyMapName To \"ol\nwait 2\nkey Tab\ntype Area\nwait 2\n"
        "key Tab\ntype 3, 4)");
    CHECK(writer.trigger().statements.back().text == "Old Cave");
    CHECK(writer.trigger().statements.back().b[2] == writer.tome().areas[0]->index);
    // The rest of a name that stands there goes away.
    writer.play("click \"script 1\"\nkey Home");
    for (std::size_t i = 0; i < std::string_view("PlaySound \"").size(); ++i) {
        writer.play("key RightArrow");
    }
    writer.play("key ctrl+Space\nwait 2\nkey DownArrow\nkey Tab");
    const std::string other = writer.trigger().statements.at(0).text;
    CHECK(other != sound);
    CHECK(std::ranges::find(sounds, other) != sounds.end());
}

TEST_CASE("The author sees the film and hears the music that a line names") {
    Writer writer;
    const auto plays = [&](core::Asset kind, const char* name) {
        return writer.desk().gallery().is_playing(kind, name);
    };
    // The old name leads to the film that the port has.
    writer.write({R"(PlayVideo "chest.avi")"});
    writer.play("click text.video.play\nwait 60");
    CHECK(plays(core::Asset::Video, "chest.avi"));
    writer.shot("script_film");
    writer.play("wait 350");  // it lasts six seconds
    CHECK_FALSE(plays(core::Asset::Video, "chest.avi"));
    writer.play("click text.video.play\nwait 10\nkey Escape\nwait 2");
    CHECK_FALSE(plays(core::Asset::Video, "chest.avi"));
    writer.play("click text.video\nwait 2\npoint \"file scroll.mpg\"\nwait 2");
    writer.shot("script_films");
    writer.play("click \"file scroll.mpg\"");
    CHECK(writer.script() == Lines{R"(PlayVideo "scroll.mpg")"});

    // Nothing plays without an own file, there is no music in the data of 2004.
    writer.desk().add_file("song.ogg",
                           *ors::engine::read_asset("music/map/Temple of the Manes.ogg"));
    writer.play("click \"script text\"\nkey ctrl+a\nkey Delete\ntype PlayMusic \"song.mid\"");
    writer.play("click text.music.play\nwait 100");
    CHECK(plays(core::Asset::Music, "song.mid"));
    writer.shot("script_music");
    writer.play("click text.music.play\nwait 2");
    CHECK_FALSE(plays(core::Asset::Music, "song.mid"));
}

TEST_CASE("A script is put together from lists") {
    Writer writer;
    // A loop comes with its end, and the cursor is in the first line.
    writer.play("click script.new_line\nwait 2\ntype while\nwait 2");
    writer.shot("script_statements");
    writer.play("click \"statement While\"");
    CHECK(writer.script() == Lines{"While Local.ByteA > 0", "Next"});
    writer.choose("part 1 object", "CreatureNow");
    writer.choose("part 1 property", "Health");
    writer.choose("part 2", "<");
    writer.play("set \"part 3 property\" 25");
    CHECK(writer.script()[0] == "While CreatureNow.Health < 25");
    writer.play("set \"part 3 property\" -7");
    CHECK(writer.script()[0] == "While CreatureNow.Health < -7");
    writer.choose("part 3 object", "Random number");
    writer.play("set \"part 3 property\" 20");
    CHECK(writer.script()[0] == "While CreatureNow.Health < Random.20");
    writer.choose("part 3 object", "Dice");
    writer.play("click \"part 3 property\"\nwait 2\ntype 2d8\nkey Enter");
    CHECK(writer.script()[0] == "While CreatureNow.Health < 2d8");
    // Another object keeps the property if it has one, and so does another statement.
    writer.choose("part 1 object", "CreatureTarget");
    CHECK(writer.script()[0] == "While CreatureTarget.Health < 2d8");
    writer.play("click \"statement kind\"\nwait 2\ntype if\nwait 2\nclick \"statement If\"");
    CHECK(writer.script()[0] == "If CreatureTarget.Health < 2d8");

    // The next one stands inside of the condition.
    writer.play("click script.new_line\nwait 2\nclick \"statement DialogShow\"");
    writer.play("set text.words Run away!\nset text.speaker Wolf");
    writer.choose("part 2", "BriefBox");
    CHECK(writer.script()[1] == R"(DialogShow "Wolf" BriefBox Says "Run away!")");
    writer.choose("text.speaker list", "CreatureNow");
    writer.shot("script_dialog");
    CHECK(writer.script()[1] == R"(DialogShow "CreatureNow" BriefBox Says "Run away!")");

    writer.play(
        "click script.new_line\nwait 2\nclick \"statement PlaySound\"\nwait 2\n"
        "click \"part 2\"\nclick text.sound\nwait 2\ntype armor\nkey Enter");
    const core::Statement sound = writer.trigger().statements.at(2);
    CHECK(sound.b[0] == 1);
    CHECK(core::contains_ignoring_case(sound.text, "armor"));

    writer.play("click script.new_line\nwait 2\nclick \"statement QueRunes\"");
    writer.choose("part 1 rune 1", "Fire");
    writer.choose("part 1 rune 2", "Air");
    CHECK(writer.script()[3] == "QueRunes (Fire, Air)");
    writer.play("click script.new_line\nwait 2\nclick \"statement TargetTile\"");
    writer.choose("part 2 x object", "Tome");
    writer.choose("part 2 x property", "MapX");
    writer.play("set \"part 2 y property\" 12");
    CHECK(writer.script()[4] == "TargetTile At (Tome.MapX, 12)");
    CHECK(writer.script().size() == 6);
    CHECK(writer.document().knows_everything());
}

TEST_CASE("Lines change places") {
    Writer writer;
    const std::string a = "Let Local.IntegerA = 1";
    const std::string b = "Let Local.IntegerB = 2";
    const std::string c = "Let Local.IntegerC = 3";
    writer.write({a, b, c});
    writer.play("key alt+UpArrow");
    CHECK(writer.script() == Lines{a, c, b});
    writer.play("key alt+UpArrow\nkey alt+UpArrow");  // it cannot go higher
    CHECK(writer.script() == Lines{c, a, b});
    writer.play("click \"script 2\"\nkey alt+DownArrow");
    CHECK(writer.script() == Lines{c, b, a});
    writer.play("click script.up");
    CHECK(writer.script() == Lines{c, a, b});
    writer.play("click script.down\nclick \"script 1\"\nclick script.remove");
    CHECK(writer.script() == Lines{b, a});
    writer.play("key ctrl+z\nkey ctrl+z");
    CHECK(writer.script() == Lines{c, a, b});
}

TEST_CASE("Two lines become one") {
    Writer writer;
    writer.write({"If Local.ByteA = 0", "'", "DialogShow \"DM\" Normal Says \"Yes\"", "EndIf"});
    // The spaces in front of the third line are not a word.
    writer.play("click \"script 3\"\nkey Home\nkey RightArrow\nkey RightArrow\nkey Backspace");
    CHECK(writer.script() ==
          Lines{"If Local.ByteA = 0", "' DialogShow \"DM\" Normal Says \"Yes\"", "EndIf"});
}

TEST_CASE("What is wrong stands at its line") {
    Writer writer;
    writer.write({R"(CopyCreature "Wolf" Into EncounterNow)", "Next", "MapRefresh"});
    CHECK(writer.trigger().statements.at(0).op() == Op::Comment);
    CHECK(writer.trigger().statements.at(1).op() == Op::Next);
    writer.shot("script_mistakes");
    // The game skips the line until the trigger has such a creature.
    const Path wolf = writer.add(writer.place, Creature);
    writer.document().find(wolf).as<core::Creature>()->name = "Wolf";
    writer.document().touch(wolf);
    writer.document().commit();
    writer.play("wait 2");
    CHECK(writer.trigger().statements.at(0).op() == Op::CopyCreature);
    CHECK(writer.trigger().statements.at(0).b[0] == wolf.back().index);
    CHECK(writer.document().knows_everything());

    // The button goes from one to the next.
    writer.play("click \"script 3\"\nclick script.troubles\nkey Enter\ntype EndSelect");
    CHECK(writer.script()[2] == "EndSelect");
    // A name in the list is always right.
    writer.play("click \"script 1\"\nkey ctrl+a\ntype CopyItem \"Rope\" Into CreatureNow");
    CHECK(writer.script() == Lines{"' ?? CopyItem \"Rope\" Into CreatureNow"});
    writer.choose("part 1", "None");
    CHECK(writer.trigger().statements.at(0).op() == Op::CopyItem);
}

TEST_CASE("A script may be long") {
    Writer writer;
    const core::Statement line = core::script::parse({}, "Let Local.IntegerA = 1").statement;
    constexpr std::size_t many = 5000;  // the game would not run more of them
    writer.trigger().statements.assign(many, line);
    writer.document().touch(writer.place);
    writer.document().commit();
    writer.play(std::format("wait 2\nclick \"script {}\"", many));
    writer.shot("script_long");
    writer.play("key Enter\ntype Exit Trigger\nkey UpArrow\nkey UpArrow");
    CHECK(writer.trigger().statements.size() == many + 1);
    CHECK(writer.trigger().statements.back().op() == Op::Exit);
    writer.play("key ctrl+z\nwait 2");
    CHECK(writer.trigger().statements.size() == many);

    // A change that comes from elsewhere makes its line the current one.
    constexpr std::size_t there = many / 2;
    writer.play("click page.general");
    writer.trigger().statements[there].b[4] = 7;
    writer.document().touch(writer.place);
    writer.play("click page.script\nwait 20");
    writer.shot("script_changed");
    writer.play("click script.up");
    CHECK(writer.script()[there - 1] == "Let Local.IntegerA = 7");
}

TEST_CASE("Scripts stay as they are if nobody writes") {
    RunningEditor editor("The Hunt");
    int count = 0;
    for (const auto& trigger : editor.tome().triggers) {
        editor.desk().open({{Trigger, trigger->index}});
        editor.play("wait 3");
        count += static_cast<int>(trigger->statements.size());
    }
    editor.play("click \"script 1\"\nkey DownArrow\nkey DownArrow\nkey End\nkey UpArrow\nwait 3");
    CHECK(count > 200);
    CHECK(editor.document().is_saved());
    CHECK(editor.document().knows_everything());
}
