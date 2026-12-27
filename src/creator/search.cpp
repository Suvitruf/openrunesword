#include "creator/search.h"

#include <algorithm>
#include <type_traits>
#include <utility>

#include "core/script/grammar.h"
#include "core/text.h"
#include "creator/needs.h"
#include "creator/script_names.h"

namespace ors::creator {
namespace {

using Where = Query::Where;

struct Match {
    std::size_t from = 0;
    std::size_t to = 0;
};

/// A letter or a digit. All letters outside of ASCII are longer than a byte.
bool belongs_to_word(char sign) {
    const auto byte = static_cast<unsigned char>(sign);
    return byte >= 0x80 || (byte >= '0' && byte <= '9') || (byte >= 'A' && byte <= 'Z') ||
           (byte >= 'a' && byte <= 'z');
}

class Matcher {
public:
    explicit Matcher(const Query& query)
        : query_(query), wanted_(query.matches_case ? query.text : core::to_lower(query.text)) {}

    std::optional<Match> look(std::string_view text) const {
        // Letters are as long as before.
        const std::string lower = query_.matches_case ? std::string() : core::to_lower(text);
        const std::string_view whole = query_.matches_case ? text : lower;
        for (std::size_t at = whole.find(wanted_); at != std::string_view::npos;
             at = whole.find(wanted_, at + 1)) {
            const Match match{at, at + wanted_.size()};
            if (!query_.whole_words || is_whole(whole, match)) {
                return match;
            }
        }
        return std::nullopt;
    }

private:
    bool is_whole(std::string_view text, const Match& match) const {
        const bool begins = match.from == 0 || !belongs_to_word(wanted_.front()) ||
                            !belongs_to_word(text[match.from - 1]);
        const bool ends = match.to == text.size() || !belongs_to_word(wanted_.back()) ||
                          !belongs_to_word(text[match.to]);
        return begins && ends;
    }

    const Query& query_;
    std::string wanted_;
};

/// A piece of a long text that fits into one line.
void cut(Found& found) {
    constexpr std::size_t around = 60;
    const auto is_inside_letter = [&](std::size_t at) {
        return at < found.text.size() &&
               (static_cast<unsigned char>(found.text[at]) & 0xC0) == 0x80;
    };
    if (found.text.size() > found.to + around) {
        std::size_t end = found.to + around;
        while (is_inside_letter(end)) {
            ++end;
        }
        found.text.replace(end, std::string::npos, "\u2026");
    }
    if (found.from > around) {
        std::size_t begin = found.from - around;
        while (is_inside_letter(begin)) {
            --begin;
        }
        constexpr std::string_view dots = "\u2026";
        found.text.replace(0, begin, dots);
        found.from = found.from - begin + dots.size();
        found.to = found.to - begin + dots.size();
    }
    std::ranges::replace_if(
        found.text, [](char sign) { return sign == '\r' || sign == '\n' || sign == '\t'; }, ' ');
}

}  // namespace

std::vector<ObjectText> texts_of(const Object& object) {
    std::vector<ObjectText> texts;
    object.visit([&]<class T>(const T& part) {
        if constexpr (std::is_same_v<T, core::Creature>) {
            texts = {{"creature.name", part.name},
                     {"creature.race", part.race},
                     {"creature.comments", part.comments}};
        } else if constexpr (requires { part.name; }) {
            texts = {{"field.name", part.name}};
        }
        if constexpr (std::is_same_v<T, core::Tome>) {
            texts.push_back({"tome.comments", part.comments});
        } else if constexpr (std::is_same_v<T, core::Map> || std::is_same_v<T, core::Theme>) {
            texts.push_back({"field.comments", part.comments});
        } else if constexpr (std::is_same_v<T, core::EntryPoint>) {
            texts.push_back({"entry.description", part.description});
        } else if constexpr (std::is_same_v<T, core::Encounter>) {
            texts.push_back({"encounter.first_entry", part.first_entry});
            texts.push_back({"encounter.second_entry", part.second_entry});
        } else if constexpr (std::is_same_v<T, core::Item>) {
            texts.push_back({"item.comments", part.comments});
        } else if constexpr (std::is_same_v<T, core::Trigger>) {
            texts.push_back({"trigger.comments", part.comments});
        } else if constexpr (std::is_same_v<T, core::Conversation>) {
            texts.push_back({"conversation.first_talk", part.first_talk});
            texts.push_back({"conversation.second_talk", part.second_talk});
        } else if constexpr (std::is_same_v<T, core::Topic>) {
            texts.push_back({"topic.say", part.say});
            texts.push_back({"topic.reply", part.reply});
        } else if constexpr (std::is_same_v<T, core::Factoid>) {
            texts.push_back({"factoid.text", part.text});
        } else if constexpr (std::is_same_v<T, core::Journal>) {
            texts.push_back({"journal.text", part.text});
        }
    });
    return texts;
}

std::vector<Found> search(const Document& document, int area_shown, const Query& query) {
    std::vector<Found> all;
    if (query.text.empty()) {
        return all;
    }
    const Matcher matcher(query);
    const auto wants = [&](Where where) {
        return query.where == Where::Everywhere || query.where == where;
    };
    visit_places(document.tome(), {}, [&](const Path& place, const Object& object) {
        const Kind kind = place.empty() ? Kind::Tome : place.back().kind;
        if (query.kind && *query.kind != kind) {
            return;
        }
        const auto look = [&](std::string_view key, std::string_view text, int line = -1) {
            if (const auto match = matcher.look(text)) {
                Found found{place, key, line, std::string(text), match->from, match->to};
                cut(found);
                all.push_back(std::move(found));
            }
        };
        for (const ObjectText& text : texts_of(object)) {
            const bool is_name = text.key.ends_with(".name");
            if (wants(is_name ? Where::Names : Where::Texts)) {
                look(text.key, text.text);
            }
        }
        if (wants(Where::Files)) {
            for (const FileUse& file : files_of(object)) {
                if (file.line < 0 || query.where == Where::Files) {
                    look(file.key, file.need.name, file.line);
                }
            }
        }
        if (const auto trigger = object.as<core::Trigger>(); trigger && wants(Where::Scripts)) {
            const auto scope = scope_of(document, place, *trigger, area_shown);
            int line = 0;
            for (const core::Statement& statement : trigger->statements) {
                look("page.script", core::script::to_text(scope, statement), line++);
            }
        }
    });
    return all;
}

}  // namespace ors::creator
