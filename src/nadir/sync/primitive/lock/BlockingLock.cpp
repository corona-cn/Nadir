#include "BlockingLock.hpp"
#include "../Atomic.hpp"

#include <assert.h>

#ifdef _WIN32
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
                constexpr u32 BLOCKING_SPIN_LIMIT = 64;
            }
        }
    }

    auto BlockingLock_init(struct BlockingLock* const inSelf) -> bool {
        if (!inSelf) {
            return false;
        }

        #ifdef _WIN32
            InitializeSRWLock((SRWLOCK*) inSelf->storage);
            inSelf->valid = true;

            return true;
        #elif defined(__wasm__)
            *((u32*) inSelf->storage) = 0;
            inSelf->valid = true;

            return true;
        #else
            pthread_mutexattr_t attribute;
            if (pthread_mutexattr_init(&attribute) != 0) {
                return false;
            }

            if (pthread_mutexattr_settype(&attribute, PTHREAD_MUTEX_NORMAL) != 0) {
                pthread_mutexattr_destroy(&attribute);

                return false;
            }

            const int result = pthread_mutex_init((pthread_mutex_t*) inSelf->storage, &attribute);
            pthread_mutexattr_destroy(&attribute);
            if (result != 0) {
                return false;
            }

            inSelf->valid = true;

            return true;
        #endif
    }
    auto BlockingLock_destroy(struct BlockingLock* const inSelf) -> bool {
        if (!inSelf || !inSelf->valid) {
            return false;
        }

        #ifdef _WIN32
            inSelf->valid = false;

            return true;
        #elif defined(__wasm__)
            inSelf->valid = false;

            return true;
        #else
            if (pthread_mutex_destroy((pthread_mutex_t*) inSelf->storage) != 0) {
                return false;
            }

            inSelf->valid = false;

            return true;
        #endif
    }

    auto BlockingLock_lock(struct BlockingLock* const inSelf) -> bool {
        assert(inSelf && inSelf->valid);
        if (!inSelf || !inSelf->valid) {
            return false;
        }

        #ifdef _WIN32
            AcquireSRWLockExclusive((SRWLOCK*) inSelf->storage);

            return true;
        #elif defined(__wasm__)
            auto* const state = (u32*) inSelf->storage;
            if (primitive::Atomic32_tryset(state, 1, 0, primitive::Atomic_MemoryOrder::ACQUIRE)) {
                return true;
            }

            u32 spinCount = 0;
            while (true) {
                if (primitive::Atomic32_get(state, primitive::Atomic_MemoryOrder::RELAXED) == 0) {
                    if (primitive::Atomic32_tryset(state, 1, 0, primitive::Atomic_MemoryOrder::ACQUIRE)) {
                        return true;
                    }
                }

                if (spinCount < Internal::BLOCKING_SPIN_LIMIT) {
                    spinCount++;
                } else {
                    #if defined(__wasm_atomics__) || defined(__EMSCRIPTEN_PTHREADS__)
                        __builtin_wasm_memory_atomic_wait32((int*) state, 1, -1);
                    #endif
                }
            }
        #else
            return pthread_mutex_lock((pthread_mutex_t*) inSelf->storage) == 0;
        #endif
    }
    auto BlockingLock_unlock(struct BlockingLock* const inSelf) -> bool {
        assert(inSelf && inSelf->valid);
        if (!inSelf || !inSelf->valid) {
            return false;
        }

        #ifdef _WIN32
            ReleaseSRWLockExclusive((SRWLOCK*) inSelf->storage);

            return true;
        #elif defined(__wasm__)
            auto* const state = (u32*) inSelf->storage;
            primitive::Atomic32_set(state, 0, primitive::Atomic_MemoryOrder::RELEASE);

            #if defined(__wasm_atomics__) || defined(__EMSCRIPTEN_PTHREADS__)
                __builtin_wasm_memory_atomic_notify((int*) state, 1);
            #endif

            return true;
        #else
            return pthread_mutex_unlock((pthread_mutex_t*) inSelf->storage) == 0;
        #endif
    }
    auto BlockingLock_trylock(struct BlockingLock* const inSelf) -> bool {
        assert(inSelf && inSelf->valid);
        if (!inSelf || !inSelf->valid) {
            return false;
        }

        #ifdef _WIN32
            return TryAcquireSRWLockExclusive((SRWLOCK*) inSelf->storage) != 0;
        #elif defined(__wasm__)
            return primitive::Atomic32_tryset((u32*) inSelf->storage, 1, 0, primitive::Atomic_MemoryOrder::ACQUIRE);
        #else
            return pthread_mutex_trylock((pthread_mutex_t*) inSelf->storage) == 0;
        #endif
    }
}