#include "MonotonicInstant.hpp"
#include "clock/MonotonicClock.hpp"
#include "../../../../common/CommonMacro.hpp"

#include <stdint.h>

namespace Nadir::src::chrono::primitive {
    auto MonotonicInstant_fromns(const i64 inNanoseconds) -> struct MonotonicInstant {
        struct MonotonicInstant result;
        result.nanoseconds = inNanoseconds;

        return result;
    }


    auto MonotonicInstant_now() -> struct MonotonicInstant {
        const u64 nanoseconds = clock::MonotonicClock::nowns();
        MACRO_ENFORCE(nanoseconds <= ((u64) INT64_MAX));

        return MonotonicInstant_fromns((i64) nanoseconds);
    }

    auto MonotonicInstant_tons(const struct MonotonicInstant inSelf) -> i64 {
        return inSelf.nanoseconds;
    }

    auto MonotonicInstant_add(const struct MonotonicInstant inSelf, const struct Duration inDuration) -> struct MonotonicInstant {
        MACRO_ENFORCE(!((inDuration.nanoseconds > 0) && (inSelf.nanoseconds > (INT64_MAX - inDuration.nanoseconds))));
        MACRO_ENFORCE(!((inDuration.nanoseconds < 0) && (inSelf.nanoseconds < (INT64_MIN - inDuration.nanoseconds))));

        return MonotonicInstant_fromns(inSelf.nanoseconds + inDuration.nanoseconds);
    }
    auto MonotonicInstant_sub(const struct MonotonicInstant inSelf, const struct Duration inDuration) -> struct MonotonicInstant {
        MACRO_ENFORCE(!((inDuration.nanoseconds > 0) && (inSelf.nanoseconds < (INT64_MIN + inDuration.nanoseconds))));
        MACRO_ENFORCE(!((inDuration.nanoseconds < 0) && (inSelf.nanoseconds > (INT64_MAX + inDuration.nanoseconds))));

        return MonotonicInstant_fromns(inSelf.nanoseconds - inDuration.nanoseconds);
    }

    auto MonotonicInstant_diff(const struct MonotonicInstant inLeft, const struct MonotonicInstant inRight) -> struct Duration {
        MACRO_ENFORCE(!((inRight.nanoseconds > 0) && (inLeft.nanoseconds < (INT64_MIN + inRight.nanoseconds))));
        MACRO_ENFORCE(!((inRight.nanoseconds < 0) && (inLeft.nanoseconds > (INT64_MAX + inRight.nanoseconds))));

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