#pragma once
#include "../../../../common/CommonMacro.hpp"
#include "../../../../src/nadir/sync/primitive/MemoryFence.hpp"

namespace Nadir::include::sync::primitive {
    namespace MemoryFence {
        MACRO_FORCE_INLINE
        auto acquire() -> void {
            src::sync::primitive::MemoryFence::acquire();
        }
        MACRO_FORCE_INLINE
        auto release() -> void {
            src::sync::primitive::MemoryFence::release();
        }
        MACRO_FORCE_INLINE
        auto acqrel() -> void {
            src::sync::primitive::MemoryFence::acqrel();
        }
        MACRO_FORCE_INLINE
        auto seqcst() -> void {
            src::sync::primitive::MemoryFence::seqcst();
        }
    }
}