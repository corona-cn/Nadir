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
                memset(&this->storage, 0, sizeof(this->storage));

                src::sync::primitive::Permit_init(&this->storage, inCapacity, inAvailable);
            }
            ~Permit() {
                src::sync::primitive::Permit_destroy(&this->storage);
            }
            Permit(const Permit&) = delete;
            Permit(Permit&&) = delete;
            Permit& operator = (const Permit&) = delete;
            Permit& operator = (Permit&&) = delete;


            auto take() -> void {
                src::sync::primitive::Permit_take(&this->storage);
            }
            auto trytake() -> bool {
                return src::sync::primitive::Permit_trytake(&this->storage);
            }
            auto takefor(const chrono::primitive::Duration& inTimeout) -> bool {
                return src::sync::primitive::Permit_takefor(&this->storage, src::chrono::primitive::Duration_fromns(inTimeout.tons()));
            }
            auto takeuntil(const chrono::primitive::MonotonicInstant& inDeadline) -> bool {
                return src::sync::primitive::Permit_takeuntil(&this->storage, src::chrono::primitive::MonotonicInstant_fromns(inDeadline.tons()));
            }
            auto give() -> void {
                src::sync::primitive::Permit_give(&this->storage);
            }
        private:
            struct src::sync::primitive::Permit storage;
    };
}


using Permit = class Nadir::include::sync::primitive::Permit;