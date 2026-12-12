#include "../../../../include/nadir/sync/primitive/Muster.hpp"
#include "../../../../include/nadir/sync/primitive/Atomic.hpp"
#include "../../../../include/nadir/chrono/primitive/Duration.hpp"
#include "../../../../include/nadir/exec/primitive/thread/Thread.hpp"
#include "../../../../include/nadir/exec/primitive/thread/CurrentThread.hpp"
#include "../../../../common/CommonLogger.hpp"

#include <stdlib.h>

namespace Nadir::test::sync::primitive {
    namespace {
        namespace Internal {
            namespace {
                struct ReportContext {
                    include::sync::primitive::Muster* muster;
                    bool entered;
                    bool returned;
                };

                auto reportThread(void* inExternal) -> void {
                    auto* const context = (ReportContext*) inExternal;

                    include::sync::primitive::AtomicBool::set(&context->entered, true, src::sync::primitive::Atomic_MemoryOrder::RELEASE);
                    context->muster->report();
                    include::sync::primitive::AtomicBool::set(&context->returned, true, src::sync::primitive::Atomic_MemoryOrder::RELEASE);
                }
            }

            namespace {
                struct ArriveContext {
                    include::sync::primitive::Muster* muster;
                    bool* arrived;
                    u32 index;
                    u32 count;
                    bool passed;
                };

                auto arriveThread(void* inExternal) -> void {
                    auto* const context = (ArriveContext*) inExternal;

                    include::sync::primitive::AtomicBool::set(&context->arrived[context->index], true, src::sync::primitive::Atomic_MemoryOrder::RELEASE);
                    context->muster->report();

                    bool all = true;
                    for (u32 index = 0; index < context->count; index++) {
                        if (!include::sync::primitive::AtomicBool::get(&context->arrived[index], src::sync::primitive::Atomic_MemoryOrder::ACQUIRE)) {
                            all = false;
                        }
                    }
                    context->passed = all;
                }
            }

            namespace {
                struct GenerationContext {
                    include::sync::primitive::Muster* muster;
                    u32* slots;
                    u32 index;
                    u32 count;
                    bool passed;
                };

                auto generationThread(void* inExternal) -> void {
                    auto* const context = (GenerationContext*) inExternal;

                    include::sync::primitive::Atomic32::set(&context->slots[context->index], context->index * 10 + 1, src::sync::primitive::Atomic_MemoryOrder::RELAXED);
                    context->muster->report();

                    bool ok = true;
                    for (u32 index = 0; index < context->count; index++) {
                        if (include::sync::primitive::Atomic32::get(&context->slots[index], src::sync::primitive::Atomic_MemoryOrder::RELAXED) != index * 10 + 1) {
                            ok = false;
                        }
                    }
                    context->passed = ok;

                    context->muster->report();
                }
            }

            auto testLifetime() -> void {
                LOGGER_INDENT_BLOCK("生命周期") {
                    LOGGER_INDENT_BLOCK("count 为一时 report 立即返回") {
                        include::sync::primitive::Muster muster(1);

                        LOGGER_LOG("count = 1");
                        muster.report();
                        LOGGER_LOG("report 已返回");
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("参与者到齐后析构") {
                        include::sync::primitive::Muster muster(1);

                        muster.report();
                        LOGGER_LOG("count = 1 已 report，准备析构");
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testReport() -> void {
                LOGGER_INDENT_BLOCK("report") {
                    LOGGER_INDENT_BLOCK("参与者不足时阻塞") {
                        include::sync::primitive::Muster muster(2);
                        ReportContext context = { &muster, false, false };

                        LOGGER_LOG("count = 2，只启动 1 个参与者");

                        include::exec::primitive::thread::Thread worker;
                        worker.start(&reportThread, &context);

                        while (!include::sync::primitive::AtomicBool::get(&context.entered, src::sync::primitive::Atomic_MemoryOrder::ACQUIRE)) {
                            include::exec::primitive::thread::CurrentThread::yield();
                        }
                        LOGGER_LOG("worker 已进入 report");

                        include::exec::primitive::thread::CurrentThread::sleep(include::chrono::primitive::Duration::fromms(10));

                        if (include::sync::primitive::AtomicBool::get(&context.returned, src::sync::primitive::Atomic_MemoryOrder::ACQUIRE)) {
                            LOGGER_LOG("❌ 只有 1 个参与者，worker 却已返回");
                            abort();
                        }
                        LOGGER_LOG("worker 仍在阻塞");

                        muster.report();
                        LOGGER_LOG("主线程已 report，凑齐 2 个");

                        worker.join();

                        if (!include::sync::primitive::AtomicBool::get(&context.returned, src::sync::primitive::Atomic_MemoryOrder::ACQUIRE)) {
                            LOGGER_LOG("❌ 凑齐后 worker 未返回");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("全部参与者到齐后才全部放行") {
                        constexpr u32 count = 4;
                        include::sync::primitive::Muster muster(count);
                        bool arrived[count] = {};
                        ArriveContext contexts[count];
                        include::exec::primitive::thread::Thread workers[count];

                        LOGGER_LOG("count = %u，启动 %u 个参与者", count, count);

                        for (u32 index = 0; index < count; index++) {
                            contexts[index].muster = &muster;
                            contexts[index].arrived = arrived;
                            contexts[index].index = index;
                            contexts[index].count = count;
                            contexts[index].passed = false;
                            workers[index].start(&arriveThread, &contexts[index]);
                        }

                        for (u32 index = 0; index < count; index++) {
                            workers[index].join();
                        }

                        for (u32 index = 0; index < count; index++) {
                            if (!contexts[index].passed) {
                                LOGGER_LOG("❌ 参与者 %u 返回时仍有其他人未到", index);
                                abort();
                            }
                        }
                        LOGGER_LOG("%u 个参与者返回时均已看到全部到齐", count);
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("跨相位可见性") {
                        constexpr u32 count = 4;
                        include::sync::primitive::Muster muster(count);
                        u32 slots[count] = {};
                        GenerationContext contexts[count];
                        include::exec::primitive::thread::Thread workers[count];

                        LOGGER_LOG("count = %u，每代写入自己的槽位并在下一代校验", count);

                        for (u32 index = 0; index < count; index++) {
                            contexts[index].muster = &muster;
                            contexts[index].slots = slots;
                            contexts[index].index = index;
                            contexts[index].count = count;
                            contexts[index].passed = false;
                            workers[index].start(&generationThread, &contexts[index]);
                        }

                        for (u32 index = 0; index < count; index++) {
                            workers[index].join();
                        }

                        for (u32 index = 0; index < count; index++) {
                            if (!contexts[index].passed) {
                                LOGGER_LOG("❌ 参与者 %u 在第 2 代看不到全部槽位", index);
                                abort();
                            }
                        }
                        LOGGER_LOG("%u 个参与者第 2 代均看到全部槽位", count);
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
        }
    }

    auto Muster_test() -> void {
        LOGGER_INDENT_BLOCK("Muster 测试") {
            Internal::testLifetime();
            Internal::testReport();
        }
    }
}