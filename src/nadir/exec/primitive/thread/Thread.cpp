#include "Thread.hpp"
#include "../../../../../common/CommonMacro.hpp"

#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
    #include <windows.h>
    #include <process.h>
#else
    #include <pthread.h>
#endif

namespace Nadir::src::exec::primitive::thread {
    namespace {
        namespace Internal {
            namespace {
                struct ThreadEntry {
                    Thread::ThreadEnterCallback threadEnterCallback;
                    void* external;
                };
            }
        }
    }


    auto Thread_init(struct Thread* const inSelf) -> void {
        MACRO_ENFORCE(inSelf);
        MACRO_ENFORCE(!inSelf->valid);

        memset(inSelf->storage, 0, sizeof(inSelf->storage));
        inSelf->valid = true;
        inSelf->started = false;
    }
    auto Thread_destroy(struct Thread* const inSelf) -> void {
        MACRO_ENFORCE(inSelf);
        MACRO_ENFORCE(inSelf->valid);

        if (inSelf->started) {
            #ifdef _WIN32
                const HANDLE* const handle = (HANDLE*) inSelf->storage;
                const BOOL closed = CloseHandle(*handle);
                MACRO_ENFORCE(closed != 0);
            #else
                pthread_t* const threadId = (pthread_t*) inSelf->storage;
                const int detached = pthread_detach(*threadId);
                MACRO_ENFORCE(detached == 0);
            #endif

            inSelf->started = false;
        }

        inSelf->valid = false;
    }


    auto Thread_start(struct Thread* const inSelf, const Thread::ThreadEnterCallback inThreadEnterCallback, void* const inExternal) -> bool {
        MACRO_ENFORCE(inSelf);
        MACRO_ENFORCE(inSelf->valid);
        MACRO_ENFORCE(!inSelf->started);
        MACRO_ENFORCE(inThreadEnterCallback);

        auto* const entry = (struct Internal::ThreadEntry*) malloc(sizeof(struct Internal::ThreadEntry));
        if (!entry) {
            return false;
        }

        entry->threadEnterCallback = inThreadEnterCallback;
        entry->external = inExternal;

        #ifdef _WIN32
            const auto threadEnterHandler = +[](void* const inEntry) -> unsigned {
                auto* const exEntry = (struct Internal::ThreadEntry*) inEntry;
                const auto threadEnterCallback = exEntry->threadEnterCallback;
                void* const external = exEntry->external;

                free(exEntry);

                threadEnterCallback(external);

                return 0;
            };
            const auto handle = _beginthreadex(nullptr, 0, threadEnterHandler, entry, 0, nullptr);
            if (!handle) {
                free(entry);
                return false;
            }

            *((HANDLE*) inSelf->storage) = (HANDLE) handle;
        #else
            const auto threadEnterHandler = +[](void* const inEntry) -> void* {
                auto* const exEntry = (struct Internal::ThreadEntry*) inEntry;
                const auto threadEnterCallback = exEntry->threadEnterCallback;
                void* const external = exEntry->external;

                free(exEntry);

                threadEnterCallback(external);

                return nullptr;
            };
            pthread_t threadId;
            if (pthread_create(&threadId, nullptr, threadEnterHandler, entry) != 0) {
                free(entry);
                return false;
            }

            *((pthread_t*) inSelf->storage) = threadId;
        #endif

        inSelf->started = true;

        return true;
    }
    auto Thread_join(struct Thread* const inSelf) -> void {
        MACRO_ENFORCE(inSelf);
        MACRO_ENFORCE(inSelf->valid);
        MACRO_ENFORCE(inSelf->started);

        #ifdef _WIN32
            const HANDLE* const handle = (HANDLE*) inSelf->storage;
            const DWORD waitResult = WaitForSingleObject(*handle, INFINITE);
            const BOOL closed = CloseHandle(*handle);

            MACRO_ENFORCE(waitResult == WAIT_OBJECT_0);
            MACRO_ENFORCE(closed != 0);

            inSelf->started = false;
        #else
            pthread_t* const threadId = (pthread_t*) inSelf->storage;
            const int joined = pthread_join(*threadId, nullptr);

            MACRO_ENFORCE(joined == 0);

            inSelf->started = false;
        #endif
    }
    auto Thread_detach(struct Thread* const inSelf) -> void {
        MACRO_ENFORCE(inSelf);
        MACRO_ENFORCE(inSelf->valid);
        MACRO_ENFORCE(inSelf->started);

        #ifdef _WIN32
            const HANDLE* const handle = (HANDLE*) inSelf->storage;
            const BOOL closed = CloseHandle(*handle);

            MACRO_ENFORCE(closed != 0);

            inSelf->started = false;
        #else
            pthread_t* const threadId = (pthread_t*) inSelf->storage;
            const int detached = pthread_detach(*threadId);

            MACRO_ENFORCE(detached == 0);

            inSelf->started = false;
        #endif
    }

    auto Thread_valid(const struct Thread* const inSelf) -> bool {
        MACRO_ENFORCE(inSelf);

        return inSelf->valid;
    }
    auto Thread_started(const struct Thread* const inSelf) -> bool {
        MACRO_ENFORCE(inSelf);

        return inSelf->started;
    }
}