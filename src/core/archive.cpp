#include "core/archive.h"

#include <algorithm>
#include <array>
#include <cstdint>
#include <span>
#include <utility>

#include "core/text.h"

namespace ors::core {
namespace {

// ------------------------------------------------------------------- Deflate, RFC 1951
// Bytes, and pairs of numbers instead of what was there before: "so many bytes from so far back".

constexpr int end_of_block = 256;  // smaller symbols are bytes, larger ones are lengths
constexpr std::size_t shortest_pair = 3;
constexpr std::size_t longest_pair = 258;
constexpr std::size_t farthest_pair = 32768;

/// A symbol stands for several numbers, and so many bits behind it tell which one it is.
struct Range {
    int from = 0;
    int bits = 0;
};

template <std::size_t size>
constexpr std::array<Range, size> make_ranges(int first, int with_same_bits) {
    std::array<Range, size> ranges{};
    for (int i = 0; i < static_cast<int>(size); ++i) {
        const int bits = std::max(i / with_same_bits - 1, 0);
        ranges[static_cast<std::size_t>(i)] = {first, bits};
        first += 1 << bits;
    }
    return ranges;
}

constexpr std::array<Range, 29> length_ranges = [] {
    auto ranges = make_ranges<29>(shortest_pair, 4);
    ranges.back() = {longest_pair, 0};
    return ranges;
}();
constexpr std::array<Range, 30> distance_ranges = make_ranges<30>(1, 2);

/// Huffman codes that everybody knows, so an archive does not have to tell them.
constexpr std::array<int, 288> usual_symbols = [] {
    std::array<int, 288> lengths{};
    for (std::size_t i = 0; i < lengths.size(); ++i) {
        lengths[i] = i < 144 ? 8 : i < 256 ? 9 : i < 280 ? 7 : 8;
    }
    return lengths;
}();
constexpr int usual_distance = 5;  // bits

/// The lowest bits of a byte come first.
class BitReader {
public:
    explicit BitReader(std::string_view bytes) : bytes_(bytes) {}

    int take(int count) {
        while (count_ < count) {
            if (next_ == bytes_.size()) {
                is_over_ = true;
                return 0;
            }
            bits_ |= std::uint32_t{static_cast<unsigned char>(bytes_[next_++])} << count_;
            count_ += 8;
        }
        const auto value = static_cast<int>(bits_ & ((1U << count) - 1));
        bits_ >>= count;
        count_ -= count;
        return value;
    }
    void skip_to_next_byte() { take(count_ % 8); }

    /// Somebody wanted more than there is.
    bool is_over() const { return is_over_; }

private:
    std::string_view bytes_;
    std::size_t next_ = 0;
    std::uint32_t bits_ = 0;  // that have been read, but nobody has taken them
    int count_ = 0;
    bool is_over_ = false;
};

/// Frequent symbols have short codes. All codes follow from their lengths: shorter ones come first,
/// those of the same length are in the order of their symbols.
class Codes {
public:
    /// Zero means that there is no such symbol.
    explicit Codes(std::span<const int> lengths) {
        for (std::size_t length = 1; length <= longest; ++length) {
            for (std::size_t symbol = 0; symbol < lengths.size(); ++symbol) {
                if (lengths[symbol] == static_cast<int>(length)) {
                    symbols_.push_back(static_cast<int>(symbol));
                    ++counts_[length];
                }
            }
        }
    }

    /// -1 if there is no such code.
    int read(BitReader& bits) const {
        int code = 0;
        int first = 0;  // the first code of this length
        int before = 0;
        for (std::size_t length = 1; length <= longest; ++length) {
            code = code * 2 + bits.take(1);
            first *= 2;
            if (code < first + counts_[length]) {
                return symbols_[static_cast<std::size_t>(before + code - first)];
            }
            first += counts_[length];
            before += counts_[length];
        }
        return -1;
    }

private:
    static constexpr std::size_t longest = 15;
    std::array<int, longest + 1> counts_{};
    std::vector<int> symbols_;
};

bool copy_block(BitReader& bits, std::string& result) {
    bits.skip_to_next_byte();
    const int size = bits.take(16);
    if (bits.take(16) != (size ^ 0xFFFF)) {
        return false;
    }
    for (int i = 0; i < size && !bits.is_over(); ++i) {
        result.push_back(static_cast<char>(bits.take(8)));
    }
    return true;
}

bool inflate_block(BitReader& bits, const Codes& symbols, const Codes& distances, std::size_t most,
                   std::string& result) {
    while (!bits.is_over() && result.size() <= most) {
        const int symbol = symbols.read(bits);
        if (symbol < end_of_block) {
            if (symbol < 0) {
                return false;
            }
            result.push_back(static_cast<char>(symbol));
            continue;
        }
        if (symbol == end_of_block) {
            return true;
        }
        const auto length_code = static_cast<std::size_t>(symbol - end_of_block - 1);
        if (length_code >= length_ranges.size()) {
            return false;
        }
        const Range& length = length_ranges[length_code];
        const int size = length.from + bits.take(length.bits);
        const auto distance_code = static_cast<std::size_t>(distances.read(bits));
        if (distance_code >= distance_ranges.size()) {
            return false;
        }
        const Range& distance = distance_ranges[distance_code];
        const auto back = static_cast<std::size_t>(distance.from + bits.take(distance.bits));
        if (back > result.size()) {
            return false;
        }
        for (int i = 0; i < size; ++i) {
            result.push_back(result[result.size() - back]);
        }
    }
    return false;
}

/// First come the codes, with codes of their own.
bool inflate_block_with_codes(BitReader& bits, std::size_t most, std::string& result) {
    const auto symbol_count = static_cast<std::size_t>(bits.take(5) + end_of_block + 1);
    const auto distance_count = static_cast<std::size_t>(bits.take(5) + 1);
    const auto known = static_cast<std::size_t>(bits.take(4) + 4);
    constexpr std::array<std::size_t, 19> order{16, 17, 18, 0, 8,  7, 9,  6, 10, 5,
                                                11, 4,  12, 3, 13, 2, 14, 1, 15};
    std::array<int, order.size()> lengths_of_lengths{};
    for (std::size_t i = 0; i < known; ++i) {
        lengths_of_lengths[order[i]] = bits.take(3);
    }
    const Codes codes(lengths_of_lengths);
    std::vector<int> lengths;
    while (lengths.size() < symbol_count + distance_count) {
        const int symbol = codes.read(bits);
        if (symbol < 0 || bits.is_over() || (symbol == 16 && lengths.empty())) {
            return false;
        }
        const auto repeat = [&](int length, int times) {
            lengths.insert(lengths.end(), static_cast<std::size_t>(times), length);
        };
        switch (symbol) {
            case 16: repeat(lengths.back(), 3 + bits.take(2)); break;
            case 17: repeat(0, 3 + bits.take(3)); break;
            case 18: repeat(0, 11 + bits.take(7)); break;
            default: lengths.push_back(symbol); break;
        }
    }
    const std::span<const int> all(lengths);
    return inflate_block(bits, Codes(all.first(symbol_count)),
                         Codes(all.subspan(symbol_count, distance_count)), most, result);
}

/// Nothing if it is damaged or has another size.
std::optional<std::string> inflate(std::string_view packed, std::size_t size) {
    std::array<int, distance_ranges.size()> usual_distances{};
    usual_distances.fill(usual_distance);
    const Codes symbols(usual_symbols);
    const Codes distances(usual_distances);
    std::string result;
    BitReader bits(packed);
    bool is_last = false;
    while (!is_last) {
        is_last = bits.take(1) == 1;
        bool is_right = false;
        switch (bits.take(2)) {
            case 0: is_right = copy_block(bits, result); break;
            case 1: is_right = inflate_block(bits, symbols, distances, size, result); break;
            case 2: is_right = inflate_block_with_codes(bits, size, result); break;
            default: break;
        }
        if (!is_right || bits.is_over() || result.size() > size) {
            return std::nullopt;
        }
    }
    return result.size() == size ? std::optional(std::move(result)) : std::nullopt;
}

class BitWriter {
public:
    void put(int value, int count) {
        bits_ |= static_cast<std::uint32_t>(value) << count_;
        count_ += count;
        while (count_ >= 8) {
            bytes_.push_back(static_cast<char>(bits_ & 0xFFU));
            bits_ >>= 8;
            count_ -= 8;
        }
    }
    /// Codes begin with their highest bit.
    void put_code(int code, int count) {
        while (count-- > 0) {
            put((code >> count) & 1, 1);
        }
    }
    /// See usual_symbols.
    void put_symbol(int symbol) {
        const int length = usual_symbols[static_cast<std::size_t>(symbol)];
        const int code = symbol < 144   ? 0x30 + symbol
                         : symbol < 256 ? 0x190 + symbol - 144
                         : symbol < 280 ? symbol - 256
                                        : 0xC0 + symbol - 280;
        put_code(code, length);
    }
    void put_pair(int length, int distance) {
        const auto find = [](const auto& ranges, int number) {
            const auto next = std::ranges::upper_bound(ranges, number, {}, &Range::from);
            return static_cast<int>(next - ranges.begin()) - 1;
        };
        const int length_code = find(length_ranges, length);
        const Range& lengths = length_ranges[static_cast<std::size_t>(length_code)];
        put_symbol(end_of_block + 1 + length_code);
        put(length - lengths.from, lengths.bits);
        const int distance_code = find(distance_ranges, distance);
        const Range& distances = distance_ranges[static_cast<std::size_t>(distance_code)];
        put_code(distance_code, usual_distance);
        put(distance - distances.from, distances.bits);
    }
    std::string finish() {
        put(0, 7);  // only whole bytes have been written
        return std::move(bytes_);
    }

private:
    std::string bytes_;
    std::uint32_t bits_ = 0;
    int count_ = 0;
};

/// Pictures of the game become three times smaller, codes of their own would win only a little.
std::string deflate(std::string_view bytes) {
    constexpr int nowhere = -1;
    constexpr int most_tries = 32;
    // Where the same three bytes were the last time, and for every place where they were before it.
    std::vector<int> latest(std::size_t{1} << 15, nowhere);
    std::vector<int> earlier(bytes.size(), nowhere);
    const auto slot = [&](std::size_t place) -> int& {
        const auto byte = [&](std::size_t i) {
            return std::uint32_t{static_cast<unsigned char>(bytes[place + i])};
        };
        const std::uint32_t three = byte(0) | byte(1) << 8 | byte(2) << 16;
        return latest[(three * 0x9E3779B1U) >> 17];
    };
    BitWriter bits;
    bits.put(1, 1);  // the last block
    bits.put(1, 2);  // with the usual codes
    for (std::size_t place = 0; place < bytes.size();) {
        const std::size_t most = std::min(bytes.size() - place, longest_pair);
        std::size_t length = 1;
        std::size_t distance = 0;
        if (most >= shortest_pair) {
            int candidate = slot(place);
            for (int tries = 0; tries < most_tries && candidate != nowhere && length < most;
                 ++tries) {
                const auto there = static_cast<std::size_t>(candidate);
                if (place - there > farthest_pair) {
                    break;
                }
                std::size_t same = 0;
                while (same < most && bytes[there + same] == bytes[place + same]) {
                    ++same;
                }
                if (same >= shortest_pair && same > length) {
                    length = same;
                    distance = place - there;
                }
                candidate = earlier[there];
            }
        }
        if (distance > 0) {
            bits.put_pair(static_cast<int>(length), static_cast<int>(distance));
        } else {
            bits.put_symbol(static_cast<unsigned char>(bytes[place]));
        }
        for (const std::size_t end = place + length; place < end; ++place) {
            if (bytes.size() - place >= shortest_pair) {
                earlier[place] = std::exchange(slot(place), static_cast<int>(place));
            }
        }
    }
    bits.put_symbol(end_of_block);
    return bits.finish();
}

// --------------------------------------------------------------------------------- ZIP
// First come all files, each one with a header. Then there is a list of them, and its place is told
// at the very end.

constexpr std::uint32_t file_mark = 0x04034B50;
constexpr std::uint32_t list_mark = 0x02014B50;
constexpr std::uint32_t end_mark = 0x06054B50;
constexpr std::size_t file_header = 30;
constexpr std::size_t list_header = 46;
constexpr std::size_t end_header = 22;

constexpr int version = 20;         // of the format, the first one with "deflate"
constexpr int with_password = 1;    // flags
constexpr int with_utf8 = 1 << 11;  // names
constexpr int stored = 0;           // methods
constexpr int deflated = 8;
constexpr int first_day = 1 << 5 | 1;  // of 1980: the same files always make the same archive

void put_short(std::string& bytes, std::size_t value) {
    bytes.push_back(static_cast<char>(value & 0xFFU));
    bytes.push_back(static_cast<char>(value >> 8 & 0xFFU));
}

void put_long(std::string& bytes, std::size_t value) {
    put_short(bytes, value & 0xFFFFU);
    put_short(bytes, value >> 16 & 0xFFFFU);
}

/// Whether so many bytes lie there. The place may be any number.
bool has_bytes(std::string_view bytes, std::size_t place, std::size_t count) {
    return place <= bytes.size() && count <= bytes.size() - place;
}

/// Zero if there is nothing.
std::size_t short_at(std::string_view bytes, std::size_t place) {
    if (!has_bytes(bytes, place, 2)) {
        return 0;
    }
    return static_cast<unsigned char>(bytes[place]) |
           std::size_t{static_cast<unsigned char>(bytes[place + 1])} << 8;
}

std::size_t long_at(std::string_view bytes, std::size_t place) {
    return short_at(bytes, place) | short_at(bytes, place + 2) << 16;
}

/// Behind it there may be a comment.
std::optional<std::size_t> find_end(std::string_view bytes) {
    constexpr std::size_t longest_comment = 0xFFFF;
    for (std::size_t back = end_header; back <= bytes.size(); ++back) {
        if (back > end_header + longest_comment) {
            break;
        }
        if (long_at(bytes, bytes.size() - back) == end_mark) {
            return bytes.size() - back;
        }
    }
    return std::nullopt;
}

}  // namespace

std::uint32_t checksum(std::string_view bytes) {
    static constexpr std::array<std::uint32_t, 256> table = [] {
        std::array<std::uint32_t, 256> values{};
        for (std::uint32_t i = 0; i < values.size(); ++i) {
            std::uint32_t value = i;
            for (int bit = 0; bit < 8; ++bit) {
                value = (value & 1) != 0 ? 0xEDB88320U ^ value >> 1 : value >> 1;
            }
            values[i] = value;
        }
        return values;
    }();
    std::uint32_t sum = 0xFFFFFFFFU;
    for (const char byte : bytes) {
        sum = table[(sum ^ static_cast<unsigned char>(byte)) & 0xFFU] ^ sum >> 8;
    }
    return ~sum;
}

std::string write_archive(const std::vector<ArchivedFile>& files, Packing packing) {
    std::string result;
    std::string list;
    for (const ArchivedFile& file : files) {
        const std::string packed = packing == Packing::Small ? deflate(file.bytes) : std::string();
        const bool is_smaller = packing == Packing::Small && packed.size() < file.bytes.size();
        const std::string_view contents = is_smaller ? packed : file.bytes;
        const std::size_t place = result.size();
        // Both headers have this in common.
        std::string facts;
        put_short(facts, version);
        put_short(facts, with_utf8);
        put_short(facts, is_smaller ? deflated : stored);
        put_short(facts, 0);  // the time
        put_short(facts, first_day);
        put_long(facts, checksum(file.bytes));
        put_long(facts, contents.size());
        put_long(facts, file.bytes.size());
        put_short(facts, file.name.size());
        put_short(facts, 0);  // nothing more

        put_long(result, file_mark);
        result.append(facts).append(file.name).append(contents);

        put_long(list, list_mark);
        put_short(list, version);
        list += facts;
        put_short(list, 0);  // no comment
        put_short(list, 0);  // the number of the disk
        put_short(list, 0);  // attributes
        put_long(list, 0);
        put_long(list, place);
        list += file.name;
    }
    const std::size_t place = result.size();
    result += list;
    put_long(result, end_mark);
    put_long(result, 0);  // two numbers of disks
    put_short(result, files.size());
    put_short(result, files.size());
    put_long(result, list.size());
    put_long(result, place);
    put_short(result, 0);
    return result;
}

std::optional<std::vector<ArchivedFile>> read_archive(std::string_view bytes) {
    const auto end = find_end(bytes);
    if (!end) {
        return std::nullopt;
    }
    std::vector<ArchivedFile> files;
    std::size_t together = 0;
    std::size_t place = long_at(bytes, *end + 16);
    for (std::size_t count = short_at(bytes, *end + 10); count > 0; --count) {
        if (!has_bytes(bytes, place, list_header) || long_at(bytes, place) != list_mark) {
            return std::nullopt;
        }
        const std::size_t flags = short_at(bytes, place + 8);
        const std::size_t method = short_at(bytes, place + 10);
        const std::size_t sum = long_at(bytes, place + 16);
        const std::size_t packed_size = long_at(bytes, place + 20);
        const std::size_t size = long_at(bytes, place + 24);
        const std::size_t name_size = short_at(bytes, place + 28);
        const std::size_t header = long_at(bytes, place + 42);
        std::string name = decode_text(bytes.substr(place + list_header, name_size));
        std::ranges::replace(name, '\\', '/');  // some old programs do so
        place +=
            list_header + name_size + short_at(bytes, place + 30) + short_at(bytes, place + 32);
        if (name.ends_with('/')) {
            continue;
        }
        if (!has_bytes(bytes, header, file_header) || long_at(bytes, header) != file_mark ||
            (flags & with_password) != 0 || size > largest_archive) {
            return std::nullopt;
        }
        const std::size_t begin =
            header + file_header + short_at(bytes, header + 26) + short_at(bytes, header + 28);
        together += size;
        if (!has_bytes(bytes, begin, packed_size) || together > largest_archive) {
            return std::nullopt;
        }
        const std::string_view packed = bytes.substr(begin, packed_size);
        auto contents = method == deflated ? inflate(packed, size)
                        : method == stored ? std::optional(std::string(packed))
                                           : std::nullopt;
        if (!contents || checksum(*contents) != sum) {
            return std::nullopt;
        }
        files.push_back({std::move(name), std::move(*contents)});
    }
    return files;
}

}  // namespace ors::core
