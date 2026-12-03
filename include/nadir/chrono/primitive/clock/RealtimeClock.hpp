#pragma once
#include "../../../../../common/CommonMacro.hpp"
#include "../../../../../src/nadir/chrono/primitive/clock/RealtimeClock.hpp"

namespace Nadir::include::chrono::primitive::clock {
    using namespace src::chrono::primitive::clock;

    namespace RealtimeClock {
        MACRO_FORCE_INLINE
        auto nowms() -> u64 {
            return RealtimeClock_nowms();
        }
        MACRO_FORCE_INLINE
        auto nowus() -> u64 {
            return RealtimeClock_nowus();
        }
        MACRO_FORCE_INLINE
        auto nowns() -> u64 {
            return RealtimeClock_nowns();
        }
    }
}