#pragma once
#include "../../../../common/CommonPrimitive.hpp"
#include "../../chrono/primitive/Duration.hpp"
#include "../../chrono/primitive/MonotonicInstant.hpp"

namespace Nadir::src::sync::primitive {
    struct Screener {
        bool valid;

        alignas(4) u32 epoch;
    };


    auto Screener_init(struct Screener* inSelf) -> void;
    auto Screener_destroy(struct Screener* inSelf) -> void;


    auto Screener_screen(struct Screener* inSelf, const bool* inPassCondition) -> void;
    auto Screener_screenFor(struct Screener* inSelf, const bool* inPassCondition, const struct chrono::primitive::Duration inTimeout) -> bool;
    auto Screener_screenUntil(struct Screener* inSelf, const bool* inPassCondition, const struct chrono::primitive::MonotonicInstant inDeadline) -> bool;
    auto Screener_rescreen(struct Screener* inSelf) -> void;
}