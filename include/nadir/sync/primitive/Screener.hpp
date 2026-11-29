#pragma once
#include "../../../../src/nadir/sync/primitive/Screener.hpp"

namespace Nadir::include::sync::primitive {
    using namespace src::sync::primitive;

    class Screener {
        public:
            Screener() {
                Screener_init(&this->storage);
            }
            ~Screener() {
                Screener_destroy(&this->storage);
            }
            Screener(const Screener&) = delete;
            Screener(Screener&&) = delete;
            Screener& operator = (const Screener&) = delete;
            Screener& operator = (Screener&&) = delete;

            auto screen(const bool* const inPassCondition) -> void {
                Screener_screen(&this->storage, inPassCondition);
            }
            auto screenms(const bool* const inPassCondition, const u64 inTimeoutMs) -> bool {
                return Screener_screenms(&this->storage, inPassCondition, inTimeoutMs);
            }
            auto rescreen() -> void {
                Screener_rescreen(&this->storage);
            }

        private:
            struct src::sync::primitive::Screener storage;
    };
}