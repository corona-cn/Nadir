#pragma once
#include "../../../../common/CommonPrimitive.hpp"
#include "Duration.hpp"

namespace Nadir::src::chrono::primitive {
    struct RealtimeInstant {
        alignas(8) i64 nanoseconds;
    };


    auto RealtimeInstant_fromns(const i64 inNanoseconds) -> struct RealtimeInstant;


    auto RealtimeInstant_now() -> struct RealtimeInstant;

    auto RealtimeInstant_tons(const struct RealtimeInstant inSelf) -> i64;

    auto RealtimeInstant_add(const struct RealtimeInstant inSelf, const struct Duration inDuration) -> struct RealtimeInstant;
    auto RealtimeInstant_sub(const struct RealtimeInstant inSelf, const struct Duration inDuration) -> struct RealtimeInstant;

    auto RealtimeInstant_diff(const struct RealtimeInstant inLeft, const struct RealtimeInstant inRight) -> struct Duration;

    auto RealtimeInstant_equal(const struct RealtimeInstant inLeft, const struct RealtimeInstant inRight) -> bool;
    auto RealtimeInstant_less(const struct RealtimeInstant inLeft, const struct RealtimeInstant inRight) -> bool;
    auto RealtimeInstant_greater(const struct RealtimeInstant inLeft, const struct RealtimeInstant inRight) -> bool;
}