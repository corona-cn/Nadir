#include "ReadWriteLock.hpp"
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
                    constexpr u32 READ_WRITE_LOCK_WRITER_BIT = 0x80000000u;
                    constexpr u32 READ_WRITE_LOCK_READER_MASK = 0x7FFFFFFFu;
                    constexpr u32 READ_WRITE_LOCK_SPIN_LIMIT = 64;
                #endif
            }
        }
    }


    auto ReadWriteLock_init(struct ReadWriteLock* const inSelf) -> void {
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
            MACRO_ENFORCE(sizeof(pthread_rwlock_t) <= sizeof(inSelf->storage));

            const int initialized = pthread_rwlock_init((pthread_rwlock_t*) inSelf->storage, nullptr);
            MACRO_ENFORCE(initialized == 0);

            inSelf->valid = true;
        #endif
    }
    auto ReadWriteLock_destroy(struct ReadWriteLock* const inSelf) -> void {
        MACRO_ENFORCE(inSelf);
        MACRO_ENFORCE(inSelf->valid);

        #ifdef _WIN32
            inSelf->valid = false;
        #elif defined(__wasm__)
            MACRO_ENFORCE(primitive::Atomic32_get((u32*) inSelf->storage, primitive::Atomic_MemoryOrder::RELAXED) == 0);

            inSelf->valid = false;
        #else
            const int destroyed = pthread_rwlock_destroy((pthread_rwlock_t*) inSelf->storage);
            MACRO_ENFORCE(destroyed == 0);

            inSelf->valid = false;
        #endif
    }


    auto ReadWriteLock_readLock(struct ReadWriteLock* const inSelf) -> void {
        MACRO_ENFORCE(inSelf);
        MACRO_ENFORCE(inSelf->valid);

        #ifdef _WIN32
            AcquireSRWLockShared((SRWLOCK*) inSelf->storage);
        #elif defined(__wasm__)
            auto* const state = (u32*) inSelf->storage;

            u32 spinCount = 0;
            while (true) {
                const u32 current = primitive::Atomic32_get(state, primitive::Atomic_MemoryOrder::RELAXED);
                if ((current & Internal::READ_WRITE_LOCK_WRITER_BIT) == 0) {
                    if ((current & Internal::READ_WRITE_LOCK_READER_MASK) != Internal::READ_WRITE_LOCK_READER_MASK) {
                        if (primitive::Atomic32_tryset(state, current + 1, current, primitive::Atomic_MemoryOrder::ACQUIRE)) {
                            return;
                        }
                    }
                }

                if (spinCount < Internal::READ_WRITE_LOCK_SPIN_LIMIT) {
                    ++spinCount;
                } else {
                    #if defined(__wasm_atomics__) || defined(__EMSCRIPTEN_PTHREADS__)
                        if (((current & Internal::READ_WRITE_LOCK_WRITER_BIT) != 0) || ((current & Internal::READ_WRITE_LOCK_READER_MASK) == Internal::READ_WRITE_LOCK_READER_MASK)) {
                            __builtin_wasm_memory_atomic_wait32((int*) state, (int) current, -1);
                        }
                    #endif
                }
            }
        #else
            const int locked = pthread_rwlock_rdlock((pthread_rwlock_t*) inSelf->storage);
            MACRO_ENFORCE(locked == 0);
        #endif
    }
    auto ReadWriteLock_readUnlock(struct ReadWriteLock* const inSelf) -> void {
        MACRO_ENFORCE(inSelf);
        MACRO_ENFORCE(inSelf->valid);

        #ifdef _WIN32
            ReleaseSRWLockShared((SRWLOCK*) inSelf->storage);
        #elif defined(__wasm__)
            auto* const state = (u32*) inSelf->storage;
            while (true) {
                const u32 current = primitive::Atomic32_get(state, primitive::Atomic_MemoryOrder::RELAXED);
                MACRO_ENFORCE((current & Internal::READ_WRITE_LOCK_WRITER_BIT) == 0);
                MACRO_ENFORCE((current & Internal::READ_WRITE_LOCK_READER_MASK) > 0);

                if (primitive::Atomic32_tryset(state, current - 1, current, primitive::Atomic_MemoryOrder::RELEASE)) {
                    #if defined(__wasm_atomics__) || defined(__EMSCRIPTEN_PTHREADS__)
                        __builtin_wasm_memory_atomic_notify((int*) state, 0x7FFFFFFF);
                    #endif

                    return;
                }
            }
        #else
            const int unlocked = pthread_rwlock_unlock((pthread_rwlock_t*) inSelf->storage);
            MACRO_ENFORCE(unlocked == 0);
        #endif
    }
    auto ReadWriteLock_tryReadLock(struct ReadWriteLock* const inSelf) -> bool {
        MACRO_ENFORCE(inSelf);
        MACRO_ENFORCE(inSelf->valid);

        #ifdef _WIN32
            return TryAcquireSRWLockShared((SRWLOCK*) inSelf->storage) != 0;
        #elif defined(__wasm__)
            auto* const state = (u32*) inSelf->storage;

            const u32 current = primitive::Atomic32_get(state, primitive::Atomic_MemoryOrder::RELAXED);
            if ((current & Internal::READ_WRITE_LOCK_WRITER_BIT) != 0) {
                return false;
            }

            if ((current & Internal::READ_WRITE_LOCK_READER_MASK) == Internal::READ_WRITE_LOCK_READER_MASK) {
                return false;
            }

            return primitive::Atomic32_tryset(state, current + 1, current, primitive::Atomic_MemoryOrder::ACQUIRE);
        #else
            return pthread_rwlock_tryrdlock((pthread_rwlock_t*) inSelf->storage) == 0;
        #endif
    }

    auto ReadWriteLock_writeLock(struct ReadWriteLock* const inSelf) -> void {
        MACRO_ENFORCE(inSelf);
        MACRO_ENFORCE(inSelf->valid);

        #ifdef _WIN32
            AcquireSRWLockExclusive((SRWLOCK*) inSelf->storage);
        #elif defined(__wasm__)
            auto* const state = (u32*) inSelf->storage;

            u32 spinCount = 0;
            while (true) {
                if (primitive::Atomic32_tryset(state, Internal::READ_WRITE_LOCK_WRITER_BIT, 0, primitive::Atomic_MemoryOrder::ACQUIRE)) {
                    return;
                }

                if (spinCount < Internal::READ_WRITE_LOCK_SPIN_LIMIT) {
                    ++spinCount;
                } else {
                    #if defined(__wasm_atomics__) || defined(__EMSCRIPTEN_PTHREADS__)
                        const u32 current = primitive::Atomic32_get(state, primitive::Atomic_MemoryOrder::RELAXED);
                        if (current != 0) {
                            __builtin_wasm_memory_atomic_wait32((int*) state, (int) current, -1);
                        }
                    #endif
                }
            }
        #else
            const int locked = pthread_rwlock_wrlock((pthread_rwlock_t*) inSelf->storage);
            MACRO_ENFORCE(locked == 0);
        #endif
    }
    auto ReadWriteLock_writeUnlock(struct ReadWriteLock* const inSelf) -> void {
        MACRO_ENFORCE(inSelf);
        MACRO_ENFORCE(inSelf->valid);

        #ifdef _WIN32
            ReleaseSRWLockExclusive((SRWLOCK*) inSelf->storage);
        #elif defined(__wasm__)
            auto* const state = (u32*) inSelf->storage;
            MACRO_ENFORCE(primitive::Atomic32_get(state, primitive::Atomic_MemoryOrder::RELAXED) == Internal::READ_WRITE_LOCK_WRITER_BIT);

            primitive::Atomic32_set(state, 0, primitive::Atomic_MemoryOrder::RELEASE);

            #if defined(__wasm_atomics__) || defined(__EMSCRIPTEN_PTHREADS__)
                __builtin_wasm_memory_atomic_notify((int*) state, 0x7FFFFFFF);
            #endif
        #else
            const int unlocked = pthread_rwlock_unlock((pthread_rwlock_t*) inSelf->storage);
            MACRO_ENFORCE(unlocked == 0);
        #endif
    }
    auto ReadWriteLock_tryWriteLock(struct ReadWriteLock* const inSelf) -> bool {
        MACRO_ENFORCE(inSelf);
        MACRO_ENFORCE(inSelf->valid);

        #ifdef _WIN32
            return TryAcquireSRWLockExclusive((SRWLOCK*) inSelf->storage) != 0;
        #elif defined(__wasm__)
            return primitive::Atomic32_tryset((u32*) inSelf->storage, Internal::READ_WRITE_LOCK_WRITER_BIT, 0, primitive::Atomic_MemoryOrder::ACQUIRE);
        #else
            return pthread_rwlock_trywrlock((pthread_rwlock_t*) inSelf->storage) == 0;
        #endif
    }
}