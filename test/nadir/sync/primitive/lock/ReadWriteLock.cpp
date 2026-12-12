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
                    include::sync::primitive::lock::ReadWriteLock* lock;
                    bool entered;
                    bool acquired;
                };

                auto writeBlockThread(void* inExternal) -> void {
                    auto* const context = (WriteBlockContext*) inExternal;

                    include::sync::primitive::AtomicBool::set(&context->entered, true, src::sync::primitive::Atomic_MemoryOrder::RELEASE);
                    context->lock->writelock();
                    include::sync::primitive::AtomicBool::set(&context->acquired, true, src::sync::primitive::Atomic_MemoryOrder::RELEASE);
                    context->lock->writeunlock();
                }
            }

            namespace {
                struct ReadBlockContext {
                    include::sync::primitive::lock::ReadWriteLock* lock;
                    bool entered;
                    bool acquired;
                };

                auto readBlockThread(void* inExternal) -> void {
                    auto* const context = (ReadBlockContext*) inExternal;

                    include::sync::primitive::AtomicBool::set(&context->entered, true, src::sync::primitive::Atomic_MemoryOrder::RELEASE);
                    context->lock->readlock();
                    include::sync::primitive::AtomicBool::set(&context->acquired, true, src::sync::primitive::Atomic_MemoryOrder::RELEASE);
                    context->lock->readunlock();
                }
            }

            namespace {
                struct TryContext {
                    include::sync::primitive::lock::ReadWriteLock* lock;
                    bool writer;
                    bool result;
                };

                auto tryThread(void* inExternal) -> void {
                    auto* const context = (TryContext*) inExternal;

                    if (context->writer) {
                        context->result = context->lock->trywritelock();
                        if (context->result) {
                            context->lock->writeunlock();
                        }
                    } else {
                        context->result = context->lock->tryreadlock();
                        if (context->result) {
                            context->lock->readunlock();
                        }
                    }
                }
            }

            namespace {
                struct IncrementContext {
                    include::sync::primitive::lock::ReadWriteLock* lock;
                    u32* counter;
                    u32 iterations;
                };

                auto incrementThread(void* inExternal) -> void {
                    auto* const context = (IncrementContext*) inExternal;

                    for (u32 index = 0; index < context->iterations; index++) {
                        context->lock->writelock();
                        *context->counter = *context->counter + 1;
                        context->lock->writeunlock();
                    }
                }
            }

            auto testLifetime() -> void {
                LOGGER_INDENT_BLOCK("生命周期") {
                    LOGGER_INDENT_BLOCK("构造与析构") {
                        include::sync::primitive::lock::ReadWriteLock lock;

                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testReadLock() -> void {
                LOGGER_INDENT_BLOCK("readlock") {
                    LOGGER_INDENT_BLOCK("获取成功后处于持有态") {
                        include::sync::primitive::lock::ReadWriteLock lock;

                        lock.readlock();

                        if (lock.trywritelock()) {
                            LOGGER_LOG("❌ 持有读锁时 trywritelock 成功");
                            abort();
                        }
                        lock.readunlock();
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("读者之间可共存") {
                        include::sync::primitive::lock::ReadWriteLock lock;
                        lock.readlock();
                        LOGGER_LOG("主线程已持有读锁");

                        TryContext context = { &lock, false, false };
                        include::exec::primitive::thread::Thread worker;
                        worker.start(&tryThread, &context);
                        worker.join();

                        if (!context.result) {
                            LOGGER_LOG("❌ 已有读者时另一读者 tryreadlock 仍失败");
                            abort();
                        }

                        lock.readunlock();
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("写者持有时读者阻塞") {
                        include::sync::primitive::lock::ReadWriteLock lock;
                        ReadBlockContext context = { &lock, false, false };

                        lock.writelock();
                        LOGGER_LOG("主线程已持有写锁");

                        include::exec::primitive::thread::Thread worker;
                        worker.start(&readBlockThread, &context);

                        while (!include::sync::primitive::AtomicBool::get(&context.entered, src::sync::primitive::Atomic_MemoryOrder::ACQUIRE)) {
                            include::exec::primitive::thread::CurrentThread::yield();
                        }
                        LOGGER_LOG("worker 已调用 readlock");

                        include::exec::primitive::thread::CurrentThread::sleep(include::chrono::primitive::Duration::fromms(10));

                        if (include::sync::primitive::AtomicBool::get(&context.acquired, src::sync::primitive::Atomic_MemoryOrder::ACQUIRE)) {
                            LOGGER_LOG("❌ 主线程仍持有写锁时 worker 却已获得读锁");
                            abort();
                        }
                        LOGGER_LOG("worker 仍在阻塞");

                        lock.writeunlock();
                        LOGGER_LOG("主线程已释放写锁");

                        worker.join();

                        if (!include::sync::primitive::AtomicBool::get(&context.acquired, src::sync::primitive::Atomic_MemoryOrder::ACQUIRE)) {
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
                        include::sync::primitive::lock::ReadWriteLock lock;

                        lock.readlock();
                        lock.readunlock();

                        if (!lock.trywritelock()) {
                            LOGGER_LOG("❌ 读者全部释放后 trywritelock 仍失败");
                            abort();
                        }
                        lock.writeunlock();
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testTryReadLock() -> void {
                LOGGER_INDENT_BLOCK("tryreadlock") {
                    LOGGER_INDENT_BLOCK("写者持有时返回 false") {
                        include::sync::primitive::lock::ReadWriteLock lock;
                        lock.writelock();
                        LOGGER_LOG("主线程已持有写锁");

                        TryContext context = { &lock, false, false };
                        include::exec::primitive::thread::Thread worker;
                        worker.start(&tryThread, &context);
                        worker.join();

                        if (context.result) {
                            LOGGER_LOG("❌ 写者持有时 tryreadlock 返回 true");
                            abort();
                        }

                        lock.writeunlock();
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testWriteLock() -> void {
                LOGGER_INDENT_BLOCK("writelock") {
                    LOGGER_INDENT_BLOCK("获取成功后处于持有态") {
                        include::sync::primitive::lock::ReadWriteLock lock;

                        lock.writelock();

                        if (lock.trywritelock()) {
                            LOGGER_LOG("❌ 持有写锁时 trywritelock 成功");
                            abort();
                        }
                        lock.writeunlock();
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("读者持有时写者阻塞") {
                        include::sync::primitive::lock::ReadWriteLock lock;
                        WriteBlockContext context = { &lock, false, false };

                        lock.readlock();
                        LOGGER_LOG("主线程已持有读锁");

                        include::exec::primitive::thread::Thread worker;
                        worker.start(&writeBlockThread, &context);

                        while (!include::sync::primitive::AtomicBool::get(&context.entered, src::sync::primitive::Atomic_MemoryOrder::ACQUIRE)) {
                            include::exec::primitive::thread::CurrentThread::yield();
                        }
                        LOGGER_LOG("worker 已调用 writelock");

                        include::exec::primitive::thread::CurrentThread::sleep(include::chrono::primitive::Duration::fromms(10));

                        if (include::sync::primitive::AtomicBool::get(&context.acquired, src::sync::primitive::Atomic_MemoryOrder::ACQUIRE)) {
                            LOGGER_LOG("❌ 主线程仍持有读锁时 worker 却已获得写锁");
                            abort();
                        }
                        LOGGER_LOG("worker 仍在阻塞");

                        lock.readunlock();
                        LOGGER_LOG("主线程已释放读锁");

                        worker.join();

                        if (!include::sync::primitive::AtomicBool::get(&context.acquired, src::sync::primitive::Atomic_MemoryOrder::ACQUIRE)) {
                            LOGGER_LOG("❌ 释放后 worker 仍未获得写锁");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("写者持有时他人阻塞") {
                        include::sync::primitive::lock::ReadWriteLock lock;
                        WriteBlockContext context = { &lock, false, false };

                        lock.writelock();
                        LOGGER_LOG("主线程已持有写锁");

                        include::exec::primitive::thread::Thread worker;
                        worker.start(&writeBlockThread, &context);

                        while (!include::sync::primitive::AtomicBool::get(&context.entered, src::sync::primitive::Atomic_MemoryOrder::ACQUIRE)) {
                            include::exec::primitive::thread::CurrentThread::yield();
                        }
                        LOGGER_LOG("worker 已调用 writelock");

                        include::exec::primitive::thread::CurrentThread::sleep(include::chrono::primitive::Duration::fromms(10));

                        if (include::sync::primitive::AtomicBool::get(&context.acquired, src::sync::primitive::Atomic_MemoryOrder::ACQUIRE)) {
                            LOGGER_LOG("❌ 主线程仍持有时 worker 却已获得写锁");
                            abort();
                        }
                        LOGGER_LOG("worker 仍在阻塞");

                        lock.writeunlock();
                        LOGGER_LOG("主线程已释放写锁");

                        worker.join();

                        if (!include::sync::primitive::AtomicBool::get(&context.acquired, src::sync::primitive::Atomic_MemoryOrder::ACQUIRE)) {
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
                        include::sync::primitive::lock::ReadWriteLock lock;

                        lock.writelock();
                        lock.writeunlock();

                        if (!lock.tryreadlock()) {
                            LOGGER_LOG("❌ 写者释放后 tryreadlock 仍失败");
                            abort();
                        }
                        lock.readunlock();
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testTryWriteLock() -> void {
                LOGGER_INDENT_BLOCK("trywritelock") {
                    LOGGER_INDENT_BLOCK("无人持有时返回 true") {
                        include::sync::primitive::lock::ReadWriteLock lock;

                        if (!lock.trywritelock()) {
                            LOGGER_LOG("❌ 无人持有时 trywritelock 返回 false");
                            abort();
                        }
                        lock.writeunlock();
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("读者持有时返回 false") {
                        include::sync::primitive::lock::ReadWriteLock lock;
                        lock.readlock();
                        LOGGER_LOG("主线程已持有读锁");

                        TryContext context = { &lock, true, false };
                        include::exec::primitive::thread::Thread worker;
                        worker.start(&tryThread, &context);
                        worker.join();

                        if (context.result) {
                            LOGGER_LOG("❌ 读者持有时 trywritelock 返回 true");
                            abort();
                        }

                        lock.readunlock();
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("写者持有时返回 false") {
                        include::sync::primitive::lock::ReadWriteLock lock;
                        lock.writelock();
                        LOGGER_LOG("主线程已持有写锁");

                        TryContext context = { &lock, true, false };
                        include::exec::primitive::thread::Thread worker;
                        worker.start(&tryThread, &context);
                        worker.join();

                        if (context.result) {
                            LOGGER_LOG("❌ 写者持有时 trywritelock 返回 true");
                            abort();
                        }

                        lock.writeunlock();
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
                        include::sync::primitive::lock::ReadWriteLock lock;

                        IncrementContext contexts[threadCount];
                        include::exec::primitive::thread::Thread workers[threadCount];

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

    auto ReadWriteLock_test() -> void {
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