#include "../../../../include/nadir/sync/primitive/Screener.hpp"
#include "../../../../include/nadir/sync/primitive/Atomic.hpp"
#include "../../../../include/nadir/chrono/primitive/Duration.hpp"
#include "../../../../include/nadir/chrono/primitive/MonotonicInstant.hpp"
#include "../../../../include/nadir/exec/primitive/thread/Thread.hpp"
#include "../../../../include/nadir/exec/primitive/thread/CurrentThread.hpp"
#include "../../../../common/CommonLogger.hpp"

#include <stdlib.h>

namespace Nadir::test::sync::primitive {
    namespace {
        namespace Internal {
            namespace {
                struct ScreenContext {
                    include::sync::primitive::Screener* screener;
                    bool* condition;
                    bool entered;
                    bool returned;
                };

                auto screenThread(void* inExternal) -> void {
                    auto* const context = (ScreenContext*) inExternal;

                    include::sync::primitive::AtomicBool::set(&context->entered, true, src::sync::primitive::Atomic_MemoryOrder::RELEASE);
                    context->screener->screen(context->condition);
                    include::sync::primitive::AtomicBool::set(&context->returned, true, src::sync::primitive::Atomic_MemoryOrder::RELEASE);
                }
            }

            namespace {
                struct ScreenForContext {
                    include::sync::primitive::Screener* screener;
                    bool* condition;
                    include::chrono::primitive::Duration timeout;
                    bool entered;
                    bool result;
                };

                auto screenForThread(void* inExternal) -> void {
                    auto* const context = (ScreenForContext*) inExternal;

                    include::sync::primitive::AtomicBool::set(&context->entered, true, src::sync::primitive::Atomic_MemoryOrder::RELEASE);
                    context->result = context->screener->screenfor(context->condition, context->timeout);
                }
            }

            namespace {
                struct ScreenUntilContext {
                    include::sync::primitive::Screener* screener;
                    bool* condition;
                    include::chrono::primitive::MonotonicInstant deadline;
                    bool entered;
                    bool result;
                };

                auto screenUntilThread(void* inExternal) -> void {
                    auto* const context = (ScreenUntilContext*) inExternal;

                    include::sync::primitive::AtomicBool::set(&context->entered, true, src::sync::primitive::Atomic_MemoryOrder::RELEASE);
                    context->result = context->screener->screenuntil(context->condition, context->deadline);
                }
            }

            auto testLifetime() -> void {
                LOGGER_INDENT_BLOCK("生命周期") {
                    LOGGER_INDENT_BLOCK("构造后条件已满足可立即通过") {
                        bool condition = true;
                        include::sync::primitive::Screener screener;

                        LOGGER_LOG("condition = true");
                        screener.screen(&condition);
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("无等待者时析构") {
                        include::sync::primitive::Screener screener;

                        screener.rescreen();
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testScreen() -> void {
                LOGGER_INDENT_BLOCK("screen") {
                    LOGGER_INDENT_BLOCK("条件已满足时立即返回") {
                        bool condition = true;
                        include::sync::primitive::Screener screener;

                        LOGGER_LOG("condition = true");
                        screener.screen(&condition);
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("条件不满足时阻塞到条件满足并 rescreen") {
                        bool condition = false;
                        include::sync::primitive::Screener screener;
                        ScreenContext context = { &screener, &condition, false, false };

                        LOGGER_LOG("初始 condition = false");

                        include::exec::primitive::thread::Thread worker;
                        worker.start(&screenThread, &context);

                        while (!include::sync::primitive::AtomicBool::get(&context.entered, src::sync::primitive::Atomic_MemoryOrder::ACQUIRE)) {
                            include::exec::primitive::thread::CurrentThread::yield();
                        }
                        LOGGER_LOG("worker 已进入 screen");

                        include::exec::primitive::thread::CurrentThread::sleep(include::chrono::primitive::Duration::fromms(10));

                        if (include::sync::primitive::AtomicBool::get(&context.returned, src::sync::primitive::Atomic_MemoryOrder::ACQUIRE)) {
                            LOGGER_LOG("❌ 条件仍是 false，worker 却已返回");
                            abort();
                        }
                        LOGGER_LOG("condition 仍为 false，worker 仍在阻塞");

                        include::sync::primitive::AtomicBool::set(&condition, true, src::sync::primitive::Atomic_MemoryOrder::RELEASE);
                        screener.rescreen();
                        LOGGER_LOG("已置 condition = true 并 rescreen");

                        worker.join();
                        LOGGER_LOG("worker 已退出，returned = %s", include::sync::primitive::AtomicBool::get(&context.returned, src::sync::primitive::Atomic_MemoryOrder::ACQUIRE) ? "true" : "false");

                        if (!include::sync::primitive::AtomicBool::get(&context.returned, src::sync::primitive::Atomic_MemoryOrder::ACQUIRE)) {
                            LOGGER_LOG("❌ 条件已 true 并 rescreen，worker 却没有返回");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("epoch 变化但条件不满足时继续阻塞") {
                        bool condition = false;
                        include::sync::primitive::Screener screener;
                        ScreenContext context = { &screener, &condition, false, false };

                        LOGGER_LOG("初始 condition = false");

                        include::exec::primitive::thread::Thread worker;
                        worker.start(&screenThread, &context);

                        while (!include::sync::primitive::AtomicBool::get(&context.entered, src::sync::primitive::Atomic_MemoryOrder::ACQUIRE)) {
                            include::exec::primitive::thread::CurrentThread::yield();
                        }
                        LOGGER_LOG("worker 已进入 screen");

                        include::exec::primitive::thread::CurrentThread::sleep(include::chrono::primitive::Duration::fromms(10));

                        screener.rescreen();
                        LOGGER_LOG("第一次 rescreen，condition 仍为 false");

                        include::exec::primitive::thread::CurrentThread::sleep(include::chrono::primitive::Duration::fromms(10));

                        if (include::sync::primitive::AtomicBool::get(&context.returned, src::sync::primitive::Atomic_MemoryOrder::ACQUIRE)) {
                            LOGGER_LOG("❌ epoch 变了但条件仍是 false，worker 却已返回");
                            abort();
                        }
                        LOGGER_LOG("epoch 已变，condition 仍为 false，worker 仍在阻塞");

                        include::sync::primitive::AtomicBool::set(&condition, true, src::sync::primitive::Atomic_MemoryOrder::RELEASE);
                        screener.rescreen();
                        LOGGER_LOG("已置 condition = true 并第二次 rescreen");

                        worker.join();

                        if (!include::sync::primitive::AtomicBool::get(&context.returned, src::sync::primitive::Atomic_MemoryOrder::ACQUIRE)) {
                            LOGGER_LOG("❌ 条件已 true 并 rescreen，worker 却没有返回");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testScreenFor() -> void {
                LOGGER_INDENT_BLOCK("screenfor") {
                    LOGGER_INDENT_BLOCK("条件已满足时立即返回 true") {
                        bool condition = true;
                        include::sync::primitive::Screener screener;

                        LOGGER_LOG("condition = true，超时 100ms");
                        const bool result = screener.screenfor(&condition, include::chrono::primitive::Duration::fromms(100));

                        if (!result) {
                            LOGGER_LOG("❌ 条件已 true，实际返回 false");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("超时返回 false") {
                        bool condition = false;
                        include::sync::primitive::Screener screener;

                        LOGGER_LOG("condition = false，超时 20ms");

                        const auto before = include::chrono::primitive::MonotonicInstant::now();
                        const bool result = screener.screenfor(&condition, include::chrono::primitive::Duration::fromms(20));
                        const auto elapsed = include::chrono::primitive::MonotonicInstant::now().diff(before);

                        LOGGER_LOG("返回 %s，实际等待 %lld 纳秒", result ? "true" : "false", elapsed.tons());

                        if (result) {
                            LOGGER_LOG("❌ 条件始终 false，实际返回 true");
                            abort();
                        }
                        if (elapsed.tons() < 20000000) {
                            LOGGER_LOG("❌ 实际只等了 %lld 纳秒，不足 20 毫秒", elapsed.tons());
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("超时前条件满足并 rescreen 返回 true") {
                        bool condition = false;
                        include::sync::primitive::Screener screener;
                        ScreenForContext context = { &screener, &condition, include::chrono::primitive::Duration::fromms(1000), false, false };

                        LOGGER_LOG("初始 condition = false，超时 1000ms");

                        include::exec::primitive::thread::Thread worker;
                        worker.start(&screenForThread, &context);

                        while (!include::sync::primitive::AtomicBool::get(&context.entered, src::sync::primitive::Atomic_MemoryOrder::ACQUIRE)) {
                            include::exec::primitive::thread::CurrentThread::yield();
                        }
                        LOGGER_LOG("worker 已进入 screenfor");

                        include::exec::primitive::thread::CurrentThread::sleep(include::chrono::primitive::Duration::fromms(10));

                        include::sync::primitive::AtomicBool::set(&condition, true, src::sync::primitive::Atomic_MemoryOrder::RELEASE);
                        screener.rescreen();
                        LOGGER_LOG("已置 condition = true 并 rescreen");

                        worker.join();
                        LOGGER_LOG("worker 已退出，result = %s", context.result ? "true" : "false");

                        if (!context.result) {
                            LOGGER_LOG("❌ 超时前条件已 true 并 rescreen，实际返回 false");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("epoch 变化但条件不满足时继续等到超时") {
                        bool condition = false;
                        include::sync::primitive::Screener screener;
                        ScreenForContext context = { &screener, &condition, include::chrono::primitive::Duration::fromms(50), false, false };

                        LOGGER_LOG("初始 condition = false，超时 50ms");

                        include::exec::primitive::thread::Thread worker;
                        worker.start(&screenForThread, &context);

                        while (!include::sync::primitive::AtomicBool::get(&context.entered, src::sync::primitive::Atomic_MemoryOrder::ACQUIRE)) {
                            include::exec::primitive::thread::CurrentThread::yield();
                        }
                        LOGGER_LOG("worker 已进入 screenfor");

                        include::exec::primitive::thread::CurrentThread::sleep(include::chrono::primitive::Duration::fromms(10));

                        screener.rescreen();
                        LOGGER_LOG("已 rescreen 一次，condition 仍为 false");

                        worker.join();
                        LOGGER_LOG("worker 已退出，result = %s", context.result ? "true" : "false");

                        if (context.result) {
                            LOGGER_LOG("❌ 条件始终 false，实际返回 true");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testScreenUntil() -> void {
                LOGGER_INDENT_BLOCK("screenuntil") {
                    LOGGER_INDENT_BLOCK("条件已满足时立即返回 true") {
                        bool condition = true;
                        include::sync::primitive::Screener screener;

                        const auto deadline = include::chrono::primitive::MonotonicInstant::now().add(include::chrono::primitive::Duration::fromms(100));
                        LOGGER_LOG("condition = true，deadline 在 100ms 后");

                        const bool result = screener.screenuntil(&condition, deadline);
                        if (!result) {
                            LOGGER_LOG("❌ 条件已 true，实际返回 false");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("截止时间已过时返回 false") {
                        bool condition = false;
                        include::sync::primitive::Screener screener;

                        const auto deadline = include::chrono::primitive::MonotonicInstant::now().sub(include::chrono::primitive::Duration::fromms(1));
                        LOGGER_LOG("condition = false，deadline 在 1ms 前");

                        const bool result = screener.screenuntil(&condition, deadline);
                        LOGGER_LOG("返回 %s", result ? "true" : "false");

                        if (result) {
                            LOGGER_LOG("❌ 条件始终 false，实际返回 true");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("截止时间前条件满足并 rescreen 返回 true") {
                        bool condition = false;
                        include::sync::primitive::Screener screener;
                        ScreenUntilContext context = { &screener, &condition, include::chrono::primitive::MonotonicInstant::now().add(include::chrono::primitive::Duration::fromms(1000)), false, false };

                        LOGGER_LOG("初始 condition = false，deadline 在 1000ms 后");

                        include::exec::primitive::thread::Thread worker;
                        worker.start(&screenUntilThread, &context);

                        while (!include::sync::primitive::AtomicBool::get(&context.entered, src::sync::primitive::Atomic_MemoryOrder::ACQUIRE)) {
                            include::exec::primitive::thread::CurrentThread::yield();
                        }
                        LOGGER_LOG("worker 已进入 screenuntil");

                        include::exec::primitive::thread::CurrentThread::sleep(include::chrono::primitive::Duration::fromms(10));

                        include::sync::primitive::AtomicBool::set(&condition, true, src::sync::primitive::Atomic_MemoryOrder::RELEASE);
                        screener.rescreen();
                        LOGGER_LOG("已置 condition = true 并 rescreen");

                        worker.join();
                        LOGGER_LOG("worker 已退出，result = %s", context.result ? "true" : "false");

                        if (!context.result) {
                            LOGGER_LOG("❌ 截止时间前条件已 true 并 rescreen，实际返回 false");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testRescreen() -> void {
                LOGGER_INDENT_BLOCK("rescreen") {
                    LOGGER_INDENT_BLOCK("无等待者时不崩溃") {
                        include::sync::primitive::Screener screener;

                        screener.rescreen();
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("连续两次 rescreen 不崩溃") {
                        include::sync::primitive::Screener screener;

                        screener.rescreen();
                        screener.rescreen();
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("一次 rescreen 唤醒所有等待者") {
                        constexpr u32 count = 4;
                        bool condition = false;
                        include::sync::primitive::Screener screener;

                        ScreenContext contexts[count];
                        include::exec::primitive::thread::Thread workers[count];

                        LOGGER_LOG("准备 %u 个等待者", count);

                        for (u32 index = 0; index < count; index++) {
                            contexts[index].screener = &screener;
                            contexts[index].condition = &condition;
                            contexts[index].entered = false;
                            contexts[index].returned = false;
                            workers[index].start(&screenThread, &contexts[index]);
                        }

                        for (u32 index = 0; index < count; index++) {
                            while (!include::sync::primitive::AtomicBool::get(&contexts[index].entered, src::sync::primitive::Atomic_MemoryOrder::ACQUIRE)) {
                                include::exec::primitive::thread::CurrentThread::yield();
                            }
                        }
                        LOGGER_LOG("%u 个等待者全部进入 screen", count);

                        include::exec::primitive::thread::CurrentThread::sleep(include::chrono::primitive::Duration::fromms(10));

                        include::sync::primitive::AtomicBool::set(&condition, true, src::sync::primitive::Atomic_MemoryOrder::RELEASE);
                        screener.rescreen();
                        LOGGER_LOG("已置 condition = true 并 rescreen 一次");

                        for (u32 index = 0; index < count; index++) {
                            workers[index].join();
                        }

                        for (u32 index = 0; index < count; index++) {
                            if (!include::sync::primitive::AtomicBool::get(&contexts[index].returned, src::sync::primitive::Atomic_MemoryOrder::ACQUIRE)) {
                                LOGGER_LOG("❌ 等待者 %u 没有返回", index);
                                abort();
                            }
                        }
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
        }
    }

    auto Screener_test() -> void {
        LOGGER_INDENT_BLOCK("Screener 测试") {
            Internal::testLifetime();
            Internal::testScreen();
            Internal::testScreenFor();
            Internal::testScreenUntil();
            Internal::testRescreen();
        }
    }
}