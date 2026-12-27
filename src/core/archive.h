// ZIP archives in memory: one file with many others inside, that every system can open.
#pragma once

#include <cstddef>
#include <cstdint>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace ors::core {

struct ArchivedFile {
    std::string name;  // "Tomes/The Hunt/The Hunt.tom"
    std::string bytes;

    friend bool operator==(const ArchivedFile&, const ArchivedFile&) = default;
};

/// Small archives are for other computers. For a fast one the files are not packed at all.
enum class Packing { Small, Fast };
std::string write_archive(const std::vector<ArchivedFile>& files, Packing packing = Packing::Small);

/// Files from an archive of any program, folders are left out. Nothing if it is damaged, if a
/// password is needed, or if its files are larger all together than anybody needs: a small archive
/// may hide terabytes.
std::optional<std::vector<ArchivedFile>> read_archive(std::string_view bytes);

/// Together, in bytes.
inline constexpr std::size_t largest_archive = std::size_t{512} << 20;

/// The sum by which an archive knows its files, CRC-32.
std::uint32_t checksum(std::string_view bytes);

}  // namespace ors::core
