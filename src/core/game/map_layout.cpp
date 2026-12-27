#include "core/game/map_layout.h"

#include <algorithm>
#include <array>
#include <cstddef>
#include <initializer_list>
#include <string_view>

namespace ors::core {
namespace {

/// A square with one room or one passage in it.
class Piece {
public:
    explicit Piece(int size) : size_(size) {}

    int size() const { return size_; }
    int& at(int x, int y) { return areas_[position(x, y)]; }
    int at(int x, int y) const { return areas_[position(x, y)]; }

    /// All cells from the corner to this one.
    void fill(int last_x, int last_y, int area) {
        for (int y = 0; y <= last_y; ++y) {
            for (int x = 0; x <= last_x; ++x) {
                at(x, y) = area;
            }
        }
    }

    /// The same, but only where the picture has 1.
    template <std::size_t Rows>
    void draw(const std::array<std::string_view, Rows>& picture, int last_x, int last_y, int area) {
        for (int y = 0; y <= last_y && y < static_cast<int>(Rows); ++y) {
            for (int x = 0; x <= last_x; ++x) {
                if (picture[static_cast<std::size_t>(y)][static_cast<std::size_t>(x)] == '1') {
                    at(x, y) = area;
                }
            }
        }
    }

    /// By 90 degrees.
    void turn() {
        const Piece old = *this;
        for (int y = 0; y < size_; ++y) {
            for (int x = 0; x < size_; ++x) {
                at(x, y) = old.at(y, size_ - 1 - x);
            }
        }
    }

    bool fits(const Map& map, Point corner) const {
        for (int y = 0; y < size_; ++y) {
            for (int x = 0; x < size_; ++x) {
                if (at(x, y) != 0 && map.at(corner.x + x, corner.y + y).encounter != 0) {
                    return false;
                }
            }
        }
        return true;
    }

    void put(Map& map, Point corner) const {
        for (int y = 0; y < size_; ++y) {
            for (int x = 0; x < size_; ++x) {
                if (at(x, y) != 0) {
                    map.at(corner.x + x, corner.y + y).encounter = at(x, y);
                }
            }
        }
    }

private:
    static constexpr int largest = 8;

    std::size_t position(int x, int y) const { return static_cast<std::size_t>(y * largest + x); }

    int size_;
    std::array<int, largest * largest> areas_{};
};

class Layout {
public:
    Layout(vb::Random& random, Map& map) : random_(random), map_(map) {}

    // 2004:Random.bas:1185
    void tetris() {
        if (has_bit(map_.generate, Map::Append)) {
            rooms_ = static_cast<int>(map_.encounters.size());
            pieces_ = rooms_ - 1;
        } else {
            resize(24);
        }
        while (rooms_ <= map_.default_encounters) {
            Piece piece(6);
            const int kind = below(100);
            if (kind <= 30) {
                const int last_x = below(4) + 2;
                const int last_y = below(4) + 2;
                piece.fill(last_x, last_y, add_room());
            } else {
                const int area = add_passage();
                const bool has_row = kind > 70 || below(2) == 0;
                const bool has_column = kind > 70 || !has_row;
                const int last_x = has_row ? below(3) + 2 : 0;
                if (has_row) {
                    piece.fill(last_x, 0, area);
                }
                if (has_column) {
                    const int last_y = below(3) + 2;
                    const int x = kind > 70 && kind <= 85 ? below(last_x) + 1 : 0;
                    for (int y = 0; y <= last_y; ++y) {
                        piece.at(x, y) = area;
                    }
                }
            }
            add(piece, Misfit::Stays);
        }
    }

    // 2004:Random.bas:1315
    void cavern() {
        using Picture = std::array<std::string_view, 8>;
        constexpr std::array rooms{
            Picture{"00011110", "00111110", "01111100", "01111100",  //
                    "01111100", "01111100", "00111110", "00011110"},
            Picture{"00011000", "00111100", "01111110", "11111111",  //
                    "01111110", "00111100", "00011000", "00011000"},
            Picture{"00111100", "01111110", "01100110", "11100111",  //
                    "11100111", "01100110", "01111110", "00111100"},
        };
        constexpr Picture large_room{"01111110", "11111111", "11111111", "11111111",
                                     "11111111", "11111111", "11111111", "01111110"};
        constexpr std::array passages{
            Picture{"11100000", "00110000", "00111000", "00111000",  //
                    "00011000", "00011000", "00001100", "00000111"},
            Picture{"00001000", "00011000", "00010000", "11111111",  //
                    "00001000", "00011000", "00010000", "00110000"},
            Picture{"11111111", "11000000", "01100000", "00111000",  //
                    "00011100", "00000110", "00000011", "11111111"},
            Picture{"11001000", "11001100", "01100100", "00101111",  //
                    "01111001", "01001111", "11001000", "01001111"},
            Picture{"01111111", "00011000", "01110000", "01110000",  //
                    "00011000", "00001100", "00011100", "00111110"},
        };
        resize(48);
        while (rooms_ <= map_.default_encounters) {
            Piece piece(8);
            const int kind = below(100);
            if (kind <= 20) {
                const int last_x = below(3) + 3;
                const int last_y = below(3) + 3;
                piece.draw(random_.one_of(rooms), last_x, last_y, add_room());
            } else if (kind >= 97) {
                const int last_x = below(2) + 6;
                const int last_y = below(2) + 6;
                piece.draw(large_room, last_x, last_y, add_room());
            } else {
                const int last_y = below(3) + 5;
                piece.draw(random_.one_of(passages), 7, last_y, add_passage());
            }
            add(piece, Misfit::Stays);
        }
    }

    // 2004:Random.bas:1513
    void tubes() {
        using Picture = std::array<std::string_view, 6>;
        constexpr std::string_view nothing = "000000";
        constexpr std::array bubbles{
            Picture{"001100", "011110", "011110", "001100", nothing, nothing},
            Picture{"001100", "011110", "111111", "111111", "011110", "001100"},
            Picture{"011110", "111111", "111111", "011110", nothing, nothing},
            Picture{"011100", "111110", "011100", nothing, nothing, nothing},
        };
        constexpr Picture spinner{"001000", "001000", "111000", "001111", "000100", "000100"};
        resize(24);
        while (rooms_ <= map_.default_encounters) {
            Piece piece(6);
            const int kind = below(100);
            if (kind <= 15) {
                piece.draw(random_.one_of(bubbles), 5, 5, add_room());
            } else if (kind <= 30) {
                piece.draw(spinner, 5, 5, add_passage());
            } else {
                piece.fill(0, below(4) + 2, add_passage());
            }
            add(piece, Misfit::Goes);
        }
    }

    // 2004:Random.bas:1650
    void rectangles() {
        resize(24);
        while (rooms_ <= map_.default_encounters) {
            Piece piece(8);
            if (below(100) <= 30) {
                const int last_x = below(6) + 2;
                const int last_y = below(6) + 2;
                piece.fill(last_x, last_y, add_room());
            } else {
                const int last_x = std::max(below(4) - 2, 0);
                const int last_y = below(7) + 1;
                piece.fill(last_x, last_y, add_passage());
            }
            add(piece, Misfit::Goes);
        }
    }

    // 2004:Random.bas:1752
    void huge_cavern() {
        resize(32);
        is_empty_ = false;
        const int width = vb::round(below(map_.last_x()) / 8 + map_.last_x() / 4.0);
        const int left = below(map_.last_x() - width) + 1;
        const int height = vb::round(below(map_.last_y()) / 8 + map_.last_y() / 4.0);
        const int top = below(map_.last_y() - height) + 1;
        const int passage = add_passage();
        const int last_square = vb::round(width * height / 10.0);
        for (int i = 0; i <= last_square; ++i) {
            const Point corner{below(width) + left, below(height) + top};
            for (int x = corner.x; x < std::min(corner.x + 4, map_.last_x()); ++x) {
                for (int y = corner.y; y < std::min(corner.y + 4, map_.last_y()); ++y) {
                    map_.at(x, y).encounter = passage;
                }
            }
        }
        while (rooms_ <= std::max(map_.default_encounters, 10)) {
            Piece piece(6);
            if (below(100) <= 25) {
                const int last_x = below(4) + 2;
                const int last_y = below(3) + 3;
                piece.fill(last_x, last_y, add_room());
            } else {
                piece.fill(0, below(3) + 1, add_passage());
            }
            add(piece, Misfit::Goes);
        }
    }

private:
    /// What to do with a piece if there is no place for it.
    enum class Misfit { Stays, Goes };

    int below(int count) { return random_.below(count); }

    void resize(int smallest) {
        const auto size = [&](int usual) {
            return std::max(vb::round(usual * (below(20) + 90) / 100.0), smallest);
        };
        const int last_x = size(map_.default_width);
        const int last_y = size(map_.default_height);
        map_.resize(last_x, last_y);
    }

    int add_room() {
        ++pieces_;
        ++rooms_;
        const auto room = map_.encounters.add();
        room->set(Encounter::GenerateUponEntry, true);
        return room->index;
    }
    int add_passage() { return -++pieces_; }

    /// The first piece lies in the middle. Others fly in from an edge until they touch something.
    void add(Piece piece, Misfit misfit) {
        for (int turns = below(4); turns > 0; --turns) {
            piece.turn();
        }
        if (is_empty_) {
            is_empty_ = false;
            const int x = below(3) + map_.last_x() / 2;
            const int y = below(3) + map_.last_y() / 2;
            piece.put(map_, {x, y});
            return;
        }
        constexpr int most_flights = 1000;
        Point corner;
        bool lands = false;
        for (int i = 0; i < most_flights && !lands; ++i) {
            lands = fly(piece, corner);
        }
        if (lands || misfit == Misfit::Stays) {
            piece.put(map_, corner);
        }
    }

    /// False if the piece has met nothing, or has something in front of it from the very beginning.
    bool fly(const Piece& piece, Point& corner) {
        const int right = map_.last_x() - piece.size();
        const int bottom = map_.last_y() - piece.size();
        Point direction{below(3) - 1, 0};
        if (direction.x == 0) {
            direction.y = below(2) == 0 ? 1 : -1;
            corner = {below(right) + 1, direction.y > 0 ? 0 : bottom};
        } else {
            corner = {direction.x > 0 ? 1 : right, below(bottom)};
        }
        for (bool moves = false;; moves = true) {
            const Point next{corner.x + direction.x, corner.y + direction.y};
            if (next.x < 0 || next.y < 0 || next.x > right || next.y > bottom) {
                return false;
            }
            if (!piece.fits(map_, next)) {
                return moves;
            }
            corner = next;
        }
    }

    vb::Random& random_;
    Map& map_;
    bool is_empty_ = true;
    int rooms_ = 1;  // the next one
    int pieces_ = 0;
};

}  // namespace

void lay_out(vb::Random& random, Map& map, MapStyle style) {
    Layout layout(random, map);
    switch (style) {
        case MapStyle::Tetris: layout.tetris(); break;
        case MapStyle::Cavern: layout.cavern(); break;
        case MapStyle::Tubes: layout.tubes(); break;
        case MapStyle::Rectangles: layout.rectangles(); break;
        case MapStyle::HugeCavern: layout.huge_cavern(); break;
        case MapStyle::None: break;
    }
}

}  // namespace ors::core
