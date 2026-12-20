#include "Fiber.hpp"
#include "../thread/CurrentThread.hpp"
#include "../../../../../common/CommonMacro.hpp"

#include <string.h>


namespace Nadir::src::exec::primitive::fiber {
    namespace {
        namespace Internal {
            namespace {
                struct FiberEntry {
                    Fiber::FiberEnterCallback fiberEnterCallback;
                    void* external;
                };

                thread_local backend::ExecutionContext ownerThreadExecutionContext;
                thread_local struct Fiber* currentFiber;
                thread_local FiberEntry fiberEntry;
            }

            namespace {
                auto fiberBackstop() -> void {
                    MACRO_ENFORCE(false);
                }

                auto fiberTrampoline() -> void {
                    struct Fiber* const self = currentFiber;
                    MACRO_ENFORCE(self);
                    MACRO_ENFORCE(self->state == Fiber::RUNNING);

                    const Fiber::FiberEnterCallback fiberEnterCallback = fiberEntry.fiberEnterCallback;
                    void* const external = fiberEntry.external;
                    MACRO_ENFORCE(fiberEnterCallback);

                    fiberEntry.fiberEnterCallback = nullptr;
                    fiberEntry.external = nullptr;

                    try {
                        fiberEnterCallback(external);
                    } catch (...) {
                        MACRO_ENFORCE(false);
                    }

                    self->state = Fiber::FINISHED;

                    struct Fiber* const resumer = self->resumerFiber;
                    self->resumerFiber = nullptr;
                    currentFiber = resumer;

                    backend::Extern_ExecutionContext_transfer(
                        &self->executionContext,
                        resumer ? &resumer->executionContext : &ownerThreadExecutionContext
                    );

                    MACRO_ENFORCE(false);
                }
            }

            namespace {
                auto prepareExecutionContext(struct Fiber* const inSelf, void* const inStack, const usize inStackSize) -> void {
                    const addr stackBegin = (addr) inStack;
                    const addr stackEnd = stackBegin + inStackSize;
                    const addr stackTop = stackEnd & ~(addr) 15;

                    MACRO_ENFORCE(stackTop > stackBegin);

                    #if defined(_M_X64) || defined(__x86_64__)
                        #if defined(_MSC_VER)
                            MACRO_ENFORCE(stackTop - stackBegin >= 48);

                            *((addr*) (stackTop - 48)) = (addr) fiberTrampoline;
                            *((addr*) (stackTop - 40)) = (addr) fiberBackstop;

                            inSelf->executionContext.rsp = (void*) (stackTop - 48);
                            inSelf->executionContext.stackBase = (u64) stackEnd;
                            inSelf->executionContext.stackLimit = (u64) stackBegin;
                        #else
                            *((addr*) (stackTop - 16)) = (addr) fiberTrampoline;
                            *((addr*) (stackTop - 8)) = (addr) fiberBackstop;

                            inSelf->executionContext.rsp = (void*) (stackTop - 16);
                        #endif
                    #elif defined(_M_IX86) || defined(__i386__)
                        #if defined(_MSC_VER)
                            *((addr*) (stackTop - 8)) = (addr) fiberTrampoline;
                            *((addr*) (stackTop - 4)) = (addr) fiberBackstop;

                            inSelf->executionContext.esp = (void*) (stackTop - 8);
                            inSelf->executionContext.exceptionList = 0xFFFFFFFFu;
                            inSelf->executionContext.stackBase = (u32) stackEnd;
                            inSelf->executionContext.stackLimit = (u32) stackBegin;
                        #else
                            *((addr*) (stackTop - 8)) = (addr) fiberTrampoline;
                            *((addr*) (stackTop - 4)) = (addr) fiberBackstop;

                            inSelf->executionContext.esp = (void*) (stackTop - 8);
                        #endif
                    #elif defined(_M_ARM64) || defined(__aarch64__)
                        inSelf->executionContext.sp = (u64) stackTop;
                        inSelf->executionContext.pc = (u64) ((addr) fiberTrampoline);
                        inSelf->executionContext.x30 = (u64) ((addr) fiberBackstop);

                        #if defined(_MSC_VER)
                            inSelf->executionContext.stackBase = (u64) stackEnd;
                            inSelf->executionContext.stackLimit = (u64) stackBegin;
                        #endif
                    #elif defined(_M_ARM) || defined(__arm__)
                        inSelf->executionContext.sp = (u32) stackTop;
                        inSelf->executionContext.lr = (u32) ((addr) fiberBackstop);
                        inSelf->executionContext.pc = (u32) ((addr) fiberTrampoline);

                        #if defined(_MSC_VER)
                            inSelf->executionContext.stackBase = (u32) stackEnd;
                            inSelf->executionContext.stackLimit = (u32) stackBegin;
                        #endif
                    #else
                        #error "Unsupported architecture."
                    #endif
                }
            }
        }
    }


    auto Fiber_init(struct Fiber* const inSelf) -> void {
        MACRO_ENFORCE(inSelf);
        MACRO_ENFORCE(inSelf->state == Fiber::INVALID);

        inSelf->ownerThreadId = 0;
        memset(&inSelf->executionContext, 0, sizeof(inSelf->executionContext));
        inSelf->resumerFiber = nullptr;
        inSelf->state = Fiber::UNSTARTED;
    }
    auto Fiber_destroy(struct Fiber* const inSelf) -> void {
        MACRO_ENFORCE(inSelf);
        MACRO_ENFORCE(inSelf->state != Fiber::INVALID);
        MACRO_ENFORCE(inSelf->state != Fiber::RUNNING);

        inSelf->state = Fiber::INVALID;
    }

    auto Fiber_start(
        struct Fiber* const inSelf,
        void* const inStack, const usize inStackSize,
        const Fiber::FiberEnterCallback inFiberEnterCallback, void* const inExternal
    ) -> void {
        MACRO_ENFORCE(inSelf);
        MACRO_ENFORCE(inSelf->state == Fiber::UNSTARTED);
        MACRO_ENFORCE(inStack);
        MACRO_ENFORCE(inStackSize > 0);
        MACRO_ENFORCE((((addr) inStack) % 16) == 0);
        MACRO_ENFORCE(inFiberEnterCallback);

        inSelf->ownerThreadId = thread::CurrentThread_id();

        Internal::prepareExecutionContext(inSelf, inStack, inStackSize);

        Internal::fiberEntry.fiberEnterCallback = inFiberEnterCallback;
        Internal::fiberEntry.external = inExternal;

        struct Fiber* const resumer = Internal::currentFiber;

        inSelf->resumerFiber = resumer;
        inSelf->state = Fiber::RUNNING;
        Internal::currentFiber = inSelf;

        backend::Extern_ExecutionContext_transfer(
            resumer ? &resumer->executionContext : &Internal::ownerThreadExecutionContext,
            &inSelf->executionContext
        );

        MACRO_ENFORCE(Internal::currentFiber == resumer);
        MACRO_ENFORCE(Internal::fiberEntry.fiberEnterCallback == nullptr);
        MACRO_ENFORCE(inSelf->state == Fiber::SUSPENDED || inSelf->state == Fiber::FINISHED);
    }
    auto Fiber_resume(struct Fiber* const inSelf) -> void {
        MACRO_ENFORCE(inSelf);
        MACRO_ENFORCE(inSelf->state == Fiber::SUSPENDED);
        MACRO_ENFORCE(inSelf->ownerThreadId == thread::CurrentThread_id());

        struct Fiber* const resumer = Internal::currentFiber;

        inSelf->resumerFiber = resumer;
        inSelf->state = Fiber::RUNNING;
        Internal::currentFiber = inSelf;

        backend::Extern_ExecutionContext_transfer(
            resumer ? &resumer->executionContext : &Internal::ownerThreadExecutionContext,
            &inSelf->executionContext
        );

        MACRO_ENFORCE(Internal::currentFiber == resumer);
        MACRO_ENFORCE(inSelf->state == Fiber::SUSPENDED || inSelf->state == Fiber::FINISHED);
    }
    auto Fiber_suspend() -> void {
        struct Fiber* const self = Internal::currentFiber;
        MACRO_ENFORCE(self);
        MACRO_ENFORCE(self->state == Fiber::RUNNING);
        MACRO_ENFORCE(self->ownerThreadId == thread::CurrentThread_id());

        struct Fiber* const resumer = self->resumerFiber;
        self->resumerFiber = nullptr;
        self->state = Fiber::SUSPENDED;
        Internal::currentFiber = resumer;

        backend::Extern_ExecutionContext_transfer(
            &self->executionContext,
            resumer ? &resumer->executionContext : &Internal::ownerThreadExecutionContext
        );

        MACRO_ENFORCE(Internal::currentFiber == self);
        MACRO_ENFORCE(self->state == Fiber::RUNNING);
    }

    auto Fiber_current() -> struct Fiber* {
        return Internal::currentFiber;
    }

    auto Fiber_valid(const struct Fiber* const inSelf) -> bool {
        MACRO_ENFORCE(inSelf);

        return inSelf->state != Fiber::INVALID;
    }
    auto Fiber_started(const struct Fiber* const inSelf) -> bool {
        MACRO_ENFORCE(inSelf);

        return inSelf->state != Fiber::INVALID && inSelf->state != Fiber::UNSTARTED;
    }
    auto Fiber_finished(const struct Fiber* const inSelf) -> bool {
        MACRO_ENFORCE(inSelf);

        return inSelf->state == Fiber::FINISHED;
    }
}