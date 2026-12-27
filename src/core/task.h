// Rules that wait: for an answer of the player, for the end of an animation.
//
//     Task<> leave_map(Host& host) {
//         if (co_await host.ask(question) == Button::Yes) {
//             ...
//         }
//     }
//
// Nothing blocks: while a rule waits, frames go on.
#pragma once

#include <coroutine>
#include <cstddef>
#include <exception>
#include <functional>
#include <optional>
#include <utility>
#include <vector>

namespace ors::core {

template <class T>
class Task;

namespace detail {

struct PromiseBase {
    std::coroutine_handle<> caller;

    struct Final {
        bool await_ready() noexcept { return false; }
        template <class Promise>
        void await_suspend(std::coroutine_handle<Promise> finished) noexcept {
            // The caller usually destroys this coroutine, so nothing here is touched afterwards.
            if (const std::coroutine_handle<> next = finished.promise().caller) {
                next.resume();
            }
        }
        void await_resume() noexcept {}
    };

    std::suspend_always initial_suspend() noexcept { return {}; }
    Final final_suspend() noexcept { return {}; }
    void unhandled_exception() noexcept { std::terminate(); }
};

template <class T>
struct Promise : PromiseBase {
    std::optional<T> value;

    Task<T> get_return_object();
    void return_value(T result) { value = std::move(result); }
    T take() { return std::move(*value); }
};

template <>
struct Promise<void> : PromiseBase {
    Task<void> get_return_object();
    void return_void() noexcept {}
    void take() noexcept {}
};

}  // namespace detail

/// A call of a rule. It does nothing until somebody waits for it with co_await, or start() is
/// called for the outermost one. Destroying it stops the rule together with all rules it called.
template <class T = void>
class [[nodiscard]] Task {
public:
    using promise_type = detail::Promise<T>;
    using Handle = std::coroutine_handle<promise_type>;

    Task() = default;
    explicit Task(Handle handle) : handle_(handle) {}
    Task(Task&& other) noexcept : handle_(std::exchange(other.handle_, {})) {}
    Task& operator=(Task&& other) noexcept {
        std::swap(handle_, other.handle_);
        return *this;
    }
    ~Task() {
        if (handle_) {
            handle_.destroy();
        }
    }

    explicit operator bool() const { return handle_ != nullptr; }
    void start() { handle_.resume(); }
    bool done() const { return !handle_ || handle_.done(); }
    /// The result of a finished task that was started by hand.
    T result() { return handle_.promise().take(); }

    // For co_await. The called rule runs right here, on the stack of the caller, until it has to
    // wait. If it never does, the caller goes on at once, so long loops need no extra memory.
    bool await_ready() {
        handle_.resume();
        return handle_.done();
    }
    void await_suspend(std::coroutine_handle<> caller) noexcept {
        handle_.promise().caller = caller;
    }
    T await_resume() { return handle_.promise().take(); }

private:
    Handle handle_;
};

template <class T>
Task<T> detail::Promise<T>::get_return_object() {
    return Task<T>(std::coroutine_handle<Promise>::from_promise(*this));
}

inline Task<void> detail::Promise<void>::get_return_object() {
    return Task<void>(std::coroutine_handle<Promise>::from_promise(*this));
}

/// Continues the rules when what they wait for has happened.
class Scheduler {
public:
    class Wait {
    public:
        Wait(Scheduler& scheduler, std::function<bool()> happened)
            : scheduler_(scheduler), happened_(std::move(happened)) {}
        ~Wait() { std::erase(scheduler_.waits_, this); }
        Wait(const Wait&) = delete;
        Wait& operator=(const Wait&) = delete;

        bool await_ready() const { return happened_(); }
        void await_suspend(std::coroutine_handle<> rule) {
            rule_ = rule;
            scheduler_.waits_.push_back(this);
        }
        void await_resume() const noexcept {}

    private:
        friend class Scheduler;
        Scheduler& scheduler_;
        std::function<bool()> happened_;
        std::coroutine_handle<> rule_;
    };

    /// co_await scheduler.until([&] { return window.is_closed(); });
    [[nodiscard]] Wait until(std::function<bool()> happened) {
        return {*this, std::move(happened)};
    }

    /// Call it once per frame.
    void update() {
        while (Wait* wait = find_happened()) {
            std::erase(waits_, wait);
            wait->rule_.resume();  // may add and remove other waits
        }
    }

    bool idle() const { return waits_.empty(); }

private:
    Wait* find_happened() const {
        for (Wait* wait : waits_) {
            if (wait->happened_()) {
                return wait;
            }
        }
        return nullptr;
    }

    std::vector<Wait*> waits_;
};

}  // namespace ors::core
