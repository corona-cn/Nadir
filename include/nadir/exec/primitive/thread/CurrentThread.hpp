#pragma once
#include "../../../../../common/CommonMacro.hpp"
#include "../../../../../common/CommonPrimitive.hpp"
#include "../../../../../src/nadir/exec/primitive/thread/CurrentThread.hpp"
#include "../../../chrono/primitive/Duration.hpp"
#include "../../../chrono/primitive/MonotonicInstant.hpp"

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
        auto sleepfor(const chrono::primitive::Duration& inDuration) -> void {
            src::exec::primitive::thread::CurrentThread_sleepfor(src::chrono::primitive::Duration_fromns(inDuration.tons()));
        }
        MACRO_FORCE_INLINE
        auto sleepuntil(const chrono::primitive::MonotonicInstant& inDeadline) -> void {
            src::exec::primitive::thread::CurrentThread_sleepuntil(src::chrono::primitive::MonotonicInstant_fromns(inDeadline.tons()));
        }
    }
}