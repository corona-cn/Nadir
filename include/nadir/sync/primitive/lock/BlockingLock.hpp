#pragma once
#include "../../../../../src/nadir/sync/primitive/lock/BlockingLock.hpp"

#include <string.h>

namespace Nadir::include::sync::primitive::lock {
    class BlockingLock {
        public:
            BlockingLock() {
                memset(&(this->storage), 0, sizeof(this->storage));

                src::sync::primitive::lock::BlockingLock_init(&(this->storage));
            }
            ~BlockingLock() {
                src::sync::primitive::lock::BlockingLock_destroy(&(this->storage));
            }
            BlockingLock(const class BlockingLock&) = delete;
            BlockingLock(class BlockingLock&&) = delete;
            class BlockingLock& operator = (const class BlockingLock&) = delete;
            class BlockingLock& operator = (class BlockingLock&&) = delete;


            auto lock() -> void {
                src::sync::primitive::lock::BlockingLock_lock(&(this->storage));
            }
            auto unlock() -> void {
                src::sync::primitive::lock::BlockingLock_unlock(&(this->storage));
            }
            auto tryLock() -> bool {
                return src::sync::primitive::lock::BlockingLock_tryLock(&(this->storage));
            }
        private:
            struct src::sync::primitive::lock::BlockingLock storage;
    };
}


using BlockingLock = class Nadir::include::sync::primitive::lock::BlockingLock;