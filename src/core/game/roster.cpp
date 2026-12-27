#include "core/game/roster.h"

#include <algorithm>
#include <iterator>
#include <memory>
#include <utility>

#include "core/log.h"
#include "core/model/file_format.h"
#include "core/text.h"

namespace ors::core {
namespace {

constexpr std::string_view extension = ".rsc";

std::string with_number(std::string_view name, int number) {
    return std::string(name) + " " + std::to_string(number);
}

/// The original wrote over somebody with the same name.
std::string free_name(const Roster& roster, const std::string& name) {
    std::string result = name;
    for (int number = 2; roster.find(result); ++number) {
        result = with_number(name, number);
    }
    return result;
}

}  // namespace

Roster::Roster(PlayerFiles& files, std::string folder) : files_(files), folder_(std::move(folder)) {
    for (const std::string& file : files_.list(folder_)) {
        if (!to_lower(file).ends_with(extension)) {
            continue;
        }
        const std::string path = path_of(file);
        const auto character = open_file<Creature>(path, files_.read(path));
        if (character && find(character->name)) {
            log_error("{}: there is another {} already", path, character->name);
        } else if (character) {
            entries_.push_back({file, character});
        }
    }
}

std::string Roster::path_of(std::string_view file) const {
    return std::string(folder_).append("/").append(file);
}

std::vector<CreaturePtr> Roster::characters() const {
    std::vector<CreaturePtr> characters;
    std::transform(entries_.begin(), entries_.end(), std::back_inserter(characters),
                   [](const Entry& entry) { return entry.character; });
    std::sort(characters.begin(), characters.end(),
              [](const auto& a, const auto& b) { return to_lower(a->name) < to_lower(b->name); });
    return characters;
}

std::vector<Roster::Entry>::const_iterator Roster::entry(std::string_view name) const {
    return std::find_if(entries_.begin(), entries_.end(), [&](const Entry& candidate) {
        return equal_ignoring_case(candidate.character->name, name);
    });
}

CreaturePtr Roster::find(std::string_view name) const {
    const auto found = entry(name);
    return found == entries_.end() ? nullptr : found->character;
}

std::string Roster::new_file(std::string_view name) const {
    const std::string wanted = file_name_for(name);
    std::string file = wanted;
    const auto is_taken = [&] {
        return std::any_of(entries_.begin(), entries_.end(), [&](const Entry& other) {
            return equal_ignoring_case(other.file, file + std::string(extension));
        });
    };
    for (int number = 2; is_taken(); ++number) {
        file = with_number(wanted, number);
    }
    return file.append(extension);
}

bool Roster::save(const Creature& character) {
    const auto old = entry(character.name);
    const std::string file = old == entries_.end() ? new_file(character.name) : old->file;
    if (!files_.write(path_of(file), to_bytes(character))) {
        log_error("Cannot save {}", path_of(file));
        return false;
    }
    if (old != entries_.end()) {
        entries_.erase(old);
    }
    entries_.push_back({file, std::make_shared<Creature>(character)});
    return true;
}

bool Roster::remove(std::string_view name) {
    const auto found = entry(name);
    if (found == entries_.end() || !files_.remove(path_of(found->file))) {
        return false;
    }
    entries_.erase(found);
    return true;
}

void send_out(Roster& roster, Tome& tome) {
    for (const CreaturePtr& creature : tome.creatures) {
        if (creature->is(Creature::RequiredInTome)) {
            continue;
        }
        creature->set_on_adventure(true);
        // Ready characters and those who live in the tome have never been in the roster.
        const CreaturePtr character = roster.find(creature->name);
        if (character && !character->on_adventure()) {
            Creature away = *character;
            away.set_on_adventure(true);
            roster.save(away);
        }
    }
}

bool bring_back(Roster& roster, Tome& tome) {
    bool all_saved = true;
    for (const CreaturePtr& creature : tome.creatures.snapshot()) {
        if (creature->is(Creature::RequiredInTome)) {
            continue;
        }
        creature->set_on_adventure(false);
        const CreaturePtr namesake = roster.find(creature->name);
        if (namesake && !namesake->on_adventure()) {
            creature->name = free_name(roster, creature->name);
        }
        all_saved = roster.save(*creature) && all_saved;
        tome.creatures.remove(creature);
    }
    return all_saved;
}

bool release(Roster& roster, std::string_view name) {
    const CreaturePtr character = roster.find(name);
    if (!character) {
        return false;
    }
    Creature free = *character;
    free.set_on_adventure(false);
    return roster.save(free);
}

}  // namespace ors::core
