#pragma once
#include "../../../../../common/CommonPrimitive.hpp"

#if defined(__wasm__)
    #error "Fiber is not implemented for this WebAssembly architecture."
#endif

#include "../context/ExecutionContext.hpp"

namespace Nadir::src::exec::primitive::fiber {
    struct Fiber {
        enum State : u32 {
            INVALID = 0,
            UNSTARTED = 1,
            RUNNING = 2,
            SUSPENDED = 3,
            FINISHED = 4
        };

        using FiberEnterCallback = void (*)(void* inExternal);


        enum State state;

        alignas(8) u64 ownerThreadId;

        alignas(16) struct context::ExecutionContext::ExecutionContext executionContext;

        struct Fiber* resumerFiber;
    };


    auto Fiber_init(struct Fiber* inSelf) -> void;
    auto Fiber_destroy(struct Fiber* inSelf) -> void;


    auto Fiber_start(
        struct Fiber* inSelf,
        void* const inStack, const usize inStackSize,
        const Fiber::FiberEnterCallback inFiberEnterCallback, void* const inExternal
    ) -> void;
    auto Fiber_resume(struct Fiber* inSelf) -> void;
    auto Fiber_suspend() -> void;

    auto Fiber_current() -> struct Fiber*;

    auto Fiber_valid(const struct Fiber* inSelf) -> bool;
    auto Fiber_started(const struct Fiber* inSelf) -> bool;
    auto Fiber_finished(const struct Fiber* inSelf) -> bool;
}