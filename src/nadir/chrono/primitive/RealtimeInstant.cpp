#include "RealtimeInstant.hpp"
#include "clock/RealtimeClock.hpp"
#include "../../../../common/CommonMacro.hpp"

#include <stdint.h>

namespace Nadir::src::chrono::primitive {
    auto RealtimeInstant_fromns(const i64 inNanoseconds) -> struct RealtimeInstant {
        struct RealtimeInstant result;
        result.nanoseconds = inNanoseconds;

        return result;
    }


    auto RealtimeInstant_now() -> struct RealtimeInstant {
        const u64 nanoseconds = clock::RealtimeClock::nowns();
        MACRO_ENFORCE(nanoseconds <= ((u64) INT64_MAX));

        return RealtimeInstant_fromns((i64) nanoseconds);
    }

    auto RealtimeInstant_tons(const struct RealtimeInstant inSelf) -> i64 {
        return inSelf.nanoseconds;
    }

    auto RealtimeInstant_add(const struct RealtimeInstant inSelf, const struct Duration inDuration) -> struct RealtimeInstant {
        MACRO_ENFORCE(!((inDuration.nanoseconds > 0) && (inSelf.nanoseconds > (INT64_MAX - inDuration.nanoseconds))));
        MACRO_ENFORCE(!((inDuration.nanoseconds < 0) && (inSelf.nanoseconds < (INT64_MIN - inDuration.nanoseconds))));

        return RealtimeInstant_fromns(inSelf.nanoseconds + inDuration.nanoseconds);
    }
    auto RealtimeInstant_sub(const struct RealtimeInstant inSelf, const struct Duration inDuration) -> struct RealtimeInstant {
        MACRO_ENFORCE(!((inDuration.nanoseconds > 0) && (inSelf.nanoseconds < (INT64_MIN + inDuration.nanoseconds))));
        MACRO_ENFORCE(!((inDuration.nanoseconds < 0) && (inSelf.nanoseconds > (INT64_MAX + inDuration.nanoseconds))));

        return RealtimeInstant_fromns(inSelf.nanoseconds - inDuration.nanoseconds);
    }

    auto RealtimeInstant_diff(const struct RealtimeInstant inLeft, const struct RealtimeInstant inRight) -> struct Duration {
        MACRO_ENFORCE(!((inRight.nanoseconds > 0) && (inLeft.nanoseconds < (INT64_MIN + inRight.nanoseconds))));
        MACRO_ENFORCE(!((inRight.nanoseconds < 0) && (inLeft.nanoseconds > (INT64_MAX + inRight.nanoseconds))));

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