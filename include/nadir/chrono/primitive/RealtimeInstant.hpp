#pragma once
#include "../../../../common/CommonPrimitive.hpp"
#include "../../../../src/nadir/chrono/primitive/RealtimeInstant.hpp"
#include "Duration.hpp"

namespace Nadir::include::chrono::primitive {
    class RealtimeInstant {
        public:
            explicit RealtimeInstant(const i64 inNanoseconds) {
                this->storage = src::chrono::primitive::RealtimeInstant_fromns(inNanoseconds);
            }
            ~RealtimeInstant() = default;
            RealtimeInstant(const class RealtimeInstant&) = default;
            RealtimeInstant(class RealtimeInstant&&) = default;
            class RealtimeInstant& operator = (const class RealtimeInstant&) = default;
            class RealtimeInstant& operator = (class RealtimeInstant&&) = default;


            static auto now() -> class RealtimeInstant {
                return RealtimeInstant(src::chrono::primitive::RealtimeInstant_now().nanoseconds);
            }

            auto tons() const -> i64 {
                return src::chrono::primitive::RealtimeInstant_tons(this->storage);
            }

            auto add(const class Duration& inDuration) const -> class RealtimeInstant {
                return RealtimeInstant(src::chrono::primitive::RealtimeInstant_add(this->storage, src::chrono::primitive::Duration_fromns(inDuration.tons())).nanoseconds);
            }
            auto sub(const class Duration& inDuration) const -> class RealtimeInstant {
                return RealtimeInstant(src::chrono::primitive::RealtimeInstant_sub(this->storage, src::chrono::primitive::Duration_fromns(inDuration.tons())).nanoseconds);
            }

            auto diff(const class RealtimeInstant& inOther) const -> class Duration {
                return Duration(src::chrono::primitive::RealtimeInstant_diff(this->storage, inOther.storage).nanoseconds);
            }

            auto equal(const class RealtimeInstant& inOther) const -> bool {
                return src::chrono::primitive::RealtimeInstant_equal(this->storage, inOther.storage);
            }
            auto less(const class RealtimeInstant& inOther) const -> bool {
                return src::chrono::primitive::RealtimeInstant_less(this->storage, inOther.storage);
            }
            auto greater(const class RealtimeInstant& inOther) const -> bool {
                return src::chrono::primitive::RealtimeInstant_greater(this->storage, inOther.storage);
            }


            auto operator + (const class Duration& inDuration) const -> class RealtimeInstant {
                return this->add(inDuration);
            }
            auto operator - (const class Duration& inDuration) const -> class RealtimeInstant {
                return this->sub(inDuration);
            }
            auto operator - (const class RealtimeInstant& inOther) const -> class Duration {
                return this->diff(inOther);
            }

            class RealtimeInstant& operator += (const class Duration& inDuration) {
                *this = this->add(inDuration);

                return *this;
            }
            class RealtimeInstant& operator -= (const class Duration& inDuration) {
                *this = this->sub(inDuration);

                return *this;
            }

            auto operator == (const class RealtimeInstant& inOther) const -> bool {
                return this->equal(inOther);
            }
            auto operator != (const class RealtimeInstant& inOther) const -> bool {
                return !this->equal(inOther);
            }
            auto operator < (const class RealtimeInstant& inOther) const -> bool {
                return this->less(inOther);
            }
            auto operator <= (const class RealtimeInstant& inOther) const -> bool {
                return !this->greater(inOther);
            }
            auto operator > (const class RealtimeInstant& inOther) const -> bool {
                return this->greater(inOther);
            }
            auto operator >= (const class RealtimeInstant& inOther) const -> bool {
                return !this->less(inOther);
            }
        private:
            struct src::chrono::primitive::RealtimeInstant storage;
    };
}


using RealtimeInstant = class Nadir::include::chrono::primitive::RealtimeInstant;