#include <chrono>
#include <cstdio>
#include <thread>

void process()
{
    using Clock = std::chrono::steady_clock;

    auto start = Clock::now();

    ScopeGuard timer{ [start] noexcept {
        auto elapsed = Clock::now() - start;

        auto ms =
            std::chrono::duration<double, std::milli>{
                elapsed
            }.count();

        std::printf("Elapsed: %.3f ms\n", ms);
    } };

    std::this_thread::sleep_for(
        std::chrono::milliseconds{ 200 });
}
