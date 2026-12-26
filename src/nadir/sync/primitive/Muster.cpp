#include "Muster.hpp"
#include "Atomic.hpp"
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

            namespace {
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
    }


    auto Muster_init(struct Muster* const inSelf, const u32 inCount) -> void {
        MACRO_ENFORCE(inSelf);
        MACRO_ENFORCE(!inSelf->valid);
        MACRO_ENFORCE(inCount > 0);

        inSelf->totalCount = inCount;
        inSelf->arrivedCount = 0;
        inSelf->generation = 0;

        #ifdef _WIN32
            MACRO_ENFORCE(sizeof(SYNCHRONIZATION_BARRIER) <= sizeof(inSelf->storage));

            const BOOL initialized = InitializeSynchronizationBarrier((SYNCHRONIZATION_BARRIER*) inSelf->storage, (LONG) inCount, -1);
            MACRO_ENFORCE(initialized != 0);

            inSelf->valid = true;
        #elif defined(__wasm__)
            inSelf->valid = true;
        #elif defined(__APPLE__) || (defined(__ANDROID__) && (__ANDROID_API__ < 24))
            MACRO_ENFORCE(sizeof(pthread_mutex_t) + sizeof(pthread_cond_t) <= sizeof(inSelf->storage));

            pthread_mutex_t* const mutex = (pthread_mutex_t*) inSelf->storage;
            pthread_cond_t* const cond = (pthread_cond_t*) (inSelf->storage + sizeof(pthread_mutex_t));

            const int mutexInitialized = pthread_mutex_init(mutex, nullptr);
            MACRO_ENFORCE(mutexInitialized == 0);

            const int condInitialized = pthread_cond_init(cond, nullptr);
            MACRO_ENFORCE(condInitialized == 0);

            inSelf->valid = true;
        #else
            MACRO_ENFORCE(sizeof(pthread_barrier_t) <= sizeof(inSelf->storage));

            const int initialized = pthread_barrier_init((pthread_barrier_t*) inSelf->storage, nullptr, (unsigned int) inCount);
            MACRO_ENFORCE(initialized == 0);

            inSelf->valid = true;
        #endif
    }
    auto Muster_destroy(struct Muster* const inSelf) -> void {
        MACRO_ENFORCE(inSelf);
        MACRO_ENFORCE(inSelf->valid);

        #ifdef _WIN32
            const BOOL deleted = DeleteSynchronizationBarrier((SYNCHRONIZATION_BARRIER*) inSelf->storage);
            MACRO_ENFORCE(deleted != 0);

            inSelf->valid = false;
        #elif defined(__wasm__)
            MACRO_ENFORCE(Atomic32_get(&inSelf->arrivedCount, Atomic_MemoryOrder::ACQUIRE) == 0);

            inSelf->valid = false;
        #elif defined(__APPLE__) || (defined(__ANDROID__) && (__ANDROID_API__ < 24))
            MACRO_ENFORCE(Atomic32_get(&inSelf->arrivedCount, Atomic_MemoryOrder::ACQUIRE) == 0);

            pthread_mutex_t* const mutex = (pthread_mutex_t*) inSelf->storage;
            pthread_cond_t* const cond = (pthread_cond_t*) (inSelf->storage + sizeof(pthread_mutex_t));

            const int condDestroyed = pthread_cond_destroy(cond);
            MACRO_ENFORCE(condDestroyed == 0);

            const int mutexDestroyed = pthread_mutex_destroy(mutex);
            MACRO_ENFORCE(mutexDestroyed == 0);

            inSelf->valid = false;
        #else
            const int destroyed = pthread_barrier_destroy((pthread_barrier_t*) inSelf->storage);
            MACRO_ENFORCE(destroyed == 0);

            inSelf->valid = false;
        #endif
    }


    auto Muster_report(struct Muster* const inSelf) -> void {
        MACRO_ENFORCE(inSelf);
        MACRO_ENFORCE(inSelf->valid);

        #ifdef _WIN32
            (void) EnterSynchronizationBarrier((SYNCHRONIZATION_BARRIER*) inSelf->storage, 0);
        #elif defined(__wasm__)
            const u32 observedGeneration = Atomic32_get(&(inSelf->generation), Atomic_MemoryOrder::RELAXED);
            const u32 previousCount = Atomic32_addret(&(inSelf->arrivedCount), 1, Atomic_MemoryOrder::ACQUIRE_RELEASE);
            MACRO_ENFORCE(previousCount < inSelf->totalCount);

            if (previousCount + 1 == inSelf->totalCount) {
                Atomic32_set(&(inSelf->arrivedCount), 0, Atomic_MemoryOrder::RELAXED);
                Atomic32_add(&(inSelf->generation), 1, Atomic_MemoryOrder::RELEASE);

                #if defined(__wasm_atomics__) || defined(__EMSCRIPTEN_PTHREADS__)
                    __builtin_wasm_memory_atomic_notify((int*) &(inSelf->generation), 0x7FFFFFFF);
                #endif

                return;
            }

            u32 spinCount = 0;
            while (Atomic32_get(&(inSelf->generation), Atomic_MemoryOrder::ACQUIRE) == observedGeneration) {
                if (spinCount < Internal::MUSTER_SPIN_LIMIT) {
                    ++spinCount;
                } else {
                    #if defined(__wasm_atomics__) || defined(__EMSCRIPTEN_PTHREADS__)
                        __builtin_wasm_memory_atomic_wait32((int*) &(inSelf->generation), (int) observedGeneration, -1);
                    #endif
                }
            }
        #elif defined(__APPLE__) || (defined(__ANDROID__) && (__ANDROID_API__ < 24))
            const u32 observedGeneration = Atomic32_get(&(inSelf->generation), Atomic_MemoryOrder::RELAXED);
            const u32 previousCount = Atomic32_addret(&(inSelf->arrivedCount), 1, Atomic_MemoryOrder::ACQUIRE_RELEASE);
            MACRO_ENFORCE(previousCount < inSelf->totalCount);

            pthread_mutex_t* const mutex = (pthread_mutex_t*) inSelf->storage;
            pthread_cond_t* const cond = (pthread_cond_t*) (inSelf->storage + sizeof(pthread_mutex_t));

            if (previousCount + 1 == inSelf->totalCount) {
                Atomic32_set(&(inSelf->arrivedCount), 0, Atomic_MemoryOrder::RELAXED);
                Atomic32_add(&(inSelf->generation), 1, Atomic_MemoryOrder::RELEASE);

                const int locked = pthread_mutex_lock(mutex);
                MACRO_ENFORCE(locked == 0);

                pthread_cond_broadcast(cond);

                const int unlocked = pthread_mutex_unlock(mutex);
                MACRO_ENFORCE(unlocked == 0);

                return;
            }

            u32 spinCount = 0;
            while (Atomic32_get(&(inSelf->generation), Atomic_MemoryOrder::ACQUIRE) == observedGeneration) {
                if (spinCount < Internal::MUSTER_SPIN_LIMIT) {
                    Internal::applyPause();
                    ++spinCount;
                } else {
                    const int locked = pthread_mutex_lock(mutex);
                    MACRO_ENFORCE(locked == 0);

                    if (Atomic32_get(&(inSelf->generation), Atomic_MemoryOrder::ACQUIRE) == observedGeneration) {
                        const int waited = pthread_cond_wait(cond, mutex);
                        MACRO_ENFORCE(waited == 0);
                    }

                    const int unlocked = pthread_mutex_unlock(mutex);
                    MACRO_ENFORCE(unlocked == 0);
                }
            }
        #else
            const int result = pthread_barrier_wait((pthread_barrier_t*) inSelf->storage);
            MACRO_ENFORCE(result == 0 || result == PTHREAD_BARRIER_SERIAL_THREAD);
        #endif
    }
}