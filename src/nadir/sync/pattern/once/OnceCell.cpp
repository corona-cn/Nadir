#include "OnceCell.hpp"
#include "../../primitive/Atomic.hpp"

#include <assert.h>
#include <stdlib.h>

namespace Nadir::src::sync::pattern::once {
    auto OnceCell_init(struct OnceCell* const self) -> bool {
        if (!self) {
            return false;
        }

        self->state = (u32) OnceCell::State::VACANT;
        self->sealed = false;
        self->valid = true;
        primitive::Screener_init(&self->screener);

        return true;
    }
    auto OnceCell_destroy(struct OnceCell* const self) -> bool {
        if (!self || !self->valid) {
            return false;
        }

        primitive::Screener_destroy(&self->screener);
        self->valid = false;

        return true;
    }

    auto OnceCell_occupy(struct OnceCell* const self) -> bool {
        assert(self && self->valid);
        if (!self || !self->valid) {
            return false;
        }

        if (primitive::Atomic32_tryset(&self->state, (u32) OnceCell::State::OCCUPIED, (u32) OnceCell::State::VACANT, primitive::Atomic_MemoryOrder::ACQUIRE)) {
            return true;
        }

        primitive::Screener_screen(&self->screener, &self->sealed);

        return false;
    }
    auto OnceCell_seal(struct OnceCell* const self) -> bool {
        assert(self && self->valid);
        if (!self || !self->valid) {
            return false;
        }

        if (!primitive::Atomic32_tryset(&self->state, (u32) OnceCell::State::SEALED, (u32) OnceCell::State::OCCUPIED, primitive::Atomic_MemoryOrder::RELEASE)) {
            return false;
        }

        primitive::AtomicBool_set(&self->sealed, true, primitive::Atomic_MemoryOrder::RELEASE);
        primitive::Screener_rescreen(&self->screener);

        return true;
    }

    auto OnceCell_state(const struct OnceCell* const self) -> enum OnceCell::State {
        assert(self && self->valid);
        if (!self || !self->valid) {
            abort();
        }

        const u32 value = primitive::Atomic32_get(&self->state, primitive::Atomic_MemoryOrder::ACQUIRE);

        if (value == (u32) OnceCell::State::SEALED) {
            return OnceCell::State::SEALED;
        }

        if (value == (u32) OnceCell::State::OCCUPIED) {
            return OnceCell::State::OCCUPIED;
        }

        return OnceCell::State::VACANT;
    }
}