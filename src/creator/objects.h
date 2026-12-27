// Objects of a tome and their places in it.
#pragma once

#include <functional>
#include <memory>
#include <span>
#include <string>
#include <type_traits>
#include <utility>
#include <variant>
#include <vector>

#include "core/model/children.h"
#include "core/model/model.h"

namespace ors::creator {

/// What a tome is made of, in the words of the original editor.
enum class Kind {
    Tome,
    Area,
    Map,
    TileSet,
    Tile,
    EntryPoint,
    Theme,
    Encounter,
    Creature,
    Item,
    Trigger,
    Conversation,
    Topic,
    Factoid,
    Journal,
};

template <class T>
inline constexpr Kind kind_of = Kind::Tome;
template <>
inline constexpr Kind kind_of<core::Area> = Kind::Area;
template <>
inline constexpr Kind kind_of<core::Map> = Kind::Map;
template <>
inline constexpr Kind kind_of<core::TileSet> = Kind::TileSet;
template <>
inline constexpr Kind kind_of<core::Tile> = Kind::Tile;
template <>
inline constexpr Kind kind_of<core::EntryPoint> = Kind::EntryPoint;
template <>
inline constexpr Kind kind_of<core::Theme> = Kind::Theme;
template <>
inline constexpr Kind kind_of<core::Encounter> = Kind::Encounter;
template <>
inline constexpr Kind kind_of<core::Creature> = Kind::Creature;
template <>
inline constexpr Kind kind_of<core::Item> = Kind::Item;
template <>
inline constexpr Kind kind_of<core::Trigger> = Kind::Trigger;
template <>
inline constexpr Kind kind_of<core::Conversation> = Kind::Conversation;
template <>
inline constexpr Kind kind_of<core::Topic> = Kind::Topic;
template <>
inline constexpr Kind kind_of<core::Factoid> = Kind::Factoid;
template <>
inline constexpr Kind kind_of<core::Journal> = Kind::Journal;

/// An object of any kind, or none.
class Object {
public:
    Object() = default;
    template <class T>
    Object(std::shared_ptr<T> object) {
        if (object) {
            object_ = std::move(object);
        }
    }

    explicit operator bool() const { return object_.index() > 0; }

    /// Null if it is of another kind.
    template <class T>
    std::shared_ptr<T> as() const {
        const auto* found = std::get_if<std::shared_ptr<T>>(&object_);
        return found ? *found : nullptr;
    }

    /// Calls use(object) with the real class, or does nothing if there is no object.
    template <class Use>
    void visit(Use&& use) const {
        std::visit(
            [&](const auto& object) {
                if constexpr (!std::is_same_v<decltype(object), const std::monostate&>) {
                    use(*object);
                }
            },
            object_);
    }

private:
    template <class... Classes>
    using OneOf = std::variant<std::monostate, std::shared_ptr<Classes>...>;

    OneOf<core::Tome, core::Area, core::Map, core::TileSet, core::Tile, core::EntryPoint,
          core::Theme, core::Encounter, core::Creature, core::Item, core::Trigger,
          core::Conversation, core::Topic, core::Factoid, core::Journal>
        object_;
};

/// One step from an owner to a part of it.
struct Step {
    Kind kind{};
    int index = 0;

    friend bool operator==(const Step&, const Step&) = default;
};

/// The way to an object from the tome down. It is empty for the tome itself. An object that has
/// gone from the tome and has come back is found at the same place, although it is another one in
/// memory.
using Path = std::vector<Step>;

Path operator/(Path owner, Step part);
Path owner_of(Path object);  // of the tome it is the tome
/// The object itself is inside too.
bool is_inside(const Path& object, const Path& owner);

/// Nothing if there is no such object any more.
Object find(const std::shared_ptr<core::Tome>& tome, const Path& path);

/// Calls use(place, object) for an object and for everything inside of it, in the order of the
/// trees.
using UsePlace = std::function<void(const Path& place, const Object& object)>;
void visit_places(const Object& object, const Path& place, const UsePlace& use);

/// What may be made inside of an object of this kind, in the order of menus of the original.
/// Wandering creatures of a map are only for tomes of 2.6.x. Am_mdi.Frm:2368
std::span<const Kind> parts_of(Kind owner);
bool can_hold(Kind owner, Kind part);

template <class List>
using PartOf = typename std::remove_cvref_t<List>::Pointer::element_type;

/// Calls use(list) for the list where parts of this kind are.
template <class Use>
void with_list(const Object& owner, Kind part, Use&& use) {
    owner.visit([&](auto& object) {
        core::visit_lists(object, [&](auto& list) {
            if (kind_of<PartOf<decltype(list)>> == part) {
                use(list);
            }
        });
    });
}

/// Another object with the same contents. Areas get maps of their own.
Object copy_of(const Object& object);

}  // namespace ors::creator
