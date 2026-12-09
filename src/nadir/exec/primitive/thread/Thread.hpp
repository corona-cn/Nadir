#pragma once
#include "../../../../../common/CommonPrimitive.hpp"

namespace Nadir::src::exec::primitive::thread {
    struct Thread {
        typedef void (*ThreadEnterCallback)(void* inExternal);

        bool valid;

        alignas(16) u8 storage[32];
        bool started;

        Thread::ThreadEnterCallback threadEnterCallback;
        void* external;
    };

    auto Thread_init(struct Thread* inSelf) -> bool;
    auto Thread_destroy(struct Thread* inSelf) -> bool;

    auto Thread_start(struct Thread* inSelf, const Thread::ThreadEnterCallback inThreadEnterCallback, void* const inExternal) -> bool;
    auto Thread_join(struct Thread* inSelf) -> bool;
    auto Thread_detach(struct Thread* inSelf) -> bool;

    auto Thread_valid(const struct Thread* inSelf) -> bool;
    auto Thread_started(const struct Thread* inSelf) -> bool;
}