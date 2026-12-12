#include "../../../../../include/nadir/exec/primitive/thread/Thread.hpp"
#include "../../../../../include/nadir/exec/primitive/thread/CurrentThread.hpp"
#include "../../../../../include/nadir/sync/primitive/Atomic.hpp"
#include "../../../../../include/nadir/chrono/primitive/Duration.hpp"
#include "../../../../../common/CommonLogger.hpp"

#include <stdlib.h>

namespace Nadir::test::exec::primitive::thread {
    namespace {
        namespace Internal {
            namespace {
                struct CallbackContext {
                    bool executed;
                };

                auto callback(void* inExternal) -> void {
                    auto* const context = (CallbackContext*) inExternal;

                    include::sync::primitive::AtomicBool::set(&context->executed, true, src::sync::primitive::Atomic_MemoryOrder::RELEASE);
                }
            }

            namespace {
                struct SlowContext {
                    bool executed;
                };

                auto slowCallback(void* inExternal) -> void {
                    auto* const context = (SlowContext*) inExternal;

                    include::exec::primitive::thread::CurrentThread::sleep(include::chrono::primitive::Duration::fromms(20));
                    include::sync::primitive::AtomicBool::set(&context->executed, true, src::sync::primitive::Atomic_MemoryOrder::RELEASE);
                }
            }

            auto testLifetime() -> void {
                LOGGER_INDENT_BLOCK("生命周期") {
                    LOGGER_INDENT_BLOCK("构造后有效且未启动") {
                        include::exec::primitive::thread::Thread worker;

                        if (!worker.valid()) {
                            LOGGER_LOG("❌ 构造后 valid 返回 false");
                            abort();
                        }
                        if (worker.started()) {
                            LOGGER_LOG("❌ 构造后 started 返回 true");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testStart() -> void {
                LOGGER_INDENT_BLOCK("start") {
                    LOGGER_INDENT_BLOCK("未启动时成功并进入已启动态") {
                        include::exec::primitive::thread::Thread worker;
                        CallbackContext context = { false };

                        if (!worker.start(&callback, &context)) {
                            LOGGER_LOG("❌ start 返回 false");
                            abort();
                        }
                        if (!worker.started()) {
                            LOGGER_LOG("❌ start 成功后 started 返回 false");
                            abort();
                        }
                        worker.join();

                        if (!include::sync::primitive::AtomicBool::get(&context.executed, src::sync::primitive::Atomic_MemoryOrder::ACQUIRE)) {
                            LOGGER_LOG("❌ 回调未被执行");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testJoin() -> void {
                LOGGER_INDENT_BLOCK("join") {
                    LOGGER_INDENT_BLOCK("等待回调完成并回到未启动态") {
                        include::exec::primitive::thread::Thread worker;
                        SlowContext context = { false };

                        if (!worker.start(&slowCallback, &context)) {
                            LOGGER_LOG("❌ start 返回 false");
                            abort();
                        }
                        worker.join();

                        if (!include::sync::primitive::AtomicBool::get(&context.executed, src::sync::primitive::Atomic_MemoryOrder::ACQUIRE)) {
                            LOGGER_LOG("❌ join 返回时回调仍未执行完");
                            abort();
                        }
                        if (worker.started()) {
                            LOGGER_LOG("❌ join 之后 started 返回 true");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testDetach() -> void {
                LOGGER_INDENT_BLOCK("detach") {
                    LOGGER_INDENT_BLOCK("detach 后回到未启动态且回调仍被执行") {
                        include::exec::primitive::thread::Thread worker;
                        SlowContext context = { false };

                        if (!worker.start(&slowCallback, &context)) {
                            LOGGER_LOG("❌ start 返回 false");
                            abort();
                        }
                        worker.detach();

                        if (worker.started()) {
                            LOGGER_LOG("❌ detach 之后 started 返回 true");
                            abort();
                        }

                        include::exec::primitive::thread::CurrentThread::sleep(include::chrono::primitive::Duration::fromms(50));

                        if (!include::sync::primitive::AtomicBool::get(&context.executed, src::sync::primitive::Atomic_MemoryOrder::ACQUIRE)) {
                            LOGGER_LOG("❌ detach 后回调未被执行");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testDestroy() -> void {
                LOGGER_INDENT_BLOCK("销毁") {
                    LOGGER_INDENT_BLOCK("启动后不 join 直接析构") {
                        CallbackContext context = { false };

                        {
                            include::exec::primitive::thread::Thread worker;

                            if (!worker.start(&callback, &context)) {
                                LOGGER_LOG("❌ start 返回 false");
                                abort();
                            }
                            LOGGER_LOG("已启动，准备析构（未 join）");
                        }
                        LOGGER_LOG("已析构");

                        include::exec::primitive::thread::CurrentThread::sleep(include::chrono::primitive::Duration::fromms(50));

                        if (!include::sync::primitive::AtomicBool::get(&context.executed, src::sync::primitive::Atomic_MemoryOrder::ACQUIRE)) {
                            LOGGER_LOG("❌ 析构后回调仍未被执行");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
        }
    }

    auto Thread_test() -> void {
        LOGGER_INDENT_BLOCK("Thread 测试") {
            Internal::testLifetime();
            Internal::testStart();
            Internal::testJoin();
            Internal::testDetach();
            Internal::testDestroy();
        }
    }
}