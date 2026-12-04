#include "MonotonicInstant.hpp"
#include "clock/MonotonicClock.hpp"

namespace Nadir::src::chrono::primitive {
    auto MonotonicInstant_fromns(const i64 inNanoseconds) -> struct MonotonicInstant {
        struct MonotonicInstant result;
        result.nanoseconds = inNanoseconds;

        return result;
    }

    auto MonotonicInstant_now() -> struct MonotonicInstant {
        return MonotonicInstant_fromns((i64) clock::MonotonicClock_nowns());
    }

    auto MonotonicInstant_tons(const struct MonotonicInstant inSelf) -> i64 {
        return inSelf.nanoseconds;
    }

    auto MonotonicInstant_add(const struct MonotonicInstant inSelf, const struct Duration inDuration) -> struct MonotonicInstant {
        return MonotonicInstant_fromns(inSelf.nanoseconds + inDuration.nanoseconds);
    }
    auto MonotonicInstant_sub(const struct MonotonicInstant inSelf, const struct Duration inDuration) -> struct MonotonicInstant {
        return MonotonicInstant_fromns(inSelf.nanoseconds - inDuration.nanoseconds);
    }

    auto MonotonicInstant_diff(const struct MonotonicInstant inLeft, const struct MonotonicInstant inRight) -> struct Duration {
        return Duration_fromns(inLeft.nanoseconds - inRight.nanoseconds);
    }

    auto MonotonicInstant_equal(const struct MonotonicInstant inLeft, const struct MonotonicInstant inRight) -> bool {
        return inLeft.nanoseconds == inRight.nanoseconds;
    }
    auto MonotonicInstant_less(const struct MonotonicInstant inLeft, const struct MonotonicInstant inRight) -> bool {
        return inLeft.nanoseconds < inRight.nanoseconds;
    }
    auto MonotonicInstant_greater(const struct MonotonicInstant inLeft, const struct MonotonicInstant inRight) -> bool {
        return inLeft.nanoseconds > inRight.nanoseconds;
    }
}