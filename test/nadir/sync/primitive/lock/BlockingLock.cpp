#include "../include/nadir/sync/primitive/lock/BlockingLock.hpp"
#include "../include/nadir/sync/primitive/Atomic.hpp"
#include "../include/nadir/chrono/primitive/Duration.hpp"
#include "../include/nadir/exec/primitive/thread/Thread.hpp"
#include "../include/nadir/exec/primitive/thread/CurrentThread.hpp"
#include "../common/CommonLogger.hpp"

#include <stdlib.h>

namespace Nadir::test::sync::primitive::lock {
    namespace {
        namespace Internal {
            namespace {
                struct BlockContext {
                    include::sync::primitive::lock::BlockingLock* lock;
                    bool entered;
                    bool returned;
                };

                auto blockThread(void* inExternal) -> void {
                    auto* const context = (BlockContext*) inExternal;

                    include::sync::primitive::AtomicBool::set(&context->entered, true, src::sync::primitive::Atomic_MemoryOrder::RELEASE);
                    context->lock->lock();
                    include::sync::primitive::AtomicBool::set(&context->returned, true, src::sync::primitive::Atomic_MemoryOrder::RELEASE);
                    context->lock->unlock();
                }
            }

            namespace {
                struct IncrementContext {
                    include::sync::primitive::lock::BlockingLock* lock;
                    u32* counter;
                    u32 iterations;
                };

                auto incrementThread(void* inExternal) -> void {
                    auto* const context = (IncrementContext*) inExternal;

                    for (u32 index = 0; index < context->iterations; index++) {
                        context->lock->lock();
                        *context->counter = *context->counter + 1;
                        context->lock->unlock();
                    }
                }
            }

            auto testLifetime() -> void {
                LOGGER_INDENT_BLOCK("生命周期") {
                    LOGGER_INDENT_BLOCK("构造与析构") {
                        include::sync::primitive::lock::BlockingLock lock;

                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testLock() -> void {
                LOGGER_INDENT_BLOCK("lock") {
                    LOGGER_INDENT_BLOCK("未持有时立即返回") {
                        include::sync::primitive::lock::BlockingLock lock;

                        if (!lock.lock()) {
                            LOGGER_LOG("❌ 未持有时 lock 返回 false");
                            abort();
                        }
                        lock.unlock();
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("已持有时他人阻塞") {
                        include::sync::primitive::lock::BlockingLock lock;
                        BlockContext context = { &lock, false, false };

                        lock.lock();
                        LOGGER_LOG("主线程已持有");

                        include::exec::primitive::thread::Thread worker;
                        worker.start(&blockThread, &context);

                        while (!include::sync::primitive::AtomicBool::get(&context.entered, src::sync::primitive::Atomic_MemoryOrder::ACQUIRE)) {
                            include::exec::primitive::thread::CurrentThread::yield();
                        }
                        LOGGER_LOG("worker 已调用 lock");

                        include::exec::primitive::thread::CurrentThread::sleep(include::chrono::primitive::Duration::fromms(10));

                        if (include::sync::primitive::AtomicBool::get(&context.returned, src::sync::primitive::Atomic_MemoryOrder::ACQUIRE)) {
                            LOGGER_LOG("❌ 主线程仍持有时 worker 却已获得");
                            abort();
                        }
                        LOGGER_LOG("worker 仍在阻塞");

                        lock.unlock();
                        LOGGER_LOG("主线程已释放");

                        worker.join();

                        if (!include::sync::primitive::AtomicBool::get(&context.returned, src::sync::primitive::Atomic_MemoryOrder::ACQUIRE)) {
                            LOGGER_LOG("❌ 释放后 worker 仍未获得");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testUnlock() -> void {
                LOGGER_INDENT_BLOCK("unlock") {
                    LOGGER_INDENT_BLOCK("释放后可再次获取") {
                        include::sync::primitive::lock::BlockingLock lock;

                        lock.lock();
                        if (!lock.unlock()) {
                            LOGGER_LOG("❌ unlock 返回 false");
                            abort();
                        }
                        if (!lock.lock()) {
                            LOGGER_LOG("❌ 释放后再次 lock 返回 false");
                            abort();
                        }
                        lock.unlock();
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testTryLock() -> void {
                LOGGER_INDENT_BLOCK("trylock") {
                    LOGGER_INDENT_BLOCK("未持有时返回 true") {
                        include::sync::primitive::lock::BlockingLock lock;

                        if (!lock.trylock()) {
                            LOGGER_LOG("❌ 未持有时 trylock 返回 false");
                            abort();
                        }
                        lock.unlock();
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("已持有时返回 false") {
                        include::sync::primitive::lock::BlockingLock lock;

                        lock.lock();
                        if (lock.trylock()) {
                            LOGGER_LOG("❌ 已持有时 trylock 返回 true");
                            abort();
                        }
                        lock.unlock();
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testMutualExclusion() -> void {
                LOGGER_INDENT_BLOCK("互斥性") {
                    LOGGER_INDENT_BLOCK("多线程自增不丢更新") {
                        constexpr u32 threadCount = 4;
                        constexpr u32 iterations = 1000;
                        u32 counter = 0;
                        include::sync::primitive::lock::BlockingLock lock;

                        IncrementContext contexts[threadCount];
                        include::exec::primitive::thread::Thread workers[threadCount];

                        LOGGER_LOG("%u 个线程各自增 %u 次", threadCount, iterations);

                        for (u32 index = 0; index < threadCount; index++) {
                            contexts[index].lock = &lock;
                            contexts[index].counter = &counter;
                            contexts[index].iterations = iterations;
                            workers[index].start(&incrementThread, &contexts[index]);
                        }

                        for (u32 index = 0; index < threadCount; index++) {
                            workers[index].join();
                        }

                        LOGGER_LOG("最终计数 = %u，期望 %u", counter, threadCount * iterations);

                        if (counter != threadCount * iterations) {
                            LOGGER_LOG("❌ 计数不等于 %u，锁未提供互斥", threadCount * iterations);
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
        }
    }

    auto BlockingLock_test() -> void {
        LOGGER_INDENT_BLOCK("BlockingLock 测试") {
            Internal::testLifetime();
            Internal::testLock();
            Internal::testUnlock();
            Internal::testTryLock();
            Internal::testMutualExclusion();
        }
    }
}