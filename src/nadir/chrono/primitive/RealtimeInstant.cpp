#include "RealtimeInstant.hpp"
#include "clock/RealtimeClock.hpp"

namespace Nadir::src::chrono::primitive {
    auto RealtimeInstant_fromns(const i64 inNanoseconds) -> struct RealtimeInstant {
        struct RealtimeInstant result;
        result.nanoseconds = inNanoseconds;

        return result;
    }

    auto RealtimeInstant_now() -> struct RealtimeInstant {
        return RealtimeInstant_fromns((i64) clock::RealtimeClock_nowns());
    }

    auto RealtimeInstant_tons(const struct RealtimeInstant inSelf) -> i64 {
        return inSelf.nanoseconds;
    }

    auto RealtimeInstant_add(const struct RealtimeInstant inSelf, const struct Duration inDuration) -> struct RealtimeInstant {
        return RealtimeInstant_fromns(inSelf.nanoseconds + inDuration.nanoseconds);
    }
    auto RealtimeInstant_sub(const struct RealtimeInstant inSelf, const struct Duration inDuration) -> struct RealtimeInstant {
        return RealtimeInstant_fromns(inSelf.nanoseconds - inDuration.nanoseconds);
    }

    auto RealtimeInstant_diff(const struct RealtimeInstant inLeft, const struct RealtimeInstant inRight) -> struct Duration {
        return Duration_fromns(inLeft.nanoseconds - inRight.nanoseconds);
    }

    auto RealtimeInstant_equal(const struct RealtimeInstant inLeft, const struct RealtimeInstant inRight) -> bool {
        return inLeft.nanoseconds == inRight.nanoseconds;
    }
    auto RealtimeInstant_less(const struct RealtimeInstant inLeft, const struct RealtimeInstant inRight) -> bool {
        return inLeft.nanoseconds < inRight.nanoseconds;
    }
    auto RealtimeInstant_greater(const struct RealtimeInstant inLeft, const struct RealtimeInstant inRight) -> bool {
        return inLeft.nanoseconds > inRight.nanoseconds;
    }
}