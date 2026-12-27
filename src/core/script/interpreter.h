// Runs the scripts of a tome.
#pragma once

#include <memory>

#include "core/game/game.h"

namespace ors::core {

/// The triggers of an object, which stays alive as long as somebody goes over them.
using TriggerList = std::shared_ptr<Collection<Trigger>>;

template <class T>
TriggerList triggers_of(const std::shared_ptr<T>& object) {
    return {object, &object->triggers};
}
inline TriggerList triggers_of(Tome& tome) { return {std::shared_ptr<void>(), &tome.triggers}; }

/// Runs everything that an object has for an event. False if at least one trigger failed, but the
/// others run all the same. 2004:Dt_Main.frm:12799
Task<bool> fire(Game& game, TriggerList triggers, Event event);

/// The same for the tome, an encounter, a creature, an item or another trigger.
template <class T>
Task<bool> fire(Game& game, const std::shared_ptr<T>& object, Event event) {
    return fire(game, triggers_of(object), event);
}
inline Task<bool> fire(Game& game, Tome& tome, Event event) {
    return fire(game, triggers_of(tome), event);
}

/// Runs one trigger. The list is where it is removed from when its charges are over.
/// 2004:Events.bas:8
Task<bool> fire_trigger(Game& game, TriggerList list, TriggerPtr trigger);

}  // namespace ors::core
