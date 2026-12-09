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