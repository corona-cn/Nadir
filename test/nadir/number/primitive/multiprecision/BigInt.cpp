#include "../../../../../include/nadir/number/primitive/multiprecision/BigInt.hpp"
#include "../../../../../common/CommonLogger.hpp"

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

namespace Nadir::test::number::primitive::multiprecision {
    namespace {
        namespace Internal {
            auto testLifetime() -> void {
                LOGGER_INDENT_BLOCK("生命周期") {
                    LOGGER_INDENT_BLOCK("默认构造") {
                        auto value = include::number::primitive::multiprecision::BigInt();

                        if (!value.iszero()) {
                            LOGGER_LOG("❌ 默认构造后 iszero 返回 false");
                            abort();
                        }
                        if (value.getsign() != 0) {
                            LOGGER_LOG("❌ 默认构造后 getsign 返回 %d，期望 0", value.getsign());
                            abort();
                        }
                        if (value.bitlen() != 0ULL) {
                            LOGGER_LOG("❌ 默认构造后 bitlen 返回 %llu，期望 0", value.bitlen());
                            abort();
                        }

                        char buffer[8];
                        u32 len = 0;
                        if (!value.getstrlen(10, len) || len != 1U) {
                            LOGGER_LOG("❌ 默认构造后 getstrlen 返回长度 %u，期望 1", len);
                            abort();
                        }
                        if (!value.getstr(buffer, 8, 10) || strcmp(buffer, "0") != 0) {
                            LOGGER_LOG("❌ 默认构造后 getstr 结果不是 0");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("拷贝构造深拷贝") {
                        auto original = include::number::primitive::multiprecision::BigInt();
                        original.setstr("123456789012345678901234567890", 10);

                        const auto copied = include::number::primitive::multiprecision::BigInt(original);
                        original.setu64(0);

                        char buffer[64];
                        if (!copied.getstr(buffer, 64, 10) || strcmp(buffer, "123456789012345678901234567890") != 0) {
                            LOGGER_LOG("❌ 拷贝后修改原对象影响了副本");
                            abort();
                        }
                        if (!original.iszero()) {
                            LOGGER_LOG("❌ 原对象 setu64(0) 后不为零");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("拷贝赋值") {
                        auto source = include::number::primitive::multiprecision::BigInt();
                        source.setstr("123456789012345678901234567890", 10);

                        auto target = include::number::primitive::multiprecision::BigInt::fromu64(7);
                        target = source;
                        source.setu64(0);

                        char buffer[64];
                        if (!target.getstr(buffer, 64, 10) || strcmp(buffer, "123456789012345678901234567890") != 0) {
                            LOGGER_LOG("❌ 拷贝赋值后修改原对象影响了目标");
                            abort();
                        }

                        const auto& alias = target;
                        target = alias;
                        if (!target.getstr(buffer, 64, 10) || strcmp(buffer, "123456789012345678901234567890") != 0) {
                            LOGGER_LOG("❌ 自赋值后值发生变化");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("移动构造") {
                        auto source = include::number::primitive::multiprecision::BigInt();
                        source.setstr("123456789012345678901234567890", 10);

                        auto moved = include::number::primitive::multiprecision::BigInt(static_cast<struct include::number::primitive::multiprecision::BigInt&&>(source));

                        char buffer[64];
                        if (!moved.getstr(buffer, 64, 10) || strcmp(buffer, "123456789012345678901234567890") != 0) {
                            LOGGER_LOG("❌ 移动构造后目标值不正确");
                            abort();
                        }

                        source.setu64(7);
                        if (!source.getstr(buffer, 64, 10) || strcmp(buffer, "7") != 0) {
                            LOGGER_LOG("❌ 移动后源对象无法重新赋值");
                            abort();
                        }
                        if (!moved.getstr(buffer, 64, 10) || strcmp(buffer, "123456789012345678901234567890") != 0) {
                            LOGGER_LOG("❌ 复用源对象后目标值发生变化");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("移动赋值") {
                        auto source = include::number::primitive::multiprecision::BigInt();
                        source.setstr("123456789012345678901234567890", 10);
                        auto target = include::number::primitive::multiprecision::BigInt::fromu64(7);

                        target = static_cast<struct include::number::primitive::multiprecision::BigInt&&>(source);

                        char buffer[64];
                        if (!target.getstr(buffer, 64, 10) || strcmp(buffer, "123456789012345678901234567890") != 0) {
                            LOGGER_LOG("❌ 移动赋值后目标值不正确");
                            abort();
                        }

                        target = static_cast<struct include::number::primitive::multiprecision::BigInt&&>(target);
                        if (!target.getstr(buffer, 64, 10) || strcmp(buffer, "123456789012345678901234567890") != 0) {
                            LOGGER_LOG("❌ 自移动赋值后值发生变化");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testFrom() -> void {
                LOGGER_INDENT_BLOCK("构造与赋值") {
                    LOGGER_INDENT_BLOCK("fromu64") {
                        const auto zero = include::number::primitive::multiprecision::BigInt::fromu64(0);
                        if (!zero.iszero() || zero.getsign() != 0 || zero.bitlen() != 0ULL) {
                            LOGGER_LOG("❌ fromu64(0) 不满足零值契约");
                            abort();
                        }

                        u64 raw = 0;
                        const auto one = include::number::primitive::multiprecision::BigInt::fromu64(1);
                        if (!one.tou64(raw) || raw != 1ULL || one.bitlen() != 1ULL || one.getsign() != 1) {
                            LOGGER_LOG("❌ fromu64(1) 结果不正确");
                            abort();
                        }

                        const auto max32 = include::number::primitive::multiprecision::BigInt::fromu64(0xFFFFFFFFULL);
                        if (!max32.tou64(raw) || raw != 0xFFFFFFFFULL || max32.bitlen() != 32ULL) {
                            LOGGER_LOG("❌ fromu64(0xFFFFFFFF) 结果不正确");
                            abort();
                        }

                        const auto above32 = include::number::primitive::multiprecision::BigInt::fromu64(0x100000000ULL);
                        if (!above32.tou64(raw) || raw != 0x100000000ULL || above32.bitlen() != 33ULL) {
                            LOGGER_LOG("❌ fromu64(0x100000000) 结果不正确");
                            abort();
                        }

                        const auto max64 = include::number::primitive::multiprecision::BigInt::fromu64(0xFFFFFFFFFFFFFFFFULL);
                        if (!max64.tou64(raw) || raw != 0xFFFFFFFFFFFFFFFFULL || max64.bitlen() != 64ULL) {
                            LOGGER_LOG("❌ fromu64(0xFFFFFFFFFFFFFFFF) 结果不正确");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("fromi64") {
                        const auto zero = include::number::primitive::multiprecision::BigInt::fromi64(0);
                        if (!zero.iszero() || zero.getsign() != 0) {
                            LOGGER_LOG("❌ fromi64(0) 不满足零值契约");
                            abort();
                        }

                        i64 raw = 0;
                        const auto positive = include::number::primitive::multiprecision::BigInt::fromi64(1);
                        if (!positive.toi64(raw) || raw != 1LL || positive.getsign() != 1) {
                            LOGGER_LOG("❌ fromi64(1) 结果不正确");
                            abort();
                        }

                        const auto negative = include::number::primitive::multiprecision::BigInt::fromi64(-1);
                        if (!negative.toi64(raw) || raw != -1LL || negative.getsign() != -1) {
                            LOGGER_LOG("❌ fromi64(-1) 结果不正确");
                            abort();
                        }

                        const auto maxValue = include::number::primitive::multiprecision::BigInt::fromi64(INT64_MAX);
                        if (!maxValue.toi64(raw) || raw != INT64_MAX || maxValue.getsign() != 1) {
                            LOGGER_LOG("❌ fromi64(INT64_MAX) 结果不正确");
                            abort();
                        }

                        const auto minValue = include::number::primitive::multiprecision::BigInt::fromi64(INT64_MIN);
                        if (!minValue.toi64(raw) || raw != INT64_MIN || minValue.getsign() != -1 || minValue.bitlen() != 64ULL) {
                            LOGGER_LOG("❌ fromi64(INT64_MIN) 结果不正确");
                            abort();
                        }

                        char buffer[64];
                        if (!minValue.getstr(buffer, 64, 10) || strcmp(buffer, "-9223372036854775808") != 0) {
                            LOGGER_LOG("❌ fromi64(INT64_MIN) 字符串不是 -9223372036854775808");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("setu64") {
                        auto value = include::number::primitive::multiprecision::BigInt();
                        value.setu64(0x123456789ABCDEF0ULL);

                        u64 raw = 0;
                        if (value.getsign() != 1 || !value.tou64(raw) || raw != 0x123456789ABCDEF0ULL) {
                            LOGGER_LOG("❌ setu64 结果不正确");
                            abort();
                        }

                        value.setu64(0);
                        if (!value.iszero() || value.getsign() != 0 || value.bitlen() != 0ULL) {
                            LOGGER_LOG("❌ setu64(0) 后不满足零值契约");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("seti64") {
                        auto value = include::number::primitive::multiprecision::BigInt();
                        value.seti64(-123456789);

                        i64 raw = 0;
                        if (value.getsign() != -1 || !value.toi64(raw) || raw != -123456789LL) {
                            LOGGER_LOG("❌ seti64 负值结果不正确");
                            abort();
                        }

                        value.seti64(INT64_MIN);
                        if (!value.toi64(raw) || raw != INT64_MIN || value.bitlen() != 64ULL) {
                            LOGGER_LOG("❌ seti64(INT64_MIN) 结果不正确");
                            abort();
                        }

                        value.seti64(7);
                        if (value.getsign() != 1 || !value.toi64(raw) || raw != 7LL) {
                            LOGGER_LOG("❌ seti64 覆盖负值后结果不正确");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("覆盖大值") {
                        auto value = include::number::primitive::multiprecision::BigInt();
                        value.setstr("340282366920938463463374607431768211456", 10);
                        value.setu64(5);

                        u64 raw = 0;
                        if (!value.tou64(raw) || raw != 5ULL || value.bitlen() != 3ULL) {
                            LOGGER_LOG("❌ 大值 setu64(5) 覆盖后结果不正确");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testTo() -> void {
                LOGGER_INDENT_BLOCK("转换") {
                    LOGGER_INDENT_BLOCK("tou64") {
                        u64 raw = 0;

                        if (!include::number::primitive::multiprecision::BigInt::fromu64(0).tou64(raw) || raw != 0ULL) {
                            LOGGER_LOG("❌ zero.tou64 结果不正确");
                            abort();
                        }
                        if (!include::number::primitive::multiprecision::BigInt::fromu64(0xFFFFFFFFULL).tou64(raw) || raw != 0xFFFFFFFFULL) {
                            LOGGER_LOG("❌ 0xFFFFFFFF.tou64 结果不正确");
                            abort();
                        }
                        if (!include::number::primitive::multiprecision::BigInt::fromu64(0x100000000ULL).tou64(raw) || raw != 0x100000000ULL) {
                            LOGGER_LOG("❌ 0x100000000.tou64 结果不正确");
                            abort();
                        }
                        if (!include::number::primitive::multiprecision::BigInt::fromu64(0xFFFFFFFFFFFFFFFFULL).tou64(raw) || raw != 0xFFFFFFFFFFFFFFFFULL) {
                            LOGGER_LOG("❌ 0xFFFFFFFFFFFFFFFF.tou64 结果不正确");
                            abort();
                        }

                        if (include::number::primitive::multiprecision::BigInt::fromi64(-1).tou64(raw)) {
                            LOGGER_LOG("❌ -1 的 tou64 返回 true");
                            abort();
                        }
                        if (include::number::primitive::multiprecision::BigInt::fromi64(INT64_MIN).tou64(raw)) {
                            LOGGER_LOG("❌ INT64_MIN 的 tou64 返回 true");
                            abort();
                        }

                        auto overflow = include::number::primitive::multiprecision::BigInt::fromu64(1);
                        overflow.shl(64);
                        if (overflow.tou64(raw)) {
                            LOGGER_LOG("❌ 2^64 的 tou64 返回 true");
                            abort();
                        }

                        auto maxValue = include::number::primitive::multiprecision::BigInt();
                        maxValue.setstr("18446744073709551615", 10);
                        if (!maxValue.tou64(raw) || raw != 0xFFFFFFFFFFFFFFFFULL) {
                            LOGGER_LOG("❌ 2^64-1 的 tou64 结果不正确");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("toi64") {
                        i64 raw = 0;

                        if (!include::number::primitive::multiprecision::BigInt::fromi64(0).toi64(raw) || raw != 0LL) {
                            LOGGER_LOG("❌ zero.toi64 结果不正确");
                            abort();
                        }
                        if (!include::number::primitive::multiprecision::BigInt::fromi64(INT64_MAX).toi64(raw) || raw != INT64_MAX) {
                            LOGGER_LOG("❌ INT64_MAX.toi64 结果不正确");
                            abort();
                        }
                        if (!include::number::primitive::multiprecision::BigInt::fromi64(INT64_MIN).toi64(raw) || raw != INT64_MIN) {
                            LOGGER_LOG("❌ INT64_MIN.toi64 结果不正确");
                            abort();
                        }
                        if (!include::number::primitive::multiprecision::BigInt::fromi64(-1).toi64(raw) || raw != -1LL) {
                            LOGGER_LOG("❌ -1.toi64 结果不正确");
                            abort();
                        }
                        if (!include::number::primitive::multiprecision::BigInt::fromi64(123456789).toi64(raw) || raw != 123456789LL) {
                            LOGGER_LOG("❌ 123456789.toi64 结果不正确");
                            abort();
                        }
                        if (!include::number::primitive::multiprecision::BigInt::fromu64(0x7FFFFFFFFFFFFFFFULL).toi64(raw) || raw != INT64_MAX) {
                            LOGGER_LOG("❌ 0x7FFFFFFFFFFFFFFF.toi64 结果不正确");
                            abort();
                        }

                        if (include::number::primitive::multiprecision::BigInt::fromu64(0x8000000000000000ULL).toi64(raw)) {
                            LOGGER_LOG("❌ 2^63 的 toi64 返回 true");
                            abort();
                        }
                        if (include::number::primitive::multiprecision::BigInt::fromu64(0xFFFFFFFFFFFFFFFFULL).toi64(raw)) {
                            LOGGER_LOG("❌ 2^64-1 的 toi64 返回 true");
                            abort();
                        }

                        auto aboveMax = include::number::primitive::multiprecision::BigInt();
                        aboveMax.setstr("9223372036854775808", 10);
                        if (aboveMax.toi64(raw)) {
                            LOGGER_LOG("❌ INT64_MAX+1 的 toi64 返回 true");
                            abort();
                        }

                        auto belowMin = include::number::primitive::multiprecision::BigInt();
                        belowMin.setstr("-9223372036854775809", 10);
                        if (belowMin.toi64(raw)) {
                            LOGGER_LOG("❌ INT64_MIN-1 的 toi64 返回 true");
                            abort();
                        }

                        auto huge = include::number::primitive::multiprecision::BigInt::fromu64(1);
                        huge.shl(100);
                        if (huge.toi64(raw)) {
                            LOGGER_LOG("❌ 2^100 的 toi64 返回 true");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testString() -> void {
                LOGGER_INDENT_BLOCK("字符串") {
                    LOGGER_INDENT_BLOCK("零值") {
                        const auto zero = include::number::primitive::multiprecision::BigInt::fromu64(0);
                        char buffer[8];
                        u32 len = 0;

                        if (!zero.getstrlen(2, len) || len != 1U) {
                            LOGGER_LOG("❌ 零值在进制 2 下 getstrlen 不为 1");
                            abort();
                        }
                        if (!zero.getstrlen(16, len) || len != 1U) {
                            LOGGER_LOG("❌ 零值在进制 16 下 getstrlen 不为 1");
                            abort();
                        }
                        if (!zero.getstrlen(36, len) || len != 1U) {
                            LOGGER_LOG("❌ 零值在进制 36 下 getstrlen 不为 1");
                            abort();
                        }
                        if (!zero.getstr(buffer, 8, 2) || strcmp(buffer, "0") != 0) {
                            LOGGER_LOG("❌ 零值在进制 2 下 getstr 不是 0");
                            abort();
                        }
                        if (!zero.getstr(buffer, 8, 36) || strcmp(buffer, "0") != 0) {
                            LOGGER_LOG("❌ 零值在进制 36 下 getstr 不是 0");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("setstr 十进制") {
                        auto value = include::number::primitive::multiprecision::BigInt();

                        if (!value.setstr("123", 10)) {
                            LOGGER_LOG("❌ setstr(\"123\", 10) 返回 false");
                            abort();
                        }
                        u64 raw = 0;
                        if (!value.tou64(raw) || raw != 123ULL || value.getsign() != 1 || value.bitlen() != 7ULL) {
                            LOGGER_LOG("❌ setstr(\"123\", 10) 结果不正确");
                            abort();
                        }

                        char buffer[64];
                        if (!value.getstr(buffer, 64, 10) || strcmp(buffer, "123") != 0) {
                            LOGGER_LOG("❌ getstr 结果不是 123");
                            abort();
                        }

                        if (!value.setstr("-123", 10)) {
                            LOGGER_LOG("❌ setstr(\"-123\", 10) 返回 false");
                            abort();
                        }
                        i64 signedRaw = 0;
                        if (!value.toi64(signedRaw) || signedRaw != -123LL || value.getsign() != -1) {
                            LOGGER_LOG("❌ setstr(\"-123\", 10) 结果不正确");
                            abort();
                        }
                        if (!value.getstr(buffer, 64, 10) || strcmp(buffer, "-123") != 0) {
                            LOGGER_LOG("❌ 负值 getstr 结果不是 -123");
                            abort();
                        }

                        if (!value.setstr("0", 10) || !value.iszero() || value.getsign() != 0) {
                            LOGGER_LOG("❌ setstr(\"0\", 10) 结果不正确");
                            abort();
                        }
                        if (!value.setstr("-0", 10) || !value.iszero() || value.getsign() != 0) {
                            LOGGER_LOG("❌ setstr(\"-0\", 10) 结果不正确");
                            abort();
                        }

                        if (!value.setstr("000000000000000000000000000000000123", 10)) {
                            LOGGER_LOG("❌ 带前导零的 setstr 返回 false");
                            abort();
                        }
                        if (!value.tou64(raw) || raw != 123ULL) {
                            LOGGER_LOG("❌ 带前导零的 setstr 结果不正确");
                            abort();
                        }
                        if (!value.setstr("-000", 10) || !value.iszero() || value.getsign() != 0) {
                            LOGGER_LOG("❌ setstr(\"-000\", 10) 结果不正确");
                            abort();
                        }

                        if (!value.setstr("340282366920938463463374607431768211456", 10)) {
                            LOGGER_LOG("❌ setstr 大十进制数返回 false");
                            abort();
                        }
                        if (value.bitlen() != 129ULL || value.getsign() != 1) {
                            LOGGER_LOG("❌ setstr 大十进制数 bitlen 或符号不正确");
                            abort();
                        }
                        if (!value.getstr(buffer, 64, 10) || strcmp(buffer, "340282366920938463463374607431768211456") != 0) {
                            LOGGER_LOG("❌ 大十进制数 getstr 结果不正确");
                            abort();
                        }
                        u32 len = 0;
                        if (!value.getstrlen(10, len) || len != 39U) {
                            LOGGER_LOG("❌ 大十进制数 getstrlen 返回 %u，期望 39", len);
                            abort();
                        }

                        if (!value.setstr("-340282366920938463463374607431768211456", 10)) {
                            LOGGER_LOG("❌ setstr 大负数十进制数返回 false");
                            abort();
                        }
                        if (value.bitlen() != 129ULL || value.getsign() != -1) {
                            LOGGER_LOG("❌ setstr 大负数十进制数 bitlen 或符号不正确");
                            abort();
                        }
                        if (!value.getstr(buffer, 64, 10) || strcmp(buffer, "-340282366920938463463374607431768211456") != 0) {
                            LOGGER_LOG("❌ 大负数 getstr 结果不正确");
                            abort();
                        }
                        if (!value.getstrlen(10, len) || len != 40U) {
                            LOGGER_LOG("❌ 大负数 getstrlen 返回 %u，期望 40", len);
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("setstr 其他进制") {
                        auto value = include::number::primitive::multiprecision::BigInt();
                        u64 raw = 0;
                        i64 signedRaw = 0;

                        if (!value.setstr("ff", 16) || !value.tou64(raw) || raw != 255ULL) {
                            LOGGER_LOG("❌ setstr(\"ff\", 16) 结果不正确");
                            abort();
                        }
                        if (!value.setstr("FF", 16) || !value.tou64(raw) || raw != 255ULL) {
                            LOGGER_LOG("❌ setstr(\"FF\", 16) 结果不正确");
                            abort();
                        }
                        if (!value.setstr("ABCDEF", 16) || !value.tou64(raw) || raw != 0xABCDEFULL) {
                            LOGGER_LOG("❌ setstr(\"ABCDEF\", 16) 结果不正确");
                            abort();
                        }
                        if (!value.setstr("1010", 2) || !value.tou64(raw) || raw != 10ULL) {
                            LOGGER_LOG("❌ setstr(\"1010\", 2) 结果不正确");
                            abort();
                        }
                        if (!value.setstr("11111111", 2) || !value.tou64(raw) || raw != 255ULL) {
                            LOGGER_LOG("❌ setstr(\"11111111\", 2) 结果不正确");
                            abort();
                        }
                        if (!value.setstr("777", 8) || !value.tou64(raw) || raw != 511ULL) {
                            LOGGER_LOG("❌ setstr(\"777\", 8) 结果不正确");
                            abort();
                        }
                        if (!value.setstr("zzzz", 36) || !value.tou64(raw) || raw != 1679615ULL) {
                            LOGGER_LOG("❌ setstr(\"zzzz\", 36) 结果不正确");
                            abort();
                        }
                        if (!value.setstr("ZZZZ", 36) || !value.tou64(raw) || raw != 1679615ULL) {
                            LOGGER_LOG("❌ setstr(\"ZZZZ\", 36) 结果不正确");
                            abort();
                        }
                        if (!value.setstr("-z", 36) || !value.toi64(signedRaw) || signedRaw != -35LL) {
                            LOGGER_LOG("❌ setstr(\"-z\", 36) 结果不正确");
                            abort();
                        }

                        if (!value.setstr("ffffffffffffffffffffffffffffffff", 16)) {
                            LOGGER_LOG("❌ setstr 32 位十六进制返回 false");
                            abort();
                        }
                        char buffer[64];
                        if (value.bitlen() != 128ULL) {
                            LOGGER_LOG("❌ setstr 32 位十六进制 bitlen 不为 128");
                            abort();
                        }
                        if (!value.getstr(buffer, 64, 10) || strcmp(buffer, "340282366920938463463374607431768211455") != 0) {
                            LOGGER_LOG("❌ 32 位十六进制转十进制结果不正确");
                            abort();
                        }
                        if (!value.getstr(buffer, 64, 16) || strcmp(buffer, "ffffffffffffffffffffffffffffffff") != 0) {
                            LOGGER_LOG("❌ 32 位十六进制 getstr 结果不正确");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("非法输入对象不变") {
                        auto value = include::number::primitive::multiprecision::BigInt::fromu64(42);

                        if (value.setstr("123", 1)) {
                            LOGGER_LOG("❌ 进制 1 时 setstr 返回 true");
                            abort();
                        }
                        if (value.setstr("123", 37)) {
                            LOGGER_LOG("❌ 进制 37 时 setstr 返回 true");
                            abort();
                        }
                        if (value.setstr("123", 0)) {
                            LOGGER_LOG("❌ 进制 0 时 setstr 返回 true");
                            abort();
                        }
                        if (value.setstr("", 10)) {
                            LOGGER_LOG("❌ 空串 setstr 返回 true");
                            abort();
                        }
                        if (value.setstr("-", 10)) {
                            LOGGER_LOG("❌ 仅负号 setstr 返回 true");
                            abort();
                        }
                        if (value.setstr("--1", 10)) {
                            LOGGER_LOG("❌ \"--1\" setstr 返回 true");
                            abort();
                        }
                        if (value.setstr("+1", 10)) {
                            LOGGER_LOG("❌ \"+1\" setstr 返回 true");
                            abort();
                        }
                        if (value.setstr(" 1", 10)) {
                            LOGGER_LOG("❌ 前导空格 setstr 返回 true");
                            abort();
                        }
                        if (value.setstr("1 ", 10)) {
                            LOGGER_LOG("❌ 尾随空格 setstr 返回 true");
                            abort();
                        }
                        if (value.setstr("12g", 10)) {
                            LOGGER_LOG("❌ \"12g\" setstr 返回 true");
                            abort();
                        }
                        if (value.setstr("2", 2)) {
                            LOGGER_LOG("❌ 进制 2 下 \"2\" setstr 返回 true");
                            abort();
                        }
                        if (value.setstr("a", 10)) {
                            LOGGER_LOG("❌ 进制 10 下 \"a\" setstr 返回 true");
                            abort();
                        }
                        if (value.setstr("0x10", 16)) {
                            LOGGER_LOG("❌ 进制 16 下 \"0x10\" setstr 返回 true");
                            abort();
                        }

                        u64 raw = 0;
                        if (!value.tou64(raw) || raw != 42ULL || value.getsign() != 1) {
                            LOGGER_LOG("❌ 非法输入后对象发生变化");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("getstr 结果与 getstrlen") {
                        const auto value255 = include::number::primitive::multiprecision::BigInt::fromu64(255);
                        char buffer[64];

                        if (!value255.getstr(buffer, 64, 2) || strcmp(buffer, "11111111") != 0) {
                            LOGGER_LOG("❌ 255 进制 2 getstr 结果不正确");
                            abort();
                        }
                        if (!value255.getstr(buffer, 64, 8) || strcmp(buffer, "377") != 0) {
                            LOGGER_LOG("❌ 255 进制 8 getstr 结果不正确");
                            abort();
                        }
                        if (!value255.getstr(buffer, 64, 10) || strcmp(buffer, "255") != 0) {
                            LOGGER_LOG("❌ 255 进制 10 getstr 结果不正确");
                            abort();
                        }
                        if (!value255.getstr(buffer, 64, 16) || strcmp(buffer, "ff") != 0) {
                            LOGGER_LOG("❌ 255 进制 16 getstr 结果不正确");
                            abort();
                        }
                        if (!value255.getstr(buffer, 64, 36) || strcmp(buffer, "73") != 0) {
                            LOGGER_LOG("❌ 255 进制 36 getstr 结果不正确");
                            abort();
                        }

                        u32 len = 0;
                        if (!value255.getstrlen(2, len) || len != 8U) {
                            LOGGER_LOG("❌ 255 进制 2 getstrlen 不为 8");
                            abort();
                        }
                        if (!value255.getstrlen(8, len) || len != 3U) {
                            LOGGER_LOG("❌ 255 进制 8 getstrlen 不为 3");
                            abort();
                        }
                        if (!value255.getstrlen(10, len) || len != 3U) {
                            LOGGER_LOG("❌ 255 进制 10 getstrlen 不为 3");
                            abort();
                        }
                        if (!value255.getstrlen(16, len) || len != 2U) {
                            LOGGER_LOG("❌ 255 进制 16 getstrlen 不为 2");
                            abort();
                        }
                        if (!value255.getstrlen(36, len) || len != 2U) {
                            LOGGER_LOG("❌ 255 进制 36 getstrlen 不为 2");
                            abort();
                        }

                        const auto negative255 = include::number::primitive::multiprecision::BigInt::fromi64(-255);
                        if (!negative255.getstr(buffer, 64, 16) || strcmp(buffer, "-ff") != 0) {
                            LOGGER_LOG("❌ -255 进制 16 getstr 结果不正确");
                            abort();
                        }
                        if (!negative255.getstr(buffer, 64, 36) || strcmp(buffer, "-73") != 0) {
                            LOGGER_LOG("❌ -255 进制 36 getstr 结果不正确");
                            abort();
                        }
                        if (!negative255.getstrlen(16, len) || len != 3U) {
                            LOGGER_LOG("❌ -255 进制 16 getstrlen 不为 3");
                            abort();
                        }
                        if (!negative255.getstrlen(36, len) || len != 3U) {
                            LOGGER_LOG("❌ -255 进制 36 getstrlen 不为 3");
                            abort();
                        }

                        const auto hexValue = include::number::primitive::multiprecision::BigInt::fromu64(0xABCDEFULL);
                        if (!hexValue.getstr(buffer, 64, 16) || strcmp(buffer, "abcdef") != 0) {
                            LOGGER_LOG("❌ 0xABCDEF 进制 16 getstr 不是小写 abcdef");
                            abort();
                        }

                        auto big = include::number::primitive::multiprecision::BigInt();
                        big.setstr("-340282366920938463463374607431768211456", 10);
                        if (!big.getstrlen(10, len) || len != 40U) {
                            LOGGER_LOG("❌ -2^128 的 getstrlen 不为 40");
                            abort();
                        }
                        if (!big.getstr(buffer, 64, 10) || strcmp(buffer, "-340282366920938463463374607431768211456") != 0) {
                            LOGGER_LOG("❌ -2^128 的 getstr 结果不正确");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("getstr 容量不足不写入") {
                        const auto positive = include::number::primitive::multiprecision::BigInt::fromu64(255);
                        char buffer[8];
                        memset(buffer, 'X', sizeof(buffer));

                        if (positive.getstr(buffer, 3, 10)) {
                            LOGGER_LOG("❌ 容量差 1 时 getstr 返回 true");
                            abort();
                        }
                        if (buffer[0] != 'X' || buffer[3] != 'X') {
                            LOGGER_LOG("❌ 容量不足时写入了缓冲区");
                            abort();
                        }
                        if (!positive.getstr(buffer, 4, 10)) {
                            LOGGER_LOG("❌ 容量足够时 getstr 返回 false");
                            abort();
                        }
                        if (strcmp(buffer, "255") != 0) {
                            LOGGER_LOG("❌ 容量足够时 getstr 结果不是 255");
                            abort();
                        }

                        const auto negative = include::number::primitive::multiprecision::BigInt::fromi64(-255);
                        memset(buffer, 'X', sizeof(buffer));
                        if (negative.getstr(buffer, 4, 10)) {
                            LOGGER_LOG("❌ 负值容量差 1 时 getstr 返回 true");
                            abort();
                        }
                        if (buffer[0] != 'X' || buffer[4] != 'X') {
                            LOGGER_LOG("❌ 负值容量不足时写入了缓冲区");
                            abort();
                        }
                        if (!negative.getstr(buffer, 5, 10)) {
                            LOGGER_LOG("❌ 负值容量足够时 getstr 返回 false");
                            abort();
                        }
                        if (strcmp(buffer, "-255") != 0) {
                            LOGGER_LOG("❌ 负值容量足够时 getstr 结果不是 -255");
                            abort();
                        }

                        const auto zero = include::number::primitive::multiprecision::BigInt::fromu64(0);
                        memset(buffer, 'X', sizeof(buffer));
                        if (zero.getstr(buffer, 1, 10)) {
                            LOGGER_LOG("❌ 零值容量 1 时 getstr 返回 true");
                            abort();
                        }
                        if (buffer[0] != 'X' || buffer[1] != 'X') {
                            LOGGER_LOG("❌ 零值容量不足时写入了缓冲区");
                            abort();
                        }
                        if (!zero.getstr(buffer, 2, 10)) {
                            LOGGER_LOG("❌ 零值容量 2 时 getstr 返回 false");
                            abort();
                        }
                        if (strcmp(buffer, "0") != 0) {
                            LOGGER_LOG("❌ 零值容量足够时 getstr 结果不是 0");
                            abort();
                        }

                        memset(buffer, 'X', sizeof(buffer));
                        if (zero.getstr(buffer, 0, 10)) {
                            LOGGER_LOG("❌ 零值容量 0 时 getstr 返回 true");
                            abort();
                        }
                        if (buffer[0] != 'X') {
                            LOGGER_LOG("❌ 零值容量 0 时写入了缓冲区");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("非法进制返回 false") {
                        const auto value = include::number::primitive::multiprecision::BigInt::fromu64(255);
                        char buffer[8];
                        memset(buffer, 'X', sizeof(buffer));
                        u32 len = 0;

                        if (value.getstr(buffer, 8, 1)) {
                            LOGGER_LOG("❌ 进制 1 时 getstr 返回 true");
                            abort();
                        }
                        if (value.getstr(buffer, 8, 37)) {
                            LOGGER_LOG("❌ 进制 37 时 getstr 返回 true");
                            abort();
                        }
                        if (value.getstrlen(1, len)) {
                            LOGGER_LOG("❌ 进制 1 时 getstrlen 返回 true");
                            abort();
                        }
                        if (value.getstrlen(37, len)) {
                            LOGGER_LOG("❌ 进制 37 时 getstrlen 返回 true");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testQuery() -> void {
                LOGGER_INDENT_BLOCK("查询") {
                    LOGGER_INDENT_BLOCK("getsign 与 iszero") {
                        const auto zero = include::number::primitive::multiprecision::BigInt::fromu64(0);
                        const auto positive = include::number::primitive::multiprecision::BigInt::fromu64(5);
                        const auto negative = include::number::primitive::multiprecision::BigInt::fromi64(-5);

                        if (zero.getsign() != 0 || !zero.iszero()) {
                            LOGGER_LOG("❌ 零值 getsign 或 iszero 不正确");
                            abort();
                        }
                        if (positive.getsign() != 1 || positive.iszero()) {
                            LOGGER_LOG("❌ 正值 getsign 或 iszero 不正确");
                            abort();
                        }
                        if (negative.getsign() != -1 || negative.iszero()) {
                            LOGGER_LOG("❌ 负值 getsign 或 iszero 不正确");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("bitlen") {
                        if (include::number::primitive::multiprecision::BigInt::fromu64(0).bitlen() != 0ULL) {
                            LOGGER_LOG("❌ 0 的 bitlen 不为 0");
                            abort();
                        }
                        if (include::number::primitive::multiprecision::BigInt::fromu64(1).bitlen() != 1ULL) {
                            LOGGER_LOG("❌ 1 的 bitlen 不为 1");
                            abort();
                        }
                        if (include::number::primitive::multiprecision::BigInt::fromu64(2).bitlen() != 2ULL) {
                            LOGGER_LOG("❌ 2 的 bitlen 不为 2");
                            abort();
                        }
                        if (include::number::primitive::multiprecision::BigInt::fromu64(3).bitlen() != 2ULL) {
                            LOGGER_LOG("❌ 3 的 bitlen 不为 2");
                            abort();
                        }
                        if (include::number::primitive::multiprecision::BigInt::fromu64(255).bitlen() != 8ULL) {
                            LOGGER_LOG("❌ 255 的 bitlen 不为 8");
                            abort();
                        }
                        if (include::number::primitive::multiprecision::BigInt::fromu64(256).bitlen() != 9ULL) {
                            LOGGER_LOG("❌ 256 的 bitlen 不为 9");
                            abort();
                        }
                        if (include::number::primitive::multiprecision::BigInt::fromu64(0xFFFFFFFFULL).bitlen() != 32ULL) {
                            LOGGER_LOG("❌ 2^32-1 的 bitlen 不为 32");
                            abort();
                        }
                        if (include::number::primitive::multiprecision::BigInt::fromu64(0x100000000ULL).bitlen() != 33ULL) {
                            LOGGER_LOG("❌ 2^32 的 bitlen 不为 33");
                            abort();
                        }
                        if (include::number::primitive::multiprecision::BigInt::fromu64(0xFFFFFFFFFFFFFFFFULL).bitlen() != 64ULL) {
                            LOGGER_LOG("❌ 2^64-1 的 bitlen 不为 64");
                            abort();
                        }
                        if (include::number::primitive::multiprecision::BigInt::fromi64(-1).bitlen() != 1ULL) {
                            LOGGER_LOG("❌ -1 的 bitlen 不为 1");
                            abort();
                        }
                        if (include::number::primitive::multiprecision::BigInt::fromi64(-8).bitlen() != 4ULL) {
                            LOGGER_LOG("❌ -8 的 bitlen 不为 4");
                            abort();
                        }
                        if (include::number::primitive::multiprecision::BigInt::fromi64(-255).bitlen() != 8ULL) {
                            LOGGER_LOG("❌ -255 的 bitlen 不为 8");
                            abort();
                        }

                        auto twoTo64 = include::number::primitive::multiprecision::BigInt();
                        twoTo64.setstr("18446744073709551616", 10);
                        if (twoTo64.bitlen() != 65ULL) {
                            LOGGER_LOG("❌ 2^64 的 bitlen 不为 65");
                            abort();
                        }

                        auto negativeTwoTo100 = include::number::primitive::multiprecision::BigInt();
                        negativeTwoTo100.setstr("-1267650600228229401496703205376", 10);
                        if (negativeTwoTo100.bitlen() != 101ULL) {
                            LOGGER_LOG("❌ -2^100 的 bitlen 不为 101");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("compare") {
                        const auto zero = include::number::primitive::multiprecision::BigInt::fromu64(0);
                        const auto one = include::number::primitive::multiprecision::BigInt::fromu64(1);
                        const auto negativeOne = include::number::primitive::multiprecision::BigInt::fromi64(-1);
                        const auto five = include::number::primitive::multiprecision::BigInt::fromi64(5);
                        const auto negativeFive = include::number::primitive::multiprecision::BigInt::fromi64(-5);
                        const auto negativeThree = include::number::primitive::multiprecision::BigInt::fromi64(-3);

                        if (zero.compare(zero) != 0) {
                            LOGGER_LOG("❌ 0 与 0 compare 不为 0");
                            abort();
                        }
                        if (zero.compare(one) >= 0) {
                            LOGGER_LOG("❌ 0 与 1 compare 不小于 0");
                            abort();
                        }
                        if (one.compare(zero) <= 0) {
                            LOGGER_LOG("❌ 1 与 0 compare 不大于 0");
                            abort();
                        }
                        if (zero.compare(negativeOne) <= 0) {
                            LOGGER_LOG("❌ 0 与 -1 compare 不大于 0");
                            abort();
                        }
                        if (five.compare(five) != 0) {
                            LOGGER_LOG("❌ 5 与 5 compare 不为 0");
                            abort();
                        }
                        if (five.compare(negativeFive) <= 0) {
                            LOGGER_LOG("❌ 5 与 -5 compare 不大于 0");
                            abort();
                        }
                        if (negativeFive.compare(five) >= 0) {
                            LOGGER_LOG("❌ -5 与 5 compare 不小于 0");
                            abort();
                        }
                        if (negativeFive.compare(negativeThree) >= 0) {
                            LOGGER_LOG("❌ -5 与 -3 compare 不小于 0");
                            abort();
                        }
                        if (negativeThree.compare(negativeFive) <= 0) {
                            LOGGER_LOG("❌ -3 与 -5 compare 不大于 0");
                            abort();
                        }

                        auto big = include::number::primitive::multiprecision::BigInt();
                        big.setstr("18446744073709551616", 10);
                        auto bigMinusOne = include::number::primitive::multiprecision::BigInt();
                        bigMinusOne.setstr("18446744073709551615", 10);
                        auto bigNegative = include::number::primitive::multiprecision::BigInt();
                        bigNegative.setstr("-18446744073709551616", 10);

                        if (big.compare(bigMinusOne) <= 0) {
                            LOGGER_LOG("❌ 2^64 与 2^64-1 compare 不大于 0");
                            abort();
                        }
                        if (bigMinusOne.compare(big) >= 0) {
                            LOGGER_LOG("❌ 2^64-1 与 2^64 compare 不小于 0");
                            abort();
                        }
                        if (bigNegative.compare(negativeOne) >= 0) {
                            LOGGER_LOG("❌ -2^64 与 -1 compare 不小于 0");
                            abort();
                        }
                        if (negativeOne.compare(bigNegative) <= 0) {
                            LOGGER_LOG("❌ -1 与 -2^64 compare 不大于 0");
                            abort();
                        }

                        auto parsed = include::number::primitive::multiprecision::BigInt();
                        parsed.setstr("18446744073709551616", 10);
                        if (big.compare(parsed) != 0) {
                            LOGGER_LOG("❌ 相同大数 compare 不为 0");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testArithmetic() -> void {
                LOGGER_INDENT_BLOCK("算术") {
                    LOGGER_INDENT_BLOCK("neg 与 abs") {
                        i64 signedRaw = 0;

                        if (include::number::primitive::multiprecision::BigInt::fromu64(0).neg().getsign() != 0) {
                            LOGGER_LOG("❌ -0 的 getsign 不为 0");
                            abort();
                        }
                        if (!include::number::primitive::multiprecision::BigInt::fromi64(5).neg().toi64(signedRaw) || signedRaw != -5LL) {
                            LOGGER_LOG("❌ 5.neg 不为 -5");
                            abort();
                        }
                        if (!include::number::primitive::multiprecision::BigInt::fromi64(-5).neg().toi64(signedRaw) || signedRaw != 5LL) {
                            LOGGER_LOG("❌ -5.neg 不为 5");
                            abort();
                        }
                        if (!include::number::primitive::multiprecision::BigInt::fromi64(-5).abs().toi64(signedRaw) || signedRaw != 5LL) {
                            LOGGER_LOG("❌ -5.abs 不为 5");
                            abort();
                        }
                        if (!include::number::primitive::multiprecision::BigInt::fromi64(5).abs().toi64(signedRaw) || signedRaw != 5LL) {
                            LOGGER_LOG("❌ 5.abs 不为 5");
                            abort();
                        }
                        if (include::number::primitive::multiprecision::BigInt::fromu64(0).abs().getsign() != 0) {
                            LOGGER_LOG("❌ 0.abs 的 getsign 不为 0");
                            abort();
                        }

                        auto big = include::number::primitive::multiprecision::BigInt();
                        big.setstr("-340282366920938463463374607431768211456", 10);
                        const auto absValue = big.abs();
                        char buffer[64];
                        if (!absValue.getstr(buffer, 64, 10) || strcmp(buffer, "340282366920938463463374607431768211456") != 0) {
                            LOGGER_LOG("❌ -2^128.abs 结果不正确");
                            abort();
                        }
                        if (big.getsign() != -1) {
                            LOGGER_LOG("❌ abs 修改了原对象");
                            abort();
                        }
                        if (absValue.neg().neg().compare(absValue) != 0) {
                            LOGGER_LOG("❌ 负负得正不等于原值");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("add") {
                        i64 signedRaw = 0;
                        u64 raw = 0;

                        if (!include::number::primitive::multiprecision::BigInt::fromu64(0).add(include::number::primitive::multiprecision::BigInt::fromu64(0)).iszero()) {
                            LOGGER_LOG("❌ 0 + 0 不为 0");
                            abort();
                        }
                        if (!include::number::primitive::multiprecision::BigInt::fromu64(0).add(include::number::primitive::multiprecision::BigInt::fromi64(-5)).toi64(signedRaw) || signedRaw != -5LL) {
                            LOGGER_LOG("❌ 0 + (-5) 不为 -5");
                            abort();
                        }
                        if (!include::number::primitive::multiprecision::BigInt::fromi64(-5).add(include::number::primitive::multiprecision::BigInt::fromu64(0)).toi64(signedRaw) || signedRaw != -5LL) {
                            LOGGER_LOG("❌ (-5) + 0 不为 -5");
                            abort();
                        }
                        if (!include::number::primitive::multiprecision::BigInt::fromu64(1).add(include::number::primitive::multiprecision::BigInt::fromu64(2)).toi64(signedRaw) || signedRaw != 3LL) {
                            LOGGER_LOG("❌ 1 + 2 不为 3");
                            abort();
                        }
                        if (!include::number::primitive::multiprecision::BigInt::fromi64(5).add(include::number::primitive::multiprecision::BigInt::fromi64(-3)).toi64(signedRaw) || signedRaw != 2LL) {
                            LOGGER_LOG("❌ 5 + (-3) 不为 2");
                            abort();
                        }
                        if (!include::number::primitive::multiprecision::BigInt::fromi64(-5).add(include::number::primitive::multiprecision::BigInt::fromi64(3)).toi64(signedRaw) || signedRaw != -2LL) {
                            LOGGER_LOG("❌ (-5) + 3 不为 -2");
                            abort();
                        }
                        if (!include::number::primitive::multiprecision::BigInt::fromi64(5).add(include::number::primitive::multiprecision::BigInt::fromi64(-5)).iszero()) {
                            LOGGER_LOG("❌ 5 + (-5) 不为 0");
                            abort();
                        }
                        if (!include::number::primitive::multiprecision::BigInt::fromi64(-5).add(include::number::primitive::multiprecision::BigInt::fromi64(5)).iszero()) {
                            LOGGER_LOG("❌ (-5) + 5 不为 0");
                            abort();
                        }
                        if (!include::number::primitive::multiprecision::BigInt::fromi64(-5).add(include::number::primitive::multiprecision::BigInt::fromi64(-3)).toi64(signedRaw) || signedRaw != -8LL) {
                            LOGGER_LOG("❌ (-5) + (-3) 不为 -8");
                            abort();
                        }

                        if (!include::number::primitive::multiprecision::BigInt::fromu64(0xFFFFFFFFULL).add(include::number::primitive::multiprecision::BigInt::fromu64(1)).tou64(raw) || raw != 0x100000000ULL) {
                            LOGGER_LOG("❌ 2^32-1 + 1 不为 2^32");
                            abort();
                        }

                        auto max64Sum = include::number::primitive::multiprecision::BigInt::fromu64(0xFFFFFFFFFFFFFFFFULL).add(include::number::primitive::multiprecision::BigInt::fromu64(1));
                        char sumBuffer[64];
                        if (!max64Sum.getstr(sumBuffer, 64, 10) || strcmp(sumBuffer, "18446744073709551616") != 0) {
                            LOGGER_LOG("❌ 2^64-1 + 1 不为 2^64");
                            abort();
                        }

                        auto twoTo64 = include::number::primitive::multiprecision::BigInt();
                        twoTo64.setstr("18446744073709551616", 10);
                        auto twoTo128 = include::number::primitive::multiprecision::BigInt();
                        twoTo128.setstr("340282366920938463463374607431768211456", 10);

                        auto sum = twoTo64.add(twoTo64);
                        char buffer[64];
                        if (!sum.getstr(buffer, 64, 10) || strcmp(buffer, "36893488147419103232") != 0) {
                            LOGGER_LOG("❌ 2^64 + 2^64 不为 2^65");
                            abort();
                        }

                        sum = twoTo128.add(twoTo64);
                        if (!sum.getstr(buffer, 64, 10) || strcmp(buffer, "340282366920938463481821351505477763072") != 0) {
                            LOGGER_LOG("❌ 2^128 + 2^64 结果不正确");
                            abort();
                        }

                        const auto negativeTwoTo64 = twoTo64.neg();
                        sum = negativeTwoTo64.add(include::number::primitive::multiprecision::BigInt::fromu64(1));
                        if (!sum.getstr(buffer, 64, 10) || strcmp(buffer, "-18446744073709551615") != 0) {
                            LOGGER_LOG("❌ -2^64 + 1 不为 -(2^64-1)");
                            abort();
                        }
                        if (!negativeTwoTo64.add(twoTo64).iszero()) {
                            LOGGER_LOG("❌ -2^64 + 2^64 不为 0");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("sub") {
                        i64 signedRaw = 0;
                        u64 raw = 0;

                        if (!include::number::primitive::multiprecision::BigInt::fromi64(5).sub(include::number::primitive::multiprecision::BigInt::fromi64(3)).toi64(signedRaw) || signedRaw != 2LL) {
                            LOGGER_LOG("❌ 5 - 3 不为 2");
                            abort();
                        }
                        if (!include::number::primitive::multiprecision::BigInt::fromi64(3).sub(include::number::primitive::multiprecision::BigInt::fromi64(5)).toi64(signedRaw) || signedRaw != -2LL) {
                            LOGGER_LOG("❌ 3 - 5 不为 -2");
                            abort();
                        }
                        if (!include::number::primitive::multiprecision::BigInt::fromi64(5).sub(include::number::primitive::multiprecision::BigInt::fromi64(-3)).toi64(signedRaw) || signedRaw != 8LL) {
                            LOGGER_LOG("❌ 5 - (-3) 不为 8");
                            abort();
                        }
                        if (!include::number::primitive::multiprecision::BigInt::fromi64(-5).sub(include::number::primitive::multiprecision::BigInt::fromi64(3)).toi64(signedRaw) || signedRaw != -8LL) {
                            LOGGER_LOG("❌ (-5) - 3 不为 -8");
                            abort();
                        }
                        if (!include::number::primitive::multiprecision::BigInt::fromi64(-5).sub(include::number::primitive::multiprecision::BigInt::fromi64(-3)).toi64(signedRaw) || signedRaw != -2LL) {
                            LOGGER_LOG("❌ (-5) - (-3) 不为 -2");
                            abort();
                        }
                        if (!include::number::primitive::multiprecision::BigInt::fromi64(-3).sub(include::number::primitive::multiprecision::BigInt::fromi64(-5)).toi64(signedRaw) || signedRaw != 2LL) {
                            LOGGER_LOG("❌ (-3) - (-5) 不为 2");
                            abort();
                        }
                        if (!include::number::primitive::multiprecision::BigInt::fromi64(5).sub(include::number::primitive::multiprecision::BigInt::fromi64(5)).iszero()) {
                            LOGGER_LOG("❌ 5 - 5 不为 0");
                            abort();
                        }
                        if (!include::number::primitive::multiprecision::BigInt::fromu64(0).sub(include::number::primitive::multiprecision::BigInt::fromi64(5)).toi64(signedRaw) || signedRaw != -5LL) {
                            LOGGER_LOG("❌ 0 - 5 不为 -5");
                            abort();
                        }
                        if (!include::number::primitive::multiprecision::BigInt::fromu64(5).sub(include::number::primitive::multiprecision::BigInt::fromu64(0)).toi64(signedRaw) || signedRaw != 5LL) {
                            LOGGER_LOG("❌ 5 - 0 不为 5");
                            abort();
                        }

                        if (!include::number::primitive::multiprecision::BigInt::fromu64(0x100000000ULL).sub(include::number::primitive::multiprecision::BigInt::fromu64(1)).tou64(raw) || raw != 0xFFFFFFFFULL) {
                            LOGGER_LOG("❌ 2^32 - 1 不为 2^32-1");
                            abort();
                        }

                        auto twoTo64 = include::number::primitive::multiprecision::BigInt();
                        twoTo64.setstr("18446744073709551616", 10);
                        auto twoTo128 = include::number::primitive::multiprecision::BigInt();
                        twoTo128.setstr("340282366920938463463374607431768211456", 10);

                        if (!twoTo64.sub(include::number::primitive::multiprecision::BigInt::fromu64(1)).tou64(raw) || raw != 0xFFFFFFFFFFFFFFFFULL) {
                            LOGGER_LOG("❌ 2^64 - 1 不为 2^64-1");
                            abort();
                        }
                        if (!twoTo64.sub(twoTo64).iszero()) {
                            LOGGER_LOG("❌ 2^64 - 2^64 不为 0");
                            abort();
                        }
                        if (!twoTo64.sub(include::number::primitive::multiprecision::BigInt::fromu64(0xFFFFFFFFFFFFFFFFULL)).tou64(raw) || raw != 1ULL) {
                            LOGGER_LOG("❌ 2^64 - (2^64-1) 不为 1");
                            abort();
                        }
                        if (!include::number::primitive::multiprecision::BigInt::fromu64(0xFFFFFFFFFFFFFFFFULL).sub(twoTo64).toi64(signedRaw) || signedRaw != -1LL) {
                            LOGGER_LOG("❌ (2^64-1) - 2^64 不为 -1");
                            abort();
                        }

                        const auto negativeTwoTo128 = twoTo128.neg();
                        auto difference = negativeTwoTo128.sub(include::number::primitive::multiprecision::BigInt::fromu64(1));
                        char buffer[64];
                        if (!difference.getstr(buffer, 64, 10) || strcmp(buffer, "-340282366920938463463374607431768211457") != 0) {
                            LOGGER_LOG("❌ -2^128 - 1 结果不正确");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("mul") {
                        i64 signedRaw = 0;
                        u64 raw = 0;

                        if (!include::number::primitive::multiprecision::BigInt::fromu64(5).mul(include::number::primitive::multiprecision::BigInt::fromu64(0)).iszero()) {
                            LOGGER_LOG("❌ 5 * 0 不为 0");
                            abort();
                        }
                        if (!include::number::primitive::multiprecision::BigInt::fromu64(0).mul(include::number::primitive::multiprecision::BigInt::fromi64(-5)).iszero()) {
                            LOGGER_LOG("❌ 0 * (-5) 不为 0");
                            abort();
                        }
                        if (!include::number::primitive::multiprecision::BigInt::fromi64(-2).mul(include::number::primitive::multiprecision::BigInt::fromi64(3)).toi64(signedRaw) || signedRaw != -6LL) {
                            LOGGER_LOG("❌ (-2) * 3 不为 -6");
                            abort();
                        }
                        if (!include::number::primitive::multiprecision::BigInt::fromi64(2).mul(include::number::primitive::multiprecision::BigInt::fromi64(-3)).toi64(signedRaw) || signedRaw != -6LL) {
                            LOGGER_LOG("❌ 2 * (-3) 不为 -6");
                            abort();
                        }
                        if (!include::number::primitive::multiprecision::BigInt::fromi64(-2).mul(include::number::primitive::multiprecision::BigInt::fromi64(-3)).toi64(signedRaw) || signedRaw != 6LL) {
                            LOGGER_LOG("❌ (-2) * (-3) 不为 6");
                            abort();
                        }
                        if (!include::number::primitive::multiprecision::BigInt::fromu64(123456789ULL).mul(include::number::primitive::multiprecision::BigInt::fromu64(987654321ULL)).tou64(raw) || raw != 121932631112635269ULL) {
                            LOGGER_LOG("❌ 123456789 * 987654321 结果不正确");
                            abort();
                        }
                        if (!include::number::primitive::multiprecision::BigInt::fromu64(0xFFFFFFFFULL).mul(include::number::primitive::multiprecision::BigInt::fromu64(0xFFFFFFFFULL)).tou64(raw) || raw != 18446744065119617025ULL) {
                            LOGGER_LOG("❌ (2^32-1)^2 结果不正确");
                            abort();
                        }

                        auto twoTo64 = include::number::primitive::multiprecision::BigInt();
                        twoTo64.setstr("18446744073709551616", 10);
                        auto max64 = include::number::primitive::multiprecision::BigInt::fromu64(0xFFFFFFFFFFFFFFFFULL);

                        auto product = max64.mul(max64);
                        char buffer[64];
                        if (!product.getstr(buffer, 64, 10) || strcmp(buffer, "340282366920938463426481119284349108225") != 0) {
                            LOGGER_LOG("❌ (2^64-1)^2 结果不正确");
                            abort();
                        }

                        product = twoTo64.mul(twoTo64);
                        if (!product.getstr(buffer, 64, 10) || strcmp(buffer, "340282366920938463463374607431768211456") != 0) {
                            LOGGER_LOG("❌ 2^64 * 2^64 不为 2^128");
                            abort();
                        }

                        product = twoTo64.neg().mul(twoTo64);
                        if (!product.getstr(buffer, 64, 10) || strcmp(buffer, "-340282366920938463463374607431768211456") != 0) {
                            LOGGER_LOG("❌ (-2^64) * 2^64 结果不正确");
                            abort();
                        }

                        product = twoTo64.neg().mul(twoTo64.neg());
                        if (!product.getstr(buffer, 64, 10) || strcmp(buffer, "340282366920938463463374607431768211456") != 0) {
                            LOGGER_LOG("❌ (-2^64) * (-2^64) 结果不正确");
                            abort();
                        }

                        if (!max64.mul(include::number::primitive::multiprecision::BigInt::fromu64(1)).tou64(raw) || raw != 0xFFFFFFFFFFFFFFFFULL) {
                            LOGGER_LOG("❌ x * 1 不为 x");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testDivision() -> void {
                LOGGER_INDENT_BLOCK("除法") {
                    LOGGER_INDENT_BLOCK("商与余数") {
                        i64 signedRaw = 0;

                        if (!include::number::primitive::multiprecision::BigInt::fromi64(10).div(include::number::primitive::multiprecision::BigInt::fromi64(3)).toi64(signedRaw) || signedRaw != 3LL) {
                            LOGGER_LOG("❌ 10 / 3 不为 3");
                            abort();
                        }
                        if (!include::number::primitive::multiprecision::BigInt::fromi64(10).mod(include::number::primitive::multiprecision::BigInt::fromi64(3)).toi64(signedRaw) || signedRaw != 1LL) {
                            LOGGER_LOG("❌ 10 % 3 不为 1");
                            abort();
                        }
                        if (!include::number::primitive::multiprecision::BigInt::fromi64(10).div(include::number::primitive::multiprecision::BigInt::fromi64(5)).toi64(signedRaw) || signedRaw != 2LL) {
                            LOGGER_LOG("❌ 10 / 5 不为 2");
                            abort();
                        }
                        if (!include::number::primitive::multiprecision::BigInt::fromi64(10).mod(include::number::primitive::multiprecision::BigInt::fromi64(5)).iszero()) {
                            LOGGER_LOG("❌ 10 % 5 不为 0");
                            abort();
                        }
                        if (!include::number::primitive::multiprecision::BigInt::fromi64(3).div(include::number::primitive::multiprecision::BigInt::fromi64(10)).iszero()) {
                            LOGGER_LOG("❌ 3 / 10 不为 0");
                            abort();
                        }
                        if (!include::number::primitive::multiprecision::BigInt::fromi64(3).mod(include::number::primitive::multiprecision::BigInt::fromi64(10)).toi64(signedRaw) || signedRaw != 3LL) {
                            LOGGER_LOG("❌ 3 % 10 不为 3");
                            abort();
                        }
                        if (!include::number::primitive::multiprecision::BigInt::fromu64(0).div(include::number::primitive::multiprecision::BigInt::fromi64(5)).iszero()) {
                            LOGGER_LOG("❌ 0 / 5 不为 0");
                            abort();
                        }
                        if (!include::number::primitive::multiprecision::BigInt::fromu64(0).mod(include::number::primitive::multiprecision::BigInt::fromi64(5)).iszero()) {
                            LOGGER_LOG("❌ 0 % 5 不为 0");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("符号矩阵 div 与 mod") {
                        i64 signedRaw = 0;

                        if (!include::number::primitive::multiprecision::BigInt::fromi64(-10).div(include::number::primitive::multiprecision::BigInt::fromi64(3)).toi64(signedRaw) || signedRaw != -3LL) {
                            LOGGER_LOG("❌ (-10) / 3 不为 -3");
                            abort();
                        }
                        if (!include::number::primitive::multiprecision::BigInt::fromi64(-10).mod(include::number::primitive::multiprecision::BigInt::fromi64(3)).toi64(signedRaw) || signedRaw != -1LL) {
                            LOGGER_LOG("❌ (-10) % 3 不为 -1");
                            abort();
                        }
                        if (!include::number::primitive::multiprecision::BigInt::fromi64(10).div(include::number::primitive::multiprecision::BigInt::fromi64(-3)).toi64(signedRaw) || signedRaw != -3LL) {
                            LOGGER_LOG("❌ 10 / (-3) 不为 -3");
                            abort();
                        }
                        if (!include::number::primitive::multiprecision::BigInt::fromi64(10).mod(include::number::primitive::multiprecision::BigInt::fromi64(-3)).toi64(signedRaw) || signedRaw != 1LL) {
                            LOGGER_LOG("❌ 10 % (-3) 不为 1");
                            abort();
                        }
                        if (!include::number::primitive::multiprecision::BigInt::fromi64(-10).div(include::number::primitive::multiprecision::BigInt::fromi64(-3)).toi64(signedRaw) || signedRaw != 3LL) {
                            LOGGER_LOG("❌ (-10) / (-3) 不为 3");
                            abort();
                        }
                        if (!include::number::primitive::multiprecision::BigInt::fromi64(-10).mod(include::number::primitive::multiprecision::BigInt::fromi64(-3)).toi64(signedRaw) || signedRaw != -1LL) {
                            LOGGER_LOG("❌ (-10) % (-3) 不为 -1");
                            abort();
                        }
                        if (!include::number::primitive::multiprecision::BigInt::fromi64(-3).div(include::number::primitive::multiprecision::BigInt::fromi64(10)).iszero()) {
                            LOGGER_LOG("❌ (-3) / 10 不为 0");
                            abort();
                        }
                        if (!include::number::primitive::multiprecision::BigInt::fromi64(-3).mod(include::number::primitive::multiprecision::BigInt::fromi64(10)).toi64(signedRaw) || signedRaw != -3LL) {
                            LOGGER_LOG("❌ (-3) % 10 不为 -3");
                            abort();
                        }
                        if (!include::number::primitive::multiprecision::BigInt::fromi64(3).div(include::number::primitive::multiprecision::BigInt::fromi64(-10)).iszero()) {
                            LOGGER_LOG("❌ 3 / (-10) 不为 0");
                            abort();
                        }
                        if (!include::number::primitive::multiprecision::BigInt::fromi64(3).mod(include::number::primitive::multiprecision::BigInt::fromi64(-10)).toi64(signedRaw) || signedRaw != 3LL) {
                            LOGGER_LOG("❌ 3 % (-10) 不为 3");
                            abort();
                        }
                        if (!include::number::primitive::multiprecision::BigInt::fromi64(-10).div(include::number::primitive::multiprecision::BigInt::fromi64(-5)).toi64(signedRaw) || signedRaw != 2LL) {
                            LOGGER_LOG("❌ (-10) / (-5) 不为 2");
                            abort();
                        }
                        if (!include::number::primitive::multiprecision::BigInt::fromi64(-10).mod(include::number::primitive::multiprecision::BigInt::fromi64(-5)).iszero()) {
                            LOGGER_LOG("❌ (-10) % (-5) 不为 0");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("符号矩阵 divmod") {
                        auto remainder = include::number::primitive::multiprecision::BigInt();
                        auto dividend = include::number::primitive::multiprecision::BigInt::fromi64(10);
                        auto divisor = include::number::primitive::multiprecision::BigInt::fromi64(3);
                        i64 quotientRaw = 0;
                        i64 remainderRaw = 0;

                        auto quotient = dividend.divmod(divisor, remainder);
                        if (!quotient.toi64(quotientRaw) || quotientRaw != 3LL) {
                            LOGGER_LOG("❌ 10 divmod 3 的商不为 3");
                            abort();
                        }
                        if (!remainder.toi64(remainderRaw) || remainderRaw != 1LL) {
                            LOGGER_LOG("❌ 10 divmod 3 的余数不为 1");
                            abort();
                        }
                        if (quotient.mul(divisor).add(remainder).compare(dividend) != 0) {
                            LOGGER_LOG("❌ 10 = q * d + r 不成立");
                            abort();
                        }

                        dividend.seti64(-10);
                        quotient = dividend.divmod(divisor, remainder);
                        if (!quotient.toi64(quotientRaw) || quotientRaw != -3LL) {
                            LOGGER_LOG("❌ (-10) divmod 3 的商不为 -3");
                            abort();
                        }
                        if (!remainder.toi64(remainderRaw) || remainderRaw != -1LL) {
                            LOGGER_LOG("❌ (-10) divmod 3 的余数不为 -1");
                            abort();
                        }
                        if (quotient.mul(divisor).add(remainder).compare(dividend) != 0) {
                            LOGGER_LOG("❌ -10 = q * d + r 不成立");
                            abort();
                        }

                        dividend.seti64(10);
                        divisor.seti64(-3);
                        quotient = dividend.divmod(divisor, remainder);
                        if (!quotient.toi64(quotientRaw) || quotientRaw != -3LL) {
                            LOGGER_LOG("❌ 10 divmod (-3) 的商不为 -3");
                            abort();
                        }
                        if (!remainder.toi64(remainderRaw) || remainderRaw != 1LL) {
                            LOGGER_LOG("❌ 10 divmod (-3) 的余数不为 1");
                            abort();
                        }
                        if (quotient.mul(divisor).add(remainder).compare(dividend) != 0) {
                            LOGGER_LOG("❌ 10 = q * (-3) + r 不成立");
                            abort();
                        }

                        dividend.seti64(-10);
                        quotient = dividend.divmod(divisor, remainder);
                        if (!quotient.toi64(quotientRaw) || quotientRaw != 3LL) {
                            LOGGER_LOG("❌ (-10) divmod (-3) 的商不为 3");
                            abort();
                        }
                        if (!remainder.toi64(remainderRaw) || remainderRaw != -1LL) {
                            LOGGER_LOG("❌ (-10) divmod (-3) 的余数不为 -1");
                            abort();
                        }
                        if (quotient.mul(divisor).add(remainder).compare(dividend) != 0) {
                            LOGGER_LOG("❌ -10 = q * (-3) + r 不成立");
                            abort();
                        }

                        dividend.seti64(3);
                        divisor.seti64(10);
                        quotient = dividend.divmod(divisor, remainder);
                        if (!quotient.iszero()) {
                            LOGGER_LOG("❌ 3 divmod 10 的商不为 0");
                            abort();
                        }
                        if (!remainder.toi64(remainderRaw) || remainderRaw != 3LL) {
                            LOGGER_LOG("❌ 3 divmod 10 的余数不为 3");
                            abort();
                        }

                        dividend.seti64(-3);
                        quotient = dividend.divmod(divisor, remainder);
                        if (!quotient.iszero()) {
                            LOGGER_LOG("❌ (-3) divmod 10 的商不为 0");
                            abort();
                        }
                        if (!remainder.toi64(remainderRaw) || remainderRaw != -3LL) {
                            LOGGER_LOG("❌ (-3) divmod 10 的余数不为 -3");
                            abort();
                        }

                        dividend.setu64(0);
                        remainder.seti64(99);
                        quotient = dividend.divmod(divisor, remainder);
                        if (!quotient.iszero() || remainder.getsign() != 0 || !remainder.iszero()) {
                            LOGGER_LOG("❌ 0 divmod 10 的商或余数不为 0");
                            abort();
                        }

                        dividend.seti64(10);
                        divisor.seti64(5);
                        quotient = dividend.divmod(divisor, remainder);
                        if (!quotient.toi64(quotientRaw) || quotientRaw != 2LL || remainder.getsign() != 0 || !remainder.iszero()) {
                            LOGGER_LOG("❌ 10 divmod 5 结果为 2 余 0 不正确");
                            abort();
                        }

                        dividend.seti64(-10);
                        quotient = dividend.divmod(divisor, remainder);
                        if (!quotient.toi64(quotientRaw) || quotientRaw != -2LL || remainder.getsign() != 0 || !remainder.iszero()) {
                            LOGGER_LOG("❌ (-10) divmod 5 结果为 -2 余 0 不正确");
                            abort();
                        }

                        dividend.seti64(10);
                        divisor.seti64(-5);
                        quotient = dividend.divmod(divisor, remainder);
                        if (!quotient.toi64(quotientRaw) || quotientRaw != -2LL || remainder.getsign() != 0 || !remainder.iszero()) {
                            LOGGER_LOG("❌ 10 divmod (-5) 结果为 -2 余 0 不正确");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("余数对象覆盖与除数不变") {
                        auto dividend = include::number::primitive::multiprecision::BigInt::fromu64(100);
                        const auto divisor = include::number::primitive::multiprecision::BigInt::fromu64(7);
                        auto remainder = include::number::primitive::multiprecision::BigInt();
                        remainder.setstr("999999999999999999999999999999", 10);

                        auto quotient = dividend.divmod(divisor, remainder);
                        u64 quotientRaw = 0;
                        u64 remainderRaw = 0;
                        if (!quotient.tou64(quotientRaw) || quotientRaw != 14ULL) {
                            LOGGER_LOG("❌ 100 divmod 7 的商不为 14");
                            abort();
                        }
                        if (!remainder.tou64(remainderRaw) || remainderRaw != 2ULL) {
                            LOGGER_LOG("❌ 100 divmod 7 的余数不为 2");
                            abort();
                        }
                        if (!divisor.tou64(remainderRaw) || remainderRaw != 7ULL) {
                            LOGGER_LOG("❌ divmod 修改了除数");
                            abort();
                        }
                        if (!dividend.tou64(remainderRaw) || remainderRaw != 100ULL) {
                            LOGGER_LOG("❌ divmod 修改了被除数");
                            abort();
                        }

                        remainder.setstr("123456789012345678901234567890", 10);
                        dividend.setu64(100);
                        quotient = dividend.divmod(include::number::primitive::multiprecision::BigInt::fromu64(5), remainder);
                        if (!quotient.tou64(quotientRaw) || quotientRaw != 20ULL) {
                            LOGGER_LOG("❌ 100 divmod 5 的商不为 20");
                            abort();
                        }
                        if (!remainder.iszero() || remainder.getsign() != 0) {
                            LOGGER_LOG("❌ 整除时旧余数未被覆盖为 0");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("大数单 limb 除数") {
                        auto dividend = include::number::primitive::multiprecision::BigInt();
                        auto divisor = include::number::primitive::multiprecision::BigInt::fromu64(3);
                        auto remainder = include::number::primitive::multiprecision::BigInt();
                        u64 quotientRaw = 0;
                        u64 remainderRaw = 0;

                        dividend.setstr("18446744073709551616", 10);
                        auto quotient = dividend.divmod(divisor, remainder);
                        if (!quotient.tou64(quotientRaw) || quotientRaw != 6148914691236517205ULL) {
                            LOGGER_LOG("❌ 2^64 divmod 3 的商不正确");
                            abort();
                        }
                        if (!remainder.tou64(remainderRaw) || remainderRaw != 1ULL) {
                            LOGGER_LOG("❌ 2^64 divmod 3 的余数不为 1");
                            abort();
                        }

                        dividend.setstr("18446744073709551615", 10);
                        quotient = dividend.divmod(divisor, remainder);
                        if (!quotient.tou64(quotientRaw) || quotientRaw != 6148914691236517205ULL) {
                            LOGGER_LOG("❌ (2^64-1) divmod 3 的商不正确");
                            abort();
                        }
                        if (!remainder.iszero()) {
                            LOGGER_LOG("❌ (2^64-1) divmod 3 的余数不为 0");
                            abort();
                        }

                        divisor.setu64(0xFFFFFFFFULL);
                        quotient = dividend.divmod(divisor, remainder);
                        if (!quotient.tou64(quotientRaw) || quotientRaw != 4294967297ULL) {
                            LOGGER_LOG("❌ (2^64-1) divmod (2^32-1) 的商不为 2^32+1");
                            abort();
                        }
                        if (!remainder.iszero()) {
                            LOGGER_LOG("❌ (2^64-1) divmod (2^32-1) 的余数不为 0");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("大数多 limb 除数") {
                        auto dividend = include::number::primitive::multiprecision::BigInt();
                        auto divisor = include::number::primitive::multiprecision::BigInt();
                        auto expected = include::number::primitive::multiprecision::BigInt();
                        auto remainder = include::number::primitive::multiprecision::BigInt();
                        u64 quotientRaw = 0;
                        u64 remainderRaw = 0;

                        dividend.setstr("340282366920938463463374607431768211455", 10);
                        divisor.setstr("18446744073709551617", 10);
                        auto quotient = dividend.divmod(divisor, remainder);
                        expected.setstr("18446744073709551615", 10);
                        if (quotient.compare(expected) != 0) {
                            LOGGER_LOG("❌ (2^128-1) divmod (2^64+1) 的商不为 2^64-1");
                            abort();
                        }
                        if (!remainder.iszero()) {
                            LOGGER_LOG("❌ (2^128-1) divmod (2^64+1) 的余数不为 0");
                            abort();
                        }
                        if (quotient.mul(divisor).add(remainder).compare(dividend) != 0) {
                            LOGGER_LOG("❌ (2^128-1) 的商余恒等式不成立");
                            abort();
                        }

                        dividend.setstr("340282366920938463610948560021444624406", 10);
                        divisor.setstr("18446744073709551619", 10);
                        quotient = dividend.divmod(divisor, remainder);
                        expected.setstr("18446744073709551621", 10);
                        if (quotient.compare(expected) != 0) {
                            LOGGER_LOG("❌ (2^64+3) 除法的商不为 2^64+5");
                            abort();
                        }
                        if (!remainder.tou64(remainderRaw) || remainderRaw != 7ULL) {
                            LOGGER_LOG("❌ (2^64+3) 除法的余数不为 7");
                            abort();
                        }
                        if (quotient.mul(divisor).add(remainder).compare(dividend) != 0) {
                            LOGGER_LOG("❌ (2^64+3) 除法的商余恒等式不成立");
                            abort();
                        }
                        char buffer[64];
                        if (!divisor.getstr(buffer, 64, 10) || strcmp(buffer, "18446744073709551619") != 0) {
                            LOGGER_LOG("❌ divmod 修改了多 limb 除数");
                            abort();
                        }

                        dividend.setstr("297105609428491265975789813763", 10);
                        divisor.setstr("59421121885698253195157962752", 10);
                        quotient = dividend.divmod(divisor, remainder);
                        if (!quotient.tou64(quotientRaw) || quotientRaw != 5ULL) {
                            LOGGER_LOG("❌ 顶 limb 高位除法的商不为 5");
                            abort();
                        }
                        if (!remainder.tou64(remainderRaw) || remainderRaw != 3ULL) {
                            LOGGER_LOG("❌ 顶 limb 高位除法的余数不为 3");
                            abort();
                        }
                        if (quotient.mul(divisor).add(remainder).compare(dividend) != 0) {
                            LOGGER_LOG("❌ 顶 limb 高位除法的商余恒等式不成立");
                            abort();
                        }

                        dividend.setstr("79228162514264337593543950336", 10);
                        divisor.setstr("18446744073709551616", 10);
                        quotient = dividend.divmod(divisor, remainder);
                        if (!quotient.tou64(quotientRaw) || quotientRaw != 4294967296ULL) {
                            LOGGER_LOG("❌ 2^96 divmod 2^64 的商不为 2^32");
                            abort();
                        }
                        if (!remainder.iszero()) {
                            LOGGER_LOG("❌ 2^96 divmod 2^64 的余数不为 0");
                            abort();
                        }

                        dividend.setstr("79228162514264337593543950341", 10);
                        quotient = dividend.divmod(divisor, remainder);
                        if (!quotient.tou64(quotientRaw) || quotientRaw != 4294967296ULL) {
                            LOGGER_LOG("❌ (2^96+5) divmod 2^64 的商不为 2^32");
                            abort();
                        }
                        if (!remainder.tou64(remainderRaw) || remainderRaw != 5ULL) {
                            LOGGER_LOG("❌ (2^96+5) divmod 2^64 的余数不为 5");
                            abort();
                        }

                        dividend.setstr("-340282366920938463610948560021444624406", 10);
                        divisor.setstr("18446744073709551619", 10);
                        quotient = dividend.divmod(divisor, remainder);
                        expected.setstr("-18446744073709551621", 10);
                        if (quotient.compare(expected) != 0) {
                            LOGGER_LOG("❌ 负数多 limb 除法的商不正确");
                            abort();
                        }
                        i64 remainderSigned = 0;
                        if (!remainder.toi64(remainderSigned) || remainderSigned != -7LL) {
                            LOGGER_LOG("❌ 负数多 limb 除法的余数不为 -7");
                            abort();
                        }
                        if (quotient.mul(divisor).add(remainder).compare(dividend) != 0) {
                            LOGGER_LOG("❌ 负数多 limb 除法的商余恒等式不成立");
                            abort();
                        }
                        if (dividend.div(divisor).compare(expected) != 0) {
                            LOGGER_LOG("❌ div 与大数 divmod 的商不一致");
                            abort();
                        }
                        if (!dividend.mod(divisor).toi64(remainderSigned) || remainderSigned != -7LL) {
                            LOGGER_LOG("❌ mod 与大数 divmod 的余数不一致");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("自除与自模") {
                        auto value = include::number::primitive::multiprecision::BigInt::fromu64(42);
                        value /= value;

                        u64 raw = 0;
                        if (!value.tou64(raw) || raw != 1ULL) {
                            LOGGER_LOG("❌ 42 /= 42 不为 1");
                            abort();
                        }

                        value.setu64(42);
                        value %= value;
                        if (!value.iszero()) {
                            LOGGER_LOG("❌ 42 %= 42 不为 0");
                            abort();
                        }

                        value.seti64(-42);
                        value /= value;
                        if (!value.tou64(raw) || raw != 1ULL || value.getsign() != 1) {
                            LOGGER_LOG("❌ (-42) /= (-42) 不为 1");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testShift() -> void {
                LOGGER_INDENT_BLOCK("移位") {
                    LOGGER_INDENT_BLOCK("shl") {
                        auto zero = include::number::primitive::multiprecision::BigInt::fromu64(0);
                        if (!zero.shl(123) || !zero.iszero()) {
                            LOGGER_LOG("❌ 0 shl 123 失败或不为 0");
                            abort();
                        }

                        auto value = include::number::primitive::multiprecision::BigInt::fromu64(1);
                        if (!value.shl(0)) {
                            LOGGER_LOG("❌ 1 shl 0 返回 false");
                            abort();
                        }
                        u64 raw = 0;
                        if (!value.tou64(raw) || raw != 1ULL) {
                            LOGGER_LOG("❌ 1 shl 0 结果不为 1");
                            abort();
                        }
                        if (!value.shl(31) || value.bitlen() != 32ULL) {
                            LOGGER_LOG("❌ 1 shl 31 后 bitlen 不为 32");
                            abort();
                        }
                        if (!value.tou64(raw) || raw != 0x80000000ULL) {
                            LOGGER_LOG("❌ 1 shl 31 结果不为 0x80000000");
                            abort();
                        }
                        if (!value.shl(1) || value.bitlen() != 33ULL) {
                            LOGGER_LOG("❌ 再 shl 1 后 bitlen 不为 33");
                            abort();
                        }
                        if (!value.tou64(raw) || raw != 0x100000000ULL) {
                            LOGGER_LOG("❌ 再 shl 1 结果不为 2^32");
                            abort();
                        }
                        if (!value.shl(32)) {
                            LOGGER_LOG("❌ 2^32 shl 32 返回 false");
                            abort();
                        }
                        char buffer[64];
                        if (!value.getstr(buffer, 64, 10) || strcmp(buffer, "18446744073709551616") != 0) {
                            LOGGER_LOG("❌ 2^32 shl 32 不为 2^64");
                            abort();
                        }
                        if (!value.shl(64)) {
                            LOGGER_LOG("❌ 2^64 shl 64 返回 false");
                            abort();
                        }
                        if (value.bitlen() != 129ULL) {
                            LOGGER_LOG("❌ 2^64 shl 64 后 bitlen 不为 129");
                            abort();
                        }

                        auto carry = include::number::primitive::multiprecision::BigInt::fromu64(0xFFFFFFFFULL);
                        if (!carry.shl(1)) {
                            LOGGER_LOG("❌ 0xFFFFFFFF shl 1 返回 false");
                            abort();
                        }
                        if (!carry.tou64(raw) || raw != 8589934590ULL) {
                            LOGGER_LOG("❌ 0xFFFFFFFF shl 1 结果不正确");
                            abort();
                        }

                        auto wide = include::number::primitive::multiprecision::BigInt::fromu64(0xFFFFFFFFFFFFFFFFULL);
                        if (!wide.shl(1)) {
                            LOGGER_LOG("❌ 0xFFFFFFFFFFFFFFFF shl 1 返回 false");
                            abort();
                        }
                        if (!wide.getstr(buffer, 64, 10) || strcmp(buffer, "36893488147419103230") != 0) {
                            LOGGER_LOG("❌ 0xFFFFFFFFFFFFFFFF shl 1 结果不正确");
                            abort();
                        }

                        auto negative = include::number::primitive::multiprecision::BigInt::fromi64(-3);
                        if (!negative.shl(2)) {
                            LOGGER_LOG("❌ -3 shl 2 返回 false");
                            abort();
                        }
                        i64 signedRaw = 0;
                        if (!negative.toi64(signedRaw) || signedRaw != -12LL) {
                            LOGGER_LOG("❌ -3 shl 2 不为 -12");
                            abort();
                        }

                        auto negativeOne = include::number::primitive::multiprecision::BigInt::fromi64(-1);
                        if (!negativeOne.shl(64)) {
                            LOGGER_LOG("❌ -1 shl 64 返回 false");
                            abort();
                        }
                        if (!negativeOne.getstr(buffer, 64, 10) || strcmp(buffer, "-18446744073709551616") != 0) {
                            LOGGER_LOG("❌ -1 shl 64 不为 -2^64");
                            abort();
                        }

                        auto roundtrip = include::number::primitive::multiprecision::BigInt::fromu64(1);
                        if (!roundtrip.shl(200) || roundtrip.bitlen() != 201ULL) {
                            LOGGER_LOG("❌ 1 shl 200 失败或 bitlen 不为 201");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("shr 正值") {
                        auto zero = include::number::primitive::multiprecision::BigInt::fromu64(0);
                        zero.shr(100);
                        if (!zero.iszero()) {
                            LOGGER_LOG("❌ 0 shr 100 不为 0");
                            abort();
                        }

                        auto value = include::number::primitive::multiprecision::BigInt::fromu64(8);
                        value.shr(0);
                        u64 raw = 0;
                        if (!value.tou64(raw) || raw != 8ULL) {
                            LOGGER_LOG("❌ 8 shr 0 不为 8");
                            abort();
                        }
                        value.shr(1);
                        if (!value.tou64(raw) || raw != 4ULL) {
                            LOGGER_LOG("❌ 8 shr 1 不为 4");
                            abort();
                        }
                        value.shr(2);
                        if (!value.tou64(raw) || raw != 1ULL) {
                            LOGGER_LOG("❌ 4 shr 2 不为 1");
                            abort();
                        }
                        value.shr(1);
                        if (!value.iszero()) {
                            LOGGER_LOG("❌ 1 shr 1 不为 0");
                            abort();
                        }

                        value.setu64(255);
                        value.shr(4);
                        if (!value.tou64(raw) || raw != 15ULL) {
                            LOGGER_LOG("❌ 255 shr 4 不为 15");
                            abort();
                        }

                        value.setu64(0xFFFFFFFFULL);
                        value.shr(31);
                        if (!value.tou64(raw) || raw != 1ULL) {
                            LOGGER_LOG("❌ 2^32-1 shr 31 不为 1");
                            abort();
                        }
                        value.shr(1);
                        if (!value.iszero()) {
                            LOGGER_LOG("❌ 1 shr 1 不为 0");
                            abort();
                        }

                        auto twoTo64 = include::number::primitive::multiprecision::BigInt();
                        twoTo64.setstr("18446744073709551616", 10);

                        auto shifted = twoTo64;
                        shifted.shr(32);
                        if (!shifted.tou64(raw) || raw != 4294967296ULL || shifted.bitlen() != 33ULL) {
                            LOGGER_LOG("❌ 2^64 shr 32 不为 2^32");
                            abort();
                        }

                        shifted = twoTo64;
                        shifted.shr(63);
                        if (!shifted.tou64(raw) || raw != 2ULL) {
                            LOGGER_LOG("❌ 2^64 shr 63 不为 2");
                            abort();
                        }

                        shifted = twoTo64;
                        shifted.shr(64);
                        if (!shifted.tou64(raw) || raw != 1ULL) {
                            LOGGER_LOG("❌ 2^64 shr 64 不为 1");
                            abort();
                        }

                        shifted = twoTo64;
                        shifted.shr(65);
                        if (!shifted.iszero()) {
                            LOGGER_LOG("❌ 2^64 shr 65 不为 0");
                            abort();
                        }

                        auto max64 = include::number::primitive::multiprecision::BigInt::fromu64(0xFFFFFFFFFFFFFFFFULL);
                        max64.shr(64);
                        if (!max64.iszero()) {
                            LOGGER_LOG("❌ 2^64-1 shr 64 不为 0");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("shr 负值") {
                        i64 signedRaw = 0;

                        auto value = include::number::primitive::multiprecision::BigInt::fromi64(-1);
                        value.shr(1);
                        if (!value.toi64(signedRaw) || signedRaw != -1LL) {
                            LOGGER_LOG("❌ -1 shr 1 不为 -1");
                            abort();
                        }
                        value.shr(1000);
                        if (!value.toi64(signedRaw) || signedRaw != -1LL) {
                            LOGGER_LOG("❌ -1 shr 1000 不为 -1");
                            abort();
                        }

                        value.seti64(-2);
                        value.shr(1);
                        if (!value.toi64(signedRaw) || signedRaw != -1LL) {
                            LOGGER_LOG("❌ -2 shr 1 不为 -1");
                            abort();
                        }
                        value.seti64(-3);
                        value.shr(1);
                        if (!value.toi64(signedRaw) || signedRaw != -2LL) {
                            LOGGER_LOG("❌ -3 shr 1 不为 -2");
                            abort();
                        }
                        value.seti64(-7);
                        value.shr(1);
                        if (!value.toi64(signedRaw) || signedRaw != -4LL) {
                            LOGGER_LOG("❌ -7 shr 1 不为 -4");
                            abort();
                        }
                        value.seti64(-8);
                        value.shr(3);
                        if (!value.toi64(signedRaw) || signedRaw != -1LL) {
                            LOGGER_LOG("❌ -8 shr 3 不为 -1");
                            abort();
                        }
                        value.seti64(-9);
                        value.shr(3);
                        if (!value.toi64(signedRaw) || signedRaw != -2LL) {
                            LOGGER_LOG("❌ -9 shr 3 不为 -2");
                            abort();
                        }
                        value.seti64(-7);
                        value.shr(3);
                        if (!value.toi64(signedRaw) || signedRaw != -1LL) {
                            LOGGER_LOG("❌ -7 shr 3 不为 -1");
                            abort();
                        }
                        value.seti64(-255);
                        value.shr(8);
                        if (!value.toi64(signedRaw) || signedRaw != -1LL) {
                            LOGGER_LOG("❌ -255 shr 8 不为 -1");
                            abort();
                        }
                        value.seti64(-256);
                        value.shr(8);
                        if (!value.toi64(signedRaw) || signedRaw != -1LL) {
                            LOGGER_LOG("❌ -256 shr 8 不为 -1");
                            abort();
                        }
                        value.seti64(-257);
                        value.shr(8);
                        if (!value.toi64(signedRaw) || signedRaw != -2LL) {
                            LOGGER_LOG("❌ -257 shr 8 不为 -2");
                            abort();
                        }

                        auto negativeTwoTo64 = include::number::primitive::multiprecision::BigInt();
                        negativeTwoTo64.setstr("-18446744073709551616", 10);

                        auto shifted = negativeTwoTo64;
                        shifted.shr(64);
                        if (!shifted.toi64(signedRaw) || signedRaw != -1LL) {
                            LOGGER_LOG("❌ -2^64 shr 64 不为 -1");
                            abort();
                        }

                        shifted = negativeTwoTo64;
                        shifted.shr(63);
                        if (!shifted.toi64(signedRaw) || signedRaw != -2LL) {
                            LOGGER_LOG("❌ -2^64 shr 63 不为 -2");
                            abort();
                        }

                        shifted = negativeTwoTo64;
                        shifted.shr(32);
                        char buffer[64];
                        if (!shifted.getstr(buffer, 64, 10) || strcmp(buffer, "-4294967296") != 0) {
                            LOGGER_LOG("❌ -2^64 shr 32 不为 -2^32");
                            abort();
                        }

                        auto roundtrip = include::number::primitive::multiprecision::BigInt::fromi64(-5);
                        if (!roundtrip.shl(10)) {
                            LOGGER_LOG("❌ -5 shl 10 返回 false");
                            abort();
                        }
                        roundtrip.shr(10);
                        if (!roundtrip.toi64(signedRaw) || signedRaw != -5LL) {
                            LOGGER_LOG("❌ -5 shl 10 shr 10 不为 -5");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testBitwise() -> void {
                LOGGER_INDENT_BLOCK("位运算") {
                    LOGGER_INDENT_BLOCK("andwith") {
                        i64 signedRaw = 0;

                        if (!include::number::primitive::multiprecision::BigInt::fromu64(0).andwith(include::number::primitive::multiprecision::BigInt::fromi64(-1)).iszero()) {
                            LOGGER_LOG("❌ 0 & -1 不为 0");
                            abort();
                        }
                        if (!include::number::primitive::multiprecision::BigInt::fromi64(-1).andwith(include::number::primitive::multiprecision::BigInt::fromu64(5)).toi64(signedRaw) || signedRaw != 5LL) {
                            LOGGER_LOG("❌ -1 & 5 不为 5");
                            abort();
                        }
                        if (!include::number::primitive::multiprecision::BigInt::fromu64(5).andwith(include::number::primitive::multiprecision::BigInt::fromi64(-1)).toi64(signedRaw) || signedRaw != 5LL) {
                            LOGGER_LOG("❌ 5 & -1 不为 5");
                            abort();
                        }
                        if (!include::number::primitive::multiprecision::BigInt::fromi64(-2).andwith(include::number::primitive::multiprecision::BigInt::fromi64(-3)).toi64(signedRaw) || signedRaw != -4LL) {
                            LOGGER_LOG("❌ -2 & -3 不为 -4");
                            abort();
                        }
                        if (!include::number::primitive::multiprecision::BigInt::fromu64(5).andwith(include::number::primitive::multiprecision::BigInt::fromu64(3)).toi64(signedRaw) || signedRaw != 1LL) {
                            LOGGER_LOG("❌ 5 & 3 不为 1");
                            abort();
                        }

                        auto max64 = include::number::primitive::multiprecision::BigInt::fromu64(0xFFFFFFFFFFFFFFFFULL);
                        auto max32 = include::number::primitive::multiprecision::BigInt::fromu64(0xFFFFFFFFULL);
                        u64 raw = 0;
                        if (!max64.andwith(max32).tou64(raw) || raw != 0xFFFFFFFFULL) {
                            LOGGER_LOG("❌ (2^64-1) & (2^32-1) 不为 2^32-1");
                            abort();
                        }

                        if (!max64.andwith(max64).tou64(raw) || raw != 0xFFFFFFFFFFFFFFFFULL) {
                            LOGGER_LOG("❌ x & x 不为 x");
                            abort();
                        }

                        auto twoTo64 = include::number::primitive::multiprecision::BigInt();
                        twoTo64.setstr("18446744073709551616", 10);
                        if (!twoTo64.neg().andwith(max32).iszero()) {
                            LOGGER_LOG("❌ -2^64 & (2^32-1) 不为 0");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("orwith") {
                        i64 signedRaw = 0;

                        if (!include::number::primitive::multiprecision::BigInt::fromu64(0).orwith(include::number::primitive::multiprecision::BigInt::fromu64(0)).iszero()) {
                            LOGGER_LOG("❌ 0 | 0 不为 0");
                            abort();
                        }
                        if (!include::number::primitive::multiprecision::BigInt::fromu64(0).orwith(include::number::primitive::multiprecision::BigInt::fromu64(5)).toi64(signedRaw) || signedRaw != 5LL) {
                            LOGGER_LOG("❌ 0 | 5 不为 5");
                            abort();
                        }
                        if (!include::number::primitive::multiprecision::BigInt::fromi64(-1).orwith(include::number::primitive::multiprecision::BigInt::fromu64(5)).toi64(signedRaw) || signedRaw != -1LL) {
                            LOGGER_LOG("❌ -1 | 5 不为 -1");
                            abort();
                        }
                        if (!include::number::primitive::multiprecision::BigInt::fromu64(5).orwith(include::number::primitive::multiprecision::BigInt::fromi64(-1)).toi64(signedRaw) || signedRaw != -1LL) {
                            LOGGER_LOG("❌ 5 | -1 不为 -1");
                            abort();
                        }
                        if (!include::number::primitive::multiprecision::BigInt::fromi64(-2).orwith(include::number::primitive::multiprecision::BigInt::fromi64(-3)).toi64(signedRaw) || signedRaw != -1LL) {
                            LOGGER_LOG("❌ -2 | -3 不为 -1");
                            abort();
                        }
                        if (!include::number::primitive::multiprecision::BigInt::fromu64(5).orwith(include::number::primitive::multiprecision::BigInt::fromu64(3)).toi64(signedRaw) || signedRaw != 7LL) {
                            LOGGER_LOG("❌ 5 | 3 不为 7");
                            abort();
                        }

                        auto high = include::number::primitive::multiprecision::BigInt::fromu64(0x100000000ULL);
                        auto low = include::number::primitive::multiprecision::BigInt::fromu64(0xFFFFFFFFULL);
                        u64 raw = 0;
                        if (!high.orwith(low).tou64(raw) || raw != 0x1FFFFFFFFULL) {
                            LOGGER_LOG("❌ 2^32 | (2^32-1) 不为 2^33-1");
                            abort();
                        }

                        auto max64 = include::number::primitive::multiprecision::BigInt::fromu64(0xFFFFFFFFFFFFFFFFULL);
                        if (!max64.orwith(max64).tou64(raw) || raw != 0xFFFFFFFFFFFFFFFFULL) {
                            LOGGER_LOG("❌ x | x 不为 x");
                            abort();
                        }

                        auto negative = include::number::primitive::multiprecision::BigInt();
                        negative.setstr("-18446744073709551616", 10);
                        auto result = negative.orwith(include::number::primitive::multiprecision::BigInt::fromu64(1));
                        char buffer[64];
                        if (!result.getstr(buffer, 64, 10) || strcmp(buffer, "-18446744073709551615") != 0) {
                            LOGGER_LOG("❌ -2^64 | 1 不为 -(2^64-1)");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("xorwith") {
                        i64 signedRaw = 0;

                        if (!include::number::primitive::multiprecision::BigInt::fromu64(0).xorwith(include::number::primitive::multiprecision::BigInt::fromu64(0)).iszero()) {
                            LOGGER_LOG("❌ 0 ^ 0 不为 0");
                            abort();
                        }
                        if (!include::number::primitive::multiprecision::BigInt::fromi64(5).xorwith(include::number::primitive::multiprecision::BigInt::fromi64(5)).iszero()) {
                            LOGGER_LOG("❌ 5 ^ 5 不为 0");
                            abort();
                        }
                        if (!include::number::primitive::multiprecision::BigInt::fromi64(-1).xorwith(include::number::primitive::multiprecision::BigInt::fromi64(-1)).iszero()) {
                            LOGGER_LOG("❌ -1 ^ -1 不为 0");
                            abort();
                        }
                        if (!include::number::primitive::multiprecision::BigInt::fromi64(-1).xorwith(include::number::primitive::multiprecision::BigInt::fromu64(5)).toi64(signedRaw) || signedRaw != -6LL) {
                            LOGGER_LOG("❌ -1 ^ 5 不为 -6");
                            abort();
                        }
                        if (!include::number::primitive::multiprecision::BigInt::fromu64(5).xorwith(include::number::primitive::multiprecision::BigInt::fromi64(-1)).toi64(signedRaw) || signedRaw != -6LL) {
                            LOGGER_LOG("❌ 5 ^ -1 不为 -6");
                            abort();
                        }
                        if (!include::number::primitive::multiprecision::BigInt::fromi64(-2).xorwith(include::number::primitive::multiprecision::BigInt::fromi64(-3)).toi64(signedRaw) || signedRaw != 3LL) {
                            LOGGER_LOG("❌ -2 ^ -3 不为 3");
                            abort();
                        }
                        if (!include::number::primitive::multiprecision::BigInt::fromu64(5).xorwith(include::number::primitive::multiprecision::BigInt::fromu64(3)).toi64(signedRaw) || signedRaw != 6LL) {
                            LOGGER_LOG("❌ 5 ^ 3 不为 6");
                            abort();
                        }

                        auto max64 = include::number::primitive::multiprecision::BigInt::fromu64(0xFFFFFFFFFFFFFFFFULL);
                        auto max32 = include::number::primitive::multiprecision::BigInt::fromu64(0xFFFFFFFFULL);
                        u64 raw = 0;
                        if (!max64.xorwith(max32).tou64(raw) || raw != 0xFFFFFFFF00000000ULL) {
                            LOGGER_LOG("❌ (2^64-1) ^ (2^32-1) 结果不正确");
                            abort();
                        }
                        if (!max64.xorwith(max64).iszero()) {
                            LOGGER_LOG("❌ x ^ x 不为 0");
                            abort();
                        }

                        auto twoTo64 = include::number::primitive::multiprecision::BigInt();
                        twoTo64.setstr("18446744073709551616", 10);
                        auto result = twoTo64.neg().xorwith(include::number::primitive::multiprecision::BigInt::fromi64(-1));
                        if (!result.tou64(raw) || raw != 0xFFFFFFFFFFFFFFFFULL) {
                            LOGGER_LOG("❌ (-2^64) ^ -1 不为 2^64-1");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("invert") {
                        i64 signedRaw = 0;

                        if (!include::number::primitive::multiprecision::BigInt::fromu64(0).invert().toi64(signedRaw) || signedRaw != -1LL) {
                            LOGGER_LOG("❌ ~0 不为 -1");
                            abort();
                        }
                        if (!include::number::primitive::multiprecision::BigInt::fromi64(-1).invert().iszero()) {
                            LOGGER_LOG("❌ ~(-1) 不为 0");
                            abort();
                        }
                        if (!include::number::primitive::multiprecision::BigInt::fromu64(5).invert().toi64(signedRaw) || signedRaw != -6LL) {
                            LOGGER_LOG("❌ ~5 不为 -6");
                            abort();
                        }
                        if (!include::number::primitive::multiprecision::BigInt::fromi64(-6).invert().toi64(signedRaw) || signedRaw != 5LL) {
                            LOGGER_LOG("❌ ~(-6) 不为 5");
                            abort();
                        }

                        auto max64 = include::number::primitive::multiprecision::BigInt::fromu64(0xFFFFFFFFFFFFFFFFULL);
                        const auto inverted = max64.invert();
                        char buffer[64];
                        if (!inverted.getstr(buffer, 64, 10) || strcmp(buffer, "-18446744073709551616") != 0) {
                            LOGGER_LOG("❌ ~(2^64-1) 不为 -2^64");
                            abort();
                        }
                        if (inverted.invert().compare(max64) != 0) {
                            LOGGER_LOG("❌ ~~(2^64-1) 不等于 2^64-1");
                            abort();
                        }

                        auto twoTo128 = include::number::primitive::multiprecision::BigInt();
                        twoTo128.setstr("340282366920938463463374607431768211456", 10);
                        const auto invertedBig = twoTo128.invert();
                        if (!invertedBig.getstr(buffer, 64, 10) || strcmp(buffer, "-340282366920938463463374607431768211457") != 0) {
                            LOGGER_LOG("❌ ~2^128 不为 -(2^128+1)");
                            abort();
                        }
                        if (invertedBig.invert().compare(twoTo128) != 0) {
                            LOGGER_LOG("❌ ~~2^128 不等于 2^128");
                            abort();
                        }

                        auto arbitrary = include::number::primitive::multiprecision::BigInt::fromi64(-123456789);
                        if (arbitrary.xorwith(include::number::primitive::multiprecision::BigInt::fromi64(-1)).compare(arbitrary.invert()) != 0) {
                            LOGGER_LOG("❌ x ^ -1 不等于 ~x");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testBitAccess() -> void {
                LOGGER_INDENT_BLOCK("位访问") {
                    LOGGER_INDENT_BLOCK("getbit") {
                        const auto zero = include::number::primitive::multiprecision::BigInt::fromu64(0);
                        if (zero.getbit(0) || zero.getbit(1) || zero.getbit(64) || zero.getbit(1000)) {
                            LOGGER_LOG("❌ 0 的 getbit 返回 true");
                            abort();
                        }

                        const auto ten = include::number::primitive::multiprecision::BigInt::fromu64(10);
                        if (ten.getbit(0) || !ten.getbit(1) || ten.getbit(2) || !ten.getbit(3) || ten.getbit(4)) {
                            LOGGER_LOG("❌ 10 的 getbit 结果不正确");
                            abort();
                        }

                        auto twoTo64 = include::number::primitive::multiprecision::BigInt();
                        twoTo64.setstr("18446744073709551616", 10);
                        if (!twoTo64.getbit(64) || twoTo64.getbit(63) || twoTo64.getbit(65)) {
                            LOGGER_LOG("❌ 2^64 的 getbit 结果不正确");
                            abort();
                        }

                        const auto max32 = include::number::primitive::multiprecision::BigInt::fromu64(0xFFFFFFFFULL);
                        if (!max32.getbit(31) || max32.getbit(32)) {
                            LOGGER_LOG("❌ 2^32-1 的 getbit 结果不正确");
                            abort();
                        }

                        const auto negativeOne = include::number::primitive::multiprecision::BigInt::fromi64(-1);
                        if (!negativeOne.getbit(0) || !negativeOne.getbit(1) || !negativeOne.getbit(31) || !negativeOne.getbit(32) || !negativeOne.getbit(63) || !negativeOne.getbit(64) || !negativeOne.getbit(1000)) {
                            LOGGER_LOG("❌ -1 的高位 getbit 返回 false");
                            abort();
                        }

                        const auto negativeTwo = include::number::primitive::multiprecision::BigInt::fromi64(-2);
                        if (negativeTwo.getbit(0) || !negativeTwo.getbit(1) || !negativeTwo.getbit(2) || !negativeTwo.getbit(31) || !negativeTwo.getbit(32) || !negativeTwo.getbit(1000)) {
                            LOGGER_LOG("❌ -2 的 getbit 结果不正确");
                            abort();
                        }

                        auto negativeTwoTo64 = include::number::primitive::multiprecision::BigInt();
                        negativeTwoTo64.setstr("-18446744073709551616", 10);
                        if (negativeTwoTo64.getbit(0) || negativeTwoTo64.getbit(63) || !negativeTwoTo64.getbit(64) || !negativeTwoTo64.getbit(65) || !negativeTwoTo64.getbit(1000)) {
                            LOGGER_LOG("❌ -2^64 的 getbit 结果不正确");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("setbit") {
                        auto value = include::number::primitive::multiprecision::BigInt::fromu64(0);
                        value.setbit(0);

                        u64 raw = 0;
                        if (!value.tou64(raw) || raw != 1ULL) {
                            LOGGER_LOG("❌ 0 setbit 0 不为 1");
                            abort();
                        }
                        value.setbit(0);
                        if (!value.tou64(raw) || raw != 1ULL) {
                            LOGGER_LOG("❌ 重复 setbit 0 改变了值");
                            abort();
                        }
                        value.setbit(5);
                        if (!value.tou64(raw) || raw != 33ULL) {
                            LOGGER_LOG("❌ setbit 5 后不为 33");
                            abort();
                        }

                        auto large = include::number::primitive::multiprecision::BigInt::fromu64(0);
                        large.setbit(100);
                        if (large.bitlen() != 101ULL || !large.getbit(100) || large.getbit(99) || large.getbit(101)) {
                            LOGGER_LOG("❌ 0 setbit 100 结果不正确");
                            abort();
                        }
                        large.clearbit(100);
                        if (!large.iszero() || large.getsign() != 0) {
                            LOGGER_LOG("❌ 清除 bit 100 后不为 0");
                            abort();
                        }

                        auto negativeOne = include::number::primitive::multiprecision::BigInt::fromi64(-1);
                        negativeOne.setbit(0);
                        negativeOne.setbit(100);
                        char buffer[64];
                        if (!negativeOne.getstr(buffer, 64, 10) || strcmp(buffer, "-1") != 0) {
                            LOGGER_LOG("❌ -1 setbit 0 或 100 改变了值");
                            abort();
                        }

                        auto negative1025 = include::number::primitive::multiprecision::BigInt::fromi64(-1025);
                        negative1025.setbit(10);
                        i64 signedRaw = 0;
                        if (!negative1025.toi64(signedRaw) || signedRaw != -1LL) {
                            LOGGER_LOG("❌ -1025 setbit 10 不为 -1");
                            abort();
                        }

                        auto negativeTwoTo32 = include::number::primitive::multiprecision::BigInt();
                        negativeTwoTo32.setstr("-4294967296", 10);
                        negativeTwoTo32.setbit(0);
                        if (!negativeTwoTo32.getstr(buffer, 64, 10) || strcmp(buffer, "-4294967295") != 0) {
                            LOGGER_LOG("❌ -2^32 setbit 0 不为 -(2^32-1)");
                            abort();
                        }

                        auto negativeTwoTo64 = include::number::primitive::multiprecision::BigInt();
                        negativeTwoTo64.setstr("-18446744073709551616", 10);
                        negativeTwoTo64.setbit(63);
                        if (!negativeTwoTo64.getstr(buffer, 64, 10) || strcmp(buffer, "-9223372036854775808") != 0) {
                            LOGGER_LOG("❌ -2^64 setbit 63 不为 -2^63");
                            abort();
                        }

                        negativeTwoTo64.setstr("-18446744073709551616", 10);
                        negativeTwoTo64.setbit(0);
                        if (!negativeTwoTo64.getstr(buffer, 64, 10) || strcmp(buffer, "-18446744073709551615") != 0) {
                            LOGGER_LOG("❌ -2^64 setbit 0 不为 -(2^64-1)");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("clearbit") {
                        auto value = include::number::primitive::multiprecision::BigInt::fromu64(33);
                        value.clearbit(5);

                        u64 raw = 0;
                        if (!value.tou64(raw) || raw != 1ULL) {
                            LOGGER_LOG("❌ 33 clearbit 5 不为 1");
                            abort();
                        }
                        value.clearbit(5);
                        if (!value.tou64(raw) || raw != 1ULL) {
                            LOGGER_LOG("❌ 重复 clearbit 5 改变了值");
                            abort();
                        }
                        value.clearbit(0);
                        if (!value.iszero() || value.getsign() != 0) {
                            LOGGER_LOG("❌ 1 clearbit 0 不为 0");
                            abort();
                        }

                        auto large = include::number::primitive::multiprecision::BigInt::fromu64(0);
                        large.setbit(100);
                        large.setbit(0);
                        large.clearbit(100);
                        if (!large.tou64(raw) || raw != 1ULL || large.bitlen() != 1ULL) {
                            LOGGER_LOG("❌ 清除高位后结果不为 1");
                            abort();
                        }
                        large.clearbit(0);
                        if (!large.iszero()) {
                            LOGGER_LOG("❌ 清除最后一位后不为 0");
                            abort();
                        }

                        auto zero = include::number::primitive::multiprecision::BigInt::fromu64(0);
                        zero.clearbit(10);
                        if (!zero.iszero() || zero.getsign() != 0) {
                            LOGGER_LOG("❌ 0 clearbit 10 不为 0");
                            abort();
                        }

                        i64 signedRaw = 0;
                        auto negativeOne = include::number::primitive::multiprecision::BigInt::fromi64(-1);
                        negativeOne.clearbit(0);
                        if (!negativeOne.toi64(signedRaw) || signedRaw != -2LL) {
                            LOGGER_LOG("❌ -1 clearbit 0 不为 -2");
                            abort();
                        }

                        negativeOne.seti64(-1);
                        negativeOne.clearbit(10);
                        if (!negativeOne.toi64(signedRaw) || signedRaw != -1025LL) {
                            LOGGER_LOG("❌ -1 clearbit 10 不为 -1025");
                            abort();
                        }

                        auto negativeTwo = include::number::primitive::multiprecision::BigInt::fromi64(-2);
                        negativeTwo.clearbit(0);
                        if (!negativeTwo.toi64(signedRaw) || signedRaw != -2LL) {
                            LOGGER_LOG("❌ -2 clearbit 0 改变了值");
                            abort();
                        }
                        negativeTwo.clearbit(1);
                        if (!negativeTwo.toi64(signedRaw) || signedRaw != -4LL) {
                            LOGGER_LOG("❌ -2 clearbit 1 不为 -4");
                            abort();
                        }

                        auto negativeTwoTo64 = include::number::primitive::multiprecision::BigInt();
                        negativeTwoTo64.setstr("-18446744073709551616", 10);
                        negativeTwoTo64.clearbit(0);
                        char buffer[64];
                        if (!negativeTwoTo64.getstr(buffer, 64, 10) || strcmp(buffer, "-18446744073709551616") != 0) {
                            LOGGER_LOG("❌ -2^64 clearbit 0 改变了值");
                            abort();
                        }
                        negativeTwoTo64.clearbit(64);
                        if (!negativeTwoTo64.getstr(buffer, 64, 10) || strcmp(buffer, "-36893488147419103232") != 0) {
                            LOGGER_LOG("❌ -2^64 clearbit 64 不为 -2^65");
                            abort();
                        }

                        negativeOne.seti64(-1);
                        negativeOne.clearbit(100);
                        if (!negativeOne.getstr(buffer, 64, 10) || strcmp(buffer, "-1267650600228229401496703205377") != 0) {
                            LOGGER_LOG("❌ -1 clearbit 100 不为 -(2^100+1)");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testOperator() -> void {
                LOGGER_INDENT_BLOCK("运算符") {
                    LOGGER_INDENT_BLOCK("算术") {
                        i64 signedRaw = 0;

                        if (!(include::number::primitive::multiprecision::BigInt::fromi64(5) + include::number::primitive::multiprecision::BigInt::fromi64(3)).toi64(signedRaw) || signedRaw != 8LL) {
                            LOGGER_LOG("❌ 5 + 3 不为 8");
                            abort();
                        }
                        if (!(include::number::primitive::multiprecision::BigInt::fromi64(5) - include::number::primitive::multiprecision::BigInt::fromi64(3)).toi64(signedRaw) || signedRaw != 2LL) {
                            LOGGER_LOG("❌ 5 - 3 不为 2");
                            abort();
                        }
                        if (!(include::number::primitive::multiprecision::BigInt::fromi64(5) * include::number::primitive::multiprecision::BigInt::fromi64(3)).toi64(signedRaw) || signedRaw != 15LL) {
                            LOGGER_LOG("❌ 5 * 3 不为 15");
                            abort();
                        }
                        if (!(include::number::primitive::multiprecision::BigInt::fromi64(10) / include::number::primitive::multiprecision::BigInt::fromi64(3)).toi64(signedRaw) || signedRaw != 3LL) {
                            LOGGER_LOG("❌ 10 / 3 不为 3");
                            abort();
                        }
                        if (!(include::number::primitive::multiprecision::BigInt::fromi64(10) % include::number::primitive::multiprecision::BigInt::fromi64(3)).toi64(signedRaw) || signedRaw != 1LL) {
                            LOGGER_LOG("❌ 10 % 3 不为 1");
                            abort();
                        }
                        if (!(include::number::primitive::multiprecision::BigInt::fromi64(-10) / include::number::primitive::multiprecision::BigInt::fromi64(3)).toi64(signedRaw) || signedRaw != -3LL) {
                            LOGGER_LOG("❌ (-10) / 3 不为 -3");
                            abort();
                        }
                        if (!(include::number::primitive::multiprecision::BigInt::fromi64(-10) % include::number::primitive::multiprecision::BigInt::fromi64(3)).toi64(signedRaw) || signedRaw != -1LL) {
                            LOGGER_LOG("❌ (-10) % 3 不为 -1");
                            abort();
                        }
                        if (!(-include::number::primitive::multiprecision::BigInt::fromi64(5)).toi64(signedRaw) || signedRaw != -5LL) {
                            LOGGER_LOG("❌ 一元 - 作用于 5 不为 -5");
                            abort();
                        }
                        if (!(-include::number::primitive::multiprecision::BigInt::fromi64(-5)).toi64(signedRaw) || signedRaw != 5LL) {
                            LOGGER_LOG("❌ 一元 - 作用于 -5 不为 5");
                            abort();
                        }
                        if ((-include::number::primitive::multiprecision::BigInt::fromu64(0)).getsign() != 0) {
                            LOGGER_LOG("❌ 一元 - 作用于 0 的 getsign 不为 0");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("复合赋值") {
                        auto value = include::number::primitive::multiprecision::BigInt::fromi64(5);
                        i64 signedRaw = 0;

                        value += include::number::primitive::multiprecision::BigInt::fromi64(3);
                        if (!value.toi64(signedRaw) || signedRaw != 8LL) {
                            LOGGER_LOG("❌ += 结果不为 8");
                            abort();
                        }
                        value -= include::number::primitive::multiprecision::BigInt::fromi64(2);
                        if (!value.toi64(signedRaw) || signedRaw != 6LL) {
                            LOGGER_LOG("❌ -= 结果不为 6");
                            abort();
                        }
                        value *= include::number::primitive::multiprecision::BigInt::fromi64(3);
                        if (!value.toi64(signedRaw) || signedRaw != 18LL) {
                            LOGGER_LOG("❌ *= 结果不为 18");
                            abort();
                        }
                        value /= include::number::primitive::multiprecision::BigInt::fromi64(4);
                        if (!value.toi64(signedRaw) || signedRaw != 4LL) {
                            LOGGER_LOG("❌ /= 结果不为 4");
                            abort();
                        }
                        value %= include::number::primitive::multiprecision::BigInt::fromi64(3);
                        if (!value.toi64(signedRaw) || signedRaw != 1LL) {
                            LOGGER_LOG("❌ %= 结果不为 1");
                            abort();
                        }

                        auto alias = include::number::primitive::multiprecision::BigInt::fromi64(7);
                        alias += alias;
                        if (!alias.toi64(signedRaw) || signedRaw != 14LL) {
                            LOGGER_LOG("❌ x += x 结果不为 14");
                            abort();
                        }
                        alias -= alias;
                        if (!alias.iszero()) {
                            LOGGER_LOG("❌ x -= x 结果不为 0");
                            abort();
                        }

                        alias.seti64(-3);
                        alias *= alias;
                        if (!alias.toi64(signedRaw) || signedRaw != 9LL) {
                            LOGGER_LOG("❌ (-3) *= (-3) 结果不为 9");
                            abort();
                        }

                        auto selfDiv = include::number::primitive::multiprecision::BigInt::fromi64(42);
                        selfDiv /= selfDiv;
                        u64 raw = 0;
                        if (!selfDiv.tou64(raw) || raw != 1ULL) {
                            LOGGER_LOG("❌ x /= x 结果不为 1");
                            abort();
                        }

                        auto selfMod = include::number::primitive::multiprecision::BigInt::fromi64(42);
                        selfMod %= selfMod;
                        if (!selfMod.iszero()) {
                            LOGGER_LOG("❌ x %= x 结果不为 0");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("比较") {
                        const auto five = include::number::primitive::multiprecision::BigInt::fromi64(5);
                        const auto alsoFive = include::number::primitive::multiprecision::BigInt::fromi64(5);
                        const auto three = include::number::primitive::multiprecision::BigInt::fromi64(3);
                        const auto negativeFive = include::number::primitive::multiprecision::BigInt::fromi64(-5);

                        if (!(five == alsoFive)) {
                            LOGGER_LOG("❌ 相等时 == 返回 false");
                            abort();
                        }
                        if (five != alsoFive) {
                            LOGGER_LOG("❌ 相等时 != 返回 true");
                            abort();
                        }
                        if (five == three) {
                            LOGGER_LOG("❌ 不等时 == 返回 true");
                            abort();
                        }
                        if (!(five != three)) {
                            LOGGER_LOG("❌ 不等时 != 返回 false");
                            abort();
                        }
                        if (!(three < five) || five < three) {
                            LOGGER_LOG("❌ < 结果不正确");
                            abort();
                        }
                        if (!(five <= alsoFive) || !(three <= five) || five <= three) {
                            LOGGER_LOG("❌ <= 结果不正确");
                            abort();
                        }
                        if (!(five > three) || three > five) {
                            LOGGER_LOG("❌ > 结果不正确");
                            abort();
                        }
                        if (!(five >= alsoFive) || !(five >= three) || three >= five) {
                            LOGGER_LOG("❌ >= 结果不正确");
                            abort();
                        }
                        if (!(negativeFive < three)) {
                            LOGGER_LOG("❌ -5 < 3 返回 false");
                            abort();
                        }
                        if (negativeFive >= three) {
                            LOGGER_LOG("❌ -5 >= 3 返回 true");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("位运算") {
                        i64 signedRaw = 0;

                        if (!(include::number::primitive::multiprecision::BigInt::fromi64(-2) & include::number::primitive::multiprecision::BigInt::fromi64(-3)).toi64(signedRaw) || signedRaw != -4LL) {
                            LOGGER_LOG("❌ (-2) & (-3) 不为 -4");
                            abort();
                        }
                        if (!(include::number::primitive::multiprecision::BigInt::fromi64(-2) | include::number::primitive::multiprecision::BigInt::fromi64(-3)).toi64(signedRaw) || signedRaw != -1LL) {
                            LOGGER_LOG("❌ (-2) | (-3) 不为 -1");
                            abort();
                        }
                        if (!(include::number::primitive::multiprecision::BigInt::fromi64(-2) ^ include::number::primitive::multiprecision::BigInt::fromi64(-3)).toi64(signedRaw) || signedRaw != 3LL) {
                            LOGGER_LOG("❌ (-2) ^ (-3) 不为 3");
                            abort();
                        }
                        if (!(include::number::primitive::multiprecision::BigInt::fromi64(5) ^ include::number::primitive::multiprecision::BigInt::fromi64(-1)).toi64(signedRaw) || signedRaw != -6LL) {
                            LOGGER_LOG("❌ 5 ^ (-1) 不为 -6");
                            abort();
                        }
                        if (!(~include::number::primitive::multiprecision::BigInt::fromi64(5)).toi64(signedRaw) || signedRaw != -6LL) {
                            LOGGER_LOG("❌ ~5 不为 -6");
                            abort();
                        }
                        if (!(~include::number::primitive::multiprecision::BigInt::fromi64(-6)).toi64(signedRaw) || signedRaw != 5LL) {
                            LOGGER_LOG("❌ ~(-6) 不为 5");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("复合位赋值") {
                        auto value = include::number::primitive::multiprecision::BigInt::fromi64(0xF0);
                        i64 signedRaw = 0;

                        value &= include::number::primitive::multiprecision::BigInt::fromi64(0x3C);
                        if (!value.toi64(signedRaw) || signedRaw != 0x30LL) {
                            LOGGER_LOG("❌ 0xF0 &= 0x3C 不为 0x30");
                            abort();
                        }
                        value |= include::number::primitive::multiprecision::BigInt::fromi64(0x0F);
                        if (!value.toi64(signedRaw) || signedRaw != 0x3FLL) {
                            LOGGER_LOG("❌ |= 0x0F 不为 0x3F");
                            abort();
                        }
                        value ^= include::number::primitive::multiprecision::BigInt::fromi64(0x0F);
                        if (!value.toi64(signedRaw) || signedRaw != 0x30LL) {
                            LOGGER_LOG("❌ ^= 0x0F 不为 0x30");
                            abort();
                        }

                        auto alias = include::number::primitive::multiprecision::BigInt::fromi64(-5);
                        alias &= alias;
                        if (!alias.toi64(signedRaw) || signedRaw != -5LL) {
                            LOGGER_LOG("❌ x &= x 改变了值");
                            abort();
                        }
                        alias |= alias;
                        if (!alias.toi64(signedRaw) || signedRaw != -5LL) {
                            LOGGER_LOG("❌ x |= x 改变了值");
                            abort();
                        }
                        alias ^= alias;
                        if (!alias.iszero()) {
                            LOGGER_LOG("❌ x ^= x 不为 0");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
        }
    }

    auto BigInt_test() -> void {
        LOGGER_INDENT_BLOCK("BigInt 测试") {
            Internal::testLifetime();
            Internal::testFrom();
            Internal::testTo();
            Internal::testString();
            Internal::testQuery();
            Internal::testArithmetic();
            Internal::testDivision();
            Internal::testShift();
            Internal::testBitwise();
            Internal::testBitAccess();
            Internal::testOperator();
        }
    }
}