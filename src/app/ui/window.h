// Windows on top of each other. A rule opens a window and waits until the player closes it.
#pragma once

#include <cstddef>
#include <optional>
#include <utility>
#include <vector>

#include "app/ui/ui.h"
#include "core/task.h"

namespace ors::app {

class Window {
public:
    Window() = default;
    virtual ~Window() = default;
    Window(const Window&) = delete;
    Window& operator=(const Window&) = delete;

    /// Draws the window and reacts to the input, once per frame.
    virtual void frame(Ui& ui) = 0;

    /// The rules do what the player has asked for, meanwhile the window does not see the input.
    virtual bool is_busy() const { return false; }
    /// Other windows are not drawn while this one is over them, only the background is.
    virtual bool hides_others() const { return false; }

    bool is_closed() const { return closed_; }
    void close() { closed_ = true; }

private:
    friend class WindowStack;
    bool closed_ = false;
    int number_ = 0;  // see Ui::window
};

/// A window that stays open while the rules do what the player wants. Meanwhile it does not take
/// new requests.
template <class Request>
class AskingWindow : public Window {
public:
    bool has_request() const { return request_ && !busy_; }
    bool is_busy() const override { return request_ || busy_; }
    Request take_request() {
        busy_ = true;
        return *std::exchange(request_, std::nullopt);
    }
    /// The rules have done it.
    virtual void go_on() {
        busy_ = false;
        request_.reset();
    }

protected:
    void ask(Request request) { request_ = std::move(request); }

private:
    std::optional<Request> request_;
    bool busy_ = false;
};

class WindowStack {
public:
    explicit WindowStack(core::Scheduler& scheduler) : scheduler_(scheduler) {}

    /// Puts the window on top and waits until it is closed. The window belongs to the caller:
    ///
    ///     DialogWindow window(dialog);
    ///     co_await windows.show(window);
    ///     co_return window.answer();
    core::Task<> show(Window& window);

    /// The same for a window that asks for something. `carry_out` is a rule that gets the request:
    ///
    ///     co_await windows.run(window, [&](ShopWindow::Request request) -> core::Task<> { ... });
    template <class Request, class CarryOut>
    core::Task<> run(AskingWindow<Request>& window, CarryOut carry_out) {
        const Opened opened(*this, window);
        while (!window.is_closed()) {
            co_await scheduler_.until([&] { return window.is_closed() || window.has_request(); });
            if (window.has_request()) {
                co_await carry_out(window.take_request());
                window.go_on();
            }
        }
    }

    /// The lowest window, it is never closed and nobody waits for it.
    void set_background(Window* window) { background_ = window; }

    void frame(Ui& ui);
    /// How many windows are open, without the background.
    std::size_t size() const;
    bool empty() const { return size() == 0; }
    /// The one that reacts to the player, null if there is only the background.
    Window* top() const;
    /// The rules that have opened the windows go on.
    void close_all();

private:
    /// Keeps a window on the screen. It goes away also when the game stops while a rule waits.
    class Opened {
    public:
        Opened(WindowStack& stack, Window& window) : stack_(stack), window_(window) {
            stack_.windows_.push_back(&window_);
        }
        ~Opened() { std::erase(stack_.windows_, &window_); }
        Opened(const Opened&) = delete;
        Opened& operator=(const Opened&) = delete;

    private:
        WindowStack& stack_;
        Window& window_;
    };

    core::Scheduler& scheduler_;
    Window* background_ = nullptr;
    std::vector<Window*> windows_;
    int top_ = 0;  // the number of that one who has got the input in the last frame
};

}  // namespace ors::app
