#pragma once
#include "../../../../common/CommonPrimitive.hpp"

namespace Nadir::src::sync::primitive {
    struct Screener {
        alignas(4) u32 epoch;
    };

    auto Screener_init(struct Screener* inSelf) -> bool;
    auto Screener_destroy(struct Screener* inSelf) -> bool;

    auto Screener_screen(struct Screener* inSelf, const bool* inPassCondition) -> void;
    auto Screener_screenms(struct Screener* inSelf, const bool* inPassCondition, const u64 inTimeoutMilliseconds) -> bool;
    auto Screener_rescreen(struct Screener* inSelf) -> void;
}
