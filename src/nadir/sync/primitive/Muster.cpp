#include "Muster.hpp"
#include "Atomic.hpp"

#include <assert.h>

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
#endif

namespace Nadir::src::sync::primitive {
    namespace {
        namespace Internal {
            namespace {
                #if defined(__wasm__) || defined(__APPLE__) || (defined(__ANDROID__) && (__ANDROID_API__ < 24))
                    constexpr u32 MUSTER_SPIN_LIMIT = 64;
                #endif
            }

            #if defined(__APPLE__) || (defined(__ANDROID__) && (__ANDROID_API__ < 24))
                auto applyPause() -> void {
                    #if defined(__clang__)
                        #if defined(__x86_64__) || defined(__i386__)
                            __builtin_ia32_pause();
                        #elif defined(__aarch64__) || defined(__arm__)
                            __builtin_arm_yield();
                        #endif
                    #elif defined(__GNUC__)
                        #if defined(__x86_64__) || defined(__i386__)
                            __builtin_ia32_pause();
                        #elif defined(__aarch64__) || defined(__arm__)
                            __asm__ __volatile__("yield");
                        #endif
                    #endif
                }
            #endif
        }
    }

    auto Muster_init(struct Muster* const inSelf, const u32 inCount) -> bool {
        if (!inSelf || inSelf->valid || inCount == 0) {
            return false;
        }

        inSelf->totalCount = inCount;
        inSelf->arrivedCount = 0;
        inSelf->generation = 0;

        #ifdef _WIN32
            if (!InitializeSynchronizationBarrier((SYNCHRONIZATION_BARRIER*) inSelf->storage, (LONG) inCount, -1)) {
                return false;
            }

            inSelf->valid = true;

            return true;
        #elif defined(__wasm__)
            inSelf->valid = true;

            return true;
        #elif defined(__APPLE__) || (defined(__ANDROID__) && (__ANDROID_API__ < 24))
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
        #else
            if (pthread_barrier_init((pthread_barrier_t*) inSelf->storage, nullptr, (unsigned int) inCount) != 0) {
                return false;
            }

            inSelf->valid = true;

            return true;
        #endif
    }
    auto Muster_destroy(struct Muster* const inSelf) -> bool {
        if (!inSelf || !inSelf->valid) {
            return false;
        }

        #ifdef _WIN32
            if (!DeleteSynchronizationBarrier((SYNCHRONIZATION_BARRIER*) inSelf->storage)) {
                return false;
            }

            inSelf->valid = false;

            return true;
        #elif defined(__wasm__)
            assert(Atomic32_get(&inSelf->arrivedCount, Atomic_MemoryOrder::ACQUIRE) == 0);
            inSelf->valid = false;

            return true;
        #elif defined(__APPLE__) || (defined(__ANDROID__) && (__ANDROID_API__ < 24))
            assert(Atomic32_get(&inSelf->arrivedCount, Atomic_MemoryOrder::ACQUIRE) == 0);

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
        #else
            if (pthread_barrier_destroy((pthread_barrier_t*) inSelf->storage) != 0) {
                return false;
            }

            inSelf->valid = false;

            return true;
        #endif
    }

    auto Muster_report(struct Muster* const inSelf) -> void {
        assert(inSelf && inSelf->valid);
        if (!inSelf || !inSelf->valid) {
            return;
        }

        #ifdef _WIN32
            (void) EnterSynchronizationBarrier((SYNCHRONIZATION_BARRIER*) inSelf->storage, 0);
        #elif defined(__wasm__)
            const u32 observedGeneration = Atomic32_get(&inSelf->generation, Atomic_MemoryOrder::RELAXED);
            const u32 previousCount = Atomic32_addret(&inSelf->arrivedCount, 1, Atomic_MemoryOrder::ACQUIRE_RELEASE);

            if (previousCount + 1 == inSelf->totalCount) {
                Atomic32_set(&inSelf->arrivedCount, 0, Atomic_MemoryOrder::RELAXED);
                Atomic32_add(&inSelf->generation, 1, Atomic_MemoryOrder::RELEASE);

                #if defined(__wasm_atomics__) || defined(__EMSCRIPTEN_PTHREADS__)
                    __builtin_wasm_memory_atomic_notify((int*) &inSelf->generation, 0x7FFFFFFF);
                #endif

                return;
            }

            u32 spinCount = 0;
            while (Atomic32_get(&inSelf->generation, Atomic_MemoryOrder::ACQUIRE) == observedGeneration) {
                if (spinCount < Internal::MUSTER_SPIN_LIMIT) {
                    spinCount++;
                } else {
                    #if defined(__wasm_atomics__) || defined(__EMSCRIPTEN_PTHREADS__)
                        __builtin_wasm_memory_atomic_wait32((int*) &inSelf->generation, (int) observedGeneration, -1);
                    #endif
                }
            }
        #elif defined(__APPLE__) || (defined(__ANDROID__) && (__ANDROID_API__ < 24))
            const u32 observedGeneration = Atomic32_get(&inSelf->generation, Atomic_MemoryOrder::RELAXED);
            const u32 previousCount = Atomic32_addret(&inSelf->arrivedCount, 1, Atomic_MemoryOrder::ACQUIRE_RELEASE);

            pthread_mutex_t* const mutex = (pthread_mutex_t*) inSelf->storage;
            pthread_cond_t* const cond = (pthread_cond_t*) (inSelf->storage + sizeof(pthread_mutex_t));

            if (previousCount + 1 == inSelf->totalCount) {
                Atomic32_set(&inSelf->arrivedCount, 0, Atomic_MemoryOrder::RELAXED);
                Atomic32_add(&inSelf->generation, 1, Atomic_MemoryOrder::RELEASE);

                pthread_mutex_lock(mutex);
                pthread_cond_broadcast(cond);
                pthread_mutex_unlock(mutex);

                return;
            }

            u32 spinCount = 0;
            while (Atomic32_get(&inSelf->generation, Atomic_MemoryOrder::ACQUIRE) == observedGeneration) {
                if (spinCount < Internal::MUSTER_SPIN_LIMIT) {
                    Internal::applyPause();
                    spinCount++;
                } else {
                    pthread_mutex_lock(mutex);
                    if (Atomic32_get(&inSelf->generation, Atomic_MemoryOrder::ACQUIRE) == observedGeneration) {
                        pthread_cond_wait(cond, mutex);
                    }
                    pthread_mutex_unlock(mutex);
                }
            }
        #else
            (void) pthread_barrier_wait((pthread_barrier_t*) inSelf->storage);
        #endif
    }
}