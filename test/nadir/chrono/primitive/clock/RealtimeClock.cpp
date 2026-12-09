#include "../../../../../include/nadir/chrono/primitive/clock/RealtimeClock.hpp"
#include "../../../../../common/CommonLogger.hpp"

#include <stdlib.h>

namespace Nadir::test::chrono::primitive::clock {
    namespace {
        namespace Internal {
            auto testLifetime() -> void {
                LOGGER_INDENT_BLOCK("生命周期") {
                    LOGGER_INDENT_BLOCK("三个函数可调用") {
                        const u64 ns = include::chrono::primitive::clock::RealtimeClock::nowns();
                        const u64 us = include::chrono::primitive::clock::RealtimeClock::nowus();
                        const u64 ms = include::chrono::primitive::clock::RealtimeClock::nowms();

                        LOGGER_LOG("nowns = %llu，nowus = %llu，nowms = %llu", ns, us, ms);
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testNowNs() -> void {
                LOGGER_INDENT_BLOCK("nowns") {
                    LOGGER_INDENT_BLOCK("两次调用单调不减") {
                        const u64 first = include::chrono::primitive::clock::RealtimeClock::nowns();
                        const u64 second = include::chrono::primitive::clock::RealtimeClock::nowns();

                        LOGGER_LOG("first = %llu，second = %llu", first, second);

                        if (second < first) {
                            LOGGER_LOG("❌ 第二次小于第一次");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testNowUs() -> void {
                LOGGER_INDENT_BLOCK("nowus") {
                    LOGGER_INDENT_BLOCK("两次调用单调不减") {
                        const u64 first = include::chrono::primitive::clock::RealtimeClock::nowus();
                        const u64 second = include::chrono::primitive::clock::RealtimeClock::nowus();

                        LOGGER_LOG("first = %llu，second = %llu", first, second);

                        if (second < first) {
                            LOGGER_LOG("❌ 第二次小于第一次");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testNowMs() -> void {
                LOGGER_INDENT_BLOCK("nowms") {
                    LOGGER_INDENT_BLOCK("两次调用单调不减") {
                        const u64 first = include::chrono::primitive::clock::RealtimeClock::nowms();
                        const u64 second = include::chrono::primitive::clock::RealtimeClock::nowms();

                        LOGGER_LOG("first = %llu，second = %llu", first, second);

                        if (second < first) {
                            LOGGER_LOG("❌ 第二次小于第一次");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
        }
    }

    auto RealtimeClock_test() -> void {
        LOGGER_INDENT_BLOCK("RealtimeClock 测试") {
            Internal::testLifetime();
            Internal::testNowNs();
            Internal::testNowUs();
            Internal::testNowMs();
        }
    }
}