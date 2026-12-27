// Where the rules of 2004 and those of 2.6.4 differ. Tomes of 2004 rely on the old ones,
// tomes of 2.6.x on the new ones.
#pragma once

#include <string>

namespace ors::core {

/// The values here are the rules of 2004.
struct Ruleset {
    // -------------------------------------------------------------------------------- Scripts

    /// A loop that is over goes on behind its own Next. In 2004 it went on behind the first Next
    /// that it found, so the end of a loop with another one inside ran once more. Events.bas:8
    bool loops_know_their_end = false;
    /// If takes any number but zero for true, not only those above zero, and 1 = -1 gives -1.
    /// Events.bas:210, Events.bas:1227
    bool negative_is_true = false;
    /// "=" compares the second text with every part of the first one, "Quest|Key|Sword".
    /// Events.bas:1234
    bool equals_any_part = false;
    /// The statement TargetTile sets TileTarget, not TileC. Events.bas:998
    bool finds_target_tile = false;
    /// Encounter.SecondEntry is the text. In 2004 it was the same as HaveEntered. Events.bas:1587
    bool second_entry_is_text = false;

    // ------------------------------------------------------------------- Creatures and things

    /// Medium weapons reach from 2 to 4 cells and long ones from 4, not from 1 to 2 and from 3.
    /// Item.cls:662
    bool longer_ranges = false;
    /// A creature can have things of the bulk of 8 times its agility. More than 75 % of this bulk
    /// or of the weight slows it down, more than 90 % does it once more, on the map together with
    /// the whole party. In 2004 the bulk was 100 for everybody, and only 95 % of the weight
    /// mattered. Monster.cls:643, Dt_Main.frm:4010, Dt_Main.frm:13753
    bool agility_limits_bulk = false;
    /// Things are for a certain level and for a certain size of those who use them, and containers
    /// are not for everything. A bonus stays unknown until somebody experienced has examined the
    /// thing. Dt_Main.frm:3711, Dt_Main.frm:4032, Dt_Main.frm:2214
    bool things_have_limits = false;
    /// Whoever uses food eats it. Dt_Main.frm:3062
    bool food_is_eaten = false;
    /// A key needs everything that the lock of a door has. Whoever fails to pick it makes it harder
    /// to open, and in the end the door can only be broken. Dt_Main.frm:10375, Dt_Main.frm:10413
    bool doors_wear_out = false;
    /// The level gives magic too. Monster.cls:986
    bool level_gives_eternium = false;
    /// Merchants pay with the money of the world, and there is no other in its treasures. In 2004
    /// it was always gold. modDialog.bas:597, Random.bas:2348
    bool worlds_have_money = false;

    // ----------------------------------------------------------------------- Death and time

    /// The dead turn into things: a body with everything that the creature had, and scripts of
    /// healers find the creature itself inside. Dt_Main.frm:1302, Dt_Main.frm:10149
    bool dead_become_bodies = false;
    /// Creatures remember their battles, blows, spells and tomes. Dt_Main.frm:2522
    bool deeds_are_counted = false;
    /// The party can sleep where the author allows it. Dt_Main.frm:2602
    bool party_can_camp = false;
    /// Monsters of the map look for the party while it goes over empty cells. Dt_Main.frm:2657
    bool monsters_wander = false;
    /// Each kind of runes grows as often as the file of the world says, and not the more slowly
    /// the more of them there are. Dt_Main.frm:10093
    bool runes_have_rates = false;

    // ------------------------------------------------------------------- Tomes and characters

    /// The scripts of the tome itself run before the party comes to the first map, and not after
    /// those of the place where it begins. Dt_Main.frm:13206
    bool tome_greets_first = false;
    /// Nothing stays of a tome when the party leaves it, so everybody finds it new. In 2004 the
    /// next heroes found it as the last ones had left it. Dt_Main.frm:13355
    bool tomes_begin_anew = false;
    /// The scripts that give things to a new character know its name.
    /// modCreateCharacter.bas:712
    bool newcomers_have_names = false;

    // --------------------------------------------------------------------------------- Places

    /// The active creature looks for traps wherever the party comes and before it examines a
    /// thing. Dt_Main.frm:14027, Dt_Main.frm:10645
    bool party_minds_traps = false;
    /// Enemies who are still there attack as soon as the party comes back. In 2004 it could ignore
    /// some of them, talk again or search the place before their eyes.
    /// Dt_Main.frm:14184, Dt_Main.frm:2958
    bool enemies_do_not_wait = false;
    /// Somebody who cannot be ignored does not let the party go in the middle of a conversation.
    /// Dt_Main.frm:12717
    bool partners_insist = false;
    /// A partner who turns to another conversation begins it at once, and there can be places like
    /// [CreatureNow.Name] in the texts. Dt_Main.frm:12639, Dt_Main.frm:12698
    bool partners_go_on = false;

    // -------------------------------------------------------------------------------- Battles

    /// Monsters go to where their weapon reaches somebody. They throw it away if there is no room
    /// or no ammunition for it. In 2004 they went to the nearest one and shot without arrows.
    /// Dt_Main.frm:4259
    bool monsters_mind_range = false;
    /// Whoever goes to an enemy stops as soon as the weapon reaches it, and does not go on as far
    /// as it can. Dt_Main.frm:5230
    bool walk_ends_in_range = false;
    /// The party can watch over the cells around it. Dt_Main.frm:4369
    bool party_can_guard = false;
    /// The bonus of a player's sword does not count twice. Dt_Main.frm:16397
    bool ammo_bonus_needs_ammo = false;
    /// Enemies that are not alive can be left behind. In 2004 the party did not win then.
    /// Dt_Main.frm:5392
    bool only_the_living_fight = false;

    // ------------------------------------------------------------- Numbers of the world's file

    int skill_points_per_level = 10;
    int hp_per_level = 10;
    int magic_per_level = 10;
    std::string currency = "Gold Coin";
    std::string currency_picture = "gold1.bmp";
    bool money_is_gold = true;  // so there are silver and copper too
};

/// The rules of 2.6.4. A world has its own numbers, see load_worlds().
inline Ruleset community_rules() {
    Ruleset rules;
    rules.currency = "Gold piece";
    rules.loops_know_their_end = true;
    rules.negative_is_true = true;
    rules.equals_any_part = true;
    rules.finds_target_tile = true;
    rules.second_entry_is_text = true;
    rules.longer_ranges = true;
    rules.agility_limits_bulk = true;
    rules.things_have_limits = true;
    rules.food_is_eaten = true;
    rules.doors_wear_out = true;
    rules.level_gives_eternium = true;
    rules.worlds_have_money = true;
    rules.dead_become_bodies = true;
    rules.deeds_are_counted = true;
    rules.party_can_camp = true;
    rules.monsters_wander = true;
    rules.runes_have_rates = true;
    rules.tome_greets_first = true;
    rules.tomes_begin_anew = true;
    rules.newcomers_have_names = true;
    rules.party_minds_traps = true;
    rules.enemies_do_not_wait = true;
    rules.partners_insist = true;
    rules.partners_go_on = true;
    rules.monsters_mind_range = true;
    rules.walk_ends_in_range = true;
    rules.party_can_guard = true;
    rules.ammo_bonus_needs_ammo = true;
    rules.only_the_living_fight = true;
    return rules;
}

}  // namespace ors::core
