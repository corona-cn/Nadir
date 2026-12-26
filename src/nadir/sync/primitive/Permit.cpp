#include "Permit.hpp"
#include "Atomic.hpp"
#include "../../chrono/primitive/Duration.hpp"
#include "../../chrono/primitive/MonotonicInstant.hpp"
#include "../../../../common/CommonMacro.hpp"

#include <time.h>

#ifdef _WIN32
    #if defined(_WIN32_WINNT) && (_WIN32_WINNT < 0x0602)
        #error "_WIN32_WINNT must be 0x0602 or later (Windows 8 or later)."
    #endif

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


    auto Permit_init(struct Permit* const inSelf, const u32 inCapacity, const u32 inAvailable) -> void {
        MACRO_ENFORCE(inSelf);
        MACRO_ENFORCE(!inSelf->valid);
        MACRO_ENFORCE(inCapacity > 0);
        MACRO_ENFORCE(inAvailable <= inCapacity);

        inSelf->capacity = inCapacity;
        inSelf->count = inAvailable;
        inSelf->waiters = 0;

        #ifdef _WIN32
            inSelf->valid = true;
        #elif defined(__linux__)
            inSelf->valid = true;
        #elif defined(__wasm__)
            inSelf->valid = true;
        #else
            MACRO_ENFORCE(sizeof(pthread_mutex_t) + sizeof(pthread_cond_t) <= sizeof(inSelf->storage));

            pthread_mutex_t* const mutex = (pthread_mutex_t*) inSelf->storage;
            pthread_cond_t* const cond = (pthread_cond_t*) (inSelf->storage + sizeof(pthread_mutex_t));

            const int mutexInitialized = pthread_mutex_init(mutex, nullptr);
            MACRO_ENFORCE(mutexInitialized == 0);

            const int condInitialized = pthread_cond_init(cond, nullptr);
            MACRO_ENFORCE(condInitialized == 0);

            inSelf->valid = true;
        #endif
    }
    auto Permit_destroy(struct Permit* const inSelf) -> void {
        MACRO_ENFORCE(inSelf);
        MACRO_ENFORCE(inSelf->valid);
        MACRO_ENFORCE(Atomic32_get(&(inSelf->waiters), Atomic_MemoryOrder::ACQUIRE) == 0);

        #ifdef _WIN32
            inSelf->valid = false;
        #elif defined(__linux__)
            inSelf->valid = false;
        #elif defined(__wasm__)
            inSelf->valid = false;
        #else
            pthread_mutex_t* const mutex = (pthread_mutex_t*) inSelf->storage;
            pthread_cond_t* const cond = (pthread_cond_t*) (inSelf->storage + sizeof(pthread_mutex_t));

            const int condDestroyed = pthread_cond_destroy(cond);
            MACRO_ENFORCE(condDestroyed == 0);

            const int mutexDestroyed = pthread_mutex_destroy(mutex);
            MACRO_ENFORCE(mutexDestroyed == 0);

            inSelf->valid = false;
        #endif
    }


    auto Permit_take(struct Permit* const inSelf) -> void {
        MACRO_ENFORCE(inSelf);
        MACRO_ENFORCE(inSelf->valid);

        #ifdef _WIN32
            u32 spinCount = 0;
            while (true) {
                const u32 current = Atomic32_get(&(inSelf->count), Atomic_MemoryOrder::RELAXED);
                if (current > 0) {
                    if (Atomic32_tryset(&(inSelf->count), current - 1, current, Atomic_MemoryOrder::ACQUIRE)) {
                        return;
                    }

                    continue;
                }

                if (spinCount < Internal::PERMIT_SPIN_LIMIT) {
                    ++spinCount;
                    continue;
                }

                Atomic32_add(&(inSelf->waiters), 1, Atomic_MemoryOrder::ACQUIRE_RELEASE);

                u32 assumption = current;
                WaitOnAddress((volatile VOID*) &(inSelf->count), &assumption, sizeof(u32), INFINITE);

                Atomic32_sub(&(inSelf->waiters), 1, Atomic_MemoryOrder::ACQUIRE_RELEASE);

                spinCount = 0;
            }
        #elif defined(__linux__)
            u32 spinCount = 0;
            while (true) {
                const u32 current = Atomic32_get(&(inSelf->count), Atomic_MemoryOrder::RELAXED);
                if (current > 0) {
                    if (Atomic32_tryset(&(inSelf->count), current - 1, current, Atomic_MemoryOrder::ACQUIRE)) {
                        return;
                    }

                    continue;
                }

                if (spinCount < Internal::PERMIT_SPIN_LIMIT) {
                    ++spinCount;
                    continue;
                }

                Atomic32_add(&(inSelf->waiters), 1, Atomic_MemoryOrder::ACQUIRE_RELEASE);

                syscall(SYS_futex, &(inSelf->count), FUTEX_WAIT_PRIVATE, 0, nullptr, nullptr, 0);

                Atomic32_sub(&(inSelf->waiters), 1, Atomic_MemoryOrder::ACQUIRE_RELEASE);

                spinCount = 0;
            }
        #elif defined(__wasm__)
            u32 spinCount = 0;
            while (true) {
                const u32 current = Atomic32_get(&(inSelf->count), Atomic_MemoryOrder::RELAXED);
                if (current > 0) {
                    if (Atomic32_tryset(&(inSelf->count), current - 1, current, Atomic_MemoryOrder::ACQUIRE)) {
                        return;
                    }

                    continue;
                }

                if (spinCount < Internal::PERMIT_SPIN_LIMIT) {
                    ++spinCount;
                    continue;
                }

                Atomic32_add(&(inSelf->waiters), 1, Atomic_MemoryOrder::ACQUIRE_RELEASE);

                #if defined(__wasm_atomics__) || defined(__EMSCRIPTEN_PTHREADS__)
                    __builtin_wasm_memory_atomic_wait32((int*) &(inSelf->count), 0, -1);
                #endif

                Atomic32_sub(&(inSelf->waiters), 1, Atomic_MemoryOrder::ACQUIRE_RELEASE);

                spinCount = 0;
            }
        #else
            pthread_mutex_t* const mutex = (pthread_mutex_t*) inSelf->storage;
            pthread_cond_t* const cond = (pthread_cond_t*) (inSelf->storage + sizeof(pthread_mutex_t));

            const int locked = pthread_mutex_lock(mutex);
            MACRO_ENFORCE(locked == 0);

            while (Atomic32_get(&(inSelf->count), Atomic_MemoryOrder::ACQUIRE) == 0) {
                Atomic32_add(&(inSelf->waiters), 1, Atomic_MemoryOrder::ACQUIRE_RELEASE);

                const int waited = pthread_cond_wait(cond, mutex);
                MACRO_ENFORCE(waited == 0);

                Atomic32_sub(&(inSelf->waiters), 1, Atomic_MemoryOrder::ACQUIRE_RELEASE);
            }

            Atomic32_sub(&(inSelf->count), 1, Atomic_MemoryOrder::ACQUIRE_RELEASE);

            const int unlocked = pthread_mutex_unlock(mutex);
            MACRO_ENFORCE(unlocked == 0);
        #endif
    }
    auto Permit_tryTake(struct Permit* const inSelf) -> bool {
        MACRO_ENFORCE(inSelf);
        MACRO_ENFORCE(inSelf->valid);

        #ifdef _WIN32
            while (true) {
                const u32 current = Atomic32_get(&(inSelf->count), Atomic_MemoryOrder::RELAXED);
                if (current == 0) {
                    return false;
                }

                if (Atomic32_tryset(&(inSelf->count), current - 1, current, Atomic_MemoryOrder::ACQUIRE)) {
                    return true;
                }
            }
        #elif defined(__linux__)
            while (true) {
                const u32 current = Atomic32_get(&(inSelf->count), Atomic_MemoryOrder::RELAXED);
                if (current == 0) {
                    return false;
                }

                if (Atomic32_tryset(&(inSelf->count), current - 1, current, Atomic_MemoryOrder::ACQUIRE)) {
                    return true;
                }
            }
        #elif defined(__wasm__)
            while (true) {
                const u32 current = Atomic32_get(&(inSelf->count), Atomic_MemoryOrder::RELAXED);
                if (current == 0) {
                    return false;
                }

                if (Atomic32_tryset(&(inSelf->count), current - 1, current, Atomic_MemoryOrder::ACQUIRE)) {
                    return true;
                }
            }
        #else
            pthread_mutex_t* const mutex = (pthread_mutex_t*) inSelf->storage;

            const int locked = pthread_mutex_lock(mutex);
            MACRO_ENFORCE(locked == 0);

            if (Atomic32_get(&(inSelf->count), Atomic_MemoryOrder::ACQUIRE) == 0) {
                const int unlocked = pthread_mutex_unlock(mutex);
                MACRO_ENFORCE(unlocked == 0);

                return false;
            }

            Atomic32_sub(&(inSelf->count), 1, Atomic_MemoryOrder::ACQUIRE_RELEASE);

            const int unlocked = pthread_mutex_unlock(mutex);
            MACRO_ENFORCE(unlocked == 0);

            return true;
        #endif
    }
    auto Permit_takeFor(struct Permit* const inSelf, const struct chrono::primitive::Duration inTimeout) -> bool {
        MACRO_ENFORCE(inSelf);
        MACRO_ENFORCE(inSelf->valid);

        const struct chrono::primitive::MonotonicInstant deadline = chrono::primitive::MonotonicInstant_add(chrono::primitive::MonotonicInstant_now(), inTimeout);

        #ifdef _WIN32
            u32 spinCount = 0;
            while (true) {
                const u32 current = Atomic32_get(&(inSelf->count), Atomic_MemoryOrder::RELAXED);
                if (current > 0) {
                    if (Atomic32_tryset(&(inSelf->count), current - 1, current, Atomic_MemoryOrder::ACQUIRE)) {
                        return true;
                    }

                    continue;
                }

                const struct chrono::primitive::MonotonicInstant now = chrono::primitive::MonotonicInstant_now();
                if (!chrono::primitive::MonotonicInstant_less(now, deadline)) {
                    return false;
                }

                if (spinCount < Internal::PERMIT_SPIN_LIMIT) {
                    ++spinCount;
                    continue;
                }

                const struct chrono::primitive::Duration remaining = chrono::primitive::MonotonicInstant_diff(deadline, now);
                const i64 milliseconds = (remaining.nanoseconds / 1000000) + ((remaining.nanoseconds % 1000000 != 0) ? 1 : 0);
                const DWORD timeout = (DWORD) ((milliseconds > 0xFFFFFFFELL) ? 0xFFFFFFFELL : milliseconds);

                Atomic32_add(&(inSelf->waiters), 1, Atomic_MemoryOrder::ACQUIRE_RELEASE);

                u32 assumption = current;
                WaitOnAddress((volatile VOID*) &(inSelf->count), &assumption, sizeof(u32), timeout);

                Atomic32_sub(&(inSelf->waiters), 1, Atomic_MemoryOrder::ACQUIRE_RELEASE);

                spinCount = 0;
            }
        #elif defined(__linux__)
            u32 spinCount = 0;
            while (true) {
                const u32 current = Atomic32_get(&(inSelf->count), Atomic_MemoryOrder::RELAXED);
                if (current > 0) {
                    if (Atomic32_tryset(&(inSelf->count), current - 1, current, Atomic_MemoryOrder::ACQUIRE)) {
                        return true;
                    }

                    continue;
                }

                const struct chrono::primitive::MonotonicInstant now = chrono::primitive::MonotonicInstant_now();
                if (!chrono::primitive::MonotonicInstant_less(now, deadline)) {
                    return false;
                }

                if (spinCount < Internal::PERMIT_SPIN_LIMIT) {
                    ++spinCount;
                    continue;
                }

                const struct chrono::primitive::Duration remaining = chrono::primitive::MonotonicInstant_diff(deadline, now);

                struct timespec timeout;
                timeout.tv_sec = (time_t) (remaining.nanoseconds / 1000000000);
                timeout.tv_nsec = (long) (remaining.nanoseconds % 1000000000);

                Atomic32_add(&(inSelf->waiters), 1, Atomic_MemoryOrder::ACQUIRE_RELEASE);

                syscall(SYS_futex, &(inSelf->count), FUTEX_WAIT_PRIVATE, 0, &timeout, nullptr, 0);

                Atomic32_sub(&(inSelf->waiters), 1, Atomic_MemoryOrder::ACQUIRE_RELEASE);

                spinCount = 0;
            }
        #elif defined(__wasm__)
            u32 spinCount = 0;
            while (true) {
                const u32 current = Atomic32_get(&(inSelf->count), Atomic_MemoryOrder::RELAXED);
                if (current > 0) {
                    if (Atomic32_tryset(&(inSelf->count), current - 1, current, Atomic_MemoryOrder::ACQUIRE)) {
                        return true;
                    }

                    continue;
                }

                const struct chrono::primitive::MonotonicInstant now = chrono::primitive::MonotonicInstant_now();
                if (!chrono::primitive::MonotonicInstant_less(now, deadline)) {
                    return false;
                }

                if (spinCount < Internal::PERMIT_SPIN_LIMIT) {
                    ++spinCount;
                    continue;
                }

                const struct chrono::primitive::Duration remaining = chrono::primitive::MonotonicInstant_diff(deadline, now);

                Atomic32_add(&(inSelf->waiters), 1, Atomic_MemoryOrder::ACQUIRE_RELEASE);

                #if defined(__wasm_atomics__) || defined(__EMSCRIPTEN_PTHREADS__)
                    __builtin_wasm_memory_atomic_wait32((int*) &(inSelf->count), 0, (long long) remaining.nanoseconds);
                #endif

                Atomic32_sub(&(inSelf->waiters), 1, Atomic_MemoryOrder::ACQUIRE_RELEASE);

                spinCount = 0;
            }
        #else
            pthread_mutex_t* const mutex = (pthread_mutex_t*) inSelf->storage;
            pthread_cond_t* const cond = (pthread_cond_t*) (inSelf->storage + sizeof(pthread_mutex_t));

            const int locked = pthread_mutex_lock(mutex);
            MACRO_ENFORCE(locked == 0);

            while (Atomic32_get(&(inSelf->count), Atomic_MemoryOrder::ACQUIRE) == 0) {
                const struct chrono::primitive::MonotonicInstant now = chrono::primitive::MonotonicInstant_now();
                if (!chrono::primitive::MonotonicInstant_less(now, deadline)) {
                    const int unlocked = pthread_mutex_unlock(mutex);
                    MACRO_ENFORCE(unlocked == 0);

                    return false;
                }

                const struct chrono::primitive::Duration remaining = chrono::primitive::MonotonicInstant_diff(deadline, now);

                struct timespec deadlineTime;
                const int measured = clock_gettime(CLOCK_REALTIME, &deadlineTime);
                MACRO_ENFORCE(measured == 0);

                deadlineTime.tv_sec += (time_t) (remaining.nanoseconds / 1000000000);
                deadlineTime.tv_nsec += (long) (remaining.nanoseconds % 1000000000);
                if (deadlineTime.tv_nsec >= 1000000000L) {
                    deadlineTime.tv_sec += 1;
                    deadlineTime.tv_nsec -= 1000000000L;
                }

                Atomic32_add(&(inSelf->waiters), 1, Atomic_MemoryOrder::ACQUIRE_RELEASE);

                pthread_cond_timedwait(cond, mutex, &deadlineTime);

                Atomic32_sub(&(inSelf->waiters), 1, Atomic_MemoryOrder::ACQUIRE_RELEASE);
            }

            Atomic32_sub(&(inSelf->count), 1, Atomic_MemoryOrder::ACQUIRE_RELEASE);

            const int unlocked = pthread_mutex_unlock(mutex);
            MACRO_ENFORCE(unlocked == 0);

            return true;
        #endif
    }
    auto Permit_takeUntil(struct Permit* const inSelf, const struct chrono::primitive::MonotonicInstant inDeadline) -> bool {
        MACRO_ENFORCE(inSelf);
        MACRO_ENFORCE(inSelf->valid);

        const struct chrono::primitive::MonotonicInstant now = chrono::primitive::MonotonicInstant_now();
        if (!chrono::primitive::MonotonicInstant_less(now, inDeadline)) {
            return Permit_tryTake(inSelf);
        }

        return Permit_takeFor(inSelf, chrono::primitive::MonotonicInstant_diff(inDeadline, now));
    }
    auto Permit_give(struct Permit* const inSelf) -> void {
        MACRO_ENFORCE(inSelf);
        MACRO_ENFORCE(inSelf->valid);

        #ifdef _WIN32
            while (true) {
                const u32 current = Atomic32_get(&(inSelf->count), Atomic_MemoryOrder::RELAXED);
                MACRO_ENFORCE(current < inSelf->capacity);

                if (Atomic32_tryset(&(inSelf->count), current + 1, current, Atomic_MemoryOrder::RELEASE)) {
                    break;
                }
            }

            if (Atomic32_get(&(inSelf->waiters), Atomic_MemoryOrder::RELAXED) > 0) {
                WakeByAddressSingle((PVOID) &(inSelf->count));
            }
        #elif defined(__linux__)
            while (true) {
                const u32 current = Atomic32_get(&(inSelf->count), Atomic_MemoryOrder::RELAXED);
                MACRO_ENFORCE(current < inSelf->capacity);

                if (Atomic32_tryset(&(inSelf->count), current + 1, current, Atomic_MemoryOrder::RELEASE)) {
                    break;
                }
            }

            if (Atomic32_get(&(inSelf->waiters), Atomic_MemoryOrder::RELAXED) > 0) {
                syscall(SYS_futex, &(inSelf->count), FUTEX_WAKE_PRIVATE, 1, nullptr, nullptr, 0);
            }
        #elif defined(__wasm__)
            while (true) {
                const u32 current = Atomic32_get(&(inSelf->count), Atomic_MemoryOrder::RELAXED);
                MACRO_ENFORCE(current < inSelf->capacity);

                if (Atomic32_tryset(&(inSelf->count), current + 1, current, Atomic_MemoryOrder::RELEASE)) {
                    break;
                }
            }

            if (Atomic32_get(&(inSelf->waiters), Atomic_MemoryOrder::RELAXED) > 0) {
                #if defined(__wasm_atomics__) || defined(__EMSCRIPTEN_PTHREADS__)
                    __builtin_wasm_memory_atomic_notify((int*) &(inSelf->count), 1);
                #endif
            }
        #else
            pthread_mutex_t* const mutex = (pthread_mutex_t*) inSelf->storage;
            pthread_cond_t* const cond = (pthread_cond_t*) (inSelf->storage + sizeof(pthread_mutex_t));

            const int locked = pthread_mutex_lock(mutex);
            MACRO_ENFORCE(locked == 0);

            const u32 current = Atomic32_get(&(inSelf->count), Atomic_MemoryOrder::ACQUIRE);
            MACRO_ENFORCE(current < inSelf->capacity);

            Atomic32_add(&(inSelf->count), 1, Atomic_MemoryOrder::ACQUIRE_RELEASE);

            const int signaled = pthread_cond_signal(cond);
            MACRO_ENFORCE(signaled == 0);

            const int unlocked = pthread_mutex_unlock(mutex);
            MACRO_ENFORCE(unlocked == 0);
        #endif
    }
}