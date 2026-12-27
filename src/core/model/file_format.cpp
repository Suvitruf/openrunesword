#include "core/model/file_format.h"

#include <algorithm>
#include <array>
#include <cstdint>
#include <format>
#include <vector>

#include "core/log.h"
#include "core/model/layout.h"
#include "core/text.h"

namespace ors::core {
namespace {

// Triggers, items and creatures contain each other. Real files have a few levels, the limit
// only protects the stack from a damaged file.
constexpr int max_depth = 64;

// A map larger than this does not fit into the numbers of the original.
constexpr int max_side = 1000;

/// Reads fields one after another. After the first error every field becomes zero or empty.
class Reader {
public:
    explicit Reader(std::string_view data) : data_(data) {}

    const std::string& error() const { return error_; }
    std::size_t left() const { return data_.size() - position_; }

    void u8(const char*, int& value) { value = static_cast<int>(number(1)); }
    void i16(const char*, int& value) { value = static_cast<std::int16_t>(number(2)); }
    void i32(const char*, int& value) { value = static_cast<std::int32_t>(number(4)); }

    void text(const char* name, std::string& value) {
        int size = 0;
        i32(name, size);
        value = decode_text(take(name, size));
    }

    template <std::size_t size>
    void u8_list(const char* name, std::array<int, size>& values) {
        for (int& value : values) {
            u8(name, value);
        }
    }
    template <std::size_t size>
    void i16_list(const char* name, std::array<int, size>& values) {
        for (int& value : values) {
            i16(name, value);
        }
    }
    template <class T, std::size_t size>
    void fixed_list(const char* name, std::array<T, size>& values) {
        for (T& value : values) {
            object(name, value);
        }
    }

    template <class T>
    void many(const char* name, std::vector<T>& values) {
        values.resize(static_cast<std::size_t>(count(name)));
        for (T& value : values) {
            object(name, value);
        }
    }
    template <class T>
    void many(const char* name, Collection<T>& values) {
        values.clear();
        for (int left_to_read = count(name); left_to_read > 0; --left_to_read) {
            auto value = std::make_shared<T>();
            object(name, *value);
            values.add_as_is(std::move(value));
        }
    }

    template <class T>
    void object(const char* name, T& value) {
        if (depth_ == max_depth) {
            fail(name, "too many objects inside each other");
        }
        if (error_.empty()) {
            ++depth_;
            Layout<T>::describe(*this, value);
            --depth_;
        }
    }

    void cells(const char* name, Map& map, int last_x, int last_y) {
        constexpr std::size_t cell_size = 9;
        if (last_x < 0 || last_y < 0 || last_x > max_side || last_y > max_side ||
            static_cast<std::size_t>(last_x + 1) * static_cast<std::size_t>(last_y + 1) >
                left() / cell_size) {
            fail(name, "wrong size of the map");
            return;
        }
        map.resize(last_x, last_y);
        for (int x = 0; x <= last_x; ++x) {
            for (int y = 0; y <= last_y; ++y) {
                Cell& cell = map.at(x, y);
                i16(name, cell.bottom);
                i16(name, cell.middle);
                i16(name, cell.top);
                u8(name, cell.flags);
                i16(name, cell.encounter);
            }
        }
    }

private:
    void fail(const char* name, std::string_view reason) {
        if (error_.empty()) {
            error_ = std::format("{} at offset {}: {}", name, position_, reason);
        }
    }

    std::string_view take(const char* name, int size) {
        if (size < 0 || static_cast<std::size_t>(size) > left()) {
            fail(name, "the file is too short");
        }
        if (!error_.empty()) {
            return {};
        }
        const std::string_view bytes = data_.substr(position_, static_cast<std::size_t>(size));
        position_ += bytes.size();
        return bytes;
    }

    std::uint32_t number(int size) {
        std::uint32_t value = 0;
        int shift = 0;
        for (const char byte : take("number", size)) {
            value |= static_cast<std::uint32_t>(static_cast<unsigned char>(byte)) << shift;
            shift += 8;
        }
        return value;
    }

    int count(const char* name) {
        int size = 0;
        i32(name, size);
        // Every object takes at least one byte.
        if (size < 0 || static_cast<std::size_t>(size) > left()) {
            fail(name, "wrong number of objects");
            return 0;
        }
        return size;
    }

    std::string_view data_;
    std::size_t position_ = 0;
    int depth_ = 0;
    std::string error_;
};

/// Writes fields one after another. Numbers that do not fit are replaced with the nearest ones.
class Writer {
public:
    std::string take() { return std::move(data_); }

    void u8(const char*, int value) { number(std::clamp(value, 0, 0xFF), 1); }
    void i16(const char*, int value) { number(std::clamp(value, -0x8000, 0x7FFF), 2); }
    void i32(const char*, int value) { number(value, 4); }

    void text(const char* name, const std::string& value) {
        i32(name, static_cast<int>(value.size()));
        data_ += value;
    }

    template <std::size_t size>
    void u8_list(const char* name, const std::array<int, size>& values) {
        for (const int value : values) {
            u8(name, value);
        }
    }
    template <std::size_t size>
    void i16_list(const char* name, const std::array<int, size>& values) {
        for (const int value : values) {
            i16(name, value);
        }
    }
    template <class T, std::size_t size>
    void fixed_list(const char* name, const std::array<T, size>& values) {
        for (const T& value : values) {
            object(name, value);
        }
    }

    template <class T>
    void many(const char* name, const std::vector<T>& values) {
        i32(name, static_cast<int>(values.size()));
        for (const T& value : values) {
            object(name, value);
        }
    }
    template <class T>
    void many(const char* name, const Collection<T>& values) {
        i32(name, static_cast<int>(values.size()));
        for (const auto& value : values) {
            object(name, std::as_const(*value));
        }
    }

    template <class T>
    void object(const char*, const T& value) {
        Layout<T>::describe(*this, value);
    }

    void cells(const char* name, const Map& map, int last_x, int last_y) {
        for (int x = 0; x <= last_x; ++x) {
            for (int y = 0; y <= last_y; ++y) {
                const Cell& cell = map.at(x, y);
                i16(name, cell.bottom);
                i16(name, cell.middle);
                i16(name, cell.top);
                u8(name, cell.flags);
                i16(name, cell.encounter);
            }
        }
    }

private:
    void number(int value, int size) {
        auto bits = static_cast<std::uint32_t>(value);
        for (int i = 0; i < size; ++i) {
            data_ += static_cast<char>(bits & 0xFF);
            bits >>= 8;
        }
    }

    std::string data_;
};

}  // namespace

template <class T>
Loaded<T> from_bytes(std::string_view bytes) {
    Reader reader(bytes);
    auto object = std::make_shared<T>();
    reader.object("file", *object);
    if (!reader.error().empty()) {
        return {nullptr, reader.error()};
    }
    if (reader.left() > 0) {
        return {nullptr, std::format("{} extra bytes at the end", reader.left())};
    }
    return {std::move(object), {}};
}

template <class T>
std::shared_ptr<T> open_file(std::string_view name, const std::optional<std::string>& bytes) {
    Loaded<T> file = bytes ? from_bytes<T>(*bytes) : Loaded<T>{nullptr, "it cannot be read"};
    if (!file.object) {
        log_error("Cannot open {}: {}", name, file.error);
    }
    return file.object;
}

template <class T>
std::string to_bytes(const T& object) {
    Writer writer;
    writer.object("file", object);
    return writer.take();
}

#define ORS_FILE_FORMAT(Type)                                                          \
    template Loaded<Type> from_bytes(std::string_view bytes);                          \
    template std::shared_ptr<Type> open_file(std::string_view name,                    \
                                             const std::optional<std::string>& bytes); \
    template std::string to_bytes(const Type& object);

ORS_FILE_FORMAT(Tome)
ORS_FILE_FORMAT(Plot)
ORS_FILE_FORMAT(Map)
ORS_FILE_FORMAT(Theme)
ORS_FILE_FORMAT(Encounter)
ORS_FILE_FORMAT(Creature)
ORS_FILE_FORMAT(Item)
ORS_FILE_FORMAT(Trigger)
ORS_FILE_FORMAT(Conversation)

#undef ORS_FILE_FORMAT

}  // namespace ors::core
