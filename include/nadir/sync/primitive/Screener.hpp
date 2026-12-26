#pragma once
#include "../../../../src/nadir/sync/primitive/Screener.hpp"
#include "../../chrono/primitive/Duration.hpp"
#include "../../chrono/primitive/MonotonicInstant.hpp"

#include <string.h>

namespace Nadir::include::sync::primitive {
    class Screener {
        public:
            Screener() {
                memset(&(this->storage), 0, sizeof(this->storage));

                src::sync::primitive::Screener_init(&(this->storage));
            }
            ~Screener() {
                src::sync::primitive::Screener_destroy(&(this->storage));
            }
            Screener(const class Screener&) = delete;
            Screener(class Screener&&) = delete;
            class Screener& operator = (const class Screener&) = delete;
            class Screener& operator = (class Screener&&) = delete;


            auto screen(const bool* const inPassCondition) -> void {
                src::sync::primitive::Screener_screen(&(this->storage), inPassCondition);
            }
            auto screenFor(const bool* const inPassCondition, const chrono::primitive::Duration& inTimeout) -> bool {
                return src::sync::primitive::Screener_screenFor(&(this->storage), inPassCondition, src::chrono::primitive::Duration_fromns(inTimeout.tons()));
            }
            auto screenUntil(const bool* const inPassCondition, const chrono::primitive::MonotonicInstant& inDeadline) -> bool {
                return src::sync::primitive::Screener_screenUntil(&(this->storage), inPassCondition, src::chrono::primitive::MonotonicInstant_fromns(inDeadline.tons()));
            }
            auto rescreen() -> void {
                src::sync::primitive::Screener_rescreen(&(this->storage));
            }
        private:
            struct src::sync::primitive::Screener storage;
    };
}


using Screener = class Nadir::include::sync::primitive::Screener;