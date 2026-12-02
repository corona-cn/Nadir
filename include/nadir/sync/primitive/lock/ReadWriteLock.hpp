#pragma once
#include "../../../../../src/nadir/sync/primitive/lock/ReadWriteLock.hpp"

namespace Nadir::include::sync::primitive::lock {
    using namespace src::sync::primitive::lock;

    class ReadWriteLock {
        public:
            ReadWriteLock() {
                ReadWriteLock_init(&this->storage);
            }
            ~ReadWriteLock() {
                ReadWriteLock_destroy(&this->storage);
            }
            ReadWriteLock(const ReadWriteLock&) = delete;
            ReadWriteLock(ReadWriteLock&&) = delete;
            ReadWriteLock& operator = (const ReadWriteLock&) = delete;
            ReadWriteLock& operator = (ReadWriteLock&&) = delete;

            auto readlock() -> bool {
                return ReadWriteLock_readlock(&this->storage);
            }
            auto readunlock() -> bool {
                return ReadWriteLock_readunlock(&this->storage);
            }
            auto tryreadlock() -> bool {
                return ReadWriteLock_tryreadlock(&this->storage);
            }

            auto writelock() -> bool {
                return ReadWriteLock_writelock(&this->storage);
            }
            auto writeunlock() -> bool {
                return ReadWriteLock_writeunlock(&this->storage);
            }
            auto trywritelock() -> bool {
                return ReadWriteLock_trywritelock(&this->storage);
            }

        private:
            struct src::sync::primitive::lock::ReadWriteLock storage;
    };
}