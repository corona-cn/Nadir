#pragma once
#include "../../../../../common/CommonPrimitive.hpp"
#include "../../primitive/Screener.hpp"

namespace Nadir::src::sync::pattern::once {
    struct OnceCell {
        enum State : u32 {
            VACANT = 0,
            OCCUPIED = 1,
            SEALED = 2,
        };

        bool valid;

        bool sealed;
        alignas(4) u32 state;

        struct primitive::Screener screener;
    };

    auto OnceCell_init(struct OnceCell* self) -> bool;
    auto OnceCell_destroy(struct OnceCell* self) -> bool;

    auto OnceCell_occupy(struct OnceCell* self) -> bool;
    auto OnceCell_seal(struct OnceCell* self) -> bool;

    auto OnceCell_state(const struct OnceCell* self) -> enum OnceCell::State;
}