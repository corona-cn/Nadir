#pragma once
#include "../../../../../common/CommonPrimitive.hpp"

namespace Nadir::src::sync::primitive::lock {
    struct SpinLock {
        bool valid;

        alignas(4) u32 state;
    };


    auto SpinLock_init(struct SpinLock* inSelf) -> void;
    auto SpinLock_destroy(struct SpinLock* inSelf) -> void;


    auto SpinLock_lock(struct SpinLock* inSelf) -> void;
    auto SpinLock_unlock(struct SpinLock* inSelf) -> void;
    auto SpinLock_tryLock(struct SpinLock* inSelf) -> bool;
}