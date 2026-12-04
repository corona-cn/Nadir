#pragma once
#include "../../../../../common/CommonPrimitive.hpp"
#include "../../primitive/Screener.hpp"

namespace Nadir::src::sync::pattern::blip {
    struct Blip {
        bool valid;

        bool pending;
        bool closed;

        alignas(8) u64 waiterCount;

        struct primitive::Screener screener;
    };

    auto Blip_init(struct Blip* inSelf) -> bool;
    auto Blip_destroy(struct Blip* inSelf) -> bool;

    auto Blip_raise(struct Blip* inSelf) -> bool;
    auto Blip_clear(struct Blip* inSelf) -> bool;

    auto Blip_peek(const struct Blip* inSelf) -> bool;
    auto Blip_catch(struct Blip* inSelf) -> bool;
    auto Blip_catchms(struct Blip* inSelf, const u64 inTimeoutMilliseconds) -> bool;
}