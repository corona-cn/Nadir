#pragma once
#include "../../../../common/CommonPrimitive.hpp"

namespace Nadir::src::sync::primitive {
    struct Muster {
        bool valid;

        alignas(4) u32 totalCount;
        alignas(4) u32 arrivedCount;
        alignas(4) u32 generation;

        alignas(8) u8 storage[128];
    };


    auto Muster_init(struct Muster* inSelf, const u32 inCount) -> void;
    auto Muster_destroy(struct Muster* inSelf) -> void;


    auto Muster_report(struct Muster* inSelf) -> void;
}