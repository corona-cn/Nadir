#pragma once
#include "../../../../../common/CommonPrimitive.hpp"

namespace Nadir::src::sync::pattern::once {
    struct OnceUnit {
        enum State : u32 {
            VACANT = 0,
            OCCUPIED = 1,
            SEALED = 2,
        };

        bool valid;

        alignas(4) u32 storage;
    };

    auto OnceUnit_init(struct OnceUnit* self) -> bool;
    auto OnceUnit_destroy(struct OnceUnit* self) -> bool;

    auto OnceUnit_occupy(struct OnceUnit* self) -> bool;
    auto OnceUnit_seal(struct OnceUnit* self) -> bool;

    auto OnceUnit_state(const struct OnceUnit* self) -> enum OnceUnit::State;
}
