#pragma once
#include "../../../../src/nadir/sync/once/OnceUnit.hpp"

namespace Nadir::include::sync::once {
    using namespace src::sync::once;

    class OnceUnit {
        public:
            OnceUnit() {
                src::sync::once::OnceUnit_init(&this->storage);
            }
            ~OnceUnit() {
                src::sync::once::OnceUnit_destroy(&this->storage);
            }
            OnceUnit(const OnceUnit&) = delete;
            OnceUnit(OnceUnit&&) = delete;
            OnceUnit& operator = (const OnceUnit&) = delete;
            OnceUnit& operator = (OnceUnit&&) = delete;

            auto occupy() -> bool {
                return src::sync::once::OnceUnit_occupy(&this->storage);
            }
            auto seal() -> bool {
                return src::sync::once::OnceUnit_seal(&this->storage);
            }

            auto state() const -> enum src::sync::once::OnceUnit::State {
                return src::sync::once::OnceUnit_state(&this->storage);
            }

        private:
            src::sync::once::OnceUnit storage;
    };
}