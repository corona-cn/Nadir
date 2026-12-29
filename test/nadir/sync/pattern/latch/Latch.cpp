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
                    Latch* latch;
                    bool entered;
                    bool returned;
                };

                auto waitThread(void* inExternal) -> void {
                    auto* const context = (WaitContext*) inExternal;

                    AtomicBool::set(&context->entered, true, src::sync::primitive::Atomic::MemoryOrder::RELEASE);
                    context->latch->wait();
                    AtomicBool::set(&context->returned, true, src::sync::primitive::Atomic::MemoryOrder::RELEASE);
                }
            }

            namespace {
                struct WaitForContext {
                    Latch* latch;
                    Duration timeout;
                    bool entered;
                    bool opened;
                };

                auto waitForThread(void* inExternal) -> void {
                    auto* const context = (WaitForContext*) inExternal;

                    AtomicBool::set(&context->entered, true, src::sync::primitive::Atomic::MemoryOrder::RELEASE);
                    context->opened = context->latch->waitFor(context->timeout);
                }
            }

            namespace {
                struct WaitUntilContext {
                    Latch* latch;
                    MonotonicInstant deadline;
                    bool entered;
                    bool opened;
                };

                auto waitUntilThread(void* inExternal) -> void {
                    auto* const context = (WaitUntilContext*) inExternal;

                    AtomicBool::set(&context->entered, true, src::sync::primitive::Atomic::MemoryOrder::RELEASE);
                    context->opened = context->latch->waitUntil(context->deadline);
                }
            }

            auto testLifetime() -> void {
                LOGGER_INDENT_BLOCK("生命周期") {
                    LOGGER_INDENT_BLOCK("count 为零时门一开始就开") {
                        Latch latch(0);

                        if (!latch.tryWait()) {
                            LOGGER_LOG("❌ count = 0，trywait 返回 false");
                            abort();
                        }
                        latch.wait();
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("count 大于零时门一开始关着") {
                        Latch latch(2);

                        if (latch.tryWait()) {
                            LOGGER_LOG("❌ count = 2，trywait 返回 true");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("无等待者时析构") {
                        Latch latch(1);

                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testCountdown() -> void {
                LOGGER_INDENT_BLOCK("countdown") {
                    LOGGER_INDENT_BLOCK("减到一时不置起") {
                        Latch latch(2);
                        WaitContext context = { &latch, false, false };

                        Thread worker;
                        worker.start(&waitThread, &context);

                        while (!AtomicBool::get(&context.entered, src::sync::primitive::Atomic::MemoryOrder::ACQUIRE)) {
                            include::exec::primitive::thread::CurrentThread::yield();
                        }
                        LOGGER_LOG("worker 已进入 wait");

                        include::exec::primitive::thread::CurrentThread::sleepFor(Duration::fromms(10));

                        latch.countdown();
                        LOGGER_LOG("已 countdown 一次，remaining 由 2 变 1");

                        include::exec::primitive::thread::CurrentThread::sleepFor(Duration::fromms(10));

                        if (AtomicBool::get(&context.returned, src::sync::primitive::Atomic::MemoryOrder::ACQUIRE)) {
                            LOGGER_LOG("❌ remaining 仍为 1，worker 却已返回");
                            abort();
                        }
                        if (latch.tryWait()) {
                            LOGGER_LOG("❌ remaining 仍为 1，trywait 返回 true");
                            abort();
                        }
                        LOGGER_LOG("remaining 为 1，门仍关着");

                        latch.countdown();
                        LOGGER_LOG("已 countdown 第二次，remaining 归零");

                        worker.join();

                        if (!AtomicBool::get(&context.returned, src::sync::primitive::Atomic::MemoryOrder::ACQUIRE)) {
                            LOGGER_LOG("❌ 归零后 worker 未返回");
                            abort();
                        }
                        if (!latch.tryWait()) {
                            LOGGER_LOG("❌ 归零后 trywait 返回 false");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("减到零时置起") {
                        Latch latch(1);

                        latch.countdown();
                        LOGGER_LOG("count = 1，countdown 一次");

                        if (!latch.tryWait()) {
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
                        Latch latch(0);

                        latch.wait();
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("未置起时阻塞到归零") {
                        Latch latch(1);
                        WaitContext context = { &latch, false, false };

                        Thread worker;
                        worker.start(&waitThread, &context);

                        while (!AtomicBool::get(&context.entered, src::sync::primitive::Atomic::MemoryOrder::ACQUIRE)) {
                            include::exec::primitive::thread::CurrentThread::yield();
                        }
                        LOGGER_LOG("worker 已进入 wait");

                        include::exec::primitive::thread::CurrentThread::sleepFor(Duration::fromms(10));

                        if (AtomicBool::get(&context.returned, src::sync::primitive::Atomic::MemoryOrder::ACQUIRE)) {
                            LOGGER_LOG("❌ 门未开，worker 却已返回");
                            abort();
                        }
                        LOGGER_LOG("worker 仍在阻塞");

                        latch.countdown();
                        LOGGER_LOG("已 countdown 归零");

                        worker.join();

                        if (!AtomicBool::get(&context.returned, src::sync::primitive::Atomic::MemoryOrder::ACQUIRE)) {
                            LOGGER_LOG("❌ 归零后 worker 未返回");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("多个等待者同时被放行") {
                        constexpr u32 count = 4;
                        Latch latch(1);
                        WaitContext contexts[count];
                        Thread workers[count];

                        LOGGER_LOG("count = 1，准备 %u 个等待者", count);

                        for (u32 index = 0; index < count; index++) {
                            contexts[index].latch = &latch;
                            contexts[index].entered = false;
                            contexts[index].returned = false;
                            workers[index].start(&waitThread, &contexts[index]);
                        }

                        for (u32 index = 0; index < count; index++) {
                            while (!AtomicBool::get(&contexts[index].entered, src::sync::primitive::Atomic::MemoryOrder::ACQUIRE)) {
                                include::exec::primitive::thread::CurrentThread::yield();
                            }
                        }
                        LOGGER_LOG("%u 个等待者全部进入 wait", count);

                        include::exec::primitive::thread::CurrentThread::sleepFor(Duration::fromms(10));

                        latch.countdown();
                        LOGGER_LOG("已 countdown 归零");

                        for (u32 index = 0; index < count; index++) {
                            workers[index].join();
                        }

                        for (u32 index = 0; index < count; index++) {
                            if (!AtomicBool::get(&contexts[index].returned, src::sync::primitive::Atomic::MemoryOrder::ACQUIRE)) {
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
                        Latch latch(1);

                        if (latch.tryWait()) {
                            LOGGER_LOG("❌ 未归零时 trywait 返回 true");
                            abort();
                        }
                        latch.countdown();
                        if (!latch.tryWait()) {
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
                        Latch latch(0);

                        if (!latch.waitFor(Duration::fromms(100))) {
                            LOGGER_LOG("❌ 已置起时 waitfor 返回 false");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("超时返回 false") {
                        Latch latch(1);

                        LOGGER_LOG("未归零，超时 20ms");

                        const auto before = MonotonicInstant::now();
                        const bool opened = latch.waitFor(Duration::fromms(20));
                        const auto elapsed = MonotonicInstant::now().diff(before);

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
                        Latch latch(1);
                        WaitForContext context = { &latch, Duration::fromms(1000), false, false };

                        Thread worker;
                        worker.start(&waitForThread, &context);

                        while (!AtomicBool::get(&context.entered, src::sync::primitive::Atomic::MemoryOrder::ACQUIRE)) {
                            include::exec::primitive::thread::CurrentThread::yield();
                        }
                        LOGGER_LOG("worker 已进入 waitfor");

                        include::exec::primitive::thread::CurrentThread::sleepFor(Duration::fromms(10));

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
                        Latch latch(0);

                        const auto deadline = MonotonicInstant::now().add(Duration::fromms(100));
                        if (!latch.waitUntil(deadline)) {
                            LOGGER_LOG("❌ 已置起时 waituntil 返回 false");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("截止时间已过时返回 false") {
                        Latch latch(1);

                        const auto deadline = MonotonicInstant::now().sub(Duration::fromms(1));
                        if (latch.waitUntil(deadline)) {
                            LOGGER_LOG("❌ 截止时间已过且未归零时 waituntil 返回 true");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("截止时间前归零返回 true") {
                        Latch latch(1);
                        WaitUntilContext context = { &latch, MonotonicInstant::now().add(Duration::fromms(1000)), false, false };

                        Thread worker;
                        worker.start(&waitUntilThread, &context);

                        while (!AtomicBool::get(&context.entered, src::sync::primitive::Atomic::MemoryOrder::ACQUIRE)) {
                            include::exec::primitive::thread::CurrentThread::yield();
                        }
                        LOGGER_LOG("worker 已进入 waituntil");

                        include::exec::primitive::thread::CurrentThread::sleepFor(Duration::fromms(10));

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


    namespace Latch {
        auto test() -> void {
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
}