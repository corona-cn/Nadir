#pragma once
#include "../../../../../common/CommonPrimitive.hpp"

namespace Nadir::src::chrono::primitive::clock {
    auto RealtimeClock_nowns() -> u64;
    auto RealtimeClock_nowus() -> u64;
    auto RealtimeClock_nowms() -> u64;

    auto RealtimeClock_resolutionns() -> u64;
}