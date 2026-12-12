#pragma once
#include "../../../../../common/CommonMacro.hpp"
#include "../../../../../common/CommonPrimitive.hpp"
#include "../../../../../src/nadir/chrono/primitive/clock/MonotonicClock.hpp"

namespace Nadir::include::chrono::primitive::clock {
    namespace MonotonicClock {
        MACRO_FORCE_INLINE
        auto nowns() -> u64 {
            return src::chrono::primitive::clock::MonotonicClock_nowns();
        }
        MACRO_FORCE_INLINE
        auto nowus() -> u64 {
            return src::chrono::primitive::clock::MonotonicClock_nowus();
        }
        MACRO_FORCE_INLINE
        auto nowms() -> u64 {
            return src::chrono::primitive::clock::MonotonicClock_nowms();
        }

        MACRO_FORCE_INLINE
        auto resolutionns() -> u64 {
            return src::chrono::primitive::clock::MonotonicClock_resolutionns();
        }
    }
}