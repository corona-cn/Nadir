#pragma once
#include "../../../../../src/nadir/sync/primitive/lock/ReadWriteLock.hpp"

#include <string.h>

namespace Nadir::include::sync::primitive::lock {
    class ReadWriteLock {
        public:
            ReadWriteLock() {
                memset(&this->storage, 0, sizeof(this->storage));

                src::sync::primitive::lock::ReadWriteLock_init(&this->storage);
            }
            ~ReadWriteLock() {
                src::sync::primitive::lock::ReadWriteLock_destroy(&this->storage);
            }
            ReadWriteLock(const ReadWriteLock&) = delete;
            ReadWriteLock(ReadWriteLock&&) = delete;
            ReadWriteLock& operator = (const ReadWriteLock&) = delete;
            ReadWriteLock& operator = (ReadWriteLock&&) = delete;


            auto readlock() -> void {
                src::sync::primitive::lock::ReadWriteLock_readlock(&this->storage);
            }
            auto readunlock() -> void {
                src::sync::primitive::lock::ReadWriteLock_readunlock(&this->storage);
            }
            auto tryreadlock() -> bool {
                return src::sync::primitive::lock::ReadWriteLock_tryreadlock(&this->storage);
            }

            auto writelock() -> void {
                src::sync::primitive::lock::ReadWriteLock_writelock(&this->storage);
            }
            auto writeunlock() -> void {
                src::sync::primitive::lock::ReadWriteLock_writeunlock(&this->storage);
            }
            auto trywritelock() -> bool {
                return src::sync::primitive::lock::ReadWriteLock_trywritelock(&this->storage);
            }
        private:
            struct src::sync::primitive::lock::ReadWriteLock storage;
    };
}


using ReadWriteLock = class Nadir::include::sync::primitive::lock::ReadWriteLock;