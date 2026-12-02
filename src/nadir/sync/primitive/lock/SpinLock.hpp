#pragma once
#include "../../../../../common/CommonPrimitive.hpp"

namespace Nadir::src::sync::primitive::lock {
    struct SpinLock {
        bool valid;

        alignas(4) u32 state;
    };

    auto SpinLock_init(struct SpinLock* inSelf) -> bool;
    auto SpinLock_destroy(struct SpinLock* inSelf) -> bool;

    auto SpinLock_lock(struct SpinLock* inSelf) -> bool;
    auto SpinLock_unlock(struct SpinLock* inSelf) -> bool;
    auto SpinLock_trylock(struct SpinLock* inSelf) -> bool;
}