#pragma once
#include "../../../../../src/nadir/sync/pattern/once/OnceUnit.hpp"

namespace Nadir::include::sync::pattern::once {
    using namespace src::sync::pattern::once;

    class OnceUnit {
        public:
            OnceUnit() {
                OnceUnit_init(&this->storage);
            }
            ~OnceUnit() {
                OnceUnit_destroy(&this->storage);
            }
            OnceUnit(const OnceUnit&) = delete;
            OnceUnit(OnceUnit&&) = delete;
            OnceUnit& operator = (const OnceUnit&) = delete;
            OnceUnit& operator = (OnceUnit&&) = delete;

            auto occupy() -> bool {
                return OnceUnit_occupy(&this->storage);
            }
            auto seal() -> bool {
                return OnceUnit_seal(&this->storage);
            }

            auto state() const -> enum src::sync::pattern::once::OnceUnit::State {
                return OnceUnit_state(&this->storage);
            }

        private:
            struct src::sync::pattern::once::OnceUnit storage;
    };
}