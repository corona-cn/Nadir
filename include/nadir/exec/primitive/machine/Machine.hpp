#pragma once
#include "../../../../../common/CommonMacro.hpp"
#include "../../../../../common/CommonPrimitive.hpp"
#include "../../../../../src/nadir/exec/primitive/machine/Machine.hpp"

namespace Nadir::include::exec::primitive::machine {
    namespace Machine {
        MACRO_FORCE_INLINE
        auto logicalProcessorCount() -> u32 {
            return src::exec::primitive::machine::Machine::logicalProcessorCount();
        }
    }
}