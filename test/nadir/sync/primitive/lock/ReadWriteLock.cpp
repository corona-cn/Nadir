#include "../../../../../include/nadir/sync/primitive/lock/ReadWriteLock.hpp"
#include "../../../../../include/nadir/sync/primitive/Atomic.hpp"
#include "../../../../../include/nadir/chrono/primitive/Duration.hpp"
#include "../../../../../include/nadir/exec/primitive/thread/Thread.hpp"
#include "../../../../../include/nadir/exec/primitive/thread/CurrentThread.hpp"
#include "../../../../../common/CommonLogger.hpp"

#include <stdlib.h>

namespace Nadir::test::sync::primitive::lock {
    namespace {
        namespace Internal {
            namespace {
                struct WriteBlockContext {
                    ReadWriteLock* lock;
                    bool entered;
                    bool acquired;
                };

                auto writeBlockThread(void* inExternal) -> void {
                    auto* const context = (WriteBlockContext*) inExternal;

                    AtomicBool::set(&context->entered, true, src::sync::primitive::Atomic::MemoryOrder::RELEASE);
                    context->lock->writeLock();
                    AtomicBool::set(&context->acquired, true, src::sync::primitive::Atomic::MemoryOrder::RELEASE);
                    context->lock->writeUnlock();
                }
            }

            namespace {
                struct ReadBlockContext {
                    ReadWriteLock* lock;
                    bool entered;
                    bool acquired;
                };

                auto readBlockThread(void* inExternal) -> void {
                    auto* const context = (ReadBlockContext*) inExternal;

                    AtomicBool::set(&context->entered, true, src::sync::primitive::Atomic::MemoryOrder::RELEASE);
                    context->lock->readLock();
                    AtomicBool::set(&context->acquired, true, src::sync::primitive::Atomic::MemoryOrder::RELEASE);
                    context->lock->readUnlock();
                }
            }

            namespace {
                struct TryContext {
                    ReadWriteLock* lock;
                    bool writer;
                    bool result;
                };

                auto tryThread(void* inExternal) -> void {
                    auto* const context = (TryContext*) inExternal;

                    if (context->writer) {
                        context->result = context->lock->tryWriteLock();
                        if (context->result) {
                            context->lock->writeUnlock();
                        }
                    } else {
                        context->result = context->lock->tryReadLock();
                        if (context->result) {
                            context->lock->readUnlock();
                        }
                    }
                }
            }

            namespace {
                struct IncrementContext {
                    ReadWriteLock* lock;
                    u32* counter;
                    u32 iterations;
                };

                auto incrementThread(void* inExternal) -> void {
                    auto* const context = (IncrementContext*) inExternal;

                    for (u32 index = 0; index < context->iterations; index++) {
                        context->lock->writeLock();
                        *context->counter = *context->counter + 1;
                        context->lock->writeUnlock();
                    }
                }
            }

            auto testLifetime() -> void {
                LOGGER_INDENT_BLOCK("生命周期") {
                    LOGGER_INDENT_BLOCK("构造与析构") {
                        ReadWriteLock lock;

                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testReadLock() -> void {
                LOGGER_INDENT_BLOCK("readlock") {
                    LOGGER_INDENT_BLOCK("获取成功后处于持有态") {
                        ReadWriteLock lock;

                        lock.readLock();

                        if (lock.tryWriteLock()) {
                            LOGGER_LOG("❌ 持有读锁时 trywritelock 成功");
                            abort();
                        }
                        lock.readUnlock();
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("读者之间可共存") {
                        ReadWriteLock lock;
                        lock.readLock();
                        LOGGER_LOG("主线程已持有读锁");

                        TryContext context = { &lock, false, false };
                        Thread worker;
                        worker.start(&tryThread, &context);
                        worker.join();

                        if (!context.result) {
                            LOGGER_LOG("❌ 已有读者时另一读者 tryreadlock 仍失败");
                            abort();
                        }

                        lock.readUnlock();
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("写者持有时读者阻塞") {
                        ReadWriteLock lock;
                        ReadBlockContext context = { &lock, false, false };

                        lock.writeLock();
                        LOGGER_LOG("主线程已持有写锁");

                        Thread worker;
                        worker.start(&readBlockThread, &context);

                        while (!AtomicBool::get(&context.entered, src::sync::primitive::Atomic::MemoryOrder::ACQUIRE)) {
                            include::exec::primitive::thread::CurrentThread::yield();
                        }
                        LOGGER_LOG("worker 已调用 readlock");

                        include::exec::primitive::thread::CurrentThread::sleepFor(Duration::fromms(10));

                        if (AtomicBool::get(&context.acquired, src::sync::primitive::Atomic::MemoryOrder::ACQUIRE)) {
                            LOGGER_LOG("❌ 主线程仍持有写锁时 worker 却已获得读锁");
                            abort();
                        }
                        LOGGER_LOG("worker 仍在阻塞");

                        lock.writeUnlock();
                        LOGGER_LOG("主线程已释放写锁");

                        worker.join();

                        if (!AtomicBool::get(&context.acquired, src::sync::primitive::Atomic::MemoryOrder::ACQUIRE)) {
                            LOGGER_LOG("❌ 释放后 worker 仍未获得读锁");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testReadUnlock() -> void {
                LOGGER_INDENT_BLOCK("readunlock") {
                    LOGGER_INDENT_BLOCK("释放后写者可获得") {
                        ReadWriteLock lock;

                        lock.readLock();
                        lock.readUnlock();

                        if (!lock.tryWriteLock()) {
                            LOGGER_LOG("❌ 读者全部释放后 trywritelock 仍失败");
                            abort();
                        }
                        lock.writeUnlock();
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testTryReadLock() -> void {
                LOGGER_INDENT_BLOCK("tryreadlock") {
                    LOGGER_INDENT_BLOCK("写者持有时返回 false") {
                        ReadWriteLock lock;
                        lock.writeLock();
                        LOGGER_LOG("主线程已持有写锁");

                        TryContext context = { &lock, false, false };
                        Thread worker;
                        worker.start(&tryThread, &context);
                        worker.join();

                        if (context.result) {
                            LOGGER_LOG("❌ 写者持有时 tryreadlock 返回 true");
                            abort();
                        }

                        lock.writeUnlock();
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testWriteLock() -> void {
                LOGGER_INDENT_BLOCK("writelock") {
                    LOGGER_INDENT_BLOCK("获取成功后处于持有态") {
                        ReadWriteLock lock;

                        lock.writeLock();

                        if (lock.tryWriteLock()) {
                            LOGGER_LOG("❌ 持有写锁时 trywritelock 成功");
                            abort();
                        }
                        lock.writeUnlock();
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("读者持有时写者阻塞") {
                        ReadWriteLock lock;
                        WriteBlockContext context = { &lock, false, false };

                        lock.readLock();
                        LOGGER_LOG("主线程已持有读锁");

                        Thread worker;
                        worker.start(&writeBlockThread, &context);

                        while (!AtomicBool::get(&context.entered, src::sync::primitive::Atomic::MemoryOrder::ACQUIRE)) {
                            include::exec::primitive::thread::CurrentThread::yield();
                        }
                        LOGGER_LOG("worker 已调用 writelock");

                        include::exec::primitive::thread::CurrentThread::sleepFor(Duration::fromms(10));

                        if (AtomicBool::get(&context.acquired, src::sync::primitive::Atomic::MemoryOrder::ACQUIRE)) {
                            LOGGER_LOG("❌ 主线程仍持有读锁时 worker 却已获得写锁");
                            abort();
                        }
                        LOGGER_LOG("worker 仍在阻塞");

                        lock.readUnlock();
                        LOGGER_LOG("主线程已释放读锁");

                        worker.join();

                        if (!AtomicBool::get(&context.acquired, src::sync::primitive::Atomic::MemoryOrder::ACQUIRE)) {
                            LOGGER_LOG("❌ 释放后 worker 仍未获得写锁");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("写者持有时他人阻塞") {
                        ReadWriteLock lock;
                        WriteBlockContext context = { &lock, false, false };

                        lock.writeLock();
                        LOGGER_LOG("主线程已持有写锁");

                        Thread worker;
                        worker.start(&writeBlockThread, &context);

                        while (!AtomicBool::get(&context.entered, src::sync::primitive::Atomic::MemoryOrder::ACQUIRE)) {
                            include::exec::primitive::thread::CurrentThread::yield();
                        }
                        LOGGER_LOG("worker 已调用 writelock");

                        include::exec::primitive::thread::CurrentThread::sleepFor(Duration::fromms(10));

                        if (AtomicBool::get(&context.acquired, src::sync::primitive::Atomic::MemoryOrder::ACQUIRE)) {
                            LOGGER_LOG("❌ 主线程仍持有时 worker 却已获得写锁");
                            abort();
                        }
                        LOGGER_LOG("worker 仍在阻塞");

                        lock.writeUnlock();
                        LOGGER_LOG("主线程已释放写锁");

                        worker.join();

                        if (!AtomicBool::get(&context.acquired, src::sync::primitive::Atomic::MemoryOrder::ACQUIRE)) {
                            LOGGER_LOG("❌ 释放后 worker 仍未获得写锁");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testWriteUnlock() -> void {
                LOGGER_INDENT_BLOCK("writeunlock") {
                    LOGGER_INDENT_BLOCK("释放后读者可获得") {
                        ReadWriteLock lock;

                        lock.writeLock();
                        lock.writeUnlock();

                        if (!lock.tryReadLock()) {
                            LOGGER_LOG("❌ 写者释放后 tryreadlock 仍失败");
                            abort();
                        }
                        lock.readUnlock();
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testTryWriteLock() -> void {
                LOGGER_INDENT_BLOCK("trywritelock") {
                    LOGGER_INDENT_BLOCK("无人持有时返回 true") {
                        ReadWriteLock lock;

                        if (!lock.tryWriteLock()) {
                            LOGGER_LOG("❌ 无人持有时 trywritelock 返回 false");
                            abort();
                        }
                        lock.writeUnlock();
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("读者持有时返回 false") {
                        ReadWriteLock lock;
                        lock.readLock();
                        LOGGER_LOG("主线程已持有读锁");

                        TryContext context = { &lock, true, false };
                        Thread worker;
                        worker.start(&tryThread, &context);
                        worker.join();

                        if (context.result) {
                            LOGGER_LOG("❌ 读者持有时 trywritelock 返回 true");
                            abort();
                        }

                        lock.readUnlock();
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("写者持有时返回 false") {
                        ReadWriteLock lock;
                        lock.writeLock();
                        LOGGER_LOG("主线程已持有写锁");

                        TryContext context = { &lock, true, false };
                        Thread worker;
                        worker.start(&tryThread, &context);
                        worker.join();

                        if (context.result) {
                            LOGGER_LOG("❌ 写者持有时 trywritelock 返回 true");
                            abort();
                        }

                        lock.writeUnlock();
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testMutualExclusion() -> void {
                LOGGER_INDENT_BLOCK("互斥性") {
                    LOGGER_INDENT_BLOCK("多写者自增不丢更新") {
                        constexpr u32 threadCount = 4;
                        constexpr u32 iterations = 500;
                        u32 counter = 0;
                        ReadWriteLock lock;

                        IncrementContext contexts[threadCount];
                        Thread workers[threadCount];

                        LOGGER_LOG("%u 个写者各自增 %u 次", threadCount, iterations);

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
                            LOGGER_LOG("❌ 计数不等于 %u，写锁未提供互斥", threadCount * iterations);
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
        }
    }


    namespace ReadWriteLock {
        auto test() -> void {
            LOGGER_INDENT_BLOCK("ReadWriteLock 测试") {
                Internal::testLifetime();
                Internal::testReadLock();
                Internal::testReadUnlock();
                Internal::testTryReadLock();
                Internal::testWriteLock();
                Internal::testWriteUnlock();
                Internal::testTryWriteLock();
                Internal::testMutualExclusion();
            }
        }
    }
}