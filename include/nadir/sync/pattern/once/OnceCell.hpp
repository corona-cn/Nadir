#pragma once
#include "../../../../../src/nadir/sync/pattern/once/OnceCell.hpp"

#include <string.h>

namespace Nadir::include::sync::pattern::once {
    class OnceCell {
        public:
            OnceCell() {
                memset(&(this->storage), 0, sizeof(this->storage));

                src::sync::pattern::once::OnceCell_init(&(this->storage));
            }
            ~OnceCell() {
                src::sync::pattern::once::OnceCell_destroy(&(this->storage));
            }
            OnceCell(const class OnceCell&) = delete;
            OnceCell(class OnceCell&&) = delete;
            class OnceCell& operator = (const class OnceCell&) = delete;
            class OnceCell& operator = (class OnceCell&&) = delete;


            auto occupy() -> bool {
                return src::sync::pattern::once::OnceCell_occupy(&(this->storage));
            }
            auto seal() -> bool {
                return src::sync::pattern::once::OnceCell_seal(&(this->storage));
            }

            auto state() const -> enum src::sync::pattern::once::OnceCell::State {
                return src::sync::pattern::once::OnceCell_state(&(this->storage));
            }
        private:
            struct src::sync::pattern::once::OnceCell storage;
    };
}


using OnceCell = class Nadir::include::sync::pattern::once::OnceCell;