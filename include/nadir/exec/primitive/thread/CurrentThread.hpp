#pragma once
#include "../../../../../common/CommonMacro.hpp"
#include "../../../../../src/nadir/exec/primitive/thread/CurrentThread.hpp"

namespace Nadir::include::exec::primitive::thread {
    namespace CurrentThread {
        MACRO_FORCE_INLINE
        auto id() -> u64 {
            return src::exec::primitive::thread::CurrentThread_id();
        }

        MACRO_FORCE_INLINE
        auto yield() -> void {
            src::exec::primitive::thread::CurrentThread_yield();
        }
        MACRO_FORCE_INLINE
        auto sleepms(const u64 inMilliseconds) -> void {
            src::exec::primitive::thread::CurrentThread_sleepms(inMilliseconds);
        }
    }
}