#include "core/text.h"

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>

namespace ors::core {
namespace {

// Bytes 0x80-0x9F of Windows-1252. The five unused ones map to the control characters
// with the same numbers, as Windows does.
constexpr std::array<char16_t, 32> windows_1252{
    0x20AC, 0x0081, 0x201A, 0x0192, 0x201E, 0x2026, 0x2020, 0x2021, 0x02C6, 0x2030, 0x0160,
    0x2039, 0x0152, 0x008D, 0x017D, 0x008F, 0x0090, 0x2018, 0x2019, 0x201C, 0x201D, 0x2022,
    0x2013, 0x2014, 0x02DC, 0x2122, 0x0161, 0x203A, 0x0153, 0x009D, 0x017E, 0x0178};

unsigned char byte_at(std::string_view text, std::size_t position) {
    return static_cast<unsigned char>(text[position]);
}

bool is_continuation(unsigned char byte) { return (byte & 0xC0) == 0x80; }

/// The size of a valid character at the position, 0 if the bytes are not UTF-8.
std::size_t character_size(std::string_view text, std::size_t position) {
    const unsigned char first = byte_at(text, position);
    if (first < 0x80) {
        return 1;
    }
    const std::size_t size = first >= 0xC2 && first <= 0xDF   ? 2
                             : first >= 0xE0 && first <= 0xEF ? 3
                             : first >= 0xF0 && first <= 0xF4 ? 4
                                                              : 0;
    if (size == 0 || position + size > text.size()) {
        return 0;
    }
    for (std::size_t i = 1; i < size; ++i) {
        if (!is_continuation(byte_at(text, position + i))) {
            return 0;
        }
    }
    const unsigned char second = byte_at(text, position + 1);
    const bool overlong = (first == 0xE0 && second < 0xA0) || (first == 0xF0 && second < 0x90);
    const bool surrogate = first == 0xED && second >= 0xA0;
    const bool too_large = first == 0xF4 && second >= 0x90;
    return overlong || surrogate || too_large ? 0 : size;
}

bool is_utf8(std::string_view text) {
    for (std::size_t i = 0; i < text.size();) {
        const std::size_t size = character_size(text, i);
        if (size == 0) {
            return false;
        }
        i += size;
    }
    return true;
}

void append_character(std::string& text, char32_t code) {
    if (code < 0x80) {
        text += static_cast<char>(code);
    } else if (code < 0x800) {
        text += static_cast<char>(0xC0 | (code >> 6));
        text += static_cast<char>(0x80 | (code & 0x3F));
    } else {
        text += static_cast<char>(0xE0 | (code >> 12));
        text += static_cast<char>(0x80 | ((code >> 6) & 0x3F));
        text += static_cast<char>(0x80 | (code & 0x3F));
    }
}

}  // namespace

std::string decode_text(std::string_view bytes) {
    if (is_utf8(bytes)) {
        return std::string(bytes);
    }
    std::string text;
    text.reserve(bytes.size() * 2);
    for (std::size_t i = 0; i < bytes.size(); ++i) {
        const unsigned char byte = byte_at(bytes, i);
        const bool special = byte >= 0x80 && byte < 0xA0;
        append_character(text, special ? windows_1252[byte - 0x80U] : byte);
    }
    return text;
}

std::string_view trim(std::string_view text) {
    const auto first = text.find_first_not_of(' ');
    if (first == std::string_view::npos) {
        return {};
    }
    return text.substr(first, text.find_last_not_of(' ') - first + 1);
}

namespace {

/// Replaces letters by others that take as many bytes: `change` gets the number of a letter in
/// Unicode, only those of one and two bytes.
template <class Change>
std::string change_letters(std::string_view text, Change change) {
    std::string result(text);
    for (std::size_t i = 0; i < result.size(); ++i) {
        const unsigned char byte = byte_at(result, i);
        if (byte < 0x80) {
            result[i] = static_cast<char>(change(unsigned{byte}));
        } else if (i + 1 < result.size() && byte >= 0xC3 && byte <= 0xD1) {
            const unsigned char next = byte_at(result, i + 1);
            const unsigned code = change(((byte & 0x1FU) << 6) | (next & 0x3FU));
            result[i] = static_cast<char>(0xC0 | (code >> 6));
            result[i + 1] = static_cast<char>(0x80 | (code & 0x3F));
            ++i;
        }
    }
    return result;
}

constexpr bool is_between(unsigned code, unsigned first, unsigned last) {
    return code >= first && code <= last;
}

}  // namespace

std::string to_lower(std::string_view text) {
    return change_letters(text, [](unsigned code) {
        if (is_between(code, 'A', 'Z') || (is_between(code, 0xC0, 0xDE) && code != 0xD7) ||
            is_between(code, 0x410, 0x42F)) {
            return code + 0x20;
        }
        return code == 0x401 ? 0x451 : code;
    });
}

std::string to_upper(std::string_view text) {
    return change_letters(text, [](unsigned code) {
        if (is_between(code, 'a', 'z') || (is_between(code, 0xE0, 0xFE) && code != 0xF7) ||
            is_between(code, 0x430, 0x44F)) {
            return code - 0x20;
        }
        return code == 0x451 ? 0x401 : code;
    });
}

bool equal_ignoring_case(std::string_view a, std::string_view b) {
    return a.size() == b.size() && to_lower(a) == to_lower(b);
}

bool contains_ignoring_case(std::string_view text, std::string_view part) {
    return to_lower(text).find(to_lower(part)) != std::string::npos;
}

std::string_view part_of(std::string_view text, int number) {
    if (number > 1 && text.find('|') == std::string_view::npos) {
        return {};
    }
    for (; number > 1; --number) {
        const auto bar = text.find('|');
        if (bar == std::string_view::npos) {
            break;
        }
        text.remove_prefix(bar + 1);
    }
    return text.substr(0, text.find('|'));
}

bool has_latin_letters(std::string_view text) {
    return std::ranges::any_of(
        text, [](char c) { return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z'); });
}

std::size_t length(std::string_view text) {
    std::size_t count = 0;
    for (std::size_t i = 0; i < text.size(); ++i) {
        count += is_continuation(byte_at(text, i)) ? 0 : 1;
    }
    return count;
}

std::string_view first_characters(std::string_view text, std::size_t count) {
    std::size_t end = 0;
    while (end < text.size() && count > 0) {
        ++end;
        while (end < text.size() && is_continuation(byte_at(text, end))) {
            ++end;
        }
        --count;
    }
    return text.substr(0, end);
}

std::string with_article(std::string_view noun) {
    const bool begins_with_vowel = noun.find_first_of("AEIOUYaeiouy") == 0;
    return (begins_with_vowel ? "an " : "a ") + std::string(noun);
}

std::string_view without_article(std::string_view text) {
    for (const std::string_view article : {"a ", "an "}) {
        if (text.starts_with(article)) {
            return text.substr(article.size());
        }
    }
    return text;
}

}  // namespace ors::core
