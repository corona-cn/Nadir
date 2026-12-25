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

        alignas(8) u64 waiterCount;

        struct primitive::Screener screener;
    };


    auto OnceCell_init(struct OnceCell* inSelf) -> void;
    auto OnceCell_destroy(struct OnceCell* inSelf) -> void;


    auto OnceCell_occupy(struct OnceCell* inSelf) -> bool;
    auto OnceCell_seal(struct OnceCell* inSelf) -> bool;

    auto OnceCell_state(const struct OnceCell* inSelf) -> enum OnceCell::State;
}