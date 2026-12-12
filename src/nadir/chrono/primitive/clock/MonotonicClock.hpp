#pragma once
#include "../../../../../common/CommonPrimitive.hpp"

namespace Nadir::src::chrono::primitive::clock {
    auto MonotonicClock_nowns() -> u64;
    auto MonotonicClock_nowus() -> u64;
    auto MonotonicClock_nowms() -> u64;

    auto MonotonicClock_resolutionns() -> u64;
}