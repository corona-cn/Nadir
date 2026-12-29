#include "../../../../../include/nadir/sync/pattern/once/OnceCell.hpp"
#include "../../../../../include/nadir/sync/primitive/Atomic.hpp"
#include "../../../../../include/nadir/sync/primitive/Muster.hpp"
#include "../../../../../include/nadir/chrono/primitive/Duration.hpp"
#include "../../../../../include/nadir/exec/primitive/thread/Thread.hpp"
#include "../../../../../include/nadir/exec/primitive/thread/CurrentThread.hpp"
#include "../../../../../common/CommonLogger.hpp"

#include <stdlib.h>

namespace Nadir::test::sync::pattern::once {
    namespace {
        namespace Internal {
            namespace {
                struct OccupyContext {
                    OnceCell* cell;
                    bool entered;
                    bool returned;
                    bool occupied;
                };

                auto occupyThread(void* inExternal) -> void {
                    auto* const context = (OccupyContext*) inExternal;

                    AtomicBool::set(&context->entered, true, src::sync::primitive::Atomic::MemoryOrder::RELEASE);
                    context->occupied = context->cell->occupy();
                    AtomicBool::set(&context->returned, true, src::sync::primitive::Atomic::MemoryOrder::RELEASE);
                }
            }

            namespace {
                struct OccupySealContext {
                    OnceCell* cell;
                    Muster* muster;
                    bool occupied;
                };

                auto occupySealThread(void* inExternal) -> void {
                    auto* const context = (OccupySealContext*) inExternal;

                    context->muster->report();

                    context->occupied = context->cell->occupy();
                    if (context->occupied) {
                        context->cell->seal();
                    }
                }
            }

            auto testLifetime() -> void {
                LOGGER_INDENT_BLOCK("生命周期") {
                    LOGGER_INDENT_BLOCK("构造后为 VACANT") {
                        OnceCell cell;

                        if (cell.state() != src::sync::pattern::once::OnceCell::State::VACANT) {
                            LOGGER_LOG("❌ 构造后 state 不是 VACANT");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("无等待者时析构") {
                        OnceCell cell;

                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testOccupy() -> void {
                LOGGER_INDENT_BLOCK("occupy") {
                    LOGGER_INDENT_BLOCK("VACANT 时成功并转为 OCCUPIED") {
                        OnceCell cell;

                        if (!cell.occupy()) {
                            LOGGER_LOG("❌ VACANT 时 occupy 返回 false");
                            abort();
                        }
                        if (cell.state() != src::sync::pattern::once::OnceCell::State::OCCUPIED) {
                            LOGGER_LOG("❌ occupy 成功后 state 不是 OCCUPIED");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("已 OCCUPIED 时阻塞到 seal") {
                        OnceCell cell;
                        OccupyContext context = { &cell, false, false, false };

                        cell.occupy();
                        LOGGER_LOG("主线程已占用");

                        Thread worker;
                        worker.start(&occupyThread, &context);

                        while (!AtomicBool::get(&context.entered, src::sync::primitive::Atomic::MemoryOrder::ACQUIRE)) {
                            include::exec::primitive::thread::CurrentThread::yield();
                        }
                        LOGGER_LOG("worker 已进入 occupy");

                        include::exec::primitive::thread::CurrentThread::sleepFor(Duration::fromms(10));

                        if (AtomicBool::get(&context.returned, src::sync::primitive::Atomic::MemoryOrder::ACQUIRE)) {
                            LOGGER_LOG("❌ 已 OCCUPIED 时 worker 却已返回");
                            abort();
                        }
                        LOGGER_LOG("worker 仍在阻塞");

                        cell.seal();
                        LOGGER_LOG("主线程已 seal");

                        worker.join();
                        LOGGER_LOG("worker 已退出，occupied = %s", context.occupied ? "true" : "false");

                        if (context.occupied) {
                            LOGGER_LOG("❌ 第二个 occupy 返回 true");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("两个线程竞争恰好一个成功") {
                        constexpr u32 count = 2;
                        OnceCell cell;
                        Muster muster(count);
                        OccupySealContext contexts[count];
                        Thread workers[count];

                        LOGGER_LOG("%u 个线程同时 occupy", count);

                        for (u32 index = 0; index < count; index++) {
                            contexts[index].cell = &cell;
                            contexts[index].muster = &muster;
                            contexts[index].occupied = false;
                            workers[index].start(&occupySealThread, &contexts[index]);
                        }

                        for (u32 index = 0; index < count; index++) {
                            workers[index].join();
                        }

                        u32 occupied = 0;
                        for (u32 index = 0; index < count; index++) {
                            if (contexts[index].occupied) {
                                occupied++;
                            }
                        }
                        LOGGER_LOG("成功占用的线程数 = %u", occupied);

                        if (occupied != 1) {
                            LOGGER_LOG("❌ 应恰好一个线程成功，实际 %u 个", occupied);
                            abort();
                        }
                        if (cell.state() != src::sync::pattern::once::OnceCell::State::SEALED) {
                            LOGGER_LOG("❌ 竞争结束后 state 不是 SEALED");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("已 SEALED 时立即返回 false") {
                        OnceCell cell;

                        cell.occupy();
                        cell.seal();
                        LOGGER_LOG("已 occupy 并 seal");

                        if (cell.occupy()) {
                            LOGGER_LOG("❌ 已 SEALED 时 occupy 返回 true");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testSeal() -> void {
                LOGGER_INDENT_BLOCK("seal") {
                    LOGGER_INDENT_BLOCK("OCCUPIED 时成功并转为 SEALED") {
                        OnceCell cell;

                        cell.occupy();
                        if (!cell.seal()) {
                            LOGGER_LOG("❌ OCCUPIED 时 seal 返回 false");
                            abort();
                        }
                        if (cell.state() != src::sync::pattern::once::OnceCell::State::SEALED) {
                            LOGGER_LOG("❌ seal 成功后 state 不是 SEALED");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("VACANT 时返回 false") {
                        OnceCell cell;

                        if (cell.seal()) {
                            LOGGER_LOG("❌ VACANT 时 seal 返回 true");
                            abort();
                        }
                        if (cell.state() != src::sync::pattern::once::OnceCell::State::VACANT) {
                            LOGGER_LOG("❌ 失败的 seal 改变了 state");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("已 SEALED 时返回 false") {
                        OnceCell cell;

                        cell.occupy();
                        cell.seal();

                        if (cell.seal()) {
                            LOGGER_LOG("❌ 已 SEALED 时 seal 返回 true");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testState() -> void {
                LOGGER_INDENT_BLOCK("state") {
                    LOGGER_INDENT_BLOCK("按 occupy 与 seal 依次推进") {
                        OnceCell cell;

                        if (cell.state() != src::sync::pattern::once::OnceCell::State::VACANT) {
                            LOGGER_LOG("❌ 初始 state 不是 VACANT");
                            abort();
                        }
                        cell.occupy();
                        if (cell.state() != src::sync::pattern::once::OnceCell::State::OCCUPIED) {
                            LOGGER_LOG("❌ occupy 后 state 不是 OCCUPIED");
                            abort();
                        }
                        cell.seal();
                        if (cell.state() != src::sync::pattern::once::OnceCell::State::SEALED) {
                            LOGGER_LOG("❌ seal 后 state 不是 SEALED");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
        }
    }


    namespace OnceCell {
        auto test() -> void {
            LOGGER_INDENT_BLOCK("OnceCell 测试") {
                Internal::testLifetime();
                Internal::testOccupy();
                Internal::testSeal();
                Internal::testState();
            }
        }
    }
}