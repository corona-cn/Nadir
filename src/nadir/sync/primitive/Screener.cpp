#include "Screener.hpp"
#include "Atomic.hpp"

#include <assert.h>

#ifdef _WIN32
    #include <windows.h>
#else
    #include <pthread.h>
    #include <sched.h>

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

        if (AtomicBool_get(inPassCondition, MemoryOrder::ACQUIRE)) {
            return;
        }

        u32 observedEpoch = Atomic32_get(&inSelf->epoch, MemoryOrder::ACQUIRE);
        while (!AtomicBool_get(inPassCondition, MemoryOrder::ACQUIRE)) {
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
                while (Atomic32_get(&inSelf->epoch, MemoryOrder::ACQUIRE) == observedEpoch) {
                    pthread_cond_wait(&Internal::screenCond, &Internal::screenMutex);
                }
                pthread_mutex_unlock(&Internal::screenMutex);
            #endif

            observedEpoch = Atomic32_get(&inSelf->epoch, MemoryOrder::ACQUIRE);
        }
    }
    auto Screener_rescreen(struct Screener* const inSelf) -> void {
        assert(inSelf);
        if (!inSelf) {
            return;
        }

        Atomic32_add(&inSelf->epoch, 1, MemoryOrder::ACQUIRE_RELEASE);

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