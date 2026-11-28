#pragma once
#include "../../../../common/CommonMacro.hpp"
#include "../../../../src/nadir/chrono/clock/MonotonicClock.hpp"

namespace Nadir::include::chrono::clock {
    MACRO_FORCE_INLINE
    auto nowMs() -> u64 {
        return src::chrono::clock::MonotonicClock_nowMs();
    }
}
