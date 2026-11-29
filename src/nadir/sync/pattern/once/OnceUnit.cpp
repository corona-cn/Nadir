#include "OnceUnit.hpp"
#include "../../primitive/atomic/Atomic.hpp"

#include <assert.h>
#include <stdlib.h>

#ifdef _WIN32
    #include <windows.h>
    #include <intrin.h>
#else
    #include <pthread.h>
    #include <sched.h>

    #if defined(__linux__)
        #include <linux/futex.h>
        #include <sys/syscall.h>
        #include <unistd.h>
    #endif
#endif

namespace Nadir::src::sync::pattern::once {
    namespace {
        namespace Internal {
            namespace {
                constexpr u32 SPIN_LIMIT = 16;
            }

            namespace {
                #if !defined(_WIN32) && !defined(__linux__) && !defined(__wasm__)
                    pthread_mutex_t onceUnitMutex = PTHREAD_MUTEX_INITIALIZER;
                    pthread_cond_t onceUnitCond = PTHREAD_COND_INITIALIZER;
                #endif
            }
        }
    }

    auto OnceUnit_init(struct OnceUnit* const self) -> bool {
        if (!self) {
            return false;
        }

        self->storage = (u32) OnceUnit::State::VACANT;
        self->valid = true;

        return true;
    }
    auto OnceUnit_destroy(struct OnceUnit* const self) -> bool {
        if (!self) {
            return false;
        }

        self->valid = false;

        return true;
    }

    auto OnceUnit_occupy(struct OnceUnit* const self) -> bool {
        assert(self && self->valid);
        if (!self || !self->valid) {
            return false;
        }

        if (primitive::atomic::Atomic32_tryset(&self->storage, (u32) OnceUnit::State::OCCUPIED, (u32) OnceUnit::State::VACANT, primitive::atomic::MemoryOrder::ACQUIRE)) {
            return true;
        }

        for (u32 spin = 0; spin < Internal::SPIN_LIMIT; ++spin) {
            if (primitive::atomic::Atomic32_get(&self->storage, primitive::atomic::MemoryOrder::ACQUIRE) == (u32) OnceUnit::State::SEALED) {
                return false;
            }

            #ifdef _WIN32
                YieldProcessor();
            #else
                #if defined(__i386__) || defined(__x86_64__)
                    __builtin_ia32_pause();
                #else
                    sched_yield();
                #endif
            #endif
        }

        #ifdef _WIN32
            while (true) {
                if (primitive::atomic::Atomic32_get(&self->storage, primitive::atomic::MemoryOrder::ACQUIRE) == (u32) OnceUnit::State::SEALED) {
                    return false;
                }

                u32 assumption = (u32) OnceUnit::State::OCCUPIED;
                WaitOnAddress((volatile VOID*) &self->storage, &assumption, sizeof(u32), INFINITE);
            }
        #elif defined(__linux__)
            while (atomic::Atomic32_get(&self->storage, atomic::MemoryOrder::ACQUIRE) != (u32) OnceUnit::State::SEALED) {
                syscall(SYS_futex, &self->storage, FUTEX_WAIT_PRIVATE, (int) OnceUnit::State::OCCUPIED, nullptr, nullptr, 0);
            }

            return false;
        #elif defined(__wasm__)
            #if defined(__wasm_atomics__) || defined(__EMSCRIPTEN_PTHREADS__)
                while (atomic::Atomic32_get(&self->storage, atomic::MemoryOrder::ACQUIRE) != (u32) OnceUnit::State::SEALED) {
                    __builtin_wasm_memory_atomic_wait32((int*) &self->storage, (int) OnceUnit::State::OCCUPIED, -1);
                }
            #endif

            return false;
        #else
            pthread_mutex_lock(&Internal::onceUnitMutex);
            while (atomic::Atomic32_get(&self->storage, atomic::MemoryOrder::ACQUIRE) != (u32) OnceUnit::State::SEALED) {
                pthread_cond_wait(&Internal::onceUnitCond, &Internal::onceUnitMutex);
            }
            pthread_mutex_unlock(&Internal::onceUnitMutex);

            return false;
        #endif
    }
    auto OnceUnit_seal(struct OnceUnit* const self) -> bool {
        assert(self && self->valid);
        if (!self || !self->valid) {
            return false;
        }

        if (!primitive::atomic::Atomic32_tryset(&self->storage, (u32) OnceUnit::State::SEALED, (u32) OnceUnit::State::OCCUPIED, primitive::atomic::MemoryOrder::RELEASE)) {
            return false;
        }

        #ifdef _WIN32
            WakeByAddressAll((PVOID) &self->storage);
        #elif defined(__linux__)
            syscall(SYS_futex, &self->storage, FUTEX_WAKE_PRIVATE, 0x7FFFFFFF, nullptr, nullptr, 0);
        #elif defined(__wasm__)
            #if defined(__wasm_atomics__) || defined(__EMSCRIPTEN_PTHREADS__)
                __builtin_wasm_memory_atomic_notify((int*) &self->storage, 0x7FFFFFFF);
            #endif
        #else
            pthread_mutex_lock(&Internal::onceUnitMutex);
            pthread_cond_broadcast(&Internal::onceUnitCond);
            pthread_mutex_unlock(&Internal::onceUnitMutex);
        #endif

        return true;
    }

    auto OnceUnit_state(const struct OnceUnit* const self) -> enum OnceUnit::State {
        assert(self && self->valid);
        if (!self || !self->valid) {
            abort();
        }

        const u32 value = primitive::atomic::Atomic32_get(&self->storage, primitive::atomic::MemoryOrder::ACQUIRE);

        if (value == (u32) OnceUnit::State::SEALED) {
            return OnceUnit::State::SEALED;
        }

        if (value == (u32) OnceUnit::State::OCCUPIED) {
            return OnceUnit::State::OCCUPIED;
        }

        return OnceUnit::State::VACANT;
    }
}