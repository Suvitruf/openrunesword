// Strings of the game. In memory they are UTF-8.
#pragma once

#include <string>
#include <string_view>

namespace ors::core {

/// Text from a game file: UTF-8 if it is valid, otherwise Windows-1252.
/// Files of the original game are Windows-1252, the port writes UTF-8.
std::string decode_text(std::string_view bytes);

/// Trim of VB6: removes spaces, and only spaces, on both sides.
std::string_view trim(std::string_view text);

/// For Latin and Cyrillic letters.
std::string to_lower(std::string_view text);
std::string to_upper(std::string_view text);

/// Comparison of names of files, items and creatures: letter case does not matter.
bool equal_ignoring_case(std::string_view a, std::string_view b);
bool contains_ignoring_case(std::string_view text, std::string_view part);

/// BreakText: the part of "a|b|c" with this number, counting from 1. A number past the end
/// gives the last part, but if there are no bars at all, an empty string. 2004:Bd.bas:1880
std::string_view part_of(std::string_view text, int number);

/// English words, not a number or a name in Cyrillic.
bool has_latin_letters(std::string_view text);

/// The number of characters, not bytes.
std::size_t length(std::string_view text);

/// The first characters, at most `count`.
std::string_view first_characters(std::string_view text, std::size_t count);

/// "a Rat", "an Orc", for English texts that scripts can read. Bd.bas:1773
std::string with_article(std::string_view noun);
std::string_view without_article(std::string_view text);

}  // namespace ors::core
