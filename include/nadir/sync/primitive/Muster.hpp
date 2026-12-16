#pragma once
#include "../../../../common/CommonPrimitive.hpp"
#include "../../../../src/nadir/sync/primitive/Muster.hpp"

#include <string.h>

namespace Nadir::include::sync::primitive {
    class Muster {
        public:
            explicit Muster(const u32 inCount) {
                memset(&this->storage, 0, sizeof(this->storage));

                src::sync::primitive::Muster_init(&this->storage, inCount);
            }
            ~Muster() {
                src::sync::primitive::Muster_destroy(&this->storage);
            }
            Muster(const Muster&) = delete;
            Muster(Muster&&) = delete;
            Muster& operator = (const Muster&) = delete;
            Muster& operator = (Muster&&) = delete;


            auto report() -> void {
                src::sync::primitive::Muster_report(&this->storage);
            }
        private:
            struct src::sync::primitive::Muster storage;
    };
}


using Muster = class Nadir::include::sync::primitive::Muster;