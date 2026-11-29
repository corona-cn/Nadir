#pragma once
#include "../../../../../common/CommonMacro.hpp"
#include "../../../../../src/nadir/exec/primitive/thread/CurrentThread.hpp"

namespace Nadir::include::exec::primitive::thread {
    using namespace src::exec::primitive::thread;

    namespace CurrentThread {
        MACRO_FORCE_INLINE
        auto id() -> u64 {
            return CurrentThread_id();
        }

        MACRO_FORCE_INLINE
        auto yield() -> void {
            CurrentThread_yield();
        }
        MACRO_FORCE_INLINE
        auto sleepms(const u64 inMs) -> void {
            CurrentThread_sleepms(inMs);
        }
    }
}
