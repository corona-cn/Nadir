#pragma once
#include "../../../../../src/nadir/exec/primitive/thread/Thread.hpp"

#include <assert.h>
#include <stdlib.h>
#include <string.h>

namespace Nadir::include::exec::primitive::thread {
    class Thread {
        public:
            Thread() {
                memset(&this->storage, 0, sizeof(this->storage));
                if (!src::exec::primitive::thread::Thread_init(&this->storage)) {
                    assert(false);
                    abort();
                }
            }
            ~Thread() {
                if (!src::exec::primitive::thread::Thread_destroy(&this->storage)) {
                    assert(false);
                    abort();
                }
            }
            Thread(const Thread&) = delete;
            Thread(Thread&&) = delete;
            Thread& operator = (const Thread&) = delete;
            Thread& operator = (Thread&&) = delete;


            auto start(const src::exec::primitive::thread::Thread::ThreadEnterCallback inThreadEnterCallback, void* const inExternal) -> bool {
                return src::exec::primitive::thread::Thread_start(&this->storage, inThreadEnterCallback, inExternal);
            }
            auto join() -> bool {
                return src::exec::primitive::thread::Thread_join(&this->storage);
            }
            auto detach() -> bool {
                return src::exec::primitive::thread::Thread_detach(&this->storage);
            }
            auto valid() const -> bool {
                return src::exec::primitive::thread::Thread_valid(&this->storage);
            }
            auto started() const -> bool {
                return src::exec::primitive::thread::Thread_started(&this->storage);
            }
        private:
            struct src::exec::primitive::thread::Thread storage;
    };
}