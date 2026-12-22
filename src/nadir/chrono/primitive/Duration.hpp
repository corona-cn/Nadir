#pragma once
#include "../../../../common/CommonPrimitive.hpp"

namespace Nadir::src::chrono::primitive {
    struct Duration {
        alignas(8) i64 nanoseconds;
    };


    auto Duration_fromns(const i64 inNanoseconds) -> struct Duration;
    auto Duration_fromus(const i64 inMicroseconds) -> struct Duration;
    auto Duration_fromms(const i64 inMilliseconds) -> struct Duration;


    auto Duration_tons(const struct Duration inSelf) -> i64;
    auto Duration_tous(const struct Duration inSelf) -> i64;
    auto Duration_toms(const struct Duration inSelf) -> i64;

    auto Duration_add(const struct Duration inLeft, const struct Duration inRight) -> struct Duration;
    auto Duration_sub(const struct Duration inLeft, const struct Duration inRight) -> struct Duration;

    auto Duration_neg(const struct Duration inSelf) -> struct Duration;

    auto Duration_equal(const struct Duration inLeft, const struct Duration inRight) -> bool;
    auto Duration_less(const struct Duration inLeft, const struct Duration inRight) -> bool;
    auto Duration_greater(const struct Duration inLeft, const struct Duration inRight) -> bool;
}