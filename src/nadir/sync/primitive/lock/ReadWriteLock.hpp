#pragma once
#include "../../../../../common/CommonPrimitive.hpp"

namespace Nadir::src::sync::primitive::lock {
    struct ReadWriteLock {
        bool valid;

        alignas(8) u8 storage[200];
    };


    auto ReadWriteLock_init(struct ReadWriteLock* inSelf) -> void;
    auto ReadWriteLock_destroy(struct ReadWriteLock* inSelf) -> void;


    auto ReadWriteLock_readLock(struct ReadWriteLock* inSelf) -> void;
    auto ReadWriteLock_readUnlock(struct ReadWriteLock* inSelf) -> void;
    auto ReadWriteLock_tryReadLock(struct ReadWriteLock* inSelf) -> bool;

    auto ReadWriteLock_writeLock(struct ReadWriteLock* inSelf) -> void;
    auto ReadWriteLock_writeUnlock(struct ReadWriteLock* inSelf) -> void;
    auto ReadWriteLock_tryWriteLock(struct ReadWriteLock* inSelf) -> bool;
}