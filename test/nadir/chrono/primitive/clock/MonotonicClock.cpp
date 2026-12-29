#include "../../../../../include/nadir/chrono/primitive/clock/MonotonicClock.hpp"
#include "../../../../../include/nadir/chrono/primitive/Duration.hpp"
#include "../../../../../include/nadir/exec/primitive/thread/CurrentThread.hpp"
#include "../../../../../common/CommonLogger.hpp"

#include <stdlib.h>

namespace Nadir::test::chrono::primitive::clock {
    namespace {
        namespace Internal {
            auto testLifetime() -> void {
                LOGGER_INDENT_BLOCK("生命周期") {
                    LOGGER_INDENT_BLOCK("四个函数可调用") {
                        const u64 ns = include::chrono::primitive::clock::MonotonicClock::nowns();
                        const u64 us = include::chrono::primitive::clock::MonotonicClock::nowus();
                        const u64 ms = include::chrono::primitive::clock::MonotonicClock::nowms();
                        const u64 resolution = include::chrono::primitive::clock::MonotonicClock::resolutionNs();

                        LOGGER_LOG("nowns = %llu，nowus = %llu，nowms = %llu，resolutionNs = %llu", ns, us, ms, resolution);
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testNowns() -> void {
                LOGGER_INDENT_BLOCK("nowns") {
                    LOGGER_INDENT_BLOCK("两次调用单调不减") {
                        const u64 first = include::chrono::primitive::clock::MonotonicClock::nowns();
                        const u64 second = include::chrono::primitive::clock::MonotonicClock::nowns();

                        LOGGER_LOG("first = %llu，second = %llu", first, second);

                        if (second < first) {
                            LOGGER_LOG("❌ 第二次小于第一次");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("经过睡眠后增加至少请求时长") {
                        const u64 before = include::chrono::primitive::clock::MonotonicClock::nowns();

                        include::exec::primitive::thread::CurrentThread::sleepFor(Duration::fromms(20));

                        const u64 after = include::chrono::primitive::clock::MonotonicClock::nowns();
                        const u64 elapsed = after - before;

                        LOGGER_LOG("实际经过 %llu 纳秒", elapsed);

                        if (elapsed < 20000000ULL) {
                            LOGGER_LOG("❌ 只经过了 %llu 纳秒，不足 20 毫秒", elapsed);
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testNowus() -> void {
                LOGGER_INDENT_BLOCK("nowus") {
                    LOGGER_INDENT_BLOCK("两次调用单调不减") {
                        const u64 first = include::chrono::primitive::clock::MonotonicClock::nowus();
                        const u64 second = include::chrono::primitive::clock::MonotonicClock::nowus();

                        LOGGER_LOG("first = %llu，second = %llu", first, second);

                        if (second < first) {
                            LOGGER_LOG("❌ 第二次小于第一次");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testNowms() -> void {
                LOGGER_INDENT_BLOCK("nowms") {
                    LOGGER_INDENT_BLOCK("两次调用单调不减") {
                        const u64 first = include::chrono::primitive::clock::MonotonicClock::nowms();
                        const u64 second = include::chrono::primitive::clock::MonotonicClock::nowms();

                        LOGGER_LOG("first = %llu，second = %llu", first, second);

                        if (second < first) {
                            LOGGER_LOG("❌ 第二次小于第一次");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testUnitConsistency() -> void {
                LOGGER_INDENT_BLOCK("单位一致") {
                    LOGGER_INDENT_BLOCK("nowus 与 nowns 指向同一读数") {
                        const u64 before = include::chrono::primitive::clock::MonotonicClock::nowns();
                        const u64 us = include::chrono::primitive::clock::MonotonicClock::nowus();
                        const u64 after = include::chrono::primitive::clock::MonotonicClock::nowns();

                        LOGGER_LOG("before = %llu，nowus = %llu，after = %llu", before, us, after);

                        if (us < before / 1000ULL || us > after / 1000ULL) {
                            LOGGER_LOG("❌ nowus = %llu，不在 [%llu, %llu] 内", us, before / 1000ULL, after / 1000ULL);
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("nowms 与 nowns 指向同一读数") {
                        const u64 before = include::chrono::primitive::clock::MonotonicClock::nowns();
                        const u64 ms = include::chrono::primitive::clock::MonotonicClock::nowms();
                        const u64 after = include::chrono::primitive::clock::MonotonicClock::nowns();

                        LOGGER_LOG("before = %llu，nowms = %llu，after = %llu", before, ms, after);

                        if (ms < before / 1000000ULL || ms > after / 1000000ULL) {
                            LOGGER_LOG("❌ nowms = %llu，不在 [%llu, %llu] 内", ms, before / 1000000ULL, after / 1000000ULL);
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testResolutionNs() -> void {
                LOGGER_INDENT_BLOCK("resolutionNs") {
                    LOGGER_INDENT_BLOCK("大于零") {
                        const u64 resolution = include::chrono::primitive::clock::MonotonicClock::resolutionNs();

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


    namespace MonotonicClock {
        auto test() -> void {
            LOGGER_INDENT_BLOCK("MonotonicClock 测试") {
                Internal::testLifetime();
                Internal::testNowns();
                Internal::testNowus();
                Internal::testNowms();
                Internal::testUnitConsistency();
                Internal::testResolutionNs();
            }
        }
    }
}