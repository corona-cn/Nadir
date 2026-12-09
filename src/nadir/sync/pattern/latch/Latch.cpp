#include "Latch.hpp"
#include "../../primitive/Atomic.hpp"
#include "../../primitive/Screener.hpp"
#include "../../../chrono/primitive/Duration.hpp"
#include "../../../chrono/primitive/MonotonicInstant.hpp"
#include "../../../exec/primitive/thread/CurrentThread.hpp"

#include <assert.h>

namespace Nadir::src::sync::pattern::latch {
    auto Latch_init(struct Latch* const inSelf, const u32 inCount) -> bool {
        if (!inSelf || inSelf->valid) {
            return false;
        }

        inSelf->valid = false;
        inSelf->remainingCount = inCount;
        inSelf->opened = inCount == 0;
        inSelf->waiterCount = 0;
        primitive::Screener_init(&inSelf->screener);
        inSelf->valid = true;

        return true;
    }
    auto Latch_destroy(struct Latch* const inSelf) -> bool {
        if (!inSelf || !inSelf->valid) {
            return false;
        }

        inSelf->valid = false;

        primitive::AtomicBool_set(&inSelf->opened, true, primitive::Atomic_MemoryOrder::RELEASE);
        primitive::Screener_rescreen(&inSelf->screener);

        while (primitive::Atomic64_get(&inSelf->waiterCount, primitive::Atomic_MemoryOrder::ACQUIRE) > 0) {
            exec::primitive::thread::CurrentThread_yield();
        }

        primitive::Screener_destroy(&inSelf->screener);

        return true;
    }

    auto Latch_countdown(struct Latch* const inSelf) -> void {
        assert(inSelf && inSelf->valid);
        if (!inSelf || !inSelf->valid) {
            return;
        }

        while (true) {
            const u32 current = primitive::Atomic32_get(&inSelf->remainingCount, primitive::Atomic_MemoryOrder::RELAXED);
            assert(current > 0);
            if (current == 0) {
                return;
            }

            if (primitive::Atomic32_tryset(&inSelf->remainingCount, current - 1, current, primitive::Atomic_MemoryOrder::ACQUIRE_RELEASE)) {
                if (current == 1) {
                    primitive::AtomicBool_set(&inSelf->opened, true, primitive::Atomic_MemoryOrder::RELEASE);
                    primitive::Screener_rescreen(&inSelf->screener);
                }

                return;
            }
        }
    }
    auto Latch_wait(struct Latch* const inSelf) -> void {
        assert(inSelf && inSelf->valid);
        if (!inSelf || !inSelf->valid) {
            return;
        }

        if (primitive::AtomicBool_get(&inSelf->opened, primitive::Atomic_MemoryOrder::ACQUIRE)) {
            return;
        }

        primitive::Atomic64_add(&inSelf->waiterCount, 1, primitive::Atomic_MemoryOrder::ACQUIRE_RELEASE);

        primitive::Screener_screen(&inSelf->screener, &inSelf->opened);

        primitive::Atomic64_sub(&inSelf->waiterCount, 1, primitive::Atomic_MemoryOrder::ACQUIRE_RELEASE);
    }
    auto Latch_trywait(struct Latch* const inSelf) -> bool {
        assert(inSelf && inSelf->valid);
        if (!inSelf || !inSelf->valid) {
            return false;
        }

        return primitive::AtomicBool_get(&inSelf->opened, primitive::Atomic_MemoryOrder::ACQUIRE);
    }
    auto Latch_waitfor(struct Latch* const inSelf, const struct chrono::primitive::Duration inTimeout) -> bool {
        assert(inSelf && inSelf->valid);
        if (!inSelf || !inSelf->valid) {
            return false;
        }

        if (primitive::AtomicBool_get(&inSelf->opened, primitive::Atomic_MemoryOrder::ACQUIRE)) {
            return true;
        }

        primitive::Atomic64_add(&inSelf->waiterCount, 1, primitive::Atomic_MemoryOrder::ACQUIRE_RELEASE);

        const bool opened = primitive::Screener_screenfor(&inSelf->screener, &inSelf->opened, inTimeout);

        primitive::Atomic64_sub(&inSelf->waiterCount, 1, primitive::Atomic_MemoryOrder::ACQUIRE_RELEASE);

        return opened;
    }
    auto Latch_waituntil(struct Latch* const inSelf, const struct chrono::primitive::MonotonicInstant inDeadline) -> bool {
        assert(inSelf && inSelf->valid);
        if (!inSelf || !inSelf->valid) {
            return false;
        }

        if (primitive::AtomicBool_get(&inSelf->opened, primitive::Atomic_MemoryOrder::ACQUIRE)) {
            return true;
        }

        primitive::Atomic64_add(&inSelf->waiterCount, 1, primitive::Atomic_MemoryOrder::ACQUIRE_RELEASE);

        const bool opened = primitive::Screener_screenuntil(&inSelf->screener, &inSelf->opened, inDeadline);

        primitive::Atomic64_sub(&inSelf->waiterCount, 1, primitive::Atomic_MemoryOrder::ACQUIRE_RELEASE);

        return opened;
    }
}