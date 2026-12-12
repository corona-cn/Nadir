#include "../../../../include/nadir/sync/primitive/MemoryFence.hpp"
#include "../../../../include/nadir/sync/primitive/Atomic.hpp"
#include "../../../../include/nadir/sync/primitive/Muster.hpp"
#include "../../../../include/nadir/exec/primitive/thread/Thread.hpp"
#include "../../../../include/nadir/exec/primitive/thread/CurrentThread.hpp"
#include "../../../../common/CommonLogger.hpp"

#include <stdlib.h>

namespace Nadir::test::sync::primitive {
    namespace {
        namespace Internal {
            namespace {
                constexpr u32 DEKKER_ITERATIONS = 1000;

                struct DekkerContext {
                    u32* mine;
                    u32* theirs;
                    include::sync::primitive::Muster* muster;
                    u32 observed[DEKKER_ITERATIONS];
                };

                auto dekkerThread(void* inExternal) -> void {
                    auto* const context = (DekkerContext*) inExternal;

                    for (u32 index = 0; index < DEKKER_ITERATIONS; index++) {
                        context->muster->report();

                        include::sync::primitive::Atomic32::set(context->mine, 1, src::sync::primitive::Atomic_MemoryOrder::RELAXED);
                        include::sync::primitive::MemoryFence::seqcst();
                        context->observed[index] = include::sync::primitive::Atomic32::get(context->theirs, src::sync::primitive::Atomic_MemoryOrder::RELAXED);

                        context->muster->report();

                        include::sync::primitive::Atomic32::set(context->mine, 0, src::sync::primitive::Atomic_MemoryOrder::RELAXED);
                    }
                }
            }

            namespace {
                constexpr u32 PASS_ITERATIONS = 100;

                struct PassContext {
                    bool writer;
                    u32* data;
                    u32* flag;
                    include::sync::primitive::Muster* muster;
                    u32 failures;
                };

                auto passThread(void* inExternal) -> void {
                    auto* const context = (PassContext*) inExternal;

                    if (context->writer) {
                        for (u32 index = 0; index < PASS_ITERATIONS; index++) {
                            context->muster->report();

                            include::sync::primitive::Atomic32::set(context->data, index + 1, src::sync::primitive::Atomic_MemoryOrder::RELAXED);
                            include::sync::primitive::MemoryFence::release();
                            include::sync::primitive::Atomic32::set(context->flag, 1, src::sync::primitive::Atomic_MemoryOrder::RELAXED);

                            context->muster->report();

                            include::sync::primitive::Atomic32::set(context->flag, 0, src::sync::primitive::Atomic_MemoryOrder::RELAXED);
                        }
                    } else {
                        for (u32 index = 0; index < PASS_ITERATIONS; index++) {
                            context->muster->report();

                            while (include::sync::primitive::Atomic32::get(context->flag, src::sync::primitive::Atomic_MemoryOrder::RELAXED) == 0) {
                                include::exec::primitive::thread::CurrentThread::yield();
                            }
                            include::sync::primitive::MemoryFence::acquire();

                            if (include::sync::primitive::Atomic32::get(context->data, src::sync::primitive::Atomic_MemoryOrder::RELAXED) != index + 1) {
                                context->failures++;
                            }

                            context->muster->report();
                        }
                    }
                }
            }

            auto testLifetime() -> void {
                LOGGER_INDENT_BLOCK("生命周期") {
                    LOGGER_INDENT_BLOCK("四个函数可调用") {
                        include::sync::primitive::MemoryFence::acquire();
                        include::sync::primitive::MemoryFence::release();
                        include::sync::primitive::MemoryFence::acqrel();
                        include::sync::primitive::MemoryFence::seqcst();

                        LOGGER_LOG("acquire / release / acqrel / seqcst 均已调用完成");
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testSeqcst() -> void {
                LOGGER_INDENT_BLOCK("seqcst") {
                    LOGGER_INDENT_BLOCK("防止 StoreLoad 重排") {
                        u32 x = 0;
                        u32 y = 0;
                        include::sync::primitive::Muster muster(2);

                        DekkerContext contextA = { &x, &y, &muster, {} };
                        DekkerContext contextB = { &y, &x, &muster, {} };

                        LOGGER_LOG("Dekker 结构，%u 轮", DEKKER_ITERATIONS);

                        include::exec::primitive::thread::Thread workerA;
                        include::exec::primitive::thread::Thread workerB;
                        workerA.start(&dekkerThread, &contextA);
                        workerB.start(&dekkerThread, &contextB);

                        workerA.join();
                        workerB.join();

                        u32 reordered = 0;
                        for (u32 index = 0; index < DEKKER_ITERATIONS; index++) {
                            if (contextA.observed[index] == 0 && contextB.observed[index] == 0) {
                                reordered++;
                            }
                        }
                        LOGGER_LOG("双方同时读到 0 的轮次 = %u", reordered);

                        if (reordered > 0) {
                            LOGGER_LOG("❌ 存在 StoreLoad 重排");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testPairing() -> void {
                LOGGER_INDENT_BLOCK("配对") {
                    LOGGER_INDENT_BLOCK("release 写与 acquire 读的可见性") {
                        u32 data = 0;
                        u32 flag = 0;
                        include::sync::primitive::Muster muster(2);

                        PassContext writerContext = { true, &data, &flag, &muster, 0 };
                        PassContext readerContext = { false, &data, &flag, &muster, 0 };

                        LOGGER_LOG("Message Passing，%u 轮", PASS_ITERATIONS);

                        include::exec::primitive::thread::Thread writerWorker;
                        include::exec::primitive::thread::Thread readerWorker;
                        writerWorker.start(&passThread, &writerContext);
                        readerWorker.start(&passThread, &readerContext);

                        writerWorker.join();
                        readerWorker.join();

                        LOGGER_LOG("读者读到旧值的轮次 = %u", readerContext.failures);

                        if (readerContext.failures > 0) {
                            LOGGER_LOG("❌ flag 置起后读者仍读到旧 data");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
        }
    }

    auto MemoryFence_test() -> void {
        LOGGER_INDENT_BLOCK("MemoryFence 测试") {
            Internal::testLifetime();
            Internal::testSeqcst();
            Internal::testPairing();
        }
    }
}