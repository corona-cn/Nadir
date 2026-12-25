#pragma once
#include "../../../../../common/CommonPrimitive.hpp"

namespace Nadir::src::exec::primitive::context {
    namespace ExecutionContext {
        struct alignas(16) ExecutionContext {
            #if defined(_M_X64) || defined(__x86_64__)
                #if defined(_MSC_VER)
                    alignas(16) u8 xmmRegisters[10][16];

                    void* rsp;

                    u64 rbx;
                    u64 rbp;
                    u64 rdi;
                    u64 rsi;
                    u64 r12;
                    u64 r13;
                    u64 r14;
                    u64 r15;

                    u64 stackBase;
                    u64 stackLimit;
                #else
                    void* rsp;

                    u64 rbx;
                    u64 rbp;
                    u64 r12;
                    u64 r13;
                    u64 r14;
                    u64 r15;
                #endif
            #elif defined(_M_IX86) || defined(__i386__)
                #if defined(_MSC_VER)
                    alignas(16) u8 xmmRegisters[2][16];

                    void* esp;

                    u32 ebx;
                    u32 esi;
                    u32 edi;
                    u32 ebp;

                    u32 exceptionList;
                    u32 stackBase;
                    u32 stackLimit;
                #else
                    void* esp;

                    u32 ebx;
                    u32 esi;
                    u32 edi;
                    u32 ebp;
                #endif
            #elif defined(_M_ARM64) || defined(__aarch64__)
                alignas(8) u64 d8To15[8];

                u64 x19;
                u64 x20;
                u64 x21;
                u64 x22;
                u64 x23;
                u64 x24;
                u64 x25;
                u64 x26;
                u64 x27;
                u64 x28;
                u64 x29;
                u64 x30;
                u64 sp;
                u64 pc;

                #if defined(_MSC_VER)
                    u64 stackBase;
                    u64 stackLimit;
                #endif
            #elif defined(_M_ARM) || defined(__arm__)
                alignas(8) u64 d8To15[8];

                u32 r4;
                u32 r5;
                u32 r6;
                u32 r7;
                u32 r8;
                u32 r9;
                u32 r10;
                u32 r11;
                u32 sp;
                u32 lr;
                u32 pc;

                #if defined(_MSC_VER)
                    u32 stackBase;
                    u32 stackLimit;
                #endif
            #else
                #error "Unsupported architecture."
            #endif
        };


        extern "C"
        auto Extern_ExecutionContext_transfer(
            struct ExecutionContext* inFromExecutionContext,
            struct ExecutionContext* inToExecutionContext
        ) -> void;
    }
}