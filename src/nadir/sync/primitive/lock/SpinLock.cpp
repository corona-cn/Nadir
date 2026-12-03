#include "SpinLock.hpp"
#include "../Atomic.hpp"

#include <assert.h>

#ifdef _WIN32
    #include <windows.h>
    #include <intrin.h>
#else
    #include <sched.h>
#endif

namespace Nadir::src::sync::primitive::lock {
    namespace {
        namespace Internal {
            namespace {
                constexpr u32 SPIN_PAUSE_LIMIT = 64;
            }

            auto applyPause() -> void {
                #ifdef _WIN32
                    #if defined(_M_X64) || defined(_M_IX86)
                        _mm_pause();
                    #elif defined(_M_ARM64) || defined(_M_ARM)
                        __yield();
                    #endif
                #elif defined(__clang__)
                    #if defined(__x86_64__) || defined(__i386__)
                        __builtin_ia32_pause();
                    #elif defined(__aarch64__) || defined(__arm__)
                        __builtin_arm_yield();
                    #elif defined(__riscv)
                        __asm__ __volatile__("fence w, 0");
                    #endif
                #elif defined(__GNUC__)
                    #if defined(__x86_64__) || defined(__i386__)
                        __builtin_ia32_pause();
                    #elif defined(__aarch64__) || defined(__arm__)
                        __asm__ __volatile__("yield");
                    #elif defined(__riscv)
                        __asm__ __volatile__("fence w, 0");
                    #endif
                #endif
            }
            auto applyYield() -> void {
                #ifdef _WIN32
                    SwitchToThread();
                #else
                    sched_yield();
                #endif
            }
        }
    }

    auto SpinLock_init(struct SpinLock* const inSelf) -> bool {
        if (!inSelf) {
            return false;
        }

        inSelf->state = 0;
        inSelf->valid = true;

        return true;
    }
    auto SpinLock_destroy(struct SpinLock* const inSelf) -> bool {
        if (!inSelf || !inSelf->valid) {
            return false;
        }

        assert(primitive::Atomic32_get(&inSelf->state, primitive::Atomic_MemoryOrder::RELAXED) == 0);
        inSelf->valid = false;

        return true;
    }

    auto SpinLock_lock(struct SpinLock* const inSelf) -> bool {
        assert(inSelf && inSelf->valid);
        if (!inSelf || !inSelf->valid) {
            return false;
        }

        if (primitive::Atomic32_tryset(&inSelf->state, 1, 0, primitive::Atomic_MemoryOrder::ACQUIRE)) {
            return true;
        }

        u32 spinCount = 0;
        while (true) {
            if (primitive::Atomic32_get(&inSelf->state, primitive::Atomic_MemoryOrder::RELAXED) == 0) {
                if (primitive::Atomic32_tryset(&inSelf->state, 1, 0, primitive::Atomic_MemoryOrder::ACQUIRE)) {
                    return true;
                }
            }

            if (spinCount < Internal::SPIN_PAUSE_LIMIT) {
                Internal::applyPause();
                spinCount++;
            } else {
                Internal::applyYield();
                spinCount = 0;
            }
        }
    }
    auto SpinLock_unlock(struct SpinLock* const inSelf) -> bool {
        assert(inSelf && inSelf->valid);
        if (!inSelf || !inSelf->valid) {
            return false;
        }

        assert(primitive::Atomic32_get(&inSelf->state, primitive::Atomic_MemoryOrder::RELAXED) == 1);
        primitive::Atomic32_set(&inSelf->state, 0, primitive::Atomic_MemoryOrder::RELEASE);

        return true;
    }
    auto SpinLock_trylock(struct SpinLock* const inSelf) -> bool {
        assert(inSelf && inSelf->valid);
        if (!inSelf || !inSelf->valid) {
            return false;
        }

        return primitive::Atomic32_tryset(&inSelf->state, 1, 0, primitive::Atomic_MemoryOrder::ACQUIRE);
    }
}