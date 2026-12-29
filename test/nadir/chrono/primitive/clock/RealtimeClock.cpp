#include "../../../../../include/nadir/chrono/primitive/clock/RealtimeClock.hpp"
#include "../../../../../common/CommonLogger.hpp"

#include <stdlib.h>

namespace Nadir::test::chrono::primitive::clock {
    namespace {
        namespace Internal {
            auto testLifetime() -> void {
                LOGGER_INDENT_BLOCK("生命周期") {
                    LOGGER_INDENT_BLOCK("四个函数可调用") {
                        const u64 ns = include::chrono::primitive::clock::RealtimeClock::nowns();
                        const u64 us = include::chrono::primitive::clock::RealtimeClock::nowus();
                        const u64 ms = include::chrono::primitive::clock::RealtimeClock::nowms();
                        const u64 resolution = include::chrono::primitive::clock::RealtimeClock::resolutionNs();

                        LOGGER_LOG("nowns = %llu，nowus = %llu，nowms = %llu，resolutionNs = %llu", ns, us, ms, resolution);
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testNowns() -> void {
                LOGGER_INDENT_BLOCK("nowns") {
                    LOGGER_INDENT_BLOCK("落在合理的时间区间") {
                        const u64 ns = include::chrono::primitive::clock::RealtimeClock::nowns();

                        LOGGER_LOG("nowns = %llu", ns);

                        if (ns < 1577836800000000000ULL || ns > 4102444800000000000ULL) {
                            LOGGER_LOG("❌ nowns = %llu，不在 2020 到 2100 之间", ns);
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testNowus() -> void {
                LOGGER_INDENT_BLOCK("nowus") {
                    LOGGER_INDENT_BLOCK("落在合理的时间区间") {
                        const u64 us = include::chrono::primitive::clock::RealtimeClock::nowus();

                        LOGGER_LOG("nowus = %llu", us);

                        if (us < 1577836800000000ULL || us > 4102444800000000ULL) {
                            LOGGER_LOG("❌ nowus = %llu，不在 2020 到 2100 之间", us);
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testNowms() -> void {
                LOGGER_INDENT_BLOCK("nowms") {
                    LOGGER_INDENT_BLOCK("落在合理的时间区间") {
                        const u64 ms = include::chrono::primitive::clock::RealtimeClock::nowms();

                        LOGGER_LOG("nowms = %llu", ms);

                        if (ms < 1577836800000ULL || ms > 4102444800000ULL) {
                            LOGGER_LOG("❌ nowms = %llu，不在 2020 到 2100 之间", ms);
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testResolutionNs() -> void {
                LOGGER_INDENT_BLOCK("resolutionNs") {
                    LOGGER_INDENT_BLOCK("大于零") {
                        const u64 resolution = include::chrono::primitive::clock::RealtimeClock::resolutionNs();

                        LOGGER_LOG("resolutionNs = %llu", resolution);

                        if (resolution == 0) {
                            LOGGER_LOG("❌ resolutionNs 为零");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
        }
    }


    namespace RealtimeClock {
        auto test() -> void {
            LOGGER_INDENT_BLOCK("RealtimeClock 测试") {
                Internal::testLifetime();
                Internal::testNowns();
                Internal::testNowus();
                Internal::testNowms();
                Internal::testResolutionNs();
            }
        }
    }
}