#pragma once
#include <sys/timerfd.h>
#include <unistd.h>
#include <chrono>
#include <stdexcept>

class Scheduler {
public:
    explicit Scheduler(int frequency_hz) {
        period_ns_ = 1'000'000'000 / frequency_hz;
        tfd_ = timerfd_create(CLOCK_MONOTONIC, 0);
        if (tfd_ == -1) throw std::runtime_error("Failed to create timerfd");

        struct itimerspec timer_spec = {};
        timer_spec.it_interval.tv_sec = 0;
        timer_spec.it_interval.tv_nsec = period_ns_;
        timer_spec.it_value = timer_spec.it_interval;

        if (timerfd_settime(tfd_, 0, &timer_spec, nullptr) == -1) {
            close(tfd_);
            throw std::runtime_error("Failed to set timerfd");
        }
    }

    ~Scheduler() { if (tfd_ != -1) close(tfd_); }

    template <typename TickFunc>
    void run(int iterations, TickFunc&& task) {
        uint64_t missed = 0;
        auto next_expected = std::chrono::steady_clock::now() + std::chrono::nanoseconds(period_ns_);

        for (int i = 0; i < iterations; ++i) {
            if (read(tfd_, &missed, sizeof(missed)) == -1) break;
            
            auto now = std::chrono::steady_clock::now();
            int64_t jitter_ns = std::chrono::duration_cast<std::chrono::nanoseconds>(now - next_expected).count();
            
            task(jitter_ns);

            next_expected += std::chrono::nanoseconds(period_ns_);
        }
    }

private:
    int tfd_;
    int64_t period_ns_;
};