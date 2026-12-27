#include "creator/objects.h"

#include <algorithm>
#include <array>

namespace ors::creator {
namespace {

using enum Kind;

constexpr std::array in_tome{Creature, Journal, Factoid, Trigger, Area};
constexpr std::array in_area{Map};
constexpr std::array in_map{TileSet, Creature, Tile, EntryPoint, Theme, Encounter};
constexpr std::array in_theme{Creature, Item, Trigger, Encounter, Factoid};
constexpr std::array in_encounter{Creature, Item, Trigger};
constexpr std::array in_creature{Item, Trigger, Conversation};
constexpr std::array in_item{Item, Trigger};
constexpr std::array in_trigger{Item, Creature, Trigger};
constexpr std::array in_conversation{Topic};
constexpr std::array in_topic{Trigger, Factoid};

}  // namespace

Path operator/(Path owner, Step part) {
    owner.push_back(part);
    return owner;
}

Path owner_of(Path object) {
    if (!object.empty()) {
        object.pop_back();
    }
    return object;
}

bool is_inside(const Path& object, const Path& owner) {
    return object.size() >= owner.size() && std::equal(owner.begin(), owner.end(), object.begin());
}

Object find(const std::shared_ptr<core::Tome>& tome, const Path& path) {
    Object object(tome);
    for (const Step& step : path) {
        Object part;
        with_list(object, step.kind, [&](const auto& list) {
            // Things of the library may have the number 0, Collection::find() knows it as "none".
            const auto found = std::ranges::find_if(
                list, [&](const auto& element) { return element->index == step.index; });
            if (found != list.end()) {
                part = Object(*found);
            }
        });
        object = std::move(part);
    }
    return object;
}

void visit_places(const Object& object, const Path& place, const UsePlace& use) {
    use(place, object);
    object.visit([&](auto& owner) {
        core::visit_lists(owner, [&](auto& list) {
            for (const auto& part : list) {
                visit_places(part, place / Step{kind_of<PartOf<decltype(list)>>, part->index}, use);
            }
        });
    });
}

std::span<const Kind> parts_of(Kind owner) {
    switch (owner) {
        case Tome: return in_tome;
        case Area: return in_area;
        case Map: return in_map;
        case Theme: return in_theme;
        case Encounter: return in_encounter;
        case Creature: return in_creature;
        case Item: return in_item;
        case Trigger: return in_trigger;
        case Conversation: return in_conversation;
        case Topic: return in_topic;
        default: return {};
    }
}

bool can_hold(Kind owner, Kind part) {
    const std::span<const Kind> parts = parts_of(owner);
    return std::ranges::find(parts, part) != parts.end();
}

Object copy_of(const Object& object) {
    Object result;
    object.visit([&]<class T>(const T& original) {
        auto copy = std::make_shared<T>(original);
        if constexpr (std::is_same_v<T, core::Area>) {
            copy->plot = original.plot ? std::make_shared<core::Plot>(*original.plot) : nullptr;
        }
        result = Object(std::move(copy));
    });
    return result;
}

}  // namespace ors::creator
