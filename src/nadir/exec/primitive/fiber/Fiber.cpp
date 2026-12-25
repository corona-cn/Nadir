#include "Fiber.hpp"
#include "../thread/CurrentThread.hpp"
#include "../../../sync/primitive/Atomic.hpp"
#include "../../../sync/primitive/lock/SpinLock.hpp"
#include "../../../../../common/CommonMacro.hpp"

#include <stdlib.h>
#include <string.h>

#if defined(_MSC_VER)
    #include <malloc.h>
#endif


namespace Nadir::src::exec::primitive::fiber {
    namespace {
        namespace Internal {
            namespace {
                constexpr u32 THREAD_SHARD_BITS = 6;
                constexpr u32 THREAD_SHARD_COUNT = 1U << THREAD_SHARD_BITS;
                constexpr u32 THREAD_SHARD_INITIAL_BUCKET_COUNT = 8;
            }

            namespace {
                struct ThreadNode {
                    u64 threadId;

                    struct Fiber* current;

                    struct context::ExecutionContext::ExecutionContext rootContext;

                    Fiber::FiberEnterCallback entryCallback;
                    void* entryExternal;

                    struct ThreadNode* next;
                };

                struct ThreadShard {
                    struct sync::primitive::lock::SpinLock lock;

                    struct ThreadNode** buckets;
                    u32 bucketCount;
                    u32 nodeCount;

                    struct ThreadNode* freeList;
                };

                struct ThreadShard threadShards[THREAD_SHARD_COUNT];
                u32 threadTableState = 0;
            }

            namespace {
                auto initializeThreadTable() -> void {
                    for (u32 index = 0; index < THREAD_SHARD_COUNT; index++) {
                        sync::primitive::lock::SpinLock_init(&(threadShards[index].lock));
                        threadShards[index].buckets = nullptr;
                        threadShards[index].bucketCount = 0;
                        threadShards[index].nodeCount = 0;
                        threadShards[index].freeList = nullptr;
                    }
                }
                auto ensureThreadTableInitialized() -> void {
                    if (sync::primitive::Atomic32_get(&threadTableState, sync::primitive::Atomic_MemoryOrder::ACQUIRE) == 2) {
                        return;
                    }
                    if (sync::primitive::Atomic32_tryset(&threadTableState, 1, 0, sync::primitive::Atomic_MemoryOrder::ACQUIRE_RELEASE)) {
                        initializeThreadTable();
                        sync::primitive::Atomic32_set(&threadTableState, 2, sync::primitive::Atomic_MemoryOrder::RELEASE);
                        return;
                    }

                    while (sync::primitive::Atomic32_get(&threadTableState, sync::primitive::Atomic_MemoryOrder::ACQUIRE) != 2) {
                    }
                }
            }

            namespace {
                auto hashThreadId(const u64 inThreadId) -> u64 {
                    u64 value = inThreadId;

                    value ^= value >> 30;
                    value *= 0xBF58476D1CE4E5B9ULL;
                    value ^= value >> 27;
                    value *= 0x94D049BB133111EBULL;
                    value ^= value >> 31;

                    return value;
                }
                auto selectThreadShard(const u64 inHash) -> struct ThreadShard* {
                    return &(threadShards[inHash & ((u64) (THREAD_SHARD_COUNT - 1))]);
                }
                auto selectBucketIndex(const u64 inHash, const u32 inBucketCount) -> u32 {
                    return (u32) ((inHash >> THREAD_SHARD_BITS) & ((u64) (inBucketCount - 1)));
                }
            }

            namespace {
                auto acquireThreadNode(struct ThreadShard* const inShard) -> struct ThreadNode* {
                    if (inShard->freeList) {
                        struct ThreadNode* const node = inShard->freeList;
                        inShard->freeList = node->next;
                        node->next = nullptr;
                        return node;
                    }

                    #if defined(_MSC_VER)
                        struct ThreadNode* const node = (struct ThreadNode*) _aligned_malloc(sizeof(struct ThreadNode), 16);
                        MACRO_ENFORCE(node);
                    #else
                        void* raw = nullptr;
                        const int result = posix_memalign(&raw, 16, sizeof(struct ThreadNode));
                        MACRO_ENFORCE(result == 0);
                        MACRO_ENFORCE(raw);

                        struct ThreadNode* const node = (struct ThreadNode*) raw;
                    #endif

                    node->next = nullptr;

                    return node;
                }

                auto rehashThreadShard(struct ThreadShard* const inShard, const u32 inNewBucketCount) -> void {
                    MACRO_ENFORCE(inNewBucketCount > 0);

                    struct ThreadNode** const newBuckets = (struct ThreadNode**) calloc((usize) inNewBucketCount, sizeof(struct ThreadNode*));
                    MACRO_ENFORCE(newBuckets);

                    if (inShard->buckets) {
                        for (u32 index = 0; index < inShard->bucketCount; index++) {
                            struct ThreadNode* current = inShard->buckets[index];
                            while (current) {
                                struct ThreadNode* const next = current->next;
                                const u32 newIndex = selectBucketIndex(hashThreadId(current->threadId), inNewBucketCount);

                                current->next = newBuckets[newIndex];
                                newBuckets[newIndex] = current;
                                current = next;
                            }
                        }

                        free(inShard->buckets);
                    }

                    inShard->buckets = newBuckets;
                    inShard->bucketCount = inNewBucketCount;
                }
                auto ensureThreadShardCapacity(struct ThreadShard* const inShard) -> void {
                    if (inShard->bucketCount == 0) {
                        rehashThreadShard(inShard, THREAD_SHARD_INITIAL_BUCKET_COUNT);
                        return;
                    }
                    if (inShard->nodeCount + 1 > inShard->bucketCount) {
                        rehashThreadShard(inShard, inShard->bucketCount * 2);
                    }
                }
            }

            namespace {
                auto findThreadNode(const u64 inThreadId) -> struct ThreadNode* {
                    ensureThreadTableInitialized();

                    const u64 hash = hashThreadId(inThreadId);
                    struct ThreadShard* const shard = selectThreadShard(hash);

                    sync::primitive::lock::SpinLock_lock(&(shard->lock));

                    struct ThreadNode* node = nullptr;
                    if (shard->bucketCount != 0) {
                        const u32 bucketIndex = selectBucketIndex(hash, shard->bucketCount);
                        for (struct ThreadNode* cursor = shard->buckets[bucketIndex]; cursor; cursor = cursor->next) {
                            if (cursor->threadId == inThreadId) {
                                node = cursor;
                                break;
                            }
                        }
                    }

                    sync::primitive::lock::SpinLock_unlock(&(shard->lock));

                    return node;
                }

                auto acquireThreadNodeForThread(const u64 inThreadId) -> struct ThreadNode* {
                    ensureThreadTableInitialized();

                    const u64 hash = hashThreadId(inThreadId);
                    struct ThreadShard* const shard = selectThreadShard(hash);

                    sync::primitive::lock::SpinLock_lock(&(shard->lock));

                    struct ThreadNode* node = nullptr;
                    if (shard->bucketCount != 0) {
                        const u32 bucketIndex = selectBucketIndex(hash, shard->bucketCount);
                        for (struct ThreadNode* cursor = shard->buckets[bucketIndex]; cursor; cursor = cursor->next) {
                            if (cursor->threadId == inThreadId) {
                                node = cursor;
                                break;
                            }
                        }
                    }

                    if (!node) {
                        ensureThreadShardCapacity(shard);

                        node = acquireThreadNode(shard);
                        node->threadId = inThreadId;
                        node->current = nullptr;
                        node->entryCallback = nullptr;
                        node->entryExternal = nullptr;

                        const u32 bucketIndex = selectBucketIndex(hash, shard->bucketCount);
                        node->next = shard->buckets[bucketIndex];
                        shard->buckets[bucketIndex] = node;
                        shard->nodeCount++;
                    }

                    sync::primitive::lock::SpinLock_unlock(&(shard->lock));

                    return node;
                }
                auto removeThreadNode(struct ThreadNode* const inNode) -> void {
                    MACRO_ENFORCE(inNode);

                    ensureThreadTableInitialized();

                    const u64 hash = hashThreadId(inNode->threadId);
                    struct ThreadShard* const shard = selectThreadShard(hash);

                    bool removed = false;

                    sync::primitive::lock::SpinLock_lock(&(shard->lock));

                    if (shard->bucketCount != 0) {
                        const u32 bucketIndex = selectBucketIndex(hash, shard->bucketCount);
                        struct ThreadNode** link = &(shard->buckets[bucketIndex]);

                        while (*link && (*link != inNode)) {
                            link = &((*link)->next);
                        }

                        if (*link == inNode) {
                            *link = inNode->next;
                            inNode->next = shard->freeList;
                            shard->freeList = inNode;
                            shard->nodeCount--;

                            inNode->current = nullptr;
                            inNode->entryCallback = nullptr;
                            inNode->entryExternal = nullptr;

                            removed = true;
                        }
                    }

                    sync::primitive::lock::SpinLock_unlock(&(shard->lock));

                    MACRO_ENFORCE(removed);
                }
            }

            namespace {
                auto readFiberState(struct Fiber* const inSelf) -> enum Fiber::State {
                    volatile enum Fiber::State* const pointer = (volatile enum Fiber::State*) &(inSelf->state);

                    return *pointer;
                }

                auto readNodeCurrent(struct ThreadNode* const inNode) -> struct Fiber* {
                    struct Fiber* volatile* const pointer = (struct Fiber* volatile*) &(inNode->current);

                    return *pointer;
                }
                auto readNodeEntryCallback(struct ThreadNode* const inNode) -> Fiber::FiberEnterCallback {
                    Fiber::FiberEnterCallback volatile* const pointer = (Fiber::FiberEnterCallback volatile*) &(inNode->entryCallback);

                    return *pointer;
                }
                auto readNodeEntryExternal(struct ThreadNode* const inNode) -> void* {
                    void* volatile* const pointer = (void* volatile*) &(inNode->entryExternal);

                    return *pointer;
                }
            }

            namespace {
                auto fiberBackstop() -> void {
                    MACRO_ENFORCE(false);
                }

                auto fiberTrampoline() -> void {
                    const u64 threadId = thread::CurrentThread_id();
                    struct ThreadNode* const node = findThreadNode(threadId);
                    MACRO_ENFORCE(node);

                    struct Fiber* const self = node->current;
                    MACRO_ENFORCE(self);
                    MACRO_ENFORCE(self->state == Fiber::RUNNING);
                    MACRO_ENFORCE(self->ownerThreadId == threadId);

                    const Fiber::FiberEnterCallback fiberEnterCallback = node->entryCallback;
                    void* const external = node->entryExternal;
                    MACRO_ENFORCE(fiberEnterCallback);

                    node->entryCallback = nullptr;
                    node->entryExternal = nullptr;

                    try {
                        fiberEnterCallback(external);
                    } catch (...) {
                        MACRO_ENFORCE(false);
                    }

                    self->state = Fiber::FINISHED;

                    struct Fiber* const resumer = self->resumerFiber;
                    self->resumerFiber = nullptr;

                    if (resumer) {
                        node->current = resumer;

                        context::ExecutionContext::Extern_ExecutionContext_transfer(
                            &(self->executionContext),
                            &(resumer->executionContext)
                        );
                    } else {
                        node->current = nullptr;

                        context::ExecutionContext::Extern_ExecutionContext_transfer(
                            &(self->executionContext),
                            &(node->rootContext)
                        );
                    }

                    MACRO_ENFORCE(false);
                }
            }

            namespace {
                auto prepareExecutionContext(struct Fiber* const inSelf, void* const inStack, const usize inStackSize) -> void {
                    const addr stackBegin = (addr) inStack;
                    const addr stackEnd = stackBegin + inStackSize;
                    const addr stackTop = stackEnd & ~((addr) 15);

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
                            MACRO_ENFORCE(stackTop - stackBegin >= 8);

                            *((addr*) (stackTop - 8)) = (addr) fiberTrampoline;
                            *((addr*) (stackTop - 4)) = (addr) fiberBackstop;

                            inSelf->executionContext.esp = (void*) (stackTop - 8);
                            inSelf->executionContext.exceptionList = 0xFFFFFFFFu;
                            inSelf->executionContext.stackBase = (u32) stackEnd;
                            inSelf->executionContext.stackLimit = (u32) stackBegin;
                        #else
                            MACRO_ENFORCE(stackTop - stackBegin >= 8);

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
        memset(&(inSelf->executionContext), 0, sizeof(inSelf->executionContext));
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

        const u64 threadId = thread::CurrentThread_id();

        inSelf->ownerThreadId = threadId;

        Internal::prepareExecutionContext(inSelf, inStack, inStackSize);

        struct Internal::ThreadNode* const node = Internal::acquireThreadNodeForThread(threadId);
        struct Fiber* const resumer = node->current;

        MACRO_ENFORCE(node->entryCallback == nullptr);
        MACRO_ENFORCE(node->entryExternal == nullptr);

        node->entryCallback = inFiberEnterCallback;
        node->entryExternal = inExternal;
        node->current = inSelf;

        inSelf->resumerFiber = resumer;
        inSelf->state = Fiber::RUNNING;

        context::ExecutionContext::Extern_ExecutionContext_transfer(
            resumer ? &(resumer->executionContext) : &(node->rootContext),
            &(inSelf->executionContext)
        );

        const enum Fiber::State stateAfterTransfer = Internal::readFiberState(inSelf);
        MACRO_ENFORCE((stateAfterTransfer == Fiber::SUSPENDED) || (stateAfterTransfer == Fiber::FINISHED));
        MACRO_ENFORCE(Internal::readNodeEntryCallback(node) == nullptr);
        MACRO_ENFORCE(Internal::readNodeEntryExternal(node) == nullptr);

        if (resumer) {
            MACRO_ENFORCE(Internal::readNodeCurrent(node) == resumer);
        } else {
            MACRO_ENFORCE(Internal::readNodeCurrent(node) == nullptr);

            Internal::removeThreadNode(node);
        }
    }
    auto Fiber_resume(struct Fiber* const inSelf) -> void {
        MACRO_ENFORCE(inSelf);
        MACRO_ENFORCE(inSelf->state == Fiber::SUSPENDED);

        const u64 threadId = thread::CurrentThread_id();

        MACRO_ENFORCE(inSelf->ownerThreadId == threadId);

        struct Internal::ThreadNode* const node = Internal::acquireThreadNodeForThread(threadId);
        struct Fiber* const resumer = node->current;

        MACRO_ENFORCE(node->entryCallback == nullptr);
        MACRO_ENFORCE(node->entryExternal == nullptr);

        node->current = inSelf;

        inSelf->resumerFiber = resumer;
        inSelf->state = Fiber::RUNNING;

        context::ExecutionContext::Extern_ExecutionContext_transfer(
            resumer ? &(resumer->executionContext) : &(node->rootContext),
            &(inSelf->executionContext)
        );

        const enum Fiber::State stateAfterTransfer = Internal::readFiberState(inSelf);
        MACRO_ENFORCE((stateAfterTransfer == Fiber::SUSPENDED) || (stateAfterTransfer == Fiber::FINISHED));

        if (resumer) {
            MACRO_ENFORCE(Internal::readNodeCurrent(node) == resumer);
        } else {
            MACRO_ENFORCE(Internal::readNodeCurrent(node) == nullptr);

            Internal::removeThreadNode(node);
        }
    }
    auto Fiber_suspend() -> void {
        const u64 threadId = thread::CurrentThread_id();

        struct Internal::ThreadNode* const node = Internal::findThreadNode(threadId);
        MACRO_ENFORCE(node);

        struct Fiber* const self = node->current;
        MACRO_ENFORCE(self);
        MACRO_ENFORCE(self->state == Fiber::RUNNING);
        MACRO_ENFORCE(self->ownerThreadId == threadId);

        struct Fiber* const resumer = self->resumerFiber;
        self->resumerFiber = nullptr;
        self->state = Fiber::SUSPENDED;

        if (resumer) {
            node->current = resumer;

            context::ExecutionContext::Extern_ExecutionContext_transfer(
                &(self->executionContext),
                &(resumer->executionContext)
            );
        } else {
            node->current = nullptr;

            context::ExecutionContext::Extern_ExecutionContext_transfer(
                &(self->executionContext),
                &(node->rootContext)
            );
        }

        struct Internal::ThreadNode* const resumedNode = Internal::findThreadNode(thread::CurrentThread_id());
        MACRO_ENFORCE(resumedNode);
        MACRO_ENFORCE(Internal::readNodeCurrent(resumedNode) == self);
        MACRO_ENFORCE(Internal::readFiberState(self) == Fiber::RUNNING);
    }

    auto Fiber_current() -> struct Fiber* {
        struct Internal::ThreadNode* const node = Internal::findThreadNode(thread::CurrentThread_id());

        return node ? Internal::readNodeCurrent(node) : nullptr;
    }

    auto Fiber_valid(const struct Fiber* const inSelf) -> bool {
        MACRO_ENFORCE(inSelf);

        return inSelf->state != Fiber::INVALID;
    }
    auto Fiber_started(const struct Fiber* const inSelf) -> bool {
        MACRO_ENFORCE(inSelf);

        return (inSelf->state != Fiber::INVALID) && (inSelf->state != Fiber::UNSTARTED);
    }
    auto Fiber_finished(const struct Fiber* const inSelf) -> bool {
        MACRO_ENFORCE(inSelf);

        return inSelf->state == Fiber::FINISHED;
    }
}