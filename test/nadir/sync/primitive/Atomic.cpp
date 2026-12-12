#include "../../../../include/nadir/sync/primitive/Atomic.hpp"
#include "../../../../common/CommonLogger.hpp"

#include <stdlib.h>

namespace Nadir::test::sync::primitive {
    namespace {
        namespace Internal {
            auto testAtomic8() -> void {
                LOGGER_INDENT_BLOCK("Atomic8") {
                    LOGGER_INDENT_BLOCK("get") {
                        include::sync::primitive::Atomic8 value(0x12);

                        if (value.get() != 0x12) {
                            LOGGER_LOG("❌ 初始值为 %u，期望 0x12", value.get());
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("set") {
                        include::sync::primitive::Atomic8 value(0x00);
                        value.set(0x34);

                        if (value.get() != 0x34) {
                            LOGGER_LOG("❌ set 之后值为 %u，期望 0x34", value.get());
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("setret") {
                        include::sync::primitive::Atomic8 value(0x12);
                        const u8 previous = value.setret(0x34);

                        if (previous != 0x12) {
                            LOGGER_LOG("❌ setret 返回 %u，期望 0x12", previous);
                            abort();
                        }
                        if (value.get() != 0x34) {
                            LOGGER_LOG("❌ setret 之后值为 %u，期望 0x34", value.get());
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("tryset") {
                        include::sync::primitive::Atomic8 value(0x12);

                        if (!value.tryset(0x34, 0x12)) {
                            LOGGER_LOG("❌ 假设匹配时返回 false");
                            abort();
                        }
                        if (value.get() != 0x34) {
                            LOGGER_LOG("❌ 成功之后值为 %u，期望 0x34", value.get());
                            abort();
                        }
                        if (value.tryset(0x56, 0x12)) {
                            LOGGER_LOG("❌ 假设不匹配时返回 true");
                            abort();
                        }
                        if (value.get() != 0x34) {
                            LOGGER_LOG("❌ 失败之后值为 %u，期望 0x34", value.get());
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("trysetret") {
                        include::sync::primitive::Atomic8 value(0x12);

                        const u8 observed1 = value.trysetret(0x34, 0x12);
                        if (observed1 != 0x12) {
                            LOGGER_LOG("❌ 匹配时返回 %u，期望 0x12", observed1);
                            abort();
                        }
                        if (value.get() != 0x34) {
                            LOGGER_LOG("❌ 匹配之后值为 %u，期望 0x34", value.get());
                            abort();
                        }

                        const u8 observed2 = value.trysetret(0x56, 0x12);
                        if (observed2 != 0x34) {
                            LOGGER_LOG("❌ 不匹配时返回 %u，期望 0x34", observed2);
                            abort();
                        }
                        if (value.get() != 0x34) {
                            LOGGER_LOG("❌ 不匹配之后值为 %u，期望 0x34", value.get());
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("add") {
                        include::sync::primitive::Atomic8 value(10);
                        value.add(5);

                        if (value.get() != 15) {
                            LOGGER_LOG("❌ add 之后值为 %u，期望 15", value.get());
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("addret") {
                        include::sync::primitive::Atomic8 value(10);
                        const u8 previous = value.addret(5);

                        if (previous != 10) {
                            LOGGER_LOG("❌ addret 返回 %u，期望 10", previous);
                            abort();
                        }
                        if (value.get() != 15) {
                            LOGGER_LOG("❌ addret 之后值为 %u，期望 15", value.get());
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("sub") {
                        include::sync::primitive::Atomic8 value(15);
                        value.sub(5);

                        if (value.get() != 10) {
                            LOGGER_LOG("❌ sub 之后值为 %u，期望 10", value.get());
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("subret") {
                        include::sync::primitive::Atomic8 value(15);
                        const u8 previous = value.subret(5);

                        if (previous != 15) {
                            LOGGER_LOG("❌ subret 返回 %u，期望 15", previous);
                            abort();
                        }
                        if (value.get() != 10) {
                            LOGGER_LOG("❌ subret 之后值为 %u，期望 10", value.get());
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("andop") {
                        include::sync::primitive::Atomic8 value(0xFF);
                        value.andop(0x0F);

                        if (value.get() != 0x0F) {
                            LOGGER_LOG("❌ andop 之后值为 %u，期望 0x0F", value.get());
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("andret") {
                        include::sync::primitive::Atomic8 value(0xFF);
                        const u8 previous = value.andret(0x0F);

                        if (previous != 0xFF) {
                            LOGGER_LOG("❌ andret 返回 %u，期望 0xFF", previous);
                            abort();
                        }
                        if (value.get() != 0x0F) {
                            LOGGER_LOG("❌ andret 之后值为 %u，期望 0x0F", value.get());
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("orop") {
                        include::sync::primitive::Atomic8 value(0xF0);
                        value.orop(0x0F);

                        if (value.get() != 0xFF) {
                            LOGGER_LOG("❌ orop 之后值为 %u，期望 0xFF", value.get());
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("orret") {
                        include::sync::primitive::Atomic8 value(0xF0);
                        const u8 previous = value.orret(0x0F);

                        if (previous != 0xF0) {
                            LOGGER_LOG("❌ orret 返回 %u，期望 0xF0", previous);
                            abort();
                        }
                        if (value.get() != 0xFF) {
                            LOGGER_LOG("❌ orret 之后值为 %u，期望 0xFF", value.get());
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("xorop") {
                        include::sync::primitive::Atomic8 value(0xFF);
                        value.xorop(0x0F);

                        if (value.get() != 0xF0) {
                            LOGGER_LOG("❌ xorop 之后值为 %u，期望 0xF0", value.get());
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("xorret") {
                        include::sync::primitive::Atomic8 value(0xFF);
                        const u8 previous = value.xorret(0x0F);

                        if (previous != 0xFF) {
                            LOGGER_LOG("❌ xorret 返回 %u，期望 0xFF", previous);
                            abort();
                        }
                        if (value.get() != 0xF0) {
                            LOGGER_LOG("❌ xorret 之后值为 %u，期望 0xF0", value.get());
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testAtomic16() -> void {
                LOGGER_INDENT_BLOCK("Atomic16") {
                    LOGGER_INDENT_BLOCK("get") {
                        include::sync::primitive::Atomic16 value(0x1234);

                        if (value.get() != 0x1234) {
                            LOGGER_LOG("❌ 初始值为 %u，期望 0x1234", value.get());
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("set") {
                        include::sync::primitive::Atomic16 value(0x0000);
                        value.set(0x5678);

                        if (value.get() != 0x5678) {
                            LOGGER_LOG("❌ set 之后值为 %u，期望 0x5678", value.get());
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("setret") {
                        include::sync::primitive::Atomic16 value(0x1234);
                        const u16 previous = value.setret(0x5678);

                        if (previous != 0x1234) {
                            LOGGER_LOG("❌ setret 返回 %u，期望 0x1234", previous);
                            abort();
                        }
                        if (value.get() != 0x5678) {
                            LOGGER_LOG("❌ setret 之后值为 %u，期望 0x5678", value.get());
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("tryset") {
                        include::sync::primitive::Atomic16 value(0x1234);

                        if (!value.tryset(0x5678, 0x1234)) {
                            LOGGER_LOG("❌ 假设匹配时返回 false");
                            abort();
                        }
                        if (value.get() != 0x5678) {
                            LOGGER_LOG("❌ 成功之后值为 %u，期望 0x5678", value.get());
                            abort();
                        }
                        if (value.tryset(0x9ABC, 0x1234)) {
                            LOGGER_LOG("❌ 假设不匹配时返回 true");
                            abort();
                        }
                        if (value.get() != 0x5678) {
                            LOGGER_LOG("❌ 失败之后值为 %u，期望 0x5678", value.get());
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("trysetret") {
                        include::sync::primitive::Atomic16 value(0x1234);

                        const u16 observed1 = value.trysetret(0x5678, 0x1234);
                        if (observed1 != 0x1234) {
                            LOGGER_LOG("❌ 匹配时返回 %u，期望 0x1234", observed1);
                            abort();
                        }
                        if (value.get() != 0x5678) {
                            LOGGER_LOG("❌ 匹配之后值为 %u，期望 0x5678", value.get());
                            abort();
                        }

                        const u16 observed2 = value.trysetret(0x9ABC, 0x1234);
                        if (observed2 != 0x5678) {
                            LOGGER_LOG("❌ 不匹配时返回 %u，期望 0x5678", observed2);
                            abort();
                        }
                        if (value.get() != 0x5678) {
                            LOGGER_LOG("❌ 不匹配之后值为 %u，期望 0x5678", value.get());
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("add") {
                        include::sync::primitive::Atomic16 value(10);
                        value.add(5);

                        if (value.get() != 15) {
                            LOGGER_LOG("❌ add 之后值为 %u，期望 15", value.get());
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("addret") {
                        include::sync::primitive::Atomic16 value(10);
                        const u16 previous = value.addret(5);

                        if (previous != 10) {
                            LOGGER_LOG("❌ addret 返回 %u，期望 10", previous);
                            abort();
                        }
                        if (value.get() != 15) {
                            LOGGER_LOG("❌ addret 之后值为 %u，期望 15", value.get());
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("sub") {
                        include::sync::primitive::Atomic16 value(15);
                        value.sub(5);

                        if (value.get() != 10) {
                            LOGGER_LOG("❌ sub 之后值为 %u，期望 10", value.get());
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("subret") {
                        include::sync::primitive::Atomic16 value(15);
                        const u16 previous = value.subret(5);

                        if (previous != 15) {
                            LOGGER_LOG("❌ subret 返回 %u，期望 15", previous);
                            abort();
                        }
                        if (value.get() != 10) {
                            LOGGER_LOG("❌ subret 之后值为 %u，期望 10", value.get());
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("andop") {
                        include::sync::primitive::Atomic16 value(0xFFFF);
                        value.andop(0x00FF);

                        if (value.get() != 0x00FF) {
                            LOGGER_LOG("❌ andop 之后值为 %u，期望 0x00FF", value.get());
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("andret") {
                        include::sync::primitive::Atomic16 value(0xFFFF);
                        const u16 previous = value.andret(0x00FF);

                        if (previous != 0xFFFF) {
                            LOGGER_LOG("❌ andret 返回 %u，期望 0xFFFF", previous);
                            abort();
                        }
                        if (value.get() != 0x00FF) {
                            LOGGER_LOG("❌ andret 之后值为 %u，期望 0x00FF", value.get());
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("orop") {
                        include::sync::primitive::Atomic16 value(0xFF00);
                        value.orop(0x00FF);

                        if (value.get() != 0xFFFF) {
                            LOGGER_LOG("❌ orop 之后值为 %u，期望 0xFFFF", value.get());
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("orret") {
                        include::sync::primitive::Atomic16 value(0xFF00);
                        const u16 previous = value.orret(0x00FF);

                        if (previous != 0xFF00) {
                            LOGGER_LOG("❌ orret 返回 %u，期望 0xFF00", previous);
                            abort();
                        }
                        if (value.get() != 0xFFFF) {
                            LOGGER_LOG("❌ orret 之后值为 %u，期望 0xFFFF", value.get());
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("xorop") {
                        include::sync::primitive::Atomic16 value(0xFFFF);
                        value.xorop(0x00FF);

                        if (value.get() != 0xFF00) {
                            LOGGER_LOG("❌ xorop 之后值为 %u，期望 0xFF00", value.get());
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("xorret") {
                        include::sync::primitive::Atomic16 value(0xFFFF);
                        const u16 previous = value.xorret(0x00FF);

                        if (previous != 0xFFFF) {
                            LOGGER_LOG("❌ xorret 返回 %u，期望 0xFFFF", previous);
                            abort();
                        }
                        if (value.get() != 0xFF00) {
                            LOGGER_LOG("❌ xorret 之后值为 %u，期望 0xFF00", value.get());
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testAtomic32() -> void {
                LOGGER_INDENT_BLOCK("Atomic32") {
                    LOGGER_INDENT_BLOCK("get") {
                        include::sync::primitive::Atomic32 value(0x12345678u);

                        if (value.get() != 0x12345678u) {
                            LOGGER_LOG("❌ 初始值为 %u，期望 0x12345678", value.get());
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("set") {
                        include::sync::primitive::Atomic32 value(0x00000000u);
                        value.set(0x90ABCDEFu);

                        if (value.get() != 0x90ABCDEFu) {
                            LOGGER_LOG("❌ set 之后值为 %u，期望 0x90ABCDEF", value.get());
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("setret") {
                        include::sync::primitive::Atomic32 value(0x12345678u);
                        const u32 previous = value.setret(0x90ABCDEFu);

                        if (previous != 0x12345678u) {
                            LOGGER_LOG("❌ setret 返回 %u，期望 0x12345678", previous);
                            abort();
                        }
                        if (value.get() != 0x90ABCDEFu) {
                            LOGGER_LOG("❌ setret 之后值为 %u，期望 0x90ABCDEF", value.get());
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("tryset") {
                        include::sync::primitive::Atomic32 value(0x12345678u);

                        if (!value.tryset(0x90ABCDEFu, 0x12345678u)) {
                            LOGGER_LOG("❌ 假设匹配时返回 false");
                            abort();
                        }
                        if (value.get() != 0x90ABCDEFu) {
                            LOGGER_LOG("❌ 成功之后值为 %u，期望 0x90ABCDEF", value.get());
                            abort();
                        }
                        if (value.tryset(0x11111111u, 0x12345678u)) {
                            LOGGER_LOG("❌ 假设不匹配时返回 true");
                            abort();
                        }
                        if (value.get() != 0x90ABCDEFu) {
                            LOGGER_LOG("❌ 失败之后值为 %u，期望 0x90ABCDEF", value.get());
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("trysetret") {
                        include::sync::primitive::Atomic32 value(0x12345678u);

                        const u32 observed1 = value.trysetret(0x90ABCDEFu, 0x12345678u);
                        if (observed1 != 0x12345678u) {
                            LOGGER_LOG("❌ 匹配时返回 %u，期望 0x12345678", observed1);
                            abort();
                        }
                        if (value.get() != 0x90ABCDEFu) {
                            LOGGER_LOG("❌ 匹配之后值为 %u，期望 0x90ABCDEF", value.get());
                            abort();
                        }

                        const u32 observed2 = value.trysetret(0x11111111u, 0x12345678u);
                        if (observed2 != 0x90ABCDEFu) {
                            LOGGER_LOG("❌ 不匹配时返回 %u，期望 0x90ABCDEF", observed2);
                            abort();
                        }
                        if (value.get() != 0x90ABCDEFu) {
                            LOGGER_LOG("❌ 不匹配之后值为 %u，期望 0x90ABCDEF", value.get());
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("add") {
                        include::sync::primitive::Atomic32 value(10u);
                        value.add(5u);

                        if (value.get() != 15u) {
                            LOGGER_LOG("❌ add 之后值为 %u，期望 15", value.get());
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("addret") {
                        include::sync::primitive::Atomic32 value(10u);
                        const u32 previous = value.addret(5u);

                        if (previous != 10u) {
                            LOGGER_LOG("❌ addret 返回 %u，期望 10", previous);
                            abort();
                        }
                        if (value.get() != 15u) {
                            LOGGER_LOG("❌ addret 之后值为 %u，期望 15", value.get());
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("sub") {
                        include::sync::primitive::Atomic32 value(15u);
                        value.sub(5u);

                        if (value.get() != 10u) {
                            LOGGER_LOG("❌ sub 之后值为 %u，期望 10", value.get());
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("subret") {
                        include::sync::primitive::Atomic32 value(15u);
                        const u32 previous = value.subret(5u);

                        if (previous != 15u) {
                            LOGGER_LOG("❌ subret 返回 %u，期望 15", previous);
                            abort();
                        }
                        if (value.get() != 10u) {
                            LOGGER_LOG("❌ subret 之后值为 %u，期望 10", value.get());
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("andop") {
                        include::sync::primitive::Atomic32 value(0xFFFFFFFFu);
                        value.andop(0x0000FFFFu);

                        if (value.get() != 0x0000FFFFu) {
                            LOGGER_LOG("❌ andop 之后值为 %u，期望 0x0000FFFF", value.get());
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("andret") {
                        include::sync::primitive::Atomic32 value(0xFFFFFFFFu);
                        const u32 previous = value.andret(0x0000FFFFu);

                        if (previous != 0xFFFFFFFFu) {
                            LOGGER_LOG("❌ andret 返回 %u，期望 0xFFFFFFFF", previous);
                            abort();
                        }
                        if (value.get() != 0x0000FFFFu) {
                            LOGGER_LOG("❌ andret 之后值为 %u，期望 0x0000FFFF", value.get());
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("orop") {
                        include::sync::primitive::Atomic32 value(0xFFFF0000u);
                        value.orop(0x0000FFFFu);

                        if (value.get() != 0xFFFFFFFFu) {
                            LOGGER_LOG("❌ orop 之后值为 %u，期望 0xFFFFFFFF", value.get());
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("orret") {
                        include::sync::primitive::Atomic32 value(0xFFFF0000u);
                        const u32 previous = value.orret(0x0000FFFFu);

                        if (previous != 0xFFFF0000u) {
                            LOGGER_LOG("❌ orret 返回 %u，期望 0xFFFF0000", previous);
                            abort();
                        }
                        if (value.get() != 0xFFFFFFFFu) {
                            LOGGER_LOG("❌ orret 之后值为 %u，期望 0xFFFFFFFF", value.get());
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("xorop") {
                        include::sync::primitive::Atomic32 value(0xFFFFFFFFu);
                        value.xorop(0x0000FFFFu);

                        if (value.get() != 0xFFFF0000u) {
                            LOGGER_LOG("❌ xorop 之后值为 %u，期望 0xFFFF0000", value.get());
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("xorret") {
                        include::sync::primitive::Atomic32 value(0xFFFFFFFFu);
                        const u32 previous = value.xorret(0x0000FFFFu);

                        if (previous != 0xFFFFFFFFu) {
                            LOGGER_LOG("❌ xorret 返回 %u，期望 0xFFFFFFFF", previous);
                            abort();
                        }
                        if (value.get() != 0xFFFF0000u) {
                            LOGGER_LOG("❌ xorret 之后值为 %u，期望 0xFFFF0000", value.get());
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testAtomic64() -> void {
                LOGGER_INDENT_BLOCK("Atomic64") {
                    LOGGER_INDENT_BLOCK("get") {
                        include::sync::primitive::Atomic64 value(0x123456789ABCDEF0ull);

                        if (value.get() != 0x123456789ABCDEF0ull) {
                            LOGGER_LOG("❌ 初始值为 %llu，期望 0x123456789ABCDEF0", value.get());
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("set") {
                        include::sync::primitive::Atomic64 value(0ull);
                        value.set(0xFEDCBA9876543210ull);

                        if (value.get() != 0xFEDCBA9876543210ull) {
                            LOGGER_LOG("❌ set 之后值为 %llu，期望 0xFEDCBA9876543210", value.get());
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("setret") {
                        include::sync::primitive::Atomic64 value(0x123456789ABCDEF0ull);
                        const u64 previous = value.setret(0xFEDCBA9876543210ull);

                        if (previous != 0x123456789ABCDEF0ull) {
                            LOGGER_LOG("❌ setret 返回 %llu，期望 0x123456789ABCDEF0", previous);
                            abort();
                        }
                        if (value.get() != 0xFEDCBA9876543210ull) {
                            LOGGER_LOG("❌ setret 之后值为 %llu，期望 0xFEDCBA9876543210", value.get());
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("tryset") {
                        include::sync::primitive::Atomic64 value(0x123456789ABCDEF0ull);

                        if (!value.tryset(0xFEDCBA9876543210ull, 0x123456789ABCDEF0ull)) {
                            LOGGER_LOG("❌ 假设匹配时返回 false");
                            abort();
                        }
                        if (value.get() != 0xFEDCBA9876543210ull) {
                            LOGGER_LOG("❌ 成功之后值为 %llu，期望 0xFEDCBA9876543210", value.get());
                            abort();
                        }
                        if (value.tryset(0x1111111111111111ull, 0x123456789ABCDEF0ull)) {
                            LOGGER_LOG("❌ 假设不匹配时返回 true");
                            abort();
                        }
                        if (value.get() != 0xFEDCBA9876543210ull) {
                            LOGGER_LOG("❌ 失败之后值为 %llu，期望 0xFEDCBA9876543210", value.get());
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("trysetret") {
                        include::sync::primitive::Atomic64 value(0x123456789ABCDEF0ull);

                        const u64 observed1 = value.trysetret(0xFEDCBA9876543210ull, 0x123456789ABCDEF0ull);
                        if (observed1 != 0x123456789ABCDEF0ull) {
                            LOGGER_LOG("❌ 匹配时返回 %llu，期望 0x123456789ABCDEF0", observed1);
                            abort();
                        }
                        if (value.get() != 0xFEDCBA9876543210ull) {
                            LOGGER_LOG("❌ 匹配之后值为 %llu，期望 0xFEDCBA9876543210", value.get());
                            abort();
                        }

                        const u64 observed2 = value.trysetret(0x1111111111111111ull, 0x123456789ABCDEF0ull);
                        if (observed2 != 0xFEDCBA9876543210ull) {
                            LOGGER_LOG("❌ 不匹配时返回 %llu，期望 0xFEDCBA9876543210", observed2);
                            abort();
                        }
                        if (value.get() != 0xFEDCBA9876543210ull) {
                            LOGGER_LOG("❌ 不匹配之后值为 %llu，期望 0xFEDCBA9876543210", value.get());
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("add") {
                        include::sync::primitive::Atomic64 value(10ull);
                        value.add(5ull);

                        if (value.get() != 15ull) {
                            LOGGER_LOG("❌ add 之后值为 %llu，期望 15", value.get());
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("addret") {
                        include::sync::primitive::Atomic64 value(10ull);
                        const u64 previous = value.addret(5ull);

                        if (previous != 10ull) {
                            LOGGER_LOG("❌ addret 返回 %llu，期望 10", previous);
                            abort();
                        }
                        if (value.get() != 15ull) {
                            LOGGER_LOG("❌ addret 之后值为 %llu，期望 15", value.get());
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("sub") {
                        include::sync::primitive::Atomic64 value(15ull);
                        value.sub(5ull);

                        if (value.get() != 10ull) {
                            LOGGER_LOG("❌ sub 之后值为 %llu，期望 10", value.get());
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("subret") {
                        include::sync::primitive::Atomic64 value(15ull);
                        const u64 previous = value.subret(5ull);

                        if (previous != 15ull) {
                            LOGGER_LOG("❌ subret 返回 %llu，期望 15", previous);
                            abort();
                        }
                        if (value.get() != 10ull) {
                            LOGGER_LOG("❌ subret 之后值为 %llu，期望 10", value.get());
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("andop") {
                        include::sync::primitive::Atomic64 value(0xFFFFFFFFFFFFFFFFull);
                        value.andop(0x00000000FFFFFFFFull);

                        if (value.get() != 0x00000000FFFFFFFFull) {
                            LOGGER_LOG("❌ andop 之后值为 %llu", value.get());
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("andret") {
                        include::sync::primitive::Atomic64 value(0xFFFFFFFFFFFFFFFFull);
                        const u64 previous = value.andret(0x00000000FFFFFFFFull);

                        if (previous != 0xFFFFFFFFFFFFFFFFull) {
                            LOGGER_LOG("❌ andret 返回 %llu", previous);
                            abort();
                        }
                        if (value.get() != 0x00000000FFFFFFFFull) {
                            LOGGER_LOG("❌ andret 之后值为 %llu", value.get());
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("orop") {
                        include::sync::primitive::Atomic64 value(0xFFFFFFFF00000000ull);
                        value.orop(0x00000000FFFFFFFFull);

                        if (value.get() != 0xFFFFFFFFFFFFFFFFull) {
                            LOGGER_LOG("❌ orop 之后值为 %llu", value.get());
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("orret") {
                        include::sync::primitive::Atomic64 value(0xFFFFFFFF00000000ull);
                        const u64 previous = value.orret(0x00000000FFFFFFFFull);

                        if (previous != 0xFFFFFFFF00000000ull) {
                            LOGGER_LOG("❌ orret 返回 %llu", previous);
                            abort();
                        }
                        if (value.get() != 0xFFFFFFFFFFFFFFFFull) {
                            LOGGER_LOG("❌ orret 之后值为 %llu", value.get());
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("xorop") {
                        include::sync::primitive::Atomic64 value(0xFFFFFFFFFFFFFFFFull);
                        value.xorop(0x00000000FFFFFFFFull);

                        if (value.get() != 0xFFFFFFFF00000000ull) {
                            LOGGER_LOG("❌ xorop 之后值为 %llu", value.get());
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("xorret") {
                        include::sync::primitive::Atomic64 value(0xFFFFFFFFFFFFFFFFull);
                        const u64 previous = value.xorret(0x00000000FFFFFFFFull);

                        if (previous != 0xFFFFFFFFFFFFFFFFull) {
                            LOGGER_LOG("❌ xorret 返回 %llu", previous);
                            abort();
                        }
                        if (value.get() != 0xFFFFFFFF00000000ull) {
                            LOGGER_LOG("❌ xorret 之后值为 %llu", value.get());
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testAtomicPtr() -> void {
                LOGGER_INDENT_BLOCK("AtomicPtr") {
                    int first = 1;
                    int second = 2;

                    LOGGER_INDENT_BLOCK("get") {
                        include::sync::primitive::AtomicPtr<int> value(&first);

                        if (value.get() != &first) {
                            LOGGER_LOG("❌ 初始指针不为 &first");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("set") {
                        include::sync::primitive::AtomicPtr<int> value(&first);
                        value.set(&second);

                        if (value.get() != &second) {
                            LOGGER_LOG("❌ set 之后指针不为 &second");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("setret") {
                        include::sync::primitive::AtomicPtr<int> value(&first);
                        int* const previous = value.setret(&second);

                        if (previous != &first) {
                            LOGGER_LOG("❌ setret 返回的指针不为 &first");
                            abort();
                        }
                        if (value.get() != &second) {
                            LOGGER_LOG("❌ setret 之后指针不为 &second");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("tryset") {
                        include::sync::primitive::AtomicPtr<int> value(&first);

                        if (!value.tryset(&second, &first)) {
                            LOGGER_LOG("❌ 假设匹配时返回 false");
                            abort();
                        }
                        if (value.get() != &second) {
                            LOGGER_LOG("❌ 成功之后指针不为 &second");
                            abort();
                        }
                        if (value.tryset(&first, &first)) {
                            LOGGER_LOG("❌ 假设不匹配时返回 true");
                            abort();
                        }
                        if (value.get() != &second) {
                            LOGGER_LOG("❌ 失败之后指针不为 &second");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("trysetret") {
                        include::sync::primitive::AtomicPtr<int> value(&first);

                        int* const observed1 = value.trysetret(&second, &first);
                        if (observed1 != &first) {
                            LOGGER_LOG("❌ 匹配时返回的指针不为 &first");
                            abort();
                        }
                        if (value.get() != &second) {
                            LOGGER_LOG("❌ 匹配之后指针不为 &second");
                            abort();
                        }

                        int* const observed2 = value.trysetret(&first, &first);
                        if (observed2 != &second) {
                            LOGGER_LOG("❌ 不匹配时返回的指针不为 &second");
                            abort();
                        }
                        if (value.get() != &second) {
                            LOGGER_LOG("❌ 不匹配之后指针不为 &second");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testAtomicBool() -> void {
                LOGGER_INDENT_BLOCK("AtomicBool") {
                    LOGGER_INDENT_BLOCK("get") {
                        include::sync::primitive::AtomicBool value(true);

                        if (!value.get()) {
                            LOGGER_LOG("❌ 初始值为 false，期望 true");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("set") {
                        include::sync::primitive::AtomicBool value(false);
                        value.set(true);

                        if (!value.get()) {
                            LOGGER_LOG("❌ set 之后值为 false，期望 true");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("setret") {
                        include::sync::primitive::AtomicBool value(true);
                        const bool previous = value.setret(false);

                        if (!previous) {
                            LOGGER_LOG("❌ setret 返回 false，期望 true");
                            abort();
                        }
                        if (value.get()) {
                            LOGGER_LOG("❌ setret 之后值为 true，期望 false");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("tryset") {
                        include::sync::primitive::AtomicBool value(true);

                        if (!value.tryset(false, true)) {
                            LOGGER_LOG("❌ 假设匹配时返回 false");
                            abort();
                        }
                        if (value.get()) {
                            LOGGER_LOG("❌ 成功之后值为 true，期望 false");
                            abort();
                        }
                        if (value.tryset(false, true)) {
                            LOGGER_LOG("❌ 假设不匹配时返回 true");
                            abort();
                        }
                        if (value.get()) {
                            LOGGER_LOG("❌ 失败之后值为 true，期望 false");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("trysetret") {
                        include::sync::primitive::AtomicBool value(true);

                        const bool observed1 = value.trysetret(false, true);
                        if (!observed1) {
                            LOGGER_LOG("❌ 匹配时返回 false，期望 true");
                            abort();
                        }
                        if (value.get()) {
                            LOGGER_LOG("❌ 匹配之后值为 true，期望 false");
                            abort();
                        }

                        const bool observed2 = value.trysetret(true, true);
                        if (observed2) {
                            LOGGER_LOG("❌ 不匹配时返回 true，期望 false");
                            abort();
                        }
                        if (value.get()) {
                            LOGGER_LOG("❌ 不匹配之后值为 true，期望 false");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
        }
    }

    auto Atomic_test() -> void {
        LOGGER_INDENT_BLOCK("Atomic 测试") {
            Internal::testAtomic8();
            Internal::testAtomic16();
            Internal::testAtomic32();
            Internal::testAtomic64();
            Internal::testAtomicPtr();
            Internal::testAtomicBool();
        }
    }
}