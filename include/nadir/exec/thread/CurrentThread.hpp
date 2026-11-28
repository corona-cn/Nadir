#pragma once
#include "../../../../common/CommonMacro.hpp"
#include "../../../../src/nadir/exec/thread/CurrentThread.hpp"

namespace Nadir::include::exec::thread {
    namespace CurrentThread {
        MACRO_FORCE_INLINE
        auto id() -> u64 {
            return src::exec::thread::CurrentThread_id();
        }

        MACRO_FORCE_INLINE
        auto yield() -> void {
            src::exec::thread::CurrentThread_yield();
        }
        MACRO_FORCE_INLINE
        auto sleepMs(const u64 inMs) -> void {
            src::exec::thread::CurrentThread_sleepMs(inMs);
        }
    }
}
