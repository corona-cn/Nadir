#pragma once
#include "../../../../common/CommonMacro.hpp"
#include "../../../../common/CommonPrimitive.hpp"
#include "../../../../src/nadir/bit/primitive/BitScan.hpp"

namespace Nadir::include::bit::primitive {
    namespace BitScan8 {
        MACRO_FORCE_INLINE
        auto leadingZeroCount(const u8 inValue) -> u32 {
            return src::bit::primitive::BitScan8::leadingZeroCount(inValue);
        }
        MACRO_FORCE_INLINE
        auto trailingZeroCount(const u8 inValue) -> u32 {
            return src::bit::primitive::BitScan8::trailingZeroCount(inValue);
        }

        MACRO_FORCE_INLINE
        auto significantBitCount(const u8 inValue) -> u32 {
            return src::bit::primitive::BitScan8::significantBitCount(inValue);
        }

        MACRO_FORCE_INLINE
        auto highestSetBitIndex(const u8 inValue) -> u32 {
            return src::bit::primitive::BitScan8::highestSetBitIndex(inValue);
        }
        MACRO_FORCE_INLINE
        auto lowestSetBitIndex(const u8 inValue) -> u32 {
            return src::bit::primitive::BitScan8::lowestSetBitIndex(inValue);
        }
    }

    namespace BitScan16 {
        MACRO_FORCE_INLINE
        auto leadingZeroCount(const u16 inValue) -> u32 {
            return src::bit::primitive::BitScan16::leadingZeroCount(inValue);
        }
        MACRO_FORCE_INLINE
        auto trailingZeroCount(const u16 inValue) -> u32 {
            return src::bit::primitive::BitScan16::trailingZeroCount(inValue);
        }

        MACRO_FORCE_INLINE
        auto significantBitCount(const u16 inValue) -> u32 {
            return src::bit::primitive::BitScan16::significantBitCount(inValue);
        }

        MACRO_FORCE_INLINE
        auto highestSetBitIndex(const u16 inValue) -> u32 {
            return src::bit::primitive::BitScan16::highestSetBitIndex(inValue);
        }
        MACRO_FORCE_INLINE
        auto lowestSetBitIndex(const u16 inValue) -> u32 {
            return src::bit::primitive::BitScan16::lowestSetBitIndex(inValue);
        }
    }

    namespace BitScan32 {
        MACRO_FORCE_INLINE
        auto leadingZeroCount(const u32 inValue) -> u32 {
            return src::bit::primitive::BitScan32::leadingZeroCount(inValue);
        }
        MACRO_FORCE_INLINE
        auto trailingZeroCount(const u32 inValue) -> u32 {
            return src::bit::primitive::BitScan32::trailingZeroCount(inValue);
        }

        MACRO_FORCE_INLINE
        auto significantBitCount(const u32 inValue) -> u32 {
            return src::bit::primitive::BitScan32::significantBitCount(inValue);
        }

        MACRO_FORCE_INLINE
        auto highestSetBitIndex(const u32 inValue) -> u32 {
            return src::bit::primitive::BitScan32::highestSetBitIndex(inValue);
        }
        MACRO_FORCE_INLINE
        auto lowestSetBitIndex(const u32 inValue) -> u32 {
            return src::bit::primitive::BitScan32::lowestSetBitIndex(inValue);
        }
    }

    namespace BitScan64 {
        MACRO_FORCE_INLINE
        auto leadingZeroCount(const u64 inValue) -> u32 {
            return src::bit::primitive::BitScan64::leadingZeroCount(inValue);
        }
        MACRO_FORCE_INLINE
        auto trailingZeroCount(const u64 inValue) -> u32 {
            return src::bit::primitive::BitScan64::trailingZeroCount(inValue);
        }

        MACRO_FORCE_INLINE
        auto significantBitCount(const u64 inValue) -> u32 {
            return src::bit::primitive::BitScan64::significantBitCount(inValue);
        }

        MACRO_FORCE_INLINE
        auto highestSetBitIndex(const u64 inValue) -> u32 {
            return src::bit::primitive::BitScan64::highestSetBitIndex(inValue);
        }
        MACRO_FORCE_INLINE
        auto lowestSetBitIndex(const u64 inValue) -> u32 {
            return src::bit::primitive::BitScan64::lowestSetBitIndex(inValue);
        }
    }
}