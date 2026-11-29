#include "Thread.hpp"

#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
    #include <windows.h>
#else
    #include <pthread.h>
#endif

namespace Nadir::src::exec::primitive::thread {
    auto Thread_init(struct Thread* const inSelf) -> bool {
        if (!inSelf || inSelf->valid) {
            return false;
        }

        memset(inSelf->storage, 0, sizeof(inSelf->storage));
        inSelf->valid = true;
        inSelf->started = false;
        inSelf->threadEnterCallback = nullptr;
        inSelf->external = nullptr;

        return true;
    }
    auto Thread_destroy(struct Thread* const inSelf) -> bool {
        if (!inSelf || !inSelf->valid) {
            return false;
        }

        if (inSelf->started) {
            #ifdef _WIN32
                const HANDLE* const handle = (HANDLE*) inSelf->storage;
                CloseHandle(*handle);
            #else
                pthread_t* const threadId = (pthread_t*) inSelf->storage;
                pthread_detach(*threadId);
            #endif

            inSelf->started = false;
        }

        inSelf->valid = false;

        return true;
    }

    auto Thread_start(struct Thread* const inSelf, const Thread::ThreadEnterCallback inThreadEnterCallback, void* const inExternal) -> bool {
        if (!inSelf || !inSelf->valid || inSelf->started || !inThreadEnterCallback) {
            return false;
        }

        auto* const threadCopy = (struct Thread*) malloc(sizeof(struct Thread));
        if (!threadCopy) {
            return false;
        }

        threadCopy->threadEnterCallback = inThreadEnterCallback;
        threadCopy->external = inExternal;

        #ifdef _WIN32
            const auto threadEnterHandler = +[](void* const inThread) -> DWORD {
                auto* const thread = (struct Thread*) inThread;
                const auto threadEnterCallback = thread->threadEnterCallback;
                void* const external = thread->external;

                free(thread);

                threadEnterCallback(external);

                return 0;
            };
            const HANDLE handle = CreateThread(nullptr, 0, threadEnterHandler, threadCopy, 0, nullptr);
            if (!handle) {
                free(threadCopy);
                return false;
            }

            *((HANDLE*) inSelf->storage) = handle;
        #else
            const auto threadEnterHandler = +[](void* const inThread) -> void* {
                auto* const thread = (struct Thread*) inThread;
                const auto threadEnterCallback = thread->threadEnterCallback;
                void* const external = thread->external;

                free(thread);

                threadEnterCallback(external);

                return nullptr;
            };
            pthread_t threadId;
            if (pthread_create(&threadId, nullptr, threadEnterHandler, threadCopy) != 0) {
                free(threadCopy);
                return false;
            }

            *((pthread_t*) inSelf->storage) = threadId;
        #endif

        inSelf->started = true;

        return true;
    }
    auto Thread_join(struct Thread* const inSelf) -> bool {
        if (!inSelf || !inSelf->valid || !inSelf->started) {
            return false;
        }

        #ifdef _WIN32
            const HANDLE* const handle = (HANDLE*) inSelf->storage;
            WaitForSingleObject(*handle, INFINITE);
            CloseHandle(*handle);
        #else
            pthread_t* const threadId = (pthread_t*) inSelf->storage;
            pthread_join(*threadId, nullptr);
        #endif

        inSelf->started = false;

        return true;
    }
    auto Thread_detach(struct Thread* const inSelf) -> bool {
        if (!inSelf || !inSelf->valid || !inSelf->started) {
            return false;
        }

        #ifdef _WIN32
            const HANDLE* const handle = (HANDLE*) inSelf->storage;
            CloseHandle(*handle);
        #else
            pthread_t* const threadId = (pthread_t*) inSelf->storage;
            pthread_detach(*threadId);
        #endif

        inSelf->started = false;

        return true;
    }
}