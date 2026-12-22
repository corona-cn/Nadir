#pragma once
#include "../../../../../common/CommonPrimitive.hpp"
#include "../../primitive/Screener.hpp"
#include "../../../chrono/primitive/Duration.hpp"
#include "../../../chrono/primitive/MonotonicInstant.hpp"

namespace Nadir::src::sync::pattern::latch {
    struct Latch {
        bool valid;

        alignas(4) u32 remainingCount;
        bool opened;

        alignas(8) u64 waiterCount;

        struct primitive::Screener screener;
    };


    auto Latch_init(struct Latch* inSelf, const u32 inCount) -> void;
    auto Latch_destroy(struct Latch* inSelf) -> void;


    auto Latch_countdown(struct Latch* inSelf) -> void;
    auto Latch_wait(struct Latch* inSelf) -> void;
    auto Latch_tryWait(const struct Latch* inSelf) -> bool;
    auto Latch_waitFor(struct Latch* inSelf, const struct chrono::primitive::Duration inTimeout) -> bool;
    auto Latch_waitUntil(struct Latch* inSelf, const struct chrono::primitive::MonotonicInstant inDeadline) -> bool;
}