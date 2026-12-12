#include "../../../../include/nadir/chrono/primitive/MonotonicInstant.hpp"
#include "../../../../include/nadir/chrono/primitive/Duration.hpp"
#include "../../../../common/CommonLogger.hpp"

#include <stdlib.h>

namespace Nadir::test::chrono::primitive {
    namespace {
        namespace Internal {
            auto testLifetime() -> void {
                LOGGER_INDENT_BLOCK("生命周期") {
                    LOGGER_INDENT_BLOCK("按纳秒构造") {
                        include::chrono::primitive::MonotonicInstant instant(1234567890);

                        if (instant.tons() != 1234567890) {
                            LOGGER_LOG("❌ tons 返回 %lld", instant.tons());
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testNow() -> void {
                LOGGER_INDENT_BLOCK("now") {
                    LOGGER_INDENT_BLOCK("两次调用单调不减") {
                        const include::chrono::primitive::MonotonicInstant first = include::chrono::primitive::MonotonicInstant::now();
                        const include::chrono::primitive::MonotonicInstant second = include::chrono::primitive::MonotonicInstant::now();

                        LOGGER_LOG("first = %lld，second = %lld", first.tons(), second.tons());

                        if (first > second) {
                            LOGGER_LOG("❌ 两次 now 出现回退");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testAddSub() -> void {
                LOGGER_INDENT_BLOCK("add 与 sub") {
                    LOGGER_INDENT_BLOCK("add") {
                        const include::chrono::primitive::MonotonicInstant instant = include::chrono::primitive::MonotonicInstant(1000).add(include::chrono::primitive::Duration(500));

                        if (instant.tons() != 1500) {
                            LOGGER_LOG("❌ add 结果 %lld，期望 1500", instant.tons());
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("sub") {
                        const include::chrono::primitive::MonotonicInstant instant = include::chrono::primitive::MonotonicInstant(1000).sub(include::chrono::primitive::Duration(500));

                        if (instant.tons() != 500) {
                            LOGGER_LOG("❌ sub 结果 %lld，期望 500", instant.tons());
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("add 与 sub 互逆") {
                        const include::chrono::primitive::MonotonicInstant original(7000);
                        const include::chrono::primitive::Duration delta(2500);

                        if (!original.add(delta).sub(delta).equal(original)) {
                            LOGGER_LOG("❌ (i + d) - d 不等于 i");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testDiff() -> void {
                LOGGER_INDENT_BLOCK("diff") {
                    LOGGER_INDENT_BLOCK("两个 Instant 之差") {
                        const include::chrono::primitive::Duration duration = include::chrono::primitive::MonotonicInstant(3000).diff(include::chrono::primitive::MonotonicInstant(1000));

                        if (duration.tons() != 2000) {
                            LOGGER_LOG("❌ diff 结果 %lld，期望 2000", duration.tons());
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("顺序反转得到负值") {
                        const include::chrono::primitive::Duration duration = include::chrono::primitive::MonotonicInstant(1000).diff(include::chrono::primitive::MonotonicInstant(3000));

                        if (duration.tons() != -2000) {
                            LOGGER_LOG("❌ diff 结果 %lld，期望 -2000", duration.tons());
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("自减为零") {
                        const include::chrono::primitive::MonotonicInstant instant(3000);

                        if (!instant.diff(instant).equal(include::chrono::primitive::Duration(0))) {
                            LOGGER_LOG("❌ i.diff(i) 不为零");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("反对称") {
                        const include::chrono::primitive::MonotonicInstant left(3000);
                        const include::chrono::primitive::MonotonicInstant right(1000);

                        if (!left.diff(right).equal(right.diff(left).neg())) {
                            LOGGER_LOG("❌ i.diff(j) 不等于 -j.diff(i)");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testCompare() -> void {
                LOGGER_INDENT_BLOCK("比较") {
                    LOGGER_INDENT_BLOCK("equal") {
                        if (!include::chrono::primitive::MonotonicInstant(100).equal(include::chrono::primitive::MonotonicInstant(100))) {
                            LOGGER_LOG("❌ 相等时 equal 返回 false");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("less") {
                        if (!include::chrono::primitive::MonotonicInstant(100).less(include::chrono::primitive::MonotonicInstant(200))) {
                            LOGGER_LOG("❌ less 返回 false");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("greater") {
                        if (!include::chrono::primitive::MonotonicInstant(200).greater(include::chrono::primitive::MonotonicInstant(100))) {
                            LOGGER_LOG("❌ greater 返回 false");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("顺序与 diff 符号一致") {
                        const include::chrono::primitive::MonotonicInstant left(100);
                        const include::chrono::primitive::MonotonicInstant right(200);

                        if (left.less(right) != left.diff(right).less(include::chrono::primitive::Duration(0))) {
                            LOGGER_LOG("❌ i < j 与 i.diff(j) < 0 不一致");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testOperator() -> void {
                LOGGER_INDENT_BLOCK("运算符") {
                    LOGGER_INDENT_BLOCK("+") {
                        if ((include::chrono::primitive::MonotonicInstant(1000) + include::chrono::primitive::Duration(500)).tons() != 1500) {
                            LOGGER_LOG("❌ + 结果不为 1500");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("- Duration") {
                        if ((include::chrono::primitive::MonotonicInstant(1000) - include::chrono::primitive::Duration(500)).tons() != 500) {
                            LOGGER_LOG("❌ - Duration 结果不为 500");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("- Instant") {
                        if ((include::chrono::primitive::MonotonicInstant(3000) - include::chrono::primitive::MonotonicInstant(1000)).tons() != 2000) {
                            LOGGER_LOG("❌ - Instant 结果不为 2000");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("+=") {
                        include::chrono::primitive::MonotonicInstant instant(1000);
                        instant += include::chrono::primitive::Duration(500);

                        if (instant.tons() != 1500) {
                            LOGGER_LOG("❌ += 结果 %lld", instant.tons());
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("-=") {
                        include::chrono::primitive::MonotonicInstant instant(1000);
                        instant -= include::chrono::primitive::Duration(500);

                        if (instant.tons() != 500) {
                            LOGGER_LOG("❌ -= 结果 %lld", instant.tons());
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("==") {
                        if (include::chrono::primitive::MonotonicInstant(100) != include::chrono::primitive::MonotonicInstant(100)) {
                            LOGGER_LOG("❌ 相等时 == 返回 false");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("!=") {
                        if (include::chrono::primitive::MonotonicInstant(100) == include::chrono::primitive::MonotonicInstant(200)) {
                            LOGGER_LOG("❌ 不等时 != 返回 false");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("<") {
                        if (include::chrono::primitive::MonotonicInstant(100) >= include::chrono::primitive::MonotonicInstant(200)) {
                            LOGGER_LOG("❌ 100 < 200 返回 false");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("<=") {
                        if (include::chrono::primitive::MonotonicInstant(100) > include::chrono::primitive::MonotonicInstant(100)) {
                            LOGGER_LOG("❌ 相等时 <= 返回 false");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK(">") {
                        if (include::chrono::primitive::MonotonicInstant(200) <= include::chrono::primitive::MonotonicInstant(100)) {
                            LOGGER_LOG("❌ 200 > 100 返回 false");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK(">=") {
                        if (include::chrono::primitive::MonotonicInstant(100) < include::chrono::primitive::MonotonicInstant(100)) {
                            LOGGER_LOG("❌ 相等时 >= 返回 false");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
        }
    }

    auto MonotonicInstant_test() -> void {
        LOGGER_INDENT_BLOCK("MonotonicInstant 测试") {
            Internal::testLifetime();
            Internal::testNow();
            Internal::testAddSub();
            Internal::testDiff();
            Internal::testCompare();
            Internal::testOperator();
        }
    }
}