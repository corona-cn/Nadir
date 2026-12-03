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
        MACRO_FORCE_INLINE
        auto nowus() -> u64 {
            return MonotonicClock_nowus();
        }
        MACRO_FORCE_INLINE
        auto nowns() -> u64 {
            return MonotonicClock_nowns();
        }

        MACRO_FORCE_INLINE
        auto resolutionns() -> u64 {
            return MonotonicClock_resolutionns();
        }
    }
}