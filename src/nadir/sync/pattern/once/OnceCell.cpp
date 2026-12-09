#include "OnceCell.hpp"
#include "../../primitive/Atomic.hpp"

#include <assert.h>
#include <stdlib.h>

namespace Nadir::src::sync::pattern::once {
    auto OnceCell_init(struct OnceCell* const inSelf) -> bool {
        if (!inSelf || inSelf->valid) {
            return false;
        }

        inSelf->state = (u32) OnceCell::State::VACANT;
        inSelf->sealed = false;
        inSelf->valid = true;
        primitive::Screener_init(&inSelf->screener);

        return true;
    }
    auto OnceCell_destroy(struct OnceCell* const inSelf) -> bool {
        if (!inSelf || !inSelf->valid) {
            return false;
        }

        primitive::Screener_destroy(&inSelf->screener);
        inSelf->valid = false;

        return true;
    }

    auto OnceCell_occupy(struct OnceCell* const inSelf) -> bool {
        assert(inSelf && inSelf->valid);
        if (!inSelf || !inSelf->valid) {
            return false;
        }

        if (primitive::Atomic32_tryset(&inSelf->state, (u32) OnceCell::State::OCCUPIED, (u32) OnceCell::State::VACANT, primitive::Atomic_MemoryOrder::ACQUIRE)) {
            return true;
        }

        primitive::Screener_screen(&inSelf->screener, &inSelf->sealed);

        return false;
    }
    auto OnceCell_seal(struct OnceCell* const inSelf) -> bool {
        assert(inSelf && inSelf->valid);
        if (!inSelf || !inSelf->valid) {
            return false;
        }

        if (!primitive::Atomic32_tryset(&inSelf->state, (u32) OnceCell::State::SEALED, (u32) OnceCell::State::OCCUPIED, primitive::Atomic_MemoryOrder::RELEASE)) {
            return false;
        }

        primitive::AtomicBool_set(&inSelf->sealed, true, primitive::Atomic_MemoryOrder::RELEASE);
        primitive::Screener_rescreen(&inSelf->screener);

        return true;
    }

    auto OnceCell_state(const struct OnceCell* const inSelf) -> enum OnceCell::State {
        assert(inSelf && inSelf->valid);
        if (!inSelf || !inSelf->valid) {
            abort();
        }

        const u32 value = primitive::Atomic32_get(&inSelf->state, primitive::Atomic_MemoryOrder::ACQUIRE);

        if (value == (u32) OnceCell::State::SEALED) {
            return OnceCell::State::SEALED;
        }

        if (value == (u32) OnceCell::State::OCCUPIED) {
            return OnceCell::State::OCCUPIED;
        }

        return OnceCell::State::VACANT;
    }
}