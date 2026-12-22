#pragma once
#include "../../../../common/CommonPrimitive.hpp"
#include "Duration.hpp"

namespace Nadir::src::chrono::primitive {
    struct MonotonicInstant {
        alignas(8) i64 nanoseconds;
    };


    auto MonotonicInstant_fromns(const i64 inNanoseconds) -> struct MonotonicInstant;


    auto MonotonicInstant_now() -> struct MonotonicInstant;

    auto MonotonicInstant_tons(const struct MonotonicInstant inSelf) -> i64;

    auto MonotonicInstant_add(const struct MonotonicInstant inSelf, const struct Duration inDuration) -> struct MonotonicInstant;
    auto MonotonicInstant_sub(const struct MonotonicInstant inSelf, const struct Duration inDuration) -> struct MonotonicInstant;

    auto MonotonicInstant_diff(const struct MonotonicInstant inLeft, const struct MonotonicInstant inRight) -> struct Duration;

    auto MonotonicInstant_equal(const struct MonotonicInstant inLeft, const struct MonotonicInstant inRight) -> bool;
    auto MonotonicInstant_less(const struct MonotonicInstant inLeft, const struct MonotonicInstant inRight) -> bool;
    auto MonotonicInstant_greater(const struct MonotonicInstant inLeft, const struct MonotonicInstant inRight) -> bool;
}