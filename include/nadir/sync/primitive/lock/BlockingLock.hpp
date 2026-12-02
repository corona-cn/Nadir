#pragma once
#include "../../../../../src/nadir/sync/primitive/lock/BlockingLock.hpp"

namespace Nadir::include::sync::primitive::lock {
    using namespace src::sync::primitive::lock;

    class BlockingLock {
        public:
            BlockingLock() {
                BlockingLock_init(&this->storage);
            }
            ~BlockingLock() {
                BlockingLock_destroy(&this->storage);
            }
            BlockingLock(const BlockingLock&) = delete;
            BlockingLock(BlockingLock&&) = delete;
            BlockingLock& operator = (const BlockingLock&) = delete;
            BlockingLock& operator = (BlockingLock&&) = delete;

            auto lock() -> bool {
                return BlockingLock_lock(&this->storage);
            }
            auto unlock() -> bool {
                return BlockingLock_unlock(&this->storage);
            }
            auto trylock() -> bool {
                return BlockingLock_trylock(&this->storage);
            }

        private:
            struct src::sync::primitive::lock::BlockingLock storage;
    };
}