#pragma once
#include "../../../../../common/CommonPrimitive.hpp"

namespace Nadir::src::chrono::primitive::clock {
    namespace RealtimeClock {
        auto nowns() -> u64;
        auto nowus() -> u64;
        auto nowms() -> u64;

        auto resolutionNs() -> u64;
    }
}