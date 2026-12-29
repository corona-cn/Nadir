#include "../../../../include/nadir/chrono/primitive/RealtimeInstant.hpp"
#include "../../../../include/nadir/chrono/primitive/Duration.hpp"
#include "../../../../common/CommonLogger.hpp"

#include <stdlib.h>

namespace Nadir::test::chrono::primitive {
    namespace {
        namespace Internal {
            auto testLifetime() -> void {
                LOGGER_INDENT_BLOCK("生命周期") {
                    LOGGER_INDENT_BLOCK("按纳秒构造") {
                        RealtimeInstant instant(1234567890);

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
                    LOGGER_INDENT_BLOCK("落在合理的时间区间") {
                        const RealtimeInstant instant = RealtimeInstant::now();

                        LOGGER_LOG("now = %lld", instant.tons());

                        if (instant.tons() < 1577836800000000000LL || instant.tons() > 4102444800000000000LL) {
                            LOGGER_LOG("❌ now = %lld，不在 2020 到 2100 之间", instant.tons());
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testAddSub() -> void {
                LOGGER_INDENT_BLOCK("add 与 sub") {
                    LOGGER_INDENT_BLOCK("add") {
                        const RealtimeInstant instant = RealtimeInstant(1000).add(Duration(500));

                        if (instant.tons() != 1500) {
                            LOGGER_LOG("❌ add 结果 %lld", instant.tons());
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("sub") {
                        const RealtimeInstant instant = RealtimeInstant(1000).sub(Duration(500));

                        if (instant.tons() != 500) {
                            LOGGER_LOG("❌ sub 结果 %lld", instant.tons());
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("add 与 sub 互逆") {
                        const RealtimeInstant original(7000);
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
                        const Duration duration = RealtimeInstant(3000).diff(RealtimeInstant(1000));

                        if (duration.tons() != 2000) {
                            LOGGER_LOG("❌ diff 结果 %lld", duration.tons());
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("顺序反转得到负值") {
                        const Duration duration = RealtimeInstant(1000).diff(RealtimeInstant(3000));

                        if (duration.tons() != -2000) {
                            LOGGER_LOG("❌ diff 结果 %lld", duration.tons());
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("自减为零") {
                        const RealtimeInstant instant(3000);

                        if (!instant.diff(instant).equal(Duration(0))) {
                            LOGGER_LOG("❌ i.diff(i) 不为零");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("反对称") {
                        const RealtimeInstant left(3000);
                        const RealtimeInstant right(1000);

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
                        if (!RealtimeInstant(100).equal(RealtimeInstant(100))) {
                            LOGGER_LOG("❌ equal 返回 false");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("less") {
                        if (!RealtimeInstant(100).less(RealtimeInstant(200))) {
                            LOGGER_LOG("❌ less 返回 false");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("greater") {
                        if (!RealtimeInstant(200).greater(RealtimeInstant(100))) {
                            LOGGER_LOG("❌ greater 返回 false");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("顺序与 diff 符号一致") {
                        const RealtimeInstant left(100);
                        const RealtimeInstant right(200);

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
                        if ((RealtimeInstant(1000) + Duration(500)).tons() != 1500) {
                            LOGGER_LOG("❌ + 结果不为 1500");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("- Duration") {
                        if ((RealtimeInstant(1000) - Duration(500)).tons() != 500) {
                            LOGGER_LOG("❌ - Duration 结果不为 500");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("- Instant") {
                        if ((RealtimeInstant(3000) - RealtimeInstant(1000)).tons() != 2000) {
                            LOGGER_LOG("❌ - Instant 结果不为 2000");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("+=") {
                        RealtimeInstant instant(1000);
                        instant += Duration(500);

                        if (instant.tons() != 1500) {
                            LOGGER_LOG("❌ += 结果 %lld", instant.tons());
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("-=") {
                        RealtimeInstant instant(1000);
                        instant -= Duration(500);

                        if (instant.tons() != 500) {
                            LOGGER_LOG("❌ -= 结果 %lld", instant.tons());
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("==") {
                        if (RealtimeInstant(100) != RealtimeInstant(100)) {
                            LOGGER_LOG("❌ 相等时 == 返回 false");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("!=") {
                        if (RealtimeInstant(100) == RealtimeInstant(200)) {
                            LOGGER_LOG("❌ 不等时 != 返回 false");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("<") {
                        if (RealtimeInstant(100) >= RealtimeInstant(200)) {
                            LOGGER_LOG("❌ 100 < 200 返回 false");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("<=") {
                        if (RealtimeInstant(100) > RealtimeInstant(100)) {
                            LOGGER_LOG("❌ 相等时 <= 返回 false");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK(">") {
                        if (RealtimeInstant(200) <= RealtimeInstant(100)) {
                            LOGGER_LOG("❌ 200 > 100 返回 false");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK(">=") {
                        if (RealtimeInstant(100) < RealtimeInstant(100)) {
                            LOGGER_LOG("❌ 相等时 >= 返回 false");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
        }
    }


    namespace RealtimeInstant {
        auto test() -> void {
            LOGGER_INDENT_BLOCK("RealtimeInstant 测试") {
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