#include "BlockingLock.hpp"
#include "../Atomic.hpp"
#include "../../../../../common/CommonMacro.hpp"

#ifdef _WIN32
    #if defined(_WIN32_WINNT) && (_WIN32_WINNT < 0x0600)
        #error "_WIN32_WINNT must be 0x0600 or later (Windows Vista or later)."
    #endif

    #ifndef _WIN32_WINNT
        #define _WIN32_WINNT \
            0x0600
    #endif

    #include <windows.h>
#else
    #if !defined(__wasm__)
        #include <pthread.h>
    #endif
#endif

namespace Nadir::src::sync::primitive::lock {
    namespace {
        namespace Internal {
            namespace {
                #if defined(__wasm__)
                    constexpr u32 BLOCKING_SPIN_LIMIT = 64;
                #endif
            }
        }
    }


    auto BlockingLock_init(struct BlockingLock* const inSelf) -> void {
        MACRO_ENFORCE(inSelf);
        MACRO_ENFORCE(!inSelf->valid);

        #ifdef _WIN32
            MACRO_ENFORCE(sizeof(SRWLOCK) <= sizeof(inSelf->storage));

            InitializeSRWLock((SRWLOCK*) inSelf->storage);

            inSelf->valid = true;
        #elif defined(__wasm__)
            *((u32*) inSelf->storage) = 0;

            inSelf->valid = true;
        #else
            MACRO_ENFORCE(sizeof(pthread_mutex_t) <= sizeof(inSelf->storage));

            pthread_mutexattr_t attribute;
            const int attributeInitialized = pthread_mutexattr_init(&attribute);
            MACRO_ENFORCE(attributeInitialized == 0);

            const int typeSet = pthread_mutexattr_settype(&attribute, PTHREAD_MUTEX_NORMAL);
            MACRO_ENFORCE(typeSet == 0);

            const int initialized = pthread_mutex_init((pthread_mutex_t*) inSelf->storage, &attribute);
            MACRO_ENFORCE(initialized == 0);

            const int attributeDestroyed = pthread_mutexattr_destroy(&attribute);
            MACRO_ENFORCE(attributeDestroyed == 0);

            inSelf->valid = true;
        #endif
    }
    auto BlockingLock_destroy(struct BlockingLock* const inSelf) -> void {
        MACRO_ENFORCE(inSelf);
        MACRO_ENFORCE(inSelf->valid);

        #ifdef _WIN32
            inSelf->valid = false;
        #elif defined(__wasm__)
            MACRO_ENFORCE(primitive::Atomic32_get((u32*) inSelf->storage, primitive::Atomic_MemoryOrder::RELAXED) == 0);

            inSelf->valid = false;
        #else
            const int destroyed = pthread_mutex_destroy((pthread_mutex_t*) inSelf->storage);
            MACRO_ENFORCE(destroyed == 0);

            inSelf->valid = false;
        #endif
    }


    auto BlockingLock_lock(struct BlockingLock* const inSelf) -> void {
        MACRO_ENFORCE(inSelf);
        MACRO_ENFORCE(inSelf->valid);

        #ifdef _WIN32
            AcquireSRWLockExclusive((SRWLOCK*) inSelf->storage);
        #elif defined(__wasm__)
            auto* const state = (u32*) inSelf->storage;
            if (primitive::Atomic32_tryset(state, 1, 0, primitive::Atomic_MemoryOrder::ACQUIRE)) {
                return;
            }

            u32 spinCount = 0;
            while (true) {
                if (primitive::Atomic32_get(state, primitive::Atomic_MemoryOrder::RELAXED) == 0) {
                    if (primitive::Atomic32_tryset(state, 1, 0, primitive::Atomic_MemoryOrder::ACQUIRE)) {
                        return;
                    }
                }

                if (spinCount < Internal::BLOCKING_SPIN_LIMIT) {
                    ++spinCount;
                } else {
                    #if defined(__wasm_atomics__) || defined(__EMSCRIPTEN_PTHREADS__)
                        __builtin_wasm_memory_atomic_wait32((int*) state, 1, -1);
                    #endif
                }
            }
        #else
            const int locked = pthread_mutex_lock((pthread_mutex_t*) inSelf->storage);
            MACRO_ENFORCE(locked == 0);
        #endif
    }
    auto BlockingLock_unlock(struct BlockingLock* const inSelf) -> void {
        MACRO_ENFORCE(inSelf);
        MACRO_ENFORCE(inSelf->valid);

        #ifdef _WIN32
            ReleaseSRWLockExclusive((SRWLOCK*) inSelf->storage);
        #elif defined(__wasm__)
            auto* const state = (u32*) inSelf->storage;
            MACRO_ENFORCE(primitive::Atomic32_get(state, primitive::Atomic_MemoryOrder::RELAXED) == 1);

            primitive::Atomic32_set(state, 0, primitive::Atomic_MemoryOrder::RELEASE);

            #if defined(__wasm_atomics__) || defined(__EMSCRIPTEN_PTHREADS__)
                __builtin_wasm_memory_atomic_notify((int*) state, 1);
            #endif
        #else
            const int unlocked = pthread_mutex_unlock((pthread_mutex_t*) inSelf->storage);
            MACRO_ENFORCE(unlocked == 0);
        #endif
    }
    auto BlockingLock_tryLock(struct BlockingLock* const inSelf) -> bool {
        MACRO_ENFORCE(inSelf);
        MACRO_ENFORCE(inSelf->valid);

        #ifdef _WIN32
            return TryAcquireSRWLockExclusive((SRWLOCK*) inSelf->storage) != 0;
        #elif defined(__wasm__)
            return primitive::Atomic32_tryset((u32*) inSelf->storage, 1, 0, primitive::Atomic_MemoryOrder::ACQUIRE);
        #else
            return pthread_mutex_trylock((pthread_mutex_t*) inSelf->storage) == 0;
        #endif
    }
}