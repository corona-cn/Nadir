#pragma once
#include "../../../../src/nadir/exec/thread/Thread.hpp"

namespace Nadir::include::exec::thread {
    using namespace src::exec::thread;

    class Thread {
        public:
            Thread() {
                src::exec::thread::Thread_init(&this->storage);
            }
            ~Thread() {
                src::exec::thread::Thread_destroy(&this->storage);
            }
            Thread(const Thread&) = delete;
            Thread(Thread&&) = delete;
            Thread& operator = (const Thread&) = delete;
            Thread& operator = (Thread&&) = delete;

            auto start(const src::exec::thread::Thread::ThreadEnterCallback inThreadEnterCallback, void* const inExternal) -> bool {
                return src::exec::thread::Thread_start(&this->storage, inThreadEnterCallback, inExternal);
            }
            auto join() -> bool {
                return src::exec::thread::Thread_join(&this->storage);
            }
            auto detach() -> bool {
                return src::exec::thread::Thread_detach(&this->storage);
            }

        private:
            src::exec::thread::Thread storage;
    };
}