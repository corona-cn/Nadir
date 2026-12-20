#pragma once
#include "../../../../../common/CommonPrimitive.hpp"

namespace Nadir::src::sync::primitive::lock {
    struct ReadWriteLock {
        bool valid;

        alignas(8) u8 storage[200];
    };


    auto ReadWriteLock_init(struct ReadWriteLock* inSelf) -> void;
    auto ReadWriteLock_destroy(struct ReadWriteLock* inSelf) -> void;

    auto ReadWriteLock_readlock(struct ReadWriteLock* inSelf) -> void;
    auto ReadWriteLock_readunlock(struct ReadWriteLock* inSelf) -> void;
    auto ReadWriteLock_tryreadlock(struct ReadWriteLock* inSelf) -> bool;

    auto ReadWriteLock_writelock(struct ReadWriteLock* inSelf) -> void;
    auto ReadWriteLock_writeunlock(struct ReadWriteLock* inSelf) -> void;
    auto ReadWriteLock_trywritelock(struct ReadWriteLock* inSelf) -> bool;
}