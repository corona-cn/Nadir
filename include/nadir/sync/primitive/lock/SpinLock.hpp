#pragma once
#include "../../../../../src/nadir/sync/primitive/lock/SpinLock.hpp"

namespace Nadir::include::sync::primitive::lock {
    class SpinLock {
        public:
            SpinLock() {
                src::sync::primitive::lock::SpinLock_init(&this->storage);
            }
            ~SpinLock() {
                src::sync::primitive::lock::SpinLock_destroy(&this->storage);
            }
            SpinLock(const SpinLock&) = delete;
            SpinLock(SpinLock&&) = delete;
            SpinLock& operator = (const SpinLock&) = delete;
            SpinLock& operator = (SpinLock&&) = delete;

            auto lock() -> bool {
                return src::sync::primitive::lock::SpinLock_lock(&this->storage);
            }
            auto unlock() -> bool {
                return src::sync::primitive::lock::SpinLock_unlock(&this->storage);
            }
            auto trylock() -> bool {
                return src::sync::primitive::lock::SpinLock_trylock(&this->storage);
            }

        private:
            struct src::sync::primitive::lock::SpinLock storage;
    };
}