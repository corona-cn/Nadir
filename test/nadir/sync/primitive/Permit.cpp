#include "../include/nadir/sync/primitive/Permit.hpp"
#include "../include/nadir/sync/primitive/Atomic.hpp"
#include "../include/nadir/chrono/primitive/Duration.hpp"
#include "../include/nadir/chrono/primitive/MonotonicInstant.hpp"
#include "../include/nadir/exec/primitive/thread/Thread.hpp"
#include "../include/nadir/exec/primitive/thread/CurrentThread.hpp"
#include "../common/CommonLogger.hpp"

#include <stdlib.h>

namespace Nadir::test::sync::primitive {
    namespace {
        namespace Internal {
            namespace {
                struct TakeContext {
                    include::sync::primitive::Permit* permit;
                    bool entered;
                    bool returned;
                };

                auto takeThread(void* inExternal) -> void {
                    auto* const context = (TakeContext*) inExternal;

                    include::sync::primitive::AtomicBool::set(&context->entered, true, src::sync::primitive::Atomic_MemoryOrder::RELEASE);
                    context->permit->take();
                    include::sync::primitive::AtomicBool::set(&context->returned, true, src::sync::primitive::Atomic_MemoryOrder::RELEASE);
                }
            }

            namespace {
                struct TakeForContext {
                    include::sync::primitive::Permit* permit;
                    include::chrono::primitive::Duration timeout;
                    bool entered;
                    bool result;
                };

                auto takeForThread(void* inExternal) -> void {
                    auto* const context = (TakeForContext*) inExternal;

                    include::sync::primitive::AtomicBool::set(&context->entered, true, src::sync::primitive::Atomic_MemoryOrder::RELEASE);
                    context->result = context->permit->takefor(context->timeout);
                }
            }

            namespace {
                struct TakeUntilContext {
                    include::sync::primitive::Permit* permit;
                    include::chrono::primitive::MonotonicInstant deadline;
                    bool entered;
                    bool result;
                };

                auto takeUntilThread(void* inExternal) -> void {
                    auto* const context = (TakeUntilContext*) inExternal;

                    include::sync::primitive::AtomicBool::set(&context->entered, true, src::sync::primitive::Atomic_MemoryOrder::RELEASE);
                    context->result = context->permit->takeuntil(context->deadline);
                }
            }

            auto testLifetime() -> void {
                LOGGER_INDENT_BLOCK("生命周期") {
                    LOGGER_INDENT_BLOCK("构造后 available 大于零时可用") {
                        include::sync::primitive::Permit permit(2, 2);

                        if (!permit.trytake()) {
                            LOGGER_LOG("❌ available = 2，trytake 实际返回 false");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("无等待者时析构") {
                        include::sync::primitive::Permit permit(1, 0);

                        LOGGER_LOG("构造完成，available = 0，无等待者");
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testTake() -> void {
                LOGGER_INDENT_BLOCK("take") {
                    LOGGER_INDENT_BLOCK("available 大于零时立即返回") {
                        include::sync::primitive::Permit permit(1, 1);

                        LOGGER_LOG("available = 1");
                        permit.take();
                        LOGGER_LOG("take 已返回");

                        if (permit.trytake()) {
                            LOGGER_LOG("❌ take 之后 trytake 仍返回 true");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("available 为零时阻塞到 give") {
                        include::sync::primitive::Permit permit(1, 0);
                        TakeContext context = { &permit, false, false };

                        LOGGER_LOG("available = 0");

                        include::exec::primitive::thread::Thread worker;
                        worker.start(&takeThread, &context);

                        while (!include::sync::primitive::AtomicBool::get(&context.entered, src::sync::primitive::Atomic_MemoryOrder::ACQUIRE)) {
                            include::exec::primitive::thread::CurrentThread::yield();
                        }
                        LOGGER_LOG("worker 已进入 take");

                        include::exec::primitive::thread::CurrentThread::sleep(include::chrono::primitive::Duration::fromms(10));

                        if (include::sync::primitive::AtomicBool::get(&context.returned, src::sync::primitive::Atomic_MemoryOrder::ACQUIRE)) {
                            LOGGER_LOG("❌ available 仍为 0，worker 却已返回");
                            abort();
                        }
                        LOGGER_LOG("worker 仍在阻塞");

                        permit.give();
                        LOGGER_LOG("已 give");

                        worker.join();

                        if (!include::sync::primitive::AtomicBool::get(&context.returned, src::sync::primitive::Atomic_MemoryOrder::ACQUIRE)) {
                            LOGGER_LOG("❌ give 之后 worker 未返回");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("give 只唤醒一个等待者") {
                        constexpr u32 count = 2;
                        include::sync::primitive::Permit permit(1, 0);
                        TakeContext contexts[count];
                        include::exec::primitive::thread::Thread workers[count];

                        LOGGER_LOG("capacity = 1，准备 %u 个等待者", count);

                        for (u32 index = 0; index < count; index++) {
                            contexts[index].permit = &permit;
                            contexts[index].entered = false;
                            contexts[index].returned = false;
                            workers[index].start(&takeThread, &contexts[index]);
                        }

                        for (u32 index = 0; index < count; index++) {
                            while (!include::sync::primitive::AtomicBool::get(&contexts[index].entered, src::sync::primitive::Atomic_MemoryOrder::ACQUIRE)) {
                                include::exec::primitive::thread::CurrentThread::yield();
                            }
                        }
                        LOGGER_LOG("%u 个等待者全部进入 take", count);

                        include::exec::primitive::thread::CurrentThread::sleep(include::chrono::primitive::Duration::fromms(10));

                        permit.give();
                        LOGGER_LOG("已 give 一次");

                        include::exec::primitive::thread::CurrentThread::sleep(include::chrono::primitive::Duration::fromms(10));

                        u32 returned = 0;
                        for (u32 index = 0; index < count; index++) {
                            if (include::sync::primitive::AtomicBool::get(&contexts[index].returned, src::sync::primitive::Atomic_MemoryOrder::ACQUIRE)) {
                                returned++;
                            }
                        }
                        LOGGER_LOG("第一次 give 后已返回的等待者数量 = %u", returned);

                        if (returned != 1) {
                            LOGGER_LOG("❌ 应恰好一个返回，实际 %u 个", returned);
                            abort();
                        }

                        permit.give();
                        LOGGER_LOG("已第二次 give");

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
            auto testTryTake() -> void {
                LOGGER_INDENT_BLOCK("trytake") {
                    LOGGER_INDENT_BLOCK("available 大于零时返回 true") {
                        include::sync::primitive::Permit permit(1, 1);

                        LOGGER_LOG("available = 1");
                        if (!permit.trytake()) {
                            LOGGER_LOG("❌ 实际返回 false");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("available 为零时返回 false") {
                        include::sync::primitive::Permit permit(1, 0);

                        LOGGER_LOG("available = 0");
                        if (permit.trytake()) {
                            LOGGER_LOG("❌ 实际返回 true");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("连续取到零后返回 false") {
                        include::sync::primitive::Permit permit(2, 2);

                        LOGGER_LOG("available = 2");

                        if (!permit.trytake()) {
                            LOGGER_LOG("❌ 第一次 trytake 实际返回 false");
                            abort();
                        }
                        if (!permit.trytake()) {
                            LOGGER_LOG("❌ 第二次 trytake 实际返回 false");
                            abort();
                        }
                        if (permit.trytake()) {
                            LOGGER_LOG("❌ 第三次 trytake 实际返回 true");
                            abort();
                        }
                        LOGGER_LOG("前两次 true，第三次 false");
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testTakeFor() -> void {
                LOGGER_INDENT_BLOCK("takefor") {
                    LOGGER_INDENT_BLOCK("available 大于零时立即返回 true") {
                        include::sync::primitive::Permit permit(1, 1);

                        LOGGER_LOG("available = 1，超时 100ms");
                        if (!permit.takefor(include::chrono::primitive::Duration::fromms(100))) {
                            LOGGER_LOG("❌ 实际返回 false");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("超时返回 false") {
                        include::sync::primitive::Permit permit(1, 0);

                        LOGGER_LOG("available = 0，超时 20ms");

                        const auto before = include::chrono::primitive::MonotonicInstant::now();
                        const bool result = permit.takefor(include::chrono::primitive::Duration::fromms(20));
                        const auto elapsed = include::chrono::primitive::MonotonicInstant::now().diff(before);

                        LOGGER_LOG("返回 %s，实际等待 %lld 纳秒", result ? "true" : "false", elapsed.tons());

                        if (result) {
                            LOGGER_LOG("❌ 实际返回 true");
                            abort();
                        }
                        if (elapsed.tons() < 20000000) {
                            LOGGER_LOG("❌ 实际只等了 %lld 纳秒，不足 20 毫秒", elapsed.tons());
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("超时前 give 返回 true") {
                        include::sync::primitive::Permit permit(1, 0);
                        TakeForContext context = { &permit, include::chrono::primitive::Duration::fromms(1000), false, false };

                        LOGGER_LOG("available = 0，超时 1000ms");

                        include::exec::primitive::thread::Thread worker;
                        worker.start(&takeForThread, &context);

                        while (!include::sync::primitive::AtomicBool::get(&context.entered, src::sync::primitive::Atomic_MemoryOrder::ACQUIRE)) {
                            include::exec::primitive::thread::CurrentThread::yield();
                        }
                        LOGGER_LOG("worker 已进入 takefor");

                        include::exec::primitive::thread::CurrentThread::sleep(include::chrono::primitive::Duration::fromms(10));

                        permit.give();
                        LOGGER_LOG("已 give");

                        worker.join();
                        LOGGER_LOG("worker 已退出，result = %s", context.result ? "true" : "false");

                        if (!context.result) {
                            LOGGER_LOG("❌ 超时前 give，实际返回 false");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testTakeUntil() -> void {
                LOGGER_INDENT_BLOCK("takeuntil") {
                    LOGGER_INDENT_BLOCK("available 大于零时立即返回 true") {
                        include::sync::primitive::Permit permit(1, 1);

                        const auto deadline = include::chrono::primitive::MonotonicInstant::now().add(include::chrono::primitive::Duration::fromms(100));
                        LOGGER_LOG("available = 1，deadline 在 100ms 后");

                        if (!permit.takeuntil(deadline)) {
                            LOGGER_LOG("❌ 实际返回 false");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("截止时间已过时返回 false") {
                        include::sync::primitive::Permit permit(1, 0);

                        const auto deadline = include::chrono::primitive::MonotonicInstant::now().sub(include::chrono::primitive::Duration::fromms(1));
                        LOGGER_LOG("available = 0，deadline 在 1ms 前");

                        if (permit.takeuntil(deadline)) {
                            LOGGER_LOG("❌ 实际返回 true");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("截止时间前 give 返回 true") {
                        include::sync::primitive::Permit permit(1, 0);
                        TakeUntilContext context = { &permit, include::chrono::primitive::MonotonicInstant::now().add(include::chrono::primitive::Duration::fromms(1000)), false, false };

                        LOGGER_LOG("available = 0，deadline 在 1000ms 后");

                        include::exec::primitive::thread::Thread worker;
                        worker.start(&takeUntilThread, &context);

                        while (!include::sync::primitive::AtomicBool::get(&context.entered, src::sync::primitive::Atomic_MemoryOrder::ACQUIRE)) {
                            include::exec::primitive::thread::CurrentThread::yield();
                        }
                        LOGGER_LOG("worker 已进入 takeuntil");

                        include::exec::primitive::thread::CurrentThread::sleep(include::chrono::primitive::Duration::fromms(10));

                        permit.give();
                        LOGGER_LOG("已 give");

                        worker.join();
                        LOGGER_LOG("worker 已退出，result = %s", context.result ? "true" : "false");

                        if (!context.result) {
                            LOGGER_LOG("❌ 截止时间前 give，实际返回 false");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testGive() -> void {
                LOGGER_INDENT_BLOCK("give") {
                    LOGGER_INDENT_BLOCK("give 后 trytake 成功") {
                        include::sync::primitive::Permit permit(1, 0);

                        LOGGER_LOG("available = 0，give 一次");
                        permit.give();

                        if (!permit.trytake()) {
                            LOGGER_LOG("❌ give 之后 trytake 实际返回 false");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("available 已满时 give 不再增加") {
                        include::sync::primitive::Permit permit(1, 1);

                        LOGGER_LOG("capacity = 1，available = 1");
                        permit.give();
                        LOGGER_LOG("已 give 一次（应无效果）");

                        if (!permit.trytake()) {
                            LOGGER_LOG("❌ 第一次 trytake 实际返回 false");
                            abort();
                        }
                        if (permit.trytake()) {
                            LOGGER_LOG("❌ 第二次 trytake 实际返回 true，说明 give 让额度超过了 capacity");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
        }
    }

    auto Permit_test() -> void {
        LOGGER_INDENT_BLOCK("Permit 测试") {
            Internal::testLifetime();
            Internal::testTake();
            Internal::testTryTake();
            Internal::testTakeFor();
            Internal::testTakeUntil();
            Internal::testGive();
        }
    }
}