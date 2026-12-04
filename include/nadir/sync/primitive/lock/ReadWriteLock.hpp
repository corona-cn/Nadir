#pragma once
#include "../../../../../src/nadir/sync/primitive/lock/ReadWriteLock.hpp"

namespace Nadir::include::sync::primitive::lock {
    class ReadWriteLock {
        public:
            ReadWriteLock() {
                src::sync::primitive::lock::ReadWriteLock_init(&this->storage);
            }
            ~ReadWriteLock() {
                src::sync::primitive::lock::ReadWriteLock_destroy(&this->storage);
            }
            ReadWriteLock(const ReadWriteLock&) = delete;
            ReadWriteLock(ReadWriteLock&&) = delete;
            ReadWriteLock& operator = (const ReadWriteLock&) = delete;
            ReadWriteLock& operator = (ReadWriteLock&&) = delete;


            auto readlock() -> bool {
                return src::sync::primitive::lock::ReadWriteLock_readlock(&this->storage);
            }
            auto readunlock() -> bool {
                return src::sync::primitive::lock::ReadWriteLock_readunlock(&this->storage);
            }
            auto tryreadlock() -> bool {
                return src::sync::primitive::lock::ReadWriteLock_tryreadlock(&this->storage);
            }

            auto writelock() -> bool {
                return src::sync::primitive::lock::ReadWriteLock_writelock(&this->storage);
            }
            auto writeunlock() -> bool {
                return src::sync::primitive::lock::ReadWriteLock_writeunlock(&this->storage);
            }
            auto trywritelock() -> bool {
                return src::sync::primitive::lock::ReadWriteLock_trywritelock(&this->storage);
            }
        private:
            struct src::sync::primitive::lock::ReadWriteLock storage;
    };
}