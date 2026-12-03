#include "ReadWriteLock.hpp"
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
                constexpr u32 READ_WRITE_LOCK_WRITER_BIT = 0x80000000u;
                constexpr u32 READ_WRITE_LOCK_READER_MASK = 0x7FFFFFFFu;
                constexpr u32 READ_WRITE_LOCK_SPIN_LIMIT = 64;
            }
        }
    }

    auto ReadWriteLock_init(struct ReadWriteLock* const inSelf) -> bool {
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
            if (pthread_rwlock_init((pthread_rwlock_t*) inSelf->storage, nullptr) != 0) {
                return false;
            }

            inSelf->valid = true;

            return true;
        #endif
    }
    auto ReadWriteLock_destroy(struct ReadWriteLock* const inSelf) -> bool {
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
            if (pthread_rwlock_destroy((pthread_rwlock_t*) inSelf->storage) != 0) {
                return false;
            }

            inSelf->valid = false;

            return true;
        #endif
    }

    auto ReadWriteLock_readlock(struct ReadWriteLock* const inSelf) -> bool {
        assert(inSelf && inSelf->valid);
        if (!inSelf || !inSelf->valid) {
            return false;
        }

        #ifdef _WIN32
            AcquireSRWLockShared((SRWLOCK*) inSelf->storage);

            return true;
        #elif defined(__wasm__)
            auto* const state = (u32*) inSelf->storage;

            u32 spinCount = 0;
            while (true) {
                const u32 current = primitive::Atomic32_get(state, primitive::Atomic_MemoryOrder::RELAXED);
                if ((current & Internal::READ_WRITE_LOCK_WRITER_BIT) == 0) {
                    if ((current & Internal::READ_WRITE_LOCK_READER_MASK) != Internal::READ_WRITE_LOCK_READER_MASK) {
                        if (primitive::Atomic32_tryset(state, current + 1, current, primitive::Atomic_MemoryOrder::ACQUIRE)) {
                            return true;
                        }
                    }
                }

                if (spinCount < Internal::READ_WRITE_LOCK_SPIN_LIMIT) {
                    spinCount++;
                } else {
                    #if defined(__wasm_atomics__) || defined(__EMSCRIPTEN_PTHREADS__)
                        if ((current & Internal::READ_WRITE_LOCK_WRITER_BIT) != 0) {
                            __builtin_wasm_memory_atomic_wait32((int*) state, (int) current, -1);
                        }
                    #endif
                }
            }
        #else
            return pthread_rwlock_rdlock((pthread_rwlock_t*) inSelf->storage) == 0;
        #endif
    }
    auto ReadWriteLock_readunlock(struct ReadWriteLock* const inSelf) -> bool {
        assert(inSelf && inSelf->valid);
        if (!inSelf || !inSelf->valid) {
            return false;
        }

        #ifdef _WIN32
            ReleaseSRWLockShared((SRWLOCK*) inSelf->storage);

            return true;
        #elif defined(__wasm__)
            auto* const state = (u32*) inSelf->storage;
            while (true) {
                const u32 current = primitive::Atomic32_get(state, primitive::Atomic_MemoryOrder::RELAXED);
                if (primitive::Atomic32_tryset(state, current - 1, current, primitive::Atomic_MemoryOrder::RELEASE)) {
                    if (current == 1) {
                        #if defined(__wasm_atomics__) || defined(__EMSCRIPTEN_PTHREADS__)
                            __builtin_wasm_memory_atomic_notify((int*) state, 0x7FFFFFFF);
                        #endif
                    }

                    return true;
                }
            }
        #else
            return pthread_rwlock_unlock((pthread_rwlock_t*) inSelf->storage) == 0;
        #endif
    }
    auto ReadWriteLock_tryreadlock(struct ReadWriteLock* const inSelf) -> bool {
        assert(inSelf && inSelf->valid);
        if (!inSelf || !inSelf->valid) {
            return false;
        }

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

    auto ReadWriteLock_writelock(struct ReadWriteLock* const inSelf) -> bool {
        assert(inSelf && inSelf->valid);
        if (!inSelf || !inSelf->valid) {
            return false;
        }

        #ifdef _WIN32
            AcquireSRWLockExclusive((SRWLOCK*) inSelf->storage);

            return true;
        #elif defined(__wasm__)
            auto* const state = (u32*) inSelf->storage;

            u32 spinCount = 0;
            while (true) {
                if (primitive::Atomic32_tryset(state, Internal::READ_WRITE_LOCK_WRITER_BIT, 0, primitive::Atomic_MemoryOrder::ACQUIRE)) {
                    return true;
                }

                if (spinCount < Internal::READ_WRITE_LOCK_SPIN_LIMIT) {
                    spinCount++;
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
            return pthread_rwlock_wrlock((pthread_rwlock_t*) inSelf->storage) == 0;
        #endif
    }
    auto ReadWriteLock_writeunlock(struct ReadWriteLock* const inSelf) -> bool {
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
                __builtin_wasm_memory_atomic_notify((int*) state, 0x7FFFFFFF);
            #endif

            return true;
        #else
            return pthread_rwlock_unlock((pthread_rwlock_t*) inSelf->storage) == 0;
        #endif
    }
    auto ReadWriteLock_trywritelock(struct ReadWriteLock* const inSelf) -> bool {
        assert(inSelf && inSelf->valid);
        if (!inSelf || !inSelf->valid) {
            return false;
        }

        #ifdef _WIN32
            return TryAcquireSRWLockExclusive((SRWLOCK*) inSelf->storage) != 0;
        #elif defined(__wasm__)
            return primitive::Atomic32_tryset((u32*) inSelf->storage, Internal::READ_WRITE_LOCK_WRITER_BIT, 0, primitive::Atomic_MemoryOrder::ACQUIRE);
        #else
            return pthread_rwlock_trywrlock((pthread_rwlock_t*) inSelf->storage) == 0;
        #endif
    }
}