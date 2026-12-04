#pragma once
#include "../../../../../common/CommonPrimitive.hpp"

namespace Nadir::src::exec::primitive::thread {
    auto CurrentThread_id() -> u64;

    auto CurrentThread_yield() -> void;
    auto CurrentThread_sleepms(const u64 inMilliseconds) -> void;
}