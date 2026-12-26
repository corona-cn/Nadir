#pragma once
#include "../../../../common/CommonPrimitive.hpp"
#include "../../../../src/nadir/sync/primitive/Permit.hpp"
#include "../../chrono/primitive/Duration.hpp"
#include "../../chrono/primitive/MonotonicInstant.hpp"

#include <string.h>

namespace Nadir::include::sync::primitive {
    class Permit {
        public:
            Permit(const u32 inCapacity, const u32 inAvailable) {
                memset(&(this->storage), 0, sizeof(this->storage));

                src::sync::primitive::Permit_init(&(this->storage), inCapacity, inAvailable);
            }
            ~Permit() {
                src::sync::primitive::Permit_destroy(&(this->storage));
            }
            Permit(const class Permit&) = delete;
            Permit(class Permit&&) = delete;
            class Permit& operator = (const class Permit&) = delete;
            class Permit& operator = (class Permit&&) = delete;


            auto take() -> void {
                src::sync::primitive::Permit_take(&(this->storage));
            }
            auto tryTake() -> bool {
                return src::sync::primitive::Permit_tryTake(&(this->storage));
            }
            auto takeFor(const chrono::primitive::Duration& inTimeout) -> bool {
                return src::sync::primitive::Permit_takeFor(&(this->storage), src::chrono::primitive::Duration_fromns(inTimeout.tons()));
            }
            auto takeUntil(const chrono::primitive::MonotonicInstant& inDeadline) -> bool {
                return src::sync::primitive::Permit_takeUntil(&(this->storage), src::chrono::primitive::MonotonicInstant_fromns(inDeadline.tons()));
            }
            auto give() -> void {
                src::sync::primitive::Permit_give(&(this->storage));
            }
        private:
            struct src::sync::primitive::Permit storage;
    };
}


using Permit = class Nadir::include::sync::primitive::Permit;