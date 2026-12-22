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
            MonotonicInstant(const class MonotonicInstant&) = default;
            MonotonicInstant(class MonotonicInstant&&) = default;
            class MonotonicInstant& operator = (const class MonotonicInstant&) = default;
            class MonotonicInstant& operator = (class MonotonicInstant&&) = default;


            static auto now() -> class MonotonicInstant {
                return MonotonicInstant(src::chrono::primitive::MonotonicInstant_now().nanoseconds);
            }

            auto tons() const -> i64 {
                return src::chrono::primitive::MonotonicInstant_tons(this->storage);
            }

            auto add(const class Duration& inDuration) const -> class MonotonicInstant {
                return MonotonicInstant(src::chrono::primitive::MonotonicInstant_add(this->storage, src::chrono::primitive::Duration_fromns(inDuration.tons())).nanoseconds);
            }
            auto sub(const class Duration& inDuration) const -> class MonotonicInstant {
                return MonotonicInstant(src::chrono::primitive::MonotonicInstant_sub(this->storage, src::chrono::primitive::Duration_fromns(inDuration.tons())).nanoseconds);
            }

            auto diff(const class MonotonicInstant& inOther) const -> class Duration {
                return Duration(src::chrono::primitive::MonotonicInstant_diff(this->storage, inOther.storage).nanoseconds);
            }

            auto equal(const class MonotonicInstant& inOther) const -> bool {
                return src::chrono::primitive::MonotonicInstant_equal(this->storage, inOther.storage);
            }
            auto less(const class MonotonicInstant& inOther) const -> bool {
                return src::chrono::primitive::MonotonicInstant_less(this->storage, inOther.storage);
            }
            auto greater(const class MonotonicInstant& inOther) const -> bool {
                return src::chrono::primitive::MonotonicInstant_greater(this->storage, inOther.storage);
            }


            auto operator + (const class Duration& inDuration) const -> class MonotonicInstant {
                return this->add(inDuration);
            }
            auto operator - (const class Duration& inDuration) const -> class MonotonicInstant {
                return this->sub(inDuration);
            }
            auto operator - (const class MonotonicInstant& inOther) const -> class Duration {
                return this->diff(inOther);
            }

            class MonotonicInstant& operator += (const class Duration& inDuration) {
                *this = this->add(inDuration);

                return *this;
            }
            class MonotonicInstant& operator -= (const class Duration& inDuration) {
                *this = this->sub(inDuration);

                return *this;
            }

            auto operator == (const class MonotonicInstant& inOther) const -> bool {
                return this->equal(inOther);
            }
            auto operator != (const class MonotonicInstant& inOther) const -> bool {
                return !this->equal(inOther);
            }
            auto operator < (const class MonotonicInstant& inOther) const -> bool {
                return this->less(inOther);
            }
            auto operator <= (const class MonotonicInstant& inOther) const -> bool {
                return !this->greater(inOther);
            }
            auto operator > (const class MonotonicInstant& inOther) const -> bool {
                return this->greater(inOther);
            }
            auto operator >= (const class MonotonicInstant& inOther) const -> bool {
                return !this->less(inOther);
            }
        private:
            struct src::chrono::primitive::MonotonicInstant storage;
    };
}


using MonotonicInstant = class Nadir::include::chrono::primitive::MonotonicInstant;