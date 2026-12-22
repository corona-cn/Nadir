#pragma once
#include "../../../../../common/CommonPrimitive.hpp"
#include "../../../chrono/primitive/Duration.hpp"
#include "../../../chrono/primitive/MonotonicInstant.hpp"

namespace Nadir::src::exec::primitive::thread {
    auto CurrentThread_id() -> u64;

    auto CurrentThread_yield() -> void;
    auto CurrentThread_sleepFor(const struct chrono::primitive::Duration inDuration) -> void;
    auto CurrentThread_sleepUntil(const struct chrono::primitive::MonotonicInstant inDeadline) -> void;
}