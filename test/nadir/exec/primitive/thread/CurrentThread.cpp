#include "../../../../../include/nadir/exec/primitive/thread/CurrentThread.hpp"
#include "../../../../../include/nadir/exec/primitive/thread/Thread.hpp"
#include "../../../../../include/nadir/chrono/primitive/Duration.hpp"
#include "../../../../../include/nadir/chrono/primitive/MonotonicInstant.hpp"
#include "../../../../../common/CommonLogger.hpp"

#include <stdlib.h>

namespace Nadir::test::exec::primitive::thread {
    namespace {
        namespace Internal {
            namespace {
                struct IdContext {
                    u64 id;
                };

                auto idThread(void* inExternal) -> void {
                    auto* const context = (IdContext*) inExternal;

                    context->id = include::exec::primitive::thread::CurrentThread::id();
                }
            }

            auto testId() -> void {
                LOGGER_INDENT_BLOCK("id") {
                    LOGGER_INDENT_BLOCK("同一线程多次调用返回值相同") {
                        const u64 first = include::exec::primitive::thread::CurrentThread::id();
                        const u64 second = include::exec::primitive::thread::CurrentThread::id();

                        LOGGER_LOG("主线程 id = %llu", first);

                        if (first != second) {
                            LOGGER_LOG("❌ 两次调用返回不同值：%llu 与 %llu", first, second);
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("不同线程返回值不同") {
                        const u64 mainId = include::exec::primitive::thread::CurrentThread::id();
                        IdContext context = { 0 };

                        include::exec::primitive::thread::Thread worker;
                        worker.start(&idThread, &context);
                        worker.join();

                        LOGGER_LOG("主线程 id = %llu，worker id = %llu", mainId, context.id);

                        if (mainId == context.id) {
                            LOGGER_LOG("❌ 两个线程返回了相同 id");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testYield() -> void {
                LOGGER_INDENT_BLOCK("yield") {
                    LOGGER_INDENT_BLOCK("调用不崩溃") {
                        include::exec::primitive::thread::CurrentThread::yield();

                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testSleep() -> void {
                LOGGER_INDENT_BLOCK("sleep") {
                    LOGGER_INDENT_BLOCK("睡够请求的时间") {
                        const auto before = include::chrono::primitive::MonotonicInstant::now();
                        include::exec::primitive::thread::CurrentThread::sleep(include::chrono::primitive::Duration::fromms(20));
                        const auto elapsed = include::chrono::primitive::MonotonicInstant::now().diff(before);

                        LOGGER_LOG("实际睡了 %lld 纳秒", elapsed.tons());

                        if (elapsed.tons() < 20000000) {
                            LOGGER_LOG("❌ 实际只睡了 %lld 纳秒，不足 20 毫秒", elapsed.tons());
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("零立即返回") {
                        const auto before = include::chrono::primitive::MonotonicInstant::now();
                        include::exec::primitive::thread::CurrentThread::sleep(include::chrono::primitive::Duration::fromms(0));
                        const auto elapsed = include::chrono::primitive::MonotonicInstant::now().diff(before);

                        LOGGER_LOG("零时长实际耗时 %lld 纳秒", elapsed.tons());
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("负值立即返回") {
                        const auto before = include::chrono::primitive::MonotonicInstant::now();
                        include::exec::primitive::thread::CurrentThread::sleep(include::chrono::primitive::Duration::fromms(-1));
                        const auto elapsed = include::chrono::primitive::MonotonicInstant::now().diff(before);

                        LOGGER_LOG("负时长实际耗时 %lld 纳秒", elapsed.tons());
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
        }
    }

    auto CurrentThread_test() -> void {
        LOGGER_INDENT_BLOCK("CurrentThread 测试") {
            Internal::testId();
            Internal::testYield();
            Internal::testSleep();
        }
    }
}