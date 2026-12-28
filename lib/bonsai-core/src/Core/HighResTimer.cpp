#include "HighResTimer.hpp"

namespace Bonsai
{
    void HighResTimer::Tick()
    {
        _t2 = _t1;
        _t1 = Clock::now();
    }

    double HighResTimer::GetDeltaTimeSeconds() const
    {
        DurationNanoseconds const deltaNanos = _t1 - _t2;
        return std::chrono::duration_cast<DurationSeconds>(deltaNanos).count();
    }
} // namespace Bonsai
