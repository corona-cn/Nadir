#pragma once
#include "../../../../../common/CommonPrimitive.hpp"

namespace Nadir::src::exec::primitive::thread {
    struct Thread {
        using ThreadEnterCallback = void (*)(void* inExternal);


        bool valid;

        alignas(16) u8 storage[32];

        bool started;
    };


    auto Thread_init(struct Thread* inSelf) -> void;
    auto Thread_destroy(struct Thread* inSelf) -> void;


    auto Thread_start(struct Thread* inSelf, const Thread::ThreadEnterCallback inThreadEnterCallback, void* const inExternal) -> bool;
    auto Thread_join(struct Thread* inSelf) -> void;
    auto Thread_detach(struct Thread* inSelf) -> void;

    auto Thread_valid(const struct Thread* inSelf) -> bool;
    auto Thread_started(const struct Thread* inSelf) -> bool;
}