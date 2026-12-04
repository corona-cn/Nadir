#pragma once
#include "../../../../../src/nadir/sync/primitive/lock/BlockingLock.hpp"

namespace Nadir::include::sync::primitive::lock {
    class BlockingLock {
        public:
            BlockingLock() {
                src::sync::primitive::lock::BlockingLock_init(&this->storage);
            }
            ~BlockingLock() {
                src::sync::primitive::lock::BlockingLock_destroy(&this->storage);
            }
            BlockingLock(const BlockingLock&) = delete;
            BlockingLock(BlockingLock&&) = delete;
            BlockingLock& operator = (const BlockingLock&) = delete;
            BlockingLock& operator = (BlockingLock&&) = delete;


            auto lock() -> bool {
                return src::sync::primitive::lock::BlockingLock_lock(&this->storage);
            }
            auto unlock() -> bool {
                return src::sync::primitive::lock::BlockingLock_unlock(&this->storage);
            }
            auto trylock() -> bool {
                return src::sync::primitive::lock::BlockingLock_trylock(&this->storage);
            }
        private:
            struct src::sync::primitive::lock::BlockingLock storage;
    };
}