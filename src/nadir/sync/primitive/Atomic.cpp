#include "Atomic.hpp"
#include "../../../../common/CommonMacro.hpp"

#if defined(_MSC_VER) && !defined(__clang__)
    #if !defined(_M_X64) && !defined(_M_IX86) && !defined(_M_ARM64) && !defined(_M_ARM)
        #error "Atomic is not implemented for this MSVC architecture."
    #endif
#endif

#ifdef _WIN32
    #include <windows.h>
    #include <intrin.h>
#endif

namespace Nadir::src::sync::primitive {
    namespace {
        namespace Internal {
            namespace {
                #if defined(_MSC_VER) && !defined(__clang__)
                    auto applyLoadBarrier(const enum Atomic_MemoryOrder inMemoryOrder) -> void {
                        #if defined(_M_ARM64)
                            switch (inMemoryOrder) {
                                case RELAXED: break;
                                case ACQUIRE: {
                                    _ReadWriteBarrier();
                                    __dmb(_ARM64_BARRIER_ISH);
                                    break;
                                }
                                case SEQUENTIAL_CONSISTENT: {
                                    _ReadWriteBarrier();
                                    __dmb(_ARM64_BARRIER_ISH);
                                    _ReadWriteBarrier();
                                    break;
                                }
                                default: MACRO_ENFORCE(false);
                            }
                        #elif defined(_M_ARM)
                            switch (inMemoryOrder) {
                                case RELAXED: break;
                                case ACQUIRE: {
                                    _ReadWriteBarrier();
                                    __dmb(_ARM_BARRIER_ISH);
                                    break;
                                }
                                case SEQUENTIAL_CONSISTENT: {
                                    _ReadWriteBarrier();
                                    __dmb(_ARM_BARRIER_ISH);
                                    _ReadWriteBarrier();
                                    break;
                                }
                                default: MACRO_ENFORCE(false);
                            }
                        #elif defined(_M_X64) || defined(_M_IX86)
                            switch (inMemoryOrder) {
                                case RELAXED: break;
                                case ACQUIRE: {
                                    _ReadWriteBarrier();
                                    break;
                                }
                                case SEQUENTIAL_CONSISTENT: {
                                    _ReadWriteBarrier();
                                    _mm_mfence();
                                    _ReadWriteBarrier();
                                    break;
                                }
                                default: MACRO_ENFORCE(false);
                            }
                        #endif
                    }
                    auto applyStoreBarrier(const enum Atomic_MemoryOrder inMemoryOrder) -> void {
                        #if defined(_M_ARM64)
                            switch (inMemoryOrder) {
                                case RELAXED: break;
                                case RELEASE: {
                                    _ReadWriteBarrier();
                                    __dmb(_ARM64_BARRIER_ISH);
                                    break;
                                }
                                case SEQUENTIAL_CONSISTENT: {
                                    _ReadWriteBarrier();
                                    __dmb(_ARM64_BARRIER_ISH);
                                    _ReadWriteBarrier();
                                    break;
                                }
                                default: MACRO_ENFORCE(false);
                            }
                        #elif defined(_M_ARM)
                            switch (inMemoryOrder) {
                                case RELAXED: break;
                                case RELEASE: {
                                    _ReadWriteBarrier();
                                    __dmb(_ARM_BARRIER_ISH);
                                    break;
                                }
                                case SEQUENTIAL_CONSISTENT: {
                                    _ReadWriteBarrier();
                                    __dmb(_ARM_BARRIER_ISH);
                                    _ReadWriteBarrier();
                                    break;
                                }
                                default: MACRO_ENFORCE(false);
                            }
                        #elif defined(_M_X64) || defined(_M_IX86)
                            switch (inMemoryOrder) {
                                case RELAXED: break;
                                case RELEASE: {
                                    _ReadWriteBarrier();
                                    break;
                                }
                                case SEQUENTIAL_CONSISTENT: {
                                    _ReadWriteBarrier();
                                    _mm_mfence();
                                    _ReadWriteBarrier();
                                    break;
                                }
                                default: MACRO_ENFORCE(false);
                            }
                        #endif
                    }
                #endif
            }

            namespace {
                #if defined(__clang__) || defined(__GNUC__)
                    auto toNativeOrder(const enum Atomic_MemoryOrder inMemoryOrder) -> int {
                        switch (inMemoryOrder) {
                            case RELAXED: return __ATOMIC_RELAXED;
                            case ACQUIRE: return __ATOMIC_ACQUIRE;
                            case RELEASE: return __ATOMIC_RELEASE;
                            case ACQUIRE_RELEASE: return __ATOMIC_ACQ_REL;
                            case SEQUENTIAL_CONSISTENT: return __ATOMIC_SEQ_CST;
                            default: break;
                        }

                        MACRO_ENFORCE(false);
                    }
                    auto toNativeFailureOrder(const enum Atomic_MemoryOrder inMemoryOrder) -> int {
                        switch (inMemoryOrder) {
                            case RELAXED: return __ATOMIC_RELAXED;
                            case ACQUIRE: return __ATOMIC_ACQUIRE;
                            case RELEASE: return __ATOMIC_RELAXED;
                            case ACQUIRE_RELEASE: return __ATOMIC_ACQUIRE;
                            case SEQUENTIAL_CONSISTENT: return __ATOMIC_SEQ_CST;
                            default: break;
                        }

                        MACRO_ENFORCE(false);
                    }
                #endif
            }
        }
    }


    auto Atomic8_get(const u8* const inCell, const enum Atomic_MemoryOrder inMemoryOrder) -> u8 {
        MACRO_ENFORCE(inCell);

        #ifdef _WIN32
            #if defined(_MSC_VER) && !defined(__clang__)
                #if defined(_M_ARM64) || defined(_M_ARM)
                    const u8 value = (u8) __iso_volatile_load8((const volatile char*) inCell);
                    Internal::applyLoadBarrier(inMemoryOrder);
                    return value;
                #else
                    const u8 value = *((const volatile u8*) inCell);
                    Internal::applyLoadBarrier(inMemoryOrder);
                    return value;
                #endif
            #else
                switch (inMemoryOrder) {
                    case RELAXED: return __atomic_load_n(inCell, __ATOMIC_RELAXED);
                    case ACQUIRE: return __atomic_load_n(inCell, __ATOMIC_ACQUIRE);
                    case SEQUENTIAL_CONSISTENT: return __atomic_load_n(inCell, __ATOMIC_SEQ_CST);
                    default: MACRO_ENFORCE(false);
                }
            #endif
        #else
            switch (inMemoryOrder) {
                case RELAXED: return __atomic_load_n(inCell, __ATOMIC_RELAXED);
                case ACQUIRE: return __atomic_load_n(inCell, __ATOMIC_ACQUIRE);
                case SEQUENTIAL_CONSISTENT: return __atomic_load_n(inCell, __ATOMIC_SEQ_CST);
                default: MACRO_ENFORCE(false);
            }
        #endif
    }
    auto Atomic8_set(u8* const inCell, const u8 inReplacement, const enum Atomic_MemoryOrder inMemoryOrder) -> void {
        MACRO_ENFORCE(inCell);

        #ifdef _WIN32
            #if defined(_MSC_VER) && !defined(__clang__)
                #if defined(_M_ARM64)
                    switch (inMemoryOrder) {
                        case RELAXED: {
                            __iso_volatile_store8((volatile char*) inCell, (char) inReplacement);
                            break;
                        }
                        case RELEASE: {
                            Internal::applyStoreBarrier(inMemoryOrder);
                            __iso_volatile_store8((volatile char*) inCell, (char) inReplacement);
                            break;
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            Internal::applyStoreBarrier(inMemoryOrder);
                            __iso_volatile_store8((volatile char*) inCell, (char) inReplacement);
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            break;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #elif defined(_M_ARM)
                    switch (inMemoryOrder) {
                        case RELAXED: {
                            __iso_volatile_store8((volatile char*) inCell, (char) inReplacement);
                            break;
                        }
                        case RELEASE: {
                            Internal::applyStoreBarrier(inMemoryOrder);
                            __iso_volatile_store8((volatile char*) inCell, (char) inReplacement);
                            break;
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            Internal::applyStoreBarrier(inMemoryOrder);
                            __iso_volatile_store8((volatile char*) inCell, (char) inReplacement);
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            break;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #else
                    switch (inMemoryOrder) {
                        case RELAXED: {
                            *((volatile u8*) inCell) = inReplacement;
                            break;
                        }
                        case RELEASE: {
                            Internal::applyStoreBarrier(inMemoryOrder);
                            *((volatile u8*) inCell) = inReplacement;
                            break;
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            (void) _InterlockedExchange8((volatile char*) inCell, (char) inReplacement);
                            break;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #endif
            #else
                switch (inMemoryOrder) {
                    case RELAXED: {
                        __atomic_store_n(inCell, inReplacement, __ATOMIC_RELAXED);
                        break;
                    }
                    case RELEASE: {
                        __atomic_store_n(inCell, inReplacement, __ATOMIC_RELEASE);
                        break;
                    }
                    case SEQUENTIAL_CONSISTENT: {
                        __atomic_store_n(inCell, inReplacement, __ATOMIC_SEQ_CST);
                        break;
                    }
                    default: MACRO_ENFORCE(false);
                }
            #endif
        #else
            switch (inMemoryOrder) {
                case RELAXED: {
                    __atomic_store_n(inCell, inReplacement, __ATOMIC_RELAXED);
                    break;
                }
                case RELEASE: {
                    __atomic_store_n(inCell, inReplacement, __ATOMIC_RELEASE);
                    break;
                }
                case SEQUENTIAL_CONSISTENT: {
                    __atomic_store_n(inCell, inReplacement, __ATOMIC_SEQ_CST);
                    break;
                }
                default: MACRO_ENFORCE(false);
            }
        #endif
    }
    auto Atomic8_setret(u8* const inCell, const u8 inReplacement, const enum Atomic_MemoryOrder inMemoryOrder) -> u8 {
        MACRO_ENFORCE(inCell);

        #ifdef _WIN32
            #if defined(_MSC_VER) && !defined(__clang__)
                #if defined(_M_ARM64)
                    switch (inMemoryOrder) {
                        case RELAXED: return (u8) _InterlockedExchange8_nf((volatile char*) inCell, (char) inReplacement);
                        case ACQUIRE: return (u8) _InterlockedExchange8_acq((volatile char*) inCell, (char) inReplacement);
                        case RELEASE: return (u8) _InterlockedExchange8_rel((volatile char*) inCell, (char) inReplacement);
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return (u8) _InterlockedExchange8_acq((volatile char*) inCell, (char) inReplacement);
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            const u8 original = (u8) _InterlockedExchange8_acq((volatile char*) inCell, (char) inReplacement);
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return original;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #elif defined(_M_ARM)
                    switch (inMemoryOrder) {
                        case RELAXED: return (u8) _InterlockedExchange8_nf((volatile char*) inCell, (char) inReplacement);
                        case ACQUIRE: return (u8) _InterlockedExchange8_acq((volatile char*) inCell, (char) inReplacement);
                        case RELEASE: return (u8) _InterlockedExchange8_rel((volatile char*) inCell, (char) inReplacement);
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return (u8) _InterlockedExchange8_acq((volatile char*) inCell, (char) inReplacement);
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            const u8 original = (u8) _InterlockedExchange8_acq((volatile char*) inCell, (char) inReplacement);
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return original;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #else
                    switch (inMemoryOrder) {
                        case RELAXED: break;
                        case ACQUIRE: break;
                        case RELEASE: break;
                        case ACQUIRE_RELEASE: break;
                        case SEQUENTIAL_CONSISTENT: break;
                        default: MACRO_ENFORCE(false);
                    }

                    return (u8) _InterlockedExchange8((volatile char*) inCell, (char) inReplacement);
                #endif
            #else
                return __atomic_exchange_n(inCell, inReplacement, Internal::toNativeOrder(inMemoryOrder));
            #endif
        #else
            return __atomic_exchange_n(inCell, inReplacement, Internal::toNativeOrder(inMemoryOrder));
        #endif
    }
    auto Atomic8_tryset(u8* const inCell, const u8 inReplacement, const u8 inAssumption, const enum Atomic_MemoryOrder inMemoryOrder) -> bool {
        MACRO_ENFORCE(inCell);

        #ifdef _WIN32
            #if defined(_MSC_VER) && !defined(__clang__)
                #if defined(_M_ARM64)
                    switch (inMemoryOrder) {
                        case RELAXED: {
                            const u8 original = (u8) _InterlockedCompareExchange8_nf((volatile char*) inCell, (char) inReplacement, (char) inAssumption);
                            return original == inAssumption;
                        }
                        case ACQUIRE: {
                            const u8 original = (u8) _InterlockedCompareExchange8_acq((volatile char*) inCell, (char) inReplacement, (char) inAssumption);
                            return original == inAssumption;
                        }
                        case RELEASE: {
                            const u8 original = (u8) _InterlockedCompareExchange8_rel((volatile char*) inCell, (char) inReplacement, (char) inAssumption);
                            return original == inAssumption;
                        }
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            const u8 original = (u8) _InterlockedCompareExchange8_acq((volatile char*) inCell, (char) inReplacement, (char) inAssumption);
                            return original == inAssumption;
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            const u8 original = (u8) _InterlockedCompareExchange8_acq((volatile char*) inCell, (char) inReplacement, (char) inAssumption);
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return original == inAssumption;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #elif defined(_M_ARM)
                    switch (inMemoryOrder) {
                        case RELAXED: {
                            const u8 original = (u8) _InterlockedCompareExchange8_nf((volatile char*) inCell, (char) inReplacement, (char) inAssumption);
                            return original == inAssumption;
                        }
                        case ACQUIRE: {
                            const u8 original = (u8) _InterlockedCompareExchange8_acq((volatile char*) inCell, (char) inReplacement, (char) inAssumption);
                            return original == inAssumption;
                        }
                        case RELEASE: {
                            const u8 original = (u8) _InterlockedCompareExchange8_rel((volatile char*) inCell, (char) inReplacement, (char) inAssumption);
                            return original == inAssumption;
                        }
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            const u8 original = (u8) _InterlockedCompareExchange8_acq((volatile char*) inCell, (char) inReplacement, (char) inAssumption);
                            return original == inAssumption;
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            const u8 original = (u8) _InterlockedCompareExchange8_acq((volatile char*) inCell, (char) inReplacement, (char) inAssumption);
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return original == inAssumption;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #else
                    switch (inMemoryOrder) {
                        case RELAXED: break;
                        case ACQUIRE: break;
                        case RELEASE: break;
                        case ACQUIRE_RELEASE: break;
                        case SEQUENTIAL_CONSISTENT: break;
                        default: MACRO_ENFORCE(false);
                    }

                    const u8 original = (u8) _InterlockedCompareExchange8((volatile char*) inCell, (char) inReplacement, (char) inAssumption);
                    return original == inAssumption;
                #endif
            #else
                u8 assumption = inAssumption;
                return __atomic_compare_exchange_n(inCell, &assumption, inReplacement, false, Internal::toNativeOrder(inMemoryOrder), Internal::toNativeFailureOrder(inMemoryOrder));
            #endif
        #else
            u8 assumption = inAssumption;
            return __atomic_compare_exchange_n(inCell, &assumption, inReplacement, false, Internal::toNativeOrder(inMemoryOrder), Internal::toNativeFailureOrder(inMemoryOrder));
        #endif
    }
    auto Atomic8_trysetret(u8* const inCell, const u8 inReplacement, const u8 inAssumption, const enum Atomic_MemoryOrder inMemoryOrder) -> u8 {
        MACRO_ENFORCE(inCell);

        #ifdef _WIN32
            #if defined(_MSC_VER) && !defined(__clang__)
                #if defined(_M_ARM64)
                    switch (inMemoryOrder) {
                        case RELAXED: return (u8) _InterlockedCompareExchange8_nf((volatile char*) inCell, (char) inReplacement, (char) inAssumption);
                        case ACQUIRE: return (u8) _InterlockedCompareExchange8_acq((volatile char*) inCell, (char) inReplacement, (char) inAssumption);
                        case RELEASE: return (u8) _InterlockedCompareExchange8_rel((volatile char*) inCell, (char) inReplacement, (char) inAssumption);
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return (u8) _InterlockedCompareExchange8_acq((volatile char*) inCell, (char) inReplacement, (char) inAssumption);
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            const u8 original = (u8) _InterlockedCompareExchange8_acq((volatile char*) inCell, (char) inReplacement, (char) inAssumption);
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return original;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #elif defined(_M_ARM)
                    switch (inMemoryOrder) {
                        case RELAXED: return (u8) _InterlockedCompareExchange8_nf((volatile char*) inCell, (char) inReplacement, (char) inAssumption);
                        case ACQUIRE: return (u8) _InterlockedCompareExchange8_acq((volatile char*) inCell, (char) inReplacement, (char) inAssumption);
                        case RELEASE: return (u8) _InterlockedCompareExchange8_rel((volatile char*) inCell, (char) inReplacement, (char) inAssumption);
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return (u8) _InterlockedCompareExchange8_acq((volatile char*) inCell, (char) inReplacement, (char) inAssumption);
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            const u8 original = (u8) _InterlockedCompareExchange8_acq((volatile char*) inCell, (char) inReplacement, (char) inAssumption);
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return original;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #else
                    switch (inMemoryOrder) {
                        case RELAXED: break;
                        case ACQUIRE: break;
                        case RELEASE: break;
                        case ACQUIRE_RELEASE: break;
                        case SEQUENTIAL_CONSISTENT: break;
                        default: MACRO_ENFORCE(false);
                    }

                    return (u8) _InterlockedCompareExchange8((volatile char*) inCell, (char) inReplacement, (char) inAssumption);
                #endif
            #else
                u8 assumption = inAssumption;
                (void) __atomic_compare_exchange_n(inCell, &assumption, inReplacement, false, Internal::toNativeOrder(inMemoryOrder), Internal::toNativeFailureOrder(inMemoryOrder));
                return assumption;
            #endif
        #else
            u8 assumption = inAssumption;
            (void) __atomic_compare_exchange_n(inCell, &assumption, inReplacement, false, Internal::toNativeOrder(inMemoryOrder), Internal::toNativeFailureOrder(inMemoryOrder));
            return assumption;
        #endif
    }
    auto Atomic8_add(u8* const inCell, const u8 inDelta, const enum Atomic_MemoryOrder inMemoryOrder) -> void {
        MACRO_ENFORCE(inCell);

        #ifdef _WIN32
            #if defined(_MSC_VER) && !defined(__clang__)
                #if defined(_M_ARM64)
                    switch (inMemoryOrder) {
                        case RELAXED: {
                            (void) _InterlockedExchangeAdd8_nf((volatile char*) inCell, (char) inDelta);
                            break;
                        }
                        case ACQUIRE: {
                            (void) _InterlockedExchangeAdd8_acq((volatile char*) inCell, (char) inDelta);
                            break;
                        }
                        case RELEASE: {
                            (void) _InterlockedExchangeAdd8_rel((volatile char*) inCell, (char) inDelta);
                            break;
                        }
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            (void) _InterlockedExchangeAdd8_acq((volatile char*) inCell, (char) inDelta);
                            break;
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            (void) _InterlockedExchangeAdd8_acq((volatile char*) inCell, (char) inDelta);
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            break;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #elif defined(_M_ARM)
                    switch (inMemoryOrder) {
                        case RELAXED: {
                            (void) _InterlockedExchangeAdd8_nf((volatile char*) inCell, (char) inDelta);
                            break;
                        }
                        case ACQUIRE: {
                            (void) _InterlockedExchangeAdd8_acq((volatile char*) inCell, (char) inDelta);
                            break;
                        }
                        case RELEASE: {
                            (void) _InterlockedExchangeAdd8_rel((volatile char*) inCell, (char) inDelta);
                            break;
                        }
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            (void) _InterlockedExchangeAdd8_acq((volatile char*) inCell, (char) inDelta);
                            break;
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            (void) _InterlockedExchangeAdd8_acq((volatile char*) inCell, (char) inDelta);
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            break;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #else
                    switch (inMemoryOrder) {
                        case RELAXED: break;
                        case ACQUIRE: break;
                        case RELEASE: break;
                        case ACQUIRE_RELEASE: break;
                        case SEQUENTIAL_CONSISTENT: break;
                        default: MACRO_ENFORCE(false);
                    }

                    (void) _InterlockedExchangeAdd8((volatile char*) inCell, (char) inDelta);
                #endif
            #else
                (void) __atomic_fetch_add(inCell, inDelta, Internal::toNativeOrder(inMemoryOrder));
            #endif
        #else
            (void) __atomic_fetch_add(inCell, inDelta, Internal::toNativeOrder(inMemoryOrder));
        #endif
    }
    auto Atomic8_addret(u8* const inCell, const u8 inDelta, const enum Atomic_MemoryOrder inMemoryOrder) -> u8 {
        MACRO_ENFORCE(inCell);

        #ifdef _WIN32
            #if defined(_MSC_VER) && !defined(__clang__)
                #if defined(_M_ARM64)
                    switch (inMemoryOrder) {
                        case RELAXED: return (u8) _InterlockedExchangeAdd8_nf((volatile char*) inCell, (char) inDelta);
                        case ACQUIRE: return (u8) _InterlockedExchangeAdd8_acq((volatile char*) inCell, (char) inDelta);
                        case RELEASE: return (u8) _InterlockedExchangeAdd8_rel((volatile char*) inCell, (char) inDelta);
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return (u8) _InterlockedExchangeAdd8_acq((volatile char*) inCell, (char) inDelta);
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            const u8 original = (u8) _InterlockedExchangeAdd8_acq((volatile char*) inCell, (char) inDelta);
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return original;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #elif defined(_M_ARM)
                    switch (inMemoryOrder) {
                        case RELAXED: return (u8) _InterlockedExchangeAdd8_nf((volatile char*) inCell, (char) inDelta);
                        case ACQUIRE: return (u8) _InterlockedExchangeAdd8_acq((volatile char*) inCell, (char) inDelta);
                        case RELEASE: return (u8) _InterlockedExchangeAdd8_rel((volatile char*) inCell, (char) inDelta);
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return (u8) _InterlockedExchangeAdd8_acq((volatile char*) inCell, (char) inDelta);
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            const u8 original = (u8) _InterlockedExchangeAdd8_acq((volatile char*) inCell, (char) inDelta);
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return original;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #else
                    switch (inMemoryOrder) {
                        case RELAXED: break;
                        case ACQUIRE: break;
                        case RELEASE: break;
                        case ACQUIRE_RELEASE: break;
                        case SEQUENTIAL_CONSISTENT: break;
                        default: MACRO_ENFORCE(false);
                    }

                    return (u8) _InterlockedExchangeAdd8((volatile char*) inCell, (char) inDelta);
                #endif
            #else
                return __atomic_fetch_add(inCell, inDelta, Internal::toNativeOrder(inMemoryOrder));
            #endif
        #else
            return __atomic_fetch_add(inCell, inDelta, Internal::toNativeOrder(inMemoryOrder));
        #endif
    }
    auto Atomic8_sub(u8* const inCell, const u8 inDelta, const enum Atomic_MemoryOrder inMemoryOrder) -> void {
        MACRO_ENFORCE(inCell);

        #ifdef _WIN32
            #if defined(_MSC_VER) && !defined(__clang__)
                #if defined(_M_ARM64)
                    switch (inMemoryOrder) {
                        case RELAXED: {
                            (void) _InterlockedExchangeAdd8_nf((volatile char*) inCell, (char) (0 - inDelta));
                            break;
                        }
                        case ACQUIRE: {
                            (void) _InterlockedExchangeAdd8_acq((volatile char*) inCell, (char) (0 - inDelta));
                            break;
                        }
                        case RELEASE: {
                            (void) _InterlockedExchangeAdd8_rel((volatile char*) inCell, (char) (0 - inDelta));
                            break;
                        }
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            (void) _InterlockedExchangeAdd8_acq((volatile char*) inCell, (char) (0 - inDelta));
                            break;
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            (void) _InterlockedExchangeAdd8_acq((volatile char*) inCell, (char) (0 - inDelta));
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            break;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #elif defined(_M_ARM)
                    switch (inMemoryOrder) {
                        case RELAXED: {
                            (void) _InterlockedExchangeAdd8_nf((volatile char*) inCell, (char) (0 - inDelta));
                            break;
                        }
                        case ACQUIRE: {
                            (void) _InterlockedExchangeAdd8_acq((volatile char*) inCell, (char) (0 - inDelta));
                            break;
                        }
                        case RELEASE: {
                            (void) _InterlockedExchangeAdd8_rel((volatile char*) inCell, (char) (0 - inDelta));
                            break;
                        }
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            (void) _InterlockedExchangeAdd8_acq((volatile char*) inCell, (char) (0 - inDelta));
                            break;
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            (void) _InterlockedExchangeAdd8_acq((volatile char*) inCell, (char) (0 - inDelta));
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            break;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #else
                    switch (inMemoryOrder) {
                        case RELAXED: break;
                        case ACQUIRE: break;
                        case RELEASE: break;
                        case ACQUIRE_RELEASE: break;
                        case SEQUENTIAL_CONSISTENT: break;
                        default: MACRO_ENFORCE(false);
                    }

                    (void) _InterlockedExchangeAdd8((volatile char*) inCell, (char) (0 - inDelta));
                #endif
            #else
                (void) __atomic_fetch_sub(inCell, inDelta, Internal::toNativeOrder(inMemoryOrder));
            #endif
        #else
            (void) __atomic_fetch_sub(inCell, inDelta, Internal::toNativeOrder(inMemoryOrder));
        #endif
    }
    auto Atomic8_subret(u8* const inCell, const u8 inDelta, const enum Atomic_MemoryOrder inMemoryOrder) -> u8 {
        MACRO_ENFORCE(inCell);

        #ifdef _WIN32
            #if defined(_MSC_VER) && !defined(__clang__)
                #if defined(_M_ARM64)
                    switch (inMemoryOrder) {
                        case RELAXED: return (u8) _InterlockedExchangeAdd8_nf((volatile char*) inCell, (char) (0 - inDelta));
                        case ACQUIRE: return (u8) _InterlockedExchangeAdd8_acq((volatile char*) inCell, (char) (0 - inDelta));
                        case RELEASE: return (u8) _InterlockedExchangeAdd8_rel((volatile char*) inCell, (char) (0 - inDelta));
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return (u8) _InterlockedExchangeAdd8_acq((volatile char*) inCell, (char) (0 - inDelta));
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            const u8 original = (u8) _InterlockedExchangeAdd8_acq((volatile char*) inCell, (char) (0 - inDelta));
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return original;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #elif defined(_M_ARM)
                    switch (inMemoryOrder) {
                        case RELAXED: return (u8) _InterlockedExchangeAdd8_nf((volatile char*) inCell, (char) (0 - inDelta));
                        case ACQUIRE: return (u8) _InterlockedExchangeAdd8_acq((volatile char*) inCell, (char) (0 - inDelta));
                        case RELEASE: return (u8) _InterlockedExchangeAdd8_rel((volatile char*) inCell, (char) (0 - inDelta));
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return (u8) _InterlockedExchangeAdd8_acq((volatile char*) inCell, (char) (0 - inDelta));
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            const u8 original = (u8) _InterlockedExchangeAdd8_acq((volatile char*) inCell, (char) (0 - inDelta));
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return original;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #else
                    switch (inMemoryOrder) {
                        case RELAXED: break;
                        case ACQUIRE: break;
                        case RELEASE: break;
                        case ACQUIRE_RELEASE: break;
                        case SEQUENTIAL_CONSISTENT: break;
                        default: MACRO_ENFORCE(false);
                    }

                    return (u8) _InterlockedExchangeAdd8((volatile char*) inCell, (char) (0 - inDelta));
                #endif
            #else
                return __atomic_fetch_sub(inCell, inDelta, Internal::toNativeOrder(inMemoryOrder));
            #endif
        #else
            return __atomic_fetch_sub(inCell, inDelta, Internal::toNativeOrder(inMemoryOrder));
        #endif
    }
    auto Atomic8_and(u8* const inCell, const u8 inMask, const enum Atomic_MemoryOrder inMemoryOrder) -> void {
        MACRO_ENFORCE(inCell);

        #ifdef _WIN32
            #if defined(_MSC_VER) && !defined(__clang__)
                #if defined(_M_ARM64)
                    switch (inMemoryOrder) {
                        case RELAXED: {
                            (void) _InterlockedAnd8_nf((volatile char*) inCell, (char) inMask);
                            break;
                        }
                        case ACQUIRE: {
                            (void) _InterlockedAnd8_acq((volatile char*) inCell, (char) inMask);
                            break;
                        }
                        case RELEASE: {
                            (void) _InterlockedAnd8_rel((volatile char*) inCell, (char) inMask);
                            break;
                        }
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            (void) _InterlockedAnd8_acq((volatile char*) inCell, (char) inMask);
                            break;
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            (void) _InterlockedAnd8_acq((volatile char*) inCell, (char) inMask);
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            break;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #elif defined(_M_ARM)
                    switch (inMemoryOrder) {
                        case RELAXED: {
                            (void) _InterlockedAnd8_nf((volatile char*) inCell, (char) inMask);
                            break;
                        }
                        case ACQUIRE: {
                            (void) _InterlockedAnd8_acq((volatile char*) inCell, (char) inMask);
                            break;
                        }
                        case RELEASE: {
                            (void) _InterlockedAnd8_rel((volatile char*) inCell, (char) inMask);
                            break;
                        }
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            (void) _InterlockedAnd8_acq((volatile char*) inCell, (char) inMask);
                            break;
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            (void) _InterlockedAnd8_acq((volatile char*) inCell, (char) inMask);
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            break;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #else
                    switch (inMemoryOrder) {
                        case RELAXED: break;
                        case ACQUIRE: break;
                        case RELEASE: break;
                        case ACQUIRE_RELEASE: break;
                        case SEQUENTIAL_CONSISTENT: break;
                        default: MACRO_ENFORCE(false);
                    }

                    (void) _InterlockedAnd8((volatile char*) inCell, (char) inMask);
                #endif
            #else
                (void) __atomic_fetch_and(inCell, inMask, Internal::toNativeOrder(inMemoryOrder));
            #endif
        #else
            (void) __atomic_fetch_and(inCell, inMask, Internal::toNativeOrder(inMemoryOrder));
        #endif
    }
    auto Atomic8_andret(u8* const inCell, const u8 inMask, const enum Atomic_MemoryOrder inMemoryOrder) -> u8 {
        MACRO_ENFORCE(inCell);

        #ifdef _WIN32
            #if defined(_MSC_VER) && !defined(__clang__)
                #if defined(_M_ARM64)
                    switch (inMemoryOrder) {
                        case RELAXED: return (u8) _InterlockedAnd8_nf((volatile char*) inCell, (char) inMask);
                        case ACQUIRE: return (u8) _InterlockedAnd8_acq((volatile char*) inCell, (char) inMask);
                        case RELEASE: return (u8) _InterlockedAnd8_rel((volatile char*) inCell, (char) inMask);
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return (u8) _InterlockedAnd8_acq((volatile char*) inCell, (char) inMask);
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            const u8 original = (u8) _InterlockedAnd8_acq((volatile char*) inCell, (char) inMask);
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return original;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #elif defined(_M_ARM)
                    switch (inMemoryOrder) {
                        case RELAXED: return (u8) _InterlockedAnd8_nf((volatile char*) inCell, (char) inMask);
                        case ACQUIRE: return (u8) _InterlockedAnd8_acq((volatile char*) inCell, (char) inMask);
                        case RELEASE: return (u8) _InterlockedAnd8_rel((volatile char*) inCell, (char) inMask);
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return (u8) _InterlockedAnd8_acq((volatile char*) inCell, (char) inMask);
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            const u8 original = (u8) _InterlockedAnd8_acq((volatile char*) inCell, (char) inMask);
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return original;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #else
                    switch (inMemoryOrder) {
                        case RELAXED: break;
                        case ACQUIRE: break;
                        case RELEASE: break;
                        case ACQUIRE_RELEASE: break;
                        case SEQUENTIAL_CONSISTENT: break;
                        default: MACRO_ENFORCE(false);
                    }

                    return (u8) _InterlockedAnd8((volatile char*) inCell, (char) inMask);
                #endif
            #else
                return __atomic_fetch_and(inCell, inMask, Internal::toNativeOrder(inMemoryOrder));
            #endif
        #else
            return __atomic_fetch_and(inCell, inMask, Internal::toNativeOrder(inMemoryOrder));
        #endif
    }
    auto Atomic8_or(u8* const inCell, const u8 inMask, const enum Atomic_MemoryOrder inMemoryOrder) -> void {
        MACRO_ENFORCE(inCell);

        #ifdef _WIN32
            #if defined(_MSC_VER) && !defined(__clang__)
                #if defined(_M_ARM64)
                    switch (inMemoryOrder) {
                        case RELAXED: {
                            (void) _InterlockedOr8_nf((volatile char*) inCell, (char) inMask);
                            break;
                        }
                        case ACQUIRE: {
                            (void) _InterlockedOr8_acq((volatile char*) inCell, (char) inMask);
                            break;
                        }
                        case RELEASE: {
                            (void) _InterlockedOr8_rel((volatile char*) inCell, (char) inMask);
                            break;
                        }
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            (void) _InterlockedOr8_acq((volatile char*) inCell, (char) inMask);
                            break;
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            (void) _InterlockedOr8_acq((volatile char*) inCell, (char) inMask);
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            break;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #elif defined(_M_ARM)
                    switch (inMemoryOrder) {
                        case RELAXED: {
                            (void) _InterlockedOr8_nf((volatile char*) inCell, (char) inMask);
                            break;
                        }
                        case ACQUIRE: {
                            (void) _InterlockedOr8_acq((volatile char*) inCell, (char) inMask);
                            break;
                        }
                        case RELEASE: {
                            (void) _InterlockedOr8_rel((volatile char*) inCell, (char) inMask);
                            break;
                        }
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            (void) _InterlockedOr8_acq((volatile char*) inCell, (char) inMask);
                            break;
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            (void) _InterlockedOr8_acq((volatile char*) inCell, (char) inMask);
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            break;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #else
                    switch (inMemoryOrder) {
                        case RELAXED: break;
                        case ACQUIRE: break;
                        case RELEASE: break;
                        case ACQUIRE_RELEASE: break;
                        case SEQUENTIAL_CONSISTENT: break;
                        default: MACRO_ENFORCE(false);
                    }

                    (void) _InterlockedOr8((volatile char*) inCell, (char) inMask);
                #endif
            #else
                (void) __atomic_fetch_or(inCell, inMask, Internal::toNativeOrder(inMemoryOrder));
            #endif
        #else
            (void) __atomic_fetch_or(inCell, inMask, Internal::toNativeOrder(inMemoryOrder));
        #endif
    }
    auto Atomic8_orret(u8* const inCell, const u8 inMask, const enum Atomic_MemoryOrder inMemoryOrder) -> u8 {
        MACRO_ENFORCE(inCell);

        #ifdef _WIN32
            #if defined(_MSC_VER) && !defined(__clang__)
                #if defined(_M_ARM64)
                    switch (inMemoryOrder) {
                        case RELAXED: return (u8) _InterlockedOr8_nf((volatile char*) inCell, (char) inMask);
                        case ACQUIRE: return (u8) _InterlockedOr8_acq((volatile char*) inCell, (char) inMask);
                        case RELEASE: return (u8) _InterlockedOr8_rel((volatile char*) inCell, (char) inMask);
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return (u8) _InterlockedOr8_acq((volatile char*) inCell, (char) inMask);
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            const u8 original = (u8) _InterlockedOr8_acq((volatile char*) inCell, (char) inMask);
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return original;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #elif defined(_M_ARM)
                    switch (inMemoryOrder) {
                        case RELAXED: return (u8) _InterlockedOr8_nf((volatile char*) inCell, (char) inMask);
                        case ACQUIRE: return (u8) _InterlockedOr8_acq((volatile char*) inCell, (char) inMask);
                        case RELEASE: return (u8) _InterlockedOr8_rel((volatile char*) inCell, (char) inMask);
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return (u8) _InterlockedOr8_acq((volatile char*) inCell, (char) inMask);
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            const u8 original = (u8) _InterlockedOr8_acq((volatile char*) inCell, (char) inMask);
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return original;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #else
                    switch (inMemoryOrder) {
                        case RELAXED: break;
                        case ACQUIRE: break;
                        case RELEASE: break;
                        case ACQUIRE_RELEASE: break;
                        case SEQUENTIAL_CONSISTENT: break;
                        default: MACRO_ENFORCE(false);
                    }

                    return (u8) _InterlockedOr8((volatile char*) inCell, (char) inMask);
                #endif
            #else
                return __atomic_fetch_or(inCell, inMask, Internal::toNativeOrder(inMemoryOrder));
            #endif
        #else
            return __atomic_fetch_or(inCell, inMask, Internal::toNativeOrder(inMemoryOrder));
        #endif
    }
    auto Atomic8_xor(u8* const inCell, const u8 inMask, const enum Atomic_MemoryOrder inMemoryOrder) -> void {
        MACRO_ENFORCE(inCell);

        #ifdef _WIN32
            #if defined(_MSC_VER) && !defined(__clang__)
                #if defined(_M_ARM64)
                    switch (inMemoryOrder) {
                        case RELAXED: {
                            (void) _InterlockedXor8_nf((volatile char*) inCell, (char) inMask);
                            break;
                        }
                        case ACQUIRE: {
                            (void) _InterlockedXor8_acq((volatile char*) inCell, (char) inMask);
                            break;
                        }
                        case RELEASE: {
                            (void) _InterlockedXor8_rel((volatile char*) inCell, (char) inMask);
                            break;
                        }
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            (void) _InterlockedXor8_acq((volatile char*) inCell, (char) inMask);
                            break;
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            (void) _InterlockedXor8_acq((volatile char*) inCell, (char) inMask);
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            break;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #elif defined(_M_ARM)
                    switch (inMemoryOrder) {
                        case RELAXED: {
                            (void) _InterlockedXor8_nf((volatile char*) inCell, (char) inMask);
                            break;
                        }
                        case ACQUIRE: {
                            (void) _InterlockedXor8_acq((volatile char*) inCell, (char) inMask);
                            break;
                        }
                        case RELEASE: {
                            (void) _InterlockedXor8_rel((volatile char*) inCell, (char) inMask);
                            break;
                        }
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            (void) _InterlockedXor8_acq((volatile char*) inCell, (char) inMask);
                            break;
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            (void) _InterlockedXor8_acq((volatile char*) inCell, (char) inMask);
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            break;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #else
                    switch (inMemoryOrder) {
                        case RELAXED: break;
                        case ACQUIRE: break;
                        case RELEASE: break;
                        case ACQUIRE_RELEASE: break;
                        case SEQUENTIAL_CONSISTENT: break;
                        default: MACRO_ENFORCE(false);
                    }

                    (void) _InterlockedXor8((volatile char*) inCell, (char) inMask);
                #endif
            #else
                (void) __atomic_fetch_xor(inCell, inMask, Internal::toNativeOrder(inMemoryOrder));
            #endif
        #else
            (void) __atomic_fetch_xor(inCell, inMask, Internal::toNativeOrder(inMemoryOrder));
        #endif
    }
    auto Atomic8_xorret(u8* const inCell, const u8 inMask, const enum Atomic_MemoryOrder inMemoryOrder) -> u8 {
        MACRO_ENFORCE(inCell);

        #ifdef _WIN32
            #if defined(_MSC_VER) && !defined(__clang__)
                #if defined(_M_ARM64)
                    switch (inMemoryOrder) {
                        case RELAXED: return (u8) _InterlockedXor8_nf((volatile char*) inCell, (char) inMask);
                        case ACQUIRE: return (u8) _InterlockedXor8_acq((volatile char*) inCell, (char) inMask);
                        case RELEASE: return (u8) _InterlockedXor8_rel((volatile char*) inCell, (char) inMask);
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return (u8) _InterlockedXor8_acq((volatile char*) inCell, (char) inMask);
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            const u8 original = (u8) _InterlockedXor8_acq((volatile char*) inCell, (char) inMask);
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return original;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #elif defined(_M_ARM)
                    switch (inMemoryOrder) {
                        case RELAXED: return (u8) _InterlockedXor8_nf((volatile char*) inCell, (char) inMask);
                        case ACQUIRE: return (u8) _InterlockedXor8_acq((volatile char*) inCell, (char) inMask);
                        case RELEASE: return (u8) _InterlockedXor8_rel((volatile char*) inCell, (char) inMask);
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return (u8) _InterlockedXor8_acq((volatile char*) inCell, (char) inMask);
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            const u8 original = (u8) _InterlockedXor8_acq((volatile char*) inCell, (char) inMask);
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return original;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #else
                    switch (inMemoryOrder) {
                        case RELAXED: break;
                        case ACQUIRE: break;
                        case RELEASE: break;
                        case ACQUIRE_RELEASE: break;
                        case SEQUENTIAL_CONSISTENT: break;
                        default: MACRO_ENFORCE(false);
                    }

                    return (u8) _InterlockedXor8((volatile char*) inCell, (char) inMask);
                #endif
            #else
                return __atomic_fetch_xor(inCell, inMask, Internal::toNativeOrder(inMemoryOrder));
            #endif
        #else
            return __atomic_fetch_xor(inCell, inMask, Internal::toNativeOrder(inMemoryOrder));
        #endif
    }

    auto Atomic16_get(const u16* const inCell, const enum Atomic_MemoryOrder inMemoryOrder) -> u16 {
        MACRO_ENFORCE(inCell);

        #ifdef _WIN32
            #if defined(_MSC_VER) && !defined(__clang__)
                #if defined(_M_ARM64) || defined(_M_ARM)
                    const u16 value = (u16) __iso_volatile_load16((const volatile short*) inCell);
                    Internal::applyLoadBarrier(inMemoryOrder);
                    return value;
                #else
                    const u16 value = *((const volatile u16*) inCell);
                    Internal::applyLoadBarrier(inMemoryOrder);
                    return value;
                #endif
            #else
                switch (inMemoryOrder) {
                    case RELAXED: return __atomic_load_n(inCell, __ATOMIC_RELAXED);
                    case ACQUIRE: return __atomic_load_n(inCell, __ATOMIC_ACQUIRE);
                    case SEQUENTIAL_CONSISTENT: return __atomic_load_n(inCell, __ATOMIC_SEQ_CST);
                    default: MACRO_ENFORCE(false);
                }
            #endif
        #else
            switch (inMemoryOrder) {
                case RELAXED: return __atomic_load_n(inCell, __ATOMIC_RELAXED);
                case ACQUIRE: return __atomic_load_n(inCell, __ATOMIC_ACQUIRE);
                case SEQUENTIAL_CONSISTENT: return __atomic_load_n(inCell, __ATOMIC_SEQ_CST);
                default: MACRO_ENFORCE(false);
            }
        #endif
    }
    auto Atomic16_set(u16* const inCell, const u16 inReplacement, const enum Atomic_MemoryOrder inMemoryOrder) -> void {
        MACRO_ENFORCE(inCell);

        #ifdef _WIN32
            #if defined(_MSC_VER) && !defined(__clang__)
                #if defined(_M_ARM64)
                    switch (inMemoryOrder) {
                        case RELAXED: {
                            __iso_volatile_store16((volatile short*) inCell, (short) inReplacement);
                            break;
                        }
                        case RELEASE: {
                            Internal::applyStoreBarrier(inMemoryOrder);
                            __iso_volatile_store16((volatile short*) inCell, (short) inReplacement);
                            break;
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            Internal::applyStoreBarrier(inMemoryOrder);
                            __iso_volatile_store16((volatile short*) inCell, (short) inReplacement);
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            break;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #elif defined(_M_ARM)
                    switch (inMemoryOrder) {
                        case RELAXED: {
                            __iso_volatile_store16((volatile short*) inCell, (short) inReplacement);
                            break;
                        }
                        case RELEASE: {
                            Internal::applyStoreBarrier(inMemoryOrder);
                            __iso_volatile_store16((volatile short*) inCell, (short) inReplacement);
                            break;
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            Internal::applyStoreBarrier(inMemoryOrder);
                            __iso_volatile_store16((volatile short*) inCell, (short) inReplacement);
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            break;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #else
                    switch (inMemoryOrder) {
                        case RELAXED: {
                            *((volatile u16*) inCell) = inReplacement;
                            break;
                        }
                        case RELEASE: {
                            Internal::applyStoreBarrier(inMemoryOrder);
                            *((volatile u16*) inCell) = inReplacement;
                            break;
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            (void) _InterlockedExchange16((volatile short*) inCell, (short) inReplacement);
                            break;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #endif
            #else
                switch (inMemoryOrder) {
                    case RELAXED: {
                        __atomic_store_n(inCell, inReplacement, __ATOMIC_RELAXED);
                        break;
                    }
                    case RELEASE: {
                        __atomic_store_n(inCell, inReplacement, __ATOMIC_RELEASE);
                        break;
                    }
                    case SEQUENTIAL_CONSISTENT: {
                        __atomic_store_n(inCell, inReplacement, __ATOMIC_SEQ_CST);
                        break;
                    }
                    default: MACRO_ENFORCE(false);
                }
            #endif
        #else
            switch (inMemoryOrder) {
                case RELAXED: {
                    __atomic_store_n(inCell, inReplacement, __ATOMIC_RELAXED);
                    break;
                }
                case RELEASE: {
                    __atomic_store_n(inCell, inReplacement, __ATOMIC_RELEASE);
                    break;
                }
                case SEQUENTIAL_CONSISTENT: {
                    __atomic_store_n(inCell, inReplacement, __ATOMIC_SEQ_CST);
                    break;
                }
                default: MACRO_ENFORCE(false);
            }
        #endif
    }
    auto Atomic16_setret(u16* const inCell, const u16 inReplacement, const enum Atomic_MemoryOrder inMemoryOrder) -> u16 {
        MACRO_ENFORCE(inCell);

        #ifdef _WIN32
            #if defined(_MSC_VER) && !defined(__clang__)
                #if defined(_M_ARM64)
                    switch (inMemoryOrder) {
                        case RELAXED: return (u16) _InterlockedExchange16_nf((volatile short*) inCell, (short) inReplacement);
                        case ACQUIRE: return (u16) _InterlockedExchange16_acq((volatile short*) inCell, (short) inReplacement);
                        case RELEASE: return (u16) _InterlockedExchange16_rel((volatile short*) inCell, (short) inReplacement);
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return (u16) _InterlockedExchange16_acq((volatile short*) inCell, (short) inReplacement);
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            const u16 original = (u16) _InterlockedExchange16_acq((volatile short*) inCell, (short) inReplacement);
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return original;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #elif defined(_M_ARM)
                    switch (inMemoryOrder) {
                        case RELAXED: return (u16) _InterlockedExchange16_nf((volatile short*) inCell, (short) inReplacement);
                        case ACQUIRE: return (u16) _InterlockedExchange16_acq((volatile short*) inCell, (short) inReplacement);
                        case RELEASE: return (u16) _InterlockedExchange16_rel((volatile short*) inCell, (short) inReplacement);
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return (u16) _InterlockedExchange16_acq((volatile short*) inCell, (short) inReplacement);
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            const u16 original = (u16) _InterlockedExchange16_acq((volatile short*) inCell, (short) inReplacement);
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return original;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #else
                    switch (inMemoryOrder) {
                        case RELAXED: break;
                        case ACQUIRE: break;
                        case RELEASE: break;
                        case ACQUIRE_RELEASE: break;
                        case SEQUENTIAL_CONSISTENT: break;
                        default: MACRO_ENFORCE(false);
                    }

                    return (u16) _InterlockedExchange16((volatile short*) inCell, (short) inReplacement);
                #endif
            #else
                return __atomic_exchange_n(inCell, inReplacement, Internal::toNativeOrder(inMemoryOrder));
            #endif
        #else
            return __atomic_exchange_n(inCell, inReplacement, Internal::toNativeOrder(inMemoryOrder));
        #endif
    }
    auto Atomic16_tryset(u16* const inCell, const u16 inReplacement, const u16 inAssumption, const enum Atomic_MemoryOrder inMemoryOrder) -> bool {
        MACRO_ENFORCE(inCell);

        #ifdef _WIN32
            #if defined(_MSC_VER) && !defined(__clang__)
                #if defined(_M_ARM64)
                    switch (inMemoryOrder) {
                        case RELAXED: {
                            const u16 original = (u16) _InterlockedCompareExchange16_nf((volatile short*) inCell, (short) inReplacement, (short) inAssumption);
                            return original == inAssumption;
                        }
                        case ACQUIRE: {
                            const u16 original = (u16) _InterlockedCompareExchange16_acq((volatile short*) inCell, (short) inReplacement, (short) inAssumption);
                            return original == inAssumption;
                        }
                        case RELEASE: {
                            const u16 original = (u16) _InterlockedCompareExchange16_rel((volatile short*) inCell, (short) inReplacement, (short) inAssumption);
                            return original == inAssumption;
                        }
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            const u16 original = (u16) _InterlockedCompareExchange16_acq((volatile short*) inCell, (short) inReplacement, (short) inAssumption);
                            return original == inAssumption;
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            const u16 original = (u16) _InterlockedCompareExchange16_acq((volatile short*) inCell, (short) inReplacement, (short) inAssumption);
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return original == inAssumption;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #elif defined(_M_ARM)
                    switch (inMemoryOrder) {
                        case RELAXED: {
                            const u16 original = (u16) _InterlockedCompareExchange16_nf((volatile short*) inCell, (short) inReplacement, (short) inAssumption);
                            return original == inAssumption;
                        }
                        case ACQUIRE: {
                            const u16 original = (u16) _InterlockedCompareExchange16_acq((volatile short*) inCell, (short) inReplacement, (short) inAssumption);
                            return original == inAssumption;
                        }
                        case RELEASE: {
                            const u16 original = (u16) _InterlockedCompareExchange16_rel((volatile short*) inCell, (short) inReplacement, (short) inAssumption);
                            return original == inAssumption;
                        }
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            const u16 original = (u16) _InterlockedCompareExchange16_acq((volatile short*) inCell, (short) inReplacement, (short) inAssumption);
                            return original == inAssumption;
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            const u16 original = (u16) _InterlockedCompareExchange16_acq((volatile short*) inCell, (short) inReplacement, (short) inAssumption);
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return original == inAssumption;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #else
                    switch (inMemoryOrder) {
                        case RELAXED: break;
                        case ACQUIRE: break;
                        case RELEASE: break;
                        case ACQUIRE_RELEASE: break;
                        case SEQUENTIAL_CONSISTENT: break;
                        default: MACRO_ENFORCE(false);
                    }

                    const u16 original = (u16) _InterlockedCompareExchange16((volatile short*) inCell, (short) inReplacement, (short) inAssumption);
                    return original == inAssumption;
                #endif
            #else
                u16 assumption = inAssumption;
                return __atomic_compare_exchange_n(inCell, &assumption, inReplacement, false, Internal::toNativeOrder(inMemoryOrder), Internal::toNativeFailureOrder(inMemoryOrder));
            #endif
        #else
            u16 assumption = inAssumption;
            return __atomic_compare_exchange_n(inCell, &assumption, inReplacement, false, Internal::toNativeOrder(inMemoryOrder), Internal::toNativeFailureOrder(inMemoryOrder));
        #endif
    }
    auto Atomic16_trysetret(u16* const inCell, const u16 inReplacement, const u16 inAssumption, const enum Atomic_MemoryOrder inMemoryOrder) -> u16 {
        MACRO_ENFORCE(inCell);

        #ifdef _WIN32
            #if defined(_MSC_VER) && !defined(__clang__)
                #if defined(_M_ARM64)
                    switch (inMemoryOrder) {
                        case RELAXED: return (u16) _InterlockedCompareExchange16_nf((volatile short*) inCell, (short) inReplacement, (short) inAssumption);
                        case ACQUIRE: return (u16) _InterlockedCompareExchange16_acq((volatile short*) inCell, (short) inReplacement, (short) inAssumption);
                        case RELEASE: return (u16) _InterlockedCompareExchange16_rel((volatile short*) inCell, (short) inReplacement, (short) inAssumption);
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return (u16) _InterlockedCompareExchange16_acq((volatile short*) inCell, (short) inReplacement, (short) inAssumption);
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            const u16 original = (u16) _InterlockedCompareExchange16_acq((volatile short*) inCell, (short) inReplacement, (short) inAssumption);
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return original;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #elif defined(_M_ARM)
                    switch (inMemoryOrder) {
                        case RELAXED: return (u16) _InterlockedCompareExchange16_nf((volatile short*) inCell, (short) inReplacement, (short) inAssumption);
                        case ACQUIRE: return (u16) _InterlockedCompareExchange16_acq((volatile short*) inCell, (short) inReplacement, (short) inAssumption);
                        case RELEASE: return (u16) _InterlockedCompareExchange16_rel((volatile short*) inCell, (short) inReplacement, (short) inAssumption);
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return (u16) _InterlockedCompareExchange16_acq((volatile short*) inCell, (short) inReplacement, (short) inAssumption);
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            const u16 original = (u16) _InterlockedCompareExchange16_acq((volatile short*) inCell, (short) inReplacement, (short) inAssumption);
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return original;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #else
                    switch (inMemoryOrder) {
                        case RELAXED: break;
                        case ACQUIRE: break;
                        case RELEASE: break;
                        case ACQUIRE_RELEASE: break;
                        case SEQUENTIAL_CONSISTENT: break;
                        default: MACRO_ENFORCE(false);
                    }

                    return (u16) _InterlockedCompareExchange16((volatile short*) inCell, (short) inReplacement, (short) inAssumption);
                #endif
            #else
                u16 assumption = inAssumption;
                (void) __atomic_compare_exchange_n(inCell, &assumption, inReplacement, false, Internal::toNativeOrder(inMemoryOrder), Internal::toNativeFailureOrder(inMemoryOrder));
                return assumption;
            #endif
        #else
            u16 assumption = inAssumption;
            (void) __atomic_compare_exchange_n(inCell, &assumption, inReplacement, false, Internal::toNativeOrder(inMemoryOrder), Internal::toNativeFailureOrder(inMemoryOrder));
            return assumption;
        #endif
    }
    auto Atomic16_add(u16* const inCell, const u16 inDelta, const enum Atomic_MemoryOrder inMemoryOrder) -> void {
        MACRO_ENFORCE(inCell);

        #ifdef _WIN32
            #if defined(_MSC_VER) && !defined(__clang__)
                #if defined(_M_ARM64)
                    switch (inMemoryOrder) {
                        case RELAXED: {
                            (void) _InterlockedExchangeAdd16_nf((volatile short*) inCell, (short) inDelta);
                            break;
                        }
                        case ACQUIRE: {
                            (void) _InterlockedExchangeAdd16_acq((volatile short*) inCell, (short) inDelta);
                            break;
                        }
                        case RELEASE: {
                            (void) _InterlockedExchangeAdd16_rel((volatile short*) inCell, (short) inDelta);
                            break;
                        }
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            (void) _InterlockedExchangeAdd16_acq((volatile short*) inCell, (short) inDelta);
                            break;
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            (void) _InterlockedExchangeAdd16_acq((volatile short*) inCell, (short) inDelta);
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            break;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #elif defined(_M_ARM)
                    switch (inMemoryOrder) {
                        case RELAXED: {
                            (void) _InterlockedExchangeAdd16_nf((volatile short*) inCell, (short) inDelta);
                            break;
                        }
                        case ACQUIRE: {
                            (void) _InterlockedExchangeAdd16_acq((volatile short*) inCell, (short) inDelta);
                            break;
                        }
                        case RELEASE: {
                            (void) _InterlockedExchangeAdd16_rel((volatile short*) inCell, (short) inDelta);
                            break;
                        }
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            (void) _InterlockedExchangeAdd16_acq((volatile short*) inCell, (short) inDelta);
                            break;
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            (void) _InterlockedExchangeAdd16_acq((volatile short*) inCell, (short) inDelta);
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            break;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #else
                    switch (inMemoryOrder) {
                        case RELAXED: break;
                        case ACQUIRE: break;
                        case RELEASE: break;
                        case ACQUIRE_RELEASE: break;
                        case SEQUENTIAL_CONSISTENT: break;
                        default: MACRO_ENFORCE(false);
                    }

                    (void) _InterlockedExchangeAdd16((volatile short*) inCell, (short) inDelta);
                #endif
            #else
                (void) __atomic_fetch_add(inCell, inDelta, Internal::toNativeOrder(inMemoryOrder));
            #endif
        #else
            (void) __atomic_fetch_add(inCell, inDelta, Internal::toNativeOrder(inMemoryOrder));
        #endif
    }
    auto Atomic16_addret(u16* const inCell, const u16 inDelta, const enum Atomic_MemoryOrder inMemoryOrder) -> u16 {
        MACRO_ENFORCE(inCell);

        #ifdef _WIN32
            #if defined(_MSC_VER) && !defined(__clang__)
                #if defined(_M_ARM64)
                    switch (inMemoryOrder) {
                        case RELAXED: return (u16) _InterlockedExchangeAdd16_nf((volatile short*) inCell, (short) inDelta);
                        case ACQUIRE: return (u16) _InterlockedExchangeAdd16_acq((volatile short*) inCell, (short) inDelta);
                        case RELEASE: return (u16) _InterlockedExchangeAdd16_rel((volatile short*) inCell, (short) inDelta);
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return (u16) _InterlockedExchangeAdd16_acq((volatile short*) inCell, (short) inDelta);
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            const u16 original = (u16) _InterlockedExchangeAdd16_acq((volatile short*) inCell, (short) inDelta);
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return original;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #elif defined(_M_ARM)
                    switch (inMemoryOrder) {
                        case RELAXED: return (u16) _InterlockedExchangeAdd16_nf((volatile short*) inCell, (short) inDelta);
                        case ACQUIRE: return (u16) _InterlockedExchangeAdd16_acq((volatile short*) inCell, (short) inDelta);
                        case RELEASE: return (u16) _InterlockedExchangeAdd16_rel((volatile short*) inCell, (short) inDelta);
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return (u16) _InterlockedExchangeAdd16_acq((volatile short*) inCell, (short) inDelta);
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            const u16 original = (u16) _InterlockedExchangeAdd16_acq((volatile short*) inCell, (short) inDelta);
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return original;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #else
                    switch (inMemoryOrder) {
                        case RELAXED: break;
                        case ACQUIRE: break;
                        case RELEASE: break;
                        case ACQUIRE_RELEASE: break;
                        case SEQUENTIAL_CONSISTENT: break;
                        default: MACRO_ENFORCE(false);
                    }

                    return (u16) _InterlockedExchangeAdd16((volatile short*) inCell, (short) inDelta);
                #endif
            #else
                return __atomic_fetch_add(inCell, inDelta, Internal::toNativeOrder(inMemoryOrder));
            #endif
        #else
            return __atomic_fetch_add(inCell, inDelta, Internal::toNativeOrder(inMemoryOrder));
        #endif
    }
    auto Atomic16_sub(u16* const inCell, const u16 inDelta, const enum Atomic_MemoryOrder inMemoryOrder) -> void {
        MACRO_ENFORCE(inCell);

        #ifdef _WIN32
            #if defined(_MSC_VER) && !defined(__clang__)
                #if defined(_M_ARM64)
                    switch (inMemoryOrder) {
                        case RELAXED: {
                            (void) _InterlockedExchangeAdd16_nf((volatile short*) inCell, (short) (0 - inDelta));
                            break;
                        }
                        case ACQUIRE: {
                            (void) _InterlockedExchangeAdd16_acq((volatile short*) inCell, (short) (0 - inDelta));
                            break;
                        }
                        case RELEASE: {
                            (void) _InterlockedExchangeAdd16_rel((volatile short*) inCell, (short) (0 - inDelta));
                            break;
                        }
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            (void) _InterlockedExchangeAdd16_acq((volatile short*) inCell, (short) (0 - inDelta));
                            break;
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            (void) _InterlockedExchangeAdd16_acq((volatile short*) inCell, (short) (0 - inDelta));
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            break;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #elif defined(_M_ARM)
                    switch (inMemoryOrder) {
                        case RELAXED: {
                            (void) _InterlockedExchangeAdd16_nf((volatile short*) inCell, (short) (0 - inDelta));
                            break;
                        }
                        case ACQUIRE: {
                            (void) _InterlockedExchangeAdd16_acq((volatile short*) inCell, (short) (0 - inDelta));
                            break;
                        }
                        case RELEASE: {
                            (void) _InterlockedExchangeAdd16_rel((volatile short*) inCell, (short) (0 - inDelta));
                            break;
                        }
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            (void) _InterlockedExchangeAdd16_acq((volatile short*) inCell, (short) (0 - inDelta));
                            break;
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            (void) _InterlockedExchangeAdd16_acq((volatile short*) inCell, (short) (0 - inDelta));
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            break;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #else
                    switch (inMemoryOrder) {
                        case RELAXED: break;
                        case ACQUIRE: break;
                        case RELEASE: break;
                        case ACQUIRE_RELEASE: break;
                        case SEQUENTIAL_CONSISTENT: break;
                        default: MACRO_ENFORCE(false);
                    }

                    (void) _InterlockedExchangeAdd16((volatile short*) inCell, (short) (0 - inDelta));
                #endif
            #else
                (void) __atomic_fetch_sub(inCell, inDelta, Internal::toNativeOrder(inMemoryOrder));
            #endif
        #else
            (void) __atomic_fetch_sub(inCell, inDelta, Internal::toNativeOrder(inMemoryOrder));
        #endif
    }
    auto Atomic16_subret(u16* const inCell, const u16 inDelta, const enum Atomic_MemoryOrder inMemoryOrder) -> u16 {
        MACRO_ENFORCE(inCell);

        #ifdef _WIN32
            #if defined(_MSC_VER) && !defined(__clang__)
                #if defined(_M_ARM64)
                    switch (inMemoryOrder) {
                        case RELAXED: return (u16) _InterlockedExchangeAdd16_nf((volatile short*) inCell, (short) (0 - inDelta));
                        case ACQUIRE: return (u16) _InterlockedExchangeAdd16_acq((volatile short*) inCell, (short) (0 - inDelta));
                        case RELEASE: return (u16) _InterlockedExchangeAdd16_rel((volatile short*) inCell, (short) (0 - inDelta));
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return (u16) _InterlockedExchangeAdd16_acq((volatile short*) inCell, (short) (0 - inDelta));
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            const u16 original = (u16) _InterlockedExchangeAdd16_acq((volatile short*) inCell, (short) (0 - inDelta));
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return original;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #elif defined(_M_ARM)
                    switch (inMemoryOrder) {
                        case RELAXED: return (u16) _InterlockedExchangeAdd16_nf((volatile short*) inCell, (short) (0 - inDelta));
                        case ACQUIRE: return (u16) _InterlockedExchangeAdd16_acq((volatile short*) inCell, (short) (0 - inDelta));
                        case RELEASE: return (u16) _InterlockedExchangeAdd16_rel((volatile short*) inCell, (short) (0 - inDelta));
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return (u16) _InterlockedExchangeAdd16_acq((volatile short*) inCell, (short) (0 - inDelta));
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            const u16 original = (u16) _InterlockedExchangeAdd16_acq((volatile short*) inCell, (short) (0 - inDelta));
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return original;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #else
                    switch (inMemoryOrder) {
                        case RELAXED: break;
                        case ACQUIRE: break;
                        case RELEASE: break;
                        case ACQUIRE_RELEASE: break;
                        case SEQUENTIAL_CONSISTENT: break;
                        default: MACRO_ENFORCE(false);
                    }

                    return (u16) _InterlockedExchangeAdd16((volatile short*) inCell, (short) (0 - inDelta));
                #endif
            #else
                return __atomic_fetch_sub(inCell, inDelta, Internal::toNativeOrder(inMemoryOrder));
            #endif
        #else
            return __atomic_fetch_sub(inCell, inDelta, Internal::toNativeOrder(inMemoryOrder));
        #endif
    }
    auto Atomic16_and(u16* const inCell, const u16 inMask, const enum Atomic_MemoryOrder inMemoryOrder) -> void {
        MACRO_ENFORCE(inCell);

        #ifdef _WIN32
            #if defined(_MSC_VER) && !defined(__clang__)
                #if defined(_M_ARM64)
                    switch (inMemoryOrder) {
                        case RELAXED: {
                            (void) _InterlockedAnd16_nf((volatile short*) inCell, (short) inMask);
                            break;
                        }
                        case ACQUIRE: {
                            (void) _InterlockedAnd16_acq((volatile short*) inCell, (short) inMask);
                            break;
                        }
                        case RELEASE: {
                            (void) _InterlockedAnd16_rel((volatile short*) inCell, (short) inMask);
                            break;
                        }
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            (void) _InterlockedAnd16_acq((volatile short*) inCell, (short) inMask);
                            break;
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            (void) _InterlockedAnd16_acq((volatile short*) inCell, (short) inMask);
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            break;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #elif defined(_M_ARM)
                    switch (inMemoryOrder) {
                        case RELAXED: {
                            (void) _InterlockedAnd16_nf((volatile short*) inCell, (short) inMask);
                            break;
                        }
                        case ACQUIRE: {
                            (void) _InterlockedAnd16_acq((volatile short*) inCell, (short) inMask);
                            break;
                        }
                        case RELEASE: {
                            (void) _InterlockedAnd16_rel((volatile short*) inCell, (short) inMask);
                            break;
                        }
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            (void) _InterlockedAnd16_acq((volatile short*) inCell, (short) inMask);
                            break;
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            (void) _InterlockedAnd16_acq((volatile short*) inCell, (short) inMask);
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            break;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #else
                    switch (inMemoryOrder) {
                        case RELAXED: break;
                        case ACQUIRE: break;
                        case RELEASE: break;
                        case ACQUIRE_RELEASE: break;
                        case SEQUENTIAL_CONSISTENT: break;
                        default: MACRO_ENFORCE(false);
                    }

                    (void) _InterlockedAnd16((volatile short*) inCell, (short) inMask);
                #endif
            #else
                (void) __atomic_fetch_and(inCell, inMask, Internal::toNativeOrder(inMemoryOrder));
            #endif
        #else
            (void) __atomic_fetch_and(inCell, inMask, Internal::toNativeOrder(inMemoryOrder));
        #endif
    }
    auto Atomic16_andret(u16* const inCell, const u16 inMask, const enum Atomic_MemoryOrder inMemoryOrder) -> u16 {
        MACRO_ENFORCE(inCell);

        #ifdef _WIN32
            #if defined(_MSC_VER) && !defined(__clang__)
                #if defined(_M_ARM64)
                    switch (inMemoryOrder) {
                        case RELAXED: return (u16) _InterlockedAnd16_nf((volatile short*) inCell, (short) inMask);
                        case ACQUIRE: return (u16) _InterlockedAnd16_acq((volatile short*) inCell, (short) inMask);
                        case RELEASE: return (u16) _InterlockedAnd16_rel((volatile short*) inCell, (short) inMask);
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return (u16) _InterlockedAnd16_acq((volatile short*) inCell, (short) inMask);
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            const u16 original = (u16) _InterlockedAnd16_acq((volatile short*) inCell, (short) inMask);
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return original;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #elif defined(_M_ARM)
                    switch (inMemoryOrder) {
                        case RELAXED: return (u16) _InterlockedAnd16_nf((volatile short*) inCell, (short) inMask);
                        case ACQUIRE: return (u16) _InterlockedAnd16_acq((volatile short*) inCell, (short) inMask);
                        case RELEASE: return (u16) _InterlockedAnd16_rel((volatile short*) inCell, (short) inMask);
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return (u16) _InterlockedAnd16_acq((volatile short*) inCell, (short) inMask);
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            const u16 original = (u16) _InterlockedAnd16_acq((volatile short*) inCell, (short) inMask);
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return original;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #else
                    switch (inMemoryOrder) {
                        case RELAXED: break;
                        case ACQUIRE: break;
                        case RELEASE: break;
                        case ACQUIRE_RELEASE: break;
                        case SEQUENTIAL_CONSISTENT: break;
                        default: MACRO_ENFORCE(false);
                    }

                    return (u16) _InterlockedAnd16((volatile short*) inCell, (short) inMask);
                #endif
            #else
                return __atomic_fetch_and(inCell, inMask, Internal::toNativeOrder(inMemoryOrder));
            #endif
        #else
            return __atomic_fetch_and(inCell, inMask, Internal::toNativeOrder(inMemoryOrder));
        #endif
    }
    auto Atomic16_or(u16* const inCell, const u16 inMask, const enum Atomic_MemoryOrder inMemoryOrder) -> void {
        MACRO_ENFORCE(inCell);

        #ifdef _WIN32
            #if defined(_MSC_VER) && !defined(__clang__)
                #if defined(_M_ARM64)
                    switch (inMemoryOrder) {
                        case RELAXED: {
                            (void) _InterlockedOr16_nf((volatile short*) inCell, (short) inMask);
                            break;
                        }
                        case ACQUIRE: {
                            (void) _InterlockedOr16_acq((volatile short*) inCell, (short) inMask);
                            break;
                        }
                        case RELEASE: {
                            (void) _InterlockedOr16_rel((volatile short*) inCell, (short) inMask);
                            break;
                        }
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            (void) _InterlockedOr16_acq((volatile short*) inCell, (short) inMask);
                            break;
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            (void) _InterlockedOr16_acq((volatile short*) inCell, (short) inMask);
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            break;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #elif defined(_M_ARM)
                    switch (inMemoryOrder) {
                        case RELAXED: {
                            (void) _InterlockedOr16_nf((volatile short*) inCell, (short) inMask);
                            break;
                        }
                        case ACQUIRE: {
                            (void) _InterlockedOr16_acq((volatile short*) inCell, (short) inMask);
                            break;
                        }
                        case RELEASE: {
                            (void) _InterlockedOr16_rel((volatile short*) inCell, (short) inMask);
                            break;
                        }
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            (void) _InterlockedOr16_acq((volatile short*) inCell, (short) inMask);
                            break;
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            (void) _InterlockedOr16_acq((volatile short*) inCell, (short) inMask);
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            break;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #else
                    switch (inMemoryOrder) {
                        case RELAXED: break;
                        case ACQUIRE: break;
                        case RELEASE: break;
                        case ACQUIRE_RELEASE: break;
                        case SEQUENTIAL_CONSISTENT: break;
                        default: MACRO_ENFORCE(false);
                    }

                    (void) _InterlockedOr16((volatile short*) inCell, (short) inMask);
                #endif
            #else
                (void) __atomic_fetch_or(inCell, inMask, Internal::toNativeOrder(inMemoryOrder));
            #endif
        #else
            (void) __atomic_fetch_or(inCell, inMask, Internal::toNativeOrder(inMemoryOrder));
        #endif
    }
    auto Atomic16_orret(u16* const inCell, const u16 inMask, const enum Atomic_MemoryOrder inMemoryOrder) -> u16 {
        MACRO_ENFORCE(inCell);

        #ifdef _WIN32
            #if defined(_MSC_VER) && !defined(__clang__)
                #if defined(_M_ARM64)
                    switch (inMemoryOrder) {
                        case RELAXED: return (u16) _InterlockedOr16_nf((volatile short*) inCell, (short) inMask);
                        case ACQUIRE: return (u16) _InterlockedOr16_acq((volatile short*) inCell, (short) inMask);
                        case RELEASE: return (u16) _InterlockedOr16_rel((volatile short*) inCell, (short) inMask);
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return (u16) _InterlockedOr16_acq((volatile short*) inCell, (short) inMask);
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            const u16 original = (u16) _InterlockedOr16_acq((volatile short*) inCell, (short) inMask);
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return original;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #elif defined(_M_ARM)
                    switch (inMemoryOrder) {
                        case RELAXED: return (u16) _InterlockedOr16_nf((volatile short*) inCell, (short) inMask);
                        case ACQUIRE: return (u16) _InterlockedOr16_acq((volatile short*) inCell, (short) inMask);
                        case RELEASE: return (u16) _InterlockedOr16_rel((volatile short*) inCell, (short) inMask);
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return (u16) _InterlockedOr16_acq((volatile short*) inCell, (short) inMask);
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            const u16 original = (u16) _InterlockedOr16_acq((volatile short*) inCell, (short) inMask);
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return original;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #else
                    switch (inMemoryOrder) {
                        case RELAXED: break;
                        case ACQUIRE: break;
                        case RELEASE: break;
                        case ACQUIRE_RELEASE: break;
                        case SEQUENTIAL_CONSISTENT: break;
                        default: MACRO_ENFORCE(false);
                    }

                    return (u16) _InterlockedOr16((volatile short*) inCell, (short) inMask);
                #endif
            #else
                return __atomic_fetch_or(inCell, inMask, Internal::toNativeOrder(inMemoryOrder));
            #endif
        #else
            return __atomic_fetch_or(inCell, inMask, Internal::toNativeOrder(inMemoryOrder));
        #endif
    }
    auto Atomic16_xor(u16* const inCell, const u16 inMask, const enum Atomic_MemoryOrder inMemoryOrder) -> void {
        MACRO_ENFORCE(inCell);

        #ifdef _WIN32
            #if defined(_MSC_VER) && !defined(__clang__)
                #if defined(_M_ARM64)
                    switch (inMemoryOrder) {
                        case RELAXED: {
                            (void) _InterlockedXor16_nf((volatile short*) inCell, (short) inMask);
                            break;
                        }
                        case ACQUIRE: {
                            (void) _InterlockedXor16_acq((volatile short*) inCell, (short) inMask);
                            break;
                        }
                        case RELEASE: {
                            (void) _InterlockedXor16_rel((volatile short*) inCell, (short) inMask);
                            break;
                        }
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            (void) _InterlockedXor16_acq((volatile short*) inCell, (short) inMask);
                            break;
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            (void) _InterlockedXor16_acq((volatile short*) inCell, (short) inMask);
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            break;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #elif defined(_M_ARM)
                    switch (inMemoryOrder) {
                        case RELAXED: {
                            (void) _InterlockedXor16_nf((volatile short*) inCell, (short) inMask);
                            break;
                        }
                        case ACQUIRE: {
                            (void) _InterlockedXor16_acq((volatile short*) inCell, (short) inMask);
                            break;
                        }
                        case RELEASE: {
                            (void) _InterlockedXor16_rel((volatile short*) inCell, (short) inMask);
                            break;
                        }
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            (void) _InterlockedXor16_acq((volatile short*) inCell, (short) inMask);
                            break;
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            (void) _InterlockedXor16_acq((volatile short*) inCell, (short) inMask);
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            break;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #else
                    switch (inMemoryOrder) {
                        case RELAXED: break;
                        case ACQUIRE: break;
                        case RELEASE: break;
                        case ACQUIRE_RELEASE: break;
                        case SEQUENTIAL_CONSISTENT: break;
                        default: MACRO_ENFORCE(false);
                    }

                    (void) _InterlockedXor16((volatile short*) inCell, (short) inMask);
                #endif
            #else
                (void) __atomic_fetch_xor(inCell, inMask, Internal::toNativeOrder(inMemoryOrder));
            #endif
        #else
            (void) __atomic_fetch_xor(inCell, inMask, Internal::toNativeOrder(inMemoryOrder));
        #endif
    }
    auto Atomic16_xorret(u16* const inCell, const u16 inMask, const enum Atomic_MemoryOrder inMemoryOrder) -> u16 {
        MACRO_ENFORCE(inCell);

        #ifdef _WIN32
            #if defined(_MSC_VER) && !defined(__clang__)
                #if defined(_M_ARM64)
                    switch (inMemoryOrder) {
                        case RELAXED: return (u16) _InterlockedXor16_nf((volatile short*) inCell, (short) inMask);
                        case ACQUIRE: return (u16) _InterlockedXor16_acq((volatile short*) inCell, (short) inMask);
                        case RELEASE: return (u16) _InterlockedXor16_rel((volatile short*) inCell, (short) inMask);
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return (u16) _InterlockedXor16_acq((volatile short*) inCell, (short) inMask);
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            const u16 original = (u16) _InterlockedXor16_acq((volatile short*) inCell, (short) inMask);
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return original;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #elif defined(_M_ARM)
                    switch (inMemoryOrder) {
                        case RELAXED: return (u16) _InterlockedXor16_nf((volatile short*) inCell, (short) inMask);
                        case ACQUIRE: return (u16) _InterlockedXor16_acq((volatile short*) inCell, (short) inMask);
                        case RELEASE: return (u16) _InterlockedXor16_rel((volatile short*) inCell, (short) inMask);
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return (u16) _InterlockedXor16_acq((volatile short*) inCell, (short) inMask);
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            const u16 original = (u16) _InterlockedXor16_acq((volatile short*) inCell, (short) inMask);
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return original;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #else
                    switch (inMemoryOrder) {
                        case RELAXED: break;
                        case ACQUIRE: break;
                        case RELEASE: break;
                        case ACQUIRE_RELEASE: break;
                        case SEQUENTIAL_CONSISTENT: break;
                        default: MACRO_ENFORCE(false);
                    }

                    return (u16) _InterlockedXor16((volatile short*) inCell, (short) inMask);
                #endif
            #else
                return __atomic_fetch_xor(inCell, inMask, Internal::toNativeOrder(inMemoryOrder));
            #endif
        #else
            return __atomic_fetch_xor(inCell, inMask, Internal::toNativeOrder(inMemoryOrder));
        #endif
    }

    auto Atomic32_get(const u32* const inCell, const enum Atomic_MemoryOrder inMemoryOrder) -> u32 {
        MACRO_ENFORCE(inCell);

        #ifdef _WIN32
            #if defined(_MSC_VER) && !defined(__clang__)
                #if defined(_M_ARM64) || defined(_M_ARM)
                    const u32 value = (u32) __iso_volatile_load32((const volatile __int32*) inCell);
                    Internal::applyLoadBarrier(inMemoryOrder);
                    return value;
                #else
                    const u32 value = *((const volatile u32*) inCell);
                    Internal::applyLoadBarrier(inMemoryOrder);
                    return value;
                #endif
            #else
                switch (inMemoryOrder) {
                    case RELAXED: return __atomic_load_n(inCell, __ATOMIC_RELAXED);
                    case ACQUIRE: return __atomic_load_n(inCell, __ATOMIC_ACQUIRE);
                    case SEQUENTIAL_CONSISTENT: return __atomic_load_n(inCell, __ATOMIC_SEQ_CST);
                    default: MACRO_ENFORCE(false);
                }
            #endif
        #else
            switch (inMemoryOrder) {
                case RELAXED: return __atomic_load_n(inCell, __ATOMIC_RELAXED);
                case ACQUIRE: return __atomic_load_n(inCell, __ATOMIC_ACQUIRE);
                case SEQUENTIAL_CONSISTENT: return __atomic_load_n(inCell, __ATOMIC_SEQ_CST);
                default: MACRO_ENFORCE(false);
            }
        #endif
    }
    auto Atomic32_set(u32* const inCell, const u32 inReplacement, const enum Atomic_MemoryOrder inMemoryOrder) -> void {
        MACRO_ENFORCE(inCell);

        #ifdef _WIN32
            #if defined(_MSC_VER) && !defined(__clang__)
                #if defined(_M_ARM64)
                    switch (inMemoryOrder) {
                        case RELAXED: {
                            __iso_volatile_store32((volatile __int32*) inCell, (__int32) inReplacement);
                            break;
                        }
                        case RELEASE: {
                            Internal::applyStoreBarrier(inMemoryOrder);
                            __iso_volatile_store32((volatile __int32*) inCell, (__int32) inReplacement);
                            break;
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            Internal::applyStoreBarrier(inMemoryOrder);
                            __iso_volatile_store32((volatile __int32*) inCell, (__int32) inReplacement);
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            break;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #elif defined(_M_ARM)
                    switch (inMemoryOrder) {
                        case RELAXED: {
                            __iso_volatile_store32((volatile __int32*) inCell, (__int32) inReplacement);
                            break;
                        }
                        case RELEASE: {
                            Internal::applyStoreBarrier(inMemoryOrder);
                            __iso_volatile_store32((volatile __int32*) inCell, (__int32) inReplacement);
                            break;
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            Internal::applyStoreBarrier(inMemoryOrder);
                            __iso_volatile_store32((volatile __int32*) inCell, (__int32) inReplacement);
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            break;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #else
                    switch (inMemoryOrder) {
                        case RELAXED: {
                            *((volatile u32*) inCell) = inReplacement;
                            break;
                        }
                        case RELEASE: {
                            Internal::applyStoreBarrier(inMemoryOrder);
                            *((volatile u32*) inCell) = inReplacement;
                            break;
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            (void) _InterlockedExchange((volatile long*) inCell, (long) inReplacement);
                            break;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #endif
            #else
                switch (inMemoryOrder) {
                    case RELAXED: {
                        __atomic_store_n(inCell, inReplacement, __ATOMIC_RELAXED);
                        break;
                    }
                    case RELEASE: {
                        __atomic_store_n(inCell, inReplacement, __ATOMIC_RELEASE);
                        break;
                    }
                    case SEQUENTIAL_CONSISTENT: {
                        __atomic_store_n(inCell, inReplacement, __ATOMIC_SEQ_CST);
                        break;
                    }
                    default: MACRO_ENFORCE(false);
                }
            #endif
        #else
            switch (inMemoryOrder) {
                case RELAXED: {
                    __atomic_store_n(inCell, inReplacement, __ATOMIC_RELAXED);
                    break;
                }
                case RELEASE: {
                    __atomic_store_n(inCell, inReplacement, __ATOMIC_RELEASE);
                    break;
                }
                case SEQUENTIAL_CONSISTENT: {
                    __atomic_store_n(inCell, inReplacement, __ATOMIC_SEQ_CST);
                    break;
                }
                default: MACRO_ENFORCE(false);
            }
        #endif
    }
    auto Atomic32_setret(u32* const inCell, const u32 inReplacement, const enum Atomic_MemoryOrder inMemoryOrder) -> u32 {
        MACRO_ENFORCE(inCell);

        #ifdef _WIN32
            #if defined(_MSC_VER) && !defined(__clang__)
                #if defined(_M_ARM64)
                    switch (inMemoryOrder) {
                        case RELAXED: return (u32) _InterlockedExchange_nf((volatile long*) inCell, (long) inReplacement);
                        case ACQUIRE: return (u32) _InterlockedExchange_acq((volatile long*) inCell, (long) inReplacement);
                        case RELEASE: return (u32) _InterlockedExchange_rel((volatile long*) inCell, (long) inReplacement);
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return (u32) _InterlockedExchange_acq((volatile long*) inCell, (long) inReplacement);
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            const u32 original = (u32) _InterlockedExchange_acq((volatile long*) inCell, (long) inReplacement);
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return original;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #elif defined(_M_ARM)
                    switch (inMemoryOrder) {
                        case RELAXED: return (u32) _InterlockedExchange_nf((volatile long*) inCell, (long) inReplacement);
                        case ACQUIRE: return (u32) _InterlockedExchange_acq((volatile long*) inCell, (long) inReplacement);
                        case RELEASE: return (u32) _InterlockedExchange_rel((volatile long*) inCell, (long) inReplacement);
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return (u32) _InterlockedExchange_acq((volatile long*) inCell, (long) inReplacement);
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            const u32 original = (u32) _InterlockedExchange_acq((volatile long*) inCell, (long) inReplacement);
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return original;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #else
                    switch (inMemoryOrder) {
                        case RELAXED: break;
                        case ACQUIRE: break;
                        case RELEASE: break;
                        case ACQUIRE_RELEASE: break;
                        case SEQUENTIAL_CONSISTENT: break;
                        default: MACRO_ENFORCE(false);
                    }

                    return (u32) _InterlockedExchange((volatile long*) inCell, (long) inReplacement);
                #endif
            #else
                return __atomic_exchange_n(inCell, inReplacement, Internal::toNativeOrder(inMemoryOrder));
            #endif
        #else
            return __atomic_exchange_n(inCell, inReplacement, Internal::toNativeOrder(inMemoryOrder));
        #endif
    }
    auto Atomic32_tryset(u32* const inCell, const u32 inReplacement, const u32 inAssumption, const enum Atomic_MemoryOrder inMemoryOrder) -> bool {
        MACRO_ENFORCE(inCell);

        #ifdef _WIN32
            #if defined(_MSC_VER) && !defined(__clang__)
                #if defined(_M_ARM64)
                    switch (inMemoryOrder) {
                        case RELAXED: {
                            const u32 original = (u32) _InterlockedCompareExchange_nf((volatile long*) inCell, (long) inReplacement, (long) inAssumption);
                            return original == inAssumption;
                        }
                        case ACQUIRE: {
                            const u32 original = (u32) _InterlockedCompareExchange_acq((volatile long*) inCell, (long) inReplacement, (long) inAssumption);
                            return original == inAssumption;
                        }
                        case RELEASE: {
                            const u32 original = (u32) _InterlockedCompareExchange_rel((volatile long*) inCell, (long) inReplacement, (long) inAssumption);
                            return original == inAssumption;
                        }
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            const u32 original = (u32) _InterlockedCompareExchange_acq((volatile long*) inCell, (long) inReplacement, (long) inAssumption);
                            return original == inAssumption;
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            const u32 original = (u32) _InterlockedCompareExchange_acq((volatile long*) inCell, (long) inReplacement, (long) inAssumption);
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return original == inAssumption;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #elif defined(_M_ARM)
                    switch (inMemoryOrder) {
                        case RELAXED: {
                            const u32 original = (u32) _InterlockedCompareExchange_nf((volatile long*) inCell, (long) inReplacement, (long) inAssumption);
                            return original == inAssumption;
                        }
                        case ACQUIRE: {
                            const u32 original = (u32) _InterlockedCompareExchange_acq((volatile long*) inCell, (long) inReplacement, (long) inAssumption);
                            return original == inAssumption;
                        }
                        case RELEASE: {
                            const u32 original = (u32) _InterlockedCompareExchange_rel((volatile long*) inCell, (long) inReplacement, (long) inAssumption);
                            return original == inAssumption;
                        }
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            const u32 original = (u32) _InterlockedCompareExchange_acq((volatile long*) inCell, (long) inReplacement, (long) inAssumption);
                            return original == inAssumption;
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            const u32 original = (u32) _InterlockedCompareExchange_acq((volatile long*) inCell, (long) inReplacement, (long) inAssumption);
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return original == inAssumption;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #else
                    switch (inMemoryOrder) {
                        case RELAXED: break;
                        case ACQUIRE: break;
                        case RELEASE: break;
                        case ACQUIRE_RELEASE: break;
                        case SEQUENTIAL_CONSISTENT: break;
                        default: MACRO_ENFORCE(false);
                    }

                    const u32 original = (u32) _InterlockedCompareExchange((volatile long*) inCell, (long) inReplacement, (long) inAssumption);
                    return original == inAssumption;
                #endif
            #else
                u32 assumption = inAssumption;
                return __atomic_compare_exchange_n(inCell, &assumption, inReplacement, false, Internal::toNativeOrder(inMemoryOrder), Internal::toNativeFailureOrder(inMemoryOrder));
            #endif
        #else
            u32 assumption = inAssumption;
            return __atomic_compare_exchange_n(inCell, &assumption, inReplacement, false, Internal::toNativeOrder(inMemoryOrder), Internal::toNativeFailureOrder(inMemoryOrder));
        #endif
    }
    auto Atomic32_trysetret(u32* const inCell, const u32 inReplacement, const u32 inAssumption, const enum Atomic_MemoryOrder inMemoryOrder) -> u32 {
        MACRO_ENFORCE(inCell);

        #ifdef _WIN32
            #if defined(_MSC_VER) && !defined(__clang__)
                #if defined(_M_ARM64)
                    switch (inMemoryOrder) {
                        case RELAXED: return (u32) _InterlockedCompareExchange_nf((volatile long*) inCell, (long) inReplacement, (long) inAssumption);
                        case ACQUIRE: return (u32) _InterlockedCompareExchange_acq((volatile long*) inCell, (long) inReplacement, (long) inAssumption);
                        case RELEASE: return (u32) _InterlockedCompareExchange_rel((volatile long*) inCell, (long) inReplacement, (long) inAssumption);
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return (u32) _InterlockedCompareExchange_acq((volatile long*) inCell, (long) inReplacement, (long) inAssumption);
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            const u32 original = (u32) _InterlockedCompareExchange_acq((volatile long*) inCell, (long) inReplacement, (long) inAssumption);
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return original;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #elif defined(_M_ARM)
                    switch (inMemoryOrder) {
                        case RELAXED: return (u32) _InterlockedCompareExchange_nf((volatile long*) inCell, (long) inReplacement, (long) inAssumption);
                        case ACQUIRE: return (u32) _InterlockedCompareExchange_acq((volatile long*) inCell, (long) inReplacement, (long) inAssumption);
                        case RELEASE: return (u32) _InterlockedCompareExchange_rel((volatile long*) inCell, (long) inReplacement, (long) inAssumption);
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return (u32) _InterlockedCompareExchange_acq((volatile long*) inCell, (long) inReplacement, (long) inAssumption);
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            const u32 original = (u32) _InterlockedCompareExchange_acq((volatile long*) inCell, (long) inReplacement, (long) inAssumption);
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return original;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #else
                    switch (inMemoryOrder) {
                        case RELAXED: break;
                        case ACQUIRE: break;
                        case RELEASE: break;
                        case ACQUIRE_RELEASE: break;
                        case SEQUENTIAL_CONSISTENT: break;
                        default: MACRO_ENFORCE(false);
                    }

                    return (u32) _InterlockedCompareExchange((volatile long*) inCell, (long) inReplacement, (long) inAssumption);
                #endif
            #else
                u32 assumption = inAssumption;
                (void) __atomic_compare_exchange_n(inCell, &assumption, inReplacement, false, Internal::toNativeOrder(inMemoryOrder), Internal::toNativeFailureOrder(inMemoryOrder));
                return assumption;
            #endif
        #else
            u32 assumption = inAssumption;
            (void) __atomic_compare_exchange_n(inCell, &assumption, inReplacement, false, Internal::toNativeOrder(inMemoryOrder), Internal::toNativeFailureOrder(inMemoryOrder));
            return assumption;
        #endif
    }
    auto Atomic32_add(u32* const inCell, const u32 inDelta, const enum Atomic_MemoryOrder inMemoryOrder) -> void {
        MACRO_ENFORCE(inCell);

        #ifdef _WIN32
            #if defined(_MSC_VER) && !defined(__clang__)
                #if defined(_M_ARM64)
                    switch (inMemoryOrder) {
                        case RELAXED: {
                            (void) _InterlockedExchangeAdd_nf((volatile long*) inCell, (long) inDelta);
                            break;
                        }
                        case ACQUIRE: {
                            (void) _InterlockedExchangeAdd_acq((volatile long*) inCell, (long) inDelta);
                            break;
                        }
                        case RELEASE: {
                            (void) _InterlockedExchangeAdd_rel((volatile long*) inCell, (long) inDelta);
                            break;
                        }
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            (void) _InterlockedExchangeAdd_acq((volatile long*) inCell, (long) inDelta);
                            break;
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            (void) _InterlockedExchangeAdd_acq((volatile long*) inCell, (long) inDelta);
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            break;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #elif defined(_M_ARM)
                    switch (inMemoryOrder) {
                        case RELAXED: {
                            (void) _InterlockedExchangeAdd_nf((volatile long*) inCell, (long) inDelta);
                            break;
                        }
                        case ACQUIRE: {
                            (void) _InterlockedExchangeAdd_acq((volatile long*) inCell, (long) inDelta);
                            break;
                        }
                        case RELEASE: {
                            (void) _InterlockedExchangeAdd_rel((volatile long*) inCell, (long) inDelta);
                            break;
                        }
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            (void) _InterlockedExchangeAdd_acq((volatile long*) inCell, (long) inDelta);
                            break;
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            (void) _InterlockedExchangeAdd_acq((volatile long*) inCell, (long) inDelta);
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            break;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #else
                    switch (inMemoryOrder) {
                        case RELAXED: break;
                        case ACQUIRE: break;
                        case RELEASE: break;
                        case ACQUIRE_RELEASE: break;
                        case SEQUENTIAL_CONSISTENT: break;
                        default: MACRO_ENFORCE(false);
                    }

                    (void) _InterlockedExchangeAdd((volatile long*) inCell, (long) inDelta);
                #endif
            #else
                (void) __atomic_fetch_add(inCell, inDelta, Internal::toNativeOrder(inMemoryOrder));
            #endif
        #else
            (void) __atomic_fetch_add(inCell, inDelta, Internal::toNativeOrder(inMemoryOrder));
        #endif
    }
    auto Atomic32_addret(u32* const inCell, const u32 inDelta, const enum Atomic_MemoryOrder inMemoryOrder) -> u32 {
        MACRO_ENFORCE(inCell);

        #ifdef _WIN32
            #if defined(_MSC_VER) && !defined(__clang__)
                #if defined(_M_ARM64)
                    switch (inMemoryOrder) {
                        case RELAXED: return (u32) _InterlockedExchangeAdd_nf((volatile long*) inCell, (long) inDelta);
                        case ACQUIRE: return (u32) _InterlockedExchangeAdd_acq((volatile long*) inCell, (long) inDelta);
                        case RELEASE: return (u32) _InterlockedExchangeAdd_rel((volatile long*) inCell, (long) inDelta);
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return (u32) _InterlockedExchangeAdd_acq((volatile long*) inCell, (long) inDelta);
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            const u32 original = (u32) _InterlockedExchangeAdd_acq((volatile long*) inCell, (long) inDelta);
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return original;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #elif defined(_M_ARM)
                    switch (inMemoryOrder) {
                        case RELAXED: return (u32) _InterlockedExchangeAdd_nf((volatile long*) inCell, (long) inDelta);
                        case ACQUIRE: return (u32) _InterlockedExchangeAdd_acq((volatile long*) inCell, (long) inDelta);
                        case RELEASE: return (u32) _InterlockedExchangeAdd_rel((volatile long*) inCell, (long) inDelta);
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return (u32) _InterlockedExchangeAdd_acq((volatile long*) inCell, (long) inDelta);
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            const u32 original = (u32) _InterlockedExchangeAdd_acq((volatile long*) inCell, (long) inDelta);
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return original;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #else
                    switch (inMemoryOrder) {
                        case RELAXED: break;
                        case ACQUIRE: break;
                        case RELEASE: break;
                        case ACQUIRE_RELEASE: break;
                        case SEQUENTIAL_CONSISTENT: break;
                        default: MACRO_ENFORCE(false);
                    }

                    return (u32) _InterlockedExchangeAdd((volatile long*) inCell, (long) inDelta);
                #endif
            #else
                return __atomic_fetch_add(inCell, inDelta, Internal::toNativeOrder(inMemoryOrder));
            #endif
        #else
            return __atomic_fetch_add(inCell, inDelta, Internal::toNativeOrder(inMemoryOrder));
        #endif
    }
    auto Atomic32_sub(u32* const inCell, const u32 inDelta, const enum Atomic_MemoryOrder inMemoryOrder) -> void {
        MACRO_ENFORCE(inCell);

        #ifdef _WIN32
            #if defined(_MSC_VER) && !defined(__clang__)
                #if defined(_M_ARM64)
                    switch (inMemoryOrder) {
                        case RELAXED: {
                            (void) _InterlockedExchangeAdd_nf((volatile long*) inCell, (long) (0 - inDelta));
                            break;
                        }
                        case ACQUIRE: {
                            (void) _InterlockedExchangeAdd_acq((volatile long*) inCell, (long) (0 - inDelta));
                            break;
                        }
                        case RELEASE: {
                            (void) _InterlockedExchangeAdd_rel((volatile long*) inCell, (long) (0 - inDelta));
                            break;
                        }
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            (void) _InterlockedExchangeAdd_acq((volatile long*) inCell, (long) (0 - inDelta));
                            break;
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            (void) _InterlockedExchangeAdd_acq((volatile long*) inCell, (long) (0 - inDelta));
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            break;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #elif defined(_M_ARM)
                    switch (inMemoryOrder) {
                        case RELAXED: {
                            (void) _InterlockedExchangeAdd_nf((volatile long*) inCell, (long) (0 - inDelta));
                            break;
                        }
                        case ACQUIRE: {
                            (void) _InterlockedExchangeAdd_acq((volatile long*) inCell, (long) (0 - inDelta));
                            break;
                        }
                        case RELEASE: {
                            (void) _InterlockedExchangeAdd_rel((volatile long*) inCell, (long) (0 - inDelta));
                            break;
                        }
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            (void) _InterlockedExchangeAdd_acq((volatile long*) inCell, (long) (0 - inDelta));
                            break;
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            (void) _InterlockedExchangeAdd_acq((volatile long*) inCell, (long) (0 - inDelta));
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            break;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #else
                    switch (inMemoryOrder) {
                        case RELAXED: break;
                        case ACQUIRE: break;
                        case RELEASE: break;
                        case ACQUIRE_RELEASE: break;
                        case SEQUENTIAL_CONSISTENT: break;
                        default: MACRO_ENFORCE(false);
                    }

                    (void) _InterlockedExchangeAdd((volatile long*) inCell, (long) (0 - inDelta));
                #endif
            #else
                (void) __atomic_fetch_sub(inCell, inDelta, Internal::toNativeOrder(inMemoryOrder));
            #endif
        #else
            (void) __atomic_fetch_sub(inCell, inDelta, Internal::toNativeOrder(inMemoryOrder));
        #endif
    }
    auto Atomic32_subret(u32* const inCell, const u32 inDelta, const enum Atomic_MemoryOrder inMemoryOrder) -> u32 {
        MACRO_ENFORCE(inCell);

        #ifdef _WIN32
            #if defined(_MSC_VER) && !defined(__clang__)
                #if defined(_M_ARM64)
                    switch (inMemoryOrder) {
                        case RELAXED: return (u32) _InterlockedExchangeAdd_nf((volatile long*) inCell, (long) (0 - inDelta));
                        case ACQUIRE: return (u32) _InterlockedExchangeAdd_acq((volatile long*) inCell, (long) (0 - inDelta));
                        case RELEASE: return (u32) _InterlockedExchangeAdd_rel((volatile long*) inCell, (long) (0 - inDelta));
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return (u32) _InterlockedExchangeAdd_acq((volatile long*) inCell, (long) (0 - inDelta));
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            const u32 original = (u32) _InterlockedExchangeAdd_acq((volatile long*) inCell, (long) (0 - inDelta));
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return original;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #elif defined(_M_ARM)
                    switch (inMemoryOrder) {
                        case RELAXED: return (u32) _InterlockedExchangeAdd_nf((volatile long*) inCell, (long) (0 - inDelta));
                        case ACQUIRE: return (u32) _InterlockedExchangeAdd_acq((volatile long*) inCell, (long) (0 - inDelta));
                        case RELEASE: return (u32) _InterlockedExchangeAdd_rel((volatile long*) inCell, (long) (0 - inDelta));
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return (u32) _InterlockedExchangeAdd_acq((volatile long*) inCell, (long) (0 - inDelta));
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            const u32 original = (u32) _InterlockedExchangeAdd_acq((volatile long*) inCell, (long) (0 - inDelta));
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return original;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #else
                    switch (inMemoryOrder) {
                        case RELAXED: break;
                        case ACQUIRE: break;
                        case RELEASE: break;
                        case ACQUIRE_RELEASE: break;
                        case SEQUENTIAL_CONSISTENT: break;
                        default: MACRO_ENFORCE(false);
                    }

                    return (u32) _InterlockedExchangeAdd((volatile long*) inCell, (long) (0 - inDelta));
                #endif
            #else
                return __atomic_fetch_sub(inCell, inDelta, Internal::toNativeOrder(inMemoryOrder));
            #endif
        #else
            return __atomic_fetch_sub(inCell, inDelta, Internal::toNativeOrder(inMemoryOrder));
        #endif
    }
    auto Atomic32_and(u32* const inCell, const u32 inMask, const enum Atomic_MemoryOrder inMemoryOrder) -> void {
        MACRO_ENFORCE(inCell);

        #ifdef _WIN32
            #if defined(_MSC_VER) && !defined(__clang__)
                #if defined(_M_ARM64)
                    switch (inMemoryOrder) {
                        case RELAXED: {
                            (void) _InterlockedAnd_nf((volatile long*) inCell, (long) inMask);
                            break;
                        }
                        case ACQUIRE: {
                            (void) _InterlockedAnd_acq((volatile long*) inCell, (long) inMask);
                            break;
                        }
                        case RELEASE: {
                            (void) _InterlockedAnd_rel((volatile long*) inCell, (long) inMask);
                            break;
                        }
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            (void) _InterlockedAnd_acq((volatile long*) inCell, (long) inMask);
                            break;
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            (void) _InterlockedAnd_acq((volatile long*) inCell, (long) inMask);
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            break;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #elif defined(_M_ARM)
                    switch (inMemoryOrder) {
                        case RELAXED: {
                            (void) _InterlockedAnd_nf((volatile long*) inCell, (long) inMask);
                            break;
                        }
                        case ACQUIRE: {
                            (void) _InterlockedAnd_acq((volatile long*) inCell, (long) inMask);
                            break;
                        }
                        case RELEASE: {
                            (void) _InterlockedAnd_rel((volatile long*) inCell, (long) inMask);
                            break;
                        }
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            (void) _InterlockedAnd_acq((volatile long*) inCell, (long) inMask);
                            break;
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            (void) _InterlockedAnd_acq((volatile long*) inCell, (long) inMask);
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            break;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #else
                    switch (inMemoryOrder) {
                        case RELAXED: break;
                        case ACQUIRE: break;
                        case RELEASE: break;
                        case ACQUIRE_RELEASE: break;
                        case SEQUENTIAL_CONSISTENT: break;
                        default: MACRO_ENFORCE(false);
                    }

                    (void) _InterlockedAnd((volatile long*) inCell, (long) inMask);
                #endif
            #else
                (void) __atomic_fetch_and(inCell, inMask, Internal::toNativeOrder(inMemoryOrder));
            #endif
        #else
            (void) __atomic_fetch_and(inCell, inMask, Internal::toNativeOrder(inMemoryOrder));
        #endif
    }
    auto Atomic32_andret(u32* const inCell, const u32 inMask, const enum Atomic_MemoryOrder inMemoryOrder) -> u32 {
        MACRO_ENFORCE(inCell);

        #ifdef _WIN32
            #if defined(_MSC_VER) && !defined(__clang__)
                #if defined(_M_ARM64)
                    switch (inMemoryOrder) {
                        case RELAXED: return (u32) _InterlockedAnd_nf((volatile long*) inCell, (long) inMask);
                        case ACQUIRE: return (u32) _InterlockedAnd_acq((volatile long*) inCell, (long) inMask);
                        case RELEASE: return (u32) _InterlockedAnd_rel((volatile long*) inCell, (long) inMask);
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return (u32) _InterlockedAnd_acq((volatile long*) inCell, (long) inMask);
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            const u32 original = (u32) _InterlockedAnd_acq((volatile long*) inCell, (long) inMask);
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return original;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #elif defined(_M_ARM)
                    switch (inMemoryOrder) {
                        case RELAXED: return (u32) _InterlockedAnd_nf((volatile long*) inCell, (long) inMask);
                        case ACQUIRE: return (u32) _InterlockedAnd_acq((volatile long*) inCell, (long) inMask);
                        case RELEASE: return (u32) _InterlockedAnd_rel((volatile long*) inCell, (long) inMask);
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return (u32) _InterlockedAnd_acq((volatile long*) inCell, (long) inMask);
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            const u32 original = (u32) _InterlockedAnd_acq((volatile long*) inCell, (long) inMask);
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return original;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #else
                    switch (inMemoryOrder) {
                        case RELAXED: break;
                        case ACQUIRE: break;
                        case RELEASE: break;
                        case ACQUIRE_RELEASE: break;
                        case SEQUENTIAL_CONSISTENT: break;
                        default: MACRO_ENFORCE(false);
                    }

                    return (u32) _InterlockedAnd((volatile long*) inCell, (long) inMask);
                #endif
            #else
                return __atomic_fetch_and(inCell, inMask, Internal::toNativeOrder(inMemoryOrder));
            #endif
        #else
            return __atomic_fetch_and(inCell, inMask, Internal::toNativeOrder(inMemoryOrder));
        #endif
    }
    auto Atomic32_or(u32* const inCell, const u32 inMask, const enum Atomic_MemoryOrder inMemoryOrder) -> void {
        MACRO_ENFORCE(inCell);

        #ifdef _WIN32
            #if defined(_MSC_VER) && !defined(__clang__)
                #if defined(_M_ARM64)
                    switch (inMemoryOrder) {
                        case RELAXED: {
                            (void) _InterlockedOr_nf((volatile long*) inCell, (long) inMask);
                            break;
                        }
                        case ACQUIRE: {
                            (void) _InterlockedOr_acq((volatile long*) inCell, (long) inMask);
                            break;
                        }
                        case RELEASE: {
                            (void) _InterlockedOr_rel((volatile long*) inCell, (long) inMask);
                            break;
                        }
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            (void) _InterlockedOr_acq((volatile long*) inCell, (long) inMask);
                            break;
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            (void) _InterlockedOr_acq((volatile long*) inCell, (long) inMask);
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            break;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #elif defined(_M_ARM)
                    switch (inMemoryOrder) {
                        case RELAXED: {
                            (void) _InterlockedOr_nf((volatile long*) inCell, (long) inMask);
                            break;
                        }
                        case ACQUIRE: {
                            (void) _InterlockedOr_acq((volatile long*) inCell, (long) inMask);
                            break;
                        }
                        case RELEASE: {
                            (void) _InterlockedOr_rel((volatile long*) inCell, (long) inMask);
                            break;
                        }
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            (void) _InterlockedOr_acq((volatile long*) inCell, (long) inMask);
                            break;
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            (void) _InterlockedOr_acq((volatile long*) inCell, (long) inMask);
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            break;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #else
                    switch (inMemoryOrder) {
                        case RELAXED: break;
                        case ACQUIRE: break;
                        case RELEASE: break;
                        case ACQUIRE_RELEASE: break;
                        case SEQUENTIAL_CONSISTENT: break;
                        default: MACRO_ENFORCE(false);
                    }

                    (void) _InterlockedOr((volatile long*) inCell, (long) inMask);
                #endif
            #else
                (void) __atomic_fetch_or(inCell, inMask, Internal::toNativeOrder(inMemoryOrder));
            #endif
        #else
            (void) __atomic_fetch_or(inCell, inMask, Internal::toNativeOrder(inMemoryOrder));
        #endif
    }
    auto Atomic32_orret(u32* const inCell, const u32 inMask, const enum Atomic_MemoryOrder inMemoryOrder) -> u32 {
        MACRO_ENFORCE(inCell);

        #ifdef _WIN32
            #if defined(_MSC_VER) && !defined(__clang__)
                #if defined(_M_ARM64)
                    switch (inMemoryOrder) {
                        case RELAXED: return (u32) _InterlockedOr_nf((volatile long*) inCell, (long) inMask);
                        case ACQUIRE: return (u32) _InterlockedOr_acq((volatile long*) inCell, (long) inMask);
                        case RELEASE: return (u32) _InterlockedOr_rel((volatile long*) inCell, (long) inMask);
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return (u32) _InterlockedOr_acq((volatile long*) inCell, (long) inMask);
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            const u32 original = (u32) _InterlockedOr_acq((volatile long*) inCell, (long) inMask);
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return original;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #elif defined(_M_ARM)
                    switch (inMemoryOrder) {
                        case RELAXED: return (u32) _InterlockedOr_nf((volatile long*) inCell, (long) inMask);
                        case ACQUIRE: return (u32) _InterlockedOr_acq((volatile long*) inCell, (long) inMask);
                        case RELEASE: return (u32) _InterlockedOr_rel((volatile long*) inCell, (long) inMask);
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return (u32) _InterlockedOr_acq((volatile long*) inCell, (long) inMask);
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            const u32 original = (u32) _InterlockedOr_acq((volatile long*) inCell, (long) inMask);
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return original;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #else
                    switch (inMemoryOrder) {
                        case RELAXED: break;
                        case ACQUIRE: break;
                        case RELEASE: break;
                        case ACQUIRE_RELEASE: break;
                        case SEQUENTIAL_CONSISTENT: break;
                        default: MACRO_ENFORCE(false);
                    }

                    return (u32) _InterlockedOr((volatile long*) inCell, (long) inMask);
                #endif
            #else
                return __atomic_fetch_or(inCell, inMask, Internal::toNativeOrder(inMemoryOrder));
            #endif
        #else
            return __atomic_fetch_or(inCell, inMask, Internal::toNativeOrder(inMemoryOrder));
        #endif
    }
    auto Atomic32_xor(u32* const inCell, const u32 inMask, const enum Atomic_MemoryOrder inMemoryOrder) -> void {
        MACRO_ENFORCE(inCell);

        #ifdef _WIN32
            #if defined(_MSC_VER) && !defined(__clang__)
                #if defined(_M_ARM64)
                    switch (inMemoryOrder) {
                        case RELAXED: {
                            (void) _InterlockedXor_nf((volatile long*) inCell, (long) inMask);
                            break;
                        }
                        case ACQUIRE: {
                            (void) _InterlockedXor_acq((volatile long*) inCell, (long) inMask);
                            break;
                        }
                        case RELEASE: {
                            (void) _InterlockedXor_rel((volatile long*) inCell, (long) inMask);
                            break;
                        }
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            (void) _InterlockedXor_acq((volatile long*) inCell, (long) inMask);
                            break;
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            (void) _InterlockedXor_acq((volatile long*) inCell, (long) inMask);
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            break;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #elif defined(_M_ARM)
                    switch (inMemoryOrder) {
                        case RELAXED: {
                            (void) _InterlockedXor_nf((volatile long*) inCell, (long) inMask);
                            break;
                        }
                        case ACQUIRE: {
                            (void) _InterlockedXor_acq((volatile long*) inCell, (long) inMask);
                            break;
                        }
                        case RELEASE: {
                            (void) _InterlockedXor_rel((volatile long*) inCell, (long) inMask);
                            break;
                        }
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            (void) _InterlockedXor_acq((volatile long*) inCell, (long) inMask);
                            break;
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            (void) _InterlockedXor_acq((volatile long*) inCell, (long) inMask);
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            break;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #else
                    switch (inMemoryOrder) {
                        case RELAXED: break;
                        case ACQUIRE: break;
                        case RELEASE: break;
                        case ACQUIRE_RELEASE: break;
                        case SEQUENTIAL_CONSISTENT: break;
                        default: MACRO_ENFORCE(false);
                    }

                    (void) _InterlockedXor((volatile long*) inCell, (long) inMask);
                #endif
            #else
                (void) __atomic_fetch_xor(inCell, inMask, Internal::toNativeOrder(inMemoryOrder));
            #endif
        #else
            (void) __atomic_fetch_xor(inCell, inMask, Internal::toNativeOrder(inMemoryOrder));
        #endif
    }
    auto Atomic32_xorret(u32* const inCell, const u32 inMask, const enum Atomic_MemoryOrder inMemoryOrder) -> u32 {
        MACRO_ENFORCE(inCell);

        #ifdef _WIN32
            #if defined(_MSC_VER) && !defined(__clang__)
                #if defined(_M_ARM64)
                    switch (inMemoryOrder) {
                        case RELAXED: return (u32) _InterlockedXor_nf((volatile long*) inCell, (long) inMask);
                        case ACQUIRE: return (u32) _InterlockedXor_acq((volatile long*) inCell, (long) inMask);
                        case RELEASE: return (u32) _InterlockedXor_rel((volatile long*) inCell, (long) inMask);
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return (u32) _InterlockedXor_acq((volatile long*) inCell, (long) inMask);
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            const u32 original = (u32) _InterlockedXor_acq((volatile long*) inCell, (long) inMask);
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return original;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #elif defined(_M_ARM)
                    switch (inMemoryOrder) {
                        case RELAXED: return (u32) _InterlockedXor_nf((volatile long*) inCell, (long) inMask);
                        case ACQUIRE: return (u32) _InterlockedXor_acq((volatile long*) inCell, (long) inMask);
                        case RELEASE: return (u32) _InterlockedXor_rel((volatile long*) inCell, (long) inMask);
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return (u32) _InterlockedXor_acq((volatile long*) inCell, (long) inMask);
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            const u32 original = (u32) _InterlockedXor_acq((volatile long*) inCell, (long) inMask);
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return original;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #else
                    switch (inMemoryOrder) {
                        case RELAXED: break;
                        case ACQUIRE: break;
                        case RELEASE: break;
                        case ACQUIRE_RELEASE: break;
                        case SEQUENTIAL_CONSISTENT: break;
                        default: MACRO_ENFORCE(false);
                    }

                    return (u32) _InterlockedXor((volatile long*) inCell, (long) inMask);
                #endif
            #else
                return __atomic_fetch_xor(inCell, inMask, Internal::toNativeOrder(inMemoryOrder));
            #endif
        #else
            return __atomic_fetch_xor(inCell, inMask, Internal::toNativeOrder(inMemoryOrder));
        #endif
    }

    auto Atomic64_get(const u64* const inCell, const enum Atomic_MemoryOrder inMemoryOrder) -> u64 {
        MACRO_ENFORCE(inCell);

        #ifdef _WIN32
            #if defined(_MSC_VER) && !defined(__clang__)
                #if defined(_M_ARM64)
                    const u64 value = (u64) __iso_volatile_load64((const volatile LONG64*) inCell);
                    Internal::applyLoadBarrier(inMemoryOrder);
                    return value;
                #elif defined(_M_ARM)
                    switch (inMemoryOrder) {
                        case RELAXED: return (u64) _InterlockedCompareExchange64_nf((volatile LONG64*) inCell, 0, 0);
                        case ACQUIRE: return (u64) _InterlockedCompareExchange64_acq((volatile LONG64*) inCell, 0, 0);
                        case SEQUENTIAL_CONSISTENT: {
                            const u64 original = (u64) _InterlockedCompareExchange64_acq((volatile LONG64*) inCell, 0, 0);
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return original;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #else
                    #ifdef _M_IX86
                        const u64 value = (u64) _InterlockedCompareExchange64((volatile LONG64*) inCell, 0, 0);
                    #else
                        const u64 value = (u64) *((const volatile LONG64*) inCell);
                    #endif
                    Internal::applyLoadBarrier(inMemoryOrder);
                    return value;
                #endif
            #else
                switch (inMemoryOrder) {
                    case RELAXED: return __atomic_load_n(inCell, __ATOMIC_RELAXED);
                    case ACQUIRE: return __atomic_load_n(inCell, __ATOMIC_ACQUIRE);
                    case SEQUENTIAL_CONSISTENT: return __atomic_load_n(inCell, __ATOMIC_SEQ_CST);
                    default: MACRO_ENFORCE(false);
                }
            #endif
        #else
            switch (inMemoryOrder) {
                case RELAXED: return __atomic_load_n(inCell, __ATOMIC_RELAXED);
                case ACQUIRE: return __atomic_load_n(inCell, __ATOMIC_ACQUIRE);
                case SEQUENTIAL_CONSISTENT: return __atomic_load_n(inCell, __ATOMIC_SEQ_CST);
                default: MACRO_ENFORCE(false);
            }
        #endif
    }
    auto Atomic64_set(u64* const inCell, const u64 inReplacement, const enum Atomic_MemoryOrder inMemoryOrder) -> void {
        MACRO_ENFORCE(inCell);

        #ifdef _WIN32
            #if defined(_MSC_VER) && !defined(__clang__)
                #if defined(_M_ARM64)
                    switch (inMemoryOrder) {
                        case RELAXED: {
                            __iso_volatile_store64((volatile LONG64*) inCell, (LONG64) inReplacement);
                            break;
                        }
                        case RELEASE: {
                            Internal::applyStoreBarrier(inMemoryOrder);
                            __iso_volatile_store64((volatile LONG64*) inCell, (LONG64) inReplacement);
                            break;
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            Internal::applyStoreBarrier(inMemoryOrder);
                            __iso_volatile_store64((volatile LONG64*) inCell, (LONG64) inReplacement);
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            break;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #elif defined(_M_ARM)
                    switch (inMemoryOrder) {
                        case RELAXED: {
                            (void) _InterlockedExchange64_nf((volatile LONG64*) inCell, (LONG64) inReplacement);
                            break;
                        }
                        case RELEASE: {
                            (void) _InterlockedExchange64_rel((volatile LONG64*) inCell, (LONG64) inReplacement);
                            break;
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            (void) _InterlockedExchange64_rel((volatile LONG64*) inCell, (LONG64) inReplacement);
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            break;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #else
                    #ifdef _M_IX86
                        switch (inMemoryOrder) {
                            case RELAXED: {
                                (void) _InterlockedExchange64((volatile LONG64*) inCell, (LONG64) inReplacement);
                                break;
                            }
                            case RELEASE: {
                                (void) _InterlockedExchange64((volatile LONG64*) inCell, (LONG64) inReplacement);
                                break;
                            }
                            case SEQUENTIAL_CONSISTENT: {
                                (void) _InterlockedExchange64((volatile LONG64*) inCell, (LONG64) inReplacement);
                                break;
                            }
                            default: MACRO_ENFORCE(false);
                        }
                    #else
                        switch (inMemoryOrder) {
                            case RELAXED: {
                                *((volatile LONG64*) inCell) = (LONG64) inReplacement;
                                break;
                            }
                            case RELEASE: {
                                Internal::applyStoreBarrier(inMemoryOrder);
                                *((volatile LONG64*) inCell) = (LONG64) inReplacement;
                                break;
                            }
                            case SEQUENTIAL_CONSISTENT: {
                                (void) _InterlockedExchange64((volatile LONG64*) inCell, (LONG64) inReplacement);
                                break;
                            }
                            default: MACRO_ENFORCE(false);
                        }
                    #endif
                #endif
            #else
                switch (inMemoryOrder) {
                    case RELAXED: {
                        __atomic_store_n(inCell, inReplacement, __ATOMIC_RELAXED);
                        break;
                    }
                    case RELEASE: {
                        __atomic_store_n(inCell, inReplacement, __ATOMIC_RELEASE);
                        break;
                    }
                    case SEQUENTIAL_CONSISTENT: {
                        __atomic_store_n(inCell, inReplacement, __ATOMIC_SEQ_CST);
                        break;
                    }
                    default: MACRO_ENFORCE(false);
                }
            #endif
        #else
            switch (inMemoryOrder) {
                case RELAXED: {
                    __atomic_store_n(inCell, inReplacement, __ATOMIC_RELAXED);
                    break;
                }
                case RELEASE: {
                    __atomic_store_n(inCell, inReplacement, __ATOMIC_RELEASE);
                    break;
                }
                case SEQUENTIAL_CONSISTENT: {
                    __atomic_store_n(inCell, inReplacement, __ATOMIC_SEQ_CST);
                    break;
                }
                default: MACRO_ENFORCE(false);
            }
        #endif
    }
    auto Atomic64_setret(u64* const inCell, const u64 inReplacement, const enum Atomic_MemoryOrder inMemoryOrder) -> u64 {
        MACRO_ENFORCE(inCell);

        #ifdef _WIN32
            #if defined(_MSC_VER) && !defined(__clang__)
                #if defined(_M_ARM64)
                    switch (inMemoryOrder) {
                        case RELAXED: return (u64) _InterlockedExchange64_nf((volatile LONG64*) inCell, (LONG64) inReplacement);
                        case ACQUIRE: return (u64) _InterlockedExchange64_acq((volatile LONG64*) inCell, (LONG64) inReplacement);
                        case RELEASE: return (u64) _InterlockedExchange64_rel((volatile LONG64*) inCell, (LONG64) inReplacement);
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return (u64) _InterlockedExchange64_acq((volatile LONG64*) inCell, (LONG64) inReplacement);
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            const u64 original = (u64) _InterlockedExchange64_acq((volatile LONG64*) inCell, (LONG64) inReplacement);
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return original;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #elif defined(_M_ARM)
                    switch (inMemoryOrder) {
                        case RELAXED: return (u64) _InterlockedExchange64_nf((volatile LONG64*) inCell, (LONG64) inReplacement);
                        case ACQUIRE: return (u64) _InterlockedExchange64_acq((volatile LONG64*) inCell, (LONG64) inReplacement);
                        case RELEASE: return (u64) _InterlockedExchange64_rel((volatile LONG64*) inCell, (LONG64) inReplacement);
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return (u64) _InterlockedExchange64_acq((volatile LONG64*) inCell, (LONG64) inReplacement);
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            const u64 original = (u64) _InterlockedExchange64_acq((volatile LONG64*) inCell, (LONG64) inReplacement);
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return original;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #else
                    switch (inMemoryOrder) {
                        case RELAXED: break;
                        case ACQUIRE: break;
                        case RELEASE: break;
                        case ACQUIRE_RELEASE: break;
                        case SEQUENTIAL_CONSISTENT: break;
                        default: MACRO_ENFORCE(false);
                    }

                    return (u64) _InterlockedExchange64((volatile LONG64*) inCell, (LONG64) inReplacement);
                #endif
            #else
                return __atomic_exchange_n(inCell, inReplacement, Internal::toNativeOrder(inMemoryOrder));
            #endif
        #else
            return __atomic_exchange_n(inCell, inReplacement, Internal::toNativeOrder(inMemoryOrder));
        #endif
    }
    auto Atomic64_tryset(u64* const inCell, const u64 inReplacement, const u64 inAssumption, const enum Atomic_MemoryOrder inMemoryOrder) -> bool {
        MACRO_ENFORCE(inCell);

        #ifdef _WIN32
            #if defined(_MSC_VER) && !defined(__clang__)
                #if defined(_M_ARM64)
                    switch (inMemoryOrder) {
                        case RELAXED: {
                            const u64 original = (u64) _InterlockedCompareExchange64_nf((volatile LONG64*) inCell, (LONG64) inReplacement, (LONG64) inAssumption);
                            return original == inAssumption;
                        }
                        case ACQUIRE: {
                            const u64 original = (u64) _InterlockedCompareExchange64_acq((volatile LONG64*) inCell, (LONG64) inReplacement, (LONG64) inAssumption);
                            return original == inAssumption;
                        }
                        case RELEASE: {
                            const u64 original = (u64) _InterlockedCompareExchange64_rel((volatile LONG64*) inCell, (LONG64) inReplacement, (LONG64) inAssumption);
                            return original == inAssumption;
                        }
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            const u64 original = (u64) _InterlockedCompareExchange64_acq((volatile LONG64*) inCell, (LONG64) inReplacement, (LONG64) inAssumption);
                            return original == inAssumption;
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            const u64 original = (u64) _InterlockedCompareExchange64_acq((volatile LONG64*) inCell, (LONG64) inReplacement, (LONG64) inAssumption);
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return original == inAssumption;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #elif defined(_M_ARM)
                    switch (inMemoryOrder) {
                        case RELAXED: {
                            const u64 original = (u64) _InterlockedCompareExchange64_nf((volatile LONG64*) inCell, (LONG64) inReplacement, (LONG64) inAssumption);
                            return original == inAssumption;
                        }
                        case ACQUIRE: {
                            const u64 original = (u64) _InterlockedCompareExchange64_acq((volatile LONG64*) inCell, (LONG64) inReplacement, (LONG64) inAssumption);
                            return original == inAssumption;
                        }
                        case RELEASE: {
                            const u64 original = (u64) _InterlockedCompareExchange64_rel((volatile LONG64*) inCell, (LONG64) inReplacement, (LONG64) inAssumption);
                            return original == inAssumption;
                        }
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            const u64 original = (u64) _InterlockedCompareExchange64_acq((volatile LONG64*) inCell, (LONG64) inReplacement, (LONG64) inAssumption);
                            return original == inAssumption;
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            const u64 original = (u64) _InterlockedCompareExchange64_acq((volatile LONG64*) inCell, (LONG64) inReplacement, (LONG64) inAssumption);
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return original == inAssumption;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #else
                    switch (inMemoryOrder) {
                        case RELAXED: break;
                        case ACQUIRE: break;
                        case RELEASE: break;
                        case ACQUIRE_RELEASE: break;
                        case SEQUENTIAL_CONSISTENT: break;
                        default: MACRO_ENFORCE(false);
                    }

                    const u64 original = (u64) _InterlockedCompareExchange64((volatile LONG64*) inCell, (LONG64) inReplacement, (LONG64) inAssumption);
                    return original == inAssumption;
                #endif
            #else
                u64 assumption = inAssumption;
                return __atomic_compare_exchange_n(inCell, &assumption, inReplacement, false, Internal::toNativeOrder(inMemoryOrder), Internal::toNativeFailureOrder(inMemoryOrder));
            #endif
        #else
            u64 assumption = inAssumption;
            return __atomic_compare_exchange_n(inCell, &assumption, inReplacement, false, Internal::toNativeOrder(inMemoryOrder), Internal::toNativeFailureOrder(inMemoryOrder));
        #endif
    }
    auto Atomic64_trysetret(u64* const inCell, const u64 inReplacement, const u64 inAssumption, const enum Atomic_MemoryOrder inMemoryOrder) -> u64 {
        MACRO_ENFORCE(inCell);

        #ifdef _WIN32
            #if defined(_MSC_VER) && !defined(__clang__)
                #if defined(_M_ARM64)
                    switch (inMemoryOrder) {
                        case RELAXED: return (u64) _InterlockedCompareExchange64_nf((volatile LONG64*) inCell, (LONG64) inReplacement, (LONG64) inAssumption);
                        case ACQUIRE: return (u64) _InterlockedCompareExchange64_acq((volatile LONG64*) inCell, (LONG64) inReplacement, (LONG64) inAssumption);
                        case RELEASE: return (u64) _InterlockedCompareExchange64_rel((volatile LONG64*) inCell, (LONG64) inReplacement, (LONG64) inAssumption);
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return (u64) _InterlockedCompareExchange64_acq((volatile LONG64*) inCell, (LONG64) inReplacement, (LONG64) inAssumption);
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            const u64 original = (u64) _InterlockedCompareExchange64_acq((volatile LONG64*) inCell, (LONG64) inReplacement, (LONG64) inAssumption);
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return original;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #elif defined(_M_ARM)
                    switch (inMemoryOrder) {
                        case RELAXED: return (u64) _InterlockedCompareExchange64_nf((volatile LONG64*) inCell, (LONG64) inReplacement, (LONG64) inAssumption);
                        case ACQUIRE: return (u64) _InterlockedCompareExchange64_acq((volatile LONG64*) inCell, (LONG64) inReplacement, (LONG64) inAssumption);
                        case RELEASE: return (u64) _InterlockedCompareExchange64_rel((volatile LONG64*) inCell, (LONG64) inReplacement, (LONG64) inAssumption);
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return (u64) _InterlockedCompareExchange64_acq((volatile LONG64*) inCell, (LONG64) inReplacement, (LONG64) inAssumption);
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            const u64 original = (u64) _InterlockedCompareExchange64_acq((volatile LONG64*) inCell, (LONG64) inReplacement, (LONG64) inAssumption);
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return original;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #else
                    switch (inMemoryOrder) {
                        case RELAXED: break;
                        case ACQUIRE: break;
                        case RELEASE: break;
                        case ACQUIRE_RELEASE: break;
                        case SEQUENTIAL_CONSISTENT: break;
                        default: MACRO_ENFORCE(false);
                    }

                    return (u64) _InterlockedCompareExchange64((volatile LONG64*) inCell, (LONG64) inReplacement, (LONG64) inAssumption);
                #endif
            #else
                u64 assumption = inAssumption;
                (void) __atomic_compare_exchange_n(inCell, &assumption, inReplacement, false, Internal::toNativeOrder(inMemoryOrder), Internal::toNativeFailureOrder(inMemoryOrder));
                return assumption;
            #endif
        #else
            u64 assumption = inAssumption;
            (void) __atomic_compare_exchange_n(inCell, &assumption, inReplacement, false, Internal::toNativeOrder(inMemoryOrder), Internal::toNativeFailureOrder(inMemoryOrder));
            return assumption;
        #endif
    }
    auto Atomic64_add(u64* const inCell, const u64 inDelta, const enum Atomic_MemoryOrder inMemoryOrder) -> void {
        MACRO_ENFORCE(inCell);

        #ifdef _WIN32
            #if defined(_MSC_VER) && !defined(__clang__)
                #if defined(_M_ARM64)
                    switch (inMemoryOrder) {
                        case RELAXED: {
                            (void) _InterlockedExchangeAdd64_nf((volatile LONG64*) inCell, (LONG64) inDelta);
                            break;
                        }
                        case ACQUIRE: {
                            (void) _InterlockedExchangeAdd64_acq((volatile LONG64*) inCell, (LONG64) inDelta);
                            break;
                        }
                        case RELEASE: {
                            (void) _InterlockedExchangeAdd64_rel((volatile LONG64*) inCell, (LONG64) inDelta);
                            break;
                        }
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            (void) _InterlockedExchangeAdd64_acq((volatile LONG64*) inCell, (LONG64) inDelta);
                            break;
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            (void) _InterlockedExchangeAdd64_acq((volatile LONG64*) inCell, (LONG64) inDelta);
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            break;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #elif defined(_M_ARM)
                    switch (inMemoryOrder) {
                        case RELAXED: {
                            (void) _InterlockedExchangeAdd64_nf((volatile LONG64*) inCell, (LONG64) inDelta);
                            break;
                        }
                        case ACQUIRE: {
                            (void) _InterlockedExchangeAdd64_acq((volatile LONG64*) inCell, (LONG64) inDelta);
                            break;
                        }
                        case RELEASE: {
                            (void) _InterlockedExchangeAdd64_rel((volatile LONG64*) inCell, (LONG64) inDelta);
                            break;
                        }
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            (void) _InterlockedExchangeAdd64_acq((volatile LONG64*) inCell, (LONG64) inDelta);
                            break;
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            (void) _InterlockedExchangeAdd64_acq((volatile LONG64*) inCell, (LONG64) inDelta);
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            break;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #else
                    switch (inMemoryOrder) {
                        case RELAXED: break;
                        case ACQUIRE: break;
                        case RELEASE: break;
                        case ACQUIRE_RELEASE: break;
                        case SEQUENTIAL_CONSISTENT: break;
                        default: MACRO_ENFORCE(false);
                    }

                    (void) _InterlockedExchangeAdd64((volatile LONG64*) inCell, (LONG64) inDelta);
                #endif
            #else
                (void) __atomic_fetch_add(inCell, inDelta, Internal::toNativeOrder(inMemoryOrder));
            #endif
        #else
            (void) __atomic_fetch_add(inCell, inDelta, Internal::toNativeOrder(inMemoryOrder));
        #endif
    }
    auto Atomic64_addret(u64* const inCell, const u64 inDelta, const enum Atomic_MemoryOrder inMemoryOrder) -> u64 {
        MACRO_ENFORCE(inCell);

        #ifdef _WIN32
            #if defined(_MSC_VER) && !defined(__clang__)
                #if defined(_M_ARM64)
                    switch (inMemoryOrder) {
                        case RELAXED: return (u64) _InterlockedExchangeAdd64_nf((volatile LONG64*) inCell, (LONG64) inDelta);
                        case ACQUIRE: return (u64) _InterlockedExchangeAdd64_acq((volatile LONG64*) inCell, (LONG64) inDelta);
                        case RELEASE: return (u64) _InterlockedExchangeAdd64_rel((volatile LONG64*) inCell, (LONG64) inDelta);
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return (u64) _InterlockedExchangeAdd64_acq((volatile LONG64*) inCell, (LONG64) inDelta);
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            const u64 original = (u64) _InterlockedExchangeAdd64_acq((volatile LONG64*) inCell, (LONG64) inDelta);
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return original;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #elif defined(_M_ARM)
                    switch (inMemoryOrder) {
                        case RELAXED: return (u64) _InterlockedExchangeAdd64_nf((volatile LONG64*) inCell, (LONG64) inDelta);
                        case ACQUIRE: return (u64) _InterlockedExchangeAdd64_acq((volatile LONG64*) inCell, (LONG64) inDelta);
                        case RELEASE: return (u64) _InterlockedExchangeAdd64_rel((volatile LONG64*) inCell, (LONG64) inDelta);
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return (u64) _InterlockedExchangeAdd64_acq((volatile LONG64*) inCell, (LONG64) inDelta);
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            const u64 original = (u64) _InterlockedExchangeAdd64_acq((volatile LONG64*) inCell, (LONG64) inDelta);
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return original;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #else
                    switch (inMemoryOrder) {
                        case RELAXED: break;
                        case ACQUIRE: break;
                        case RELEASE: break;
                        case ACQUIRE_RELEASE: break;
                        case SEQUENTIAL_CONSISTENT: break;
                        default: MACRO_ENFORCE(false);
                    }

                    return (u64) _InterlockedExchangeAdd64((volatile LONG64*) inCell, (LONG64) inDelta);
                #endif
            #else
                return __atomic_fetch_add(inCell, inDelta, Internal::toNativeOrder(inMemoryOrder));
            #endif
        #else
            return __atomic_fetch_add(inCell, inDelta, Internal::toNativeOrder(inMemoryOrder));
        #endif
    }
    auto Atomic64_sub(u64* const inCell, const u64 inDelta, const enum Atomic_MemoryOrder inMemoryOrder) -> void {
        MACRO_ENFORCE(inCell);

        #ifdef _WIN32
            #if defined(_MSC_VER) && !defined(__clang__)
                #if defined(_M_ARM64)
                    switch (inMemoryOrder) {
                        case RELAXED: {
                            (void) _InterlockedExchangeAdd64_nf((volatile LONG64*) inCell, (LONG64) (0 - inDelta));
                            break;
                        }
                        case ACQUIRE: {
                            (void) _InterlockedExchangeAdd64_acq((volatile LONG64*) inCell, (LONG64) (0 - inDelta));
                            break;
                        }
                        case RELEASE: {
                            (void) _InterlockedExchangeAdd64_rel((volatile LONG64*) inCell, (LONG64) (0 - inDelta));
                            break;
                        }
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            (void) _InterlockedExchangeAdd64_acq((volatile LONG64*) inCell, (LONG64) (0 - inDelta));
                            break;
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            (void) _InterlockedExchangeAdd64_acq((volatile LONG64*) inCell, (LONG64) (0 - inDelta));
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            break;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #elif defined(_M_ARM)
                    switch (inMemoryOrder) {
                        case RELAXED: {
                            (void) _InterlockedExchangeAdd64_nf((volatile LONG64*) inCell, (LONG64) (0 - inDelta));
                            break;
                        }
                        case ACQUIRE: {
                            (void) _InterlockedExchangeAdd64_acq((volatile LONG64*) inCell, (LONG64) (0 - inDelta));
                            break;
                        }
                        case RELEASE: {
                            (void) _InterlockedExchangeAdd64_rel((volatile LONG64*) inCell, (LONG64) (0 - inDelta));
                            break;
                        }
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            (void) _InterlockedExchangeAdd64_acq((volatile LONG64*) inCell, (LONG64) (0 - inDelta));
                            break;
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            (void) _InterlockedExchangeAdd64_acq((volatile LONG64*) inCell, (LONG64) (0 - inDelta));
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            break;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #else
                    switch (inMemoryOrder) {
                        case RELAXED: break;
                        case ACQUIRE: break;
                        case RELEASE: break;
                        case ACQUIRE_RELEASE: break;
                        case SEQUENTIAL_CONSISTENT: break;
                        default: MACRO_ENFORCE(false);
                    }

                    (void) _InterlockedExchangeAdd64((volatile LONG64*) inCell, (LONG64) (0 - inDelta));
                #endif
            #else
                (void) __atomic_fetch_sub(inCell, inDelta, Internal::toNativeOrder(inMemoryOrder));
            #endif
        #else
            (void) __atomic_fetch_sub(inCell, inDelta, Internal::toNativeOrder(inMemoryOrder));
        #endif
    }
    auto Atomic64_subret(u64* const inCell, const u64 inDelta, const enum Atomic_MemoryOrder inMemoryOrder) -> u64 {
        MACRO_ENFORCE(inCell);

        #ifdef _WIN32
            #if defined(_MSC_VER) && !defined(__clang__)
                #if defined(_M_ARM64)
                    switch (inMemoryOrder) {
                        case RELAXED: return (u64) _InterlockedExchangeAdd64_nf((volatile LONG64*) inCell, (LONG64) (0 - inDelta));
                        case ACQUIRE: return (u64) _InterlockedExchangeAdd64_acq((volatile LONG64*) inCell, (LONG64) (0 - inDelta));
                        case RELEASE: return (u64) _InterlockedExchangeAdd64_rel((volatile LONG64*) inCell, (LONG64) (0 - inDelta));
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return (u64) _InterlockedExchangeAdd64_acq((volatile LONG64*) inCell, (LONG64) (0 - inDelta));
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            const u64 original = (u64) _InterlockedExchangeAdd64_acq((volatile LONG64*) inCell, (LONG64) (0 - inDelta));
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return original;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #elif defined(_M_ARM)
                    switch (inMemoryOrder) {
                        case RELAXED: return (u64) _InterlockedExchangeAdd64_nf((volatile LONG64*) inCell, (LONG64) (0 - inDelta));
                        case ACQUIRE: return (u64) _InterlockedExchangeAdd64_acq((volatile LONG64*) inCell, (LONG64) (0 - inDelta));
                        case RELEASE: return (u64) _InterlockedExchangeAdd64_rel((volatile LONG64*) inCell, (LONG64) (0 - inDelta));
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return (u64) _InterlockedExchangeAdd64_acq((volatile LONG64*) inCell, (LONG64) (0 - inDelta));
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            const u64 original = (u64) _InterlockedExchangeAdd64_acq((volatile LONG64*) inCell, (LONG64) (0 - inDelta));
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return original;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #else
                    switch (inMemoryOrder) {
                        case RELAXED: break;
                        case ACQUIRE: break;
                        case RELEASE: break;
                        case ACQUIRE_RELEASE: break;
                        case SEQUENTIAL_CONSISTENT: break;
                        default: MACRO_ENFORCE(false);
                    }

                    return (u64) _InterlockedExchangeAdd64((volatile LONG64*) inCell, (LONG64) (0 - inDelta));
                #endif
            #else
                return __atomic_fetch_sub(inCell, inDelta, Internal::toNativeOrder(inMemoryOrder));
            #endif
        #else
            return __atomic_fetch_sub(inCell, inDelta, Internal::toNativeOrder(inMemoryOrder));
        #endif
    }
    auto Atomic64_and(u64* const inCell, const u64 inMask, const enum Atomic_MemoryOrder inMemoryOrder) -> void {
        MACRO_ENFORCE(inCell);

        #ifdef _WIN32
            #if defined(_MSC_VER) && !defined(__clang__)
                #if defined(_M_ARM64)
                    switch (inMemoryOrder) {
                        case RELAXED: {
                            (void) _InterlockedAnd64_nf((volatile LONG64*) inCell, (LONG64) inMask);
                            break;
                        }
                        case ACQUIRE: {
                            (void) _InterlockedAnd64_acq((volatile LONG64*) inCell, (LONG64) inMask);
                            break;
                        }
                        case RELEASE: {
                            (void) _InterlockedAnd64_rel((volatile LONG64*) inCell, (LONG64) inMask);
                            break;
                        }
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            (void) _InterlockedAnd64_acq((volatile LONG64*) inCell, (LONG64) inMask);
                            break;
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            (void) _InterlockedAnd64_acq((volatile LONG64*) inCell, (LONG64) inMask);
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            break;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #elif defined(_M_ARM)
                    switch (inMemoryOrder) {
                        case RELAXED: {
                            (void) _InterlockedAnd64_nf((volatile LONG64*) inCell, (LONG64) inMask);
                            break;
                        }
                        case ACQUIRE: {
                            (void) _InterlockedAnd64_acq((volatile LONG64*) inCell, (LONG64) inMask);
                            break;
                        }
                        case RELEASE: {
                            (void) _InterlockedAnd64_rel((volatile LONG64*) inCell, (LONG64) inMask);
                            break;
                        }
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            (void) _InterlockedAnd64_acq((volatile LONG64*) inCell, (LONG64) inMask);
                            break;
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            (void) _InterlockedAnd64_acq((volatile LONG64*) inCell, (LONG64) inMask);
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            break;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #else
                    switch (inMemoryOrder) {
                        case RELAXED: break;
                        case ACQUIRE: break;
                        case RELEASE: break;
                        case ACQUIRE_RELEASE: break;
                        case SEQUENTIAL_CONSISTENT: break;
                        default: MACRO_ENFORCE(false);
                    }

                    (void) _InterlockedAnd64((volatile LONG64*) inCell, (LONG64) inMask);
                #endif
            #else
                (void) __atomic_fetch_and(inCell, inMask, Internal::toNativeOrder(inMemoryOrder));
            #endif
        #else
            (void) __atomic_fetch_and(inCell, inMask, Internal::toNativeOrder(inMemoryOrder));
        #endif
    }
    auto Atomic64_andret(u64* const inCell, const u64 inMask, const enum Atomic_MemoryOrder inMemoryOrder) -> u64 {
        MACRO_ENFORCE(inCell);

        #ifdef _WIN32
            #if defined(_MSC_VER) && !defined(__clang__)
                #if defined(_M_ARM64)
                    switch (inMemoryOrder) {
                        case RELAXED: return (u64) _InterlockedAnd64_nf((volatile LONG64*) inCell, (LONG64) inMask);
                        case ACQUIRE: return (u64) _InterlockedAnd64_acq((volatile LONG64*) inCell, (LONG64) inMask);
                        case RELEASE: return (u64) _InterlockedAnd64_rel((volatile LONG64*) inCell, (LONG64) inMask);
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return (u64) _InterlockedAnd64_acq((volatile LONG64*) inCell, (LONG64) inMask);
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            const u64 original = (u64) _InterlockedAnd64_acq((volatile LONG64*) inCell, (LONG64) inMask);
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return original;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #elif defined(_M_ARM)
                    switch (inMemoryOrder) {
                        case RELAXED: return (u64) _InterlockedAnd64_nf((volatile LONG64*) inCell, (LONG64) inMask);
                        case ACQUIRE: return (u64) _InterlockedAnd64_acq((volatile LONG64*) inCell, (LONG64) inMask);
                        case RELEASE: return (u64) _InterlockedAnd64_rel((volatile LONG64*) inCell, (LONG64) inMask);
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return (u64) _InterlockedAnd64_acq((volatile LONG64*) inCell, (LONG64) inMask);
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            const u64 original = (u64) _InterlockedAnd64_acq((volatile LONG64*) inCell, (LONG64) inMask);
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return original;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #else
                    switch (inMemoryOrder) {
                        case RELAXED: break;
                        case ACQUIRE: break;
                        case RELEASE: break;
                        case ACQUIRE_RELEASE: break;
                        case SEQUENTIAL_CONSISTENT: break;
                        default: MACRO_ENFORCE(false);
                    }

                    return (u64) _InterlockedAnd64((volatile LONG64*) inCell, (LONG64) inMask);
                #endif
            #else
                return __atomic_fetch_and(inCell, inMask, Internal::toNativeOrder(inMemoryOrder));
            #endif
        #else
            return __atomic_fetch_and(inCell, inMask, Internal::toNativeOrder(inMemoryOrder));
        #endif
    }
    auto Atomic64_or(u64* const inCell, const u64 inMask, const enum Atomic_MemoryOrder inMemoryOrder) -> void {
        MACRO_ENFORCE(inCell);

        #ifdef _WIN32
            #if defined(_MSC_VER) && !defined(__clang__)
                #if defined(_M_ARM64)
                    switch (inMemoryOrder) {
                        case RELAXED: {
                            (void) _InterlockedOr64_nf((volatile LONG64*) inCell, (LONG64) inMask);
                            break;
                        }
                        case ACQUIRE: {
                            (void) _InterlockedOr64_acq((volatile LONG64*) inCell, (LONG64) inMask);
                            break;
                        }
                        case RELEASE: {
                            (void) _InterlockedOr64_rel((volatile LONG64*) inCell, (LONG64) inMask);
                            break;
                        }
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            (void) _InterlockedOr64_acq((volatile LONG64*) inCell, (LONG64) inMask);
                            break;
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            (void) _InterlockedOr64_acq((volatile LONG64*) inCell, (LONG64) inMask);
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            break;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #elif defined(_M_ARM)
                    switch (inMemoryOrder) {
                        case RELAXED: {
                            (void) _InterlockedOr64_nf((volatile LONG64*) inCell, (LONG64) inMask);
                            break;
                        }
                        case ACQUIRE: {
                            (void) _InterlockedOr64_acq((volatile LONG64*) inCell, (LONG64) inMask);
                            break;
                        }
                        case RELEASE: {
                            (void) _InterlockedOr64_rel((volatile LONG64*) inCell, (LONG64) inMask);
                            break;
                        }
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            (void) _InterlockedOr64_acq((volatile LONG64*) inCell, (LONG64) inMask);
                            break;
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            (void) _InterlockedOr64_acq((volatile LONG64*) inCell, (LONG64) inMask);
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            break;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #else
                    switch (inMemoryOrder) {
                        case RELAXED: break;
                        case ACQUIRE: break;
                        case RELEASE: break;
                        case ACQUIRE_RELEASE: break;
                        case SEQUENTIAL_CONSISTENT: break;
                        default: MACRO_ENFORCE(false);
                    }

                    (void) _InterlockedOr64((volatile LONG64*) inCell, (LONG64) inMask);
                #endif
            #else
                (void) __atomic_fetch_or(inCell, inMask, Internal::toNativeOrder(inMemoryOrder));
            #endif
        #else
            (void) __atomic_fetch_or(inCell, inMask, Internal::toNativeOrder(inMemoryOrder));
        #endif
    }
    auto Atomic64_orret(u64* const inCell, const u64 inMask, const enum Atomic_MemoryOrder inMemoryOrder) -> u64 {
        MACRO_ENFORCE(inCell);

        #ifdef _WIN32
            #if defined(_MSC_VER) && !defined(__clang__)
                #if defined(_M_ARM64)
                    switch (inMemoryOrder) {
                        case RELAXED: return (u64) _InterlockedOr64_nf((volatile LONG64*) inCell, (LONG64) inMask);
                        case ACQUIRE: return (u64) _InterlockedOr64_acq((volatile LONG64*) inCell, (LONG64) inMask);
                        case RELEASE: return (u64) _InterlockedOr64_rel((volatile LONG64*) inCell, (LONG64) inMask);
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return (u64) _InterlockedOr64_acq((volatile LONG64*) inCell, (LONG64) inMask);
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            const u64 original = (u64) _InterlockedOr64_acq((volatile LONG64*) inCell, (LONG64) inMask);
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return original;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #elif defined(_M_ARM)
                    switch (inMemoryOrder) {
                        case RELAXED: return (u64) _InterlockedOr64_nf((volatile LONG64*) inCell, (LONG64) inMask);
                        case ACQUIRE: return (u64) _InterlockedOr64_acq((volatile LONG64*) inCell, (LONG64) inMask);
                        case RELEASE: return (u64) _InterlockedOr64_rel((volatile LONG64*) inCell, (LONG64) inMask);
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return (u64) _InterlockedOr64_acq((volatile LONG64*) inCell, (LONG64) inMask);
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            const u64 original = (u64) _InterlockedOr64_acq((volatile LONG64*) inCell, (LONG64) inMask);
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return original;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #else
                    switch (inMemoryOrder) {
                        case RELAXED: break;
                        case ACQUIRE: break;
                        case RELEASE: break;
                        case ACQUIRE_RELEASE: break;
                        case SEQUENTIAL_CONSISTENT: break;
                        default: MACRO_ENFORCE(false);
                    }

                    return (u64) _InterlockedOr64((volatile LONG64*) inCell, (LONG64) inMask);
                #endif
            #else
                return __atomic_fetch_or(inCell, inMask, Internal::toNativeOrder(inMemoryOrder));
            #endif
        #else
            return __atomic_fetch_or(inCell, inMask, Internal::toNativeOrder(inMemoryOrder));
        #endif
    }
    auto Atomic64_xor(u64* const inCell, const u64 inMask, const enum Atomic_MemoryOrder inMemoryOrder) -> void {
        MACRO_ENFORCE(inCell);

        #ifdef _WIN32
            #if defined(_MSC_VER) && !defined(__clang__)
                #if defined(_M_ARM64)
                    switch (inMemoryOrder) {
                        case RELAXED: {
                            (void) _InterlockedXor64_nf((volatile LONG64*) inCell, (LONG64) inMask);
                            break;
                        }
                        case ACQUIRE: {
                            (void) _InterlockedXor64_acq((volatile LONG64*) inCell, (LONG64) inMask);
                            break;
                        }
                        case RELEASE: {
                            (void) _InterlockedXor64_rel((volatile LONG64*) inCell, (LONG64) inMask);
                            break;
                        }
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            (void) _InterlockedXor64_acq((volatile LONG64*) inCell, (LONG64) inMask);
                            break;
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            (void) _InterlockedXor64_acq((volatile LONG64*) inCell, (LONG64) inMask);
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            break;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #elif defined(_M_ARM)
                    switch (inMemoryOrder) {
                        case RELAXED: {
                            (void) _InterlockedXor64_nf((volatile LONG64*) inCell, (LONG64) inMask);
                            break;
                        }
                        case ACQUIRE: {
                            (void) _InterlockedXor64_acq((volatile LONG64*) inCell, (LONG64) inMask);
                            break;
                        }
                        case RELEASE: {
                            (void) _InterlockedXor64_rel((volatile LONG64*) inCell, (LONG64) inMask);
                            break;
                        }
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            (void) _InterlockedXor64_acq((volatile LONG64*) inCell, (LONG64) inMask);
                            break;
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            (void) _InterlockedXor64_acq((volatile LONG64*) inCell, (LONG64) inMask);
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            break;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #else
                    switch (inMemoryOrder) {
                        case RELAXED: break;
                        case ACQUIRE: break;
                        case RELEASE: break;
                        case ACQUIRE_RELEASE: break;
                        case SEQUENTIAL_CONSISTENT: break;
                        default: MACRO_ENFORCE(false);
                    }

                    (void) _InterlockedXor64((volatile LONG64*) inCell, (LONG64) inMask);
                #endif
            #else
                (void) __atomic_fetch_xor(inCell, inMask, Internal::toNativeOrder(inMemoryOrder));
            #endif
        #else
            (void) __atomic_fetch_xor(inCell, inMask, Internal::toNativeOrder(inMemoryOrder));
        #endif
    }
    auto Atomic64_xorret(u64* const inCell, const u64 inMask, const enum Atomic_MemoryOrder inMemoryOrder) -> u64 {
        MACRO_ENFORCE(inCell);

        #ifdef _WIN32
            #if defined(_MSC_VER) && !defined(__clang__)
                #if defined(_M_ARM64)
                    switch (inMemoryOrder) {
                        case RELAXED: return (u64) _InterlockedXor64_nf((volatile LONG64*) inCell, (LONG64) inMask);
                        case ACQUIRE: return (u64) _InterlockedXor64_acq((volatile LONG64*) inCell, (LONG64) inMask);
                        case RELEASE: return (u64) _InterlockedXor64_rel((volatile LONG64*) inCell, (LONG64) inMask);
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return (u64) _InterlockedXor64_acq((volatile LONG64*) inCell, (LONG64) inMask);
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            const u64 original = (u64) _InterlockedXor64_acq((volatile LONG64*) inCell, (LONG64) inMask);
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return original;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #elif defined(_M_ARM)
                    switch (inMemoryOrder) {
                        case RELAXED: return (u64) _InterlockedXor64_nf((volatile LONG64*) inCell, (LONG64) inMask);
                        case ACQUIRE: return (u64) _InterlockedXor64_acq((volatile LONG64*) inCell, (LONG64) inMask);
                        case RELEASE: return (u64) _InterlockedXor64_rel((volatile LONG64*) inCell, (LONG64) inMask);
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return (u64) _InterlockedXor64_acq((volatile LONG64*) inCell, (LONG64) inMask);
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            const u64 original = (u64) _InterlockedXor64_acq((volatile LONG64*) inCell, (LONG64) inMask);
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return original;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #else
                    switch (inMemoryOrder) {
                        case RELAXED: break;
                        case ACQUIRE: break;
                        case RELEASE: break;
                        case ACQUIRE_RELEASE: break;
                        case SEQUENTIAL_CONSISTENT: break;
                        default: MACRO_ENFORCE(false);
                    }

                    return (u64) _InterlockedXor64((volatile LONG64*) inCell, (LONG64) inMask);
                #endif
            #else
                return __atomic_fetch_xor(inCell, inMask, Internal::toNativeOrder(inMemoryOrder));
            #endif
        #else
            return __atomic_fetch_xor(inCell, inMask, Internal::toNativeOrder(inMemoryOrder));
        #endif
    }

    auto AtomicPtr_get(void* const* const inCell, const enum Atomic_MemoryOrder inMemoryOrder) -> void* {
        MACRO_ENFORCE(inCell);

        #ifdef _WIN32
            #if defined(_MSC_VER) && !defined(__clang__)
                #if defined(_M_ARM64)
                    void* const value = (void*) __iso_volatile_load64((const volatile LONG64*) inCell);
                    Internal::applyLoadBarrier(inMemoryOrder);
                    return value;
                #elif defined(_M_ARM)
                    void* const value = (void*) __iso_volatile_load32((const volatile __int32*) inCell);
                    Internal::applyLoadBarrier(inMemoryOrder);
                    return value;
                #else
                    void* const value = *((void* const volatile*) inCell);
                    Internal::applyLoadBarrier(inMemoryOrder);
                    return value;
                #endif
            #else
                switch (inMemoryOrder) {
                    case RELAXED: return __atomic_load_n(const_cast<void**>(inCell), __ATOMIC_RELAXED);
                    case ACQUIRE: return __atomic_load_n(const_cast<void**>(inCell), __ATOMIC_ACQUIRE);
                    case SEQUENTIAL_CONSISTENT: return __atomic_load_n(const_cast<void**>(inCell), __ATOMIC_SEQ_CST);
                    default: MACRO_ENFORCE(false);
                }
            #endif
        #else
            switch (inMemoryOrder) {
                case RELAXED: return __atomic_load_n(const_cast<void**>(inCell), __ATOMIC_RELAXED);
                case ACQUIRE: return __atomic_load_n(const_cast<void**>(inCell), __ATOMIC_ACQUIRE);
                case SEQUENTIAL_CONSISTENT: return __atomic_load_n(const_cast<void**>(inCell), __ATOMIC_SEQ_CST);
                default: MACRO_ENFORCE(false);
            }
        #endif
    }
    auto AtomicPtr_set(void** const inCell, void* const inReplacement, const enum Atomic_MemoryOrder inMemoryOrder) -> void {
        MACRO_ENFORCE(inCell);

        #ifdef _WIN32
            #if defined(_MSC_VER) && !defined(__clang__)
                #if defined(_M_ARM64)
                    switch (inMemoryOrder) {
                        case RELAXED: {
                            __iso_volatile_store64((volatile LONG64*) inCell, (LONG64) inReplacement);
                            break;
                        }
                        case RELEASE: {
                            Internal::applyStoreBarrier(inMemoryOrder);
                            __iso_volatile_store64((volatile LONG64*) inCell, (LONG64) inReplacement);
                            break;
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            Internal::applyStoreBarrier(inMemoryOrder);
                            __iso_volatile_store64((volatile LONG64*) inCell, (LONG64) inReplacement);
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            break;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #elif defined(_M_ARM)
                    switch (inMemoryOrder) {
                        case RELAXED: {
                            __iso_volatile_store32((volatile __int32*) inCell, (__int32) inReplacement);
                            break;
                        }
                        case RELEASE: {
                            Internal::applyStoreBarrier(inMemoryOrder);
                            __iso_volatile_store32((volatile __int32*) inCell, (__int32) inReplacement);
                            break;
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            Internal::applyStoreBarrier(inMemoryOrder);
                            __iso_volatile_store32((volatile __int32*) inCell, (__int32) inReplacement);
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            break;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #else
                    switch (inMemoryOrder) {
                        case RELAXED: {
                            *((void* volatile*) inCell) = inReplacement;
                            break;
                        }
                        case RELEASE: {
                            Internal::applyStoreBarrier(inMemoryOrder);
                            *((void* volatile*) inCell) = inReplacement;
                            break;
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            (void) _InterlockedExchangePointer((void* volatile*) inCell, inReplacement);
                            break;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #endif
            #else
                switch (inMemoryOrder) {
                    case RELAXED: {
                        __atomic_store_n(inCell, inReplacement, __ATOMIC_RELAXED);
                        break;
                    }
                    case RELEASE: {
                        __atomic_store_n(inCell, inReplacement, __ATOMIC_RELEASE);
                        break;
                    }
                    case SEQUENTIAL_CONSISTENT: {
                        __atomic_store_n(inCell, inReplacement, __ATOMIC_SEQ_CST);
                        break;
                    }
                    default: MACRO_ENFORCE(false);
                }
            #endif
        #else
            switch (inMemoryOrder) {
                case RELAXED: {
                    __atomic_store_n(inCell, inReplacement, __ATOMIC_RELAXED);
                    break;
                }
                case RELEASE: {
                    __atomic_store_n(inCell, inReplacement, __ATOMIC_RELEASE);
                    break;
                }
                case SEQUENTIAL_CONSISTENT: {
                    __atomic_store_n(inCell, inReplacement, __ATOMIC_SEQ_CST);
                    break;
                }
                default: MACRO_ENFORCE(false);
            }
        #endif
    }
    auto AtomicPtr_setret(void** const inCell, void* const inReplacement, const enum Atomic_MemoryOrder inMemoryOrder) -> void* {
        MACRO_ENFORCE(inCell);

        #ifdef _WIN32
            #if defined(_MSC_VER) && !defined(__clang__)
                #if defined(_M_ARM64)
                    switch (inMemoryOrder) {
                        case RELAXED: return _InterlockedExchangePointer_nf((void* volatile*) inCell, inReplacement);
                        case ACQUIRE: return _InterlockedExchangePointer_acq((void* volatile*) inCell, inReplacement);
                        case RELEASE: return _InterlockedExchangePointer_rel((void* volatile*) inCell, inReplacement);
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return _InterlockedExchangePointer_acq((void* volatile*) inCell, inReplacement);
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            void* const original = _InterlockedExchangePointer_acq((void* volatile*) inCell, inReplacement);
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return original;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #elif defined(_M_ARM)
                    switch (inMemoryOrder) {
                        case RELAXED: return (void*) _InterlockedExchange_nf((volatile long*) inCell, (long) inReplacement);
                        case ACQUIRE: return (void*) _InterlockedExchange_acq((volatile long*) inCell, (long) inReplacement);
                        case RELEASE: return (void*) _InterlockedExchange_rel((volatile long*) inCell, (long) inReplacement);
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return (void*) _InterlockedExchange_acq((volatile long*) inCell, (long) inReplacement);
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            void* const original = (void*) _InterlockedExchange_acq((volatile long*) inCell, (long) inReplacement);
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return original;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #else
                    switch (inMemoryOrder) {
                        case RELAXED: break;
                        case ACQUIRE: break;
                        case RELEASE: break;
                        case ACQUIRE_RELEASE: break;
                        case SEQUENTIAL_CONSISTENT: break;
                        default: MACRO_ENFORCE(false);
                    }

                    return _InterlockedExchangePointer((void* volatile*) inCell, inReplacement);
                #endif
            #else
                return __atomic_exchange_n(inCell, inReplacement, Internal::toNativeOrder(inMemoryOrder));
            #endif
        #else
            return __atomic_exchange_n(inCell, inReplacement, Internal::toNativeOrder(inMemoryOrder));
        #endif
    }
    auto AtomicPtr_tryset(void** const inCell, void* const inReplacement, void* const inAssumption, const enum Atomic_MemoryOrder inMemoryOrder) -> bool {
        MACRO_ENFORCE(inCell);

        #ifdef _WIN32
            #if defined(_MSC_VER) && !defined(__clang__)
                #if defined(_M_ARM64)
                    switch (inMemoryOrder) {
                        case RELAXED: {
                            void* const original = _InterlockedCompareExchangePointer_nf((void* volatile*) inCell, inReplacement, inAssumption);
                            return original == inAssumption;
                        }
                        case ACQUIRE: {
                            void* const original = _InterlockedCompareExchangePointer_acq((void* volatile*) inCell, inReplacement, inAssumption);
                            return original == inAssumption;
                        }
                        case RELEASE: {
                            void* const original = _InterlockedCompareExchangePointer_rel((void* volatile*) inCell, inReplacement, inAssumption);
                            return original == inAssumption;
                        }
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            void* const original = _InterlockedCompareExchangePointer_acq((void* volatile*) inCell, inReplacement, inAssumption);
                            return original == inAssumption;
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            void* const original = _InterlockedCompareExchangePointer_acq((void* volatile*) inCell, inReplacement, inAssumption);
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return original == inAssumption;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #elif defined(_M_ARM)
                    switch (inMemoryOrder) {
                        case RELAXED: {
                            const long original = _InterlockedCompareExchange_nf((volatile long*) inCell, (long) inReplacement, (long) inAssumption);
                            return (void*) original == inAssumption;
                        }
                        case ACQUIRE: {
                            const long original = _InterlockedCompareExchange_acq((volatile long*) inCell, (long) inReplacement, (long) inAssumption);
                            return (void*) original == inAssumption;
                        }
                        case RELEASE: {
                            const long original = _InterlockedCompareExchange_rel((volatile long*) inCell, (long) inReplacement, (long) inAssumption);
                            return (void*) original == inAssumption;
                        }
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            const long original = _InterlockedCompareExchange_acq((volatile long*) inCell, (long) inReplacement, (long) inAssumption);
                            return (void*) original == inAssumption;
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            const long original = _InterlockedCompareExchange_acq((volatile long*) inCell, (long) inReplacement, (long) inAssumption);
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return (void*) original == inAssumption;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #else
                    switch (inMemoryOrder) {
                        case RELAXED: break;
                        case ACQUIRE: break;
                        case RELEASE: break;
                        case ACQUIRE_RELEASE: break;
                        case SEQUENTIAL_CONSISTENT: break;
                        default: MACRO_ENFORCE(false);
                    }

                    const void* const original = _InterlockedCompareExchangePointer((void* volatile*) inCell, inReplacement, inAssumption);
                    return original == inAssumption;
                #endif
            #else
                void* assumption = inAssumption;
                return __atomic_compare_exchange_n(inCell, &assumption, inReplacement, false, Internal::toNativeOrder(inMemoryOrder), Internal::toNativeFailureOrder(inMemoryOrder));
            #endif
        #else
            void* assumption = inAssumption;
            return __atomic_compare_exchange_n(inCell, &assumption, inReplacement, false, Internal::toNativeOrder(inMemoryOrder), Internal::toNativeFailureOrder(inMemoryOrder));
        #endif
    }
    auto AtomicPtr_trysetret(void** const inCell, void* const inReplacement, void* const inAssumption, const enum Atomic_MemoryOrder inMemoryOrder) -> void* {
        MACRO_ENFORCE(inCell);

        #ifdef _WIN32
            #if defined(_MSC_VER) && !defined(__clang__)
                #if defined(_M_ARM64)
                    switch (inMemoryOrder) {
                        case RELAXED: return _InterlockedCompareExchangePointer_nf((void* volatile*) inCell, inReplacement, inAssumption);
                        case ACQUIRE: return _InterlockedCompareExchangePointer_acq((void* volatile*) inCell, inReplacement, inAssumption);
                        case RELEASE: return _InterlockedCompareExchangePointer_rel((void* volatile*) inCell, inReplacement, inAssumption);
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return _InterlockedCompareExchangePointer_acq((void* volatile*) inCell, inReplacement, inAssumption);
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            void* const original = _InterlockedCompareExchangePointer_acq((void* volatile*) inCell, inReplacement, inAssumption);
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return original;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #elif defined(_M_ARM)
                    switch (inMemoryOrder) {
                        case RELAXED: return (void*) _InterlockedCompareExchange_nf((volatile long*) inCell, (long) inReplacement, (long) inAssumption);
                        case ACQUIRE: return (void*) _InterlockedCompareExchange_acq((volatile long*) inCell, (long) inReplacement, (long) inAssumption);
                        case RELEASE: return (void*) _InterlockedCompareExchange_rel((volatile long*) inCell, (long) inReplacement, (long) inAssumption);
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return (void*) _InterlockedCompareExchange_acq((volatile long*) inCell, (long) inReplacement, (long) inAssumption);
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            const void* const original = (const void*) _InterlockedCompareExchange_acq((volatile long*) inCell, (long) inReplacement, (long) inAssumption);
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return (void*) original;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #else
                    switch (inMemoryOrder) {
                        case RELAXED: break;
                        case ACQUIRE: break;
                        case RELEASE: break;
                        case ACQUIRE_RELEASE: break;
                        case SEQUENTIAL_CONSISTENT: break;
                        default: MACRO_ENFORCE(false);
                    }

                    return _InterlockedCompareExchangePointer((void* volatile*) inCell, inReplacement, inAssumption);
                #endif
            #else
                void* assumption = inAssumption;
                (void) __atomic_compare_exchange_n(inCell, &assumption, inReplacement, false, Internal::toNativeOrder(inMemoryOrder), Internal::toNativeFailureOrder(inMemoryOrder));
                return assumption;
            #endif
        #else
            void* assumption = inAssumption;
            (void) __atomic_compare_exchange_n(inCell, &assumption, inReplacement, false, Internal::toNativeOrder(inMemoryOrder), Internal::toNativeFailureOrder(inMemoryOrder));
            return assumption;
        #endif
    }

    auto AtomicBool_get(const bool* const inCell, const enum Atomic_MemoryOrder inMemoryOrder) -> bool {
        MACRO_ENFORCE(inCell);

        #ifdef _WIN32
            #if defined(_MSC_VER) && !defined(__clang__)
                #if defined(_M_ARM64) || defined(_M_ARM)
                    const u8 value = (u8) __iso_volatile_load8((const volatile char*) inCell);
                    Internal::applyLoadBarrier(inMemoryOrder);
                    return value != 0;
                #else
                    const u8 value = *((const volatile u8*) inCell);
                    Internal::applyLoadBarrier(inMemoryOrder);
                    return value != 0;
                #endif
            #else
                switch (inMemoryOrder) {
                    case RELAXED: return __atomic_load_n((const u8*) inCell, __ATOMIC_RELAXED) != 0;
                    case ACQUIRE: return __atomic_load_n((const u8*) inCell, __ATOMIC_ACQUIRE) != 0;
                    case SEQUENTIAL_CONSISTENT: return __atomic_load_n((const u8*) inCell, __ATOMIC_SEQ_CST) != 0;
                    default: MACRO_ENFORCE(false);
                }
            #endif
        #else
            switch (inMemoryOrder) {
                case RELAXED: return __atomic_load_n((const u8*) inCell, __ATOMIC_RELAXED) != 0;
                case ACQUIRE: return __atomic_load_n((const u8*) inCell, __ATOMIC_ACQUIRE) != 0;
                case SEQUENTIAL_CONSISTENT: return __atomic_load_n((const u8*) inCell, __ATOMIC_SEQ_CST) != 0;
                default: MACRO_ENFORCE(false);
            }
        #endif
    }
    auto AtomicBool_set(bool* const inCell, const bool inReplacement, const enum Atomic_MemoryOrder inMemoryOrder) -> void {
        MACRO_ENFORCE(inCell);

        #ifdef _WIN32
            #if defined(_MSC_VER) && !defined(__clang__)
                #if defined(_M_ARM64)
                    switch (inMemoryOrder) {
                        case RELAXED: {
                            __iso_volatile_store8((volatile char*) inCell, (char) (inReplacement ? 1 : 0));
                            break;
                        }
                        case RELEASE: {
                            Internal::applyStoreBarrier(inMemoryOrder);
                            __iso_volatile_store8((volatile char*) inCell, (char) (inReplacement ? 1 : 0));
                            break;
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            Internal::applyStoreBarrier(inMemoryOrder);
                            __iso_volatile_store8((volatile char*) inCell, (char) (inReplacement ? 1 : 0));
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            break;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #elif defined(_M_ARM)
                    switch (inMemoryOrder) {
                        case RELAXED: {
                            __iso_volatile_store8((volatile char*) inCell, (char) (inReplacement ? 1 : 0));
                            break;
                        }
                        case RELEASE: {
                            Internal::applyStoreBarrier(inMemoryOrder);
                            __iso_volatile_store8((volatile char*) inCell, (char) (inReplacement ? 1 : 0));
                            break;
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            Internal::applyStoreBarrier(inMemoryOrder);
                            __iso_volatile_store8((volatile char*) inCell, (char) (inReplacement ? 1 : 0));
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            break;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #else
                    switch (inMemoryOrder) {
                        case RELAXED: {
                            *((volatile u8*) inCell) = inReplacement ? 1 : 0;
                            break;
                        }
                        case RELEASE: {
                            Internal::applyStoreBarrier(inMemoryOrder);
                            *((volatile u8*) inCell) = inReplacement ? 1 : 0;
                            break;
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            (void) _InterlockedExchange8((volatile char*) inCell, (char) (inReplacement ? 1 : 0));
                            break;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #endif
            #else
                switch (inMemoryOrder) {
                    case RELAXED: {
                        __atomic_store_n((u8*) inCell, inReplacement ? 1 : 0, __ATOMIC_RELAXED);
                        break;
                    }
                    case RELEASE: {
                        __atomic_store_n((u8*) inCell, inReplacement ? 1 : 0, __ATOMIC_RELEASE);
                        break;
                    }
                    case SEQUENTIAL_CONSISTENT: {
                        __atomic_store_n((u8*) inCell, inReplacement ? 1 : 0, __ATOMIC_SEQ_CST);
                        break;
                    }
                    default: MACRO_ENFORCE(false);
                }
            #endif
        #else
            switch (inMemoryOrder) {
                case RELAXED: {
                    __atomic_store_n((u8*) inCell, inReplacement ? 1 : 0, __ATOMIC_RELAXED);
                    break;
                }
                case RELEASE: {
                    __atomic_store_n((u8*) inCell, inReplacement ? 1 : 0, __ATOMIC_RELEASE);
                    break;
                }
                case SEQUENTIAL_CONSISTENT: {
                    __atomic_store_n((u8*) inCell, inReplacement ? 1 : 0, __ATOMIC_SEQ_CST);
                    break;
                }
                default: MACRO_ENFORCE(false);
            }
        #endif
    }
    auto AtomicBool_setret(bool* const inCell, const bool inReplacement, const enum Atomic_MemoryOrder inMemoryOrder) -> bool {
        MACRO_ENFORCE(inCell);

        #ifdef _WIN32
            #if defined(_MSC_VER) && !defined(__clang__)
                #if defined(_M_ARM64)
                    switch (inMemoryOrder) {
                        case RELAXED: return (bool) (_InterlockedExchange8_nf((volatile char*) inCell, (char) (inReplacement ? 1 : 0)) != 0);
                        case ACQUIRE: return (bool) (_InterlockedExchange8_acq((volatile char*) inCell, (char) (inReplacement ? 1 : 0)) != 0);
                        case RELEASE: return (bool) (_InterlockedExchange8_rel((volatile char*) inCell, (char) (inReplacement ? 1 : 0)) != 0);
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return (bool) (_InterlockedExchange8_acq((volatile char*) inCell, (char) (inReplacement ? 1 : 0)) != 0);
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            const bool original = (bool) (_InterlockedExchange8_acq((volatile char*) inCell, (char) (inReplacement ? 1 : 0)) != 0);
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return original;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #elif defined(_M_ARM)
                    switch (inMemoryOrder) {
                        case RELAXED: return (bool) (_InterlockedExchange8_nf((volatile char*) inCell, (char) (inReplacement ? 1 : 0)) != 0);
                        case ACQUIRE: return (bool) (_InterlockedExchange8_acq((volatile char*) inCell, (char) (inReplacement ? 1 : 0)) != 0);
                        case RELEASE: return (bool) (_InterlockedExchange8_rel((volatile char*) inCell, (char) (inReplacement ? 1 : 0)) != 0);
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return (bool) (_InterlockedExchange8_acq((volatile char*) inCell, (char) (inReplacement ? 1 : 0)) != 0);
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            const bool original = (bool) (_InterlockedExchange8_acq((volatile char*) inCell, (char) (inReplacement ? 1 : 0)) != 0);
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return original;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #else
                    switch (inMemoryOrder) {
                        case RELAXED: break;
                        case ACQUIRE: break;
                        case RELEASE: break;
                        case ACQUIRE_RELEASE: break;
                        case SEQUENTIAL_CONSISTENT: break;
                        default: MACRO_ENFORCE(false);
                    }

                    return (bool) (_InterlockedExchange8((volatile char*) inCell, (char) (inReplacement ? 1 : 0)) != 0);
                #endif
            #else
                return __atomic_exchange_n((u8*) inCell, inReplacement ? 1 : 0, Internal::toNativeOrder(inMemoryOrder)) != 0;
            #endif
        #else
            return __atomic_exchange_n((u8*) inCell, inReplacement ? 1 : 0, Internal::toNativeOrder(inMemoryOrder)) != 0;
        #endif
    }
    auto AtomicBool_tryset(bool* const inCell, const bool inReplacement, const bool inAssumption, const enum Atomic_MemoryOrder inMemoryOrder) -> bool {
        MACRO_ENFORCE(inCell);

        #ifdef _WIN32
            #if defined(_MSC_VER) && !defined(__clang__)
                #if defined(_M_ARM64)
                    switch (inMemoryOrder) {
                        case RELAXED: {
                            const u8 original = (u8) _InterlockedCompareExchange8_nf((volatile char*) inCell, (char) (inReplacement ? 1 : 0), (char) (inAssumption ? 1 : 0));
                            return (original != 0) == inAssumption;
                        }
                        case ACQUIRE: {
                            const u8 original = (u8) _InterlockedCompareExchange8_acq((volatile char*) inCell, (char) (inReplacement ? 1 : 0), (char) (inAssumption ? 1 : 0));
                            return (original != 0) == inAssumption;
                        }
                        case RELEASE: {
                            const u8 original = (u8) _InterlockedCompareExchange8_rel((volatile char*) inCell, (char) (inReplacement ? 1 : 0), (char) (inAssumption ? 1 : 0));
                            return (original != 0) == inAssumption;
                        }
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            const u8 original = (u8) _InterlockedCompareExchange8_acq((volatile char*) inCell, (char) (inReplacement ? 1 : 0), (char) (inAssumption ? 1 : 0));
                            return (original != 0) == inAssumption;
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            const u8 original = (u8) _InterlockedCompareExchange8_acq((volatile char*) inCell, (char) (inReplacement ? 1 : 0), (char) (inAssumption ? 1 : 0));
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return (original != 0) == inAssumption;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #elif defined(_M_ARM)
                    switch (inMemoryOrder) {
                        case RELAXED: {
                            const u8 original = (u8) _InterlockedCompareExchange8_nf((volatile char*) inCell, (char) (inReplacement ? 1 : 0), (char) (inAssumption ? 1 : 0));
                            return (original != 0) == inAssumption;
                        }
                        case ACQUIRE: {
                            const u8 original = (u8) _InterlockedCompareExchange8_acq((volatile char*) inCell, (char) (inReplacement ? 1 : 0), (char) (inAssumption ? 1 : 0));
                            return (original != 0) == inAssumption;
                        }
                        case RELEASE: {
                            const u8 original = (u8) _InterlockedCompareExchange8_rel((volatile char*) inCell, (char) (inReplacement ? 1 : 0), (char) (inAssumption ? 1 : 0));
                            return (original != 0) == inAssumption;
                        }
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            const u8 original = (u8) _InterlockedCompareExchange8_acq((volatile char*) inCell, (char) (inReplacement ? 1 : 0), (char) (inAssumption ? 1 : 0));
                            return (original != 0) == inAssumption;
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            const u8 original = (u8) _InterlockedCompareExchange8_acq((volatile char*) inCell, (char) (inReplacement ? 1 : 0), (char) (inAssumption ? 1 : 0));
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return (original != 0) == inAssumption;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #else
                    switch (inMemoryOrder) {
                        case RELAXED: break;
                        case ACQUIRE: break;
                        case RELEASE: break;
                        case ACQUIRE_RELEASE: break;
                        case SEQUENTIAL_CONSISTENT: break;
                        default: MACRO_ENFORCE(false);
                    }

                    const u8 original = (u8) _InterlockedCompareExchange8((volatile char*) inCell, (char) (inReplacement ? 1 : 0), (char) (inAssumption ? 1 : 0));
                    return (original != 0) == inAssumption;
                #endif
            #else
                u8 assumption = inAssumption ? 1 : 0;
                return __atomic_compare_exchange_n((u8*) inCell, &assumption, inReplacement ? 1 : 0, false, Internal::toNativeOrder(inMemoryOrder), Internal::toNativeFailureOrder(inMemoryOrder));
            #endif
        #else
            u8 assumption = inAssumption ? 1 : 0;
            return __atomic_compare_exchange_n((u8*) inCell, &assumption, inReplacement ? 1 : 0, false, Internal::toNativeOrder(inMemoryOrder), Internal::toNativeFailureOrder(inMemoryOrder));
        #endif
    }
    auto AtomicBool_trysetret(bool* const inCell, const bool inReplacement, const bool inAssumption, const enum Atomic_MemoryOrder inMemoryOrder) -> bool {
        MACRO_ENFORCE(inCell);

        #ifdef _WIN32
            #if defined(_MSC_VER) && !defined(__clang__)
                #if defined(_M_ARM64)
                    switch (inMemoryOrder) {
                        case RELAXED: return (u8) _InterlockedCompareExchange8_nf((volatile char*) inCell, (char) (inReplacement ? 1 : 0), (char) (inAssumption ? 1 : 0)) != 0;
                        case ACQUIRE: return (u8) _InterlockedCompareExchange8_acq((volatile char*) inCell, (char) (inReplacement ? 1 : 0), (char) (inAssumption ? 1 : 0)) != 0;
                        case RELEASE: return (u8) _InterlockedCompareExchange8_rel((volatile char*) inCell, (char) (inReplacement ? 1 : 0), (char) (inAssumption ? 1 : 0)) != 0;
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return (u8) _InterlockedCompareExchange8_acq((volatile char*) inCell, (char) (inReplacement ? 1 : 0), (char) (inAssumption ? 1 : 0)) != 0;
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            const u8 original = (u8) _InterlockedCompareExchange8_acq((volatile char*) inCell, (char) (inReplacement ? 1 : 0), (char) (inAssumption ? 1 : 0));
                            _ReadWriteBarrier();
                            __dmb(_ARM64_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return original != 0;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #elif defined(_M_ARM)
                    switch (inMemoryOrder) {
                        case RELAXED: return (u8) _InterlockedCompareExchange8_nf((volatile char*) inCell, (char) (inReplacement ? 1 : 0), (char) (inAssumption ? 1 : 0)) != 0;
                        case ACQUIRE: return (u8) _InterlockedCompareExchange8_acq((volatile char*) inCell, (char) (inReplacement ? 1 : 0), (char) (inAssumption ? 1 : 0)) != 0;
                        case RELEASE: return (u8) _InterlockedCompareExchange8_rel((volatile char*) inCell, (char) (inReplacement ? 1 : 0), (char) (inAssumption ? 1 : 0)) != 0;
                        case ACQUIRE_RELEASE: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return (u8) _InterlockedCompareExchange8_acq((volatile char*) inCell, (char) (inReplacement ? 1 : 0), (char) (inAssumption ? 1 : 0)) != 0;
                        }
                        case SEQUENTIAL_CONSISTENT: {
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            const u8 original = (u8) _InterlockedCompareExchange8_acq((volatile char*) inCell, (char) (inReplacement ? 1 : 0), (char) (inAssumption ? 1 : 0));
                            _ReadWriteBarrier();
                            __dmb(_ARM_BARRIER_ISH);
                            _ReadWriteBarrier();
                            return original != 0;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #else
                    switch (inMemoryOrder) {
                        case RELAXED: break;
                        case ACQUIRE: break;
                        case RELEASE: break;
                        case ACQUIRE_RELEASE: break;
                        case SEQUENTIAL_CONSISTENT: break;
                        default: MACRO_ENFORCE(false);
                    }

                    return (u8) _InterlockedCompareExchange8((volatile char*) inCell, (char) (inReplacement ? 1 : 0), (char) (inAssumption ? 1 : 0)) != 0;
                #endif
            #else
                u8 assumption = inAssumption ? 1 : 0;
                (void) __atomic_compare_exchange_n((u8*) inCell, &assumption, inReplacement ? 1 : 0, false, Internal::toNativeOrder(inMemoryOrder), Internal::toNativeFailureOrder(inMemoryOrder));
                return assumption != 0;
            #endif
        #else
            u8 assumption = inAssumption ? 1 : 0;
            (void) __atomic_compare_exchange_n((u8*) inCell, &assumption, inReplacement ? 1 : 0, false, Internal::toNativeOrder(inMemoryOrder), Internal::toNativeFailureOrder(inMemoryOrder));
            return assumption != 0;
        #endif
    }
}