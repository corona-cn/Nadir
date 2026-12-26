#pragma once
#include "../../../../../src/nadir/sync/primitive/lock/SpinLock.hpp"

#include <string.h>

namespace Nadir::include::sync::primitive::lock {
    class SpinLock {
        public:
            SpinLock() {
                memset(&(this->storage), 0, sizeof(this->storage));

                src::sync::primitive::lock::SpinLock_init(&(this->storage));
            }
            ~SpinLock() {
                src::sync::primitive::lock::SpinLock_destroy(&(this->storage));
            }
            SpinLock(const class SpinLock&) = delete;
            SpinLock(class SpinLock&&) = delete;
            class SpinLock& operator = (const class SpinLock&) = delete;
            class SpinLock& operator = (class SpinLock&&) = delete;


            auto lock() -> void {
                src::sync::primitive::lock::SpinLock_lock(&(this->storage));
            }
            auto unlock() -> void {
                src::sync::primitive::lock::SpinLock_unlock(&(this->storage));
            }
            auto tryLock() -> bool {
                return src::sync::primitive::lock::SpinLock_tryLock(&(this->storage));
            }
        private:
            struct src::sync::primitive::lock::SpinLock storage;
    };
}


using SpinLock = class Nadir::include::sync::primitive::lock::SpinLock;