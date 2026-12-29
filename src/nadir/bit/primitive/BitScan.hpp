#pragma once
#include "../../../../common/CommonPrimitive.hpp"

namespace Nadir::src::bit::primitive {
    namespace BitScan8 {
        auto leadingZeroCount(const u8 inValue) -> u32;
        auto trailingZeroCount(const u8 inValue) -> u32;

        auto significantBitCount(const u8 inValue) -> u32;

        auto highestSetBitIndex(const u8 inValue) -> u32;
        auto lowestSetBitIndex(const u8 inValue) -> u32;
    }

    namespace BitScan16 {
        auto leadingZeroCount(const u16 inValue) -> u32;
        auto trailingZeroCount(const u16 inValue) -> u32;

        auto significantBitCount(const u16 inValue) -> u32;

        auto highestSetBitIndex(const u16 inValue) -> u32;
        auto lowestSetBitIndex(const u16 inValue) -> u32;
    }

    namespace BitScan32 {
        auto leadingZeroCount(const u32 inValue) -> u32;
        auto trailingZeroCount(const u32 inValue) -> u32;

        auto significantBitCount(const u32 inValue) -> u32;

        auto highestSetBitIndex(const u32 inValue) -> u32;
        auto lowestSetBitIndex(const u32 inValue) -> u32;
    }

    namespace BitScan64 {
        auto leadingZeroCount(const u64 inValue) -> u32;
        auto trailingZeroCount(const u64 inValue) -> u32;

        auto significantBitCount(const u64 inValue) -> u32;

        auto highestSetBitIndex(const u64 inValue) -> u32;
        auto lowestSetBitIndex(const u64 inValue) -> u32;
    }
}