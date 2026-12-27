#include "core/game/gathering.h"

#include <algorithm>
#include <iterator>
#include <memory>
#include <string>
#include <utility>

#include "core/text.h"

namespace ors::core {

std::vector<CreaturePtr> Gathering::available() const {
    std::vector<CreaturePtr> result = roster_.characters();
    result.insert(result.end(), guests_.begin(), guests_.end());
    std::erase_if(result, [&](const CreaturePtr& character) {
        return std::any_of(party().begin(), party().end(), [&](const CreaturePtr& member) {
            return equal_ignoring_case(member->name, character->name);
        });
    });
    std::sort(result.begin(), result.end(), [](const CreaturePtr& a, const CreaturePtr& b) {
        return to_lower(a->name) < to_lower(b->name);
    });
    return result;
}

bool Gathering::join(CreaturePtr character, std::size_t place) {
    if (character->on_adventure() || place >= static_cast<std::size_t>(places())) {
        return false;
    }
    const auto member = std::make_shared<Creature>(*character);
    if (place >= party().size()) {
        tome_.creatures.append(member);
    } else {
        const CreaturePtr previous = party()[place];
        if (previous->is(Creature::RequiredInTome)) {
            return false;
        }
        tome_.creatures.insert_before(previous, member);
        put_aside(previous);
    }
    std::erase(guests_, character);
    return true;
}

void Gathering::put_aside(CreaturePtr member) {
    tome_.creatures.remove(member);
    if (!roster_.find(member->name)) {
        guests_.push_back(std::move(member));
    }
}

bool Gathering::leave(CreaturePtr member) {
    if (member->is(Creature::RequiredInTome)) {
        return false;
    }
    put_aside(std::move(member));
    return true;
}

bool Gathering::add_ready(const World& world, vb::Random& random) {
    std::vector<std::string> taken;
    for (const CreaturePtr& character : available()) {
        taken.push_back(character->name);
    }
    const std::size_t before = party().size();
    add_ready_characters(tome_, world, taken, random);
    return party().size() > before;
}

bool Gathering::dismiss(CreaturePtr character) {
    return std::erase(guests_, character) > 0 || roster_.remove(character->name);
}

bool Gathering::can_start() const {
    return std::any_of(party().begin(), party().end(), [](const CreaturePtr& member) {
        return !member->is(Creature::DmControlled);
    });
}

}  // namespace ors::core
