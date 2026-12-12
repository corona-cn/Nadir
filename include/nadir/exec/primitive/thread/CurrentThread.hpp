#pragma once
#include "../../../../../common/CommonMacro.hpp"
#include "../../../../../common/CommonPrimitive.hpp"
#include "../../../../../src/nadir/exec/primitive/thread/CurrentThread.hpp"
#include "../../../chrono/primitive/Duration.hpp"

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
        auto sleep(const chrono::primitive::Duration& inDuration) -> void {
            src::exec::primitive::thread::CurrentThread_sleep(src::chrono::primitive::Duration_fromns(inDuration.tons()));
        }
    }
}