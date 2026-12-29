#pragma once
#include "../../../../common/CommonPrimitive.hpp"

namespace Nadir::src::sync::primitive {
    namespace MemoryFence {
        auto acquire() -> void;
        auto release() -> void;
        auto acqrel() -> void;
        auto seqcst() -> void;
    }
}