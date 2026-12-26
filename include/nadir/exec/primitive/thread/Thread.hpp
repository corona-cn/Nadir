#pragma once
#include "../../../../../src/nadir/exec/primitive/thread/Thread.hpp"

#include <string.h>

namespace Nadir::include::exec::primitive::thread {
    class Thread {
        public:
            Thread() {
                memset(&(this->storage), 0, sizeof(this->storage));

                src::exec::primitive::thread::Thread_init(&(this->storage));
            }
            ~Thread() {
                src::exec::primitive::thread::Thread_destroy(&(this->storage));
            }
            Thread(const class Thread&) = delete;
            Thread(class Thread&&) = delete;
            class Thread& operator = (const class Thread&) = delete;
            class Thread& operator = (class Thread&&) = delete;


            auto start(const src::exec::primitive::thread::Thread::ThreadEnterCallback inThreadEnterCallback, void* const inExternal) -> bool {
                return src::exec::primitive::thread::Thread_start(&(this->storage), inThreadEnterCallback, inExternal);
            }
            auto join() -> void {
                src::exec::primitive::thread::Thread_join(&(this->storage));
            }
            auto detach() -> void {
                src::exec::primitive::thread::Thread_detach(&(this->storage));
            }

            auto valid() const -> bool {
                return src::exec::primitive::thread::Thread_valid(&(this->storage));
            }
            auto started() const -> bool {
                return src::exec::primitive::thread::Thread_started(&(this->storage));
            }
        private:
            struct src::exec::primitive::thread::Thread storage;
    };
}


using Thread = class Nadir::include::exec::primitive::thread::Thread;