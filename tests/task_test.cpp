#include "core/task.h"

#include <doctest/doctest.h>

#include <cstdint>
#include <memory>
#include <string>

namespace {

using ors::core::Scheduler;
using ors::core::Task;

// Like nested triggers: every level waits for an answer, calls the next one and waits again.
Task<int> nested(Scheduler& scheduler, const int& frame, int depth, std::string& log) {
    const int asked = frame;
    log += std::to_string(depth);
    co_await scheduler.until([&frame, asked] { return frame >= asked + 2; });
    int sum = depth;
    if (depth < 4) {
        sum += co_await nested(scheduler, frame, depth + 1, log);
    }
    co_await scheduler.until([&frame, asked] { return frame >= asked + 3; });
    log += static_cast<char>('a' + depth);
    co_return sum;
}

Task<int> short_rule(int value) { co_return value; }

Task<std::int64_t> long_loop(int count) {
    std::int64_t sum = 0;
    for (int i = 0; i < count; ++i) {
        sum += co_await short_rule(i);
    }
    co_return sum;
}

struct Witness {
    int& destroyed;
    ~Witness() { ++destroyed; }
};

Task<> holds_something(Scheduler& scheduler, int& destroyed, int depth) {
    const Witness witness{destroyed};
    if (depth > 0) {
        co_await holds_something(scheduler, destroyed, depth - 1);
    }
    co_await scheduler.until([] { return false; });
}

}  // namespace

TEST_CASE("Nested rules wait for answers while frames go on") {
    Scheduler scheduler;
    int frame = 0;
    std::string log;
    Task<int> task = nested(scheduler, frame, 1, log);
    CHECK(log.empty());  // nothing happens before the start
    task.start();
    while (!task.done()) {
        REQUIRE(frame < 100);
        ++frame;
        scheduler.update();
    }
    CHECK(task.result() == 1 + 2 + 3 + 4);
    CHECK(log == "1234edcb");
    CHECK(frame == 9);  // four times two frames, and one more for the innermost rule
    CHECK(scheduler.idle());
}

TEST_CASE("A long loop of rules that do not wait needs no stack") {
    Task<std::int64_t> task = long_loop(1'000'000);
    task.start();
    REQUIRE(task.done());
    CHECK(task.result() == 499'999'500'000);
}

TEST_CASE("A stopped rule cleans up after itself and the rules it called") {
    Scheduler scheduler;
    int destroyed = 0;
    {
        Task<> task = holds_something(scheduler, destroyed, 3);
        task.start();
        scheduler.update();
        CHECK_FALSE(task.done());
        CHECK(destroyed == 0);
    }
    CHECK(destroyed == 4);
    CHECK(scheduler.idle());
}
