#pragma once
#include "../../../../../common/CommonPrimitive.hpp"

namespace Nadir::src::sync::primitive::lock {
    struct BlockingLock {
        bool valid;

        alignas(8) u8 storage[64];
    };


    auto BlockingLock_init(struct BlockingLock* inSelf) -> void;
    auto BlockingLock_destroy(struct BlockingLock* inSelf) -> void;


    auto BlockingLock_lock(struct BlockingLock* inSelf) -> void;
    auto BlockingLock_unlock(struct BlockingLock* inSelf) -> void;
    auto BlockingLock_tryLock(struct BlockingLock* inSelf) -> bool;
}