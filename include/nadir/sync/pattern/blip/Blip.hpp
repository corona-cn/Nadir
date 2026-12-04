#pragma once
#include "../../../../../src/nadir/sync/pattern/blip/Blip.hpp"

namespace Nadir::include::sync::pattern::blip {
    class Blip {
        public:
            Blip() {
                src::sync::pattern::blip::Blip_init(&this->storage);
            }
            ~Blip() {
                src::sync::pattern::blip::Blip_destroy(&this->storage);
            }
            Blip(const Blip&) = delete;
            Blip(Blip&&) = delete;
            Blip& operator = (const Blip&) = delete;
            Blip& operator = (Blip&&) = delete;

            auto raise() -> bool {
                return src::sync::pattern::blip::Blip_raise(&this->storage);
            }
            auto clear() -> bool {
                return src::sync::pattern::blip::Blip_clear(&this->storage);
            }

            auto peek() const -> bool {
                return src::sync::pattern::blip::Blip_peek(&this->storage);
            }
            auto catchop() -> bool {
                return src::sync::pattern::blip::Blip_catch(&this->storage);
            }
            auto catchms(const u64 inTimeoutMilliseconds) -> bool {
                return src::sync::pattern::blip::Blip_catchms(&this->storage, inTimeoutMilliseconds);
            }

        private:
            struct src::sync::pattern::blip::Blip storage;
    };
}
