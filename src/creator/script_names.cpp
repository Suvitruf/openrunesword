#include "creator/script_names.h"

#include <algorithm>
#include <memory>
#include <string_view>
#include <type_traits>
#include <utility>

#include "core/model/children.h"
#include "core/script/objects.h"
#include "core/text.h"

namespace ors::creator {
namespace {

using core::Op;
using core::script::Subject;

template <class T>
void add_names(std::vector<std::string>& names, const core::Collection<T>& list) {
    for (const auto& part : list) {
        names.push_back(part->name);
    }
}

/// Each name once.
void put_in_order(std::vector<std::string>& names) {
    std::erase(names, "");
    std::ranges::sort(
        names, {}, [](const std::string& name) { return std::pair(core::to_lower(name), name); });
    const auto rest = std::ranges::unique(names);
    names.erase(rest.begin(), rest.end());
}

/// The maps where the script runs: those of its area. A script of the party runs everywhere.
std::vector<std::shared_ptr<core::Map>> maps_around(const core::Tome& tome, const Path& trigger) {
    std::vector<std::shared_ptr<core::Map>> maps;
    const bool has_area = !trigger.empty() && trigger.front().kind == Kind::Area;
    for (const auto& area : tome.areas) {
        if (area->plot && (!has_area || area->index == trigger.front().index)) {
            maps.insert(maps.end(), area->plot->maps.begin(), area->plot->maps.end());
        }
    }
    return maps;
}

/// Find goes through creatures, items or triggers.
std::vector<std::string> names_to_find(const core::Tome& tome, const core::Statement& statement) {
    using Element = core::script::Element;
    const Element::Kind kind = core::script::element_of(statement.b[0]).kind;
    std::vector<std::string> names;
    core::visit_all(tome, [&](const auto& object) {
        using Class = std::remove_cvref_t<decltype(object)>;
        if constexpr (std::is_same_v<Class, core::Creature>) {
            if (kind == Element::Kind::Creature) {
                names.push_back(object.name);
            }
        } else if constexpr (std::is_same_v<Class, core::Item>) {
            if (kind == Element::Kind::Item) {
                names.push_back(object.name);
            }
        } else if constexpr (std::is_same_v<Class, core::Trigger>) {
            if (kind == Element::Kind::Trigger) {
                names.push_back(object.name);
            }
        }
    });
    return names;
}

/// Quests are only in scripts.
std::vector<std::string> names_of_quests(const core::Tome& tome) {
    std::vector<std::string> names;
    core::visit_all(tome, [&](const auto& object) {
        if constexpr (std::is_same_v<std::remove_cvref_t<decltype(object)>, core::Trigger>) {
            for (const core::Statement& statement : object.statements) {
                if (statement.op() == Op::AddQuest) {
                    names.emplace_back(core::part_of(statement.text, 1));
                }
            }
        }
    });
    return names;
}

/// Those who are there when the script runs. src/core/game/dialog.cpp
std::vector<std::string> names_of_speakers(const Document& document, const Path& trigger) {
    std::vector<std::string> names;
    add_names(names, document.tome()->creatures);
    for (Path place = trigger; !place.empty(); place = owner_of(place)) {
        if (const auto encounter = document.find(place).as<core::Encounter>()) {
            add_names(names, encounter->creatures);
        }
    }
    put_in_order(names);
    names.insert(names.begin(), {"DM", "CreatureNow", "CreatureTarget"});
    return names;
}

}  // namespace

core::script::Scope scope_of(const Document& document, const Path& place,
                             const core::Trigger& trigger, int area_shown) {
    const bool has_area = !place.empty() && place.front().kind == Kind::Area;
    const int area = has_area ? place.front().index : area_shown;
    return {.trigger = &trigger,
            .area = document.tome()->areas.find(area).get(),
            .tome = document.tome().get()};
}

std::vector<std::string> names_for(Subject subject, const Document& document, const Path& trigger,
                                   const core::Statement& statement) {
    const core::Tome& tome = *document.tome();
    std::vector<std::string> names;
    switch (subject) {
        case Subject::Speaker: return names_of_speakers(document, trigger);
        case Subject::Tile:
            for (const auto& map : maps_around(tome, trigger)) {
                add_names(names, map->tiles);
            }
            break;
        case Subject::Encounter:
            for (const auto& map : maps_around(tome, trigger)) {
                add_names(names, map->encounters);
            }
            break;
        case Subject::Theme:
            for (const auto& map : maps_around(tome, trigger)) {
                add_names(names, map->themes);
            }
            break;
        case Subject::Map:
            for (const auto& area : tome.areas) {
                // The line names the area after the map, so it may be unknown.
                if (area->plot && (statement.b[2] <= 0 || area->index == statement.b[2])) {
                    add_names(names, area->plot->maps);
                }
            }
            break;
        case Subject::Name:
            names =
                statement.op() == Op::Find ? names_to_find(tome, statement) : names_of_quests(tome);
            break;
        case Subject::Words:
        case Subject::Picture:
        case Subject::Sound:
        case Subject::Music:
        case Subject::Video: break;
    }
    put_in_order(names);
    return names;
}

std::optional<core::Asset> files_for(Subject subject, const core::Statement& statement) {
    switch (subject) {
        case Subject::Picture:
            return statement.op() == Op::CutScene ? core::Asset::CutScene : core::Asset::Effect;
        case Subject::Sound: return core::Asset::Sound;
        case Subject::Music: return core::Asset::Music;
        case Subject::Video: return core::Asset::Video;
        default: return std::nullopt;
    }
}

std::string names_in(const core::script::Scope& scope) {
    std::string names;
    const auto add = [&](const auto& list) {
        for (const auto& part : list) {
            names += std::to_string(part->index) + ' ' + part->name + '\n';
        }
        names += '\n';
    };
    if (scope.trigger != nullptr) {
        add(scope.trigger->creatures);
        add(scope.trigger->items);
        add(scope.trigger->triggers);
    }
    if (scope.area != nullptr && scope.area->plot) {
        add(scope.area->plot->maps);
    }
    if (scope.tome != nullptr) {
        add(scope.tome->areas);
    }
    return names;
}

}  // namespace ors::creator
