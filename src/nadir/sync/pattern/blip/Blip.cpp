#include "Blip.hpp"
#include "../../primitive/Atomic.hpp"
#include "../../primitive/Screener.hpp"
#include "../../../chrono/primitive/MonotonicInstant.hpp"
#include "../../../exec/primitive/thread/CurrentThread.hpp"

#include <assert.h>

namespace Nadir::src::sync::pattern::blip {
    auto Blip_init(struct Blip* const inSelf) -> bool {
        if (!inSelf || inSelf->valid) {
            return false;
        }

        inSelf->valid = false;
        inSelf->pending = false;
        inSelf->closed = false;
        inSelf->waiterCount = 0;
        primitive::Screener_init(&inSelf->screener);
        inSelf->valid = true;

        return true;
    }
    auto Blip_destroy(struct Blip* const inSelf) -> bool {
        if (!inSelf || !inSelf->valid) {
            return false;
        }

        inSelf->valid = false;
        inSelf->closed = true;

        primitive::AtomicBool_set(&inSelf->pending, true, primitive::Atomic_MemoryOrder::RELEASE);
        primitive::Screener_rescreen(&inSelf->screener);

        while (primitive::Atomic64_get(&inSelf->waiterCount, primitive::Atomic_MemoryOrder::ACQUIRE) > 0) {
            exec::primitive::thread::CurrentThread_yield();
        }

        primitive::Screener_destroy(&inSelf->screener);

        return true;
    }

    auto Blip_raise(struct Blip* const inSelf) -> bool {
        assert(inSelf && inSelf->valid);
        if (!inSelf || !inSelf->valid) {
            return false;
        }

        if (!primitive::AtomicBool_tryset(&inSelf->pending, true, false, primitive::Atomic_MemoryOrder::RELEASE)) {
            return false;
        }

        primitive::Screener_rescreen(&inSelf->screener);

        return true;
    }
    auto Blip_clear(struct Blip* const inSelf) -> bool {
        assert(inSelf && inSelf->valid);
        if (!inSelf || !inSelf->valid) {
            return false;
        }

        return primitive::AtomicBool_tryset(&inSelf->pending, false, true, primitive::Atomic_MemoryOrder::ACQUIRE_RELEASE);
    }

    auto Blip_peek(const struct Blip* const inSelf) -> bool {
        assert(inSelf && inSelf->valid);
        if (!inSelf || !inSelf->valid) {
            return false;
        }

        return primitive::AtomicBool_get(&inSelf->pending, primitive::Atomic_MemoryOrder::ACQUIRE);
    }
    auto Blip_catch(struct Blip* const inSelf) -> bool {
        assert(inSelf && inSelf->valid);
        if (!inSelf || !inSelf->valid) {
            return false;
        }

        primitive::Atomic64_add(&inSelf->waiterCount, 1, primitive::Atomic_MemoryOrder::ACQUIRE_RELEASE);

        bool caught = false;

        while (true) {
            primitive::Screener_screen(&inSelf->screener, &inSelf->pending);

            if (primitive::AtomicBool_get(&inSelf->closed, primitive::Atomic_MemoryOrder::ACQUIRE)) {
                break;
            }

            if (primitive::AtomicBool_tryset(&inSelf->pending, false, true, primitive::Atomic_MemoryOrder::ACQUIRE_RELEASE)) {
                caught = true;
                break;
            }
        }

        primitive::Atomic64_sub(&inSelf->waiterCount, 1, primitive::Atomic_MemoryOrder::ACQUIRE_RELEASE);

        return caught;
    }
    auto Blip_catchfor(struct Blip* const inSelf, const struct chrono::primitive::Duration inTimeout) -> bool {
        assert(inSelf && inSelf->valid);
        if (!inSelf || !inSelf->valid) {
            return false;
        }

        primitive::Atomic64_add(&inSelf->waiterCount, 1, primitive::Atomic_MemoryOrder::ACQUIRE_RELEASE);

        const struct chrono::primitive::MonotonicInstant deadline = chrono::primitive::MonotonicInstant_add(chrono::primitive::MonotonicInstant_now(), inTimeout);
        bool caught = false;

        while (true) {
            const struct chrono::primitive::MonotonicInstant now = chrono::primitive::MonotonicInstant_now();
            if (!chrono::primitive::MonotonicInstant_less(now, deadline)) {
                break;
            }

            if (!primitive::Screener_screenfor(&inSelf->screener, &inSelf->pending, chrono::primitive::MonotonicInstant_diff(deadline, now))) {
                break;
            }

            if (primitive::AtomicBool_get(&inSelf->closed, primitive::Atomic_MemoryOrder::ACQUIRE)) {
                break;
            }

            if (primitive::AtomicBool_tryset(&inSelf->pending, false, true, primitive::Atomic_MemoryOrder::ACQUIRE_RELEASE)) {
                caught = true;
                break;
            }
        }

        primitive::Atomic64_sub(&inSelf->waiterCount, 1, primitive::Atomic_MemoryOrder::ACQUIRE_RELEASE);

        return caught;
    }
    auto Blip_catchuntil(struct Blip* const inSelf, const struct chrono::primitive::MonotonicInstant inDeadline) -> bool {
        assert(inSelf && inSelf->valid);
        if (!inSelf || !inSelf->valid) {
            return false;
        }

        const struct chrono::primitive::MonotonicInstant now = chrono::primitive::MonotonicInstant_now();
        if (!chrono::primitive::MonotonicInstant_less(now, inDeadline)) {
            if (primitive::AtomicBool_get(&inSelf->closed, primitive::Atomic_MemoryOrder::ACQUIRE)) {
                return false;
            }

            return primitive::AtomicBool_tryset(&inSelf->pending, false, true, primitive::Atomic_MemoryOrder::ACQUIRE_RELEASE);
        }

        return Blip_catchfor(inSelf, chrono::primitive::MonotonicInstant_diff(inDeadline, now));
    }
}