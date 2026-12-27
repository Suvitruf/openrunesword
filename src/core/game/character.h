// New characters: those that the player makes and those that are ready to go.
#pragma once

#include <string>
#include <vector>

#include "core/game/game.h"
#include "core/world.h"

namespace ors::core {

/// A random name of somebody from this part of the world. Zero gives an empty one, a number that
/// is not known makes a name from syllables. 2004:Random.bas:818
std::string make_name(vb::Random& random, const World& world, int name_set);

/// What a character from this kingdom may learn, sorted by name. The first level of a skill costs
/// as many points as any other. 2004:Kingdom.cls:60
std::vector<TriggerPtr> skills_of(const Kingdom& kingdom);

/// What the player has chosen.
struct NewCharacter {
    std::string name;
    std::vector<TriggerPtr> skills{};  // from skills_of()
    Kingdom::Picture picture{};
    bool male = true;
};

/// Scripts of the kingdom give the character things that suit the skills.
/// 2004:Dt_Main.frm:7228
Task<CreaturePtr> create_character(Game& game, const Kingdom& kingdom, NewCharacter wanted);

/// How many characters the tome takes, together with its own ones.
int places_in_party(const Tome& tome);

/// Fills the free places in the party of the tome with characters of the level that the tome
/// expects. The original had none: the player made each of them and led them through easier tomes
/// first. In Eternia they know what a party needs, in other worlds the skills are random. Names
/// that are taken already do not appear again. Nothing is shown to the player.
void add_ready_characters(Tome& tome, const World& world, const std::vector<std::string>& taken,
                          vb::Random& random);

}  // namespace ors::core
