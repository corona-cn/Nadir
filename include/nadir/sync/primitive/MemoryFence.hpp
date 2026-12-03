#pragma once
#include "../../../../common/CommonMacro.hpp"
#include "../../../../src/nadir/sync/primitive/MemoryFence.hpp"

namespace Nadir::include::sync::primitive {
    using namespace src::sync::primitive;

    namespace MemoryFence {
        MACRO_FORCE_INLINE
        auto acquire() -> void {
            MemoryFence_acquire();
        }
        MACRO_FORCE_INLINE
        auto release() -> void {
            MemoryFence_release();
        }
        MACRO_FORCE_INLINE
        auto acqrel() -> void {
            MemoryFence_acqrel();
        }
        MACRO_FORCE_INLINE
        auto seqcst() -> void {
            MemoryFence_seqcst();
        }
    }
}