#pragma once
#include "../../../../common/CommonPrimitive.hpp"
#include "../../chrono/primitive/Duration.hpp"
#include "../../chrono/primitive/MonotonicInstant.hpp"

namespace Nadir::src::sync::primitive {
    struct Permit {
        bool valid;

        alignas(4) u32 capacity;
        alignas(4) u32 count;
        alignas(4) u32 waiters;

        alignas(8) u8 storage[128];
    };


    auto Permit_init(struct Permit* inSelf, const u32 inCapacity, const u32 inAvailable) -> void;
    auto Permit_destroy(struct Permit* inSelf) -> void;


    auto Permit_take(struct Permit* inSelf) -> void;
    auto Permit_tryTake(struct Permit* inSelf) -> bool;
    auto Permit_takeFor(struct Permit* inSelf, const struct chrono::primitive::Duration inTimeout) -> bool;
    auto Permit_takeUntil(struct Permit* inSelf, const struct chrono::primitive::MonotonicInstant inDeadline) -> bool;
    auto Permit_give(struct Permit* inSelf) -> void;
}