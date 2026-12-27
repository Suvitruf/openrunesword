// The order of fields in the files of the original game, one function for each class.
//
// An archive goes through an object field by field: one archive reads, another writes.
#pragma once

#include "core/model/model.h"

namespace ors::core {

template <class T>
struct Layout;

template <>
struct Layout<Factoid> {
    static void describe(auto& archive, auto& factoid) {
        archive.text("text", factoid.text);
        archive.i16("index", factoid.index);
    }
};

template <>
struct Layout<Journal> {
    static void describe(auto& archive, auto& journal) {
        archive.i16("version", journal.version);
        archive.text("text", journal.text);
        archive.i16("index", journal.index);
    }
};

template <>
struct Layout<Statement> {
    static void describe(auto& archive, auto& statement) {
        archive.i16("index", statement.index);
        archive.u8("statement", statement.kind);
        archive.u8_list("b", statement.b);
        archive.text("text", statement.text);
    }
};

template <>
struct Layout<Trigger> {
    static void describe(auto& archive, auto& trigger) {
        archive.i16("version", trigger.version);
        archive.text("name", trigger.name);
        archive.i16("index", trigger.index);
        archive.text("comments", trigger.comments);
        archive.u8("type", trigger.type);
        archive.u8("turns", trigger.turns);
        archive.u8("var_a", trigger.var_a);
        archive.u8("var_b", trigger.var_b);
        archive.u8("var_c", trigger.var_c);
        archive.i16("skill_points", trigger.skill_points);
        archive.i16("style", trigger.style);
        archive.many("statements", trigger.statements);
        archive.many("creatures", trigger.creatures);
        archive.many("items", trigger.items);
        archive.many("triggers", trigger.triggers);
    }
};

template <>
struct Layout<Item> {
    static void describe(auto& archive, auto& item) {
        archive.i16("version", item.version);
        archive.text("name", item.name);
        archive.i16("index", item.index);
        archive.text("comments", item.comments);
        archive.u8("family", item.family);
        archive.u8("flags", item.flags);
        archive.i16("count", item.count);
        archive.i16("value", item.value);
        archive.i16("weight", item.own_weight);
        archive.i16("bulk", item.own_bulk);
        archive.i16("capacity", item.capacity);
        archive.i16("damage_bonus", item.damage_bonus);
        archive.i16("not_used", item.level_bits);
        archive.u8("shoot_type", item.shoot_types);
        archive.u8("resistance_type", item.resistance_types);
        archive.u8("inventory_spot", item.inventory_spot);
        archive.i16("wear_type", item.wear_types);
        archive.i16("damage", item.damage);
        archive.i16("attack_bonus", item.attack_bonus);
        archive.i16("defense", item.defense);
        archive.i16("map_x", item.map_x);
        archive.i16("map_y", item.map_y);
        archive.i16("action_points", item.stored_action_points);
        archive.u8("tile_spot", item.tile_spot);
        archive.i16("resistance", item.resistance);
        archive.i16("defense_again", item.defense);  // written twice by mistake, the last one wins
        archive.text("picture", item.picture);
        archive.many("triggers", item.triggers);
        archive.many("items", item.items);
    }
};

template <>
struct Layout<Topic> {
    static void describe(auto& archive, auto& topic) {
        archive.i16("version", topic.version);
        archive.i16("index", topic.index);
        archive.text("say", topic.say);
        archive.text("reply", topic.reply);
        archive.u8("action", topic.action);
        archive.i16("action_ref", topic.action_ref);
        archive.i16("default", topic.enabled);
        archive.many("factoids", topic.factoids);
        archive.many("triggers", topic.triggers);
    }
};

template <>
struct Layout<Conversation> {
    static void describe(auto& archive, auto& conversation) {
        archive.i16("version", conversation.version);
        archive.i16("index", conversation.index);
        archive.text("name", conversation.name);
        archive.text("first_talk", conversation.first_talk);
        archive.text("second_talk", conversation.second_talk);
        archive.u8("flags", conversation.flags);
        archive.many("topics", conversation.topics);
    }
};

template <>
struct Layout<Creature::BodyPart> {
    static void describe(auto& archive, auto& part) {
        archive.i16("resistance", part.resistance);
        archive.u8("body_type", part.type);
    }
};

template <>
struct Layout<Creature::Infos> {
    static void describe(auto& archive, auto& infos) {
        archive.i16("version", infos.version);
        archive.i16("kills", infos.kills);
        archive.i16("record_damage", infos.record_damage);
        const auto counter = [&](const char* name, auto& value) {
            if (infos.version >= 261) {
                archive.i32(name, value);
            } else {
                archive.i16(name, value);
            }
        };
        counter("record_xp", infos.record_xp);
        counter("hits", infos.hits);
        counter("misses", infos.misses);
        archive.i16("battles", infos.battles);
        archive.i16("spells_cast", infos.spells_cast);
        archive.i16("spells_failed", infos.spells_failed);
        archive.i16("deaths", infos.deaths);
        archive.i16("tomes", infos.tomes);
        archive.i32("age", infos.age);
        if (infos.version >= 260) {
            archive.text("killed_by", infos.killed_by);
            archive.text("died_on", infos.died_on);
        }
    }
};

template <>
struct Layout<Creature> {
    static void describe(auto& archive, auto& creature) {
        archive.i16("version", creature.version);
        archive.text("name", creature.name);
        archive.i16("index", creature.index);
        archive.text("comments", creature.comments);
        archive.text("race", creature.race);
        if (creature.version >= 249) {
            archive.text("home", creature.home);
        }
        archive.u8("flags", creature.flags);
        archive.u8("status", creature.status);
        archive.u8("eternium", creature.eternium);
        archive.text("picture", creature.pictures);
        archive.i16("face_left", creature.face_left);
        archive.i16("face_top", creature.face_top);
        archive.i16("map_x", creature.map_x);
        archive.i16("map_y", creature.map_y);
        archive.u8("tile_spot", creature.tile_spot);
        archive.fixed_list("body", creature.body);
        archive.u8_list("damage_resistance_bits", creature.resistance_bits);
        archive.u8("strength", creature.strength);
        archive.u8("will", creature.will);
        archive.u8("agility", creature.agility);
        archive.u8("add_eternium", creature.extra_eternium);
        archive.i32("experience", creature.experience);
        archive.i16("skill_points", creature.skill_points);
        archive.u8("level", creature.level);
        archive.i16("hp", creature.hp);
        archive.i16("hp_max", creature.hp_max);
        archive.u8("lunacy", creature.lunacy);
        archive.u8("revelry", creature.revelry);
        archive.u8("wrath", creature.wrath);
        archive.u8("pride", creature.pride);
        archive.u8("greed", creature.greed);
        archive.u8("lust", creature.lust);
        archive.i16("combat_action1", creature.combat_action1);
        archive.i16("combat_action2", creature.combat_action2);
        archive.i16("family", creature.family);
        archive.u8("size", creature.size);
        archive.text("move_wav", creature.move_sound);
        archive.text("die_wav", creature.die_sound);
        archive.text("attack_wav", creature.attack_sound);
        archive.text("hit_wav", creature.hit_sound);
        archive.u8("wav_flags", creature.sound_flags);
        archive.many("items", creature.items);
        archive.many("triggers", creature.triggers);
        archive.i16("current_conversation", creature.current_conversation);
        archive.many("conversations", creature.conversations);
        if (creature.version >= 251) {
            archive.object("infos", creature.infos);
        }
    }
};

template <>
struct Layout<Encounter> {
    static void describe(auto& archive, auto& encounter) {
        archive.i16("version", encounter.version);
        archive.text("name", encounter.name);
        archive.i16("index", encounter.index);
        archive.text("first_entry", encounter.first_entry);
        archive.text("second_entry", encounter.second_entry);
        archive.text("wallpaper", encounter.wallpaper);
        archive.u8("flags", encounter.flags);
        archive.u8("chance_to_flee", encounter.chance_to_flee);
        archive.i16("parent_theme", encounter.parent_theme);
        archive.u8("classification", encounter.classification);
        archive.u8("regen_flags", encounter.regen_flags);
        archive.many("triggers", encounter.triggers);
        archive.many("creatures", encounter.creatures);
        archive.many("items", encounter.items);
    }
};

template <>
struct Layout<Theme> {
    static void describe(auto& archive, auto& theme) {
        archive.i16("version", theme.version);
        archive.text("name", theme.name);
        archive.text("comments", theme.comments);
        archive.i16("coverage", theme.coverage);
        archive.i16("index", theme.index);
        archive.i16("skill_points", theme.skill_points);
        archive.i16("style", theme.style);
        archive.i16("flags", theme.flags);
        archive.many("encounters", theme.encounters);
        archive.many("creatures", theme.creatures);
        archive.many("items", theme.items);
        archive.many("triggers", theme.triggers);
        archive.many("factoids", theme.factoids);
    }
};

template <>
struct Layout<TileSet> {
    static void describe(auto& archive, auto& tile_set) {
        archive.i16("index", tile_set.index);
        archive.text("name", tile_set.name);
        archive.text("picture", tile_set.picture);
    }
};

template <>
struct Layout<Tile> {
    static void describe(auto& archive, auto& tile) {
        archive.i16("version", tile.version);
        archive.text("name", tile.name);
        archive.i16("index", tile.index);
        archive.i16("picture_index", tile.picture_index);
        archive.u8("blocked", tile.walls);
        archive.u8("style", tile.style);
        archive.u8("key", tile.key);
        archive.u8("chance", tile.chance);
        archive.i16("swap_tile", tile.swap_tile);
        archive.i16("tile_set", tile.tile_set);
        archive.u8("movement_cost", tile.movement_cost_code);
        archive.u8("terrain_type", tile.terrain_type);
        archive.i32("unused", tile.unused);
    }
};

template <>
struct Layout<EntryPoint> {
    static void describe(auto& archive, auto& entry) {
        archive.i16("version", entry.version);
        archive.i16("index", entry.index);
        archive.text("name", entry.name);
        archive.text("description", entry.description);
        archive.i16("map_x", entry.map_x);
        archive.i16("map_y", entry.map_y);
        archive.i16("flags", entry.flags);
        archive.i16("area_index", entry.area_index);
        archive.i16("map_index", entry.map_index);
        archive.i16("entry_index", entry.entry_index);
    }
};

template <>
struct Layout<Map> {
    static void describe(auto& archive, auto& map) {
        archive.i16("version", map.version);
        archive.text("name", map.name);
        archive.i16("index", map.index);
        archive.text("comments", map.comments);
        archive.text("picture", map.picture);
        int last_x = map.last_x();
        int last_y = map.last_y();
        archive.i16("width", last_x);
        archive.i16("height", last_y);
        archive.i16("left", map.left);
        archive.i16("top", map.top);
        archive.cells("columns", map, last_x, last_y);
        archive.u8("default_style", map.default_style);
        archive.i16("experience", map.experience);
        archive.u8("style", map.style);
        archive.i16("generate_upon_entry", map.generate);
        archive.i16("default_width", map.default_width);
        archive.i16("default_height", map.default_height);
        archive.i16("default_encounters", map.default_encounters);
        if (map.version >= 251) {
            archive.i16("wander_interval", map.wander_interval);
            archive.i16("wander_hazard", map.wander_hazard);
            archive.many("wandering_creatures", map.wandering_creatures);
        }
        archive.i16_list("runes", map.runes);
        archive.many("entry_points", map.entry_points);
        archive.many("tile_sets", map.tile_sets);
        archive.many("tiles", map.tiles);
        archive.many("themes", map.themes);
        archive.many("encounters", map.encounters);
    }
};

template <>
struct Layout<Plot> {
    static void describe(auto& archive, auto& plot) {
        archive.i16("version", plot.version);
        archive.text("password", plot.password);
        archive.many("maps", plot.maps);
    }
};

template <>
struct Layout<Area> {
    static void describe(auto& archive, auto& area) {
        archive.i16("version", area.version);
        archive.text("name", area.name);
        archive.text("file_name", area.file_name);
        archive.i16("index", area.index);
    }
};

template <>
struct Layout<Tome> {
    static void describe(auto& archive, auto& tome) {
        archive.i16("version", tome.version);
        archive.text("name", tome.name);
        archive.text("comments", tome.comments);
        archive.text("full_path", tome.full_path);
        archive.i16("area_index", tome.area_index);
        archive.i16("map_index", tome.map_index);
        archive.i16("entry_index", tome.entry_index);
        archive.i16("map_x", tome.map_x);
        archive.i16("map_y", tome.map_y);
        archive.u8("turn", tome.turn);
        archive.u8("cycle", tome.cycle);
        archive.u8("moon", tome.moon);
        archive.i16("year", tome.year);
        archive.u8("party_size", tome.party_size);
        archive.u8("party_avg_level", tome.party_average_level);
        archive.u8("on_adventure", tome.state);
        archive.many("triggers", tome.triggers);
        archive.many("creatures", tome.creatures);
        archive.many("journals", tome.journals);
        archive.many("factoids", tome.factoids);
        archive.many("areas", tome.areas);
    }
};

}  // namespace ors::core
