#include "../../../../../include/nadir/exec/primitive/fiber/Fiber.hpp"
#include "../../../../../include/nadir/exec/primitive/thread/Thread.hpp"
#include "../../../../../include/nadir/exec/primitive/thread/CurrentThread.hpp"
#include "../../../../../common/CommonLogger.hpp"

#include <stdlib.h>

namespace Nadir::test::exec::primitive::fiber {
    namespace {
        namespace Internal {
            namespace {
                constexpr usize STACK_SIZE = 64 * 1024;
            }

            namespace {
                struct EnteredContext {
                    bool entered;
                };

                auto enteredCallback(void* inExternal) -> void {
                    auto* const context = (EnteredContext*) inExternal;

                    context->entered = true;
                }
            }

            namespace {
                struct StageContext {
                    int stage;
                };

                auto stageCallback(void* inExternal) -> void {
                    auto* const context = (StageContext*) inExternal;

                    context->stage = 1;
                    Fiber::suspend();

                    context->stage = 2;
                    Fiber::suspend();

                    context->stage = 3;
                }
            }

            namespace {
                struct CurrentContext {
                    Fiber* expected;
                    Fiber* beforeSuspend;
                    Fiber* afterResume;
                };

                auto currentCallback(void* inExternal) -> void {
                    auto* const context = (CurrentContext*) inExternal;

                    context->beforeSuspend = Fiber::current();
                    Fiber::suspend();
                    context->afterResume = Fiber::current();
                }
            }

            namespace {
                struct StackContext {
                    addr stackBegin;
                    addr stackEnd;
                    bool localInsideStack;
                    bool localPreserved;
                };

                auto stackCallback(void* inExternal) -> void {
                    auto* const context = (StackContext*) inExternal;

                    int local = 0x1357;
                    const addr localAddress = (addr) &local;
                    context->localInsideStack = localAddress >= context->stackBegin && localAddress < context->stackEnd;

                    Fiber::suspend();

                    context->localPreserved = local == 0x1357;
                }
            }

            namespace {
                struct ReuseContext {
                    int count;
                };

                auto reuseCallback(void* inExternal) -> void {
                    auto* const context = (ReuseContext*) inExternal;

                    context->count += 1;
                }
            }

            namespace {
                struct NestedContext {
                    Fiber* parentFiber;
                    Fiber* childFiber;
                    void* childStack;
                    usize childStackSize;
                    bool parentCurrentMatched;
                    bool childCurrentMatched;
                    int parentStage;
                    int childStage;
                };

                auto nestedChildCallback(void* inExternal) -> void {
                    auto* const context = (NestedContext*) inExternal;

                    context->childCurrentMatched = Fiber::current() == context->childFiber;
                    context->childStage = 1;
                    Fiber::suspend();
                    context->childStage = 2;
                }

                auto nestedParentCallback(void* inExternal) -> void {
                    auto* const context = (NestedContext*) inExternal;

                    context->parentCurrentMatched = Fiber::current() == context->parentFiber;
                    context->parentStage = 1;
                    Fiber::suspend();

                    context->parentStage = 2;
                    context->childFiber->start(context->childStack, context->childStackSize, &nestedChildCallback, context);
                    context->parentStage = 3;
                    Fiber::suspend();

                    context->parentStage = 4;
                    context->childFiber->resume();
                    context->parentStage = 5;
                }
            }

            namespace {
                struct InterleaveContext {
                    int id;
                    int* sequence;
                    int* count;
                };

                auto interleaveCallback(void* inExternal) -> void {
                    auto* const context = (InterleaveContext*) inExternal;

                    context->sequence[(*context->count)++] = context->id * 10 + 1;
                    Fiber::suspend();

                    context->sequence[(*context->count)++] = context->id * 10 + 2;
                    Fiber::suspend();

                    context->sequence[(*context->count)++] = context->id * 10 + 3;
                }
            }

            namespace {
                struct DirectResumeContext {
                    Fiber* parentFiber;
                    Fiber* childFiber;
                    void* childStack;
                    usize childStackSize;
                    int parentStage;
                    int childStage;
                };

                auto directChildCallback(void* inExternal) -> void {
                    auto* const context = (DirectResumeContext*) inExternal;

                    context->childStage = 1;
                    Fiber::suspend();
                    context->childStage = 2;
                }

                auto directParentCallback(void* inExternal) -> void {
                    auto* const context = (DirectResumeContext*) inExternal;

                    context->parentStage = 1;
                    context->childFiber->start(context->childStack, context->childStackSize, &directChildCallback, context);
                    context->parentStage = 2;
                    Fiber::suspend();
                    context->parentStage = 3;
                }
            }

            namespace {
                struct SuspendContext {
                    bool entered;
                    bool resumed;
                };

                auto suspendCallback(void* inExternal) -> void {
                    auto* const context = (SuspendContext*) inExternal;

                    context->entered = true;
                    Fiber::suspend();
                    context->resumed = true;
                }
            }

            namespace {
                struct WorkerContext {
                    Fiber* fiber;
                    void* stack;
                    usize stackSize;
                    u64 workerThreadId;
                    u64 callbackThreadId;
                    u64 callbackThreadIdAfterResume;
                    bool workerRootCurrentIsNull;
                    bool afterStartStarted;
                    bool afterStartFinished;
                    bool afterResumeFinished;
                };

                auto workerFiberCallback(void* inExternal) -> void {
                    auto* const context = (WorkerContext*) inExternal;

                    context->callbackThreadId = include::exec::primitive::thread::CurrentThread::id();
                    Fiber::suspend();
                    context->callbackThreadIdAfterResume = include::exec::primitive::thread::CurrentThread::id();
                }

                auto workerThreadCallback(void* inExternal) -> void {
                    auto* const context = (WorkerContext*) inExternal;

                    context->workerThreadId = include::exec::primitive::thread::CurrentThread::id();
                    context->workerRootCurrentIsNull = Fiber::current() == nullptr;

                    context->fiber->start(context->stack, context->stackSize, &workerFiberCallback, context);
                    context->afterStartStarted = context->fiber->started();
                    context->afterStartFinished = context->fiber->finished();

                    context->fiber->resume();
                    context->afterResumeFinished = context->fiber->finished();
                }
            }

            namespace {
                struct DeepStageContext {
                    int stage;
                    int suspendCount;
                    int resumeCount;
                };

                auto deepStageCallback(void* inExternal) -> void {
                    auto* const context = (DeepStageContext*) inExternal;

                    for (context->stage = 1; context->stage <= 5; context->stage += 1) {
                        context->suspendCount += 1;
                        Fiber::suspend();
                    }

                    context->resumeCount += 1;
                }
            }

            namespace {
                struct DeepCurrentContext {
                    Fiber* firstFiber;
                    Fiber* secondFiber;
                    Fiber* parentFiber;
                    Fiber* firstSeen;
                    Fiber* secondSeen;
                    Fiber* parentSeenAfter;
                };

                auto deepFirstCallback(void* inExternal) -> void {
                    auto* const context = (DeepCurrentContext*) inExternal;

                    context->firstSeen = Fiber::current();
                    Fiber::suspend();
                }

                auto deepSecondCallback(void* inExternal) -> void {
                    auto* const context = (DeepCurrentContext*) inExternal;

                    context->secondSeen = Fiber::current();
                }

                auto deepParentCallback(void* inExternal) -> void {
                    auto* const context = (DeepCurrentContext*) inExternal;

                    context->firstFiber->start((void*) nullptr, 0, nullptr, nullptr);
                    context->parentSeenAfter = Fiber::current();
                }
            }

            namespace {
                struct DeepStackContext {
                    addr stackBegin;
                    addr stackEnd;
                    bool localInsideStack;
                    int localBefore;
                    int localAfter;
                    bool recursiveInsideStack;
                };

                auto deepStackCallback(void* inExternal) -> void {
                    auto* const context = (DeepStackContext*) inExternal;

                    int local = 0x2468;
                    context->localInsideStack = ((addr) &local) >= context->stackBegin && ((addr) &local) < context->stackEnd;
                    context->localBefore = local;

                    Fiber::suspend();

                    context->localAfter = local;
                }

                auto deepRecursiveCallback(void* inExternal) -> void {
                    auto* const context = (DeepStackContext*) inExternal;

                    int local = 0x1357;
                    context->recursiveInsideStack = ((addr) &local) >= context->stackBegin && ((addr) &local) < context->stackEnd;
                }
            }

            namespace {
                struct DeepResumerContext {
                    Fiber* parentFiber;
                    Fiber* childFiber;
                    void* childStack;
                    usize childStackSize;
                    Fiber* parentSeenInChild;
                    Fiber* parentSeenAfterChild;
                    int parentStage;
                    int childStage;
                };

                auto deepResumerChildCallback(void* inExternal) -> void {
                    auto* const context = (DeepResumerContext*) inExternal;

                    context->parentSeenInChild = Fiber::current();
                    context->childStage = 1;
                    Fiber::suspend();
                    context->parentSeenAfterChild = Fiber::current();
                    context->childStage = 2;
                }

                auto deepResumerParentCallback(void* inExternal) -> void {
                    auto* const context = (DeepResumerContext*) inExternal;

                    context->parentStage = 1;
                    context->childFiber->start(context->childStack, context->childStackSize, &deepResumerChildCallback, context);
                    context->parentStage = 2;
                    Fiber::suspend();
                    context->parentStage = 3;
                }
            }

            namespace {
                struct DeepDestroyContext {
                    bool entered;
                    bool resumed;
                };

                auto deepDestroyCallback(void* inExternal) -> void {
                    auto* const context = (DeepDestroyContext*) inExternal;

                    context->entered = true;
                    Fiber::suspend();
                    context->resumed = true;
                }
            }

            namespace {
                struct EntryReuseContext {
                    Fiber* fiber;
                    u32 stage;
                    u32 startCount;
                    u32 resumeCount;
                    bool currentMatchedBeforeSuspend;
                    bool currentMatchedAfterResume;
                };

                auto entryReuseCallback(void* inExternal) -> void {
                    auto* const context = (EntryReuseContext*) inExternal;

                    context->startCount += 1;
                    context->stage = 1;
                    context->currentMatchedBeforeSuspend = Fiber::current() == context->fiber;
                    Fiber::suspend();
                    context->stage = 2;
                    context->currentMatchedAfterResume = Fiber::current() == context->fiber;
                    context->resumeCount += 1;
                }
            }

            namespace {
                constexpr u32 CONCURRENT_THREAD_COUNT = 4;
                constexpr u32 CONCURRENT_ITERATION_COUNT = 8;

                struct ConcurrentContext {
                    alignas(16) u8 stack[STACK_SIZE];
                    u32 iterations;
                    bool rootCurrentIsNull;
                    bool insideCurrentMatched;
                    bool afterResumeCurrentMatched;
                    bool afterStartCurrentIsNull;
                    bool afterResumeCurrentIsNull;
                    bool afterStartStarted;
                    bool afterStartFinished;
                    bool afterResumeFinished;
                    u32 enteredCount;
                    u32 resumedCount;
                    Fiber* observedCurrent;
                    Fiber* observedCurrentAfterResume;
                };

                auto concurrentFiberCallback(void* inExternal) -> void {
                    auto* const context = (ConcurrentContext*) inExternal;

                    context->enteredCount += 1;
                    context->observedCurrent = Fiber::current();

                    Fiber::suspend();

                    context->resumedCount += 1;
                    context->observedCurrentAfterResume = Fiber::current();
                }

                auto concurrentThreadCallback(void* inExternal) -> void {
                    auto* const context = (ConcurrentContext*) inExternal;

                    context->rootCurrentIsNull = (Fiber::current() == nullptr);

                    for (u32 iteration = 0; iteration < context->iterations; iteration++) {
                        Fiber fiber;

                        fiber.start(context->stack, sizeof(context->stack), &concurrentFiberCallback, context);
                        if (Fiber::current() != nullptr) {
                            context->afterStartCurrentIsNull = false;
                        }
                        if (!fiber.started()) {
                            context->afterStartStarted = false;
                        }
                        if (context->observedCurrent != &fiber) {
                            context->insideCurrentMatched = false;
                        }
                        if (fiber.finished()) {
                            context->afterStartFinished = true;
                        }

                        fiber.resume();
                        if (Fiber::current() != nullptr) {
                            context->afterResumeCurrentIsNull = false;
                        }
                        if (context->observedCurrentAfterResume != &fiber) {
                            context->afterResumeCurrentMatched = false;
                        }
                        if (!fiber.finished()) {
                            context->afterResumeFinished = false;
                        }
                    }
                }
            }

            auto testLifetime() -> void {
                LOGGER_INDENT_BLOCK("生命周期") {
                    LOGGER_INDENT_BLOCK("构造后有效且未启动，根执行流 current 为空") {
                        Fiber fiber;

                        if (!fiber.valid()) {
                            LOGGER_LOG("❌ 构造后 valid 返回 false");
                            abort();
                        }
                        if (fiber.started()) {
                            LOGGER_LOG("❌ 构造后 started 返回 true");
                            abort();
                        }
                        if (fiber.finished()) {
                            LOGGER_LOG("❌ 构造后 finished 返回 true");
                            abort();
                        }
                        if (Fiber::current() != nullptr) {
                            LOGGER_LOG("❌ 根执行流上 current 返回非空");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("start 进入执行体并直接完成") {
                        alignas(16) u8 stack[STACK_SIZE];
                        Fiber fiber;
                        EnteredContext context = { false };

                        fiber.start(stack, sizeof(stack), &enteredCallback, &context);

                        if (!context.entered) {
                            LOGGER_LOG("❌ 入口回调未执行");
                            abort();
                        }
                        if (!fiber.started()) {
                            LOGGER_LOG("❌ 完成后 started 返回 false");
                            abort();
                        }
                        if (!fiber.finished()) {
                            LOGGER_LOG("❌ 回调返回后 finished 返回 false");
                            abort();
                        }
                        if (!fiber.valid()) {
                            LOGGER_LOG("❌ 完成后 valid 返回 false");
                            abort();
                        }
                        if (Fiber::current() != nullptr) {
                            LOGGER_LOG("❌ start 返回后 current 返回非空");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testStartSuspendResume() -> void {
                LOGGER_INDENT_BLOCK("start / suspend / resume") {
                    LOGGER_INDENT_BLOCK("start 在首次 suspend 处返回") {
                        alignas(16) u8 stack[STACK_SIZE];
                        Fiber fiber;
                        StageContext context = { 0 };

                        fiber.start(stack, sizeof(stack), &stageCallback, &context);

                        if (context.stage != 1) {
                            LOGGER_LOG("❌ start 后 stage 为 %d，期望 1", context.stage);
                            abort();
                        }
                        if (!fiber.started()) {
                            LOGGER_LOG("❌ suspend 后 started 返回 false");
                            abort();
                        }
                        if (fiber.finished()) {
                            LOGGER_LOG("❌ suspend 后 finished 返回 true");
                            abort();
                        }
                        if (Fiber::current() != nullptr) {
                            LOGGER_LOG("❌ start 返回后 current 返回非空");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("resume 从 suspend 处继续到下一次 suspend") {
                        alignas(16) u8 stack[STACK_SIZE];
                        Fiber fiber;
                        StageContext context = { 0 };

                        fiber.start(stack, sizeof(stack), &stageCallback, &context);
                        fiber.resume();

                        if (context.stage != 2) {
                            LOGGER_LOG("❌ resume 后 stage 为 %d，期望 2", context.stage);
                            abort();
                        }
                        if (!fiber.started()) {
                            LOGGER_LOG("❌ 再次 suspend 后 started 返回 false");
                            abort();
                        }
                        if (fiber.finished()) {
                            LOGGER_LOG("❌ 再次 suspend 后 finished 返回 true");
                            abort();
                        }
                        if (Fiber::current() != nullptr) {
                            LOGGER_LOG("❌ resume 返回后 current 返回非空");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("再次 resume 到入口返回并 finished") {
                        alignas(16) u8 stack[STACK_SIZE];
                        Fiber fiber;
                        StageContext context = { 0 };

                        fiber.start(stack, sizeof(stack), &stageCallback, &context);
                        fiber.resume();
                        fiber.resume();

                        if (context.stage != 3) {
                            LOGGER_LOG("❌ 第二次 resume 后 stage 为 %d，期望 3", context.stage);
                            abort();
                        }
                        if (!fiber.finished()) {
                            LOGGER_LOG("❌ 入口返回后 finished 返回 false");
                            abort();
                        }
                        if (Fiber::current() != nullptr) {
                            LOGGER_LOG("❌ resume 返回后 current 返回非空");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testCurrent() -> void {
                LOGGER_INDENT_BLOCK("current") {
                    LOGGER_INDENT_BLOCK("根执行流上返回 nullptr") {
                        if (Fiber::current() != nullptr) {
                            LOGGER_LOG("❌ 根执行流上 current 返回非空");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("Fiber 内返回自身且 resume 前后一致") {
                        alignas(16) u8 stack[STACK_SIZE];
                        Fiber fiber;
                        CurrentContext context = { &fiber, nullptr, nullptr };

                        fiber.start(stack, sizeof(stack), &currentCallback, &context);

                        if (context.beforeSuspend != &fiber) {
                            LOGGER_LOG("❌ 挂起前 current 返回的不是当前 Fiber");
                            abort();
                        }
                        if (Fiber::current() != nullptr) {
                            LOGGER_LOG("❌ start 返回后 current 返回非空");
                            abort();
                        }

                        fiber.resume();

                        if (context.afterResume != &fiber) {
                            LOGGER_LOG("❌ 恢复后 current 返回的不是当前 Fiber");
                            abort();
                        }
                        if (!fiber.finished()) {
                            LOGGER_LOG("❌ 回调返回后 finished 返回 false");
                            abort();
                        }
                        if (Fiber::current() != nullptr) {
                            LOGGER_LOG("❌ resume 返回后 current 返回非空");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testStack() -> void {
                LOGGER_INDENT_BLOCK("栈") {
                    LOGGER_INDENT_BLOCK("局部变量位于调用方提供的栈上并在挂起前后保留") {
                        alignas(16) u8 stack[STACK_SIZE];
                        Fiber fiber;
                        const addr stackBegin = (addr) stack;
                        StackContext context = { stackBegin, stackBegin + sizeof(stack), false, false };

                        fiber.start(stack, sizeof(stack), &stackCallback, &context);

                        if (!context.localInsideStack) {
                            LOGGER_LOG("❌ 局部变量不在调用方提供的栈范围内");
                            abort();
                        }
                        if (context.localPreserved) {
                            LOGGER_LOG("❌ 尚未 resume 前 localPreserved 已为 true");
                            abort();
                        }

                        fiber.resume();

                        if (!context.localPreserved) {
                            LOGGER_LOG("❌ resume 后局部变量值未保留");
                            abort();
                        }
                        if (!fiber.finished()) {
                            LOGGER_LOG("❌ 回调返回后 finished 返回 false");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("已完成 Fiber 的栈可由调用方回收后复用") {
                        alignas(16) u8 stack[STACK_SIZE];
                        ReuseContext context = { 0 };
                        Fiber first;

                        first.start(stack, sizeof(stack), &reuseCallback, &context);

                        if (!first.finished()) {
                            LOGGER_LOG("❌ 第一个 Fiber 未完成");
                            abort();
                        }
                        if (context.count != 1) {
                            LOGGER_LOG("❌ 第一个 Fiber 执行次数为 %d，期望 1", context.count);
                            abort();
                        }

                        Fiber second;

                        second.start(stack, sizeof(stack), &reuseCallback, &context);

                        if (!second.finished()) {
                            LOGGER_LOG("❌ 第二个 Fiber 未完成");
                            abort();
                        }
                        if (context.count != 2) {
                            LOGGER_LOG("❌ 第二个 Fiber 执行次数为 %d，期望 2", context.count);
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testNested() -> void {
                LOGGER_INDENT_BLOCK("嵌套") {
                    LOGGER_INDENT_BLOCK("父 Fiber 内 start 子 Fiber 并挂起恢复") {
                        alignas(16) u8 parentStack[STACK_SIZE];
                        alignas(16) u8 childStack[STACK_SIZE];
                        Fiber parentFiber;
                        Fiber childFiber;
                        NestedContext context = { &parentFiber, &childFiber, childStack, sizeof(childStack), false, false, 0, 0 };

                        parentFiber.start(parentStack, sizeof(parentStack), &nestedParentCallback, &context);

                        if (context.parentStage != 1) {
                            LOGGER_LOG("❌ 父 Fiber 首次挂起后 parentStage 为 %d，期望 1", context.parentStage);
                            abort();
                        }
                        if (context.childStage != 0) {
                            LOGGER_LOG("❌ 子 Fiber 尚未启动，childStage 却为 %d", context.childStage);
                            abort();
                        }
                        if (!context.parentCurrentMatched) {
                            LOGGER_LOG("❌ 父 Fiber 内 current 返回的不是父 Fiber");
                            abort();
                        }
                        if (childFiber.started()) {
                            LOGGER_LOG("❌ 子 Fiber 尚未启动，started 返回 true");
                            abort();
                        }
                        if (Fiber::current() != nullptr) {
                            LOGGER_LOG("❌ start 返回后 current 返回非空");
                            abort();
                        }

                        parentFiber.resume();

                        if (context.parentStage != 3) {
                            LOGGER_LOG("❌ 父 Fiber 恢复后 parentStage 为 %d，期望 3", context.parentStage);
                            abort();
                        }
                        if (context.childStage != 1) {
                            LOGGER_LOG("❌ 子 Fiber 首次挂起后 childStage 为 %d，期望 1", context.childStage);
                            abort();
                        }
                        if (!context.childCurrentMatched) {
                            LOGGER_LOG("❌ 子 Fiber 内 current 返回的不是子 Fiber");
                            abort();
                        }
                        if (!childFiber.started()) {
                            LOGGER_LOG("❌ 子 Fiber launch 后 started 返回 false");
                            abort();
                        }
                        if (childFiber.finished()) {
                            LOGGER_LOG("❌ 子 Fiber 挂起后 finished 返回 true");
                            abort();
                        }
                        if (parentFiber.finished()) {
                            LOGGER_LOG("❌ 父 Fiber 挂起后 finished 返回 true");
                            abort();
                        }
                        if (Fiber::current() != nullptr) {
                            LOGGER_LOG("❌ resume 返回后 current 返回非空");
                            abort();
                        }

                        parentFiber.resume();

                        if (context.parentStage != 5) {
                            LOGGER_LOG("❌ 父 Fiber 完成后 parentStage 为 %d，期望 5", context.parentStage);
                            abort();
                        }
                        if (context.childStage != 2) {
                            LOGGER_LOG("❌ 子 Fiber 完成后 childStage 为 %d，期望 2", context.childStage);
                            abort();
                        }
                        if (!childFiber.finished()) {
                            LOGGER_LOG("❌ 子 Fiber 完成后 finished 返回 false");
                            abort();
                        }
                        if (!parentFiber.finished()) {
                            LOGGER_LOG("❌ 父 Fiber 完成后 finished 返回 false");
                            abort();
                        }
                        if (Fiber::current() != nullptr) {
                            LOGGER_LOG("❌ resume 返回后 current 返回非空");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testInterleave() -> void {
                LOGGER_INDENT_BLOCK("多个 Fiber 交错恢复") {
                    LOGGER_INDENT_BLOCK("按调用方选择的顺序交替执行") {
                        alignas(16) u8 stackA[STACK_SIZE];
                        alignas(16) u8 stackB[STACK_SIZE];
                        Fiber fiberA;
                        Fiber fiberB;
                        int sequence[6] = { 0 };
                        int count = 0;
                        InterleaveContext contextA = { 1, sequence, &count };
                        InterleaveContext contextB = { 2, sequence, &count };

                        fiberA.start(stackA, sizeof(stackA), &interleaveCallback, &contextA);

                        if (count != 1 || sequence[0] != 11) {
                            LOGGER_LOG("❌ fiberA 首次挂起后序列不符合预期");
                            abort();
                        }

                        fiberB.start(stackB, sizeof(stackB), &interleaveCallback, &contextB);

                        if (count != 2 || sequence[1] != 21) {
                            LOGGER_LOG("❌ fiberB 首次挂起后序列不符合预期");
                            abort();
                        }

                        fiberA.resume();

                        if (count != 3 || sequence[2] != 12) {
                            LOGGER_LOG("❌ fiberA 第一次 resume 后序列不符合预期");
                            abort();
                        }
                        if (fiberA.finished()) {
                            LOGGER_LOG("❌ fiberA 尚未完成，finished 返回 true");
                            abort();
                        }
                        if (fiberB.finished()) {
                            LOGGER_LOG("❌ fiberB 尚未完成，finished 返回 true");
                            abort();
                        }

                        fiberB.resume();

                        if (count != 4 || sequence[3] != 22) {
                            LOGGER_LOG("❌ fiberB 第一次 resume 后序列不符合预期");
                            abort();
                        }
                        if (fiberB.finished()) {
                            LOGGER_LOG("❌ fiberB 尚未完成，finished 返回 true");
                            abort();
                        }

                        fiberA.resume();

                        if (count != 5 || sequence[4] != 13) {
                            LOGGER_LOG("❌ fiberA 第二次 resume 后序列不符合预期");
                            abort();
                        }
                        if (!fiberA.finished()) {
                            LOGGER_LOG("❌ fiberA 完成后 finished 返回 false");
                            abort();
                        }
                        if (fiberB.finished()) {
                            LOGGER_LOG("❌ fiberB 尚未完成，finished 返回 true");
                            abort();
                        }

                        fiberB.resume();

                        if (count != 6 || sequence[5] != 23) {
                            LOGGER_LOG("❌ fiberB 第二次 resume 后序列不符合预期");
                            abort();
                        }
                        if (!fiberB.finished()) {
                            LOGGER_LOG("❌ fiberB 完成后 finished 返回 false");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testDirectResume() -> void {
                LOGGER_INDENT_BLOCK("直接恢复挂起的子 Fiber") {
                    LOGGER_INDENT_BLOCK("resume 会覆盖 resumer 为当前执行流") {
                        alignas(16) u8 parentStack[STACK_SIZE];
                        alignas(16) u8 childStack[STACK_SIZE];
                        Fiber parentFiber;
                        Fiber childFiber;
                        DirectResumeContext context = { &parentFiber, &childFiber, childStack, sizeof(childStack), 0, 0 };

                        parentFiber.start(parentStack, sizeof(parentStack), &directParentCallback, &context);

                        if (context.parentStage != 2) {
                            LOGGER_LOG("❌ 父 Fiber 挂起后 parentStage 为 %d，期望 2", context.parentStage);
                            abort();
                        }
                        if (context.childStage != 1) {
                            LOGGER_LOG("❌ 子 Fiber 挂起后 childStage 为 %d，期望 1", context.childStage);
                            abort();
                        }
                        if (parentFiber.finished()) {
                            LOGGER_LOG("❌ 父 Fiber 挂起后 finished 返回 true");
                            abort();
                        }
                        if (childFiber.finished()) {
                            LOGGER_LOG("❌ 子 Fiber 挂起后 finished 返回 true");
                            abort();
                        }

                        childFiber.resume();

                        if (context.childStage != 2) {
                            LOGGER_LOG("❌ 子 Fiber 完成后 childStage 为 %d，期望 2", context.childStage);
                            abort();
                        }
                        if (!childFiber.finished()) {
                            LOGGER_LOG("❌ 子 Fiber 完成后 finished 返回 false");
                            abort();
                        }
                        if (parentFiber.finished()) {
                            LOGGER_LOG("❌ 直接恢复子 Fiber 后父 Fiber 被意外完成");
                            abort();
                        }
                        if (context.parentStage != 2) {
                            LOGGER_LOG("❌ 直接恢复子 Fiber 后父 Fiber 阶段被改变");
                            abort();
                        }

                        parentFiber.resume();

                        if (context.parentStage != 3) {
                            LOGGER_LOG("❌ 父 Fiber 完成后 parentStage 为 %d，期望 3", context.parentStage);
                            abort();
                        }
                        if (!parentFiber.finished()) {
                            LOGGER_LOG("❌ 父 Fiber 完成后 finished 返回 false");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testDestroySuspended() -> void {
                LOGGER_INDENT_BLOCK("析构") {
                    LOGGER_INDENT_BLOCK("挂起状态下直接析构放弃执行流") {
                        SuspendContext context = { false, false };

                        {
                            alignas(16) u8 stack[STACK_SIZE];
                            Fiber fiber;

                            fiber.start(stack, sizeof(stack), &suspendCallback, &context);

                            if (!context.entered) {
                                LOGGER_LOG("❌ 入口回调未执行");
                                abort();
                            }
                            if (fiber.finished()) {
                                LOGGER_LOG("❌ 挂起后 finished 返回 true");
                                abort();
                            }
                        }

                        if (context.resumed) {
                            LOGGER_LOG("❌ 析构后已放弃的执行流被恢复执行");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testThreadAffinity() -> void {
                LOGGER_INDENT_BLOCK("线程归属") {
                    LOGGER_INDENT_BLOCK("在启动线程上运行并在挂起恢复后保持同一线程") {
                        alignas(16) u8 stack[STACK_SIZE];
                        Fiber fiber;
                        WorkerContext context = { &fiber, stack, sizeof(stack), 0, 0, 0, false, false, false, false };
                        Thread worker;

                        if (!worker.start(&workerThreadCallback, &context)) {
                            LOGGER_LOG("❌ worker 线程启动失败");
                            abort();
                        }
                        worker.join();

                        LOGGER_LOG("worker 线程 id = %llu，Fiber 内 id = %llu", context.workerThreadId, context.callbackThreadId);

                        if (!context.workerRootCurrentIsNull) {
                            LOGGER_LOG("❌ worker 线程根执行流上 current 返回非空");
                            abort();
                        }
                        if (!context.afterStartStarted) {
                            LOGGER_LOG("❌ worker 线程上 start 返回后 started 返回 false");
                            abort();
                        }
                        if (context.afterStartFinished) {
                            LOGGER_LOG("❌ 首次 suspend 后 finished 返回 true");
                            abort();
                        }
                        if (!context.afterResumeFinished) {
                            LOGGER_LOG("❌ worker 线程上 resume 后 finished 返回 false");
                            abort();
                        }
                        if (context.callbackThreadId != context.workerThreadId) {
                            LOGGER_LOG("❌ 入口回调不在启动线程上运行");
                            abort();
                        }
                        if (context.callbackThreadIdAfterResume != context.workerThreadId) {
                            LOGGER_LOG("❌ resume 后执行流不在原线程上运行");
                            abort();
                        }
                        if (Fiber::current() != nullptr) {
                            LOGGER_LOG("❌ 主线程根执行流上 current 返回非空");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testDeepSuspendResume() -> void {
                LOGGER_INDENT_BLOCK("多次挂起恢复") {
                    LOGGER_INDENT_BLOCK("连续 suspend 五次再 resume 五次") {
                        alignas(16) u8 stack[STACK_SIZE];
                        Fiber fiber;
                        DeepStageContext context = { 0, 0, 0 };

                        fiber.start(stack, sizeof(stack), &deepStageCallback, &context);

                        if (context.stage != 1 || context.suspendCount != 1) {
                            LOGGER_LOG("❌ start 后 stage 为 %d，suspendCount 为 %d", context.stage, context.suspendCount);
                            abort();
                        }

                        for (int index = 0; index < 4; index += 1) {
                            fiber.resume();

                            if (context.stage != index + 2 || context.suspendCount != index + 2) {
                                LOGGER_LOG("❌ 第 %d 次 resume 后 stage 为 %d，suspendCount 为 %d", index + 1, context.stage, context.suspendCount);
                                abort();
                            }
                            if (fiber.finished()) {
                                LOGGER_LOG("❌ 第 %d 次 resume 后 finished 返回 true", index + 1);
                                abort();
                            }
                        }

                        fiber.resume();

                        if (context.suspendCount != 5) {
                            LOGGER_LOG("❌ 第五次 resume 后 suspendCount 为 %d，期望 5", context.suspendCount);
                            abort();
                        }
                        if (context.resumeCount != 1) {
                            LOGGER_LOG("❌ 第五次 resume 后 resumeCount 为 %d，期望 1", context.resumeCount);
                            abort();
                        }
                        if (!fiber.finished()) {
                            LOGGER_LOG("❌ 第五次 resume 后 finished 返回 false");
                            abort();
                        }
                        if (Fiber::current() != nullptr) {
                            LOGGER_LOG("❌ 第五次 resume 返回后 current 返回非空");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testDeepCurrent() -> void {
                LOGGER_INDENT_BLOCK("current 深度") {
                    LOGGER_INDENT_BLOCK("多个 Fiber 切换时 current 始终指向正在执行者") {
                        alignas(16) u8 stackA[STACK_SIZE];
                        alignas(16) u8 stackB[STACK_SIZE];
                        Fiber fiberA;
                        Fiber fiberB;
                        DeepCurrentContext context = { &fiberA, &fiberB, nullptr, nullptr, nullptr, nullptr };

                        fiberA.start(stackA, sizeof(stackA), &deepFirstCallback, &context);

                        if (context.firstSeen != &fiberA) {
                            LOGGER_LOG("❌ fiberA 内 current 返回的不是 fiberA");
                            abort();
                        }

                        fiberB.start(stackB, sizeof(stackB), &deepSecondCallback, &context);

                        if (context.secondSeen != &fiberB) {
                            LOGGER_LOG("❌ fiberB 内 current 返回的不是 fiberB");
                            abort();
                        }
                        if (!fiberB.finished()) {
                            LOGGER_LOG("❌ fiberB 完成后 finished 返回 false");
                            abort();
                        }
                        if (Fiber::current() != nullptr) {
                            LOGGER_LOG("❌ fiberB 返回后 current 返回非空");
                            abort();
                        }

                        fiberA.resume();

                        if (!fiberA.finished()) {
                            LOGGER_LOG("❌ fiberA 完成后 finished 返回 false");
                            abort();
                        }
                        if (Fiber::current() != nullptr) {
                            LOGGER_LOG("❌ fiberA 返回后 current 返回非空");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("嵌套恢复后父 Fiber 的 current 仍为父 Fiber") {
                        alignas(16) u8 parentStack[STACK_SIZE];
                        alignas(16) u8 childStack[STACK_SIZE];
                        Fiber parentFiber;
                        Fiber childFiber;
                        DeepResumerContext context = { &parentFiber, &childFiber, childStack, sizeof(childStack), nullptr, nullptr, 0, 0 };

                        parentFiber.start(parentStack, sizeof(parentStack), &deepResumerParentCallback, &context);

                        if (Fiber::current() != nullptr) {
                            LOGGER_LOG("❌ start 返回后 current 返回非空");
                            abort();
                        }
                        if (context.childStage != 1) {
                            LOGGER_LOG("❌ 子 Fiber 挂起后 childStage 为 %d，期望 1", context.childStage);
                            abort();
                        }
                        if (context.parentSeenInChild != &childFiber) {
                            LOGGER_LOG("❌ 子 Fiber 内 current 返回的不是子 Fiber");
                            abort();
                        }

                        childFiber.resume();

                        if (context.childStage != 2) {
                            LOGGER_LOG("❌ 子 Fiber 完成后 childStage 为 %d，期望 2", context.childStage);
                            abort();
                        }
                        if (context.parentSeenAfterChild != &childFiber) {
                            LOGGER_LOG("❌ 子 Fiber 恢复后 current 返回的不是子 Fiber");
                            abort();
                        }
                        if (!childFiber.finished()) {
                            LOGGER_LOG("❌ 子 Fiber 完成后 finished 返回 false");
                            abort();
                        }
                        if (parentFiber.finished()) {
                            LOGGER_LOG("❌ 直接恢复子 Fiber 后父 Fiber 被意外完成");
                            abort();
                        }

                        parentFiber.resume();

                        if (context.parentStage != 3) {
                            LOGGER_LOG("❌ 父 Fiber 完成后 parentStage 为 %d，期望 3", context.parentStage);
                            abort();
                        }
                        if (!parentFiber.finished()) {
                            LOGGER_LOG("❌ 父 Fiber 完成后 finished 返回 false");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testDeepStack() -> void {
                LOGGER_INDENT_BLOCK("栈深度") {
                    LOGGER_INDENT_BLOCK("栈上局部变量在多次挂起恢复后保持") {
                        alignas(16) u8 stack[STACK_SIZE];
                        Fiber fiber;
                        const addr stackBegin = (addr) stack;
                        DeepStackContext context = { stackBegin, stackBegin + sizeof(stack), false, 0, 0, false };

                        fiber.start(stack, sizeof(stack), &deepStackCallback, &context);

                        if (!context.localInsideStack) {
                            LOGGER_LOG("❌ 局部变量不在调用方提供的栈范围内");
                            abort();
                        }
                        if (context.localBefore != 0x2468) {
                            LOGGER_LOG("❌ 挂起前 localBefore 为 0x%X，期望 0x2468", context.localBefore);
                            abort();
                        }

                        fiber.resume();

                        if (context.localAfter != 0x2468) {
                            LOGGER_LOG("❌ resume 后 localAfter 为 0x%X，期望 0x2468", context.localAfter);
                            abort();
                        }
                        if (!fiber.finished()) {
                            LOGGER_LOG("❌ 回调返回后 finished 返回 false");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("栈内函数调用链的局部变量位于栈范围") {
                        alignas(16) u8 stack[STACK_SIZE];
                        Fiber fiber;
                        const addr stackBegin = (addr) stack;
                        DeepStackContext context = { stackBegin, stackBegin + sizeof(stack), false, 0, 0, false };

                        fiber.start(stack, sizeof(stack), &deepRecursiveCallback, &context);

                        if (!context.recursiveInsideStack) {
                            LOGGER_LOG("❌ 栈内局部变量不在调用方提供的栈范围内");
                            abort();
                        }
                        if (!fiber.finished()) {
                            LOGGER_LOG("❌ 回调返回后 finished 返回 false");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testDeepDestroy() -> void {
                LOGGER_INDENT_BLOCK("析构深度") {
                    LOGGER_INDENT_BLOCK("挂起态析构后 Fiber 对象可重新创建并独立运行") {
                        DeepDestroyContext abandoned = { false, false };

                        {
                            alignas(16) u8 stack[STACK_SIZE];
                            Fiber fiber;

                            fiber.start(stack, sizeof(stack), &deepDestroyCallback, &abandoned);

                            if (!abandoned.entered) {
                                LOGGER_LOG("❌ 入口回调未执行");
                                abort();
                            }
                            if (fiber.finished()) {
                                LOGGER_LOG("❌ 挂起后 finished 返回 true");
                                abort();
                            }
                        }

                        if (abandoned.resumed) {
                            LOGGER_LOG("❌ 析构后已放弃的执行流被恢复执行");
                            abort();
                        }

                        alignas(16) u8 stack[STACK_SIZE];
                        Fiber fiber;
                        DeepDestroyContext fresh = { false, false };

                        fiber.start(stack, sizeof(stack), &deepDestroyCallback, &fresh);

                        if (!fresh.entered) {
                            LOGGER_LOG("❌ 新 Fiber 入口回调未执行");
                            abort();
                        }
                        if (fiber.finished()) {
                            LOGGER_LOG("❌ 新 Fiber 挂起后 finished 返回 true");
                            abort();
                        }

                        fiber.resume();

                        if (!fresh.resumed) {
                            LOGGER_LOG("❌ 新 Fiber 恢复后未继续执行");
                            abort();
                        }
                        if (!fiber.finished()) {
                            LOGGER_LOG("❌ 新 Fiber 完成后 finished 返回 false");
                            abort();
                        }
                        if (abandoned.resumed) {
                            LOGGER_LOG("❌ 旧 Fiber 在析构后被恢复");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testEntryReuse() -> void {
                LOGGER_INDENT_BLOCK("入口数据与根上下文复用") {
                    LOGGER_INDENT_BLOCK("重复创建 Fiber 并回到根执行流") {
                        constexpr u32 roundCount = 64;

                        for (u32 round = 0; round < roundCount; round++) {
                            alignas(16) u8 stack[STACK_SIZE];
                            Fiber fiber;
                            EntryReuseContext context = { &fiber, 0, 0, 0, false, false };

                            fiber.start(stack, sizeof(stack), &entryReuseCallback, &context);

                            if (context.startCount != 1) {
                                LOGGER_LOG("❌ 第 %u 轮 start 后入口回调执行次数为 %u", round, context.startCount);
                                abort();
                            }
                            if (context.stage != 1) {
                                LOGGER_LOG("❌ 第 %u 轮 start 后 stage 为 %u，期望 1", round, context.stage);
                                abort();
                            }
                            if (!context.currentMatchedBeforeSuspend) {
                                LOGGER_LOG("❌ 第 %u 轮挂起前 current 返回的不是当前 Fiber", round);
                                abort();
                            }
                            if (Fiber::current() != nullptr) {
                                LOGGER_LOG("❌ 第 %u 轮 start 返回后 current 返回非空", round);
                                abort();
                            }
                            if (!fiber.started() || fiber.finished()) {
                                LOGGER_LOG("❌ 第 %u 轮 suspend 后状态不符合预期", round);
                                abort();
                            }

                            fiber.resume();

                            if (context.startCount != 1) {
                                LOGGER_LOG("❌ 第 %u 轮 resume 后入口回调被重复执行", round);
                                abort();
                            }
                            if (context.resumeCount != 1) {
                                LOGGER_LOG("❌ 第 %u 轮 resume 后恢复次数为 %u，期望 1", round, context.resumeCount);
                                abort();
                            }
                            if (context.stage != 2) {
                                LOGGER_LOG("❌ 第 %u 轮 resume 后 stage 为 %u，期望 2", round, context.stage);
                                abort();
                            }
                            if (!context.currentMatchedAfterResume) {
                                LOGGER_LOG("❌ 第 %u 轮恢复后 current 返回的不是当前 Fiber", round);
                                abort();
                            }
                            if (Fiber::current() != nullptr) {
                                LOGGER_LOG("❌ 第 %u 轮 resume 返回后 current 返回非空", round);
                                abort();
                            }
                            if (!fiber.finished()) {
                                LOGGER_LOG("❌ 第 %u 轮 resume 后 finished 返回 false", round);
                                abort();
                            }
                        }
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
            auto testConcurrentThreads() -> void {
                LOGGER_INDENT_BLOCK("多线程隔离") {
                    LOGGER_INDENT_BLOCK("多个线程同时运行各自的 Fiber 时线程表相互隔离") {
                        ConcurrentContext contexts[CONCURRENT_THREAD_COUNT] = {};

                        for (u32 index = 0; index < CONCURRENT_THREAD_COUNT; index++) {
                            contexts[index].iterations = CONCURRENT_ITERATION_COUNT;
                            contexts[index].insideCurrentMatched = true;
                            contexts[index].afterResumeCurrentMatched = true;
                            contexts[index].afterStartCurrentIsNull = true;
                            contexts[index].afterResumeCurrentIsNull = true;
                            contexts[index].afterStartStarted = true;
                            contexts[index].afterStartFinished = false;
                            contexts[index].afterResumeFinished = true;
                        }

                        Thread workers[CONCURRENT_THREAD_COUNT];

                        for (u32 index = 0; index < CONCURRENT_THREAD_COUNT; index++) {
                            if (!workers[index].start(&concurrentThreadCallback, &contexts[index])) {
                                LOGGER_LOG("❌ worker 线程 %u 启动失败", index);
                                abort();
                            }
                        }

                        for (u32 index = 0; index < CONCURRENT_THREAD_COUNT; index++) {
                            workers[index].join();
                        }

                        for (u32 index = 0; index < CONCURRENT_THREAD_COUNT; index++) {
                            if (!contexts[index].rootCurrentIsNull) {
                                LOGGER_LOG("❌ worker 线程 %u 根执行流上 current 返回非空", index);
                                abort();
                            }
                            if (!contexts[index].insideCurrentMatched) {
                                LOGGER_LOG("❌ worker 线程 %u Fiber 内 current 返回的不是自身", index);
                                abort();
                            }
                            if (!contexts[index].afterResumeCurrentMatched) {
                                LOGGER_LOG("❌ worker 线程 %u 恢复后 current 返回的不是自身", index);
                                abort();
                            }
                            if (!contexts[index].afterStartCurrentIsNull) {
                                LOGGER_LOG("❌ worker 线程 %u start 返回后 current 返回非空", index);
                                abort();
                            }
                            if (!contexts[index].afterResumeCurrentIsNull) {
                                LOGGER_LOG("❌ worker 线程 %u resume 返回后 current 返回非空", index);
                                abort();
                            }
                            if (!contexts[index].afterStartStarted) {
                                LOGGER_LOG("❌ worker 线程 %u start 返回后 started 返回 false", index);
                                abort();
                            }
                            if (contexts[index].afterStartFinished) {
                                LOGGER_LOG("❌ worker 线程 %u 首次 suspend 后 finished 返回 true", index);
                                abort();
                            }
                            if (!contexts[index].afterResumeFinished) {
                                LOGGER_LOG("❌ worker 线程 %u resume 后 finished 返回 false", index);
                                abort();
                            }
                            if (contexts[index].enteredCount != CONCURRENT_ITERATION_COUNT) {
                                LOGGER_LOG("❌ worker 线程 %u 入口回调执行次数为 %u，期望 %u", index, contexts[index].enteredCount, CONCURRENT_ITERATION_COUNT);
                                abort();
                            }
                            if (contexts[index].resumedCount != CONCURRENT_ITERATION_COUNT) {
                                LOGGER_LOG("❌ worker 线程 %u 恢复次数为 %u，期望 %u", index, contexts[index].resumedCount, CONCURRENT_ITERATION_COUNT);
                                abort();
                            }
                        }

                        if (Fiber::current() != nullptr) {
                            LOGGER_LOG("❌ 主线程根执行流上 current 返回非空");
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
        }
    }


    namespace Fiber {
        auto test() -> void {
            LOGGER_INDENT_BLOCK("Fiber 测试") {
                Internal::testLifetime();
                Internal::testStartSuspendResume();
                Internal::testCurrent();
                Internal::testStack();
                Internal::testNested();
                Internal::testInterleave();
                Internal::testDirectResume();
                Internal::testDestroySuspended();
                Internal::testThreadAffinity();
                Internal::testDeepSuspendResume();
                Internal::testDeepCurrent();
                Internal::testDeepStack();
                Internal::testDeepDestroy();
                Internal::testEntryReuse();
                Internal::testConcurrentThreads();
            }
        }
    }
}