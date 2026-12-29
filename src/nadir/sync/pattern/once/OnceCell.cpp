#include "OnceCell.hpp"
#include "../../primitive/Atomic.hpp"
#include "../../../exec/primitive/thread/CurrentThread.hpp"
#include "../../../../../common/CommonMacro.hpp"

namespace Nadir::src::sync::pattern::once {
    auto OnceCell_init(struct OnceCell* const inSelf) -> void {
        MACRO_ENFORCE(inSelf);
        MACRO_ENFORCE(!inSelf->valid);

        inSelf->state = (u32) OnceCell::State::VACANT;
        inSelf->sealed = false;
        inSelf->waiterCount = 0;

        primitive::Screener_init(&(inSelf->screener));

        inSelf->valid = true;
    }
    auto OnceCell_destroy(struct OnceCell* const inSelf) -> void {
        MACRO_ENFORCE(inSelf);
        MACRO_ENFORCE(inSelf->valid);

        inSelf->valid = false;

        primitive::AtomicBool::set(&(inSelf->sealed), true, primitive::Atomic::MemoryOrder::RELEASE);
        primitive::Screener_rescreen(&(inSelf->screener));

        while (primitive::Atomic64::get(&(inSelf->waiterCount), primitive::Atomic::MemoryOrder::ACQUIRE) > 0) {
            exec::primitive::thread::CurrentThread::yield();
        }

        primitive::Screener_destroy(&(inSelf->screener));
    }


    auto OnceCell_occupy(struct OnceCell* const inSelf) -> bool {
        MACRO_ENFORCE(inSelf);
        MACRO_ENFORCE(inSelf->valid);

        if (primitive::Atomic32::tryset(&(inSelf->state), (u32) OnceCell::State::OCCUPIED, (u32) OnceCell::State::VACANT, primitive::Atomic::MemoryOrder::ACQUIRE)) {
            return true;
        }

        primitive::Atomic64::add(&(inSelf->waiterCount), 1, primitive::Atomic::MemoryOrder::ACQUIRE_RELEASE);

        primitive::Screener_screen(&(inSelf->screener), &(inSelf->sealed));

        primitive::Atomic64::sub(&(inSelf->waiterCount), 1, primitive::Atomic::MemoryOrder::ACQUIRE_RELEASE);

        return false;
    }
    auto OnceCell_seal(struct OnceCell* const inSelf) -> bool {
        MACRO_ENFORCE(inSelf);
        MACRO_ENFORCE(inSelf->valid);

        if (!primitive::Atomic32::tryset(&(inSelf->state), (u32) OnceCell::State::SEALED, (u32) OnceCell::State::OCCUPIED, primitive::Atomic::MemoryOrder::RELEASE)) {
            return false;
        }

        primitive::AtomicBool::set(&(inSelf->sealed), true, primitive::Atomic::MemoryOrder::RELEASE);
        primitive::Screener_rescreen(&(inSelf->screener));

        return true;
    }

    auto OnceCell_state(const struct OnceCell* const inSelf) -> enum OnceCell::State {
        MACRO_ENFORCE(inSelf);
        MACRO_ENFORCE(inSelf->valid);

        const u32 value = primitive::Atomic32::get(&(inSelf->state), primitive::Atomic::MemoryOrder::ACQUIRE);

        if (value == ((u32) OnceCell::State::SEALED)) {
            return OnceCell::State::SEALED;
        }

        if (value == ((u32) OnceCell::State::OCCUPIED)) {
            return OnceCell::State::OCCUPIED;
        }

        MACRO_ENFORCE(value == ((u32) OnceCell::State::VACANT));

        return OnceCell::State::VACANT;
    }
}