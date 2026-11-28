#pragma once
#include "../../../../common/CommonMacro.hpp"
#include "../../../../src/nadir/chrono/clock/MonotonicClock.hpp"

namespace Nadir::include::chrono::clock {
    namespace MonotonicClock {
        MACRO_FORCE_INLINE
        auto nowms() -> u64 {
            return src::chrono::clock::MonotonicClock_nowms();
        }
    }
}