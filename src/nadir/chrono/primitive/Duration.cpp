#include "Duration.hpp"
#include "../../../../common/CommonMacro.hpp"

#include <stdint.h>

namespace Nadir::src::chrono::primitive {
    namespace {
        namespace Internal {
            namespace {
                constexpr i64 NANOSECONDS_PER_MICROSECOND = 1000;
                constexpr i64 NANOSECONDS_PER_MILLISECOND = 1000000;
            }
        }
    }


    auto Duration_fromns(const i64 inNanoseconds) -> struct Duration {
        struct Duration result;
        result.nanoseconds = inNanoseconds;

        return result;
    }
    auto Duration_fromus(const i64 inMicroseconds) -> struct Duration {
        MACRO_ENFORCE(inMicroseconds >= (INT64_MIN / Internal::NANOSECONDS_PER_MICROSECOND));
        MACRO_ENFORCE(inMicroseconds <= (INT64_MAX / Internal::NANOSECONDS_PER_MICROSECOND));

        return Duration_fromns(inMicroseconds * Internal::NANOSECONDS_PER_MICROSECOND);
    }
    auto Duration_fromms(const i64 inMilliseconds) -> struct Duration {
        MACRO_ENFORCE(inMilliseconds >= (INT64_MIN / Internal::NANOSECONDS_PER_MILLISECOND));
        MACRO_ENFORCE(inMilliseconds <= (INT64_MAX / Internal::NANOSECONDS_PER_MILLISECOND));

        return Duration_fromns(inMilliseconds * Internal::NANOSECONDS_PER_MILLISECOND);
    }


    auto Duration_tons(const struct Duration inSelf) -> i64 {
        return inSelf.nanoseconds;
    }
    auto Duration_tous(const struct Duration inSelf) -> i64 {
        return inSelf.nanoseconds / Internal::NANOSECONDS_PER_MICROSECOND;
    }
    auto Duration_toms(const struct Duration inSelf) -> i64 {
        return inSelf.nanoseconds / Internal::NANOSECONDS_PER_MILLISECOND;
    }

    auto Duration_add(const struct Duration inLeft, const struct Duration inRight) -> struct Duration {
        MACRO_ENFORCE(!((inRight.nanoseconds > 0) && (inLeft.nanoseconds > (INT64_MAX - inRight.nanoseconds))));
        MACRO_ENFORCE(!((inRight.nanoseconds < 0) && (inLeft.nanoseconds < (INT64_MIN - inRight.nanoseconds))));

        return Duration_fromns(inLeft.nanoseconds + inRight.nanoseconds);
    }
    auto Duration_sub(const struct Duration inLeft, const struct Duration inRight) -> struct Duration {
        MACRO_ENFORCE(!((inRight.nanoseconds > 0) && (inLeft.nanoseconds < (INT64_MIN + inRight.nanoseconds))));
        MACRO_ENFORCE(!((inRight.nanoseconds < 0) && (inLeft.nanoseconds > (INT64_MAX + inRight.nanoseconds))));

        return Duration_fromns(inLeft.nanoseconds - inRight.nanoseconds);
    }

    auto Duration_neg(const struct Duration inSelf) -> struct Duration {
        MACRO_ENFORCE(inSelf.nanoseconds != INT64_MIN);

        return Duration_fromns(-inSelf.nanoseconds);
    }

    auto Duration_equal(const struct Duration inLeft, const struct Duration inRight) -> bool {
        return inLeft.nanoseconds == inRight.nanoseconds;
    }
    auto Duration_less(const struct Duration inLeft, const struct Duration inRight) -> bool {
        return inLeft.nanoseconds < inRight.nanoseconds;
    }
    auto Duration_greater(const struct Duration inLeft, const struct Duration inRight) -> bool {
        return inLeft.nanoseconds > inRight.nanoseconds;
    }
}