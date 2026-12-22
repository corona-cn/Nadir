#pragma once
#include "../../../../common/CommonPrimitive.hpp"
#include "../../../../src/nadir/chrono/primitive/Duration.hpp"

namespace Nadir::include::chrono::primitive {
    class Duration {
        public:
            explicit Duration(const i64 inNanoseconds) {
                this->storage = src::chrono::primitive::Duration_fromns(inNanoseconds);
            }
            ~Duration() = default;
            Duration(const class Duration&) = default;
            Duration(class Duration&&) = default;
            class Duration& operator = (const class Duration&) = default;
            class Duration& operator = (class Duration&&) = default;

            static auto fromns(const i64 inNanoseconds) -> class Duration {
                return Duration(inNanoseconds);
            }
            static auto fromus(const i64 inMicroseconds) -> class Duration {
                return Duration(src::chrono::primitive::Duration_fromus(inMicroseconds).nanoseconds);
            }
            static auto fromms(const i64 inMilliseconds) -> class Duration {
                return Duration(src::chrono::primitive::Duration_fromms(inMilliseconds).nanoseconds);
            }


            auto tons() const -> i64 {
                return src::chrono::primitive::Duration_tons(this->storage);
            }
            auto tous() const -> i64 {
                return src::chrono::primitive::Duration_tous(this->storage);
            }
            auto toms() const -> i64 {
                return src::chrono::primitive::Duration_toms(this->storage);
            }

            auto add(const class Duration& inOther) const -> class Duration {
                return Duration(src::chrono::primitive::Duration_add(this->storage, inOther.storage).nanoseconds);
            }
            auto sub(const class Duration& inOther) const -> class Duration {
                return Duration(src::chrono::primitive::Duration_sub(this->storage, inOther.storage).nanoseconds);
            }

            auto neg() const -> class Duration {
                return Duration(src::chrono::primitive::Duration_neg(this->storage).nanoseconds);
            }

            auto equal(const class Duration& inOther) const -> bool {
                return src::chrono::primitive::Duration_equal(this->storage, inOther.storage);
            }
            auto less(const class Duration& inOther) const -> bool {
                return src::chrono::primitive::Duration_less(this->storage, inOther.storage);
            }
            auto greater(const class Duration& inOther) const -> bool {
                return src::chrono::primitive::Duration_greater(this->storage, inOther.storage);
            }


            auto operator + (const class Duration& inOther) const -> class Duration {
                return this->add(inOther);
            }
            auto operator - (const class Duration& inOther) const -> class Duration {
                return this->sub(inOther);
            }
            auto operator - () const -> class Duration {
                return this->neg();
            }

            class Duration& operator += (const class Duration& inOther) {
                *this = this->add(inOther);

                return *this;
            }
            class Duration& operator -= (const class Duration& inOther) {
                *this = this->sub(inOther);

                return *this;
            }

            auto operator == (const class Duration& inOther) const -> bool {
                return this->equal(inOther);
            }
            auto operator != (const class Duration& inOther) const -> bool {
                return !this->equal(inOther);
            }
            auto operator < (const class Duration& inOther) const -> bool {
                return this->less(inOther);
            }
            auto operator <= (const class Duration& inOther) const -> bool {
                return !this->greater(inOther);
            }
            auto operator > (const class Duration& inOther) const -> bool {
                return this->greater(inOther);
            }
            auto operator >= (const class Duration& inOther) const -> bool {
                return !this->less(inOther);
            }
        private:
            struct src::chrono::primitive::Duration storage;
    };
}


using Duration = class Nadir::include::chrono::primitive::Duration;