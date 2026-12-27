// The window of the search: the robot looks for things in The Hunt and replaces them.
#include <doctest/doctest.h>

#include <memory>
#include <string>
#include <vector>

#include "core/model/file_format.h"
#include "core/model/model.h"
#include "creator/objects.h"
#include "running_editor.h"

namespace core = ors::core;
using namespace ors::creator;
using namespace ors::tests;

using enum Kind;

namespace {

struct Searcher : RunningEditor {
    explicit Searcher(ors::l10n::Language language = ors::l10n::Language::English)
        : RunningEditor("The Hunt", {}, language) {
        play("key ctrl+f\nwait 2");
        REQUIRE(workshop().search().is_open());
    }

    template <class T>
    std::shared_ptr<T> chosen() {
        return document().find(desk().chosen().place).as<T>();
    }
    std::string bytes() { return core::to_bytes(*tome().areas[0]->plot); }
};

}  // namespace

TEST_CASE("F3 goes from one place to the next, and the trees show it") {
    Searcher editor;
    editor.play("type night howler\nwait 2");
    editor.shot("search_found");
    editor.play("key F3\nwait 2");
    REQUIRE(editor.chosen<core::Creature>());
    const Path first = editor.desk().chosen().place;
    CHECK(editor.chosen<core::Creature>()->name == "Night Howler");
    editor.play("key F3\nwait 2");
    REQUIRE(editor.chosen<core::Item>());
    CHECK(editor.chosen<core::Item>()->name == "Night Howler Pelt");
    editor.play("key shift+F3\nwait 2");
    CHECK(editor.desk().chosen().place == first);
    editor.play("key shift+F3\nwait 2");
    const Path last = editor.desk().chosen().place;
    CHECK(last != first);
    editor.play("key F3\nwait 2");  // around the end
    CHECK(editor.desk().chosen().place == first);
    // Enter in the field is the same.
    editor.play("click search.text\nkey Enter\nwait 2\nkey Enter\nwait 2");
    CHECK(editor.chosen<core::Item>());

    editor.play("click search.where\nclick search.scripts\nwait 2\nkey F3\nwait 2");
    CHECK(editor.chosen<core::Trigger>());
    editor.play("click search.kind\nclick folder.item\nwait 2");
    editor.shot("search_nothing");
}

TEST_CASE("A line of a script opens where it has been found") {
    Searcher editor(ors::l10n::Language::Russian);
    editor.play("type spring.mid\nwait 2\ndouble \"found 1\"\nwait 6");
    editor.shot("search_script");
    const auto trigger = editor.chosen<core::Trigger>();
    REQUIRE(trigger);
    const auto found = std::ranges::find(trigger->statements, "spring.mid", &core::Statement::text);
    REQUIRE(found != trigger->statements.end());
    const auto line = static_cast<std::size_t>(found - trigger->statements.begin());
    // The cursor is at the end of the line.
    editor.play("key Enter\ntype EndIf\nkey Escape\nkey UpArrow\nwait 2");
    CHECK(editor.chosen<core::Trigger>()->statements[line].text == "spring.mid");
    CHECK(editor.chosen<core::Trigger>()->statements[line + 1].op() == core::Op::EndIf);
}

TEST_CASE("The search replaces objects with a copy") {
    Searcher editor;
    editor.play(
        "type howler\nclick search.kind\nclick folder.creature\nwait 2\nkey ctrl+h\nwait 3");
    editor.shot("search_no_copies");
    editor.play("key F3\nwait 2");
    const auto howler = editor.chosen<core::Creature>();
    REQUIRE(howler);
    const Path first = editor.desk().chosen().place;
    const std::string before = editor.bytes();

    // Any creature can be the copy, this one is made of the first of them.
    howler->name = "Tame Beast";
    editor.document().touch(first);
    editor.document().commit();
    editor.desk().copy(first);
    // The field has an undo of its own, so another place gets the keyboard first.
    editor.play("click \"found 1\"\nkey ctrl+z\nwait 3\nclick \"found 1\"");
    editor.shot("search_replace");
    REQUIRE(editor.bytes() == before);
    editor.play("click search.replace\nwait 3");
    CHECK(editor.document().find(first).as<core::Creature>()->name == "Tame Beast");
    editor.play("key ctrl+z\nwait 3");
    REQUIRE(editor.bytes() == before);

    editor.play("click search.replace_all\nwait 3");
    editor.shot("search_replaced");
    int howlers = 0;
    int beasts = 0;
    visit_places(editor.document().tome(), {}, [&](const Path& /*place*/, const Object& object) {
        if (const auto creature = object.as<core::Creature>()) {
            howlers += creature->name == "Night Howler" ? 1 : 0;
            beasts += creature->name == "Tame Beast" ? 1 : 0;
        }
    });
    CHECK(howlers == 0);
    CHECK(beasts == 2);
    CHECK(editor.document().knows_everything());
    editor.play("key ctrl+z\nwait 3");
    CHECK(editor.bytes() == before);
}
