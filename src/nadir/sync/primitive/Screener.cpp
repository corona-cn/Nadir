#include "Screener.hpp"
#include "Atomic.hpp"
#include "../../chrono/primitive/clock/MonotonicClock.hpp"

#include <assert.h>

#ifdef _WIN32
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
        if (!inSelf) {
            return false;
        }

        inSelf->epoch = 0;

        return true;
    }
    auto Screener_destroy(struct Screener* const inSelf) -> bool {
        if (!inSelf) {
            return false;
        }

        inSelf->epoch = 0;

        return true;
    }

    auto Screener_screen(struct Screener* const inSelf, const bool* const inPassCondition) -> void {
        assert(inSelf && inPassCondition);
        if (!inSelf || !inPassCondition) {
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
    auto Screener_screenms(struct Screener* const inSelf, const bool* const inPassCondition, const u64 inTimeoutMilliseconds) -> bool {
        assert(inSelf && inPassCondition);
        if (!inSelf || !inPassCondition) {
            return false;
        }

        if (AtomicBool_get(inPassCondition, Atomic_MemoryOrder::ACQUIRE)) {
            return true;
        }

        const u64 deadlineMs = chrono::primitive::clock::MonotonicClock_nowms() + inTimeoutMilliseconds;
        u32 observedEpoch = Atomic32_get(&inSelf->epoch, Atomic_MemoryOrder::ACQUIRE);
        while (!AtomicBool_get(inPassCondition, Atomic_MemoryOrder::ACQUIRE)) {
            const u64 nowMs = chrono::primitive::clock::MonotonicClock_nowms();
            if (nowMs >= deadlineMs) {
                return AtomicBool_get(inPassCondition, Atomic_MemoryOrder::ACQUIRE);
            }

            const u64 remainingMs = deadlineMs - nowMs;

            #ifdef _WIN32
                const DWORD timeout = (remainingMs > 0xFFFFFFFFULL) ? 0xFFFFFFFFUL : (DWORD) remainingMs;
                u32 assumption = observedEpoch;
                WaitOnAddress((volatile VOID*) &inSelf->epoch, &assumption, sizeof(u32), timeout);
            #elif defined(__linux__)
                struct timespec timeout;
                timeout.tv_sec = (time_t) (remainingMs / 1000ULL);
                timeout.tv_nsec = (long) ((remainingMs % 1000ULL) * 1000000ULL);
                syscall(SYS_futex, &inSelf->epoch, FUTEX_WAIT_PRIVATE, (int) observedEpoch, &timeout, nullptr, 0);
            #elif defined(__wasm__)
                #if defined(__wasm_atomics__) || defined(__EMSCRIPTEN_PTHREADS__)
                    __builtin_wasm_memory_atomic_wait32((int*) &inSelf->epoch, (int) observedEpoch, (long long) (remainingMs * 1000000ULL));
                #endif
            #else
                struct timespec deadline;
                clock_gettime(CLOCK_REALTIME, &deadline);
                deadline.tv_sec += (time_t) (remainingMs / 1000ULL);
                deadline.tv_nsec += (long) ((remainingMs % 1000ULL) * 1000000ULL);
                if (deadline.tv_nsec >= 1000000000L) {
                    deadline.tv_sec += 1;
                    deadline.tv_nsec -= 1000000000L;
                }

                pthread_mutex_lock(&Internal::screenMutex);
                if (Atomic32_get(&inSelf->epoch, Atomic_MemoryOrder::ACQUIRE) == observedEpoch) {
                    pthread_cond_timedwait(&Internal::screenCond, &Internal::screenMutex, &deadline);
                }
                pthread_mutex_unlock(&Internal::screenMutex);
            #endif

            observedEpoch = Atomic32_get(&inSelf->epoch, Atomic_MemoryOrder::ACQUIRE);
        }

        return true;
    }
    auto Screener_rescreen(struct Screener* const inSelf) -> void {
        assert(inSelf);
        if (!inSelf) {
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