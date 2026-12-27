#include "app/ui/window.h"

#include <algorithm>
#include <iterator>
#include <utility>

namespace ors::app {

core::Task<> WindowStack::show(Window& window) {
    const Opened opened(*this, window);
    co_await scheduler_.until([&window] { return window.is_closed(); });
}

std::size_t WindowStack::size() const {
    return static_cast<std::size_t>(
        std::count_if(windows_.begin(), windows_.end(),
                      [](const Window* window) { return !window->is_closed(); }));
}

Window* WindowStack::top() const {
    const auto found = std::find_if(windows_.rbegin(), windows_.rend(),
                                    [](const Window* window) { return !window->is_closed(); });
    return found != windows_.rend() ? *found : nullptr;
}

void WindowStack::close_all() {
    for (Window* window : windows_) {
        window->close();
    }
}

void WindowStack::frame(Ui& ui) {
    std::vector<Window*> open;
    if (background_ != nullptr) {
        open.push_back(background_);
    }
    std::copy_if(windows_.begin(), windows_.end(), std::back_inserter(open),
                 [](const Window* window) { return !window->is_closed(); });
    if (open.empty()) {
        return;
    }
    const auto alone = std::find_if(open.rbegin(), open.rend(),
                                    [](const Window* window) { return window->hides_others(); });
    if (alone != open.rend()) {
        const auto first = open.begin() + (background_ != nullptr ? 1 : 0);
        open.erase(first, alone.base() - 1);
    }
    for (Window* window : open) {
        window->number_ = window->number_ != 0 ? window->number_ : ui.new_window();
    }
    const int top = open.back()->number_;
    ui.set_window(top);
    if (std::exchange(top_, top) != top) {
        ui.forget_press();
    }
    for (Window* window : open) {
        ui.forget_focus();
        ui.set_active(window == open.back() && !window->is_busy());
        window->frame(ui);
    }
}

}  // namespace ors::app
