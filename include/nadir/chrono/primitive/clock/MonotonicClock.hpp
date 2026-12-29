#pragma once
#include "../../../../../common/CommonMacro.hpp"
#include "../../../../../common/CommonPrimitive.hpp"
#include "../../../../../src/nadir/chrono/primitive/clock/MonotonicClock.hpp"

namespace Nadir::include::chrono::primitive::clock {
    namespace MonotonicClock {
        MACRO_FORCE_INLINE
        auto nowns() -> u64 {
            return src::chrono::primitive::clock::MonotonicClock::nowns();
        }
        MACRO_FORCE_INLINE
        auto nowus() -> u64 {
            return src::chrono::primitive::clock::MonotonicClock::nowus();
        }
        MACRO_FORCE_INLINE
        auto nowms() -> u64 {
            return src::chrono::primitive::clock::MonotonicClock::nowms();
        }

        MACRO_FORCE_INLINE
        auto resolutionNs() -> u64 {
            return src::chrono::primitive::clock::MonotonicClock::resolutionNs();
        }
    }
}