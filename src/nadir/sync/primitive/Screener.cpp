#include "Screener.hpp"
#include "Atomic.hpp"
#include "../../chrono/primitive/MonotonicInstant.hpp"

#include <assert.h>

#ifdef _WIN32
    #ifndef _WIN32_WINNT
        #define _WIN32_WINNT \
            0x0602
    #endif

    #include <windows.h>
#else
    #include <pthread.h>
    #include <sched.h>
    #include <time.h>

    #if defined(__linux__)
        #include <linux/futex.h>
        #include <sys/syscall.h>
        #include <unistd.h>
    #endif
#endif

namespace Nadir::src::sync::primitive {
    namespace {
        namespace Internal {
            #if !defined(_WIN32) && !defined(__linux__) && !defined(__wasm__)
                pthread_mutex_t screenMutex = PTHREAD_MUTEX_INITIALIZER;
                pthread_cond_t screenCond = PTHREAD_COND_INITIALIZER;
            #endif
        }
    }

    auto Screener_init(struct Screener* const inSelf) -> bool {
        if (!inSelf || inSelf->valid) {
            return false;
        }

        inSelf->epoch = 0;
        inSelf->valid = true;

        return true;
    }
    auto Screener_destroy(struct Screener* const inSelf) -> bool {
        if (!inSelf || !inSelf->valid) {
            return false;
        }

        inSelf->epoch = 0;
        inSelf->valid = false;

        return true;
    }

    auto Screener_screen(struct Screener* const inSelf, const bool* const inPassCondition) -> void {
        assert(inSelf && inSelf->valid && inPassCondition);
        if (!inSelf || !inSelf->valid || !inPassCondition) {
            return;
        }

        if (AtomicBool_get(inPassCondition, Atomic_MemoryOrder::ACQUIRE)) {
            return;
        }

        u32 observedEpoch = Atomic32_get(&inSelf->epoch, Atomic_MemoryOrder::ACQUIRE);
        while (!AtomicBool_get(inPassCondition, Atomic_MemoryOrder::ACQUIRE)) {
            #ifdef _WIN32
                u32 assumption = observedEpoch;
                WaitOnAddress((volatile VOID*) &inSelf->epoch, &assumption, sizeof(u32), INFINITE);
            #elif defined(__linux__)
                syscall(SYS_futex, &inSelf->epoch, FUTEX_WAIT_PRIVATE, (int) observedEpoch, nullptr, nullptr, 0);
            #elif defined(__wasm__)
                #if defined(__wasm_atomics__) || defined(__EMSCRIPTEN_PTHREADS__)
                    __builtin_wasm_memory_atomic_wait32((int*) &inSelf->epoch, (int) observedEpoch, -1);
                #endif
            #else
                pthread_mutex_lock(&Internal::screenMutex);
                while (Atomic32_get(&inSelf->epoch, Atomic_MemoryOrder::ACQUIRE) == observedEpoch) {
                    pthread_cond_wait(&Internal::screenCond, &Internal::screenMutex);
                }
                pthread_mutex_unlock(&Internal::screenMutex);
            #endif

            observedEpoch = Atomic32_get(&inSelf->epoch, Atomic_MemoryOrder::ACQUIRE);
        }
    }
    auto Screener_screenfor(struct Screener* const inSelf, const bool* const inPassCondition, const struct chrono::primitive::Duration inTimeout) -> bool {
        assert(inSelf && inSelf->valid && inPassCondition);
        if (!inSelf || !inSelf->valid || !inPassCondition) {
            return false;
        }

        if (AtomicBool_get(inPassCondition, Atomic_MemoryOrder::ACQUIRE)) {
            return true;
        }

        const struct chrono::primitive::MonotonicInstant deadline = chrono::primitive::MonotonicInstant_add(chrono::primitive::MonotonicInstant_now(), inTimeout);
        u32 observedEpoch = Atomic32_get(&inSelf->epoch, Atomic_MemoryOrder::ACQUIRE);
        while (!AtomicBool_get(inPassCondition, Atomic_MemoryOrder::ACQUIRE)) {
            const struct chrono::primitive::MonotonicInstant now = chrono::primitive::MonotonicInstant_now();
            if (!chrono::primitive::MonotonicInstant_less(now, deadline)) {
                return AtomicBool_get(inPassCondition, Atomic_MemoryOrder::ACQUIRE);
            }

            const struct chrono::primitive::Duration remaining = chrono::primitive::MonotonicInstant_diff(deadline, now);

            #ifdef _WIN32
                const DWORD timeout = (DWORD) ((remaining.nanoseconds + 999999) / 1000000);
                u32 assumption = observedEpoch;
                WaitOnAddress((volatile VOID*) &inSelf->epoch, &assumption, sizeof(u32), timeout);
            #elif defined(__linux__)
                struct timespec timeout;
                timeout.tv_sec = (time_t) (remaining.nanoseconds / 1000000000);
                timeout.tv_nsec = (long) (remaining.nanoseconds % 1000000000);
                syscall(SYS_futex, &inSelf->epoch, FUTEX_WAIT_PRIVATE, (int) observedEpoch, &timeout, nullptr, 0);
            #elif defined(__wasm__)
                #if defined(__wasm_atomics__) || defined(__EMSCRIPTEN_PTHREADS__)
                    __builtin_wasm_memory_atomic_wait32((int*) &inSelf->epoch, (int) observedEpoch, (long long) remaining.nanoseconds);
                #endif
            #else
                struct timespec deadlineTime;
                clock_gettime(CLOCK_REALTIME, &deadlineTime);
                deadlineTime.tv_sec += (time_t) (remaining.nanoseconds / 1000000000);
                deadlineTime.tv_nsec += (long) (remaining.nanoseconds % 1000000000);
                if (deadlineTime.tv_nsec >= 1000000000L) {
                    deadlineTime.tv_sec += 1;
                    deadlineTime.tv_nsec -= 1000000000L;
                }

                pthread_mutex_lock(&Internal::screenMutex);
                if (Atomic32_get(&inSelf->epoch, Atomic_MemoryOrder::ACQUIRE) == observedEpoch) {
                    pthread_cond_timedwait(&Internal::screenCond, &Internal::screenMutex, &deadlineTime);
                }
                pthread_mutex_unlock(&Internal::screenMutex);
            #endif

            observedEpoch = Atomic32_get(&inSelf->epoch, Atomic_MemoryOrder::ACQUIRE);
        }

        return true;
    }
    auto Screener_screenuntil(struct Screener* const inSelf, const bool* const inPassCondition, const struct chrono::primitive::MonotonicInstant inDeadline) -> bool {
        assert(inSelf && inSelf->valid && inPassCondition);
        if (!inSelf || !inSelf->valid || !inPassCondition) {
            return false;
        }

        const struct chrono::primitive::MonotonicInstant now = chrono::primitive::MonotonicInstant_now();
        if (!chrono::primitive::MonotonicInstant_less(now, inDeadline)) {
            return AtomicBool_get(inPassCondition, Atomic_MemoryOrder::ACQUIRE);
        }

        return Screener_screenfor(inSelf, inPassCondition, chrono::primitive::MonotonicInstant_diff(inDeadline, now));
    }
    auto Screener_rescreen(struct Screener* const inSelf) -> void {
        assert(inSelf && inSelf->valid);
        if (!inSelf || !inSelf->valid) {
            return;
        }

        Atomic32_add(&inSelf->epoch, 1, Atomic_MemoryOrder::ACQUIRE_RELEASE);

        #ifdef _WIN32
            WakeByAddressAll((PVOID) &inSelf->epoch);
        #elif defined(__linux__)
            syscall(SYS_futex, &inSelf->epoch, FUTEX_WAKE_PRIVATE, 0x7FFFFFFF, nullptr, nullptr, 0);
        #elif defined(__wasm__)
            #if defined(__wasm_atomics__) || defined(__EMSCRIPTEN_PTHREADS__)
                __builtin_wasm_memory_atomic_notify((int*) &inSelf->epoch, 0x7FFFFFFF);
            #endif
        #else
            pthread_mutex_lock(&Internal::screenMutex);
            pthread_cond_broadcast(&Internal::screenCond);
            pthread_mutex_unlock(&Internal::screenMutex);
        #endif
    }
}