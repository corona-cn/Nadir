#include "../../../../../include/nadir/exec/primitive/context/ExecutionContext.hpp"
#include "../../../../../common/CommonLogger.hpp"

#include <stdlib.h>
#include <string.h>

namespace Nadir::test::exec::primitive::context {
    namespace {
        namespace Internal {
            namespace {
                constexpr usize STACK_SIZE = 64 * 1024;
                constexpr u32 MAXIMUM_ROUND_COUNT = 4;
                constexpr u32 SEQUENCE_CAPACITY = MAXIMUM_ROUND_COUNT * 2;
            }

            namespace {
                struct TransferState {
                    addr stackBegin;
                    addr stackEnd;

                    u32 roundCount;
                    u32 round;

                    u32 sequence[SEQUENCE_CAPACITY];
                    u32 sequenceCount;

                    bool entered;
                    bool stackInside;
                    bool localPreserved;
                    bool done;
                    bool parentOnParentStack;
                    bool parentLocalPreserved;
                };

                alignas(16) u8 childStack[STACK_SIZE];
                ExecutionContext parentContext;
                ExecutionContext childContext;
                TransferState* transferState = nullptr;
            }

            namespace {
                auto childBackstop() -> void {
                    abort();
                }

                auto childEntry() -> void {
                    TransferState* const state = transferState;
                    MACRO_ENFORCE(state);

                    int localValue = 0x2468;
                    const addr localAddress = (addr) &localValue;

                    state->entered = true;
                    state->stackInside = localAddress >= state->stackBegin && localAddress < state->stackEnd;
                    state->localPreserved = true;

                    for (u32 index = 0; index < state->roundCount; index++) {
                        state->round = index;
                        state->sequence[state->sequenceCount++] = index * 10U + 1U;

                        include::exec::primitive::context::ExecutionContext::transfer(&childContext, &parentContext);

                        if (localValue != 0x2468) {
                            state->localPreserved = false;
                        }
                        state->sequence[state->sequenceCount++] = index * 10U + 2U;
                    }

                    state->done = true;

                    include::exec::primitive::context::ExecutionContext::transfer(&childContext, &parentContext);

                    MACRO_ENFORCE(false);
                }
            }

            namespace {
                auto prepareContext(
                    ExecutionContext* const inContext,
                    void* const inStack, const usize inStackSize,
                    const addr inEntry, const addr inBackstop
                ) -> void {
                    memset(inContext, 0, sizeof(*inContext));

                    const addr stackBegin = (addr) inStack;
                    const addr stackEnd = stackBegin + inStackSize;
                    const addr stackTop = stackEnd & ~(addr) 15;

                    MACRO_ENFORCE(stackTop > stackBegin);

                    #if defined(_M_X64) || defined(__x86_64__)
                        #if defined(_MSC_VER)
                            MACRO_ENFORCE(stackTop - stackBegin >= 48);

                            *((addr*) (stackTop - 48)) = inEntry;
                            *((addr*) (stackTop - 40)) = inBackstop;

                            inContext->rsp = (void*) (stackTop - 48);
                            inContext->stackBase = (u64) stackEnd;
                            inContext->stackLimit = (u64) stackBegin;
                        #else
                            MACRO_ENFORCE(stackTop - stackBegin >= 16);

                            *((addr*) (stackTop - 16)) = inEntry;
                            *((addr*) (stackTop - 8)) = inBackstop;

                            inContext->rsp = (void*) (stackTop - 16);
                        #endif
                    #elif defined(_M_IX86) || defined(__i386__)
                        #if defined(_MSC_VER)
                            MACRO_ENFORCE(stackTop - stackBegin >= 8);

                            *((addr*) (stackTop - 8)) = inEntry;
                            *((addr*) (stackTop - 4)) = inBackstop;

                            inContext->esp = (void*) (stackTop - 8);
                            inContext->exceptionList = 0xFFFFFFFFu;
                            inContext->stackBase = (u32) stackEnd;
                            inContext->stackLimit = (u32) stackBegin;
                        #else
                            MACRO_ENFORCE(stackTop - stackBegin >= 8);

                            *((addr*) (stackTop - 8)) = inEntry;
                            *((addr*) (stackTop - 4)) = inBackstop;

                            inContext->esp = (void*) (stackTop - 8);
                        #endif
                    #elif defined(_M_ARM64) || defined(__aarch64__)
                        inContext->sp = (u64) stackTop;
                        inContext->pc = (u64) inEntry;
                        inContext->x30 = (u64) inBackstop;

                        #if defined(_MSC_VER)
                            inContext->stackBase = (u64) stackEnd;
                            inContext->stackLimit = (u64) stackBegin;
                        #endif
                    #elif defined(_M_ARM) || defined(__arm__)
                        inContext->sp = (u32) stackTop;
                        inContext->lr = (u32) inBackstop;
                        inContext->pc = (u32) inEntry;

                        #if defined(_MSC_VER)
                            inContext->stackBase = (u32) stackEnd;
                            inContext->stackLimit = (u32) stackBegin;
                        #endif
                    #else
                        #error "Unsupported architecture."
                    #endif
                }

                auto runScenario(TransferState* const inState, const u32 inRoundCount) -> void {
                    MACRO_ENFORCE(inRoundCount <= MAXIMUM_ROUND_COUNT);

                    memset(inState, 0, sizeof(*inState));
                    memset(&parentContext, 0, sizeof(parentContext));

                    inState->stackBegin = (addr) childStack;
                    inState->stackEnd = inState->stackBegin + STACK_SIZE;
                    inState->roundCount = inRoundCount;
                    inState->localPreserved = true;
                    inState->parentLocalPreserved = true;

                    transferState = inState;

                    prepareContext(&childContext, childStack, STACK_SIZE, (addr) &childEntry, (addr) &childBackstop);

                    int parentLocal = 0x1357;
                    const addr parentLocalAddress = (addr) &parentLocal;
                    inState->parentOnParentStack = parentLocalAddress < inState->stackBegin || parentLocalAddress >= inState->stackEnd;

                    include::exec::primitive::context::ExecutionContext::transfer(&parentContext, &childContext);

                    if (parentLocal != 0x1357) {
                        inState->parentLocalPreserved = false;
                    }

                    u32 guard = 0;
                    while (!inState->done && guard <= inRoundCount) {
                        include::exec::primitive::context::ExecutionContext::transfer(&parentContext, &childContext);

                        if (parentLocal != 0x1357) {
                            inState->parentLocalPreserved = false;
                        }
                        guard++;
                    }

                    transferState = nullptr;
                }
            }

            auto testTransfer() -> void {
                LOGGER_INDENT_BLOCK("transfer") {
                    LOGGER_INDENT_BLOCK("进入目标上下文并在第一次让出后回到原执行流") {
                        TransferState state;
                        runScenario(&state, 1);

                        if (!state.entered) {
                            LOGGER_LOG("❌ 目标上下文入口未执行");
                            abort();
                        }
                        if (!state.stackInside) {
                            LOGGER_LOG("❌ 目标上下文执行时未使用目标栈");
                            abort();
                        }
                        if (!state.parentOnParentStack) {
                            LOGGER_LOG("❌ 原执行流局部变量落在目标栈范围内");
                            abort();
                        }
                        if (!state.localPreserved) {
                            LOGGER_LOG("❌ 目标栈上的局部变量未能保持");
                            abort();
                        }
                        if (!state.done) {
                            LOGGER_LOG("❌ 目标上下文未执行完成");
                            abort();
                        }
                        if (!state.parentLocalPreserved) {
                            LOGGER_LOG("❌ 原执行流局部变量未能保持");
                            abort();
                        }
                        if (state.sequenceCount != 2 || state.sequence[0] != 1 || state.sequence[1] != 2) {
                            LOGGER_LOG("❌ 执行序列不正确，count = %u", state.sequenceCount);
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("多次往返保持同一上下文可用") {
                        constexpr u32 roundCount = 3;
                        TransferState state;
                        runScenario(&state, roundCount);

                        if (!state.done) {
                            LOGGER_LOG("❌ 目标上下文未执行完成");
                            abort();
                        }
                        if (!state.localPreserved) {
                            LOGGER_LOG("❌ 多次往返后目标栈上的局部变量未能保持");
                            abort();
                        }
                        if (!state.parentLocalPreserved) {
                            LOGGER_LOG("❌ 多次往返后原执行流的局部变量未能保持");
                            abort();
                        }
                        if (state.sequenceCount != roundCount * 2) {
                            LOGGER_LOG("❌ 执行序列长度 %u，期望 %u", state.sequenceCount, roundCount * 2);
                            abort();
                        }

                        for (u32 index = 0; index < roundCount; index++) {
                            const u32 expectedFirst = index * 10U + 1U;
                            const u32 expectedSecond = index * 10U + 2U;

                            if (state.sequence[index * 2] != expectedFirst || state.sequence[index * 2 + 1] != expectedSecond) {
                                LOGGER_LOG("❌ 第 %u 轮执行序列不正确", index);
                                abort();
                            }
                        }
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
        }
    }


    namespace ExecutionContext {
        auto test() -> void {
            LOGGER_INDENT_BLOCK("ExecutionContext 测试") {
                Internal::testTransfer();
            }
        }
    }
}