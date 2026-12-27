// An ordered list of objects with numbers. Replaces the VB6 Collection with keys like "X12".
#pragma once

#include <algorithm>
#include <cstddef>
#include <memory>
#include <string>
#include <utility>
#include <vector>

namespace ors::core {

/// Scripts and the interface keep references to elements after they leave the list,
/// so elements are shared. Copying a collection copies its elements.
template <class T>
class Collection {
public:
    using Pointer = std::shared_ptr<T>;

    Collection() = default;
    Collection(Collection&&) noexcept = default;
    Collection& operator=(Collection&&) noexcept = default;
    ~Collection() = default;

    Collection(const Collection& other) {
        elements_.reserve(other.size());
        for (const Pointer& element : other) {
            elements_.push_back(std::make_shared<T>(*element));
        }
    }
    Collection& operator=(const Collection& other) {
        Collection copy(other);
        std::swap(elements_, copy.elements_);
        return *this;
    }

    std::size_t size() const { return elements_.size(); }
    bool empty() const { return elements_.empty(); }
    auto begin() const { return elements_.begin(); }
    auto end() const { return elements_.end(); }

    /// The elements as they are now. For loops that run scripts or change the list.
    std::vector<Pointer> snapshot() const { return elements_; }

    /// By position, from 0.
    const Pointer& operator[](std::size_t position) const { return elements_[position]; }

    /// By number. Null if there is no such element. References use zero for "none".
    Pointer find(int index) const {
        if (index <= 0) {
            return nullptr;
        }
        // Most lists were never changed, so the element is in its own place.
        const auto usual = static_cast<std::size_t>(index) - 1;
        if (usual < elements_.size() && elements_[usual]->index == index) {
            return elements_[usual];
        }
        const auto found =
            std::find_if(begin(), end(), [&](const Pointer& e) { return e->index == index; });
        return found == end() ? nullptr : *found;
    }

    bool contains(const Pointer& element) const {
        return std::find(begin(), end(), element) != end();
    }

    /// The next free number: one more than the largest.
    int next_index() const {
        int next = 1;
        for (const Pointer& element : elements_) {
            next = std::max(next, element->index + 1);
        }
        return next;
    }

    /// Adds a new element with the next free number.
    Pointer add() { return add_with_index(next_index()); }

    Pointer add_with_index(int index) {
        auto element = std::make_shared<T>();
        element->index = index;
        if constexpr (requires { T::default_name; }) {
            element->name = T::default_name + std::to_string(index);
        }
        return elements_.emplace_back(std::move(element));
    }

    /// Adds an existing element and gives it the next free number.
    void append(Pointer element) {
        element->index = next_index();
        elements_.push_back(std::move(element));
    }

    /// The same, but in front of another element. If that one is not here, at the end.
    void insert_before(const Pointer& next, Pointer element) {
        element->index = next_index();
        elements_.insert(std::find(elements_.begin(), elements_.end(), next), std::move(element));
    }

    /// Puts an element that is here in front of another one, or at the end. Its number stays.
    void move_before(const Pointer& element, const Pointer& next) {
        const auto from = std::find(elements_.begin(), elements_.end(), element);
        const auto to = std::find(elements_.begin(), elements_.end(), next);
        if (from < to) {
            std::rotate(from, from + 1, to);
        } else {
            std::rotate(to, from, from + (from == elements_.end() ? 0 : 1));
        }
    }

    /// Adds an element with the number it has, for reading files.
    void add_as_is(Pointer element) { elements_.push_back(std::move(element)); }

    bool remove(const Pointer& element) {
        const auto found = std::find(elements_.begin(), elements_.end(), element);
        if (found == elements_.end()) {
            return false;
        }
        elements_.erase(found);
        return true;
    }

    void clear() { elements_.clear(); }

private:
    std::vector<Pointer> elements_;
};

/// Goes over a list that may change on the way, like For Each of VB6. Elements that are added at
/// the end get their turn, those that are removed before it do not.
///
///     for (Cursor cursor(list); const auto element = cursor.next();) {
///         ...
///     }
template <class T>
class Cursor {
public:
    explicit Cursor(const Collection<T>& list) : list_(list) {}

    /// Null after the last one.
    std::shared_ptr<T> next() {
        const auto here = std::find(list_.begin(), list_.end(), current_);
        auto next = list_.end();
        if (!current_) {
            next = list_.begin();
        } else if (here != list_.end()) {
            next = here + 1;
        } else {
            // The current one is gone. Whatever stood before it has had its turn.
            next = std::find_if(list_.begin(), list_.end(), [&](const auto& element) {
                return std::find(before_.begin(), before_.end(), element) == before_.end();
            });
        }
        if (next == list_.end()) {
            return nullptr;
        }
        before_.assign(list_.begin(), next);
        current_ = *next;
        return current_;
    }

private:
    const Collection<T>& list_;
    std::shared_ptr<T> current_;
    std::vector<std::shared_ptr<T>> before_;
};

}  // namespace ors::core
