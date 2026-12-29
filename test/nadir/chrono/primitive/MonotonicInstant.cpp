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
                        MonotonicInstant instant(1234567890);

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
                        const MonotonicInstant first = MonotonicInstant::now();
                        const MonotonicInstant second = MonotonicInstant::now();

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
                        const MonotonicInstant instant = MonotonicInstant(1000).add(Duration(500));

                        if (instant.tons() != 1500) {
                            LOGGER_LOG("❌ add 结果 %lld，期望 1500", instant.tons());
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("sub") {
                        const MonotonicInstant instant = MonotonicInstant(1000).sub(Duration(500));

                        if (instant.tons() != 500) {
                            LOGGER_LOG("❌ sub 结果 %lld，期望 500", instant.tons());
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("add 与 sub 互逆") {
                        const MonotonicInstant original(7000);
                        const Duration delta(2500);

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
                        const Duration duration = MonotonicInstant(3000).diff(MonotonicInstant(1000));

                        if (duration.tons() != 2000) {
                            LOGGER_LOG("❌ diff 结果 %lld，期望 2000", duration.tons());
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("顺序反转得到负值") {
                        const Duration duration = MonotonicInstant(1000).diff(MonotonicInstant(3000));

                        if (duration.tons() != -2000) {
                            LOGGER_LOG("❌ diff 结果 %lld，期望 -2000", duration.tons());
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("自减为零") {
                        const MonotonicInstant instant(3000);

                        if (!instant.diff(instant).equal(Duration(0))) {
                            LOGGER_LOG("❌ i.diff(i) 不为零");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("反对称") {
                        const MonotonicInstant left(3000);
                        const MonotonicInstant right(1000);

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
                        if (!MonotonicInstant(100).equal(MonotonicInstant(100))) {
                            LOGGER_LOG("❌ 相等时 equal 返回 false");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("less") {
                        if (!MonotonicInstant(100).less(MonotonicInstant(200))) {
                            LOGGER_LOG("❌ less 返回 false");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("greater") {
                        if (!MonotonicInstant(200).greater(MonotonicInstant(100))) {
                            LOGGER_LOG("❌ greater 返回 false");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("顺序与 diff 符号一致") {
                        const MonotonicInstant left(100);
                        const MonotonicInstant right(200);

                        if (left.less(right) != left.diff(right).less(Duration(0))) {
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
                        if ((MonotonicInstant(1000) + Duration(500)).tons() != 1500) {
                            LOGGER_LOG("❌ + 结果不为 1500");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("- Duration") {
                        if ((MonotonicInstant(1000) - Duration(500)).tons() != 500) {
                            LOGGER_LOG("❌ - Duration 结果不为 500");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("- Instant") {
                        if ((MonotonicInstant(3000) - MonotonicInstant(1000)).tons() != 2000) {
                            LOGGER_LOG("❌ - Instant 结果不为 2000");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("+=") {
                        MonotonicInstant instant(1000);
                        instant += Duration(500);

                        if (instant.tons() != 1500) {
                            LOGGER_LOG("❌ += 结果 %lld", instant.tons());
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("-=") {
                        MonotonicInstant instant(1000);
                        instant -= Duration(500);

                        if (instant.tons() != 500) {
                            LOGGER_LOG("❌ -= 结果 %lld", instant.tons());
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("==") {
                        if (MonotonicInstant(100) != MonotonicInstant(100)) {
                            LOGGER_LOG("❌ 相等时 == 返回 false");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("!=") {
                        if (MonotonicInstant(100) == MonotonicInstant(200)) {
                            LOGGER_LOG("❌ 不等时 != 返回 false");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("<") {
                        if (MonotonicInstant(100) >= MonotonicInstant(200)) {
                            LOGGER_LOG("❌ 100 < 200 返回 false");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("<=") {
                        if (MonotonicInstant(100) > MonotonicInstant(100)) {
                            LOGGER_LOG("❌ 相等时 <= 返回 false");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK(">") {
                        if (MonotonicInstant(200) <= MonotonicInstant(100)) {
                            LOGGER_LOG("❌ 200 > 100 返回 false");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK(">=") {
                        if (MonotonicInstant(100) < MonotonicInstant(100)) {
                            LOGGER_LOG("❌ 相等时 >= 返回 false");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
        }
    }

    namespace MonotonicInstant {
        auto test() -> void {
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
}