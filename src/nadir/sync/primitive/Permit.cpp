#include "Permit.hpp"
#include "Atomic.hpp"
#include "../../chrono/primitive/Duration.hpp"
#include "../../chrono/primitive/MonotonicInstant.hpp"

#include <assert.h>
#include <time.h>

#ifdef _WIN32
    #ifndef _WIN32_WINNT
        #define _WIN32_WINNT \
            0x0602
    #endif

    #include <windows.h>
#else
    #if !defined(__wasm__)
        #include <pthread.h>
    #endif

    #if defined(__linux__)
        #include <linux/futex.h>
        #include <sys/syscall.h>
        #include <unistd.h>
    #endif
#endif

namespace Nadir::src::sync::primitive {
    namespace {
        namespace Internal {
            namespace {
                #if defined(_WIN32) || defined(__linux__) || defined(__wasm__)
                    constexpr u32 PERMIT_SPIN_LIMIT = 64;
                #endif
            }
        }
    }

    auto Permit_init(struct Permit* const inSelf, const u32 inCapacity, const u32 inAvailable) -> bool {
        if (!inSelf || inSelf->valid || inCapacity == 0 || inAvailable > inCapacity) {
            return false;
        }

        inSelf->capacity = inCapacity;
        inSelf->count = inAvailable;
        inSelf->waiters = 0;

        #ifdef _WIN32
            inSelf->valid = true;

            return true;
        #elif defined(__linux__)
            inSelf->valid = true;

            return true;
        #elif defined(__wasm__)
            inSelf->valid = true;

            return true;
        #else
            pthread_mutex_t* const mutex = (pthread_mutex_t*) inSelf->storage;
            pthread_cond_t* const cond = (pthread_cond_t*) (inSelf->storage + sizeof(pthread_mutex_t));

            if (pthread_mutex_init(mutex, nullptr) != 0) {
                return false;
            }

            if (pthread_cond_init(cond, nullptr) != 0) {
                pthread_mutex_destroy(mutex);

                return false;
            }

            inSelf->valid = true;

            return true;
        #endif
    }
    auto Permit_destroy(struct Permit* const inSelf) -> bool {
        if (!inSelf || !inSelf->valid) {
            return false;
        }

        #ifdef _WIN32
            const u32 waiters = Atomic32_get(&inSelf->waiters, Atomic_MemoryOrder::ACQUIRE);
            assert(waiters == 0);
            if (waiters > 0) {
                return false;
            }

            inSelf->valid = false;

            return true;
        #elif defined(__linux__)
            const u32 waiters = Atomic32_get(&inSelf->waiters, Atomic_MemoryOrder::ACQUIRE);
            assert(waiters == 0);
            if (waiters > 0) {
                return false;
            }

            inSelf->valid = false;

            return true;
        #elif defined(__wasm__)
            const u32 waiters = Atomic32_get(&inSelf->waiters, Atomic_MemoryOrder::ACQUIRE);
            assert(waiters == 0);
            if (waiters > 0) {
                return false;
            }

            inSelf->valid = false;

            return true;
        #else
            const u32 waiters = Atomic32_get(&inSelf->waiters, Atomic_MemoryOrder::ACQUIRE);
            assert(waiters == 0);
            if (waiters > 0) {
                return false;
            }

            pthread_mutex_t* const mutex = (pthread_mutex_t*) inSelf->storage;
            pthread_cond_t* const cond = (pthread_cond_t*) (inSelf->storage + sizeof(pthread_mutex_t));

            if (pthread_cond_destroy(cond) != 0) {
                return false;
            }

            if (pthread_mutex_destroy(mutex) != 0) {
                return false;
            }

            inSelf->valid = false;

            return true;
        #endif
    }

    auto Permit_take(struct Permit* const inSelf) -> void {
        assert(inSelf && inSelf->valid);
        if (!inSelf || !inSelf->valid) {
            return;
        }

        #ifdef _WIN32
            u32 spinCount = 0;
            while (true) {
                const u32 current = Atomic32_get(&inSelf->count, Atomic_MemoryOrder::RELAXED);
                if (current > 0) {
                    if (Atomic32_tryset(&inSelf->count, current - 1, current, Atomic_MemoryOrder::ACQUIRE)) {
                        return;
                    }

                    continue;
                }

                if (spinCount < Internal::PERMIT_SPIN_LIMIT) {
                    spinCount++;
                    continue;
                }

                Atomic32_add(&inSelf->waiters, 1, Atomic_MemoryOrder::ACQUIRE_RELEASE);

                u32 assumption = current;
                WaitOnAddress((volatile VOID*) &inSelf->count, &assumption, sizeof(u32), INFINITE);

                Atomic32_sub(&inSelf->waiters, 1, Atomic_MemoryOrder::ACQUIRE_RELEASE);

                spinCount = 0;
            }
        #elif defined(__linux__)
            u32 spinCount = 0;
            while (true) {
                const u32 current = Atomic32_get(&inSelf->count, Atomic_MemoryOrder::RELAXED);
                if (current > 0) {
                    if (Atomic32_tryset(&inSelf->count, current - 1, current, Atomic_MemoryOrder::ACQUIRE)) {
                        return;
                    }

                    continue;
                }

                if (spinCount < Internal::PERMIT_SPIN_LIMIT) {
                    spinCount++;
                    continue;
                }

                Atomic32_add(&inSelf->waiters, 1, Atomic_MemoryOrder::ACQUIRE_RELEASE);

                syscall(SYS_futex, &inSelf->count, FUTEX_WAIT_PRIVATE, 0, nullptr, nullptr, 0);

                Atomic32_sub(&inSelf->waiters, 1, Atomic_MemoryOrder::ACQUIRE_RELEASE);

                spinCount = 0;
            }
        #elif defined(__wasm__)
            u32 spinCount = 0;
            while (true) {
                const u32 current = Atomic32_get(&inSelf->count, Atomic_MemoryOrder::RELAXED);
                if (current > 0) {
                    if (Atomic32_tryset(&inSelf->count, current - 1, current, Atomic_MemoryOrder::ACQUIRE)) {
                        return;
                    }

                    continue;
                }

                if (spinCount < Internal::PERMIT_SPIN_LIMIT) {
                    spinCount++;
                    continue;
                }

                Atomic32_add(&inSelf->waiters, 1, Atomic_MemoryOrder::ACQUIRE_RELEASE);

                #if defined(__wasm_atomics__) || defined(__EMSCRIPTEN_PTHREADS__)
                    __builtin_wasm_memory_atomic_wait32((int*) &inSelf->count, 0, -1);
                #endif

                Atomic32_sub(&inSelf->waiters, 1, Atomic_MemoryOrder::ACQUIRE_RELEASE);

                spinCount = 0;
            }
        #else
            pthread_mutex_t* const mutex = (pthread_mutex_t*) inSelf->storage;
            pthread_cond_t* const cond = (pthread_cond_t*) (inSelf->storage + sizeof(pthread_mutex_t));

            pthread_mutex_lock(mutex);

            while (Atomic32_get(&inSelf->count, Atomic_MemoryOrder::ACQUIRE) == 0) {
                Atomic32_add(&inSelf->waiters, 1, Atomic_MemoryOrder::ACQUIRE_RELEASE);
                pthread_cond_wait(cond, mutex);
                Atomic32_sub(&inSelf->waiters, 1, Atomic_MemoryOrder::ACQUIRE_RELEASE);
            }

            Atomic32_sub(&inSelf->count, 1, Atomic_MemoryOrder::ACQUIRE_RELEASE);

            pthread_mutex_unlock(mutex);
        #endif
    }
    auto Permit_trytake(struct Permit* const inSelf) -> bool {
        assert(inSelf && inSelf->valid);
        if (!inSelf || !inSelf->valid) {
            return false;
        }

        #ifdef _WIN32
            while (true) {
                const u32 current = Atomic32_get(&inSelf->count, Atomic_MemoryOrder::RELAXED);
                if (current == 0) {
                    return false;
                }

                if (Atomic32_tryset(&inSelf->count, current - 1, current, Atomic_MemoryOrder::ACQUIRE)) {
                    return true;
                }
            }
        #elif defined(__linux__)
            while (true) {
                const u32 current = Atomic32_get(&inSelf->count, Atomic_MemoryOrder::RELAXED);
                if (current == 0) {
                    return false;
                }

                if (Atomic32_tryset(&inSelf->count, current - 1, current, Atomic_MemoryOrder::ACQUIRE)) {
                    return true;
                }
            }
        #elif defined(__wasm__)
            while (true) {
                const u32 current = Atomic32_get(&inSelf->count, Atomic_MemoryOrder::RELAXED);
                if (current == 0) {
                    return false;
                }

                if (Atomic32_tryset(&inSelf->count, current - 1, current, Atomic_MemoryOrder::ACQUIRE)) {
                    return true;
                }
            }
        #else
            pthread_mutex_t* const mutex = (pthread_mutex_t*) inSelf->storage;

            pthread_mutex_lock(mutex);

            if (Atomic32_get(&inSelf->count, Atomic_MemoryOrder::ACQUIRE) == 0) {
                pthread_mutex_unlock(mutex);

                return false;
            }

            Atomic32_sub(&inSelf->count, 1, Atomic_MemoryOrder::ACQUIRE_RELEASE);

            pthread_mutex_unlock(mutex);

            return true;
        #endif
    }
    auto Permit_takefor(struct Permit* const inSelf, const struct chrono::primitive::Duration inTimeout) -> bool {
        assert(inSelf && inSelf->valid);
        if (!inSelf || !inSelf->valid) {
            return false;
        }

        const struct chrono::primitive::MonotonicInstant deadline = chrono::primitive::MonotonicInstant_add(chrono::primitive::MonotonicInstant_now(), inTimeout);

        #ifdef _WIN32
            u32 spinCount = 0;
            while (true) {
                const u32 current = Atomic32_get(&inSelf->count, Atomic_MemoryOrder::RELAXED);
                if (current > 0) {
                    if (Atomic32_tryset(&inSelf->count, current - 1, current, Atomic_MemoryOrder::ACQUIRE)) {
                        return true;
                    }

                    continue;
                }

                const struct chrono::primitive::MonotonicInstant now = chrono::primitive::MonotonicInstant_now();
                if (!chrono::primitive::MonotonicInstant_less(now, deadline)) {
                    return false;
                }

                if (spinCount < Internal::PERMIT_SPIN_LIMIT) {
                    spinCount++;
                    continue;
                }

                const struct chrono::primitive::Duration remaining = chrono::primitive::MonotonicInstant_diff(deadline, now);
                const DWORD timeout = (DWORD) ((remaining.nanoseconds + 999999) / 1000000);

                Atomic32_add(&inSelf->waiters, 1, Atomic_MemoryOrder::ACQUIRE_RELEASE);

                u32 assumption = current;
                WaitOnAddress((volatile VOID*) &inSelf->count, &assumption, sizeof(u32), timeout);

                Atomic32_sub(&inSelf->waiters, 1, Atomic_MemoryOrder::ACQUIRE_RELEASE);

                spinCount = 0;
            }
        #elif defined(__linux__)
            u32 spinCount = 0;
            while (true) {
                const u32 current = Atomic32_get(&inSelf->count, Atomic_MemoryOrder::RELAXED);
                if (current > 0) {
                    if (Atomic32_tryset(&inSelf->count, current - 1, current, Atomic_MemoryOrder::ACQUIRE)) {
                        return true;
                    }

                    continue;
                }

                const struct chrono::primitive::MonotonicInstant now = chrono::primitive::MonotonicInstant_now();
                if (!chrono::primitive::MonotonicInstant_less(now, deadline)) {
                    return false;
                }

                if (spinCount < Internal::PERMIT_SPIN_LIMIT) {
                    spinCount++;
                    continue;
                }

                const struct chrono::primitive::Duration remaining = chrono::primitive::MonotonicInstant_diff(deadline, now);

                struct timespec timeout;
                timeout.tv_sec = (time_t) (remaining.nanoseconds / 1000000000);
                timeout.tv_nsec = (long) (remaining.nanoseconds % 1000000000);

                Atomic32_add(&inSelf->waiters, 1, Atomic_MemoryOrder::ACQUIRE_RELEASE);

                syscall(SYS_futex, &inSelf->count, FUTEX_WAIT_PRIVATE, 0, &timeout, nullptr, 0);

                Atomic32_sub(&inSelf->waiters, 1, Atomic_MemoryOrder::ACQUIRE_RELEASE);

                spinCount = 0;
            }
        #elif defined(__wasm__)
            u32 spinCount = 0;
            while (true) {
                const u32 current = Atomic32_get(&inSelf->count, Atomic_MemoryOrder::RELAXED);
                if (current > 0) {
                    if (Atomic32_tryset(&inSelf->count, current - 1, current, Atomic_MemoryOrder::ACQUIRE)) {
                        return true;
                    }

                    continue;
                }

                const struct chrono::primitive::MonotonicInstant now = chrono::primitive::MonotonicInstant_now();
                if (!chrono::primitive::MonotonicInstant_less(now, deadline)) {
                    return false;
                }

                if (spinCount < Internal::PERMIT_SPIN_LIMIT) {
                    spinCount++;
                    continue;
                }

                const struct chrono::primitive::Duration remaining = chrono::primitive::MonotonicInstant_diff(deadline, now);

                Atomic32_add(&inSelf->waiters, 1, Atomic_MemoryOrder::ACQUIRE_RELEASE);

                #if defined(__wasm_atomics__) || defined(__EMSCRIPTEN_PTHREADS__)
                    __builtin_wasm_memory_atomic_wait32((int*) &inSelf->count, 0, (long long) remaining.nanoseconds);
                #endif

                Atomic32_sub(&inSelf->waiters, 1, Atomic_MemoryOrder::ACQUIRE_RELEASE);

                spinCount = 0;
            }
        #else
            pthread_mutex_t* const mutex = (pthread_mutex_t*) inSelf->storage;
            pthread_cond_t* const cond = (pthread_cond_t*) (inSelf->storage + sizeof(pthread_mutex_t));

            pthread_mutex_lock(mutex);

            while (Atomic32_get(&inSelf->count, Atomic_MemoryOrder::ACQUIRE) == 0) {
                const struct chrono::primitive::MonotonicInstant now = chrono::primitive::MonotonicInstant_now();
                if (!chrono::primitive::MonotonicInstant_less(now, deadline)) {
                    pthread_mutex_unlock(mutex);

                    return false;
                }

                const struct chrono::primitive::Duration remaining = chrono::primitive::MonotonicInstant_diff(deadline, now);

                struct timespec deadlineTime;
                clock_gettime(CLOCK_REALTIME, &deadlineTime);
                deadlineTime.tv_sec += (time_t) (remaining.nanoseconds / 1000000000);
                deadlineTime.tv_nsec += (long) (remaining.nanoseconds % 1000000000);
                if (deadlineTime.tv_nsec >= 1000000000L) {
                    deadlineTime.tv_sec += 1;
                    deadlineTime.tv_nsec -= 1000000000L;
                }

                Atomic32_add(&inSelf->waiters, 1, Atomic_MemoryOrder::ACQUIRE_RELEASE);
                pthread_cond_timedwait(cond, mutex, &deadlineTime);
                Atomic32_sub(&inSelf->waiters, 1, Atomic_MemoryOrder::ACQUIRE_RELEASE);
            }

            Atomic32_sub(&inSelf->count, 1, Atomic_MemoryOrder::ACQUIRE_RELEASE);

            pthread_mutex_unlock(mutex);

            return true;
        #endif
    }
    auto Permit_takeuntil(struct Permit* const inSelf, const struct chrono::primitive::MonotonicInstant inDeadline) -> bool {
        assert(inSelf && inSelf->valid);
        if (!inSelf || !inSelf->valid) {
            return false;
        }

        const struct chrono::primitive::MonotonicInstant now = chrono::primitive::MonotonicInstant_now();
        if (!chrono::primitive::MonotonicInstant_less(now, inDeadline)) {
            return Permit_trytake(inSelf);
        }

        return Permit_takefor(inSelf, chrono::primitive::MonotonicInstant_diff(inDeadline, now));
    }
    auto Permit_give(struct Permit* const inSelf) -> void {
        assert(inSelf && inSelf->valid);
        if (!inSelf || !inSelf->valid) {
            return;
        }

        #ifdef _WIN32
            while (true) {
                const u32 current = Atomic32_get(&inSelf->count, Atomic_MemoryOrder::RELAXED);
                assert(current < inSelf->capacity);
                if (current >= inSelf->capacity) {
                    return;
                }

                if (Atomic32_tryset(&inSelf->count, current + 1, current, Atomic_MemoryOrder::RELEASE)) {
                    break;
                }
            }

            if (Atomic32_get(&inSelf->waiters, Atomic_MemoryOrder::RELAXED) > 0) {
                WakeByAddressSingle((PVOID) &inSelf->count);
            }
        #elif defined(__linux__)
            while (true) {
                const u32 current = Atomic32_get(&inSelf->count, Atomic_MemoryOrder::RELAXED);
                assert(current < inSelf->capacity);
                if (current >= inSelf->capacity) {
                    return;
                }

                if (Atomic32_tryset(&inSelf->count, current + 1, current, Atomic_MemoryOrder::RELEASE)) {
                    break;
                }
            }

            if (Atomic32_get(&inSelf->waiters, Atomic_MemoryOrder::RELAXED) > 0) {
                syscall(SYS_futex, &inSelf->count, FUTEX_WAKE_PRIVATE, 1, nullptr, nullptr, 0);
            }
        #elif defined(__wasm__)
            while (true) {
                const u32 current = Atomic32_get(&inSelf->count, Atomic_MemoryOrder::RELAXED);
                assert(current < inSelf->capacity);
                if (current >= inSelf->capacity) {
                    return;
                }

                if (Atomic32_tryset(&inSelf->count, current + 1, current, Atomic_MemoryOrder::RELEASE)) {
                    break;
                }
            }

            if (Atomic32_get(&inSelf->waiters, Atomic_MemoryOrder::RELAXED) > 0) {
                #if defined(__wasm_atomics__) || defined(__EMSCRIPTEN_PTHREADS__)
                    __builtin_wasm_memory_atomic_notify((int*) &inSelf->count, 1);
                #endif
            }
        #else
            pthread_mutex_t* const mutex = (pthread_mutex_t*) inSelf->storage;
            pthread_cond_t* const cond = (pthread_cond_t*) (inSelf->storage + sizeof(pthread_mutex_t));

            pthread_mutex_lock(mutex);

            const u32 current = Atomic32_get(&inSelf->count, Atomic_MemoryOrder::ACQUIRE);
            assert(current < inSelf->capacity);
            if (current < inSelf->capacity) {
                Atomic32_add(&inSelf->count, 1, Atomic_MemoryOrder::ACQUIRE_RELEASE);
                pthread_cond_signal(cond);
            }

            pthread_mutex_unlock(mutex);
        #endif
    }
}