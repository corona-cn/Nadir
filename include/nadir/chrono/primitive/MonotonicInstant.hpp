#pragma once
#include "../../../../common/CommonPrimitive.hpp"
#include "../../../../src/nadir/chrono/primitive/MonotonicInstant.hpp"
#include "Duration.hpp"

namespace Nadir::include::chrono::primitive {
    class MonotonicInstant {
        public:
            explicit MonotonicInstant(const i64 inNanoseconds) {
                this->storage = src::chrono::primitive::MonotonicInstant_fromns(inNanoseconds);
            }
            ~MonotonicInstant() = default;
            MonotonicInstant(const MonotonicInstant&) = default;
            MonotonicInstant(MonotonicInstant&&) = default;
            MonotonicInstant& operator = (const MonotonicInstant&) = default;
            MonotonicInstant& operator = (MonotonicInstant&&) = default;

            static auto now() -> MonotonicInstant {
                return MonotonicInstant(src::chrono::primitive::MonotonicInstant_now().nanoseconds);
            }


            auto tons() const -> i64 {
                return src::chrono::primitive::MonotonicInstant_tons(this->storage);
            }

            auto add(const Duration& inDuration) const -> MonotonicInstant {
                return MonotonicInstant(src::chrono::primitive::MonotonicInstant_add(this->storage, src::chrono::primitive::Duration_fromns(inDuration.tons())).nanoseconds);
            }
            auto sub(const Duration& inDuration) const -> MonotonicInstant {
                return MonotonicInstant(src::chrono::primitive::MonotonicInstant_sub(this->storage, src::chrono::primitive::Duration_fromns(inDuration.tons())).nanoseconds);
            }

            auto diff(const MonotonicInstant& inOther) const -> Duration {
                return Duration(src::chrono::primitive::MonotonicInstant_diff(this->storage, inOther.storage).nanoseconds);
            }

            auto equal(const MonotonicInstant& inOther) const -> bool {
                return src::chrono::primitive::MonotonicInstant_equal(this->storage, inOther.storage);
            }
            auto less(const MonotonicInstant& inOther) const -> bool {
                return src::chrono::primitive::MonotonicInstant_less(this->storage, inOther.storage);
            }
            auto greater(const MonotonicInstant& inOther) const -> bool {
                return src::chrono::primitive::MonotonicInstant_greater(this->storage, inOther.storage);
            }


            auto operator + (const Duration& inDuration) const -> MonotonicInstant {
                return this->add(inDuration);
            }
            auto operator - (const Duration& inDuration) const -> MonotonicInstant {
                return this->sub(inDuration);
            }
            auto operator - (const MonotonicInstant& inOther) const -> Duration {
                return this->diff(inOther);
            }

            MonotonicInstant& operator += (const Duration& inDuration) {
                *this = this->add(inDuration);

                return *this;
            }
            MonotonicInstant& operator -= (const Duration& inDuration) {
                *this = this->sub(inDuration);

                return *this;
            }

            auto operator == (const MonotonicInstant& inOther) const -> bool {
                return this->equal(inOther);
            }
            auto operator != (const MonotonicInstant& inOther) const -> bool {
                return !this->equal(inOther);
            }
            auto operator < (const MonotonicInstant& inOther) const -> bool {
                return this->less(inOther);
            }
            auto operator <= (const MonotonicInstant& inOther) const -> bool {
                return !this->greater(inOther);
            }
            auto operator > (const MonotonicInstant& inOther) const -> bool {
                return this->greater(inOther);
            }
            auto operator >= (const MonotonicInstant& inOther) const -> bool {
                return !this->less(inOther);
            }
        private:
            struct src::chrono::primitive::MonotonicInstant storage;
    };
}


using MonotonicInstant = class Nadir::include::chrono::primitive::MonotonicInstant;