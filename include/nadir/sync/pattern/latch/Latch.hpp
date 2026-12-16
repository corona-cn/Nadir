#pragma once
#include "../../../../../common/CommonPrimitive.hpp"
#include "../../../../../src/nadir/sync/pattern/latch/Latch.hpp"
#include "../../../chrono/primitive/Duration.hpp"
#include "../../../chrono/primitive/MonotonicInstant.hpp"

#include <string.h>

namespace Nadir::include::sync::pattern::latch {
    class Latch {
        public:
            explicit Latch(const u32 inCount) {
                memset(&this->storage, 0, sizeof(this->storage));

                src::sync::pattern::latch::Latch_init(&this->storage, inCount);
            }
            ~Latch() {
                src::sync::pattern::latch::Latch_destroy(&this->storage);
            }
            Latch(const Latch&) = delete;
            Latch(Latch&&) = delete;
            Latch& operator = (const Latch&) = delete;
            Latch& operator = (Latch&&) = delete;


            auto countdown() -> void {
                src::sync::pattern::latch::Latch_countdown(&this->storage);
            }
            auto wait() -> void {
                src::sync::pattern::latch::Latch_wait(&this->storage);
            }
            auto trywait() const -> bool {
                return src::sync::pattern::latch::Latch_trywait(&this->storage);
            }
            auto waitfor(const chrono::primitive::Duration& inTimeout) -> bool {
                return src::sync::pattern::latch::Latch_waitfor(&this->storage, src::chrono::primitive::Duration_fromns(inTimeout.tons()));
            }
            auto waituntil(const chrono::primitive::MonotonicInstant& inDeadline) -> bool {
                return src::sync::pattern::latch::Latch_waituntil(&this->storage, src::chrono::primitive::MonotonicInstant_fromns(inDeadline.tons()));
            }
        private:
            struct src::sync::pattern::latch::Latch storage;
    };
}


using Latch = class Nadir::include::sync::pattern::latch::Latch;