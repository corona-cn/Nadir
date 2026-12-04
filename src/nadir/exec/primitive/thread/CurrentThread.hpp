#pragma once
#include "../../../../../common/CommonPrimitive.hpp"
#include "../../../chrono/primitive/Duration.hpp"

namespace Nadir::src::exec::primitive::thread {
    auto CurrentThread_id() -> u64;

    auto CurrentThread_yield() -> void;
    auto CurrentThread_sleep(const struct chrono::primitive::Duration inDuration) -> void;
}