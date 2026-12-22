#pragma once
#include "../../../../../common/CommonPrimitive.hpp"
#include "../../primitive/Screener.hpp"
#include "../../../chrono/primitive/Duration.hpp"
#include "../../../chrono/primitive/MonotonicInstant.hpp"

namespace Nadir::src::sync::pattern::blip {
    struct Blip {
        bool valid;

        bool pending;
        bool closed;

        alignas(8) u64 waiterCount;

        struct primitive::Screener screener;
    };


    auto Blip_init(struct Blip* inSelf) -> void;
    auto Blip_destroy(struct Blip* inSelf) -> void;


    auto Blip_raise(struct Blip* inSelf) -> bool;
    auto Blip_clear(struct Blip* inSelf) -> bool;

    auto Blip_peek(const struct Blip* inSelf) -> bool;
    auto Blip_catch(struct Blip* inSelf) -> bool;
    auto Blip_catchFor(struct Blip* inSelf, const struct chrono::primitive::Duration inTimeout) -> bool;
    auto Blip_catchUntil(struct Blip* inSelf, const struct chrono::primitive::MonotonicInstant inDeadline) -> bool;
}