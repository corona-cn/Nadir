#include "Blip.hpp"
#include "../../primitive/Atomic.hpp"
#include "../../primitive/Screener.hpp"
#include "../../../chrono/primitive/MonotonicInstant.hpp"
#include "../../../exec/primitive/thread/CurrentThread.hpp"
#include "../../../../../common/CommonMacro.hpp"

namespace Nadir::src::sync::pattern::blip {
    auto Blip_init(struct Blip* const inSelf) -> void {
        MACRO_ENFORCE(inSelf);
        MACRO_ENFORCE(!inSelf->valid);

        inSelf->pending = false;
        inSelf->closed = false;
        inSelf->waiterCount = 0;

        primitive::Screener_init(&(inSelf->screener));

        inSelf->valid = true;
    }
    auto Blip_destroy(struct Blip* const inSelf) -> void {
        MACRO_ENFORCE(inSelf);
        MACRO_ENFORCE(inSelf->valid);

        inSelf->valid = false;

        primitive::AtomicBool::set(&(inSelf->closed), true, primitive::Atomic::MemoryOrder::RELEASE);
        primitive::AtomicBool::set(&(inSelf->pending), true, primitive::Atomic::MemoryOrder::RELEASE);
        primitive::Screener_rescreen(&(inSelf->screener));

        while (primitive::Atomic64::get(&(inSelf->waiterCount), primitive::Atomic::MemoryOrder::ACQUIRE) > 0) {
            exec::primitive::thread::CurrentThread::yield();
        }

        primitive::Screener_destroy(&(inSelf->screener));
    }


    auto Blip_raise(struct Blip* const inSelf) -> bool {
        MACRO_ENFORCE(inSelf);
        MACRO_ENFORCE(inSelf->valid);

        if (!primitive::AtomicBool::tryset(&(inSelf->pending), true, false, primitive::Atomic::MemoryOrder::RELEASE)) {
            return false;
        }

        primitive::Screener_rescreen(&(inSelf->screener));

        return true;
    }
    auto Blip_clear(struct Blip* const inSelf) -> bool {
        MACRO_ENFORCE(inSelf);
        MACRO_ENFORCE(inSelf->valid);

        return primitive::AtomicBool::tryset(&(inSelf->pending), false, true, primitive::Atomic::MemoryOrder::ACQUIRE_RELEASE);
    }

    auto Blip_peek(const struct Blip* const inSelf) -> bool {
        MACRO_ENFORCE(inSelf);
        MACRO_ENFORCE(inSelf->valid);

        return primitive::AtomicBool::get(&(inSelf->pending), primitive::Atomic::MemoryOrder::ACQUIRE);
    }
    auto Blip_catch(struct Blip* const inSelf) -> bool {
        MACRO_ENFORCE(inSelf);
        MACRO_ENFORCE(inSelf->valid);

        primitive::Atomic64::add(&(inSelf->waiterCount), 1, primitive::Atomic::MemoryOrder::ACQUIRE_RELEASE);

        bool caught = false;

        while (true) {
            primitive::Screener_screen(&(inSelf->screener), &(inSelf->pending));

            if (primitive::AtomicBool::get(&(inSelf->closed), primitive::Atomic::MemoryOrder::ACQUIRE)) {
                break;
            }

            if (primitive::AtomicBool::tryset(&(inSelf->pending), false, true, primitive::Atomic::MemoryOrder::ACQUIRE_RELEASE)) {
                caught = true;
                break;
            }
        }

        primitive::Atomic64::sub(&(inSelf->waiterCount), 1, primitive::Atomic::MemoryOrder::ACQUIRE_RELEASE);

        return caught;
    }
    auto Blip_catchFor(struct Blip* const inSelf, const struct chrono::primitive::Duration inTimeout) -> bool {
        MACRO_ENFORCE(inSelf);
        MACRO_ENFORCE(inSelf->valid);

        primitive::Atomic64::add(&(inSelf->waiterCount), 1, primitive::Atomic::MemoryOrder::ACQUIRE_RELEASE);

        const struct chrono::primitive::MonotonicInstant deadline = chrono::primitive::MonotonicInstant_add(chrono::primitive::MonotonicInstant_now(), inTimeout);
        bool caught = false;

        while (true) {
            const struct chrono::primitive::MonotonicInstant now = chrono::primitive::MonotonicInstant_now();

            if (!chrono::primitive::MonotonicInstant_less(now, deadline)) {
                if (!primitive::AtomicBool::get(&(inSelf->closed), primitive::Atomic::MemoryOrder::ACQUIRE)) {
                    caught = primitive::AtomicBool::tryset(&(inSelf->pending), false, true, primitive::Atomic::MemoryOrder::ACQUIRE_RELEASE);
                }

                break;
            }

            if (!primitive::Screener_screenFor(&(inSelf->screener), &(inSelf->pending), chrono::primitive::MonotonicInstant_diff(deadline, now))) {
                break;
            }

            if (primitive::AtomicBool::get(&(inSelf->closed), primitive::Atomic::MemoryOrder::ACQUIRE)) {
                break;
            }

            if (primitive::AtomicBool::tryset(&(inSelf->pending), false, true, primitive::Atomic::MemoryOrder::ACQUIRE_RELEASE)) {
                caught = true;
                break;
            }
        }

        primitive::Atomic64::sub(&inSelf->waiterCount, 1, primitive::Atomic::MemoryOrder::ACQUIRE_RELEASE);

        return caught;
    }
    auto Blip_catchUntil(struct Blip* const inSelf, const struct chrono::primitive::MonotonicInstant inDeadline) -> bool {
        MACRO_ENFORCE(inSelf);
        MACRO_ENFORCE(inSelf->valid);

        const struct chrono::primitive::MonotonicInstant now = chrono::primitive::MonotonicInstant_now();
        if (!chrono::primitive::MonotonicInstant_less(now, inDeadline)) {
            if (primitive::AtomicBool::get(&(inSelf->closed), primitive::Atomic::MemoryOrder::ACQUIRE)) {
                return false;
            }

            return primitive::AtomicBool::tryset(&(inSelf->pending), false, true, primitive::Atomic::MemoryOrder::ACQUIRE_RELEASE);
        }

        return Blip_catchFor(inSelf, chrono::primitive::MonotonicInstant_diff(inDeadline, now));
    }
}