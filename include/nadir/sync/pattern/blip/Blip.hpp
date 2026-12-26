#pragma once
#include "../../../../../src/nadir/sync/pattern/blip/Blip.hpp"
#include "../../../chrono/primitive/Duration.hpp"
#include "../../../chrono/primitive/MonotonicInstant.hpp"

#include <string.h>

namespace Nadir::include::sync::pattern::blip {
    class Blip {
        public:
            Blip() {
                memset(&(this->storage), 0, sizeof(this->storage));

                src::sync::pattern::blip::Blip_init(&(this->storage));
            }
            ~Blip() {
                src::sync::pattern::blip::Blip_destroy(&(this->storage));
            }
            Blip(const class Blip&) = delete;
            Blip(class Blip&&) = delete;
            class Blip& operator = (const class Blip&) = delete;
            class Blip& operator = (class Blip&&) = delete;


            auto raise() -> bool {
                return src::sync::pattern::blip::Blip_raise(&(this->storage));
            }
            auto clear() -> bool {
                return src::sync::pattern::blip::Blip_clear(&(this->storage));
            }

            auto peek() const -> bool {
                return src::sync::pattern::blip::Blip_peek(&(this->storage));
            }
            auto catchop() -> bool {
                return src::sync::pattern::blip::Blip_catch(&(this->storage));
            }
            auto catchFor(const chrono::primitive::Duration& inTimeout) -> bool {
                return src::sync::pattern::blip::Blip_catchFor(&(this->storage), src::chrono::primitive::Duration_fromns(inTimeout.tons()));
            }
            auto catchUntil(const chrono::primitive::MonotonicInstant& inDeadline) -> bool {
                return src::sync::pattern::blip::Blip_catchUntil(&(this->storage), src::chrono::primitive::MonotonicInstant_fromns(inDeadline.tons()));
            }
        private:
            struct src::sync::pattern::blip::Blip storage;
    };
}


using Blip = class Nadir::include::sync::pattern::blip::Blip;