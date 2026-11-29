#pragma once
#ifndef BONSAI_HIGH_RES_TIMER_HPP
#define BONSAI_HIGH_RES_TIMER_HPP

#include <chrono>

namespace Bonsai
{
    /// @brief The HighResTimer wraps std::chrono to provide a simple timer interface.
    class HighResTimer
    {
    public:
        using Clock = std::chrono::steady_clock;
        using DurationNanoseconds = std::chrono::duration<double, std::nano>;
        using DurationSeconds = std::chrono::duration<double, std::ratio<1, 1>>;
        using TimePoint = std::chrono::time_point<Clock, DurationNanoseconds>;

        /// @brief Tick the timer state, updating the stored time delta.
        void Tick();

        /// @brief Get the stored time delta in seconds.
        /// @return The stored time delta in seconds.
        double GetDeltaTimeSeconds() const;

    private:
        TimePoint _t1 = Clock::now();
        TimePoint _t2 = _t1;
    };
} // namespace Bonsai

#endif //BONSAI_HIGH_RES_TIMER_HPP
