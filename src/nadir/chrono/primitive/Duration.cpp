#include "Duration.hpp"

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
        return Duration_fromns(inMicroseconds * Internal::NANOSECONDS_PER_MICROSECOND);
    }
    auto Duration_fromms(const i64 inMilliseconds) -> struct Duration {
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
        return Duration_fromns(inLeft.nanoseconds + inRight.nanoseconds);
    }
    auto Duration_sub(const struct Duration inLeft, const struct Duration inRight) -> struct Duration {
        return Duration_fromns(inLeft.nanoseconds - inRight.nanoseconds);
    }

    auto Duration_neg(const struct Duration inSelf) -> struct Duration {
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