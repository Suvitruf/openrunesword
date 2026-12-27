// The window that looks for a text in the whole tome, and puts copies of an object instead of what
// has been found. Am_Search.frm
#pragma once

#include <cstddef>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#include "creator/desk.h"
#include "creator/objects.h"
#include "creator/search.h"

namespace ors::creator {

class SearchWindow {
public:
    /// Its name for the layout.
    static constexpr const char* window = "###search";

    explicit SearchWindow(Desk& desk) : desk_(desk) {}

    void frame();

    bool is_open() const { return is_open_; }
    /// The keyboard belongs to the text then.
    void open(bool on, bool to_replace = false);
    /// To the next place that has been found, or to the one before, -1.
    void go_on(int step);

private:
    /// A line of the list: an object, or a place in it.
    struct Row {
        std::size_t found = 0;
        bool is_object = false;
    };

    void look();
    void draw_query();
    void draw_kinds();
    void draw_replacing();
    void draw_list();
    void draw_object(const Found& found);
    void draw_found(const Found& found);
    /// The author sees the object in the trees.
    void choose(std::size_t number);
    void replace(std::vector<Path> places);
    /// Objects among those that have been found, each one once.
    std::vector<Path> places_of(Kind kind) const;

    Desk& desk_;
    bool is_open_ = false;
    bool comes_forward_ = false;
    bool wants_keyboard_ = false;
    bool opens_replacing_ = false;

    Query query_;
    Query answered_;                            // that the list belongs to
    std::optional<std::pair<int, int>> state_;  // of the tome then
    std::vector<Found> found_;
    std::vector<Row> rows_;
    std::optional<std::size_t> chosen_;
    bool follows_chosen_ = false;  // the list has to scroll to it

    int copies_ = 0;               // that the author has made
    std::size_t copy_ = 0;         // which of them comes instead
    std::optional<int> replaced_;  // how many objects the last time
};

}  // namespace ors::creator
