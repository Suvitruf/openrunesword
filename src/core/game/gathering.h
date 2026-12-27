// Who goes into the tome: the player moves characters between the roster and the party.
#pragma once

#include <cstddef>
#include <utility>
#include <vector>

#include "core/game/character.h"
#include "core/game/roster.h"

namespace ors::core {

/// The party gets copies, so nothing changes in the roster until the tome begins. Pointers are
/// taken by value: the one in the list goes away when its owner is moved.
/// 2004:Dt_Main.frm:5835
class Gathering {
public:
    Gathering(Tome& tome, Roster& roster) : tome_(tome), roster_(roster) {}

    Tome& tome() { return tome_; }
    const Collection<Creature>& party() const { return tome_.creatures; }
    int places() const { return places_in_party(tome_); }

    /// Those who are not in the party, sorted by name. Somebody who is in a tome is here too.
    std::vector<CreaturePtr> available() const;

    /// The character takes this place in the party, counted from 0. Whoever is there goes back.
    /// 2004:Dt_Main.frm:6163
    bool join(CreaturePtr character, std::size_t place);
    /// The first free place.
    bool join(CreaturePtr character) { return join(std::move(character), party().size()); }
    /// Those who belong to the tome stay.
    bool leave(CreaturePtr member);

    /// Free places go to ready characters. They come to the roster only when they return from
    /// the tome. False if there is no place.
    bool add_ready(const World& world, vb::Random& random);

    /// Forgets the character. The file goes too, if there is one.
    bool dismiss(CreaturePtr character);

    /// Somebody has to obey the player. 2004:Dt_Main.frm:5823
    bool can_start() const;

private:
    void put_aside(CreaturePtr member);

    Tome& tome_;
    Roster& roster_;
    std::vector<CreaturePtr> guests_;  // ready characters that have left the party
};

}  // namespace ors::core
