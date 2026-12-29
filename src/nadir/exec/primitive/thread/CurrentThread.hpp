#pragma once
#include "../../../../../common/CommonPrimitive.hpp"
#include "../../../chrono/primitive/Duration.hpp"
#include "../../../chrono/primitive/MonotonicInstant.hpp"

namespace Nadir::src::exec::primitive::thread {
    namespace CurrentThread {
        auto id() -> u64;

        auto yield() -> void;
        auto sleepFor(const struct chrono::primitive::Duration inDuration) -> void;
        auto sleepUntil(const struct chrono::primitive::MonotonicInstant inDeadline) -> void;
    }
}