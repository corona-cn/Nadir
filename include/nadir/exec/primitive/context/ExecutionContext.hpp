#pragma once
#include "../../../../../common/CommonMacro.hpp"
#include "../../../../../src/nadir/exec/primitive/context/ExecutionContext.hpp"

namespace Nadir::include::exec::primitive::context {
    namespace ExecutionContext {
        MACRO_FORCE_INLINE
        auto transfer(
            struct src::exec::primitive::context::ExecutionContext::ExecutionContext* const inFromExecutionContext,
            struct src::exec::primitive::context::ExecutionContext::ExecutionContext* const inToExecutionContext
        ) -> void {
            src::exec::primitive::context::ExecutionContext::Extern_ExecutionContext_transfer(inFromExecutionContext, inToExecutionContext);
        }
    }
}


using ExecutionContext = struct Nadir::src::exec::primitive::context::ExecutionContext::ExecutionContext;