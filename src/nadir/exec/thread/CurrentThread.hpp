#pragma once
#include "../../../../common/CommonPrimitive.hpp"

namespace Nadir::src::exec::thread {
    auto CurrentThread_id() -> u64;

    auto CurrentThread_yield() -> void;
    auto CurrentThread_sleepMs(const u64 inMs) -> void;
}