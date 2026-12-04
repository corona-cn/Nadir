#pragma once
#include "../../../../src/nadir/chrono/primitive/RealtimeInstant.hpp"
#include "Duration.hpp"

namespace Nadir::include::chrono::primitive {
    class RealtimeInstant {
        public:
            explicit RealtimeInstant(const i64 inNanoseconds) {
                this->storage = src::chrono::primitive::RealtimeInstant_fromns(inNanoseconds);
            }
            RealtimeInstant(const RealtimeInstant&) = default;
            RealtimeInstant(RealtimeInstant&&) = default;
            RealtimeInstant& operator = (const RealtimeInstant&) = default;
            RealtimeInstant& operator = (RealtimeInstant&&) = default;

            static auto now() -> RealtimeInstant {
                return RealtimeInstant(src::chrono::primitive::RealtimeInstant_now().nanoseconds);
            }

            auto tons() const -> i64 {
                return src::chrono::primitive::RealtimeInstant_tons(this->storage);
            }

            auto add(const Duration& inDuration) const -> RealtimeInstant {
                return RealtimeInstant(src::chrono::primitive::RealtimeInstant_add(this->storage, src::chrono::primitive::Duration_fromns(inDuration.tons())).nanoseconds);
            }
            auto sub(const Duration& inDuration) const -> RealtimeInstant {
                return RealtimeInstant(src::chrono::primitive::RealtimeInstant_sub(this->storage, src::chrono::primitive::Duration_fromns(inDuration.tons())).nanoseconds);
            }

            auto diff(const RealtimeInstant& inOther) const -> Duration {
                return Duration(src::chrono::primitive::RealtimeInstant_diff(this->storage, inOther.storage).nanoseconds);
            }

            auto equal(const RealtimeInstant& inOther) const -> bool {
                return src::chrono::primitive::RealtimeInstant_equal(this->storage, inOther.storage);
            }
            auto less(const RealtimeInstant& inOther) const -> bool {
                return src::chrono::primitive::RealtimeInstant_less(this->storage, inOther.storage);
            }
            auto greater(const RealtimeInstant& inOther) const -> bool {
                return src::chrono::primitive::RealtimeInstant_greater(this->storage, inOther.storage);
            }

        private:
            struct src::chrono::primitive::RealtimeInstant storage;
    };
}