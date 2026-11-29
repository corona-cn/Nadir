#pragma once
#include "../../../../../src/nadir/sync/pattern/once/OnceCell.hpp"

namespace Nadir::include::sync::pattern::once {
    using namespace src::sync::pattern::once;

    class OnceCell {
        public:
            OnceCell() {
                OnceCell_init(&this->storage);
            }
            ~OnceCell() {
                OnceCell_destroy(&this->storage);
            }
            OnceCell(const OnceCell&) = delete;
            OnceCell(OnceCell&&) = delete;
            OnceCell& operator = (const OnceCell&) = delete;
            OnceCell& operator = (OnceCell&&) = delete;

            auto occupy() -> bool {
                return OnceCell_occupy(&this->storage);
            }
            auto seal() -> bool {
                return OnceCell_seal(&this->storage);
            }

            auto state() const -> enum src::sync::pattern::once::OnceCell::State {
                return OnceCell_state(&this->storage);
            }

        private:
            struct src::sync::pattern::once::OnceCell storage;
    };
}