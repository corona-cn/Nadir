#pragma once
#include "../../../../common/CommonPrimitive.hpp"

namespace Nadir::src::sync::primitive {
    auto MemoryFence_acquire() -> void;
    auto MemoryFence_release() -> void;
    auto MemoryFence_acqrel() -> void;
    auto MemoryFence_seqcst() -> void;
}