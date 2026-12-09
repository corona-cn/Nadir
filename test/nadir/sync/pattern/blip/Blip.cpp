#include "../../../../../include/nadir/sync/pattern/blip/Blip.hpp"
#include "../../../../../include/nadir/sync/primitive/Atomic.hpp"
#include "../../../../../include/nadir/chrono/primitive/Duration.hpp"
#include "../../../../../include/nadir/chrono/primitive/MonotonicInstant.hpp"
#include "../../../../../include/nadir/exec/primitive/thread/Thread.hpp"
#include "../../../../../include/nadir/exec/primitive/thread/CurrentThread.hpp"
#include "../../../../../common/CommonLogger.hpp"

#include <stdlib.h>

namespace Nadir::test::sync::pattern::blip {
    namespace {
        namespace Internal {
            namespace {
                struct CatchContext {
                    include::sync::pattern::blip::Blip* blip;
                    bool entered;
                    bool returned;
                    bool caught;
                };

                auto catchThread(void* inExternal) -> void {
                    auto* const context = (CatchContext*) inExternal;

                    include::sync::primitive::AtomicBool::set(&context->entered, true, src::sync::primitive::Atomic_MemoryOrder::RELEASE);
                    context->caught = context->blip->catchop();
                    include::sync::primitive::AtomicBool::set(&context->returned, true, src::sync::primitive::Atomic_MemoryOrder::RELEASE);
                }
            }

            namespace {
                struct CatchForContext {
                    include::sync::pattern::blip::Blip* blip;
                    include::chrono::primitive::Duration timeout;
                    bool entered;
                    bool caught;
                };

                auto catchForThread(void* inExternal) -> void {
                    auto* const context = (CatchForContext*) inExternal;

                    include::sync::primitive::AtomicBool::set(&context->entered, true, src::sync::primitive::Atomic_MemoryOrder::RELEASE);
                    context->caught = context->blip->catchfor(context->timeout);
                }
            }

            namespace {
                struct CatchUntilContext {
                    include::sync::pattern::blip::Blip* blip;
                    include::chrono::primitive::MonotonicInstant deadline;
                    bool entered;
                    bool caught;
                };

                auto catchUntilThread(void* inExternal) -> void {
                    auto* const context = (CatchUntilContext*) inExternal;

                    include::sync::primitive::AtomicBool::set(&context->entered, true, src::sync::primitive::Atomic_MemoryOrder::RELEASE);
                    context->caught = context->blip->catchuntil(context->deadline);
                }
            }

            auto testLifetime() -> void {
                LOGGER_INDENT_BLOCK("生命周期") {
                    LOGGER_INDENT_BLOCK("构造后 pending 为 false") {
                        include::sync::pattern::blip::Blip blip;

                        if (blip.peek()) {
                            LOGGER_LOG("❌ 构造后 peek 返回 true");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("无等待者时析构") {
                        include::sync::pattern::blip::Blip blip;

                        blip.raise();
                        blip.clear();
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testRaise() -> void {
                LOGGER_INDENT_BLOCK("raise") {
                    LOGGER_INDENT_BLOCK("未置起时返回 true 并置起") {
                        include::sync::pattern::blip::Blip blip;

                        if (!blip.raise()) {
                            LOGGER_LOG("❌ 未置起时 raise 返回 false");
                            abort();
                        }
                        if (!blip.peek()) {
                            LOGGER_LOG("❌ raise 之后 peek 仍为 false");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("已置起时返回 false") {
                        include::sync::pattern::blip::Blip blip;

                        blip.raise();
                        if (blip.raise()) {
                            LOGGER_LOG("❌ 已置起时 raise 返回 true");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testClear() -> void {
                LOGGER_INDENT_BLOCK("clear") {
                    LOGGER_INDENT_BLOCK("已置起时返回 true 并清掉") {
                        include::sync::pattern::blip::Blip blip;

                        blip.raise();
                        if (!blip.clear()) {
                            LOGGER_LOG("❌ 已置起时 clear 返回 false");
                            abort();
                        }
                        if (blip.peek()) {
                            LOGGER_LOG("❌ clear 之后 peek 仍为 true");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("未置起时返回 false") {
                        include::sync::pattern::blip::Blip blip;

                        if (blip.clear()) {
                            LOGGER_LOG("❌ 未置起时 clear 返回 true");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testPeek() -> void {
                LOGGER_INDENT_BLOCK("peek") {
                    LOGGER_INDENT_BLOCK("反映 raise 与 clear") {
                        include::sync::pattern::blip::Blip blip;

                        if (blip.peek()) {
                            LOGGER_LOG("❌ 初始 peek 为 true");
                            abort();
                        }
                        blip.raise();
                        if (!blip.peek()) {
                            LOGGER_LOG("❌ raise 之后 peek 为 false");
                            abort();
                        }
                        blip.clear();
                        if (blip.peek()) {
                            LOGGER_LOG("❌ clear 之后 peek 为 true");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testCatch() -> void {
                LOGGER_INDENT_BLOCK("catchop") {
                    LOGGER_INDENT_BLOCK("已置起时立即返回 true 并消耗") {
                        include::sync::pattern::blip::Blip blip;

                        blip.raise();
                        if (!blip.catchop()) {
                            LOGGER_LOG("❌ 已置起时 catchop 返回 false");
                            abort();
                        }
                        if (blip.peek()) {
                            LOGGER_LOG("❌ catchop 之后 peek 仍为 true，说明未消耗");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("未置起时阻塞到 raise") {
                        include::sync::pattern::blip::Blip blip;
                        CatchContext context = { &blip, false, false, false };

                        include::exec::primitive::thread::Thread worker;
                        worker.start(&catchThread, &context);

                        while (!include::sync::primitive::AtomicBool::get(&context.entered, src::sync::primitive::Atomic_MemoryOrder::ACQUIRE)) {
                            include::exec::primitive::thread::CurrentThread::yield();
                        }
                        LOGGER_LOG("worker 已进入 catchop");

                        include::exec::primitive::thread::CurrentThread::sleep(include::chrono::primitive::Duration::fromms(10));

                        if (include::sync::primitive::AtomicBool::get(&context.returned, src::sync::primitive::Atomic_MemoryOrder::ACQUIRE)) {
                            LOGGER_LOG("❌ 未置起时 worker 却已返回");
                            abort();
                        }
                        LOGGER_LOG("worker 仍在阻塞");

                        blip.raise();
                        LOGGER_LOG("已 raise");

                        worker.join();

                        if (!context.caught) {
                            LOGGER_LOG("❌ raise 之后 catchop 返回 false");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("一次 raise 只让一个 catchop 成功") {
                        constexpr u32 count = 2;
                        include::sync::pattern::blip::Blip blip;
                        CatchContext contexts[count];
                        include::exec::primitive::thread::Thread workers[count];

                        LOGGER_LOG("准备 %u 个等待者", count);

                        for (u32 index = 0; index < count; index++) {
                            contexts[index].blip = &blip;
                            contexts[index].entered = false;
                            contexts[index].returned = false;
                            contexts[index].caught = false;
                            workers[index].start(&catchThread, &contexts[index]);
                        }

                        for (u32 index = 0; index < count; index++) {
                            while (!include::sync::primitive::AtomicBool::get(&contexts[index].entered, src::sync::primitive::Atomic_MemoryOrder::ACQUIRE)) {
                                include::exec::primitive::thread::CurrentThread::yield();
                            }
                        }
                        LOGGER_LOG("%u 个等待者全部进入 catchop", count);

                        include::exec::primitive::thread::CurrentThread::sleep(include::chrono::primitive::Duration::fromms(10));

                        blip.raise();
                        LOGGER_LOG("已 raise 一次");

                        include::exec::primitive::thread::CurrentThread::sleep(include::chrono::primitive::Duration::fromms(10));

                        u32 returned = 0;
                        u32 caught = 0;
                        for (u32 index = 0; index < count; index++) {
                            if (include::sync::primitive::AtomicBool::get(&contexts[index].returned, src::sync::primitive::Atomic_MemoryOrder::ACQUIRE)) {
                                returned++;
                                if (contexts[index].caught) {
                                    caught++;
                                }
                            }
                        }
                        LOGGER_LOG("第一次 raise 后已返回 %u 个，其中成功 %u 个", returned, caught);

                        if (returned != 1 || caught != 1) {
                            LOGGER_LOG("❌ 一次 raise 应恰好让一个 catchop 成功");
                            abort();
                        }

                        blip.raise();
                        LOGGER_LOG("已第二次 raise");

                        for (u32 index = 0; index < count; index++) {
                            workers[index].join();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testCatchFor() -> void {
                LOGGER_INDENT_BLOCK("catchfor") {
                    LOGGER_INDENT_BLOCK("已置起时立即返回 true") {
                        include::sync::pattern::blip::Blip blip;

                        blip.raise();
                        if (!blip.catchfor(include::chrono::primitive::Duration::fromms(100))) {
                            LOGGER_LOG("❌ 已置起时 catchfor 返回 false");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("超时返回 false") {
                        include::sync::pattern::blip::Blip blip;

                        LOGGER_LOG("未置起，超时 20ms");

                        const auto before = include::chrono::primitive::MonotonicInstant::now();
                        const bool caught = blip.catchfor(include::chrono::primitive::Duration::fromms(20));
                        const auto elapsed = include::chrono::primitive::MonotonicInstant::now().diff(before);

                        LOGGER_LOG("返回 %s，实际等待 %lld 纳秒", caught ? "true" : "false", elapsed.tons());

                        if (caught) {
                            LOGGER_LOG("❌ 未置起时 catchfor 返回 true");
                            abort();
                        }
                        if (elapsed.tons() < 20000000) {
                            LOGGER_LOG("❌ 实际只等了 %lld 纳秒，不足 20 毫秒", elapsed.tons());
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("超时前 raise 返回 true") {
                        include::sync::pattern::blip::Blip blip;
                        CatchForContext context = { &blip, include::chrono::primitive::Duration::fromms(1000), false, false };

                        include::exec::primitive::thread::Thread worker;
                        worker.start(&catchForThread, &context);

                        while (!include::sync::primitive::AtomicBool::get(&context.entered, src::sync::primitive::Atomic_MemoryOrder::ACQUIRE)) {
                            include::exec::primitive::thread::CurrentThread::yield();
                        }
                        LOGGER_LOG("worker 已进入 catchfor");

                        include::exec::primitive::thread::CurrentThread::sleep(include::chrono::primitive::Duration::fromms(10));

                        blip.raise();
                        LOGGER_LOG("已 raise");

                        worker.join();
                        LOGGER_LOG("worker 已退出，caught = %s", context.caught ? "true" : "false");

                        if (!context.caught) {
                            LOGGER_LOG("❌ 超时前 raise，catchfor 返回 false");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testCatchUntil() -> void {
                LOGGER_INDENT_BLOCK("catchuntil") {
                    LOGGER_INDENT_BLOCK("已置起时立即返回 true") {
                        include::sync::pattern::blip::Blip blip;

                        blip.raise();
                        const auto deadline = include::chrono::primitive::MonotonicInstant::now().add(include::chrono::primitive::Duration::fromms(100));

                        if (!blip.catchuntil(deadline)) {
                            LOGGER_LOG("❌ 已置起时 catchuntil 返回 false");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("截止时间已过时返回 false") {
                        include::sync::pattern::blip::Blip blip;

                        const auto deadline = include::chrono::primitive::MonotonicInstant::now().sub(include::chrono::primitive::Duration::fromms(1));

                        if (blip.catchuntil(deadline)) {
                            LOGGER_LOG("❌ 截止时间已过且未置起时 catchuntil 返回 true");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("截止时间前 raise 返回 true") {
                        include::sync::pattern::blip::Blip blip;
                        CatchUntilContext context = { &blip, include::chrono::primitive::MonotonicInstant::now().add(include::chrono::primitive::Duration::fromms(1000)), false, false };

                        include::exec::primitive::thread::Thread worker;
                        worker.start(&catchUntilThread, &context);

                        while (!include::sync::primitive::AtomicBool::get(&context.entered, src::sync::primitive::Atomic_MemoryOrder::ACQUIRE)) {
                            include::exec::primitive::thread::CurrentThread::yield();
                        }
                        LOGGER_LOG("worker 已进入 catchuntil");

                        include::exec::primitive::thread::CurrentThread::sleep(include::chrono::primitive::Duration::fromms(10));

                        blip.raise();
                        LOGGER_LOG("已 raise");

                        worker.join();
                        LOGGER_LOG("worker 已退出，caught = %s", context.caught ? "true" : "false");

                        if (!context.caught) {
                            LOGGER_LOG("❌ 截止时间前 raise，catchuntil 返回 false");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testDestroy() -> void {
                LOGGER_INDENT_BLOCK("销毁") {
                    LOGGER_INDENT_BLOCK("析构时等待者返回 false") {
                        CatchContext context = { nullptr, false, false, false };
                        include::exec::primitive::thread::Thread worker;

                        {
                            include::sync::pattern::blip::Blip blip;
                            context.blip = &blip;

                            worker.start(&catchThread, &context);

                            while (!include::sync::primitive::AtomicBool::get(&context.entered, src::sync::primitive::Atomic_MemoryOrder::ACQUIRE)) {
                                include::exec::primitive::thread::CurrentThread::yield();
                            }
                            LOGGER_LOG("worker 已进入 catchop，准备析构");

                            include::exec::primitive::thread::CurrentThread::sleep(include::chrono::primitive::Duration::fromms(10));
                        }

                        worker.join();
                        LOGGER_LOG("worker 已退出，caught = %s", context.caught ? "true" : "false");

                        if (context.caught) {
                            LOGGER_LOG("❌ 析构时 catchop 返回 true，应返回 false");
                            abort();
                        }
                        if (!include::sync::primitive::AtomicBool::get(&context.returned, src::sync::primitive::Atomic_MemoryOrder::ACQUIRE)) {
                            LOGGER_LOG("❌ 析构后 worker 未返回");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
        }
    }

    auto Blip_test() -> void {
        LOGGER_INDENT_BLOCK("Blip 测试") {
            Internal::testLifetime();
            Internal::testRaise();
            Internal::testClear();
            Internal::testPeek();
            Internal::testCatch();
            Internal::testCatchFor();
            Internal::testCatchUntil();
            Internal::testDestroy();
        }
    }
}