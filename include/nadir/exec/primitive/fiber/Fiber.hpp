#pragma once
#include "../../../../../common/CommonPrimitive.hpp"
#include "../../../../../src/nadir/exec/primitive/fiber/Fiber.hpp"

#include <string.h>

namespace Nadir::include::exec::primitive::fiber {
    class Fiber {
        public:
            Fiber() {
                memset(&(this->storage), 0, sizeof(this->storage));

                src::exec::primitive::fiber::Fiber_init(&(this->storage));
            }
            ~Fiber() {
                src::exec::primitive::fiber::Fiber_destroy(&(this->storage));
            }
            Fiber(const class Fiber&) = delete;
            Fiber(class Fiber&&) = delete;
            class Fiber& operator = (const class Fiber&) = delete;
            class Fiber& operator = (class Fiber&&) = delete;


            auto start(
                void* const inStack, const usize inStackSize,
                const src::exec::primitive::fiber::Fiber::FiberEnterCallback inFiberEnterCallback, void* const inExternal
            ) -> void {
                src::exec::primitive::fiber::Fiber_start(
                    &(this->storage),
                    inStack, inStackSize,
                    inFiberEnterCallback, inExternal
                );
            }
            auto resume() -> void {
                src::exec::primitive::fiber::Fiber_resume(&(this->storage));
            }
            static auto suspend() -> void {
                src::exec::primitive::fiber::Fiber_suspend();
            }

            static auto current() -> class Fiber* {
                return (Fiber*) src::exec::primitive::fiber::Fiber_current();
            }

            auto valid() const -> bool {
                return src::exec::primitive::fiber::Fiber_valid(&(this->storage));
            }
            auto started() const -> bool {
                return src::exec::primitive::fiber::Fiber_started(&(this->storage));
            }
            auto finished() const -> bool {
                return src::exec::primitive::fiber::Fiber_finished(&(this->storage));
            }
        private:
            struct src::exec::primitive::fiber::Fiber storage;
    };
}


using Fiber = class Nadir::include::exec::primitive::fiber::Fiber;