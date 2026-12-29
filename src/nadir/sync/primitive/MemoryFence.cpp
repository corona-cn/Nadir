#include "MemoryFence.hpp"

#if defined(_MSC_VER) && !defined(__clang__)
    #include <intrin.h>
#endif

namespace Nadir::src::sync::primitive {
    namespace MemoryFence {
        auto acquire() -> void {
            #if defined(_MSC_VER) && !defined(__clang__)
                #if defined(_M_X64) || defined(_M_IX86)
                    _ReadWriteBarrier();
                #elif defined(_M_ARM64)
                    _ReadWriteBarrier();
                    __dmb(_ARM64_BARRIER_ISH);
                #elif defined(_M_ARM)
                    _ReadWriteBarrier();
                    __dmb(_ARM_BARRIER_ISH);
                #else
                    #error "MemoryFence is not implemented for this MSVC architecture."
                #endif
            #else
                __atomic_thread_fence(__ATOMIC_ACQUIRE);
            #endif
        }
        auto release() -> void {
            #if defined(_MSC_VER) && !defined(__clang__)
                #if defined(_M_X64) || defined(_M_IX86)
                    _ReadWriteBarrier();
                #elif defined(_M_ARM64)
                    _ReadWriteBarrier();
                    __dmb(_ARM64_BARRIER_ISH);
                #elif defined(_M_ARM)
                    _ReadWriteBarrier();
                    __dmb(_ARM_BARRIER_ISH);
                #else
                    #error "MemoryFence is not implemented for this MSVC architecture."
                #endif
            #else
                __atomic_thread_fence(__ATOMIC_RELEASE);
            #endif
        }
        auto acqrel() -> void {
            #if defined(_MSC_VER) && !defined(__clang__)
                #if defined(_M_X64) || defined(_M_IX86)
                    _ReadWriteBarrier();
                #elif defined(_M_ARM64)
                    _ReadWriteBarrier();
                    __dmb(_ARM64_BARRIER_ISH);
                #elif defined(_M_ARM)
                    _ReadWriteBarrier();
                    __dmb(_ARM_BARRIER_ISH);
                #else
                    #error "MemoryFence is not implemented for this MSVC architecture."
                #endif
            #else
                __atomic_thread_fence(__ATOMIC_ACQ_REL);
            #endif
        }
        auto seqcst() -> void {
            #if defined(_MSC_VER) && !defined(__clang__)
                #if defined(_M_X64) || defined(_M_IX86)
                    _ReadWriteBarrier();
                    _mm_mfence();
                #elif defined(_M_ARM64)
                    _ReadWriteBarrier();
                    __dmb(_ARM64_BARRIER_ISH);
                #elif defined(_M_ARM)
                    _ReadWriteBarrier();
                    __dmb(_ARM_BARRIER_ISH);
                #else
                    #error "MemoryFence is not implemented for this MSVC architecture."
                #endif
            #else
                __atomic_thread_fence(__ATOMIC_SEQ_CST);
            #endif
        }
    }
}