// English names of kinds: scripts read them and compare with them. The player sees phrases of the
// string table instead.
#pragma once

#include <string_view>

namespace ors::core {

std::string_view event_name(int event);           // 2004:Bd.bas:274
std::string_view tile_style_name(int style);      // 2004:Bd.bas:1953
std::string_view body_part_name(int type);        // 2004:Bd.bas:1984
std::string_view wear_type_name(int type);        // 2004:Bd.bas:2013
std::string_view terrain_name(int type);          // 2004:Bd.bas:2044
std::string_view encounter_class_name(int kind);  // 2004:Bd.bas:2087
std::string_view item_family_name(int family);    // 2004:Bd.bas:2135

/// The first family with this text in its name, -1 if there is none. Events.bas:2706
int find_item_family(std::string_view text);

}  // namespace ors::core
