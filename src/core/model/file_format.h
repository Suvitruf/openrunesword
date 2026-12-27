// Files of the original game: .tom .rsa .rsm .rsr .rse .rsc .rsi .rst .rsq.
#pragma once

#include <memory>
#include <optional>
#include <string>
#include <string_view>

#include "core/model/model.h"

namespace ors::core {

template <class T>
struct Loaded {
    std::shared_ptr<T> object;  // null if the file is damaged
    std::string error;          // what is wrong, in English, for the log
};

/// Works for Tome (.tom), Plot (.rsa), Map (.rsm), Theme (.rsr), Encounter (.rse),
/// Creature (.rsc), Item (.rsi), Trigger (.rst) and Conversation (.rsq).
template <class T>
Loaded<T> from_bytes(std::string_view bytes);

/// Opens what has been read from the file with this name. Null if that is nothing or if the file
/// is damaged, then the log tells about it.
template <class T>
std::shared_ptr<T> open_file(std::string_view name, const std::optional<std::string>& bytes);

/// The same for the original game would give the same bytes, except for text outside ASCII:
/// the port writes UTF-8.
template <class T>
std::string to_bytes(const T& object);

}  // namespace ors::core
