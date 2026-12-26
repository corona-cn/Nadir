#pragma once
#include "../../../../../src/nadir/sync/primitive/lock/ReadWriteLock.hpp"

#include <string.h>

namespace Nadir::include::sync::primitive::lock {
    class ReadWriteLock {
        public:
            ReadWriteLock() {
                memset(&(this->storage), 0, sizeof(this->storage));

                src::sync::primitive::lock::ReadWriteLock_init(&(this->storage));
            }
            ~ReadWriteLock() {
                src::sync::primitive::lock::ReadWriteLock_destroy(&(this->storage));
            }
            ReadWriteLock(const class ReadWriteLock&) = delete;
            ReadWriteLock(class ReadWriteLock&&) = delete;
            class ReadWriteLock& operator = (const class ReadWriteLock&) = delete;
            class ReadWriteLock& operator = (class ReadWriteLock&&) = delete;


            auto readLock() -> void {
                src::sync::primitive::lock::ReadWriteLock_readLock(&(this->storage));
            }
            auto readUnlock() -> void {
                src::sync::primitive::lock::ReadWriteLock_readUnlock(&(this->storage));
            }
            auto tryReadLock() -> bool {
                return src::sync::primitive::lock::ReadWriteLock_tryReadLock(&(this->storage));
            }

            auto writeLock() -> void {
                src::sync::primitive::lock::ReadWriteLock_writeLock(&(this->storage));
            }
            auto writeUnlock() -> void {
                src::sync::primitive::lock::ReadWriteLock_writeUnlock(&(this->storage));
            }
            auto tryWriteLock() -> bool {
                return src::sync::primitive::lock::ReadWriteLock_tryWriteLock(&(this->storage));
            }
        private:
            struct src::sync::primitive::lock::ReadWriteLock storage;
    };
}


using ReadWriteLock = class Nadir::include::sync::primitive::lock::ReadWriteLock;