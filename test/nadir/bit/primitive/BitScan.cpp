#include "../../../../include/nadir/bit/primitive/BitScan.hpp"
#include "../../../../common/CommonLogger.hpp"

#include <stdlib.h>

namespace Nadir::test::bit::primitive {
    namespace {
        namespace Internal {
            auto testBitScan8() -> void {
                LOGGER_INDENT_BLOCK("BitScan8") {
                    LOGGER_INDENT_BLOCK("leadingZeroCount") {
                        if (include::bit::primitive::BitScan8::leadingZeroCount(0x01) != 7) {
                            LOGGER_LOG("❌ 0x01 前导零为 %u，期望 7", include::bit::primitive::BitScan8::leadingZeroCount(0x01));
                            abort();
                        }
                        if (include::bit::primitive::BitScan8::leadingZeroCount(0x80) != 0) {
                            LOGGER_LOG("❌ 0x80 前导零为 %u，期望 0", include::bit::primitive::BitScan8::leadingZeroCount(0x80));
                            abort();
                        }
                        if (include::bit::primitive::BitScan8::leadingZeroCount(0x53) != 1) {
                            LOGGER_LOG("❌ 0x53 前导零为 %u，期望 1", include::bit::primitive::BitScan8::leadingZeroCount(0x53));
                            abort();
                        }
                        if (include::bit::primitive::BitScan8::leadingZeroCount(0xFF) != 0) {
                            LOGGER_LOG("❌ 0xFF 前导零为 %u，期望 0", include::bit::primitive::BitScan8::leadingZeroCount(0xFF));
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("trailingZeroCount") {
                        if (include::bit::primitive::BitScan8::trailingZeroCount(0x01) != 0) {
                            LOGGER_LOG("❌ 0x01 尾随零为 %u，期望 0", include::bit::primitive::BitScan8::trailingZeroCount(0x01));
                            abort();
                        }
                        if (include::bit::primitive::BitScan8::trailingZeroCount(0x80) != 7) {
                            LOGGER_LOG("❌ 0x80 尾随零为 %u，期望 7", include::bit::primitive::BitScan8::trailingZeroCount(0x80));
                            abort();
                        }
                        if (include::bit::primitive::BitScan8::trailingZeroCount(0x53) != 0) {
                            LOGGER_LOG("❌ 0x53 尾随零为 %u，期望 0", include::bit::primitive::BitScan8::trailingZeroCount(0x53));
                            abort();
                        }
                        if (include::bit::primitive::BitScan8::trailingZeroCount(0x08) != 3) {
                            LOGGER_LOG("❌ 0x08 尾随零为 %u，期望 3", include::bit::primitive::BitScan8::trailingZeroCount(0x08));
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("significantBitCount") {
                        if (include::bit::primitive::BitScan8::significantBitCount(0x01) != 1) {
                            LOGGER_LOG("❌ 0x01 有效位宽为 %u，期望 1", include::bit::primitive::BitScan8::significantBitCount(0x01));
                            abort();
                        }
                        if (include::bit::primitive::BitScan8::significantBitCount(0x80) != 8) {
                            LOGGER_LOG("❌ 0x80 有效位宽为 %u，期望 8", include::bit::primitive::BitScan8::significantBitCount(0x80));
                            abort();
                        }
                        if (include::bit::primitive::BitScan8::significantBitCount(0x53) != 7) {
                            LOGGER_LOG("❌ 0x53 有效位宽为 %u，期望 7", include::bit::primitive::BitScan8::significantBitCount(0x53));
                            abort();
                        }
                        if (include::bit::primitive::BitScan8::significantBitCount(0xFF) != 8) {
                            LOGGER_LOG("❌ 0xFF 有效位宽为 %u，期望 8", include::bit::primitive::BitScan8::significantBitCount(0xFF));
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("highestSetBitIndex") {
                        if (include::bit::primitive::BitScan8::highestSetBitIndex(0x01) != 0) {
                            LOGGER_LOG("❌ 0x01 最高置位位号为 %u，期望 0", include::bit::primitive::BitScan8::highestSetBitIndex(0x01));
                            abort();
                        }
                        if (include::bit::primitive::BitScan8::highestSetBitIndex(0x80) != 7) {
                            LOGGER_LOG("❌ 0x80 最高置位位号为 %u，期望 7", include::bit::primitive::BitScan8::highestSetBitIndex(0x80));
                            abort();
                        }
                        if (include::bit::primitive::BitScan8::highestSetBitIndex(0x53) != 6) {
                            LOGGER_LOG("❌ 0x53 最高置位位号为 %u，期望 6", include::bit::primitive::BitScan8::highestSetBitIndex(0x53));
                            abort();
                        }
                        if (include::bit::primitive::BitScan8::highestSetBitIndex(0xFF) != 7) {
                            LOGGER_LOG("❌ 0xFF 最高置位位号为 %u，期望 7", include::bit::primitive::BitScan8::highestSetBitIndex(0xFF));
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("lowestSetBitIndex") {
                        if (include::bit::primitive::BitScan8::lowestSetBitIndex(0x01) != 0) {
                            LOGGER_LOG("❌ 0x01 最低置位位号为 %u，期望 0", include::bit::primitive::BitScan8::lowestSetBitIndex(0x01));
                            abort();
                        }
                        if (include::bit::primitive::BitScan8::lowestSetBitIndex(0x80) != 7) {
                            LOGGER_LOG("❌ 0x80 最低置位位号为 %u，期望 7", include::bit::primitive::BitScan8::lowestSetBitIndex(0x80));
                            abort();
                        }
                        if (include::bit::primitive::BitScan8::lowestSetBitIndex(0x53) != 0) {
                            LOGGER_LOG("❌ 0x53 最低置位位号为 %u，期望 0", include::bit::primitive::BitScan8::lowestSetBitIndex(0x53));
                            abort();
                        }
                        if (include::bit::primitive::BitScan8::lowestSetBitIndex(0x08) != 3) {
                            LOGGER_LOG("❌ 0x08 最低置位位号为 %u，期望 3", include::bit::primitive::BitScan8::lowestSetBitIndex(0x08));
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("全范围校验") {
                        for (u32 value = 1; value <= 0xFF; ++value) {
                            const u32 leading = include::bit::primitive::BitScan8::leadingZeroCount((u8) value);
                            const u32 trailing = include::bit::primitive::BitScan8::trailingZeroCount((u8) value);
                            const u32 significant = include::bit::primitive::BitScan8::significantBitCount((u8) value);

                            if ((leading + significant) != 8) {
                                LOGGER_LOG("❌ value = %u，前导零 %u + 有效位宽 %u 不为 8", value, leading, significant);
                                abort();
                            }
                            if ((value & (1U << (7 - leading))) == 0) {
                                LOGGER_LOG("❌ value = %u，前导零 %u 对应的置位不成立", value, leading);
                                abort();
                            }
                            if ((value & (1U << trailing)) == 0) {
                                LOGGER_LOG("❌ value = %u，尾随零 %u 对应的置位不成立", value, trailing);
                                abort();
                            }
                            if ((value & ((1U << trailing) - 1U)) != 0) {
                                LOGGER_LOG("❌ value = %u，尾随零 %u 之下仍有置位", value, trailing);
                                abort();
                            }
                        }
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testBitScan16() -> void {
                LOGGER_INDENT_BLOCK("BitScan16") {
                    LOGGER_INDENT_BLOCK("leadingZeroCount") {
                        if (include::bit::primitive::BitScan16::leadingZeroCount(0x0001) != 15) {
                            LOGGER_LOG("❌ 0x0001 前导零为 %u，期望 15", include::bit::primitive::BitScan16::leadingZeroCount(0x0001));
                            abort();
                        }
                        if (include::bit::primitive::BitScan16::leadingZeroCount(0x8000) != 0) {
                            LOGGER_LOG("❌ 0x8000 前导零为 %u，期望 0", include::bit::primitive::BitScan16::leadingZeroCount(0x8000));
                            abort();
                        }
                        if (include::bit::primitive::BitScan16::leadingZeroCount(0x00F0) != 8) {
                            LOGGER_LOG("❌ 0x00F0 前导零为 %u，期望 8", include::bit::primitive::BitScan16::leadingZeroCount(0x00F0));
                            abort();
                        }
                        if (include::bit::primitive::BitScan16::leadingZeroCount(0x1234) != 3) {
                            LOGGER_LOG("❌ 0x1234 前导零为 %u，期望 3", include::bit::primitive::BitScan16::leadingZeroCount(0x1234));
                            abort();
                        }
                        if (include::bit::primitive::BitScan16::leadingZeroCount(0xFFFF) != 0) {
                            LOGGER_LOG("❌ 0xFFFF 前导零为 %u，期望 0", include::bit::primitive::BitScan16::leadingZeroCount(0xFFFF));
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("trailingZeroCount") {
                        if (include::bit::primitive::BitScan16::trailingZeroCount(0x0001) != 0) {
                            LOGGER_LOG("❌ 0x0001 尾随零为 %u，期望 0", include::bit::primitive::BitScan16::trailingZeroCount(0x0001));
                            abort();
                        }
                        if (include::bit::primitive::BitScan16::trailingZeroCount(0x8000) != 15) {
                            LOGGER_LOG("❌ 0x8000 尾随零为 %u，期望 15", include::bit::primitive::BitScan16::trailingZeroCount(0x8000));
                            abort();
                        }
                        if (include::bit::primitive::BitScan16::trailingZeroCount(0x00F0) != 4) {
                            LOGGER_LOG("❌ 0x00F0 尾随零为 %u，期望 4", include::bit::primitive::BitScan16::trailingZeroCount(0x00F0));
                            abort();
                        }
                        if (include::bit::primitive::BitScan16::trailingZeroCount(0x1234) != 2) {
                            LOGGER_LOG("❌ 0x1234 尾随零为 %u，期望 2", include::bit::primitive::BitScan16::trailingZeroCount(0x1234));
                            abort();
                        }
                        if (include::bit::primitive::BitScan16::trailingZeroCount(0xFFFF) != 0) {
                            LOGGER_LOG("❌ 0xFFFF 尾随零为 %u，期望 0", include::bit::primitive::BitScan16::trailingZeroCount(0xFFFF));
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("significantBitCount") {
                        if (include::bit::primitive::BitScan16::significantBitCount(0x0001) != 1) {
                            LOGGER_LOG("❌ 0x0001 有效位宽为 %u，期望 1", include::bit::primitive::BitScan16::significantBitCount(0x0001));
                            abort();
                        }
                        if (include::bit::primitive::BitScan16::significantBitCount(0x8000) != 16) {
                            LOGGER_LOG("❌ 0x8000 有效位宽为 %u，期望 16", include::bit::primitive::BitScan16::significantBitCount(0x8000));
                            abort();
                        }
                        if (include::bit::primitive::BitScan16::significantBitCount(0x00F0) != 8) {
                            LOGGER_LOG("❌ 0x00F0 有效位宽为 %u，期望 8", include::bit::primitive::BitScan16::significantBitCount(0x00F0));
                            abort();
                        }
                        if (include::bit::primitive::BitScan16::significantBitCount(0x1234) != 13) {
                            LOGGER_LOG("❌ 0x1234 有效位宽为 %u，期望 13", include::bit::primitive::BitScan16::significantBitCount(0x1234));
                            abort();
                        }
                        if (include::bit::primitive::BitScan16::significantBitCount(0xFFFF) != 16) {
                            LOGGER_LOG("❌ 0xFFFF 有效位宽为 %u，期望 16", include::bit::primitive::BitScan16::significantBitCount(0xFFFF));
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("highestSetBitIndex") {
                        if (include::bit::primitive::BitScan16::highestSetBitIndex(0x0001) != 0) {
                            LOGGER_LOG("❌ 0x0001 最高置位位号为 %u，期望 0", include::bit::primitive::BitScan16::highestSetBitIndex(0x0001));
                            abort();
                        }
                        if (include::bit::primitive::BitScan16::highestSetBitIndex(0x8000) != 15) {
                            LOGGER_LOG("❌ 0x8000 最高置位位号为 %u，期望 15", include::bit::primitive::BitScan16::highestSetBitIndex(0x8000));
                            abort();
                        }
                        if (include::bit::primitive::BitScan16::highestSetBitIndex(0x00F0) != 7) {
                            LOGGER_LOG("❌ 0x00F0 最高置位位号为 %u，期望 7", include::bit::primitive::BitScan16::highestSetBitIndex(0x00F0));
                            abort();
                        }
                        if (include::bit::primitive::BitScan16::highestSetBitIndex(0x1234) != 12) {
                            LOGGER_LOG("❌ 0x1234 最高置位位号为 %u，期望 12", include::bit::primitive::BitScan16::highestSetBitIndex(0x1234));
                            abort();
                        }
                        if (include::bit::primitive::BitScan16::highestSetBitIndex(0xFFFF) != 15) {
                            LOGGER_LOG("❌ 0xFFFF 最高置位位号为 %u，期望 15", include::bit::primitive::BitScan16::highestSetBitIndex(0xFFFF));
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("lowestSetBitIndex") {
                        if (include::bit::primitive::BitScan16::lowestSetBitIndex(0x0001) != 0) {
                            LOGGER_LOG("❌ 0x0001 最低置位位号为 %u，期望 0", include::bit::primitive::BitScan16::lowestSetBitIndex(0x0001));
                            abort();
                        }
                        if (include::bit::primitive::BitScan16::lowestSetBitIndex(0x8000) != 15) {
                            LOGGER_LOG("❌ 0x8000 最低置位位号为 %u，期望 15", include::bit::primitive::BitScan16::lowestSetBitIndex(0x8000));
                            abort();
                        }
                        if (include::bit::primitive::BitScan16::lowestSetBitIndex(0x00F0) != 4) {
                            LOGGER_LOG("❌ 0x00F0 最低置位位号为 %u，期望 4", include::bit::primitive::BitScan16::lowestSetBitIndex(0x00F0));
                            abort();
                        }
                        if (include::bit::primitive::BitScan16::lowestSetBitIndex(0x1234) != 2) {
                            LOGGER_LOG("❌ 0x1234 最低置位位号为 %u，期望 2", include::bit::primitive::BitScan16::lowestSetBitIndex(0x1234));
                            abort();
                        }
                        if (include::bit::primitive::BitScan16::lowestSetBitIndex(0xFFFF) != 0) {
                            LOGGER_LOG("❌ 0xFFFF 最低置位位号为 %u，期望 0", include::bit::primitive::BitScan16::lowestSetBitIndex(0xFFFF));
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("全范围校验") {
                        for (u32 value = 1; value <= 0xFFFF; ++value) {
                            const u32 leading = include::bit::primitive::BitScan16::leadingZeroCount((u16) value);
                            const u32 trailing = include::bit::primitive::BitScan16::trailingZeroCount((u16) value);
                            const u32 significant = include::bit::primitive::BitScan16::significantBitCount((u16) value);

                            if ((leading + significant) != 16) {
                                LOGGER_LOG("❌ value = %u，前导零 %u + 有效位宽 %u 不为 16", value, leading, significant);
                                abort();
                            }
                            if ((value & (1U << (15 - leading))) == 0) {
                                LOGGER_LOG("❌ value = %u，前导零 %u 对应的置位不成立", value, leading);
                                abort();
                            }
                            if ((value & (1U << trailing)) == 0) {
                                LOGGER_LOG("❌ value = %u，尾随零 %u 对应的置位不成立", value, trailing);
                                abort();
                            }
                            if ((value & ((1U << trailing) - 1U)) != 0) {
                                LOGGER_LOG("❌ value = %u，尾随零 %u 之下仍有置位", value, trailing);
                                abort();
                            }
                        }
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testBitScan32() -> void {
                LOGGER_INDENT_BLOCK("BitScan32") {
                    LOGGER_INDENT_BLOCK("leadingZeroCount") {
                        if (include::bit::primitive::BitScan32::leadingZeroCount(0x00000001U) != 31) {
                            LOGGER_LOG("❌ 0x00000001 前导零为 %u，期望 31", include::bit::primitive::BitScan32::leadingZeroCount(0x00000001U));
                            abort();
                        }
                        if (include::bit::primitive::BitScan32::leadingZeroCount(0x80000000U) != 0) {
                            LOGGER_LOG("❌ 0x80000000 前导零为 %u，期望 0", include::bit::primitive::BitScan32::leadingZeroCount(0x80000000U));
                            abort();
                        }
                        if (include::bit::primitive::BitScan32::leadingZeroCount(0x00010000U) != 15) {
                            LOGGER_LOG("❌ 0x00010000 前导零为 %u，期望 15", include::bit::primitive::BitScan32::leadingZeroCount(0x00010000U));
                            abort();
                        }
                        if (include::bit::primitive::BitScan32::leadingZeroCount(0x00000053U) != 25) {
                            LOGGER_LOG("❌ 0x00000053 前导零为 %u，期望 25", include::bit::primitive::BitScan32::leadingZeroCount(0x00000053U));
                            abort();
                        }
                        if (include::bit::primitive::BitScan32::leadingZeroCount(0xFFFFFFFFU) != 0) {
                            LOGGER_LOG("❌ 0xFFFFFFFF 前导零为 %u，期望 0", include::bit::primitive::BitScan32::leadingZeroCount(0xFFFFFFFFU));
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("trailingZeroCount") {
                        if (include::bit::primitive::BitScan32::trailingZeroCount(0x00000001U) != 0) {
                            LOGGER_LOG("❌ 0x00000001 尾随零为 %u，期望 0", include::bit::primitive::BitScan32::trailingZeroCount(0x00000001U));
                            abort();
                        }
                        if (include::bit::primitive::BitScan32::trailingZeroCount(0x80000000U) != 31) {
                            LOGGER_LOG("❌ 0x80000000 尾随零为 %u，期望 31", include::bit::primitive::BitScan32::trailingZeroCount(0x80000000U));
                            abort();
                        }
                        if (include::bit::primitive::BitScan32::trailingZeroCount(0x00010000U) != 16) {
                            LOGGER_LOG("❌ 0x00010000 尾随零为 %u，期望 16", include::bit::primitive::BitScan32::trailingZeroCount(0x00010000U));
                            abort();
                        }
                        if (include::bit::primitive::BitScan32::trailingZeroCount(0x00000053U) != 0) {
                            LOGGER_LOG("❌ 0x00000053 尾随零为 %u，期望 0", include::bit::primitive::BitScan32::trailingZeroCount(0x00000053U));
                            abort();
                        }
                        if (include::bit::primitive::BitScan32::trailingZeroCount(0xFFFFFFFFU) != 0) {
                            LOGGER_LOG("❌ 0xFFFFFFFF 尾随零为 %u，期望 0", include::bit::primitive::BitScan32::trailingZeroCount(0xFFFFFFFFU));
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("significantBitCount") {
                        if (include::bit::primitive::BitScan32::significantBitCount(0x00000001U) != 1) {
                            LOGGER_LOG("❌ 0x00000001 有效位宽为 %u，期望 1", include::bit::primitive::BitScan32::significantBitCount(0x00000001U));
                            abort();
                        }
                        if (include::bit::primitive::BitScan32::significantBitCount(0x80000000U) != 32) {
                            LOGGER_LOG("❌ 0x80000000 有效位宽为 %u，期望 32", include::bit::primitive::BitScan32::significantBitCount(0x80000000U));
                            abort();
                        }
                        if (include::bit::primitive::BitScan32::significantBitCount(0x00010000U) != 17) {
                            LOGGER_LOG("❌ 0x00010000 有效位宽为 %u，期望 17", include::bit::primitive::BitScan32::significantBitCount(0x00010000U));
                            abort();
                        }
                        if (include::bit::primitive::BitScan32::significantBitCount(0x00000053U) != 7) {
                            LOGGER_LOG("❌ 0x00000053 有效位宽为 %u，期望 7", include::bit::primitive::BitScan32::significantBitCount(0x00000053U));
                            abort();
                        }
                        if (include::bit::primitive::BitScan32::significantBitCount(0xFFFFFFFFU) != 32) {
                            LOGGER_LOG("❌ 0xFFFFFFFF 有效位宽为 %u，期望 32", include::bit::primitive::BitScan32::significantBitCount(0xFFFFFFFFU));
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("highestSetBitIndex") {
                        if (include::bit::primitive::BitScan32::highestSetBitIndex(0x00000001U) != 0) {
                            LOGGER_LOG("❌ 0x00000001 最高置位位号为 %u，期望 0", include::bit::primitive::BitScan32::highestSetBitIndex(0x00000001U));
                            abort();
                        }
                        if (include::bit::primitive::BitScan32::highestSetBitIndex(0x80000000U) != 31) {
                            LOGGER_LOG("❌ 0x80000000 最高置位位号为 %u，期望 31", include::bit::primitive::BitScan32::highestSetBitIndex(0x80000000U));
                            abort();
                        }
                        if (include::bit::primitive::BitScan32::highestSetBitIndex(0x00010000U) != 16) {
                            LOGGER_LOG("❌ 0x00010000 最高置位位号为 %u，期望 16", include::bit::primitive::BitScan32::highestSetBitIndex(0x00010000U));
                            abort();
                        }
                        if (include::bit::primitive::BitScan32::highestSetBitIndex(0x00000053U) != 6) {
                            LOGGER_LOG("❌ 0x00000053 最高置位位号为 %u，期望 6", include::bit::primitive::BitScan32::highestSetBitIndex(0x00000053U));
                            abort();
                        }
                        if (include::bit::primitive::BitScan32::highestSetBitIndex(0xFFFFFFFFU) != 31) {
                            LOGGER_LOG("❌ 0xFFFFFFFF 最高置位位号为 %u，期望 31", include::bit::primitive::BitScan32::highestSetBitIndex(0xFFFFFFFFU));
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("lowestSetBitIndex") {
                        if (include::bit::primitive::BitScan32::lowestSetBitIndex(0x00000001U) != 0) {
                            LOGGER_LOG("❌ 0x00000001 最低置位位号为 %u，期望 0", include::bit::primitive::BitScan32::lowestSetBitIndex(0x00000001U));
                            abort();
                        }
                        if (include::bit::primitive::BitScan32::lowestSetBitIndex(0x80000000U) != 31) {
                            LOGGER_LOG("❌ 0x80000000 最低置位位号为 %u，期望 31", include::bit::primitive::BitScan32::lowestSetBitIndex(0x80000000U));
                            abort();
                        }
                        if (include::bit::primitive::BitScan32::lowestSetBitIndex(0x00010000U) != 16) {
                            LOGGER_LOG("❌ 0x00010000 最低置位位号为 %u，期望 16", include::bit::primitive::BitScan32::lowestSetBitIndex(0x00010000U));
                            abort();
                        }
                        if (include::bit::primitive::BitScan32::lowestSetBitIndex(0x00000053U) != 0) {
                            LOGGER_LOG("❌ 0x00000053 最低置位位号为 %u，期望 0", include::bit::primitive::BitScan32::lowestSetBitIndex(0x00000053U));
                            abort();
                        }
                        if (include::bit::primitive::BitScan32::lowestSetBitIndex(0xFFFFFFFFU) != 0) {
                            LOGGER_LOG("❌ 0xFFFFFFFF 最低置位位号为 %u，期望 0", include::bit::primitive::BitScan32::lowestSetBitIndex(0xFFFFFFFFU));
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testBitScan64() -> void {
                LOGGER_INDENT_BLOCK("BitScan64") {
                    LOGGER_INDENT_BLOCK("leadingZeroCount") {
                        if (include::bit::primitive::BitScan64::leadingZeroCount(0x0000000000000001ULL) != 63) {
                            LOGGER_LOG("❌ 0x0000000000000001 前导零为 %u，期望 63", include::bit::primitive::BitScan64::leadingZeroCount(0x0000000000000001ULL));
                            abort();
                        }
                        if (include::bit::primitive::BitScan64::leadingZeroCount(0x8000000000000000ULL) != 0) {
                            LOGGER_LOG("❌ 0x8000000000000000 前导零为 %u，期望 0", include::bit::primitive::BitScan64::leadingZeroCount(0x8000000000000000ULL));
                            abort();
                        }
                        if (include::bit::primitive::BitScan64::leadingZeroCount(0x0000000100000000ULL) != 31) {
                            LOGGER_LOG("❌ 0x0000000100000000 前导零为 %u，期望 31", include::bit::primitive::BitScan64::leadingZeroCount(0x0000000100000000ULL));
                            abort();
                        }
                        if (include::bit::primitive::BitScan64::leadingZeroCount(0x0000000000000053ULL) != 57) {
                            LOGGER_LOG("❌ 0x0000000000000053 前导零为 %u，期望 57", include::bit::primitive::BitScan64::leadingZeroCount(0x0000000000000053ULL));
                            abort();
                        }
                        if (include::bit::primitive::BitScan64::leadingZeroCount(0xFFFFFFFFFFFFFFFFULL) != 0) {
                            LOGGER_LOG("❌ 0xFFFFFFFFFFFFFFFF 前导零为 %u，期望 0", include::bit::primitive::BitScan64::leadingZeroCount(0xFFFFFFFFFFFFFFFFULL));
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("trailingZeroCount") {
                        if (include::bit::primitive::BitScan64::trailingZeroCount(0x0000000000000001ULL) != 0) {
                            LOGGER_LOG("❌ 0x0000000000000001 尾随零为 %u，期望 0", include::bit::primitive::BitScan64::trailingZeroCount(0x0000000000000001ULL));
                            abort();
                        }
                        if (include::bit::primitive::BitScan64::trailingZeroCount(0x8000000000000000ULL) != 63) {
                            LOGGER_LOG("❌ 0x8000000000000000 尾随零为 %u，期望 63", include::bit::primitive::BitScan64::trailingZeroCount(0x8000000000000000ULL));
                            abort();
                        }
                        if (include::bit::primitive::BitScan64::trailingZeroCount(0x0000000100000000ULL) != 32) {
                            LOGGER_LOG("❌ 0x0000000100000000 尾随零为 %u，期望 32", include::bit::primitive::BitScan64::trailingZeroCount(0x0000000100000000ULL));
                            abort();
                        }
                        if (include::bit::primitive::BitScan64::trailingZeroCount(0x0000000000000053ULL) != 0) {
                            LOGGER_LOG("❌ 0x0000000000000053 尾随零为 %u，期望 0", include::bit::primitive::BitScan64::trailingZeroCount(0x0000000000000053ULL));
                            abort();
                        }
                        if (include::bit::primitive::BitScan64::trailingZeroCount(0xFFFFFFFFFFFFFFFFULL) != 0) {
                            LOGGER_LOG("❌ 0xFFFFFFFFFFFFFFFF 尾随零为 %u，期望 0", include::bit::primitive::BitScan64::trailingZeroCount(0xFFFFFFFFFFFFFFFFULL));
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("significantBitCount") {
                        if (include::bit::primitive::BitScan64::significantBitCount(0x0000000000000001ULL) != 1) {
                            LOGGER_LOG("❌ 0x0000000000000001 有效位宽为 %u，期望 1", include::bit::primitive::BitScan64::significantBitCount(0x0000000000000001ULL));
                            abort();
                        }
                        if (include::bit::primitive::BitScan64::significantBitCount(0x8000000000000000ULL) != 64) {
                            LOGGER_LOG("❌ 0x8000000000000000 有效位宽为 %u，期望 64", include::bit::primitive::BitScan64::significantBitCount(0x8000000000000000ULL));
                            abort();
                        }
                        if (include::bit::primitive::BitScan64::significantBitCount(0x0000000100000000ULL) != 33) {
                            LOGGER_LOG("❌ 0x0000000100000000 有效位宽为 %u，期望 33", include::bit::primitive::BitScan64::significantBitCount(0x0000000100000000ULL));
                            abort();
                        }
                        if (include::bit::primitive::BitScan64::significantBitCount(0x0000000000000053ULL) != 7) {
                            LOGGER_LOG("❌ 0x0000000000000053 有效位宽为 %u，期望 7", include::bit::primitive::BitScan64::significantBitCount(0x0000000000000053ULL));
                            abort();
                        }
                        if (include::bit::primitive::BitScan64::significantBitCount(0xFFFFFFFFFFFFFFFFULL) != 64) {
                            LOGGER_LOG("❌ 0xFFFFFFFFFFFFFFFF 有效位宽为 %u，期望 64", include::bit::primitive::BitScan64::significantBitCount(0xFFFFFFFFFFFFFFFFULL));
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("highestSetBitIndex") {
                        if (include::bit::primitive::BitScan64::highestSetBitIndex(0x0000000000000001ULL) != 0) {
                            LOGGER_LOG("❌ 0x0000000000000001 最高置位位号为 %u，期望 0", include::bit::primitive::BitScan64::highestSetBitIndex(0x0000000000000001ULL));
                            abort();
                        }
                        if (include::bit::primitive::BitScan64::highestSetBitIndex(0x8000000000000000ULL) != 63) {
                            LOGGER_LOG("❌ 0x8000000000000000 最高置位位号为 %u，期望 63", include::bit::primitive::BitScan64::highestSetBitIndex(0x8000000000000000ULL));
                            abort();
                        }
                        if (include::bit::primitive::BitScan64::highestSetBitIndex(0x0000000100000000ULL) != 32) {
                            LOGGER_LOG("❌ 0x0000000100000000 最高置位位号为 %u，期望 32", include::bit::primitive::BitScan64::highestSetBitIndex(0x0000000100000000ULL));
                            abort();
                        }
                        if (include::bit::primitive::BitScan64::highestSetBitIndex(0x0000000000000053ULL) != 6) {
                            LOGGER_LOG("❌ 0x0000000000000053 最高置位位号为 %u，期望 6", include::bit::primitive::BitScan64::highestSetBitIndex(0x0000000000000053ULL));
                            abort();
                        }
                        if (include::bit::primitive::BitScan64::highestSetBitIndex(0xFFFFFFFFFFFFFFFFULL) != 63) {
                            LOGGER_LOG("❌ 0xFFFFFFFFFFFFFFFF 最高置位位号为 %u，期望 63", include::bit::primitive::BitScan64::highestSetBitIndex(0xFFFFFFFFFFFFFFFFULL));
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("lowestSetBitIndex") {
                        if (include::bit::primitive::BitScan64::lowestSetBitIndex(0x0000000000000001ULL) != 0) {
                            LOGGER_LOG("❌ 0x0000000000000001 最低置位位号为 %u，期望 0", include::bit::primitive::BitScan64::lowestSetBitIndex(0x0000000000000001ULL));
                            abort();
                        }
                        if (include::bit::primitive::BitScan64::lowestSetBitIndex(0x8000000000000000ULL) != 63) {
                            LOGGER_LOG("❌ 0x8000000000000000 最低置位位号为 %u，期望 63", include::bit::primitive::BitScan64::lowestSetBitIndex(0x8000000000000000ULL));
                            abort();
                        }
                        if (include::bit::primitive::BitScan64::lowestSetBitIndex(0x0000000100000000ULL) != 32) {
                            LOGGER_LOG("❌ 0x0000000100000000 最低置位位号为 %u，期望 32", include::bit::primitive::BitScan64::lowestSetBitIndex(0x0000000100000000ULL));
                            abort();
                        }
                        if (include::bit::primitive::BitScan64::lowestSetBitIndex(0x0000000000000053ULL) != 0) {
                            LOGGER_LOG("❌ 0x0000000000000053 最低置位位号为 %u，期望 0", include::bit::primitive::BitScan64::lowestSetBitIndex(0x0000000000000053ULL));
                            abort();
                        }
                        if (include::bit::primitive::BitScan64::lowestSetBitIndex(0xFFFFFFFFFFFFFFFFULL) != 0) {
                            LOGGER_LOG("❌ 0xFFFFFFFFFFFFFFFF 最低置位位号为 %u，期望 0", include::bit::primitive::BitScan64::lowestSetBitIndex(0xFFFFFFFFFFFFFFFFULL));
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
        }
    }


    namespace BitScan {
        auto test() -> void {
            LOGGER_INDENT_BLOCK("BitScan 测试") {
                Internal::testBitScan8();
                Internal::testBitScan16();
                Internal::testBitScan32();
                Internal::testBitScan64();
            }
        }
    }
}