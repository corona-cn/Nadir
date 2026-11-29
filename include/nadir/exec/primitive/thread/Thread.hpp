#pragma once
#include "../../../../../src/nadir/exec/primitive/thread/Thread.hpp"

namespace Nadir::include::exec::primitive::thread {
    using namespace src::exec::primitive::thread;

    class Thread {
        public:
            Thread() {
                Thread_init(&this->storage);
            }
            ~Thread() {
                Thread_destroy(&this->storage);
            }
            Thread(const Thread&) = delete;
            Thread(Thread&&) = delete;
            Thread& operator = (const Thread&) = delete;
            Thread& operator = (Thread&&) = delete;

            auto start(const src::exec::primitive::thread::Thread::ThreadEnterCallback inThreadEnterCallback, void* const inExternal) -> bool {
                return Thread_start(&this->storage, inThreadEnterCallback, inExternal);
            }
            auto join() -> bool {
                return Thread_join(&this->storage);
            }
            auto detach() -> bool {
                return Thread_detach(&this->storage);
            }

        private:
            struct src::exec::primitive::thread::Thread storage;
    };
}