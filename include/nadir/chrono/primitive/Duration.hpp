#pragma once
#include "../../../../src/nadir/chrono/primitive/Duration.hpp"

namespace Nadir::include::chrono::primitive {
    class Duration {
        public:
            explicit Duration(const i64 inNanoseconds) {
                this->storage = src::chrono::primitive::Duration_fromns(inNanoseconds);
            }
            Duration(const Duration&) = default;
            Duration(Duration&&) = default;
            Duration& operator = (const Duration&) = default;
            Duration& operator = (Duration&&) = default;

            static auto fromns(const i64 inNanoseconds) -> Duration {
                return Duration(inNanoseconds);
            }
            static auto fromus(const i64 inMicroseconds) -> Duration {
                return Duration(src::chrono::primitive::Duration_fromus(inMicroseconds).nanoseconds);
            }
            static auto fromms(const i64 inMilliseconds) -> Duration {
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

            auto add(const Duration& inOther) const -> Duration {
                return Duration(src::chrono::primitive::Duration_add(this->storage, inOther.storage).nanoseconds);
            }
            auto sub(const Duration& inOther) const -> Duration {
                return Duration(src::chrono::primitive::Duration_sub(this->storage, inOther.storage).nanoseconds);
            }

            auto neg() const -> Duration {
                return Duration(src::chrono::primitive::Duration_neg(this->storage).nanoseconds);
            }

            auto equal(const Duration& inOther) const -> bool {
                return src::chrono::primitive::Duration_equal(this->storage, inOther.storage);
            }
            auto less(const Duration& inOther) const -> bool {
                return src::chrono::primitive::Duration_less(this->storage, inOther.storage);
            }
            auto greater(const Duration& inOther) const -> bool {
                return src::chrono::primitive::Duration_greater(this->storage, inOther.storage);
            }

        private:
            struct src::chrono::primitive::Duration storage;
    };
}