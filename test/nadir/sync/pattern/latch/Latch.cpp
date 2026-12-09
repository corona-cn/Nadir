#include "../../../../../include/nadir/sync/pattern/latch/Latch.hpp"
#include "../../../../../include/nadir/sync/primitive/Atomic.hpp"
#include "../../../../../include/nadir/chrono/primitive/Duration.hpp"
#include "../../../../../include/nadir/chrono/primitive/MonotonicInstant.hpp"
#include "../../../../../include/nadir/exec/primitive/thread/Thread.hpp"
#include "../../../../../include/nadir/exec/primitive/thread/CurrentThread.hpp"
#include "../../../../../common/CommonLogger.hpp"

#include <stdlib.h>

namespace Nadir::test::sync::pattern::latch {
    namespace {
        namespace Internal {
            namespace {
                struct WaitContext {
                    include::sync::pattern::latch::Latch* latch;
                    bool entered;
                    bool returned;
                };

                auto waitThread(void* inExternal) -> void {
                    auto* const context = (WaitContext*) inExternal;

                    include::sync::primitive::AtomicBool::set(&context->entered, true, src::sync::primitive::Atomic_MemoryOrder::RELEASE);
                    context->latch->wait();
                    include::sync::primitive::AtomicBool::set(&context->returned, true, src::sync::primitive::Atomic_MemoryOrder::RELEASE);
                }
            }

            namespace {
                struct WaitForContext {
                    include::sync::pattern::latch::Latch* latch;
                    include::chrono::primitive::Duration timeout;
                    bool entered;
                    bool opened;
                };

                auto waitForThread(void* inExternal) -> void {
                    auto* const context = (WaitForContext*) inExternal;

                    include::sync::primitive::AtomicBool::set(&context->entered, true, src::sync::primitive::Atomic_MemoryOrder::RELEASE);
                    context->opened = context->latch->waitfor(context->timeout);
                }
            }

            namespace {
                struct WaitUntilContext {
                    include::sync::pattern::latch::Latch* latch;
                    include::chrono::primitive::MonotonicInstant deadline;
                    bool entered;
                    bool opened;
                };

                auto waitUntilThread(void* inExternal) -> void {
                    auto* const context = (WaitUntilContext*) inExternal;

                    include::sync::primitive::AtomicBool::set(&context->entered, true, src::sync::primitive::Atomic_MemoryOrder::RELEASE);
                    context->opened = context->latch->waituntil(context->deadline);
                }
            }

            auto testLifetime() -> void {
                LOGGER_INDENT_BLOCK("生命周期") {
                    LOGGER_INDENT_BLOCK("count 为零时门一开始就开") {
                        include::sync::pattern::latch::Latch latch(0);

                        if (!latch.trywait()) {
                            LOGGER_LOG("❌ count = 0，trywait 返回 false");
                            abort();
                        }
                        latch.wait();
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("count 大于零时门一开始关着") {
                        include::sync::pattern::latch::Latch latch(2);

                        if (latch.trywait()) {
                            LOGGER_LOG("❌ count = 2，trywait 返回 true");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("无等待者时析构") {
                        include::sync::pattern::latch::Latch latch(1);

                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testCountdown() -> void {
                LOGGER_INDENT_BLOCK("countdown") {
                    LOGGER_INDENT_BLOCK("减到一时不置起") {
                        include::sync::pattern::latch::Latch latch(2);
                        WaitContext context = { &latch, false, false };

                        include::exec::primitive::thread::Thread worker;
                        worker.start(&waitThread, &context);

                        while (!include::sync::primitive::AtomicBool::get(&context.entered, src::sync::primitive::Atomic_MemoryOrder::ACQUIRE)) {
                            include::exec::primitive::thread::CurrentThread::yield();
                        }
                        LOGGER_LOG("worker 已进入 wait");

                        include::exec::primitive::thread::CurrentThread::sleep(include::chrono::primitive::Duration::fromms(10));

                        latch.countdown();
                        LOGGER_LOG("已 countdown 一次，remaining 由 2 变 1");

                        include::exec::primitive::thread::CurrentThread::sleep(include::chrono::primitive::Duration::fromms(10));

                        if (include::sync::primitive::AtomicBool::get(&context.returned, src::sync::primitive::Atomic_MemoryOrder::ACQUIRE)) {
                            LOGGER_LOG("❌ remaining 仍为 1，worker 却已返回");
                            abort();
                        }
                        if (latch.trywait()) {
                            LOGGER_LOG("❌ remaining 仍为 1，trywait 返回 true");
                            abort();
                        }
                        LOGGER_LOG("remaining 为 1，门仍关着");

                        latch.countdown();
                        LOGGER_LOG("已 countdown 第二次，remaining 归零");

                        worker.join();

                        if (!include::sync::primitive::AtomicBool::get(&context.returned, src::sync::primitive::Atomic_MemoryOrder::ACQUIRE)) {
                            LOGGER_LOG("❌ 归零后 worker 未返回");
                            abort();
                        }
                        if (!latch.trywait()) {
                            LOGGER_LOG("❌ 归零后 trywait 返回 false");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("减到零时置起") {
                        include::sync::pattern::latch::Latch latch(1);

                        latch.countdown();
                        LOGGER_LOG("count = 1，countdown 一次");

                        if (!latch.trywait()) {
                            LOGGER_LOG("❌ 归零后 trywait 返回 false");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testWait() -> void {
                LOGGER_INDENT_BLOCK("wait") {
                    LOGGER_INDENT_BLOCK("已置起时立即返回") {
                        include::sync::pattern::latch::Latch latch(0);

                        latch.wait();
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("未置起时阻塞到归零") {
                        include::sync::pattern::latch::Latch latch(1);
                        WaitContext context = { &latch, false, false };

                        include::exec::primitive::thread::Thread worker;
                        worker.start(&waitThread, &context);

                        while (!include::sync::primitive::AtomicBool::get(&context.entered, src::sync::primitive::Atomic_MemoryOrder::ACQUIRE)) {
                            include::exec::primitive::thread::CurrentThread::yield();
                        }
                        LOGGER_LOG("worker 已进入 wait");

                        include::exec::primitive::thread::CurrentThread::sleep(include::chrono::primitive::Duration::fromms(10));

                        if (include::sync::primitive::AtomicBool::get(&context.returned, src::sync::primitive::Atomic_MemoryOrder::ACQUIRE)) {
                            LOGGER_LOG("❌ 门未开，worker 却已返回");
                            abort();
                        }
                        LOGGER_LOG("worker 仍在阻塞");

                        latch.countdown();
                        LOGGER_LOG("已 countdown 归零");

                        worker.join();

                        if (!include::sync::primitive::AtomicBool::get(&context.returned, src::sync::primitive::Atomic_MemoryOrder::ACQUIRE)) {
                            LOGGER_LOG("❌ 归零后 worker 未返回");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("多个等待者同时被放行") {
                        constexpr u32 count = 4;
                        include::sync::pattern::latch::Latch latch(1);
                        WaitContext contexts[count];
                        include::exec::primitive::thread::Thread workers[count];

                        LOGGER_LOG("count = 1，准备 %u 个等待者", count);

                        for (u32 index = 0; index < count; index++) {
                            contexts[index].latch = &latch;
                            contexts[index].entered = false;
                            contexts[index].returned = false;
                            workers[index].start(&waitThread, &contexts[index]);
                        }

                        for (u32 index = 0; index < count; index++) {
                            while (!include::sync::primitive::AtomicBool::get(&contexts[index].entered, src::sync::primitive::Atomic_MemoryOrder::ACQUIRE)) {
                                include::exec::primitive::thread::CurrentThread::yield();
                            }
                        }
                        LOGGER_LOG("%u 个等待者全部进入 wait", count);

                        include::exec::primitive::thread::CurrentThread::sleep(include::chrono::primitive::Duration::fromms(10));

                        latch.countdown();
                        LOGGER_LOG("已 countdown 归零");

                        for (u32 index = 0; index < count; index++) {
                            workers[index].join();
                        }

                        for (u32 index = 0; index < count; index++) {
                            if (!include::sync::primitive::AtomicBool::get(&contexts[index].returned, src::sync::primitive::Atomic_MemoryOrder::ACQUIRE)) {
                                LOGGER_LOG("❌ 等待者 %u 未返回", index);
                                abort();
                            }
                        }
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testTryWait() -> void {
                LOGGER_INDENT_BLOCK("trywait") {
                    LOGGER_INDENT_BLOCK("反映 opened 状态") {
                        include::sync::pattern::latch::Latch latch(1);

                        if (latch.trywait()) {
                            LOGGER_LOG("❌ 未归零时 trywait 返回 true");
                            abort();
                        }
                        latch.countdown();
                        if (!latch.trywait()) {
                            LOGGER_LOG("❌ 归零后 trywait 返回 false");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testWaitFor() -> void {
                LOGGER_INDENT_BLOCK("waitfor") {
                    LOGGER_INDENT_BLOCK("已置起时立即返回 true") {
                        include::sync::pattern::latch::Latch latch(0);

                        if (!latch.waitfor(include::chrono::primitive::Duration::fromms(100))) {
                            LOGGER_LOG("❌ 已置起时 waitfor 返回 false");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("超时返回 false") {
                        include::sync::pattern::latch::Latch latch(1);

                        LOGGER_LOG("未归零，超时 20ms");

                        const auto before = include::chrono::primitive::MonotonicInstant::now();
                        const bool opened = latch.waitfor(include::chrono::primitive::Duration::fromms(20));
                        const auto elapsed = include::chrono::primitive::MonotonicInstant::now().diff(before);

                        LOGGER_LOG("返回 %s，实际等待 %lld 纳秒", opened ? "true" : "false", elapsed.tons());

                        if (opened) {
                            LOGGER_LOG("❌ 未归零时 waitfor 返回 true");
                            abort();
                        }
                        if (elapsed.tons() < 20000000) {
                            LOGGER_LOG("❌ 实际只等了 %lld 纳秒，不足 20 毫秒", elapsed.tons());
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("超时前归零返回 true") {
                        include::sync::pattern::latch::Latch latch(1);
                        WaitForContext context = { &latch, include::chrono::primitive::Duration::fromms(1000), false, false };

                        include::exec::primitive::thread::Thread worker;
                        worker.start(&waitForThread, &context);

                        while (!include::sync::primitive::AtomicBool::get(&context.entered, src::sync::primitive::Atomic_MemoryOrder::ACQUIRE)) {
                            include::exec::primitive::thread::CurrentThread::yield();
                        }
                        LOGGER_LOG("worker 已进入 waitfor");

                        include::exec::primitive::thread::CurrentThread::sleep(include::chrono::primitive::Duration::fromms(10));

                        latch.countdown();
                        LOGGER_LOG("已 countdown 归零");

                        worker.join();
                        LOGGER_LOG("worker 已退出，opened = %s", context.opened ? "true" : "false");

                        if (!context.opened) {
                            LOGGER_LOG("❌ 超时前归零，waitfor 返回 false");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testWaitUntil() -> void {
                LOGGER_INDENT_BLOCK("waituntil") {
                    LOGGER_INDENT_BLOCK("已置起时立即返回 true") {
                        include::sync::pattern::latch::Latch latch(0);

                        const auto deadline = include::chrono::primitive::MonotonicInstant::now().add(include::chrono::primitive::Duration::fromms(100));
                        if (!latch.waituntil(deadline)) {
                            LOGGER_LOG("❌ 已置起时 waituntil 返回 false");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("截止时间已过时返回 false") {
                        include::sync::pattern::latch::Latch latch(1);

                        const auto deadline = include::chrono::primitive::MonotonicInstant::now().sub(include::chrono::primitive::Duration::fromms(1));
                        if (latch.waituntil(deadline)) {
                            LOGGER_LOG("❌ 截止时间已过且未归零时 waituntil 返回 true");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("截止时间前归零返回 true") {
                        include::sync::pattern::latch::Latch latch(1);
                        WaitUntilContext context = { &latch, include::chrono::primitive::MonotonicInstant::now().add(include::chrono::primitive::Duration::fromms(1000)), false, false };

                        include::exec::primitive::thread::Thread worker;
                        worker.start(&waitUntilThread, &context);

                        while (!include::sync::primitive::AtomicBool::get(&context.entered, src::sync::primitive::Atomic_MemoryOrder::ACQUIRE)) {
                            include::exec::primitive::thread::CurrentThread::yield();
                        }
                        LOGGER_LOG("worker 已进入 waituntil");

                        include::exec::primitive::thread::CurrentThread::sleep(include::chrono::primitive::Duration::fromms(10));

                        latch.countdown();
                        LOGGER_LOG("已 countdown 归零");

                        worker.join();
                        LOGGER_LOG("worker 已退出，opened = %s", context.opened ? "true" : "false");

                        if (!context.opened) {
                            LOGGER_LOG("❌ 截止时间前归零，waituntil 返回 false");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
        }
    }

    auto Latch_test() -> void {
        LOGGER_INDENT_BLOCK("Latch 测试") {
            Internal::testLifetime();
            Internal::testCountdown();
            Internal::testWait();
            Internal::testTryWait();
            Internal::testWaitFor();
            Internal::testWaitUntil();
        }
    }
}