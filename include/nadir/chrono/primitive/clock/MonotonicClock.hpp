#pragma once
#include "../../../../../common/CommonMacro.hpp"
#include "../../../../../src/nadir/chrono/primitive/clock/MonotonicClock.hpp"

namespace Nadir::include::chrono::primitive::clock {
    using namespace src::chrono::primitive::clock;

    namespace MonotonicClock {
        MACRO_FORCE_INLINE
        auto nowms() -> u64 {
            return MonotonicClock_nowms();
        }
    }
}