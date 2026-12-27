#include "core/game/corrections.h"

#include <algorithm>
#include <array>
#include <iterator>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

#include "core/files.h"
#include "core/text.h"

namespace ors::core {
namespace {

/// In a trigger with this name the first statement with the wrong text gets the right one.
struct Correction {
    std::string_view tome;
    std::string_view trigger;
    Op op;
    std::string_view wrong;
    std::string_view right;
    std::vector<Statement> before{};
    std::vector<Statement> after{};
};

Statement statement(Op op, std::array<int, 7> parameters = {}, std::string text = {}) {
    return {.kind = static_cast<int>(op), .b = parameters, .text = std::move(text)};
}

/// The Hunt has three quests, but only the first one could be played, and nobody could win
/// the last one. The names in the scripts are not the names of maps and encounters, where every
/// letter counts. The skull in its caves does not know the word that the scroll tells.
const std::vector<Correction>& all_corrections() {
    constexpr std::string_view hunt = "The Hunt";
    constexpr std::string_view days = "Next Act of this Play?";
    constexpr Op aim = Op::TargetEncounter;
    constexpr Op go = Op::MovePartyMapName;
    // TriggerNow.ByteB is 1 until something has happened on this day.
    constexpr std::array<int, 7> if_it_has_happened{22, 1, 6, 29, 1};
    constexpr std::array<int, 7> now_it_has_happened{22, 1, 0, 29, 0};
    constexpr std::array<int, 7> said{27, 9, 12};  // Local.TextA

    static const std::vector<Correction> list{
        // The second quest, day 10
        {hunt, days, aim, "bubbling acid", "Bubbling Acid Pool"},
        {hunt, days, aim, "interesting chest", "Interesting Chest"},
        {hunt, days, aim, "darkover", "Darkover Trolls"},
        {hunt, days, aim, "ummush", "Ummush Skull"},
        {hunt, days, aim, "trollish", "Trollish Word Scroll"},
        {hunt, days, aim, "spiders", "Spiders"},
        {hunt, days, aim, "thugs", "Thugs 2"},
        {hunt, days, aim, "big scorps", "Big Scorps 2"},
        {hunt, days, aim, "hedge wizard 2", "Hedge Wizard 2"},
        {hunt, days, aim, "hedge wizard 4", "Hedge Wizard 4"},
        {hunt, days, aim, "hedge wizard 6", "Hedge Wizard 6"},
        {hunt, days, aim, "hedge wizard 8", "Hedge Wizard 8"},
        {hunt, days, go, "trapper jungle", "Trapper Jungle"},
        // The third quest, day 15
        {hunt, days, aim, "darkover", "Darkover Trolls"},
        {hunt, days, aim, "ummush", "Ummush Skull"},
        {hunt, days, aim, "trollish", "Trollish Word Scroll"},
        {hunt, days, aim, "thugs", "Thugs 3"},
        {hunt, days, aim, "hedge wizard 3", "Hedge Wizard 3"},
        {hunt, days, aim, "hedge wizard 5", "Hedge Wizard 5"},
        {hunt, days, aim, "hedge wizard 7", "Hedge Wizard 7"},
        {hunt, days, aim, "hedge wizard 9", "Hedge Wizard 9"},
        {hunt, days, aim, "hag", "Hag"},
        {hunt, days, aim, "seer", "Seer Quest"},
        {hunt, days, aim, "gold room", "Gold Room"},
        {hunt, days, go, "trapper jungle", "Trapper Jungle"},
        // The end, day 21. Only once, or the party would never reach the stairs.
        {hunt,
         days,
         go,
         "twisted speare pub",
         "Twisted Speare Pub",
         {statement(Op::If, if_it_has_happened), statement(Op::Exit), statement(Op::EndIf),
          statement(Op::Let, now_it_has_happened)}},
        // The hag and the seer look for these words.
        {hunt, "Strike Magic Creature", Op::AddFactoid, "hornhit", "horn hit"},
        // The master of the game looks for these ones, but nobody has written them down.
        {hunt,
         "find coin",
         Op::PlaySound,
         "Magic8.wav",
         "Magic8.wav",
         {},
         {statement(Op::AddFactoid, {}, "part 3 success")}},
        // The words of the trolls
        {hunt,
         "say dem words",
         Op::IfText,
         "grummai",
         "grummai",
         {statement(Op::IfText, said, "Gruummai"), statement(Op::CopyText, said, "grummai"),
          statement(Op::EndIf)}},
    };
    return list;
}

void correct(Trigger& trigger, std::string_view tome) {
    std::vector<Statement>& statements = trigger.statements;
    for (const Correction& correction : all_corrections()) {
        if (correction.tome != tome || correction.trigger != trigger.name) {
            continue;
        }
        auto at = std::find_if(statements.begin(), statements.end(), [&](const Statement& one) {
            return one.op() == correction.op && one.text == correction.wrong;
        });
        if (at == statements.end()) {
            continue;
        }
        at->text = correction.right;
        at = statements.insert(at, correction.before.begin(), correction.before.end());
        at += std::ssize(correction.before) + 1;
        statements.insert(at, correction.after.begin(), correction.after.end());
    }
}

/// An entrance that lies in the wrong cell.
struct Door {
    std::string_view map;
    std::string_view name;
    Point wrong;
    Point right;
};
constexpr std::array all_doors{
    // East of the village from the library is a cave, but its entrance lies ten cells away,
    // deep in the forest. Nobody could come to what the wizard puts behind it.
    Door{"Calm Village", "Dark Cave", {27, 1}, {27, 11}},
    // In the library of 2.6.2 the store has the door of the temple, and the third house of
    // the row has none.
    Door{"The Wild", "General Store", {15, 16}, {17, 16}},
};

void correct(Map& map) {
    for (const Door& door : all_doors) {
        if (door.map == map.name) {
            for (const auto& entry : map.entry_points) {
                if (entry->name == door.name && Point{entry->map_x, entry->map_y} == door.wrong) {
                    entry->map_x = door.right.x;
                    entry->map_y = door.right.y;
                }
            }
        }
    }
    // A path leads through the forest to two caves, but one tree stands in the way.
    constexpr Point tree{11, 5};
    constexpr Point path{11, 6};
    if (map.name == "The Wild" && map.contains(path.x, path.y)) {
        map.at(tree.x, tree.y) = map.at(path.x, path.y);
    }
}

/// All maps and triggers of the object, however deep they are.
template <class Object>
void correct_inside(Object& object, std::string_view tome) {
    if constexpr (std::is_same_v<Object, Trigger>) {
        correct(object, tome);
    } else if constexpr (std::is_same_v<Object, Map>) {
        correct(object);
    }
    const auto look_at = [&](const auto& list) {
        for (const auto& element : list) {
            correct_inside(*element, tome);
        }
    };
    if constexpr (requires { object.triggers; }) {
        look_at(object.triggers);
    }
    if constexpr (requires { object.items; }) {
        look_at(object.items);
    }
    if constexpr (requires { object.creatures; }) {
        look_at(object.creatures);
    }
    if constexpr (requires { object.conversations; }) {
        look_at(object.conversations);
    }
    if constexpr (requires { object.topics; }) {
        look_at(object.topics);
    }
    if constexpr (requires { object.encounters; }) {
        look_at(object.encounters);
    }
    if constexpr (requires { object.themes; }) {
        look_at(object.themes);
    }
    if constexpr (requires { object.maps; }) {
        look_at(object.maps);
    }
}

}  // namespace

bool is_outdated(std::string_view file) {
    return equal_ignoring_case(file, "Library/Calm Village/Calm Village.tom");
}

bool has_corrections(std::string_view folder) {
    constexpr std::string_view library = "library";
    return !is_community(folder) ||
           equal_ignoring_case(
               folder.substr(std::min(community_folder.size() + 1, folder.size()), library.size()),
               library);
}

void correct_mistakes(Tome& tome) { correct_inside(tome, tome.name); }
void correct_mistakes(Plot& plot, std::string_view tome_name) { correct_inside(plot, tome_name); }
void correct_mistakes(Map& map) { correct(map); }

}  // namespace ors::core
