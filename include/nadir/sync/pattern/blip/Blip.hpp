#pragma once
#include "../../../../../src/nadir/sync/pattern/blip/Blip.hpp"

namespace Nadir::include::sync::pattern::blip {
    using namespace src::sync::pattern::blip;

    class Blip {
        public:
            Blip() {
                Blip_init(&this->storage);
            }
            ~Blip() {
                Blip_destroy(&this->storage);
            }
            Blip(const Blip&) = delete;
            Blip(Blip&&) = delete;
            Blip& operator = (const Blip&) = delete;
            Blip& operator = (Blip&&) = delete;

            auto raise() -> bool {
                return Blip_raise(&this->storage);
            }
            auto clear() -> bool {
                return Blip_clear(&this->storage);
            }

            auto peek() const -> bool {
                return Blip_peek(&this->storage);
            }
            auto catchop() -> bool {
                return Blip_catch(&this->storage);
            }
            auto catchms(const u64 inTimeoutMs) -> bool {
                return Blip_catchms(&this->storage, inTimeoutMs);
            }

        private:
            struct src::sync::pattern::blip::Blip storage;
    };
}
