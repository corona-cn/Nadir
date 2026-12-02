#pragma once
#include "../../../../../src/nadir/sync/primitive/lock/SpinLock.hpp"

namespace Nadir::include::sync::primitive::lock {
    using namespace src::sync::primitive::lock;

    class SpinLock {
        public:
            SpinLock() {
                SpinLock_init(&this->storage);
            }
            ~SpinLock() {
                SpinLock_destroy(&this->storage);
            }
            SpinLock(const SpinLock&) = delete;
            SpinLock(SpinLock&&) = delete;
            SpinLock& operator = (const SpinLock&) = delete;
            SpinLock& operator = (SpinLock&&) = delete;

            auto lock() -> bool {
                return SpinLock_lock(&this->storage);
            }
            auto unlock() -> bool {
                return SpinLock_unlock(&this->storage);
            }
            auto trylock() -> bool {
                return SpinLock_trylock(&this->storage);
            }

        private:
            struct src::sync::primitive::lock::SpinLock storage;
    };
}