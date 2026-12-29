#include "Latch.hpp"
#include "../../primitive/Atomic.hpp"
#include "../../primitive/Screener.hpp"
#include "../../../chrono/primitive/Duration.hpp"
#include "../../../chrono/primitive/MonotonicInstant.hpp"
#include "../../../../../common/CommonMacro.hpp"

namespace Nadir::src::sync::pattern::latch {
    auto Latch_init(struct Latch* const inSelf, const u32 inCount) -> void {
        MACRO_ENFORCE(inSelf);
        MACRO_ENFORCE(!inSelf->valid);

        inSelf->remainingCount = inCount;
        inSelf->opened = inCount == 0;
        inSelf->waiterCount = 0;

        primitive::Screener_init(&(inSelf->screener));

        inSelf->valid = true;
    }
    auto Latch_destroy(struct Latch* const inSelf) -> void {
        MACRO_ENFORCE(inSelf);
        MACRO_ENFORCE(inSelf->valid);
        MACRO_ENFORCE(primitive::Atomic64::get(&(inSelf->waiterCount), primitive::Atomic::MemoryOrder::ACQUIRE) == 0);

        inSelf->valid = false;

        primitive::Screener_destroy(&(inSelf->screener));
    }


    auto Latch_countdown(struct Latch* const inSelf) -> void {
        MACRO_ENFORCE(inSelf);
        MACRO_ENFORCE(inSelf->valid);

        while (true) {
            const u32 current = primitive::Atomic32::get(&(inSelf->remainingCount), primitive::Atomic::MemoryOrder::RELAXED);
            MACRO_ENFORCE(current > 0);

            if (primitive::Atomic32::tryset(&(inSelf->remainingCount), current - 1, current, primitive::Atomic::MemoryOrder::ACQUIRE_RELEASE)) {
                if (current == 1) {
                    primitive::AtomicBool::set(&(inSelf->opened), true, primitive::Atomic::MemoryOrder::RELEASE);
                    primitive::Screener_rescreen(&(inSelf->screener));
                }

                return;
            }
        }
    }
    auto Latch_wait(struct Latch* const inSelf) -> void {
        MACRO_ENFORCE(inSelf);
        MACRO_ENFORCE(inSelf->valid);

        if (primitive::AtomicBool::get(&(inSelf->opened), primitive::Atomic::MemoryOrder::ACQUIRE)) {
            return;
        }

        primitive::Atomic64::add(&(inSelf->waiterCount), 1, primitive::Atomic::MemoryOrder::ACQUIRE_RELEASE);

        primitive::Screener_screen(&(inSelf->screener), &(inSelf->opened));

        primitive::Atomic64::sub(&(inSelf->waiterCount), 1, primitive::Atomic::MemoryOrder::ACQUIRE_RELEASE);
    }
    auto Latch_tryWait(const struct Latch* const inSelf) -> bool {
        MACRO_ENFORCE(inSelf);
        MACRO_ENFORCE(inSelf->valid);

        return primitive::AtomicBool::get(&(inSelf->opened), primitive::Atomic::MemoryOrder::ACQUIRE);
    }
    auto Latch_waitFor(struct Latch* const inSelf, const struct chrono::primitive::Duration inTimeout) -> bool {
        MACRO_ENFORCE(inSelf);
        MACRO_ENFORCE(inSelf->valid);

        if (primitive::AtomicBool::get(&(inSelf->opened), primitive::Atomic::MemoryOrder::ACQUIRE)) {
            return true;
        }

        primitive::Atomic64::add(&(inSelf->waiterCount), 1, primitive::Atomic::MemoryOrder::ACQUIRE_RELEASE);

        const bool opened = primitive::Screener_screenFor(&(inSelf->screener), &(inSelf->opened), inTimeout);

        primitive::Atomic64::sub(&(inSelf->waiterCount), 1, primitive::Atomic::MemoryOrder::ACQUIRE_RELEASE);

        return opened;
    }
    auto Latch_waitUntil(struct Latch* const inSelf, const struct chrono::primitive::MonotonicInstant inDeadline) -> bool {
        MACRO_ENFORCE(inSelf);
        MACRO_ENFORCE(inSelf->valid);

        if (primitive::AtomicBool::get(&(inSelf->opened), primitive::Atomic::MemoryOrder::ACQUIRE)) {
            return true;
        }

        primitive::Atomic64::add(&(inSelf->waiterCount), 1, primitive::Atomic::MemoryOrder::ACQUIRE_RELEASE);

        const bool opened = primitive::Screener_screenUntil(&(inSelf->screener), &(inSelf->opened), inDeadline);

        primitive::Atomic64::sub(&(inSelf->waiterCount), 1, primitive::Atomic::MemoryOrder::ACQUIRE_RELEASE);

        return opened;
    }
}