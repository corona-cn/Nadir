#pragma once
#include "../../../../../common/CommonMacro.hpp"
#include "../../../../../common/CommonPrimitive.hpp"
#include "../../../../../src/nadir/chrono/primitive/clock/RealtimeClock.hpp"

namespace Nadir::include::chrono::primitive::clock {
    namespace RealtimeClock {
        MACRO_FORCE_INLINE
        auto nowns() -> u64 {
            return src::chrono::primitive::clock::RealtimeClock_nowns();
        }
        MACRO_FORCE_INLINE
        auto nowus() -> u64 {
            return src::chrono::primitive::clock::RealtimeClock_nowus();
        }
        MACRO_FORCE_INLINE
        auto nowms() -> u64 {
            return src::chrono::primitive::clock::RealtimeClock_nowms();
        }

        MACRO_FORCE_INLINE
        auto resolutionns() -> u64 {
            return src::chrono::primitive::clock::RealtimeClock_resolutionns();
        }
    }
}