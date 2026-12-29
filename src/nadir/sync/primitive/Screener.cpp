#include "Screener.hpp"
#include "Atomic.hpp"
#include "../../chrono/primitive/MonotonicInstant.hpp"
#include "../../../../common/CommonMacro.hpp"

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
            namespace {
                #if !defined(_WIN32) && !defined(__linux__) && !defined(__wasm__)
                    pthread_mutex_t screenMutex = PTHREAD_MUTEX_INITIALIZER;
                    pthread_cond_t screenCond = PTHREAD_COND_INITIALIZER;
                #endif
            }
        }
    }


    auto Screener_init(struct Screener* const inSelf) -> void {
        MACRO_ENFORCE(inSelf);
        MACRO_ENFORCE(!inSelf->valid);

        inSelf->epoch = 0;
        inSelf->valid = true;
    }
    auto Screener_destroy(struct Screener* const inSelf) -> void {
        MACRO_ENFORCE(inSelf);
        MACRO_ENFORCE(inSelf->valid);

        inSelf->epoch = 0;
        inSelf->valid = false;
    }


    auto Screener_screen(struct Screener* const inSelf, const bool* const inPassCondition) -> void {
        MACRO_ENFORCE(inSelf);
        MACRO_ENFORCE(inSelf->valid);
        MACRO_ENFORCE(inPassCondition);

        if (AtomicBool::get(inPassCondition, Atomic::MemoryOrder::ACQUIRE)) {
            return;
        }

        u32 observedEpoch = Atomic32::get(&(inSelf->epoch), Atomic::MemoryOrder::ACQUIRE);
        while (!AtomicBool::get(inPassCondition, Atomic::MemoryOrder::ACQUIRE)) {
            #ifdef _WIN32
                u32 assumption = observedEpoch;
                WaitOnAddress((volatile VOID*) &(inSelf->epoch), &assumption, sizeof(u32), INFINITE);
            #elif defined(__linux__)
                syscall(SYS_futex, &(inSelf->epoch), FUTEX_WAIT_PRIVATE, (int) observedEpoch, nullptr, nullptr, 0);
            #elif defined(__wasm__)
                #if defined(__wasm_atomics__) || defined(__EMSCRIPTEN_PTHREADS__)
                    __builtin_wasm_memory_atomic_wait32((int*) &(inSelf->epoch), (int) observedEpoch, -1);
                #endif
            #else
                const int locked = pthread_mutex_lock(&Internal::screenMutex);
                MACRO_ENFORCE(locked == 0);

                while (get(&(inSelf->epoch), Atomic::MemoryOrder::ACQUIRE) == observedEpoch) {
                    const int waited = pthread_cond_wait(&Internal::screenCond, &Internal::screenMutex);
                    MACRO_ENFORCE(waited == 0);
                }

                const int unlocked = pthread_mutex_unlock(&Internal::screenMutex);
                MACRO_ENFORCE(unlocked == 0);
            #endif

            observedEpoch = Atomic32::get(&(inSelf->epoch), Atomic::MemoryOrder::ACQUIRE);
        }
    }
    auto Screener_screenFor(struct Screener* const inSelf, const bool* const inPassCondition, const struct chrono::primitive::Duration inTimeout) -> bool {
        MACRO_ENFORCE(inSelf);
        MACRO_ENFORCE(inSelf->valid);
        MACRO_ENFORCE(inPassCondition);

        if (AtomicBool::get(inPassCondition, Atomic::MemoryOrder::ACQUIRE)) {
            return true;
        }

        const struct chrono::primitive::MonotonicInstant deadline = chrono::primitive::MonotonicInstant_add(chrono::primitive::MonotonicInstant_now(), inTimeout);
        u32 observedEpoch = Atomic32::get(&(inSelf->epoch), Atomic::MemoryOrder::ACQUIRE);
        while (!AtomicBool::get(inPassCondition, Atomic::MemoryOrder::ACQUIRE)) {
            const struct chrono::primitive::MonotonicInstant now = chrono::primitive::MonotonicInstant_now();
            if (!chrono::primitive::MonotonicInstant_less(now, deadline)) {
                return AtomicBool::get(inPassCondition, Atomic::MemoryOrder::ACQUIRE);
            }

            const struct chrono::primitive::Duration remaining = chrono::primitive::MonotonicInstant_diff(deadline, now);

            #ifdef _WIN32
                const i64 milliseconds = (remaining.nanoseconds / 1000000) + ((remaining.nanoseconds % 1000000 != 0) ? 1 : 0);
                const DWORD timeout = (DWORD) ((milliseconds > 0xFFFFFFFELL) ? 0xFFFFFFFELL : milliseconds);
                u32 assumption = observedEpoch;
                WaitOnAddress((volatile VOID*) &(inSelf->epoch), &assumption, sizeof(u32), timeout);
            #elif defined(__linux__)
                struct timespec timeout;
                timeout.tv_sec = (time_t) (remaining.nanoseconds / 1000000000);
                timeout.tv_nsec = (long) (remaining.nanoseconds % 1000000000);
                syscall(SYS_futex, &(inSelf->epoch), FUTEX_WAIT_PRIVATE, (int) observedEpoch, &timeout, nullptr, 0);
            #elif defined(__wasm__)
                #if defined(__wasm_atomics__) || defined(__EMSCRIPTEN_PTHREADS__)
                    __builtin_wasm_memory_atomic_wait32((int*) &(inSelf->epoch), (int) observedEpoch, (long long) remaining.nanoseconds);
                #endif
            #else
                struct timespec deadlineTime;
                const int measured = clock_gettime(CLOCK_REALTIME, &deadlineTime);
                MACRO_ENFORCE(measured == 0);

                deadlineTime.tv_sec += (time_t) (remaining.nanoseconds / 1000000000);
                deadlineTime.tv_nsec += (long) (remaining.nanoseconds % 1000000000);
                if (deadlineTime.tv_nsec >= 1000000000L) {
                    deadlineTime.tv_sec += 1;
                    deadlineTime.tv_nsec -= 1000000000L;
                }

                const int locked = pthread_mutex_lock(&Internal::screenMutex);
                MACRO_ENFORCE(locked == 0);

                if (get(&(inSelf->epoch), Atomic::MemoryOrder::ACQUIRE) == observedEpoch) {
                    pthread_cond_timedwait(&Internal::screenCond, &Internal::screenMutex, &deadlineTime);
                }

                const int unlocked = pthread_mutex_unlock(&Internal::screenMutex);
                MACRO_ENFORCE(unlocked == 0);
            #endif

            observedEpoch = Atomic32::get(&(inSelf->epoch), Atomic::MemoryOrder::ACQUIRE);
        }

        return true;
    }
    auto Screener_screenUntil(struct Screener* const inSelf, const bool* const inPassCondition, const struct chrono::primitive::MonotonicInstant inDeadline) -> bool {
        MACRO_ENFORCE(inSelf);
        MACRO_ENFORCE(inSelf->valid);
        MACRO_ENFORCE(inPassCondition);

        const struct chrono::primitive::MonotonicInstant now = chrono::primitive::MonotonicInstant_now();
        if (!chrono::primitive::MonotonicInstant_less(now, inDeadline)) {
            return AtomicBool::get(inPassCondition, Atomic::MemoryOrder::ACQUIRE);
        }

        return Screener_screenFor(inSelf, inPassCondition, chrono::primitive::MonotonicInstant_diff(inDeadline, now));
    }
    auto Screener_rescreen(struct Screener* const inSelf) -> void {
        MACRO_ENFORCE(inSelf);
        MACRO_ENFORCE(inSelf->valid);

        Atomic32::add(&(inSelf->epoch), 1, Atomic::MemoryOrder::ACQUIRE_RELEASE);

        #ifdef _WIN32
            WakeByAddressAll((PVOID) &(inSelf->epoch));
        #elif defined(__linux__)
            syscall(SYS_futex, &(inSelf->epoch), FUTEX_WAKE_PRIVATE, 0x7FFFFFFF, nullptr, nullptr, 0);
        #elif defined(__wasm__)
            #if defined(__wasm_atomics__) || defined(__EMSCRIPTEN_PTHREADS__)
                __builtin_wasm_memory_atomic_notify((int*) &(inSelf->epoch), 0x7FFFFFFF);
            #endif
        #else
            const int locked = pthread_mutex_lock(&Internal::screenMutex);
            MACRO_ENFORCE(locked == 0);

            pthread_cond_broadcast(&Internal::screenCond);

            const int unlocked = pthread_mutex_unlock(&Internal::screenMutex);
            MACRO_ENFORCE(unlocked == 0);
        #endif
    }
}