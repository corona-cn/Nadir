#include "BitScan.hpp"
#include "../../../../common/CommonMacro.hpp"

#if defined(_MSC_VER) && !defined(__clang__)
    #include <intrin.h>
#endif

namespace Nadir::src::bit::primitive {
    namespace {
        namespace Internal {
            namespace {
                #if defined(_MSC_VER) && !defined(__clang__)
                    auto countLeadingZero32(const u32 inValue) -> u32 {
                        ulong bitIndex = 0;
                        const uchar found = _BitScanReverse(&bitIndex, (ulong) inValue);
                        MACRO_ENFORCE(found != 0);

                        return 31 - ((u32) bitIndex);
                    }
                    auto countTrailingZero32(const u32 inValue) -> u32 {
                        ulong bitIndex = 0;
                        const uchar found = _BitScanForward(&bitIndex, (ulong) inValue);
                        MACRO_ENFORCE(found != 0);

                        return (u32) bitIndex;
                    }
                #else
                    auto countLeadingZero32(const u32 inValue) -> u32 {
                        MACRO_ENFORCE(inValue != 0);

                        return (u32) __builtin_clz((uint) inValue);
                    }
                    auto countTrailingZero32(const u32 inValue) -> u32 {
                        MACRO_ENFORCE(inValue != 0);

                        return (u32) __builtin_ctz((uint) inValue);
                    }
                #endif
            }

            namespace {
                #if defined(_MSC_VER) && !defined(__clang__)
                    #if defined(_M_X64) || defined(_M_ARM64)
                        auto countLeadingZero64(const u64 inValue) -> u32 {
                            ulong bitIndex = 0;
                            const uchar found = _BitScanReverse64(&bitIndex, inValue);
                            MACRO_ENFORCE(found != 0);

                            return 63 - ((u32) bitIndex);
                        }
                        auto countTrailingZero64(const u64 inValue) -> u32 {
                            ulong bitIndex = 0;
                            const uchar found = _BitScanForward64(&bitIndex, inValue);
                            MACRO_ENFORCE(found != 0);

                            return (u32) bitIndex;
                        }
                    #else
                        auto countLeadingZero64(const u64 inValue) -> u32 {
                            const u32 high = (u32) (inValue >> 32);
                            if (high != 0) {
                                return countLeadingZero32(high);
                            }

                            return 32 + countLeadingZero32((u32) inValue);
                        }
                        auto countTrailingZero64(const u64 inValue) -> u32 {
                            const u32 low = (u32) inValue;
                            if (low != 0) {
                                return countTrailingZero32(low);
                            }

                            return 32 + countTrailingZero32((u32) (inValue >> 32));
                        }
                    #endif
                #else
                    auto countLeadingZero64(const u64 inValue) -> u32 {
                        MACRO_ENFORCE(inValue != 0);

                        return (u32) __builtin_clzll((ull) inValue);
                    }
                    auto countTrailingZero64(const u64 inValue) -> u32 {
                        MACRO_ENFORCE(inValue != 0);

                        return (u32) __builtin_ctzll((ull) inValue);
                    }
                #endif
            }
        }
    }


    namespace BitScan8 {
        auto leadingZeroCount(const u8 inValue) -> u32 {
            MACRO_ENFORCE(inValue != 0);

            return Internal::countLeadingZero32((u32) inValue) - 24;
        }
        auto trailingZeroCount(const u8 inValue) -> u32 {
            MACRO_ENFORCE(inValue != 0);

            return Internal::countTrailingZero32((u32) inValue);
        }

        auto significantBitCount(const u8 inValue) -> u32 {
            MACRO_ENFORCE(inValue != 0);

            return 32 - Internal::countLeadingZero32((u32) inValue);
        }

        auto highestSetBitIndex(const u8 inValue) -> u32 {
            MACRO_ENFORCE(inValue != 0);

            return 31 - Internal::countLeadingZero32((u32) inValue);
        }
        auto lowestSetBitIndex(const u8 inValue) -> u32 {
            MACRO_ENFORCE(inValue != 0);

            return Internal::countTrailingZero32((u32) inValue);
        }
    }

    namespace BitScan16 {
        auto leadingZeroCount(const u16 inValue) -> u32 {
            MACRO_ENFORCE(inValue != 0);

            return Internal::countLeadingZero32((u32) inValue) - 16;
        }
        auto trailingZeroCount(const u16 inValue) -> u32 {
            MACRO_ENFORCE(inValue != 0);

            return Internal::countTrailingZero32((u32) inValue);
        }

        auto significantBitCount(const u16 inValue) -> u32 {
            MACRO_ENFORCE(inValue != 0);

            return 32 - Internal::countLeadingZero32((u32) inValue);
        }

        auto highestSetBitIndex(const u16 inValue) -> u32 {
            MACRO_ENFORCE(inValue != 0);

            return 31 - Internal::countLeadingZero32((u32) inValue);
        }
        auto lowestSetBitIndex(const u16 inValue) -> u32 {
            MACRO_ENFORCE(inValue != 0);

            return Internal::countTrailingZero32((u32) inValue);
        }

    }

    namespace BitScan32 {
        auto leadingZeroCount(const u32 inValue) -> u32 {
            MACRO_ENFORCE(inValue != 0);

            return Internal::countLeadingZero32(inValue);
        }
        auto trailingZeroCount(const u32 inValue) -> u32 {
            MACRO_ENFORCE(inValue != 0);

            return Internal::countTrailingZero32(inValue);
        }

        auto significantBitCount(const u32 inValue) -> u32 {
            MACRO_ENFORCE(inValue != 0);

            return 32 - Internal::countLeadingZero32(inValue);
        }

        auto highestSetBitIndex(const u32 inValue) -> u32 {
            MACRO_ENFORCE(inValue != 0);

            return 31 - Internal::countLeadingZero32(inValue);
        }
        auto lowestSetBitIndex(const u32 inValue) -> u32 {
            MACRO_ENFORCE(inValue != 0);

            return Internal::countTrailingZero32(inValue);
        }

    }

    namespace BitScan64 {
        auto leadingZeroCount(const u64 inValue) -> u32 {
            MACRO_ENFORCE(inValue != 0);

            return Internal::countLeadingZero64(inValue);
        }
        auto trailingZeroCount(const u64 inValue) -> u32 {
            MACRO_ENFORCE(inValue != 0);

            return Internal::countTrailingZero64(inValue);
        }

        auto significantBitCount(const u64 inValue) -> u32 {
            MACRO_ENFORCE(inValue != 0);

            return 64 - Internal::countLeadingZero64(inValue);
        }

        auto highestSetBitIndex(const u64 inValue) -> u32 {
            MACRO_ENFORCE(inValue != 0);

            return 63 - Internal::countLeadingZero64(inValue);
        }
        auto lowestSetBitIndex(const u64 inValue) -> u32 {
            MACRO_ENFORCE(inValue != 0);

            return Internal::countTrailingZero64(inValue);
        }
    }
}