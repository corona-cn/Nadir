#include "../../../../include/nadir/chrono/primitive/Duration.hpp"
#include "../../../../common/CommonLogger.hpp"

#include <stdlib.h>

namespace Nadir::test::chrono::primitive {
    namespace {
        namespace Internal {
            auto testLifetime() -> void {
                LOGGER_INDENT_BLOCK("生命周期") {
                    LOGGER_INDENT_BLOCK("按纳秒构造") {
                        include::chrono::primitive::Duration duration(1234567890);

                        if (duration.tons() != 1234567890) {
                            LOGGER_LOG("❌ tons 返回 %lld", duration.tons());
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testFrom() -> void {
                LOGGER_INDENT_BLOCK("工厂") {
                    LOGGER_INDENT_BLOCK("fromns") {
                        const include::chrono::primitive::Duration duration = include::chrono::primitive::Duration::fromns(1500);

                        if (duration.tons() != 1500) {
                            LOGGER_LOG("❌ tons 返回 %lld，期望 1500", duration.tons());
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("fromus") {
                        const include::chrono::primitive::Duration duration = include::chrono::primitive::Duration::fromus(2);

                        if (duration.tons() != 2000) {
                            LOGGER_LOG("❌ tons 返回 %lld，期望 2000", duration.tons());
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("fromms") {
                        const include::chrono::primitive::Duration duration = include::chrono::primitive::Duration::fromms(3);

                        if (duration.tons() != 3000000) {
                            LOGGER_LOG("❌ tons 返回 %lld，期望 3000000", duration.tons());
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testTo() -> void {
                LOGGER_INDENT_BLOCK("转换") {
                    LOGGER_INDENT_BLOCK("tons") {
                        const include::chrono::primitive::Duration duration(987654321);

                        if (duration.tons() != 987654321) {
                            LOGGER_LOG("❌ tons 返回 %lld", duration.tons());
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("tous") {
                        const include::chrono::primitive::Duration duration(2500);

                        if (duration.tous() != 2) {
                            LOGGER_LOG("❌ tous 返回 %lld，期望 2", duration.tous());
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("toms") {
                        const include::chrono::primitive::Duration duration(2500000);

                        if (duration.toms() != 2) {
                            LOGGER_LOG("❌ toms 返回 %lld，期望 2", duration.toms());
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("tous 负值向零截断") {
                        if (include::chrono::primitive::Duration(-1000).tous() != -1) {
                            LOGGER_LOG("❌ Duration(-1000).tous() 返回 %lld，期望 -1", include::chrono::primitive::Duration(-1000).tous());
                            abort();
                        }
                        if (include::chrono::primitive::Duration(-2500).tous() != -2) {
                            LOGGER_LOG("❌ Duration(-2500).tous() 返回 %lld，期望 -2", include::chrono::primitive::Duration(-2500).tous());
                            abort();
                        }
                        if (include::chrono::primitive::Duration(-999).tous() != 0) {
                            LOGGER_LOG("❌ Duration(-999).tous() 返回 %lld，期望 0", include::chrono::primitive::Duration(-999).tous());
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("toms 负值向零截断") {
                        if (include::chrono::primitive::Duration(-1000000).toms() != -1) {
                            LOGGER_LOG("❌ Duration(-1000000).toms() 返回 %lld，期望 -1", include::chrono::primitive::Duration(-1000000).toms());
                            abort();
                        }
                        if (include::chrono::primitive::Duration(-2500000).toms() != -2) {
                            LOGGER_LOG("❌ Duration(-2500000).toms() 返回 %lld，期望 -2", include::chrono::primitive::Duration(-2500000).toms());
                            abort();
                        }
                        if (include::chrono::primitive::Duration(-999999).toms() != 0) {
                            LOGGER_LOG("❌ Duration(-999999).toms() 返回 %lld，期望 0", include::chrono::primitive::Duration(-999999).toms());
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("fromus 与 tous 互逆") {
                        if (include::chrono::primitive::Duration::fromus(7).tous() != 7) {
                            LOGGER_LOG("❌ fromus(7).tous() 不为 7");
                            abort();
                        }
                        if (include::chrono::primitive::Duration::fromus(-7).tous() != -7) {
                            LOGGER_LOG("❌ fromus(-7).tous() 不为 -7");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("fromms 与 toms 互逆") {
                        if (include::chrono::primitive::Duration::fromms(7).toms() != 7) {
                            LOGGER_LOG("❌ fromms(7).toms() 不为 7");
                            abort();
                        }
                        if (include::chrono::primitive::Duration::fromms(-7).toms() != -7) {
                            LOGGER_LOG("❌ fromms(-7).toms() 不为 -7");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testArithmetic() -> void {
                LOGGER_INDENT_BLOCK("算术") {
                    LOGGER_INDENT_BLOCK("add") {
                        const include::chrono::primitive::Duration duration = include::chrono::primitive::Duration(1000).add(include::chrono::primitive::Duration(2000));

                        if (duration.tons() != 3000) {
                            LOGGER_LOG("❌ add 结果 %lld，期望 3000", duration.tons());
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("sub") {
                        const include::chrono::primitive::Duration duration = include::chrono::primitive::Duration(3000).sub(include::chrono::primitive::Duration(1000));

                        if (duration.tons() != 2000) {
                            LOGGER_LOG("❌ sub 结果 %lld，期望 2000", duration.tons());
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("neg") {
                        const include::chrono::primitive::Duration duration = include::chrono::primitive::Duration(5000).neg();

                        if (duration.tons() != -5000) {
                            LOGGER_LOG("❌ neg 结果 %lld，期望 -5000", duration.tons());
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("add 与 sub 互逆") {
                        const include::chrono::primitive::Duration original(7000);
                        const include::chrono::primitive::Duration delta(2500);

                        if (!original.add(delta).sub(delta).equal(original)) {
                            LOGGER_LOG("❌ (a + b) - b 不等于 a");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("neg 两次回到原值") {
                        const include::chrono::primitive::Duration original(-7000);

                        if (!original.neg().neg().equal(original)) {
                            LOGGER_LOG("❌ -(-a) 不等于 a");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testCompare() -> void {
                LOGGER_INDENT_BLOCK("比较") {
                    LOGGER_INDENT_BLOCK("equal") {
                        if (!include::chrono::primitive::Duration(100).equal(include::chrono::primitive::Duration(100))) {
                            LOGGER_LOG("❌ 相等时 equal 返回 false");
                            abort();
                        }
                        if (include::chrono::primitive::Duration(100).equal(include::chrono::primitive::Duration(200))) {
                            LOGGER_LOG("❌ 不等时 equal 返回 true");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("less") {
                        if (!include::chrono::primitive::Duration(100).less(include::chrono::primitive::Duration(200))) {
                            LOGGER_LOG("❌ 100 less 200 返回 false");
                            abort();
                        }
                        if (include::chrono::primitive::Duration(200).less(include::chrono::primitive::Duration(100))) {
                            LOGGER_LOG("❌ 200 less 100 返回 true");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("greater") {
                        if (!include::chrono::primitive::Duration(200).greater(include::chrono::primitive::Duration(100))) {
                            LOGGER_LOG("❌ 200 greater 100 返回 false");
                            abort();
                        }
                        if (include::chrono::primitive::Duration(100).greater(include::chrono::primitive::Duration(200))) {
                            LOGGER_LOG("❌ 100 greater 200 返回 true");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("顺序与差一致") {
                        const include::chrono::primitive::Duration left(1000);
                        const include::chrono::primitive::Duration right(3000);

                        if (left.less(right) != right.sub(left).greater(include::chrono::primitive::Duration(0))) {
                            LOGGER_LOG("❌ a < b 与 b - a > 0 不一致");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testOperator() -> void {
                LOGGER_INDENT_BLOCK("运算符") {
                    LOGGER_INDENT_BLOCK("+") {
                        if ((include::chrono::primitive::Duration(1000) + include::chrono::primitive::Duration(2000)).tons() != 3000) {
                            LOGGER_LOG("❌ + 结果不为 3000");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("-") {
                        if ((include::chrono::primitive::Duration(3000) - include::chrono::primitive::Duration(1000)).tons() != 2000) {
                            LOGGER_LOG("❌ - 结果不为 2000");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("一元 -") {
                        if ((-include::chrono::primitive::Duration(5000)).tons() != -5000) {
                            LOGGER_LOG("❌ 一元 - 结果不为 -5000");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("+=") {
                        include::chrono::primitive::Duration duration(1000);
                        duration += include::chrono::primitive::Duration(2000);

                        if (duration.tons() != 3000) {
                            LOGGER_LOG("❌ += 结果 %lld", duration.tons());
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("-=") {
                        include::chrono::primitive::Duration duration(3000);
                        duration -= include::chrono::primitive::Duration(1000);

                        if (duration.tons() != 2000) {
                            LOGGER_LOG("❌ -= 结果 %lld", duration.tons());
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("==") {
                        if (include::chrono::primitive::Duration(100) != include::chrono::primitive::Duration(100)) {
                            LOGGER_LOG("❌ 相等时 == 返回 false");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("!=") {
                        if (include::chrono::primitive::Duration(100) == include::chrono::primitive::Duration(200)) {
                            LOGGER_LOG("❌ 不等时 != 返回 false");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("<") {
                        if (include::chrono::primitive::Duration(100) >= include::chrono::primitive::Duration(200)) {
                            LOGGER_LOG("❌ 100 < 200 返回 false");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("<=") {
                        if (include::chrono::primitive::Duration(100) > include::chrono::primitive::Duration(100)) {
                            LOGGER_LOG("❌ 相等时 <= 返回 false");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK(">") {
                        if (include::chrono::primitive::Duration(200) <= include::chrono::primitive::Duration(100)) {
                            LOGGER_LOG("❌ 200 > 100 返回 false");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK(">=") {
                        if (include::chrono::primitive::Duration(100) < include::chrono::primitive::Duration(100)) {
                            LOGGER_LOG("❌ 相等时 >= 返回 false");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
        }
    }

    auto Duration_test() -> void {
        LOGGER_INDENT_BLOCK("Duration 测试") {
            Internal::testLifetime();
            Internal::testFrom();
            Internal::testTo();
            Internal::testArithmetic();
            Internal::testCompare();
            Internal::testOperator();
        }
    }
}