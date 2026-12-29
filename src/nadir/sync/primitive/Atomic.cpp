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
                    auto applyLoadBarrier(const enum Atomic::MemoryOrder inMemoryOrder) -> void {
                        #if defined(_M_ARM64)
                            switch (inMemoryOrder) {
                                case Atomic::MemoryOrder::RELAXED: break;
                                case Atomic::MemoryOrder::ACQUIRE: {
                                    _ReadWriteBarrier();
                                    __dmb(_ARM64_BARRIER_ISH);
                                    break;
                                }
                                case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
                                    _ReadWriteBarrier();
                                    __dmb(_ARM64_BARRIER_ISH);
                                    _ReadWriteBarrier();
                                    break;
                                }
                                default: MACRO_ENFORCE(false);
                            }
                        #elif defined(_M_ARM)
                            switch (inMemoryOrder) {
                                case Atomic::MemoryOrder::RELAXED: break;
                                case Atomic::MemoryOrder::ACQUIRE: {
                                    _ReadWriteBarrier();
                                    __dmb(_ARM_BARRIER_ISH);
                                    break;
                                }
                                case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
                                    _ReadWriteBarrier();
                                    __dmb(_ARM_BARRIER_ISH);
                                    _ReadWriteBarrier();
                                    break;
                                }
                                default: MACRO_ENFORCE(false);
                            }
                        #elif defined(_M_X64) || defined(_M_IX86)
                            switch (inMemoryOrder) {
                                case Atomic::MemoryOrder::RELAXED: break;
                                case Atomic::MemoryOrder::ACQUIRE: {
                                    _ReadWriteBarrier();
                                    break;
                                }
                                case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
                                    _ReadWriteBarrier();
                                    _mm_mfence();
                                    _ReadWriteBarrier();
                                    break;
                                }
                                default: MACRO_ENFORCE(false);
                            }
                        #endif
                    }
                    auto applyStoreBarrier(const enum Atomic::MemoryOrder inMemoryOrder) -> void {
                        #if defined(_M_ARM64)
                            switch (inMemoryOrder) {
                                case Atomic::MemoryOrder::RELAXED: break;
                                case Atomic::MemoryOrder::RELEASE: {
                                    _ReadWriteBarrier();
                                    __dmb(_ARM64_BARRIER_ISH);
                                    break;
                                }
                                case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
                                    _ReadWriteBarrier();
                                    __dmb(_ARM64_BARRIER_ISH);
                                    _ReadWriteBarrier();
                                    break;
                                }
                                default: MACRO_ENFORCE(false);
                            }
                        #elif defined(_M_ARM)
                            switch (inMemoryOrder) {
                                case Atomic::MemoryOrder::RELAXED: break;
                                case Atomic::MemoryOrder::RELEASE: {
                                    _ReadWriteBarrier();
                                    __dmb(_ARM_BARRIER_ISH);
                                    break;
                                }
                                case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
                                    _ReadWriteBarrier();
                                    __dmb(_ARM_BARRIER_ISH);
                                    _ReadWriteBarrier();
                                    break;
                                }
                                default: MACRO_ENFORCE(false);
                            }
                        #elif defined(_M_X64) || defined(_M_IX86)
                            switch (inMemoryOrder) {
                                case Atomic::MemoryOrder::RELAXED: break;
                                case Atomic::MemoryOrder::RELEASE: {
                                    _ReadWriteBarrier();
                                    break;
                                }
                                case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                    auto toNativeOrder(const enum Atomic::MemoryOrder inMemoryOrder) -> int {
                        switch (inMemoryOrder) {
                            case Atomic::MemoryOrder::RELAXED: return __ATOMIC_RELAXED;
                            case Atomic::MemoryOrder::ACQUIRE: return __ATOMIC_ACQUIRE;
                            case Atomic::MemoryOrder::RELEASE: return __ATOMIC_RELEASE;
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: return __ATOMIC_ACQ_REL;
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: return __ATOMIC_SEQ_CST;
                            default: break;
                        }

                        MACRO_ENFORCE(false);
                    }
                    auto toNativeFailureOrder(const enum Atomic::MemoryOrder inMemoryOrder) -> int {
                        switch (inMemoryOrder) {
                            case Atomic::MemoryOrder::RELAXED: return __ATOMIC_RELAXED;
                            case Atomic::MemoryOrder::ACQUIRE: return __ATOMIC_ACQUIRE;
                            case Atomic::MemoryOrder::RELEASE: return __ATOMIC_RELAXED;
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: return __ATOMIC_ACQUIRE;
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: return __ATOMIC_SEQ_CST;
                            default: break;
                        }

                        MACRO_ENFORCE(false);
                    }
                #endif
            }
        }
    }


    namespace Atomic8 {
        auto get(const u8* const inCell, const enum Atomic::MemoryOrder inMemoryOrder) -> u8 {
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
                        case Atomic::MemoryOrder::RELAXED: return __atomic_load_n(inCell, __ATOMIC_RELAXED);
                        case Atomic::MemoryOrder::ACQUIRE: return __atomic_load_n(inCell, __ATOMIC_ACQUIRE);
                        case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: return __atomic_load_n(inCell, __ATOMIC_SEQ_CST);
                        default: MACRO_ENFORCE(false);
                    }
                #endif
            #else
                switch (inMemoryOrder) {
                    case Atomic::MemoryOrder::RELAXED: return __atomic_load_n(inCell, __ATOMIC_RELAXED);
                    case Atomic::MemoryOrder::ACQUIRE: return __atomic_load_n(inCell, __ATOMIC_ACQUIRE);
                    case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: return __atomic_load_n(inCell, __ATOMIC_SEQ_CST);
                    default: MACRO_ENFORCE(false);
                }
            #endif
        }
        auto set(u8* const inCell, const u8 inReplacement, const enum Atomic::MemoryOrder inMemoryOrder) -> void {
            MACRO_ENFORCE(inCell);

            #ifdef _WIN32
                #if defined(_MSC_VER) && !defined(__clang__)
                    #if defined(_M_ARM64)
                        switch (inMemoryOrder) {
                            case Atomic::MemoryOrder::RELAXED: {
                                __iso_volatile_store8((volatile char*) inCell, (char) inReplacement);
                                break;
                            }
                            case Atomic::MemoryOrder::RELEASE: {
                                Internal::applyStoreBarrier(inMemoryOrder);
                                __iso_volatile_store8((volatile char*) inCell, (char) inReplacement);
                                break;
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: {
                                __iso_volatile_store8((volatile char*) inCell, (char) inReplacement);
                                break;
                            }
                            case Atomic::MemoryOrder::RELEASE: {
                                Internal::applyStoreBarrier(inMemoryOrder);
                                __iso_volatile_store8((volatile char*) inCell, (char) inReplacement);
                                break;
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: {
                                *((volatile u8*) inCell) = inReplacement;
                                break;
                            }
                            case Atomic::MemoryOrder::RELEASE: {
                                Internal::applyStoreBarrier(inMemoryOrder);
                                *((volatile u8*) inCell) = inReplacement;
                                break;
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
                                (void) _InterlockedExchange8((volatile char*) inCell, (char) inReplacement);
                                break;
                            }
                            default: MACRO_ENFORCE(false);
                        }
                    #endif
                #else
                    switch (inMemoryOrder) {
                        case Atomic::MemoryOrder::RELAXED: {
                            __atomic_store_n(inCell, inReplacement, __ATOMIC_RELAXED);
                            break;
                        }
                        case Atomic::MemoryOrder::RELEASE: {
                            __atomic_store_n(inCell, inReplacement, __ATOMIC_RELEASE);
                            break;
                        }
                        case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
                            __atomic_store_n(inCell, inReplacement, __ATOMIC_SEQ_CST);
                            break;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #endif
            #else
                switch (inMemoryOrder) {
                    case Atomic::MemoryOrder::RELAXED: {
                        __atomic_store_n(inCell, inReplacement, __ATOMIC_RELAXED);
                        break;
                    }
                    case Atomic::MemoryOrder::RELEASE: {
                        __atomic_store_n(inCell, inReplacement, __ATOMIC_RELEASE);
                        break;
                    }
                    case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
                        __atomic_store_n(inCell, inReplacement, __ATOMIC_SEQ_CST);
                        break;
                    }
                    default: MACRO_ENFORCE(false);
                }
            #endif
        }
        auto setret(u8* const inCell, const u8 inReplacement, const enum Atomic::MemoryOrder inMemoryOrder) -> u8 {
            MACRO_ENFORCE(inCell);

            #ifdef _WIN32
                #if defined(_MSC_VER) && !defined(__clang__)
                    #if defined(_M_ARM64)
                        switch (inMemoryOrder) {
                            case Atomic::MemoryOrder::RELAXED: return (u8) _InterlockedExchange8_nf((volatile char*) inCell, (char) inReplacement);
                            case Atomic::MemoryOrder::ACQUIRE: return (u8) _InterlockedExchange8_acq((volatile char*) inCell, (char) inReplacement);
                            case Atomic::MemoryOrder::RELEASE: return (u8) _InterlockedExchange8_rel((volatile char*) inCell, (char) inReplacement);
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM64_BARRIER_ISH);
                                _ReadWriteBarrier();
                                return (u8) _InterlockedExchange8_acq((volatile char*) inCell, (char) inReplacement);
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: return (u8) _InterlockedExchange8_nf((volatile char*) inCell, (char) inReplacement);
                            case Atomic::MemoryOrder::ACQUIRE: return (u8) _InterlockedExchange8_acq((volatile char*) inCell, (char) inReplacement);
                            case Atomic::MemoryOrder::RELEASE: return (u8) _InterlockedExchange8_rel((volatile char*) inCell, (char) inReplacement);
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM_BARRIER_ISH);
                                _ReadWriteBarrier();
                                return (u8) _InterlockedExchange8_acq((volatile char*) inCell, (char) inReplacement);
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: break;
                            case Atomic::MemoryOrder::ACQUIRE: break;
                            case Atomic::MemoryOrder::RELEASE: break;
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: break;
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: break;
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
        auto tryset(u8* const inCell, const u8 inReplacement, const u8 inAssumption, const enum Atomic::MemoryOrder inMemoryOrder) -> bool {
            MACRO_ENFORCE(inCell);

            #ifdef _WIN32
                #if defined(_MSC_VER) && !defined(__clang__)
                    #if defined(_M_ARM64)
                        switch (inMemoryOrder) {
                            case Atomic::MemoryOrder::RELAXED: {
                                const u8 original = (u8) _InterlockedCompareExchange8_nf((volatile char*) inCell, (char) inReplacement, (char) inAssumption);
                                return original == inAssumption;
                            }
                            case Atomic::MemoryOrder::ACQUIRE: {
                                const u8 original = (u8) _InterlockedCompareExchange8_acq((volatile char*) inCell, (char) inReplacement, (char) inAssumption);
                                return original == inAssumption;
                            }
                            case Atomic::MemoryOrder::RELEASE: {
                                const u8 original = (u8) _InterlockedCompareExchange8_rel((volatile char*) inCell, (char) inReplacement, (char) inAssumption);
                                return original == inAssumption;
                            }
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM64_BARRIER_ISH);
                                _ReadWriteBarrier();
                                const u8 original = (u8) _InterlockedCompareExchange8_acq((volatile char*) inCell, (char) inReplacement, (char) inAssumption);
                                return original == inAssumption;
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: {
                                const u8 original = (u8) _InterlockedCompareExchange8_nf((volatile char*) inCell, (char) inReplacement, (char) inAssumption);
                                return original == inAssumption;
                            }
                            case Atomic::MemoryOrder::ACQUIRE: {
                                const u8 original = (u8) _InterlockedCompareExchange8_acq((volatile char*) inCell, (char) inReplacement, (char) inAssumption);
                                return original == inAssumption;
                            }
                            case Atomic::MemoryOrder::RELEASE: {
                                const u8 original = (u8) _InterlockedCompareExchange8_rel((volatile char*) inCell, (char) inReplacement, (char) inAssumption);
                                return original == inAssumption;
                            }
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM_BARRIER_ISH);
                                _ReadWriteBarrier();
                                const u8 original = (u8) _InterlockedCompareExchange8_acq((volatile char*) inCell, (char) inReplacement, (char) inAssumption);
                                return original == inAssumption;
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: break;
                            case Atomic::MemoryOrder::ACQUIRE: break;
                            case Atomic::MemoryOrder::RELEASE: break;
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: break;
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: break;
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
        auto trysetret(u8* const inCell, const u8 inReplacement, const u8 inAssumption, const enum Atomic::MemoryOrder inMemoryOrder) -> u8 {
            MACRO_ENFORCE(inCell);

            #ifdef _WIN32
                #if defined(_MSC_VER) && !defined(__clang__)
                    #if defined(_M_ARM64)
                        switch (inMemoryOrder) {
                            case Atomic::MemoryOrder::RELAXED: return (u8) _InterlockedCompareExchange8_nf((volatile char*) inCell, (char) inReplacement, (char) inAssumption);
                            case Atomic::MemoryOrder::ACQUIRE: return (u8) _InterlockedCompareExchange8_acq((volatile char*) inCell, (char) inReplacement, (char) inAssumption);
                            case Atomic::MemoryOrder::RELEASE: return (u8) _InterlockedCompareExchange8_rel((volatile char*) inCell, (char) inReplacement, (char) inAssumption);
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM64_BARRIER_ISH);
                                _ReadWriteBarrier();
                                return (u8) _InterlockedCompareExchange8_acq((volatile char*) inCell, (char) inReplacement, (char) inAssumption);
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: return (u8) _InterlockedCompareExchange8_nf((volatile char*) inCell, (char) inReplacement, (char) inAssumption);
                            case Atomic::MemoryOrder::ACQUIRE: return (u8) _InterlockedCompareExchange8_acq((volatile char*) inCell, (char) inReplacement, (char) inAssumption);
                            case Atomic::MemoryOrder::RELEASE: return (u8) _InterlockedCompareExchange8_rel((volatile char*) inCell, (char) inReplacement, (char) inAssumption);
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM_BARRIER_ISH);
                                _ReadWriteBarrier();
                                return (u8) _InterlockedCompareExchange8_acq((volatile char*) inCell, (char) inReplacement, (char) inAssumption);
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: break;
                            case Atomic::MemoryOrder::ACQUIRE: break;
                            case Atomic::MemoryOrder::RELEASE: break;
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: break;
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: break;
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
        auto add(u8* const inCell, const u8 inDelta, const enum Atomic::MemoryOrder inMemoryOrder) -> void {
            MACRO_ENFORCE(inCell);

            #ifdef _WIN32
                #if defined(_MSC_VER) && !defined(__clang__)
                    #if defined(_M_ARM64)
                        switch (inMemoryOrder) {
                            case Atomic::MemoryOrder::RELAXED: {
                                (void) _InterlockedExchangeAdd8_nf((volatile char*) inCell, (char) inDelta);
                                break;
                            }
                            case Atomic::MemoryOrder::ACQUIRE: {
                                (void) _InterlockedExchangeAdd8_acq((volatile char*) inCell, (char) inDelta);
                                break;
                            }
                            case Atomic::MemoryOrder::RELEASE: {
                                (void) _InterlockedExchangeAdd8_rel((volatile char*) inCell, (char) inDelta);
                                break;
                            }
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM64_BARRIER_ISH);
                                _ReadWriteBarrier();
                                (void) _InterlockedExchangeAdd8_acq((volatile char*) inCell, (char) inDelta);
                                break;
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: {
                                (void) _InterlockedExchangeAdd8_nf((volatile char*) inCell, (char) inDelta);
                                break;
                            }
                            case Atomic::MemoryOrder::ACQUIRE: {
                                (void) _InterlockedExchangeAdd8_acq((volatile char*) inCell, (char) inDelta);
                                break;
                            }
                            case Atomic::MemoryOrder::RELEASE: {
                                (void) _InterlockedExchangeAdd8_rel((volatile char*) inCell, (char) inDelta);
                                break;
                            }
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM_BARRIER_ISH);
                                _ReadWriteBarrier();
                                (void) _InterlockedExchangeAdd8_acq((volatile char*) inCell, (char) inDelta);
                                break;
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: break;
                            case Atomic::MemoryOrder::ACQUIRE: break;
                            case Atomic::MemoryOrder::RELEASE: break;
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: break;
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: break;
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
        auto addret(u8* const inCell, const u8 inDelta, const enum Atomic::MemoryOrder inMemoryOrder) -> u8 {
            MACRO_ENFORCE(inCell);

            #ifdef _WIN32
                #if defined(_MSC_VER) && !defined(__clang__)
                    #if defined(_M_ARM64)
                        switch (inMemoryOrder) {
                            case Atomic::MemoryOrder::RELAXED: return (u8) _InterlockedExchangeAdd8_nf((volatile char*) inCell, (char) inDelta);
                            case Atomic::MemoryOrder::ACQUIRE: return (u8) _InterlockedExchangeAdd8_acq((volatile char*) inCell, (char) inDelta);
                            case Atomic::MemoryOrder::RELEASE: return (u8) _InterlockedExchangeAdd8_rel((volatile char*) inCell, (char) inDelta);
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM64_BARRIER_ISH);
                                _ReadWriteBarrier();
                                return (u8) _InterlockedExchangeAdd8_acq((volatile char*) inCell, (char) inDelta);
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: return (u8) _InterlockedExchangeAdd8_nf((volatile char*) inCell, (char) inDelta);
                            case Atomic::MemoryOrder::ACQUIRE: return (u8) _InterlockedExchangeAdd8_acq((volatile char*) inCell, (char) inDelta);
                            case Atomic::MemoryOrder::RELEASE: return (u8) _InterlockedExchangeAdd8_rel((volatile char*) inCell, (char) inDelta);
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM_BARRIER_ISH);
                                _ReadWriteBarrier();
                                return (u8) _InterlockedExchangeAdd8_acq((volatile char*) inCell, (char) inDelta);
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: break;
                            case Atomic::MemoryOrder::ACQUIRE: break;
                            case Atomic::MemoryOrder::RELEASE: break;
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: break;
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: break;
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
        auto sub(u8* const inCell, const u8 inDelta, const enum Atomic::MemoryOrder inMemoryOrder) -> void {
            MACRO_ENFORCE(inCell);

            #ifdef _WIN32
                #if defined(_MSC_VER) && !defined(__clang__)
                    #if defined(_M_ARM64)
                        switch (inMemoryOrder) {
                            case Atomic::MemoryOrder::RELAXED: {
                                (void) _InterlockedExchangeAdd8_nf((volatile char*) inCell, (char) (0 - inDelta));
                                break;
                            }
                            case Atomic::MemoryOrder::ACQUIRE: {
                                (void) _InterlockedExchangeAdd8_acq((volatile char*) inCell, (char) (0 - inDelta));
                                break;
                            }
                            case Atomic::MemoryOrder::RELEASE: {
                                (void) _InterlockedExchangeAdd8_rel((volatile char*) inCell, (char) (0 - inDelta));
                                break;
                            }
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM64_BARRIER_ISH);
                                _ReadWriteBarrier();
                                (void) _InterlockedExchangeAdd8_acq((volatile char*) inCell, (char) (0 - inDelta));
                                break;
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: {
                                (void) _InterlockedExchangeAdd8_nf((volatile char*) inCell, (char) (0 - inDelta));
                                break;
                            }
                            case Atomic::MemoryOrder::ACQUIRE: {
                                (void) _InterlockedExchangeAdd8_acq((volatile char*) inCell, (char) (0 - inDelta));
                                break;
                            }
                            case Atomic::MemoryOrder::RELEASE: {
                                (void) _InterlockedExchangeAdd8_rel((volatile char*) inCell, (char) (0 - inDelta));
                                break;
                            }
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM_BARRIER_ISH);
                                _ReadWriteBarrier();
                                (void) _InterlockedExchangeAdd8_acq((volatile char*) inCell, (char) (0 - inDelta));
                                break;
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: break;
                            case Atomic::MemoryOrder::ACQUIRE: break;
                            case Atomic::MemoryOrder::RELEASE: break;
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: break;
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: break;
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
        auto subret(u8* const inCell, const u8 inDelta, const enum Atomic::MemoryOrder inMemoryOrder) -> u8 {
            MACRO_ENFORCE(inCell);

            #ifdef _WIN32
                #if defined(_MSC_VER) && !defined(__clang__)
                    #if defined(_M_ARM64)
                        switch (inMemoryOrder) {
                            case Atomic::MemoryOrder::RELAXED: return (u8) _InterlockedExchangeAdd8_nf((volatile char*) inCell, (char) (0 - inDelta));
                            case Atomic::MemoryOrder::ACQUIRE: return (u8) _InterlockedExchangeAdd8_acq((volatile char*) inCell, (char) (0 - inDelta));
                            case Atomic::MemoryOrder::RELEASE: return (u8) _InterlockedExchangeAdd8_rel((volatile char*) inCell, (char) (0 - inDelta));
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM64_BARRIER_ISH);
                                _ReadWriteBarrier();
                                return (u8) _InterlockedExchangeAdd8_acq((volatile char*) inCell, (char) (0 - inDelta));
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: return (u8) _InterlockedExchangeAdd8_nf((volatile char*) inCell, (char) (0 - inDelta));
                            case Atomic::MemoryOrder::ACQUIRE: return (u8) _InterlockedExchangeAdd8_acq((volatile char*) inCell, (char) (0 - inDelta));
                            case Atomic::MemoryOrder::RELEASE: return (u8) _InterlockedExchangeAdd8_rel((volatile char*) inCell, (char) (0 - inDelta));
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM_BARRIER_ISH);
                                _ReadWriteBarrier();
                                return (u8) _InterlockedExchangeAdd8_acq((volatile char*) inCell, (char) (0 - inDelta));
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: break;
                            case Atomic::MemoryOrder::ACQUIRE: break;
                            case Atomic::MemoryOrder::RELEASE: break;
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: break;
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: break;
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
        auto andop(u8* const inCell, const u8 inMask, const enum Atomic::MemoryOrder inMemoryOrder) -> void {
            MACRO_ENFORCE(inCell);

            #ifdef _WIN32
                #if defined(_MSC_VER) && !defined(__clang__)
                    #if defined(_M_ARM64)
                        switch (inMemoryOrder) {
                            case Atomic::MemoryOrder::RELAXED: {
                                (void) _InterlockedAnd8_nf((volatile char*) inCell, (char) inMask);
                                break;
                            }
                            case Atomic::MemoryOrder::ACQUIRE: {
                                (void) _InterlockedAnd8_acq((volatile char*) inCell, (char) inMask);
                                break;
                            }
                            case Atomic::MemoryOrder::RELEASE: {
                                (void) _InterlockedAnd8_rel((volatile char*) inCell, (char) inMask);
                                break;
                            }
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM64_BARRIER_ISH);
                                _ReadWriteBarrier();
                                (void) _InterlockedAnd8_acq((volatile char*) inCell, (char) inMask);
                                break;
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: {
                                (void) _InterlockedAnd8_nf((volatile char*) inCell, (char) inMask);
                                break;
                            }
                            case Atomic::MemoryOrder::ACQUIRE: {
                                (void) _InterlockedAnd8_acq((volatile char*) inCell, (char) inMask);
                                break;
                            }
                            case Atomic::MemoryOrder::RELEASE: {
                                (void) _InterlockedAnd8_rel((volatile char*) inCell, (char) inMask);
                                break;
                            }
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM_BARRIER_ISH);
                                _ReadWriteBarrier();
                                (void) _InterlockedAnd8_acq((volatile char*) inCell, (char) inMask);
                                break;
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: break;
                            case Atomic::MemoryOrder::ACQUIRE: break;
                            case Atomic::MemoryOrder::RELEASE: break;
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: break;
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: break;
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
        auto andret(u8* const inCell, const u8 inMask, const enum Atomic::MemoryOrder inMemoryOrder) -> u8 {
            MACRO_ENFORCE(inCell);

            #ifdef _WIN32
                #if defined(_MSC_VER) && !defined(__clang__)
                    #if defined(_M_ARM64)
                        switch (inMemoryOrder) {
                            case Atomic::MemoryOrder::RELAXED: return (u8) _InterlockedAnd8_nf((volatile char*) inCell, (char) inMask);
                            case Atomic::MemoryOrder::ACQUIRE: return (u8) _InterlockedAnd8_acq((volatile char*) inCell, (char) inMask);
                            case Atomic::MemoryOrder::RELEASE: return (u8) _InterlockedAnd8_rel((volatile char*) inCell, (char) inMask);
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM64_BARRIER_ISH);
                                _ReadWriteBarrier();
                                return (u8) _InterlockedAnd8_acq((volatile char*) inCell, (char) inMask);
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: return (u8) _InterlockedAnd8_nf((volatile char*) inCell, (char) inMask);
                            case Atomic::MemoryOrder::ACQUIRE: return (u8) _InterlockedAnd8_acq((volatile char*) inCell, (char) inMask);
                            case Atomic::MemoryOrder::RELEASE: return (u8) _InterlockedAnd8_rel((volatile char*) inCell, (char) inMask);
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM_BARRIER_ISH);
                                _ReadWriteBarrier();
                                return (u8) _InterlockedAnd8_acq((volatile char*) inCell, (char) inMask);
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: break;
                            case Atomic::MemoryOrder::ACQUIRE: break;
                            case Atomic::MemoryOrder::RELEASE: break;
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: break;
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: break;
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
        auto orop(u8* const inCell, const u8 inMask, const enum Atomic::MemoryOrder inMemoryOrder) -> void {
            MACRO_ENFORCE(inCell);

            #ifdef _WIN32
                #if defined(_MSC_VER) && !defined(__clang__)
                    #if defined(_M_ARM64)
                        switch (inMemoryOrder) {
                            case Atomic::MemoryOrder::RELAXED: {
                                (void) _InterlockedOr8_nf((volatile char*) inCell, (char) inMask);
                                break;
                            }
                            case Atomic::MemoryOrder::ACQUIRE: {
                                (void) _InterlockedOr8_acq((volatile char*) inCell, (char) inMask);
                                break;
                            }
                            case Atomic::MemoryOrder::RELEASE: {
                                (void) _InterlockedOr8_rel((volatile char*) inCell, (char) inMask);
                                break;
                            }
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM64_BARRIER_ISH);
                                _ReadWriteBarrier();
                                (void) _InterlockedOr8_acq((volatile char*) inCell, (char) inMask);
                                break;
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: {
                                (void) _InterlockedOr8_nf((volatile char*) inCell, (char) inMask);
                                break;
                            }
                            case Atomic::MemoryOrder::ACQUIRE: {
                                (void) _InterlockedOr8_acq((volatile char*) inCell, (char) inMask);
                                break;
                            }
                            case Atomic::MemoryOrder::RELEASE: {
                                (void) _InterlockedOr8_rel((volatile char*) inCell, (char) inMask);
                                break;
                            }
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM_BARRIER_ISH);
                                _ReadWriteBarrier();
                                (void) _InterlockedOr8_acq((volatile char*) inCell, (char) inMask);
                                break;
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: break;
                            case Atomic::MemoryOrder::ACQUIRE: break;
                            case Atomic::MemoryOrder::RELEASE: break;
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: break;
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: break;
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
        auto orret(u8* const inCell, const u8 inMask, const enum Atomic::MemoryOrder inMemoryOrder) -> u8 {
            MACRO_ENFORCE(inCell);

            #ifdef _WIN32
                #if defined(_MSC_VER) && !defined(__clang__)
                    #if defined(_M_ARM64)
                        switch (inMemoryOrder) {
                            case Atomic::MemoryOrder::RELAXED: return (u8) _InterlockedOr8_nf((volatile char*) inCell, (char) inMask);
                            case Atomic::MemoryOrder::ACQUIRE: return (u8) _InterlockedOr8_acq((volatile char*) inCell, (char) inMask);
                            case Atomic::MemoryOrder::RELEASE: return (u8) _InterlockedOr8_rel((volatile char*) inCell, (char) inMask);
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM64_BARRIER_ISH);
                                _ReadWriteBarrier();
                                return (u8) _InterlockedOr8_acq((volatile char*) inCell, (char) inMask);
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: return (u8) _InterlockedOr8_nf((volatile char*) inCell, (char) inMask);
                            case Atomic::MemoryOrder::ACQUIRE: return (u8) _InterlockedOr8_acq((volatile char*) inCell, (char) inMask);
                            case Atomic::MemoryOrder::RELEASE: return (u8) _InterlockedOr8_rel((volatile char*) inCell, (char) inMask);
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM_BARRIER_ISH);
                                _ReadWriteBarrier();
                                return (u8) _InterlockedOr8_acq((volatile char*) inCell, (char) inMask);
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: break;
                            case Atomic::MemoryOrder::ACQUIRE: break;
                            case Atomic::MemoryOrder::RELEASE: break;
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: break;
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: break;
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
        auto xorop(u8* const inCell, const u8 inMask, const enum Atomic::MemoryOrder inMemoryOrder) -> void {
            MACRO_ENFORCE(inCell);

            #ifdef _WIN32
                #if defined(_MSC_VER) && !defined(__clang__)
                    #if defined(_M_ARM64)
                        switch (inMemoryOrder) {
                            case Atomic::MemoryOrder::RELAXED: {
                                (void) _InterlockedXor8_nf((volatile char*) inCell, (char) inMask);
                                break;
                            }
                            case Atomic::MemoryOrder::ACQUIRE: {
                                (void) _InterlockedXor8_acq((volatile char*) inCell, (char) inMask);
                                break;
                            }
                            case Atomic::MemoryOrder::RELEASE: {
                                (void) _InterlockedXor8_rel((volatile char*) inCell, (char) inMask);
                                break;
                            }
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM64_BARRIER_ISH);
                                _ReadWriteBarrier();
                                (void) _InterlockedXor8_acq((volatile char*) inCell, (char) inMask);
                                break;
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: {
                                (void) _InterlockedXor8_nf((volatile char*) inCell, (char) inMask);
                                break;
                            }
                            case Atomic::MemoryOrder::ACQUIRE: {
                                (void) _InterlockedXor8_acq((volatile char*) inCell, (char) inMask);
                                break;
                            }
                            case Atomic::MemoryOrder::RELEASE: {
                                (void) _InterlockedXor8_rel((volatile char*) inCell, (char) inMask);
                                break;
                            }
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM_BARRIER_ISH);
                                _ReadWriteBarrier();
                                (void) _InterlockedXor8_acq((volatile char*) inCell, (char) inMask);
                                break;
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: break;
                            case Atomic::MemoryOrder::ACQUIRE: break;
                            case Atomic::MemoryOrder::RELEASE: break;
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: break;
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: break;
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
        auto xorret(u8* const inCell, const u8 inMask, const enum Atomic::MemoryOrder inMemoryOrder) -> u8 {
            MACRO_ENFORCE(inCell);

            #ifdef _WIN32
                #if defined(_MSC_VER) && !defined(__clang__)
                    #if defined(_M_ARM64)
                        switch (inMemoryOrder) {
                            case Atomic::MemoryOrder::RELAXED: return (u8) _InterlockedXor8_nf((volatile char*) inCell, (char) inMask);
                            case Atomic::MemoryOrder::ACQUIRE: return (u8) _InterlockedXor8_acq((volatile char*) inCell, (char) inMask);
                            case Atomic::MemoryOrder::RELEASE: return (u8) _InterlockedXor8_rel((volatile char*) inCell, (char) inMask);
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM64_BARRIER_ISH);
                                _ReadWriteBarrier();
                                return (u8) _InterlockedXor8_acq((volatile char*) inCell, (char) inMask);
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: return (u8) _InterlockedXor8_nf((volatile char*) inCell, (char) inMask);
                            case Atomic::MemoryOrder::ACQUIRE: return (u8) _InterlockedXor8_acq((volatile char*) inCell, (char) inMask);
                            case Atomic::MemoryOrder::RELEASE: return (u8) _InterlockedXor8_rel((volatile char*) inCell, (char) inMask);
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM_BARRIER_ISH);
                                _ReadWriteBarrier();
                                return (u8) _InterlockedXor8_acq((volatile char*) inCell, (char) inMask);
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: break;
                            case Atomic::MemoryOrder::ACQUIRE: break;
                            case Atomic::MemoryOrder::RELEASE: break;
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: break;
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: break;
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
    }

    namespace Atomic16 {
        auto get(const u16* const inCell, const enum Atomic::MemoryOrder inMemoryOrder) -> u16 {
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
                        case Atomic::MemoryOrder::RELAXED: return __atomic_load_n(inCell, __ATOMIC_RELAXED);
                        case Atomic::MemoryOrder::ACQUIRE: return __atomic_load_n(inCell, __ATOMIC_ACQUIRE);
                        case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: return __atomic_load_n(inCell, __ATOMIC_SEQ_CST);
                        default: MACRO_ENFORCE(false);
                    }
                #endif
            #else
                switch (inMemoryOrder) {
                    case Atomic::MemoryOrder::RELAXED: return __atomic_load_n(inCell, __ATOMIC_RELAXED);
                    case Atomic::MemoryOrder::ACQUIRE: return __atomic_load_n(inCell, __ATOMIC_ACQUIRE);
                    case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: return __atomic_load_n(inCell, __ATOMIC_SEQ_CST);
                    default: MACRO_ENFORCE(false);
                }
            #endif
        }
        auto set(u16* const inCell, const u16 inReplacement, const enum Atomic::MemoryOrder inMemoryOrder) -> void {
            MACRO_ENFORCE(inCell);

            #ifdef _WIN32
                #if defined(_MSC_VER) && !defined(__clang__)
                    #if defined(_M_ARM64)
                        switch (inMemoryOrder) {
                            case Atomic::MemoryOrder::RELAXED: {
                                __iso_volatile_store16((volatile short*) inCell, (short) inReplacement);
                                break;
                            }
                            case Atomic::MemoryOrder::RELEASE: {
                                Internal::applyStoreBarrier(inMemoryOrder);
                                __iso_volatile_store16((volatile short*) inCell, (short) inReplacement);
                                break;
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: {
                                __iso_volatile_store16((volatile short*) inCell, (short) inReplacement);
                                break;
                            }
                            case Atomic::MemoryOrder::RELEASE: {
                                Internal::applyStoreBarrier(inMemoryOrder);
                                __iso_volatile_store16((volatile short*) inCell, (short) inReplacement);
                                break;
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: {
                                *((volatile u16*) inCell) = inReplacement;
                                break;
                            }
                            case Atomic::MemoryOrder::RELEASE: {
                                Internal::applyStoreBarrier(inMemoryOrder);
                                *((volatile u16*) inCell) = inReplacement;
                                break;
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
                                (void) _InterlockedExchange16((volatile short*) inCell, (short) inReplacement);
                                break;
                            }
                            default: MACRO_ENFORCE(false);
                        }
                    #endif
                #else
                    switch (inMemoryOrder) {
                        case Atomic::MemoryOrder::RELAXED: {
                            __atomic_store_n(inCell, inReplacement, __ATOMIC_RELAXED);
                            break;
                        }
                        case Atomic::MemoryOrder::RELEASE: {
                            __atomic_store_n(inCell, inReplacement, __ATOMIC_RELEASE);
                            break;
                        }
                        case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
                            __atomic_store_n(inCell, inReplacement, __ATOMIC_SEQ_CST);
                            break;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #endif
            #else
                switch (inMemoryOrder) {
                    case Atomic::MemoryOrder::RELAXED: {
                        __atomic_store_n(inCell, inReplacement, __ATOMIC_RELAXED);
                        break;
                    }
                    case Atomic::MemoryOrder::RELEASE: {
                        __atomic_store_n(inCell, inReplacement, __ATOMIC_RELEASE);
                        break;
                    }
                    case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
                        __atomic_store_n(inCell, inReplacement, __ATOMIC_SEQ_CST);
                        break;
                    }
                    default: MACRO_ENFORCE(false);
                }
            #endif
        }
        auto setret(u16* const inCell, const u16 inReplacement, const enum Atomic::MemoryOrder inMemoryOrder) -> u16 {
            MACRO_ENFORCE(inCell);

            #ifdef _WIN32
                #if defined(_MSC_VER) && !defined(__clang__)
                    #if defined(_M_ARM64)
                        switch (inMemoryOrder) {
                            case Atomic::MemoryOrder::RELAXED: return (u16) _InterlockedExchange16_nf((volatile short*) inCell, (short) inReplacement);
                            case Atomic::MemoryOrder::ACQUIRE: return (u16) _InterlockedExchange16_acq((volatile short*) inCell, (short) inReplacement);
                            case Atomic::MemoryOrder::RELEASE: return (u16) _InterlockedExchange16_rel((volatile short*) inCell, (short) inReplacement);
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM64_BARRIER_ISH);
                                _ReadWriteBarrier();
                                return (u16) _InterlockedExchange16_acq((volatile short*) inCell, (short) inReplacement);
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: return (u16) _InterlockedExchange16_nf((volatile short*) inCell, (short) inReplacement);
                            case Atomic::MemoryOrder::ACQUIRE: return (u16) _InterlockedExchange16_acq((volatile short*) inCell, (short) inReplacement);
                            case Atomic::MemoryOrder::RELEASE: return (u16) _InterlockedExchange16_rel((volatile short*) inCell, (short) inReplacement);
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM_BARRIER_ISH);
                                _ReadWriteBarrier();
                                return (u16) _InterlockedExchange16_acq((volatile short*) inCell, (short) inReplacement);
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: break;
                            case Atomic::MemoryOrder::ACQUIRE: break;
                            case Atomic::MemoryOrder::RELEASE: break;
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: break;
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: break;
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
        auto tryset(u16* const inCell, const u16 inReplacement, const u16 inAssumption, const enum Atomic::MemoryOrder inMemoryOrder) -> bool {
            MACRO_ENFORCE(inCell);

            #ifdef _WIN32
                #if defined(_MSC_VER) && !defined(__clang__)
                    #if defined(_M_ARM64)
                        switch (inMemoryOrder) {
                            case Atomic::MemoryOrder::RELAXED: {
                                const u16 original = (u16) _InterlockedCompareExchange16_nf((volatile short*) inCell, (short) inReplacement, (short) inAssumption);
                                return original == inAssumption;
                            }
                            case Atomic::MemoryOrder::ACQUIRE: {
                                const u16 original = (u16) _InterlockedCompareExchange16_acq((volatile short*) inCell, (short) inReplacement, (short) inAssumption);
                                return original == inAssumption;
                            }
                            case Atomic::MemoryOrder::RELEASE: {
                                const u16 original = (u16) _InterlockedCompareExchange16_rel((volatile short*) inCell, (short) inReplacement, (short) inAssumption);
                                return original == inAssumption;
                            }
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM64_BARRIER_ISH);
                                _ReadWriteBarrier();
                                const u16 original = (u16) _InterlockedCompareExchange16_acq((volatile short*) inCell, (short) inReplacement, (short) inAssumption);
                                return original == inAssumption;
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: {
                                const u16 original = (u16) _InterlockedCompareExchange16_nf((volatile short*) inCell, (short) inReplacement, (short) inAssumption);
                                return original == inAssumption;
                            }
                            case Atomic::MemoryOrder::ACQUIRE: {
                                const u16 original = (u16) _InterlockedCompareExchange16_acq((volatile short*) inCell, (short) inReplacement, (short) inAssumption);
                                return original == inAssumption;
                            }
                            case Atomic::MemoryOrder::RELEASE: {
                                const u16 original = (u16) _InterlockedCompareExchange16_rel((volatile short*) inCell, (short) inReplacement, (short) inAssumption);
                                return original == inAssumption;
                            }
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM_BARRIER_ISH);
                                _ReadWriteBarrier();
                                const u16 original = (u16) _InterlockedCompareExchange16_acq((volatile short*) inCell, (short) inReplacement, (short) inAssumption);
                                return original == inAssumption;
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: break;
                            case Atomic::MemoryOrder::ACQUIRE: break;
                            case Atomic::MemoryOrder::RELEASE: break;
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: break;
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: break;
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
        auto trysetret(u16* const inCell, const u16 inReplacement, const u16 inAssumption, const enum Atomic::MemoryOrder inMemoryOrder) -> u16 {
            MACRO_ENFORCE(inCell);

            #ifdef _WIN32
                #if defined(_MSC_VER) && !defined(__clang__)
                    #if defined(_M_ARM64)
                        switch (inMemoryOrder) {
                            case Atomic::MemoryOrder::RELAXED: return (u16) _InterlockedCompareExchange16_nf((volatile short*) inCell, (short) inReplacement, (short) inAssumption);
                            case Atomic::MemoryOrder::ACQUIRE: return (u16) _InterlockedCompareExchange16_acq((volatile short*) inCell, (short) inReplacement, (short) inAssumption);
                            case Atomic::MemoryOrder::RELEASE: return (u16) _InterlockedCompareExchange16_rel((volatile short*) inCell, (short) inReplacement, (short) inAssumption);
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM64_BARRIER_ISH);
                                _ReadWriteBarrier();
                                return (u16) _InterlockedCompareExchange16_acq((volatile short*) inCell, (short) inReplacement, (short) inAssumption);
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: return (u16) _InterlockedCompareExchange16_nf((volatile short*) inCell, (short) inReplacement, (short) inAssumption);
                            case Atomic::MemoryOrder::ACQUIRE: return (u16) _InterlockedCompareExchange16_acq((volatile short*) inCell, (short) inReplacement, (short) inAssumption);
                            case Atomic::MemoryOrder::RELEASE: return (u16) _InterlockedCompareExchange16_rel((volatile short*) inCell, (short) inReplacement, (short) inAssumption);
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM_BARRIER_ISH);
                                _ReadWriteBarrier();
                                return (u16) _InterlockedCompareExchange16_acq((volatile short*) inCell, (short) inReplacement, (short) inAssumption);
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: break;
                            case Atomic::MemoryOrder::ACQUIRE: break;
                            case Atomic::MemoryOrder::RELEASE: break;
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: break;
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: break;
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
        auto add(u16* const inCell, const u16 inDelta, const enum Atomic::MemoryOrder inMemoryOrder) -> void {
            MACRO_ENFORCE(inCell);

            #ifdef _WIN32
                #if defined(_MSC_VER) && !defined(__clang__)
                    #if defined(_M_ARM64)
                        switch (inMemoryOrder) {
                            case Atomic::MemoryOrder::RELAXED: {
                                (void) _InterlockedExchangeAdd16_nf((volatile short*) inCell, (short) inDelta);
                                break;
                            }
                            case Atomic::MemoryOrder::ACQUIRE: {
                                (void) _InterlockedExchangeAdd16_acq((volatile short*) inCell, (short) inDelta);
                                break;
                            }
                            case Atomic::MemoryOrder::RELEASE: {
                                (void) _InterlockedExchangeAdd16_rel((volatile short*) inCell, (short) inDelta);
                                break;
                            }
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM64_BARRIER_ISH);
                                _ReadWriteBarrier();
                                (void) _InterlockedExchangeAdd16_acq((volatile short*) inCell, (short) inDelta);
                                break;
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: {
                                (void) _InterlockedExchangeAdd16_nf((volatile short*) inCell, (short) inDelta);
                                break;
                            }
                            case Atomic::MemoryOrder::ACQUIRE: {
                                (void) _InterlockedExchangeAdd16_acq((volatile short*) inCell, (short) inDelta);
                                break;
                            }
                            case Atomic::MemoryOrder::RELEASE: {
                                (void) _InterlockedExchangeAdd16_rel((volatile short*) inCell, (short) inDelta);
                                break;
                            }
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM_BARRIER_ISH);
                                _ReadWriteBarrier();
                                (void) _InterlockedExchangeAdd16_acq((volatile short*) inCell, (short) inDelta);
                                break;
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: break;
                            case Atomic::MemoryOrder::ACQUIRE: break;
                            case Atomic::MemoryOrder::RELEASE: break;
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: break;
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: break;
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
        auto addret(u16* const inCell, const u16 inDelta, const enum Atomic::MemoryOrder inMemoryOrder) -> u16 {
            MACRO_ENFORCE(inCell);

            #ifdef _WIN32
                #if defined(_MSC_VER) && !defined(__clang__)
                    #if defined(_M_ARM64)
                        switch (inMemoryOrder) {
                            case Atomic::MemoryOrder::RELAXED: return (u16) _InterlockedExchangeAdd16_nf((volatile short*) inCell, (short) inDelta);
                            case Atomic::MemoryOrder::ACQUIRE: return (u16) _InterlockedExchangeAdd16_acq((volatile short*) inCell, (short) inDelta);
                            case Atomic::MemoryOrder::RELEASE: return (u16) _InterlockedExchangeAdd16_rel((volatile short*) inCell, (short) inDelta);
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM64_BARRIER_ISH);
                                _ReadWriteBarrier();
                                return (u16) _InterlockedExchangeAdd16_acq((volatile short*) inCell, (short) inDelta);
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: return (u16) _InterlockedExchangeAdd16_nf((volatile short*) inCell, (short) inDelta);
                            case Atomic::MemoryOrder::ACQUIRE: return (u16) _InterlockedExchangeAdd16_acq((volatile short*) inCell, (short) inDelta);
                            case Atomic::MemoryOrder::RELEASE: return (u16) _InterlockedExchangeAdd16_rel((volatile short*) inCell, (short) inDelta);
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM_BARRIER_ISH);
                                _ReadWriteBarrier();
                                return (u16) _InterlockedExchangeAdd16_acq((volatile short*) inCell, (short) inDelta);
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: break;
                            case Atomic::MemoryOrder::ACQUIRE: break;
                            case Atomic::MemoryOrder::RELEASE: break;
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: break;
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: break;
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
        auto sub(u16* const inCell, const u16 inDelta, const enum Atomic::MemoryOrder inMemoryOrder) -> void {
            MACRO_ENFORCE(inCell);

            #ifdef _WIN32
                #if defined(_MSC_VER) && !defined(__clang__)
                    #if defined(_M_ARM64)
                        switch (inMemoryOrder) {
                            case Atomic::MemoryOrder::RELAXED: {
                                (void) _InterlockedExchangeAdd16_nf((volatile short*) inCell, (short) (0 - inDelta));
                                break;
                            }
                            case Atomic::MemoryOrder::ACQUIRE: {
                                (void) _InterlockedExchangeAdd16_acq((volatile short*) inCell, (short) (0 - inDelta));
                                break;
                            }
                            case Atomic::MemoryOrder::RELEASE: {
                                (void) _InterlockedExchangeAdd16_rel((volatile short*) inCell, (short) (0 - inDelta));
                                break;
                            }
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM64_BARRIER_ISH);
                                _ReadWriteBarrier();
                                (void) _InterlockedExchangeAdd16_acq((volatile short*) inCell, (short) (0 - inDelta));
                                break;
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: {
                                (void) _InterlockedExchangeAdd16_nf((volatile short*) inCell, (short) (0 - inDelta));
                                break;
                            }
                            case Atomic::MemoryOrder::ACQUIRE: {
                                (void) _InterlockedExchangeAdd16_acq((volatile short*) inCell, (short) (0 - inDelta));
                                break;
                            }
                            case Atomic::MemoryOrder::RELEASE: {
                                (void) _InterlockedExchangeAdd16_rel((volatile short*) inCell, (short) (0 - inDelta));
                                break;
                            }
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM_BARRIER_ISH);
                                _ReadWriteBarrier();
                                (void) _InterlockedExchangeAdd16_acq((volatile short*) inCell, (short) (0 - inDelta));
                                break;
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: break;
                            case Atomic::MemoryOrder::ACQUIRE: break;
                            case Atomic::MemoryOrder::RELEASE: break;
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: break;
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: break;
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
        auto subret(u16* const inCell, const u16 inDelta, const enum Atomic::MemoryOrder inMemoryOrder) -> u16 {
            MACRO_ENFORCE(inCell);

            #ifdef _WIN32
                #if defined(_MSC_VER) && !defined(__clang__)
                    #if defined(_M_ARM64)
                        switch (inMemoryOrder) {
                            case Atomic::MemoryOrder::RELAXED: return (u16) _InterlockedExchangeAdd16_nf((volatile short*) inCell, (short) (0 - inDelta));
                            case Atomic::MemoryOrder::ACQUIRE: return (u16) _InterlockedExchangeAdd16_acq((volatile short*) inCell, (short) (0 - inDelta));
                            case Atomic::MemoryOrder::RELEASE: return (u16) _InterlockedExchangeAdd16_rel((volatile short*) inCell, (short) (0 - inDelta));
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM64_BARRIER_ISH);
                                _ReadWriteBarrier();
                                return (u16) _InterlockedExchangeAdd16_acq((volatile short*) inCell, (short) (0 - inDelta));
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: return (u16) _InterlockedExchangeAdd16_nf((volatile short*) inCell, (short) (0 - inDelta));
                            case Atomic::MemoryOrder::ACQUIRE: return (u16) _InterlockedExchangeAdd16_acq((volatile short*) inCell, (short) (0 - inDelta));
                            case Atomic::MemoryOrder::RELEASE: return (u16) _InterlockedExchangeAdd16_rel((volatile short*) inCell, (short) (0 - inDelta));
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM_BARRIER_ISH);
                                _ReadWriteBarrier();
                                return (u16) _InterlockedExchangeAdd16_acq((volatile short*) inCell, (short) (0 - inDelta));
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: break;
                            case Atomic::MemoryOrder::ACQUIRE: break;
                            case Atomic::MemoryOrder::RELEASE: break;
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: break;
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: break;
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
        auto andop(u16* const inCell, const u16 inMask, const enum Atomic::MemoryOrder inMemoryOrder) -> void {
            MACRO_ENFORCE(inCell);

            #ifdef _WIN32
                #if defined(_MSC_VER) && !defined(__clang__)
                    #if defined(_M_ARM64)
                        switch (inMemoryOrder) {
                            case Atomic::MemoryOrder::RELAXED: {
                                (void) _InterlockedAnd16_nf((volatile short*) inCell, (short) inMask);
                                break;
                            }
                            case Atomic::MemoryOrder::ACQUIRE: {
                                (void) _InterlockedAnd16_acq((volatile short*) inCell, (short) inMask);
                                break;
                            }
                            case Atomic::MemoryOrder::RELEASE: {
                                (void) _InterlockedAnd16_rel((volatile short*) inCell, (short) inMask);
                                break;
                            }
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM64_BARRIER_ISH);
                                _ReadWriteBarrier();
                                (void) _InterlockedAnd16_acq((volatile short*) inCell, (short) inMask);
                                break;
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: {
                                (void) _InterlockedAnd16_nf((volatile short*) inCell, (short) inMask);
                                break;
                            }
                            case Atomic::MemoryOrder::ACQUIRE: {
                                (void) _InterlockedAnd16_acq((volatile short*) inCell, (short) inMask);
                                break;
                            }
                            case Atomic::MemoryOrder::RELEASE: {
                                (void) _InterlockedAnd16_rel((volatile short*) inCell, (short) inMask);
                                break;
                            }
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM_BARRIER_ISH);
                                _ReadWriteBarrier();
                                (void) _InterlockedAnd16_acq((volatile short*) inCell, (short) inMask);
                                break;
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: break;
                            case Atomic::MemoryOrder::ACQUIRE: break;
                            case Atomic::MemoryOrder::RELEASE: break;
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: break;
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: break;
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
        auto andret(u16* const inCell, const u16 inMask, const enum Atomic::MemoryOrder inMemoryOrder) -> u16 {
            MACRO_ENFORCE(inCell);

            #ifdef _WIN32
                #if defined(_MSC_VER) && !defined(__clang__)
                    #if defined(_M_ARM64)
                        switch (inMemoryOrder) {
                            case Atomic::MemoryOrder::RELAXED: return (u16) _InterlockedAnd16_nf((volatile short*) inCell, (short) inMask);
                            case Atomic::MemoryOrder::ACQUIRE: return (u16) _InterlockedAnd16_acq((volatile short*) inCell, (short) inMask);
                            case Atomic::MemoryOrder::RELEASE: return (u16) _InterlockedAnd16_rel((volatile short*) inCell, (short) inMask);
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM64_BARRIER_ISH);
                                _ReadWriteBarrier();
                                return (u16) _InterlockedAnd16_acq((volatile short*) inCell, (short) inMask);
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: return (u16) _InterlockedAnd16_nf((volatile short*) inCell, (short) inMask);
                            case Atomic::MemoryOrder::ACQUIRE: return (u16) _InterlockedAnd16_acq((volatile short*) inCell, (short) inMask);
                            case Atomic::MemoryOrder::RELEASE: return (u16) _InterlockedAnd16_rel((volatile short*) inCell, (short) inMask);
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM_BARRIER_ISH);
                                _ReadWriteBarrier();
                                return (u16) _InterlockedAnd16_acq((volatile short*) inCell, (short) inMask);
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: break;
                            case Atomic::MemoryOrder::ACQUIRE: break;
                            case Atomic::MemoryOrder::RELEASE: break;
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: break;
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: break;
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
        auto orop(u16* const inCell, const u16 inMask, const enum Atomic::MemoryOrder inMemoryOrder) -> void {
            MACRO_ENFORCE(inCell);

            #ifdef _WIN32
                #if defined(_MSC_VER) && !defined(__clang__)
                    #if defined(_M_ARM64)
                        switch (inMemoryOrder) {
                            case Atomic::MemoryOrder::RELAXED: {
                                (void) _InterlockedOr16_nf((volatile short*) inCell, (short) inMask);
                                break;
                            }
                            case Atomic::MemoryOrder::ACQUIRE: {
                                (void) _InterlockedOr16_acq((volatile short*) inCell, (short) inMask);
                                break;
                            }
                            case Atomic::MemoryOrder::RELEASE: {
                                (void) _InterlockedOr16_rel((volatile short*) inCell, (short) inMask);
                                break;
                            }
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM64_BARRIER_ISH);
                                _ReadWriteBarrier();
                                (void) _InterlockedOr16_acq((volatile short*) inCell, (short) inMask);
                                break;
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: {
                                (void) _InterlockedOr16_nf((volatile short*) inCell, (short) inMask);
                                break;
                            }
                            case Atomic::MemoryOrder::ACQUIRE: {
                                (void) _InterlockedOr16_acq((volatile short*) inCell, (short) inMask);
                                break;
                            }
                            case Atomic::MemoryOrder::RELEASE: {
                                (void) _InterlockedOr16_rel((volatile short*) inCell, (short) inMask);
                                break;
                            }
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM_BARRIER_ISH);
                                _ReadWriteBarrier();
                                (void) _InterlockedOr16_acq((volatile short*) inCell, (short) inMask);
                                break;
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: break;
                            case Atomic::MemoryOrder::ACQUIRE: break;
                            case Atomic::MemoryOrder::RELEASE: break;
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: break;
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: break;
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
        auto orret(u16* const inCell, const u16 inMask, const enum Atomic::MemoryOrder inMemoryOrder) -> u16 {
            MACRO_ENFORCE(inCell);

            #ifdef _WIN32
                #if defined(_MSC_VER) && !defined(__clang__)
                    #if defined(_M_ARM64)
                        switch (inMemoryOrder) {
                            case Atomic::MemoryOrder::RELAXED: return (u16) _InterlockedOr16_nf((volatile short*) inCell, (short) inMask);
                            case Atomic::MemoryOrder::ACQUIRE: return (u16) _InterlockedOr16_acq((volatile short*) inCell, (short) inMask);
                            case Atomic::MemoryOrder::RELEASE: return (u16) _InterlockedOr16_rel((volatile short*) inCell, (short) inMask);
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM64_BARRIER_ISH);
                                _ReadWriteBarrier();
                                return (u16) _InterlockedOr16_acq((volatile short*) inCell, (short) inMask);
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: return (u16) _InterlockedOr16_nf((volatile short*) inCell, (short) inMask);
                            case Atomic::MemoryOrder::ACQUIRE: return (u16) _InterlockedOr16_acq((volatile short*) inCell, (short) inMask);
                            case Atomic::MemoryOrder::RELEASE: return (u16) _InterlockedOr16_rel((volatile short*) inCell, (short) inMask);
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM_BARRIER_ISH);
                                _ReadWriteBarrier();
                                return (u16) _InterlockedOr16_acq((volatile short*) inCell, (short) inMask);
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: break;
                            case Atomic::MemoryOrder::ACQUIRE: break;
                            case Atomic::MemoryOrder::RELEASE: break;
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: break;
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: break;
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
        auto xorop(u16* const inCell, const u16 inMask, const enum Atomic::MemoryOrder inMemoryOrder) -> void {
            MACRO_ENFORCE(inCell);

            #ifdef _WIN32
                #if defined(_MSC_VER) && !defined(__clang__)
                    #if defined(_M_ARM64)
                        switch (inMemoryOrder) {
                            case Atomic::MemoryOrder::RELAXED: {
                                (void) _InterlockedXor16_nf((volatile short*) inCell, (short) inMask);
                                break;
                            }
                            case Atomic::MemoryOrder::ACQUIRE: {
                                (void) _InterlockedXor16_acq((volatile short*) inCell, (short) inMask);
                                break;
                            }
                            case Atomic::MemoryOrder::RELEASE: {
                                (void) _InterlockedXor16_rel((volatile short*) inCell, (short) inMask);
                                break;
                            }
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM64_BARRIER_ISH);
                                _ReadWriteBarrier();
                                (void) _InterlockedXor16_acq((volatile short*) inCell, (short) inMask);
                                break;
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: {
                                (void) _InterlockedXor16_nf((volatile short*) inCell, (short) inMask);
                                break;
                            }
                            case Atomic::MemoryOrder::ACQUIRE: {
                                (void) _InterlockedXor16_acq((volatile short*) inCell, (short) inMask);
                                break;
                            }
                            case Atomic::MemoryOrder::RELEASE: {
                                (void) _InterlockedXor16_rel((volatile short*) inCell, (short) inMask);
                                break;
                            }
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM_BARRIER_ISH);
                                _ReadWriteBarrier();
                                (void) _InterlockedXor16_acq((volatile short*) inCell, (short) inMask);
                                break;
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: break;
                            case Atomic::MemoryOrder::ACQUIRE: break;
                            case Atomic::MemoryOrder::RELEASE: break;
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: break;
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: break;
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
        auto xorret(u16* const inCell, const u16 inMask, const enum Atomic::MemoryOrder inMemoryOrder) -> u16 {
            MACRO_ENFORCE(inCell);

            #ifdef _WIN32
                #if defined(_MSC_VER) && !defined(__clang__)
                    #if defined(_M_ARM64)
                        switch (inMemoryOrder) {
                            case Atomic::MemoryOrder::RELAXED: return (u16) _InterlockedXor16_nf((volatile short*) inCell, (short) inMask);
                            case Atomic::MemoryOrder::ACQUIRE: return (u16) _InterlockedXor16_acq((volatile short*) inCell, (short) inMask);
                            case Atomic::MemoryOrder::RELEASE: return (u16) _InterlockedXor16_rel((volatile short*) inCell, (short) inMask);
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM64_BARRIER_ISH);
                                _ReadWriteBarrier();
                                return (u16) _InterlockedXor16_acq((volatile short*) inCell, (short) inMask);
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: return (u16) _InterlockedXor16_nf((volatile short*) inCell, (short) inMask);
                            case Atomic::MemoryOrder::ACQUIRE: return (u16) _InterlockedXor16_acq((volatile short*) inCell, (short) inMask);
                            case Atomic::MemoryOrder::RELEASE: return (u16) _InterlockedXor16_rel((volatile short*) inCell, (short) inMask);
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM_BARRIER_ISH);
                                _ReadWriteBarrier();
                                return (u16) _InterlockedXor16_acq((volatile short*) inCell, (short) inMask);
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: break;
                            case Atomic::MemoryOrder::ACQUIRE: break;
                            case Atomic::MemoryOrder::RELEASE: break;
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: break;
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: break;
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
    }

    namespace Atomic32 {
        auto get(const u32* const inCell, const enum Atomic::MemoryOrder inMemoryOrder) -> u32 {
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
                        case Atomic::MemoryOrder::RELAXED: return __atomic_load_n(inCell, __ATOMIC_RELAXED);
                        case Atomic::MemoryOrder::ACQUIRE: return __atomic_load_n(inCell, __ATOMIC_ACQUIRE);
                        case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: return __atomic_load_n(inCell, __ATOMIC_SEQ_CST);
                        default: MACRO_ENFORCE(false);
                    }
                #endif
            #else
                switch (inMemoryOrder) {
                    case Atomic::MemoryOrder::RELAXED: return __atomic_load_n(inCell, __ATOMIC_RELAXED);
                    case Atomic::MemoryOrder::ACQUIRE: return __atomic_load_n(inCell, __ATOMIC_ACQUIRE);
                    case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: return __atomic_load_n(inCell, __ATOMIC_SEQ_CST);
                    default: MACRO_ENFORCE(false);
                }
            #endif
        }
        auto set(u32* const inCell, const u32 inReplacement, const enum Atomic::MemoryOrder inMemoryOrder) -> void {
            MACRO_ENFORCE(inCell);

            #ifdef _WIN32
                #if defined(_MSC_VER) && !defined(__clang__)
                    #if defined(_M_ARM64)
                        switch (inMemoryOrder) {
                            case Atomic::MemoryOrder::RELAXED: {
                                __iso_volatile_store32((volatile __int32*) inCell, (__int32) inReplacement);
                                break;
                            }
                            case Atomic::MemoryOrder::RELEASE: {
                                Internal::applyStoreBarrier(inMemoryOrder);
                                __iso_volatile_store32((volatile __int32*) inCell, (__int32) inReplacement);
                                break;
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: {
                                __iso_volatile_store32((volatile __int32*) inCell, (__int32) inReplacement);
                                break;
                            }
                            case Atomic::MemoryOrder::RELEASE: {
                                Internal::applyStoreBarrier(inMemoryOrder);
                                __iso_volatile_store32((volatile __int32*) inCell, (__int32) inReplacement);
                                break;
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: {
                                *((volatile u32*) inCell) = inReplacement;
                                break;
                            }
                            case Atomic::MemoryOrder::RELEASE: {
                                Internal::applyStoreBarrier(inMemoryOrder);
                                *((volatile u32*) inCell) = inReplacement;
                                break;
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
                                (void) _InterlockedExchange((volatile long*) inCell, (long) inReplacement);
                                break;
                            }
                            default: MACRO_ENFORCE(false);
                        }
                    #endif
                #else
                    switch (inMemoryOrder) {
                        case Atomic::MemoryOrder::RELAXED: {
                            __atomic_store_n(inCell, inReplacement, __ATOMIC_RELAXED);
                            break;
                        }
                        case Atomic::MemoryOrder::RELEASE: {
                            __atomic_store_n(inCell, inReplacement, __ATOMIC_RELEASE);
                            break;
                        }
                        case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
                            __atomic_store_n(inCell, inReplacement, __ATOMIC_SEQ_CST);
                            break;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #endif
            #else
                switch (inMemoryOrder) {
                    case Atomic::MemoryOrder::RELAXED: {
                        __atomic_store_n(inCell, inReplacement, __ATOMIC_RELAXED);
                        break;
                    }
                    case Atomic::MemoryOrder::RELEASE: {
                        __atomic_store_n(inCell, inReplacement, __ATOMIC_RELEASE);
                        break;
                    }
                    case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
                        __atomic_store_n(inCell, inReplacement, __ATOMIC_SEQ_CST);
                        break;
                    }
                    default: MACRO_ENFORCE(false);
                }
            #endif
        }
        auto setret(u32* const inCell, const u32 inReplacement, const enum Atomic::MemoryOrder inMemoryOrder) -> u32 {
            MACRO_ENFORCE(inCell);

            #ifdef _WIN32
                #if defined(_MSC_VER) && !defined(__clang__)
                    #if defined(_M_ARM64)
                        switch (inMemoryOrder) {
                            case Atomic::MemoryOrder::RELAXED: return (u32) _InterlockedExchange_nf((volatile long*) inCell, (long) inReplacement);
                            case Atomic::MemoryOrder::ACQUIRE: return (u32) _InterlockedExchange_acq((volatile long*) inCell, (long) inReplacement);
                            case Atomic::MemoryOrder::RELEASE: return (u32) _InterlockedExchange_rel((volatile long*) inCell, (long) inReplacement);
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM64_BARRIER_ISH);
                                _ReadWriteBarrier();
                                return (u32) _InterlockedExchange_acq((volatile long*) inCell, (long) inReplacement);
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: return (u32) _InterlockedExchange_nf((volatile long*) inCell, (long) inReplacement);
                            case Atomic::MemoryOrder::ACQUIRE: return (u32) _InterlockedExchange_acq((volatile long*) inCell, (long) inReplacement);
                            case Atomic::MemoryOrder::RELEASE: return (u32) _InterlockedExchange_rel((volatile long*) inCell, (long) inReplacement);
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM_BARRIER_ISH);
                                _ReadWriteBarrier();
                                return (u32) _InterlockedExchange_acq((volatile long*) inCell, (long) inReplacement);
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: break;
                            case Atomic::MemoryOrder::ACQUIRE: break;
                            case Atomic::MemoryOrder::RELEASE: break;
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: break;
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: break;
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
        auto tryset(u32* const inCell, const u32 inReplacement, const u32 inAssumption, const enum Atomic::MemoryOrder inMemoryOrder) -> bool {
            MACRO_ENFORCE(inCell);

            #ifdef _WIN32
                #if defined(_MSC_VER) && !defined(__clang__)
                    #if defined(_M_ARM64)
                        switch (inMemoryOrder) {
                            case Atomic::MemoryOrder::RELAXED: {
                                const u32 original = (u32) _InterlockedCompareExchange_nf((volatile long*) inCell, (long) inReplacement, (long) inAssumption);
                                return original == inAssumption;
                            }
                            case Atomic::MemoryOrder::ACQUIRE: {
                                const u32 original = (u32) _InterlockedCompareExchange_acq((volatile long*) inCell, (long) inReplacement, (long) inAssumption);
                                return original == inAssumption;
                            }
                            case Atomic::MemoryOrder::RELEASE: {
                                const u32 original = (u32) _InterlockedCompareExchange_rel((volatile long*) inCell, (long) inReplacement, (long) inAssumption);
                                return original == inAssumption;
                            }
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM64_BARRIER_ISH);
                                _ReadWriteBarrier();
                                const u32 original = (u32) _InterlockedCompareExchange_acq((volatile long*) inCell, (long) inReplacement, (long) inAssumption);
                                return original == inAssumption;
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: {
                                const u32 original = (u32) _InterlockedCompareExchange_nf((volatile long*) inCell, (long) inReplacement, (long) inAssumption);
                                return original == inAssumption;
                            }
                            case Atomic::MemoryOrder::ACQUIRE: {
                                const u32 original = (u32) _InterlockedCompareExchange_acq((volatile long*) inCell, (long) inReplacement, (long) inAssumption);
                                return original == inAssumption;
                            }
                            case Atomic::MemoryOrder::RELEASE: {
                                const u32 original = (u32) _InterlockedCompareExchange_rel((volatile long*) inCell, (long) inReplacement, (long) inAssumption);
                                return original == inAssumption;
                            }
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM_BARRIER_ISH);
                                _ReadWriteBarrier();
                                const u32 original = (u32) _InterlockedCompareExchange_acq((volatile long*) inCell, (long) inReplacement, (long) inAssumption);
                                return original == inAssumption;
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: break;
                            case Atomic::MemoryOrder::ACQUIRE: break;
                            case Atomic::MemoryOrder::RELEASE: break;
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: break;
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: break;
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
        auto trysetret(u32* const inCell, const u32 inReplacement, const u32 inAssumption, const enum Atomic::MemoryOrder inMemoryOrder) -> u32 {
            MACRO_ENFORCE(inCell);

            #ifdef _WIN32
                #if defined(_MSC_VER) && !defined(__clang__)
                    #if defined(_M_ARM64)
                        switch (inMemoryOrder) {
                            case Atomic::MemoryOrder::RELAXED: return (u32) _InterlockedCompareExchange_nf((volatile long*) inCell, (long) inReplacement, (long) inAssumption);
                            case Atomic::MemoryOrder::ACQUIRE: return (u32) _InterlockedCompareExchange_acq((volatile long*) inCell, (long) inReplacement, (long) inAssumption);
                            case Atomic::MemoryOrder::RELEASE: return (u32) _InterlockedCompareExchange_rel((volatile long*) inCell, (long) inReplacement, (long) inAssumption);
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM64_BARRIER_ISH);
                                _ReadWriteBarrier();
                                return (u32) _InterlockedCompareExchange_acq((volatile long*) inCell, (long) inReplacement, (long) inAssumption);
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: return (u32) _InterlockedCompareExchange_nf((volatile long*) inCell, (long) inReplacement, (long) inAssumption);
                            case Atomic::MemoryOrder::ACQUIRE: return (u32) _InterlockedCompareExchange_acq((volatile long*) inCell, (long) inReplacement, (long) inAssumption);
                            case Atomic::MemoryOrder::RELEASE: return (u32) _InterlockedCompareExchange_rel((volatile long*) inCell, (long) inReplacement, (long) inAssumption);
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM_BARRIER_ISH);
                                _ReadWriteBarrier();
                                return (u32) _InterlockedCompareExchange_acq((volatile long*) inCell, (long) inReplacement, (long) inAssumption);
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: break;
                            case Atomic::MemoryOrder::ACQUIRE: break;
                            case Atomic::MemoryOrder::RELEASE: break;
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: break;
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: break;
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
        auto add(u32* const inCell, const u32 inDelta, const enum Atomic::MemoryOrder inMemoryOrder) -> void {
            MACRO_ENFORCE(inCell);

            #ifdef _WIN32
                #if defined(_MSC_VER) && !defined(__clang__)
                    #if defined(_M_ARM64)
                        switch (inMemoryOrder) {
                            case Atomic::MemoryOrder::RELAXED: {
                                (void) _InterlockedExchangeAdd_nf((volatile long*) inCell, (long) inDelta);
                                break;
                            }
                            case Atomic::MemoryOrder::ACQUIRE: {
                                (void) _InterlockedExchangeAdd_acq((volatile long*) inCell, (long) inDelta);
                                break;
                            }
                            case Atomic::MemoryOrder::RELEASE: {
                                (void) _InterlockedExchangeAdd_rel((volatile long*) inCell, (long) inDelta);
                                break;
                            }
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM64_BARRIER_ISH);
                                _ReadWriteBarrier();
                                (void) _InterlockedExchangeAdd_acq((volatile long*) inCell, (long) inDelta);
                                break;
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: {
                                (void) _InterlockedExchangeAdd_nf((volatile long*) inCell, (long) inDelta);
                                break;
                            }
                            case Atomic::MemoryOrder::ACQUIRE: {
                                (void) _InterlockedExchangeAdd_acq((volatile long*) inCell, (long) inDelta);
                                break;
                            }
                            case Atomic::MemoryOrder::RELEASE: {
                                (void) _InterlockedExchangeAdd_rel((volatile long*) inCell, (long) inDelta);
                                break;
                            }
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM_BARRIER_ISH);
                                _ReadWriteBarrier();
                                (void) _InterlockedExchangeAdd_acq((volatile long*) inCell, (long) inDelta);
                                break;
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: break;
                            case Atomic::MemoryOrder::ACQUIRE: break;
                            case Atomic::MemoryOrder::RELEASE: break;
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: break;
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: break;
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
        auto addret(u32* const inCell, const u32 inDelta, const enum Atomic::MemoryOrder inMemoryOrder) -> u32 {
            MACRO_ENFORCE(inCell);

            #ifdef _WIN32
                #if defined(_MSC_VER) && !defined(__clang__)
                    #if defined(_M_ARM64)
                        switch (inMemoryOrder) {
                            case Atomic::MemoryOrder::RELAXED: return (u32) _InterlockedExchangeAdd_nf((volatile long*) inCell, (long) inDelta);
                            case Atomic::MemoryOrder::ACQUIRE: return (u32) _InterlockedExchangeAdd_acq((volatile long*) inCell, (long) inDelta);
                            case Atomic::MemoryOrder::RELEASE: return (u32) _InterlockedExchangeAdd_rel((volatile long*) inCell, (long) inDelta);
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM64_BARRIER_ISH);
                                _ReadWriteBarrier();
                                return (u32) _InterlockedExchangeAdd_acq((volatile long*) inCell, (long) inDelta);
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: return (u32) _InterlockedExchangeAdd_nf((volatile long*) inCell, (long) inDelta);
                            case Atomic::MemoryOrder::ACQUIRE: return (u32) _InterlockedExchangeAdd_acq((volatile long*) inCell, (long) inDelta);
                            case Atomic::MemoryOrder::RELEASE: return (u32) _InterlockedExchangeAdd_rel((volatile long*) inCell, (long) inDelta);
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM_BARRIER_ISH);
                                _ReadWriteBarrier();
                                return (u32) _InterlockedExchangeAdd_acq((volatile long*) inCell, (long) inDelta);
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: break;
                            case Atomic::MemoryOrder::ACQUIRE: break;
                            case Atomic::MemoryOrder::RELEASE: break;
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: break;
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: break;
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
        auto sub(u32* const inCell, const u32 inDelta, const enum Atomic::MemoryOrder inMemoryOrder) -> void {
            MACRO_ENFORCE(inCell);

            #ifdef _WIN32
                #if defined(_MSC_VER) && !defined(__clang__)
                    #if defined(_M_ARM64)
                        switch (inMemoryOrder) {
                            case Atomic::MemoryOrder::RELAXED: {
                                (void) _InterlockedExchangeAdd_nf((volatile long*) inCell, (long) (0 - inDelta));
                                break;
                            }
                            case Atomic::MemoryOrder::ACQUIRE: {
                                (void) _InterlockedExchangeAdd_acq((volatile long*) inCell, (long) (0 - inDelta));
                                break;
                            }
                            case Atomic::MemoryOrder::RELEASE: {
                                (void) _InterlockedExchangeAdd_rel((volatile long*) inCell, (long) (0 - inDelta));
                                break;
                            }
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM64_BARRIER_ISH);
                                _ReadWriteBarrier();
                                (void) _InterlockedExchangeAdd_acq((volatile long*) inCell, (long) (0 - inDelta));
                                break;
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: {
                                (void) _InterlockedExchangeAdd_nf((volatile long*) inCell, (long) (0 - inDelta));
                                break;
                            }
                            case Atomic::MemoryOrder::ACQUIRE: {
                                (void) _InterlockedExchangeAdd_acq((volatile long*) inCell, (long) (0 - inDelta));
                                break;
                            }
                            case Atomic::MemoryOrder::RELEASE: {
                                (void) _InterlockedExchangeAdd_rel((volatile long*) inCell, (long) (0 - inDelta));
                                break;
                            }
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM_BARRIER_ISH);
                                _ReadWriteBarrier();
                                (void) _InterlockedExchangeAdd_acq((volatile long*) inCell, (long) (0 - inDelta));
                                break;
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: break;
                            case Atomic::MemoryOrder::ACQUIRE: break;
                            case Atomic::MemoryOrder::RELEASE: break;
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: break;
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: break;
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
        auto subret(u32* const inCell, const u32 inDelta, const enum Atomic::MemoryOrder inMemoryOrder) -> u32 {
            MACRO_ENFORCE(inCell);

            #ifdef _WIN32
                #if defined(_MSC_VER) && !defined(__clang__)
                    #if defined(_M_ARM64)
                        switch (inMemoryOrder) {
                            case Atomic::MemoryOrder::RELAXED: return (u32) _InterlockedExchangeAdd_nf((volatile long*) inCell, (long) (0 - inDelta));
                            case Atomic::MemoryOrder::ACQUIRE: return (u32) _InterlockedExchangeAdd_acq((volatile long*) inCell, (long) (0 - inDelta));
                            case Atomic::MemoryOrder::RELEASE: return (u32) _InterlockedExchangeAdd_rel((volatile long*) inCell, (long) (0 - inDelta));
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM64_BARRIER_ISH);
                                _ReadWriteBarrier();
                                return (u32) _InterlockedExchangeAdd_acq((volatile long*) inCell, (long) (0 - inDelta));
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: return (u32) _InterlockedExchangeAdd_nf((volatile long*) inCell, (long) (0 - inDelta));
                            case Atomic::MemoryOrder::ACQUIRE: return (u32) _InterlockedExchangeAdd_acq((volatile long*) inCell, (long) (0 - inDelta));
                            case Atomic::MemoryOrder::RELEASE: return (u32) _InterlockedExchangeAdd_rel((volatile long*) inCell, (long) (0 - inDelta));
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM_BARRIER_ISH);
                                _ReadWriteBarrier();
                                return (u32) _InterlockedExchangeAdd_acq((volatile long*) inCell, (long) (0 - inDelta));
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: break;
                            case Atomic::MemoryOrder::ACQUIRE: break;
                            case Atomic::MemoryOrder::RELEASE: break;
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: break;
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: break;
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
        auto andop(u32* const inCell, const u32 inMask, const enum Atomic::MemoryOrder inMemoryOrder) -> void {
            MACRO_ENFORCE(inCell);

            #ifdef _WIN32
                #if defined(_MSC_VER) && !defined(__clang__)
                    #if defined(_M_ARM64)
                        switch (inMemoryOrder) {
                            case Atomic::MemoryOrder::RELAXED: {
                                (void) _InterlockedAnd_nf((volatile long*) inCell, (long) inMask);
                                break;
                            }
                            case Atomic::MemoryOrder::ACQUIRE: {
                                (void) _InterlockedAnd_acq((volatile long*) inCell, (long) inMask);
                                break;
                            }
                            case Atomic::MemoryOrder::RELEASE: {
                                (void) _InterlockedAnd_rel((volatile long*) inCell, (long) inMask);
                                break;
                            }
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM64_BARRIER_ISH);
                                _ReadWriteBarrier();
                                (void) _InterlockedAnd_acq((volatile long*) inCell, (long) inMask);
                                break;
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: {
                                (void) _InterlockedAnd_nf((volatile long*) inCell, (long) inMask);
                                break;
                            }
                            case Atomic::MemoryOrder::ACQUIRE: {
                                (void) _InterlockedAnd_acq((volatile long*) inCell, (long) inMask);
                                break;
                            }
                            case Atomic::MemoryOrder::RELEASE: {
                                (void) _InterlockedAnd_rel((volatile long*) inCell, (long) inMask);
                                break;
                            }
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM_BARRIER_ISH);
                                _ReadWriteBarrier();
                                (void) _InterlockedAnd_acq((volatile long*) inCell, (long) inMask);
                                break;
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: break;
                            case Atomic::MemoryOrder::ACQUIRE: break;
                            case Atomic::MemoryOrder::RELEASE: break;
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: break;
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: break;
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
        auto andret(u32* const inCell, const u32 inMask, const enum Atomic::MemoryOrder inMemoryOrder) -> u32 {
            MACRO_ENFORCE(inCell);

            #ifdef _WIN32
                #if defined(_MSC_VER) && !defined(__clang__)
                    #if defined(_M_ARM64)
                        switch (inMemoryOrder) {
                            case Atomic::MemoryOrder::RELAXED: return (u32) _InterlockedAnd_nf((volatile long*) inCell, (long) inMask);
                            case Atomic::MemoryOrder::ACQUIRE: return (u32) _InterlockedAnd_acq((volatile long*) inCell, (long) inMask);
                            case Atomic::MemoryOrder::RELEASE: return (u32) _InterlockedAnd_rel((volatile long*) inCell, (long) inMask);
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM64_BARRIER_ISH);
                                _ReadWriteBarrier();
                                return (u32) _InterlockedAnd_acq((volatile long*) inCell, (long) inMask);
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: return (u32) _InterlockedAnd_nf((volatile long*) inCell, (long) inMask);
                            case Atomic::MemoryOrder::ACQUIRE: return (u32) _InterlockedAnd_acq((volatile long*) inCell, (long) inMask);
                            case Atomic::MemoryOrder::RELEASE: return (u32) _InterlockedAnd_rel((volatile long*) inCell, (long) inMask);
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM_BARRIER_ISH);
                                _ReadWriteBarrier();
                                return (u32) _InterlockedAnd_acq((volatile long*) inCell, (long) inMask);
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: break;
                            case Atomic::MemoryOrder::ACQUIRE: break;
                            case Atomic::MemoryOrder::RELEASE: break;
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: break;
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: break;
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
        auto orop(u32* const inCell, const u32 inMask, const enum Atomic::MemoryOrder inMemoryOrder) -> void {
            MACRO_ENFORCE(inCell);

            #ifdef _WIN32
                #if defined(_MSC_VER) && !defined(__clang__)
                    #if defined(_M_ARM64)
                        switch (inMemoryOrder) {
                            case Atomic::MemoryOrder::RELAXED: {
                                (void) _InterlockedOr_nf((volatile long*) inCell, (long) inMask);
                                break;
                            }
                            case Atomic::MemoryOrder::ACQUIRE: {
                                (void) _InterlockedOr_acq((volatile long*) inCell, (long) inMask);
                                break;
                            }
                            case Atomic::MemoryOrder::RELEASE: {
                                (void) _InterlockedOr_rel((volatile long*) inCell, (long) inMask);
                                break;
                            }
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM64_BARRIER_ISH);
                                _ReadWriteBarrier();
                                (void) _InterlockedOr_acq((volatile long*) inCell, (long) inMask);
                                break;
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: {
                                (void) _InterlockedOr_nf((volatile long*) inCell, (long) inMask);
                                break;
                            }
                            case Atomic::MemoryOrder::ACQUIRE: {
                                (void) _InterlockedOr_acq((volatile long*) inCell, (long) inMask);
                                break;
                            }
                            case Atomic::MemoryOrder::RELEASE: {
                                (void) _InterlockedOr_rel((volatile long*) inCell, (long) inMask);
                                break;
                            }
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM_BARRIER_ISH);
                                _ReadWriteBarrier();
                                (void) _InterlockedOr_acq((volatile long*) inCell, (long) inMask);
                                break;
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: break;
                            case Atomic::MemoryOrder::ACQUIRE: break;
                            case Atomic::MemoryOrder::RELEASE: break;
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: break;
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: break;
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
        auto orret(u32* const inCell, const u32 inMask, const enum Atomic::MemoryOrder inMemoryOrder) -> u32 {
            MACRO_ENFORCE(inCell);

            #ifdef _WIN32
                #if defined(_MSC_VER) && !defined(__clang__)
                    #if defined(_M_ARM64)
                        switch (inMemoryOrder) {
                            case Atomic::MemoryOrder::RELAXED: return (u32) _InterlockedOr_nf((volatile long*) inCell, (long) inMask);
                            case Atomic::MemoryOrder::ACQUIRE: return (u32) _InterlockedOr_acq((volatile long*) inCell, (long) inMask);
                            case Atomic::MemoryOrder::RELEASE: return (u32) _InterlockedOr_rel((volatile long*) inCell, (long) inMask);
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM64_BARRIER_ISH);
                                _ReadWriteBarrier();
                                return (u32) _InterlockedOr_acq((volatile long*) inCell, (long) inMask);
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: return (u32) _InterlockedOr_nf((volatile long*) inCell, (long) inMask);
                            case Atomic::MemoryOrder::ACQUIRE: return (u32) _InterlockedOr_acq((volatile long*) inCell, (long) inMask);
                            case Atomic::MemoryOrder::RELEASE: return (u32) _InterlockedOr_rel((volatile long*) inCell, (long) inMask);
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM_BARRIER_ISH);
                                _ReadWriteBarrier();
                                return (u32) _InterlockedOr_acq((volatile long*) inCell, (long) inMask);
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: break;
                            case Atomic::MemoryOrder::ACQUIRE: break;
                            case Atomic::MemoryOrder::RELEASE: break;
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: break;
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: break;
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
        auto xorop(u32* const inCell, const u32 inMask, const enum Atomic::MemoryOrder inMemoryOrder) -> void {
            MACRO_ENFORCE(inCell);

            #ifdef _WIN32
                #if defined(_MSC_VER) && !defined(__clang__)
                    #if defined(_M_ARM64)
                        switch (inMemoryOrder) {
                            case Atomic::MemoryOrder::RELAXED: {
                                (void) _InterlockedXor_nf((volatile long*) inCell, (long) inMask);
                                break;
                            }
                            case Atomic::MemoryOrder::ACQUIRE: {
                                (void) _InterlockedXor_acq((volatile long*) inCell, (long) inMask);
                                break;
                            }
                            case Atomic::MemoryOrder::RELEASE: {
                                (void) _InterlockedXor_rel((volatile long*) inCell, (long) inMask);
                                break;
                            }
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM64_BARRIER_ISH);
                                _ReadWriteBarrier();
                                (void) _InterlockedXor_acq((volatile long*) inCell, (long) inMask);
                                break;
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: {
                                (void) _InterlockedXor_nf((volatile long*) inCell, (long) inMask);
                                break;
                            }
                            case Atomic::MemoryOrder::ACQUIRE: {
                                (void) _InterlockedXor_acq((volatile long*) inCell, (long) inMask);
                                break;
                            }
                            case Atomic::MemoryOrder::RELEASE: {
                                (void) _InterlockedXor_rel((volatile long*) inCell, (long) inMask);
                                break;
                            }
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM_BARRIER_ISH);
                                _ReadWriteBarrier();
                                (void) _InterlockedXor_acq((volatile long*) inCell, (long) inMask);
                                break;
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: break;
                            case Atomic::MemoryOrder::ACQUIRE: break;
                            case Atomic::MemoryOrder::RELEASE: break;
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: break;
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: break;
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
        auto xorret(u32* const inCell, const u32 inMask, const enum Atomic::MemoryOrder inMemoryOrder) -> u32 {
            MACRO_ENFORCE(inCell);

            #ifdef _WIN32
                #if defined(_MSC_VER) && !defined(__clang__)
                    #if defined(_M_ARM64)
                        switch (inMemoryOrder) {
                            case Atomic::MemoryOrder::RELAXED: return (u32) _InterlockedXor_nf((volatile long*) inCell, (long) inMask);
                            case Atomic::MemoryOrder::ACQUIRE: return (u32) _InterlockedXor_acq((volatile long*) inCell, (long) inMask);
                            case Atomic::MemoryOrder::RELEASE: return (u32) _InterlockedXor_rel((volatile long*) inCell, (long) inMask);
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM64_BARRIER_ISH);
                                _ReadWriteBarrier();
                                return (u32) _InterlockedXor_acq((volatile long*) inCell, (long) inMask);
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: return (u32) _InterlockedXor_nf((volatile long*) inCell, (long) inMask);
                            case Atomic::MemoryOrder::ACQUIRE: return (u32) _InterlockedXor_acq((volatile long*) inCell, (long) inMask);
                            case Atomic::MemoryOrder::RELEASE: return (u32) _InterlockedXor_rel((volatile long*) inCell, (long) inMask);
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM_BARRIER_ISH);
                                _ReadWriteBarrier();
                                return (u32) _InterlockedXor_acq((volatile long*) inCell, (long) inMask);
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: break;
                            case Atomic::MemoryOrder::ACQUIRE: break;
                            case Atomic::MemoryOrder::RELEASE: break;
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: break;
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: break;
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
    }

    namespace Atomic64 {
        auto get(const u64* const inCell, const enum Atomic::MemoryOrder inMemoryOrder) -> u64 {
            MACRO_ENFORCE(inCell);

            #ifdef _WIN32
                #if defined(_MSC_VER) && !defined(__clang__)
                    #if defined(_M_ARM64)
                        const u64 value = (u64) __iso_volatile_load64((const volatile LONG64*) inCell);
                        Internal::applyLoadBarrier(inMemoryOrder);
                        return value;
                    #elif defined(_M_ARM)
                        switch (inMemoryOrder) {
                            case Atomic::MemoryOrder::RELAXED: return (u64) _InterlockedCompareExchange64_nf((volatile LONG64*) inCell, 0, 0);
                            case Atomic::MemoryOrder::ACQUIRE: return (u64) _InterlockedCompareExchange64_acq((volatile LONG64*) inCell, 0, 0);
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                        case Atomic::MemoryOrder::RELAXED: return __atomic_load_n(inCell, __ATOMIC_RELAXED);
                        case Atomic::MemoryOrder::ACQUIRE: return __atomic_load_n(inCell, __ATOMIC_ACQUIRE);
                        case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: return __atomic_load_n(inCell, __ATOMIC_SEQ_CST);
                        default: MACRO_ENFORCE(false);
                    }
                #endif
            #else
                switch (inMemoryOrder) {
                    case Atomic::MemoryOrder::RELAXED: return __atomic_load_n(inCell, __ATOMIC_RELAXED);
                    case Atomic::MemoryOrder::ACQUIRE: return __atomic_load_n(inCell, __ATOMIC_ACQUIRE);
                    case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: return __atomic_load_n(inCell, __ATOMIC_SEQ_CST);
                    default: MACRO_ENFORCE(false);
                }
            #endif
        }
        auto set(u64* const inCell, const u64 inReplacement, const enum Atomic::MemoryOrder inMemoryOrder) -> void {
            MACRO_ENFORCE(inCell);

            #ifdef _WIN32
                #if defined(_MSC_VER) && !defined(__clang__)
                    #if defined(_M_ARM64)
                        switch (inMemoryOrder) {
                            case Atomic::MemoryOrder::RELAXED: {
                                __iso_volatile_store64((volatile LONG64*) inCell, (LONG64) inReplacement);
                                break;
                            }
                            case Atomic::MemoryOrder::RELEASE: {
                                Internal::applyStoreBarrier(inMemoryOrder);
                                __iso_volatile_store64((volatile LONG64*) inCell, (LONG64) inReplacement);
                                break;
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: {
                                (void) _InterlockedExchange64_nf((volatile LONG64*) inCell, (LONG64) inReplacement);
                                break;
                            }
                            case Atomic::MemoryOrder::RELEASE: {
                                (void) _InterlockedExchange64_rel((volatile LONG64*) inCell, (LONG64) inReplacement);
                                break;
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                                case Atomic::MemoryOrder::RELAXED: {
                                    (void) _InterlockedExchange64((volatile LONG64*) inCell, (LONG64) inReplacement);
                                    break;
                                }
                                case Atomic::MemoryOrder::RELEASE: {
                                    (void) _InterlockedExchange64((volatile LONG64*) inCell, (LONG64) inReplacement);
                                    break;
                                }
                                case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
                                    (void) _InterlockedExchange64((volatile LONG64*) inCell, (LONG64) inReplacement);
                                    break;
                                }
                                default: MACRO_ENFORCE(false);
                            }
                        #else
                            switch (inMemoryOrder) {
                                case Atomic::MemoryOrder::RELAXED: {
                                    *((volatile LONG64*) inCell) = (LONG64) inReplacement;
                                    break;
                                }
                                case Atomic::MemoryOrder::RELEASE: {
                                    Internal::applyStoreBarrier(inMemoryOrder);
                                    *((volatile LONG64*) inCell) = (LONG64) inReplacement;
                                    break;
                                }
                                case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
                                    (void) _InterlockedExchange64((volatile LONG64*) inCell, (LONG64) inReplacement);
                                    break;
                                }
                                default: MACRO_ENFORCE(false);
                            }
                        #endif
                    #endif
                #else
                    switch (inMemoryOrder) {
                        case Atomic::MemoryOrder::RELAXED: {
                            __atomic_store_n(inCell, inReplacement, __ATOMIC_RELAXED);
                            break;
                        }
                        case Atomic::MemoryOrder::RELEASE: {
                            __atomic_store_n(inCell, inReplacement, __ATOMIC_RELEASE);
                            break;
                        }
                        case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
                            __atomic_store_n(inCell, inReplacement, __ATOMIC_SEQ_CST);
                            break;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #endif
            #else
                switch (inMemoryOrder) {
                    case Atomic::MemoryOrder::RELAXED: {
                        __atomic_store_n(inCell, inReplacement, __ATOMIC_RELAXED);
                        break;
                    }
                    case Atomic::MemoryOrder::RELEASE: {
                        __atomic_store_n(inCell, inReplacement, __ATOMIC_RELEASE);
                        break;
                    }
                    case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
                        __atomic_store_n(inCell, inReplacement, __ATOMIC_SEQ_CST);
                        break;
                    }
                    default: MACRO_ENFORCE(false);
                }
            #endif
        }
        auto setret(u64* const inCell, const u64 inReplacement, const enum Atomic::MemoryOrder inMemoryOrder) -> u64 {
            MACRO_ENFORCE(inCell);

            #ifdef _WIN32
                #if defined(_MSC_VER) && !defined(__clang__)
                    #if defined(_M_ARM64)
                        switch (inMemoryOrder) {
                            case Atomic::MemoryOrder::RELAXED: return (u64) _InterlockedExchange64_nf((volatile LONG64*) inCell, (LONG64) inReplacement);
                            case Atomic::MemoryOrder::ACQUIRE: return (u64) _InterlockedExchange64_acq((volatile LONG64*) inCell, (LONG64) inReplacement);
                            case Atomic::MemoryOrder::RELEASE: return (u64) _InterlockedExchange64_rel((volatile LONG64*) inCell, (LONG64) inReplacement);
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM64_BARRIER_ISH);
                                _ReadWriteBarrier();
                                return (u64) _InterlockedExchange64_acq((volatile LONG64*) inCell, (LONG64) inReplacement);
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: return (u64) _InterlockedExchange64_nf((volatile LONG64*) inCell, (LONG64) inReplacement);
                            case Atomic::MemoryOrder::ACQUIRE: return (u64) _InterlockedExchange64_acq((volatile LONG64*) inCell, (LONG64) inReplacement);
                            case Atomic::MemoryOrder::RELEASE: return (u64) _InterlockedExchange64_rel((volatile LONG64*) inCell, (LONG64) inReplacement);
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM_BARRIER_ISH);
                                _ReadWriteBarrier();
                                return (u64) _InterlockedExchange64_acq((volatile LONG64*) inCell, (LONG64) inReplacement);
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: break;
                            case Atomic::MemoryOrder::ACQUIRE: break;
                            case Atomic::MemoryOrder::RELEASE: break;
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: break;
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: break;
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
        auto tryset(u64* const inCell, const u64 inReplacement, const u64 inAssumption, const enum Atomic::MemoryOrder inMemoryOrder) -> bool {
            MACRO_ENFORCE(inCell);

            #ifdef _WIN32
                #if defined(_MSC_VER) && !defined(__clang__)
                    #if defined(_M_ARM64)
                        switch (inMemoryOrder) {
                            case Atomic::MemoryOrder::RELAXED: {
                                const u64 original = (u64) _InterlockedCompareExchange64_nf((volatile LONG64*) inCell, (LONG64) inReplacement, (LONG64) inAssumption);
                                return original == inAssumption;
                            }
                            case Atomic::MemoryOrder::ACQUIRE: {
                                const u64 original = (u64) _InterlockedCompareExchange64_acq((volatile LONG64*) inCell, (LONG64) inReplacement, (LONG64) inAssumption);
                                return original == inAssumption;
                            }
                            case Atomic::MemoryOrder::RELEASE: {
                                const u64 original = (u64) _InterlockedCompareExchange64_rel((volatile LONG64*) inCell, (LONG64) inReplacement, (LONG64) inAssumption);
                                return original == inAssumption;
                            }
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM64_BARRIER_ISH);
                                _ReadWriteBarrier();
                                const u64 original = (u64) _InterlockedCompareExchange64_acq((volatile LONG64*) inCell, (LONG64) inReplacement, (LONG64) inAssumption);
                                return original == inAssumption;
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: {
                                const u64 original = (u64) _InterlockedCompareExchange64_nf((volatile LONG64*) inCell, (LONG64) inReplacement, (LONG64) inAssumption);
                                return original == inAssumption;
                            }
                            case Atomic::MemoryOrder::ACQUIRE: {
                                const u64 original = (u64) _InterlockedCompareExchange64_acq((volatile LONG64*) inCell, (LONG64) inReplacement, (LONG64) inAssumption);
                                return original == inAssumption;
                            }
                            case Atomic::MemoryOrder::RELEASE: {
                                const u64 original = (u64) _InterlockedCompareExchange64_rel((volatile LONG64*) inCell, (LONG64) inReplacement, (LONG64) inAssumption);
                                return original == inAssumption;
                            }
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM_BARRIER_ISH);
                                _ReadWriteBarrier();
                                const u64 original = (u64) _InterlockedCompareExchange64_acq((volatile LONG64*) inCell, (LONG64) inReplacement, (LONG64) inAssumption);
                                return original == inAssumption;
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: break;
                            case Atomic::MemoryOrder::ACQUIRE: break;
                            case Atomic::MemoryOrder::RELEASE: break;
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: break;
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: break;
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
        auto trysetret(u64* const inCell, const u64 inReplacement, const u64 inAssumption, const enum Atomic::MemoryOrder inMemoryOrder) -> u64 {
            MACRO_ENFORCE(inCell);

            #ifdef _WIN32
                #if defined(_MSC_VER) && !defined(__clang__)
                    #if defined(_M_ARM64)
                        switch (inMemoryOrder) {
                            case Atomic::MemoryOrder::RELAXED: return (u64) _InterlockedCompareExchange64_nf((volatile LONG64*) inCell, (LONG64) inReplacement, (LONG64) inAssumption);
                            case Atomic::MemoryOrder::ACQUIRE: return (u64) _InterlockedCompareExchange64_acq((volatile LONG64*) inCell, (LONG64) inReplacement, (LONG64) inAssumption);
                            case Atomic::MemoryOrder::RELEASE: return (u64) _InterlockedCompareExchange64_rel((volatile LONG64*) inCell, (LONG64) inReplacement, (LONG64) inAssumption);
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM64_BARRIER_ISH);
                                _ReadWriteBarrier();
                                return (u64) _InterlockedCompareExchange64_acq((volatile LONG64*) inCell, (LONG64) inReplacement, (LONG64) inAssumption);
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: return (u64) _InterlockedCompareExchange64_nf((volatile LONG64*) inCell, (LONG64) inReplacement, (LONG64) inAssumption);
                            case Atomic::MemoryOrder::ACQUIRE: return (u64) _InterlockedCompareExchange64_acq((volatile LONG64*) inCell, (LONG64) inReplacement, (LONG64) inAssumption);
                            case Atomic::MemoryOrder::RELEASE: return (u64) _InterlockedCompareExchange64_rel((volatile LONG64*) inCell, (LONG64) inReplacement, (LONG64) inAssumption);
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM_BARRIER_ISH);
                                _ReadWriteBarrier();
                                return (u64) _InterlockedCompareExchange64_acq((volatile LONG64*) inCell, (LONG64) inReplacement, (LONG64) inAssumption);
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: break;
                            case Atomic::MemoryOrder::ACQUIRE: break;
                            case Atomic::MemoryOrder::RELEASE: break;
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: break;
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: break;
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
        auto add(u64* const inCell, const u64 inDelta, const enum Atomic::MemoryOrder inMemoryOrder) -> void {
            MACRO_ENFORCE(inCell);

            #ifdef _WIN32
                #if defined(_MSC_VER) && !defined(__clang__)
                    #if defined(_M_ARM64)
                        switch (inMemoryOrder) {
                            case Atomic::MemoryOrder::RELAXED: {
                                (void) _InterlockedExchangeAdd64_nf((volatile LONG64*) inCell, (LONG64) inDelta);
                                break;
                            }
                            case Atomic::MemoryOrder::ACQUIRE: {
                                (void) _InterlockedExchangeAdd64_acq((volatile LONG64*) inCell, (LONG64) inDelta);
                                break;
                            }
                            case Atomic::MemoryOrder::RELEASE: {
                                (void) _InterlockedExchangeAdd64_rel((volatile LONG64*) inCell, (LONG64) inDelta);
                                break;
                            }
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM64_BARRIER_ISH);
                                _ReadWriteBarrier();
                                (void) _InterlockedExchangeAdd64_acq((volatile LONG64*) inCell, (LONG64) inDelta);
                                break;
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: {
                                (void) _InterlockedExchangeAdd64_nf((volatile LONG64*) inCell, (LONG64) inDelta);
                                break;
                            }
                            case Atomic::MemoryOrder::ACQUIRE: {
                                (void) _InterlockedExchangeAdd64_acq((volatile LONG64*) inCell, (LONG64) inDelta);
                                break;
                            }
                            case Atomic::MemoryOrder::RELEASE: {
                                (void) _InterlockedExchangeAdd64_rel((volatile LONG64*) inCell, (LONG64) inDelta);
                                break;
                            }
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM_BARRIER_ISH);
                                _ReadWriteBarrier();
                                (void) _InterlockedExchangeAdd64_acq((volatile LONG64*) inCell, (LONG64) inDelta);
                                break;
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: break;
                            case Atomic::MemoryOrder::ACQUIRE: break;
                            case Atomic::MemoryOrder::RELEASE: break;
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: break;
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: break;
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
        auto addret(u64* const inCell, const u64 inDelta, const enum Atomic::MemoryOrder inMemoryOrder) -> u64 {
            MACRO_ENFORCE(inCell);

            #ifdef _WIN32
                #if defined(_MSC_VER) && !defined(__clang__)
                    #if defined(_M_ARM64)
                        switch (inMemoryOrder) {
                            case Atomic::MemoryOrder::RELAXED: return (u64) _InterlockedExchangeAdd64_nf((volatile LONG64*) inCell, (LONG64) inDelta);
                            case Atomic::MemoryOrder::ACQUIRE: return (u64) _InterlockedExchangeAdd64_acq((volatile LONG64*) inCell, (LONG64) inDelta);
                            case Atomic::MemoryOrder::RELEASE: return (u64) _InterlockedExchangeAdd64_rel((volatile LONG64*) inCell, (LONG64) inDelta);
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM64_BARRIER_ISH);
                                _ReadWriteBarrier();
                                return (u64) _InterlockedExchangeAdd64_acq((volatile LONG64*) inCell, (LONG64) inDelta);
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: return (u64) _InterlockedExchangeAdd64_nf((volatile LONG64*) inCell, (LONG64) inDelta);
                            case Atomic::MemoryOrder::ACQUIRE: return (u64) _InterlockedExchangeAdd64_acq((volatile LONG64*) inCell, (LONG64) inDelta);
                            case Atomic::MemoryOrder::RELEASE: return (u64) _InterlockedExchangeAdd64_rel((volatile LONG64*) inCell, (LONG64) inDelta);
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM_BARRIER_ISH);
                                _ReadWriteBarrier();
                                return (u64) _InterlockedExchangeAdd64_acq((volatile LONG64*) inCell, (LONG64) inDelta);
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: break;
                            case Atomic::MemoryOrder::ACQUIRE: break;
                            case Atomic::MemoryOrder::RELEASE: break;
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: break;
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: break;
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
        auto sub(u64* const inCell, const u64 inDelta, const enum Atomic::MemoryOrder inMemoryOrder) -> void {
            MACRO_ENFORCE(inCell);

            #ifdef _WIN32
                #if defined(_MSC_VER) && !defined(__clang__)
                    #if defined(_M_ARM64)
                        switch (inMemoryOrder) {
                            case Atomic::MemoryOrder::RELAXED: {
                                (void) _InterlockedExchangeAdd64_nf((volatile LONG64*) inCell, (LONG64) (0 - inDelta));
                                break;
                            }
                            case Atomic::MemoryOrder::ACQUIRE: {
                                (void) _InterlockedExchangeAdd64_acq((volatile LONG64*) inCell, (LONG64) (0 - inDelta));
                                break;
                            }
                            case Atomic::MemoryOrder::RELEASE: {
                                (void) _InterlockedExchangeAdd64_rel((volatile LONG64*) inCell, (LONG64) (0 - inDelta));
                                break;
                            }
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM64_BARRIER_ISH);
                                _ReadWriteBarrier();
                                (void) _InterlockedExchangeAdd64_acq((volatile LONG64*) inCell, (LONG64) (0 - inDelta));
                                break;
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: {
                                (void) _InterlockedExchangeAdd64_nf((volatile LONG64*) inCell, (LONG64) (0 - inDelta));
                                break;
                            }
                            case Atomic::MemoryOrder::ACQUIRE: {
                                (void) _InterlockedExchangeAdd64_acq((volatile LONG64*) inCell, (LONG64) (0 - inDelta));
                                break;
                            }
                            case Atomic::MemoryOrder::RELEASE: {
                                (void) _InterlockedExchangeAdd64_rel((volatile LONG64*) inCell, (LONG64) (0 - inDelta));
                                break;
                            }
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM_BARRIER_ISH);
                                _ReadWriteBarrier();
                                (void) _InterlockedExchangeAdd64_acq((volatile LONG64*) inCell, (LONG64) (0 - inDelta));
                                break;
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: break;
                            case Atomic::MemoryOrder::ACQUIRE: break;
                            case Atomic::MemoryOrder::RELEASE: break;
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: break;
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: break;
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
        auto subret(u64* const inCell, const u64 inDelta, const enum Atomic::MemoryOrder inMemoryOrder) -> u64 {
            MACRO_ENFORCE(inCell);

            #ifdef _WIN32
                #if defined(_MSC_VER) && !defined(__clang__)
                    #if defined(_M_ARM64)
                        switch (inMemoryOrder) {
                            case Atomic::MemoryOrder::RELAXED: return (u64) _InterlockedExchangeAdd64_nf((volatile LONG64*) inCell, (LONG64) (0 - inDelta));
                            case Atomic::MemoryOrder::ACQUIRE: return (u64) _InterlockedExchangeAdd64_acq((volatile LONG64*) inCell, (LONG64) (0 - inDelta));
                            case Atomic::MemoryOrder::RELEASE: return (u64) _InterlockedExchangeAdd64_rel((volatile LONG64*) inCell, (LONG64) (0 - inDelta));
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM64_BARRIER_ISH);
                                _ReadWriteBarrier();
                                return (u64) _InterlockedExchangeAdd64_acq((volatile LONG64*) inCell, (LONG64) (0 - inDelta));
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: return (u64) _InterlockedExchangeAdd64_nf((volatile LONG64*) inCell, (LONG64) (0 - inDelta));
                            case Atomic::MemoryOrder::ACQUIRE: return (u64) _InterlockedExchangeAdd64_acq((volatile LONG64*) inCell, (LONG64) (0 - inDelta));
                            case Atomic::MemoryOrder::RELEASE: return (u64) _InterlockedExchangeAdd64_rel((volatile LONG64*) inCell, (LONG64) (0 - inDelta));
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM_BARRIER_ISH);
                                _ReadWriteBarrier();
                                return (u64) _InterlockedExchangeAdd64_acq((volatile LONG64*) inCell, (LONG64) (0 - inDelta));
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: break;
                            case Atomic::MemoryOrder::ACQUIRE: break;
                            case Atomic::MemoryOrder::RELEASE: break;
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: break;
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: break;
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
        auto andop(u64* const inCell, const u64 inMask, const enum Atomic::MemoryOrder inMemoryOrder) -> void {
            MACRO_ENFORCE(inCell);

            #ifdef _WIN32
                #if defined(_MSC_VER) && !defined(__clang__)
                    #if defined(_M_ARM64)
                        switch (inMemoryOrder) {
                            case Atomic::MemoryOrder::RELAXED: {
                                (void) _InterlockedAnd64_nf((volatile LONG64*) inCell, (LONG64) inMask);
                                break;
                            }
                            case Atomic::MemoryOrder::ACQUIRE: {
                                (void) _InterlockedAnd64_acq((volatile LONG64*) inCell, (LONG64) inMask);
                                break;
                            }
                            case Atomic::MemoryOrder::RELEASE: {
                                (void) _InterlockedAnd64_rel((volatile LONG64*) inCell, (LONG64) inMask);
                                break;
                            }
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM64_BARRIER_ISH);
                                _ReadWriteBarrier();
                                (void) _InterlockedAnd64_acq((volatile LONG64*) inCell, (LONG64) inMask);
                                break;
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: {
                                (void) _InterlockedAnd64_nf((volatile LONG64*) inCell, (LONG64) inMask);
                                break;
                            }
                            case Atomic::MemoryOrder::ACQUIRE: {
                                (void) _InterlockedAnd64_acq((volatile LONG64*) inCell, (LONG64) inMask);
                                break;
                            }
                            case Atomic::MemoryOrder::RELEASE: {
                                (void) _InterlockedAnd64_rel((volatile LONG64*) inCell, (LONG64) inMask);
                                break;
                            }
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM_BARRIER_ISH);
                                _ReadWriteBarrier();
                                (void) _InterlockedAnd64_acq((volatile LONG64*) inCell, (LONG64) inMask);
                                break;
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: break;
                            case Atomic::MemoryOrder::ACQUIRE: break;
                            case Atomic::MemoryOrder::RELEASE: break;
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: break;
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: break;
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
        auto andret(u64* const inCell, const u64 inMask, const enum Atomic::MemoryOrder inMemoryOrder) -> u64 {
            MACRO_ENFORCE(inCell);

            #ifdef _WIN32
                #if defined(_MSC_VER) && !defined(__clang__)
                    #if defined(_M_ARM64)
                        switch (inMemoryOrder) {
                            case Atomic::MemoryOrder::RELAXED: return (u64) _InterlockedAnd64_nf((volatile LONG64*) inCell, (LONG64) inMask);
                            case Atomic::MemoryOrder::ACQUIRE: return (u64) _InterlockedAnd64_acq((volatile LONG64*) inCell, (LONG64) inMask);
                            case Atomic::MemoryOrder::RELEASE: return (u64) _InterlockedAnd64_rel((volatile LONG64*) inCell, (LONG64) inMask);
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM64_BARRIER_ISH);
                                _ReadWriteBarrier();
                                return (u64) _InterlockedAnd64_acq((volatile LONG64*) inCell, (LONG64) inMask);
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: return (u64) _InterlockedAnd64_nf((volatile LONG64*) inCell, (LONG64) inMask);
                            case Atomic::MemoryOrder::ACQUIRE: return (u64) _InterlockedAnd64_acq((volatile LONG64*) inCell, (LONG64) inMask);
                            case Atomic::MemoryOrder::RELEASE: return (u64) _InterlockedAnd64_rel((volatile LONG64*) inCell, (LONG64) inMask);
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM_BARRIER_ISH);
                                _ReadWriteBarrier();
                                return (u64) _InterlockedAnd64_acq((volatile LONG64*) inCell, (LONG64) inMask);
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: break;
                            case Atomic::MemoryOrder::ACQUIRE: break;
                            case Atomic::MemoryOrder::RELEASE: break;
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: break;
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: break;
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
        auto orop(u64* const inCell, const u64 inMask, const enum Atomic::MemoryOrder inMemoryOrder) -> void {
            MACRO_ENFORCE(inCell);

            #ifdef _WIN32
                #if defined(_MSC_VER) && !defined(__clang__)
                    #if defined(_M_ARM64)
                        switch (inMemoryOrder) {
                            case Atomic::MemoryOrder::RELAXED: {
                                (void) _InterlockedOr64_nf((volatile LONG64*) inCell, (LONG64) inMask);
                                break;
                            }
                            case Atomic::MemoryOrder::ACQUIRE: {
                                (void) _InterlockedOr64_acq((volatile LONG64*) inCell, (LONG64) inMask);
                                break;
                            }
                            case Atomic::MemoryOrder::RELEASE: {
                                (void) _InterlockedOr64_rel((volatile LONG64*) inCell, (LONG64) inMask);
                                break;
                            }
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM64_BARRIER_ISH);
                                _ReadWriteBarrier();
                                (void) _InterlockedOr64_acq((volatile LONG64*) inCell, (LONG64) inMask);
                                break;
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: {
                                (void) _InterlockedOr64_nf((volatile LONG64*) inCell, (LONG64) inMask);
                                break;
                            }
                            case Atomic::MemoryOrder::ACQUIRE: {
                                (void) _InterlockedOr64_acq((volatile LONG64*) inCell, (LONG64) inMask);
                                break;
                            }
                            case Atomic::MemoryOrder::RELEASE: {
                                (void) _InterlockedOr64_rel((volatile LONG64*) inCell, (LONG64) inMask);
                                break;
                            }
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM_BARRIER_ISH);
                                _ReadWriteBarrier();
                                (void) _InterlockedOr64_acq((volatile LONG64*) inCell, (LONG64) inMask);
                                break;
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: break;
                            case Atomic::MemoryOrder::ACQUIRE: break;
                            case Atomic::MemoryOrder::RELEASE: break;
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: break;
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: break;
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
        auto orret(u64* const inCell, const u64 inMask, const enum Atomic::MemoryOrder inMemoryOrder) -> u64 {
            MACRO_ENFORCE(inCell);

            #ifdef _WIN32
                #if defined(_MSC_VER) && !defined(__clang__)
                    #if defined(_M_ARM64)
                        switch (inMemoryOrder) {
                            case Atomic::MemoryOrder::RELAXED: return (u64) _InterlockedOr64_nf((volatile LONG64*) inCell, (LONG64) inMask);
                            case Atomic::MemoryOrder::ACQUIRE: return (u64) _InterlockedOr64_acq((volatile LONG64*) inCell, (LONG64) inMask);
                            case Atomic::MemoryOrder::RELEASE: return (u64) _InterlockedOr64_rel((volatile LONG64*) inCell, (LONG64) inMask);
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM64_BARRIER_ISH);
                                _ReadWriteBarrier();
                                return (u64) _InterlockedOr64_acq((volatile LONG64*) inCell, (LONG64) inMask);
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: return (u64) _InterlockedOr64_nf((volatile LONG64*) inCell, (LONG64) inMask);
                            case Atomic::MemoryOrder::ACQUIRE: return (u64) _InterlockedOr64_acq((volatile LONG64*) inCell, (LONG64) inMask);
                            case Atomic::MemoryOrder::RELEASE: return (u64) _InterlockedOr64_rel((volatile LONG64*) inCell, (LONG64) inMask);
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM_BARRIER_ISH);
                                _ReadWriteBarrier();
                                return (u64) _InterlockedOr64_acq((volatile LONG64*) inCell, (LONG64) inMask);
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: break;
                            case Atomic::MemoryOrder::ACQUIRE: break;
                            case Atomic::MemoryOrder::RELEASE: break;
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: break;
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: break;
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
        auto xorop(u64* const inCell, const u64 inMask, const enum Atomic::MemoryOrder inMemoryOrder) -> void {
            MACRO_ENFORCE(inCell);

            #ifdef _WIN32
                #if defined(_MSC_VER) && !defined(__clang__)
                    #if defined(_M_ARM64)
                        switch (inMemoryOrder) {
                            case Atomic::MemoryOrder::RELAXED: {
                                (void) _InterlockedXor64_nf((volatile LONG64*) inCell, (LONG64) inMask);
                                break;
                            }
                            case Atomic::MemoryOrder::ACQUIRE: {
                                (void) _InterlockedXor64_acq((volatile LONG64*) inCell, (LONG64) inMask);
                                break;
                            }
                            case Atomic::MemoryOrder::RELEASE: {
                                (void) _InterlockedXor64_rel((volatile LONG64*) inCell, (LONG64) inMask);
                                break;
                            }
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM64_BARRIER_ISH);
                                _ReadWriteBarrier();
                                (void) _InterlockedXor64_acq((volatile LONG64*) inCell, (LONG64) inMask);
                                break;
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: {
                                (void) _InterlockedXor64_nf((volatile LONG64*) inCell, (LONG64) inMask);
                                break;
                            }
                            case Atomic::MemoryOrder::ACQUIRE: {
                                (void) _InterlockedXor64_acq((volatile LONG64*) inCell, (LONG64) inMask);
                                break;
                            }
                            case Atomic::MemoryOrder::RELEASE: {
                                (void) _InterlockedXor64_rel((volatile LONG64*) inCell, (LONG64) inMask);
                                break;
                            }
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM_BARRIER_ISH);
                                _ReadWriteBarrier();
                                (void) _InterlockedXor64_acq((volatile LONG64*) inCell, (LONG64) inMask);
                                break;
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: break;
                            case Atomic::MemoryOrder::ACQUIRE: break;
                            case Atomic::MemoryOrder::RELEASE: break;
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: break;
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: break;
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
        auto xorret(u64* const inCell, const u64 inMask, const enum Atomic::MemoryOrder inMemoryOrder) -> u64 {
            MACRO_ENFORCE(inCell);

            #ifdef _WIN32
                #if defined(_MSC_VER) && !defined(__clang__)
                    #if defined(_M_ARM64)
                        switch (inMemoryOrder) {
                            case Atomic::MemoryOrder::RELAXED: return (u64) _InterlockedXor64_nf((volatile LONG64*) inCell, (LONG64) inMask);
                            case Atomic::MemoryOrder::ACQUIRE: return (u64) _InterlockedXor64_acq((volatile LONG64*) inCell, (LONG64) inMask);
                            case Atomic::MemoryOrder::RELEASE: return (u64) _InterlockedXor64_rel((volatile LONG64*) inCell, (LONG64) inMask);
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM64_BARRIER_ISH);
                                _ReadWriteBarrier();
                                return (u64) _InterlockedXor64_acq((volatile LONG64*) inCell, (LONG64) inMask);
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: return (u64) _InterlockedXor64_nf((volatile LONG64*) inCell, (LONG64) inMask);
                            case Atomic::MemoryOrder::ACQUIRE: return (u64) _InterlockedXor64_acq((volatile LONG64*) inCell, (LONG64) inMask);
                            case Atomic::MemoryOrder::RELEASE: return (u64) _InterlockedXor64_rel((volatile LONG64*) inCell, (LONG64) inMask);
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM_BARRIER_ISH);
                                _ReadWriteBarrier();
                                return (u64) _InterlockedXor64_acq((volatile LONG64*) inCell, (LONG64) inMask);
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: break;
                            case Atomic::MemoryOrder::ACQUIRE: break;
                            case Atomic::MemoryOrder::RELEASE: break;
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: break;
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: break;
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
    }

    namespace AtomicPtr {
        auto get(void* const* const inCell, const enum Atomic::MemoryOrder inMemoryOrder) -> void* {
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
                        case Atomic::MemoryOrder::RELAXED: return __atomic_load_n(const_cast<void**>(inCell), __ATOMIC_RELAXED);
                        case Atomic::MemoryOrder::ACQUIRE: return __atomic_load_n(const_cast<void**>(inCell), __ATOMIC_ACQUIRE);
                        case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: return __atomic_load_n(const_cast<void**>(inCell), __ATOMIC_SEQ_CST);
                        default: MACRO_ENFORCE(false);
                    }
                #endif
            #else
                switch (inMemoryOrder) {
                    case Atomic::MemoryOrder::RELAXED: return __atomic_load_n(const_cast<void**>(inCell), __ATOMIC_RELAXED);
                    case Atomic::MemoryOrder::ACQUIRE: return __atomic_load_n(const_cast<void**>(inCell), __ATOMIC_ACQUIRE);
                    case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: return __atomic_load_n(const_cast<void**>(inCell), __ATOMIC_SEQ_CST);
                    default: MACRO_ENFORCE(false);
                }
            #endif
        }
        auto set(void** const inCell, void* const inReplacement, const enum Atomic::MemoryOrder inMemoryOrder) -> void {
            MACRO_ENFORCE(inCell);

            #ifdef _WIN32
                #if defined(_MSC_VER) && !defined(__clang__)
                    #if defined(_M_ARM64)
                        switch (inMemoryOrder) {
                            case Atomic::MemoryOrder::RELAXED: {
                                __iso_volatile_store64((volatile LONG64*) inCell, (LONG64) inReplacement);
                                break;
                            }
                            case Atomic::MemoryOrder::RELEASE: {
                                Internal::applyStoreBarrier(inMemoryOrder);
                                __iso_volatile_store64((volatile LONG64*) inCell, (LONG64) inReplacement);
                                break;
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: {
                                __iso_volatile_store32((volatile __int32*) inCell, (__int32) inReplacement);
                                break;
                            }
                            case Atomic::MemoryOrder::RELEASE: {
                                Internal::applyStoreBarrier(inMemoryOrder);
                                __iso_volatile_store32((volatile __int32*) inCell, (__int32) inReplacement);
                                break;
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: {
                                *((void* volatile*) inCell) = inReplacement;
                                break;
                            }
                            case Atomic::MemoryOrder::RELEASE: {
                                Internal::applyStoreBarrier(inMemoryOrder);
                                *((void* volatile*) inCell) = inReplacement;
                                break;
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
                                (void) _InterlockedExchangePointer((void* volatile*) inCell, inReplacement);
                                break;
                            }
                            default: MACRO_ENFORCE(false);
                        }
                    #endif
                #else
                    switch (inMemoryOrder) {
                        case Atomic::MemoryOrder::RELAXED: {
                            __atomic_store_n(inCell, inReplacement, __ATOMIC_RELAXED);
                            break;
                        }
                        case Atomic::MemoryOrder::RELEASE: {
                            __atomic_store_n(inCell, inReplacement, __ATOMIC_RELEASE);
                            break;
                        }
                        case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
                            __atomic_store_n(inCell, inReplacement, __ATOMIC_SEQ_CST);
                            break;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #endif
            #else
                switch (inMemoryOrder) {
                    case Atomic::MemoryOrder::RELAXED: {
                        __atomic_store_n(inCell, inReplacement, __ATOMIC_RELAXED);
                        break;
                    }
                    case Atomic::MemoryOrder::RELEASE: {
                        __atomic_store_n(inCell, inReplacement, __ATOMIC_RELEASE);
                        break;
                    }
                    case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
                        __atomic_store_n(inCell, inReplacement, __ATOMIC_SEQ_CST);
                        break;
                    }
                    default: MACRO_ENFORCE(false);
                }
            #endif
        }
        auto setret(void** const inCell, void* const inReplacement, const enum Atomic::MemoryOrder inMemoryOrder) -> void* {
            MACRO_ENFORCE(inCell);

            #ifdef _WIN32
                #if defined(_MSC_VER) && !defined(__clang__)
                    #if defined(_M_ARM64)
                        switch (inMemoryOrder) {
                            case Atomic::MemoryOrder::RELAXED: return _InterlockedExchangePointer_nf((void* volatile*) inCell, inReplacement);
                            case Atomic::MemoryOrder::ACQUIRE: return _InterlockedExchangePointer_acq((void* volatile*) inCell, inReplacement);
                            case Atomic::MemoryOrder::RELEASE: return _InterlockedExchangePointer_rel((void* volatile*) inCell, inReplacement);
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM64_BARRIER_ISH);
                                _ReadWriteBarrier();
                                return _InterlockedExchangePointer_acq((void* volatile*) inCell, inReplacement);
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: return (void*) _InterlockedExchange_nf((volatile long*) inCell, (long) inReplacement);
                            case Atomic::MemoryOrder::ACQUIRE: return (void*) _InterlockedExchange_acq((volatile long*) inCell, (long) inReplacement);
                            case Atomic::MemoryOrder::RELEASE: return (void*) _InterlockedExchange_rel((volatile long*) inCell, (long) inReplacement);
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM_BARRIER_ISH);
                                _ReadWriteBarrier();
                                return (void*) _InterlockedExchange_acq((volatile long*) inCell, (long) inReplacement);
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: break;
                            case Atomic::MemoryOrder::ACQUIRE: break;
                            case Atomic::MemoryOrder::RELEASE: break;
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: break;
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: break;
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
        auto tryset(void** const inCell, void* const inReplacement, void* const inAssumption, const enum Atomic::MemoryOrder inMemoryOrder) -> bool {
            MACRO_ENFORCE(inCell);

            #ifdef _WIN32
                #if defined(_MSC_VER) && !defined(__clang__)
                    #if defined(_M_ARM64)
                        switch (inMemoryOrder) {
                            case Atomic::MemoryOrder::RELAXED: {
                                void* const original = _InterlockedCompareExchangePointer_nf((void* volatile*) inCell, inReplacement, inAssumption);
                                return original == inAssumption;
                            }
                            case Atomic::MemoryOrder::ACQUIRE: {
                                void* const original = _InterlockedCompareExchangePointer_acq((void* volatile*) inCell, inReplacement, inAssumption);
                                return original == inAssumption;
                            }
                            case Atomic::MemoryOrder::RELEASE: {
                                void* const original = _InterlockedCompareExchangePointer_rel((void* volatile*) inCell, inReplacement, inAssumption);
                                return original == inAssumption;
                            }
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM64_BARRIER_ISH);
                                _ReadWriteBarrier();
                                void* const original = _InterlockedCompareExchangePointer_acq((void* volatile*) inCell, inReplacement, inAssumption);
                                return original == inAssumption;
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: {
                                const long original = _InterlockedCompareExchange_nf((volatile long*) inCell, (long) inReplacement, (long) inAssumption);
                                return (void*) original == inAssumption;
                            }
                            case Atomic::MemoryOrder::ACQUIRE: {
                                const long original = _InterlockedCompareExchange_acq((volatile long*) inCell, (long) inReplacement, (long) inAssumption);
                                return (void*) original == inAssumption;
                            }
                            case Atomic::MemoryOrder::RELEASE: {
                                const long original = _InterlockedCompareExchange_rel((volatile long*) inCell, (long) inReplacement, (long) inAssumption);
                                return (void*) original == inAssumption;
                            }
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM_BARRIER_ISH);
                                _ReadWriteBarrier();
                                const long original = _InterlockedCompareExchange_acq((volatile long*) inCell, (long) inReplacement, (long) inAssumption);
                                return (void*) original == inAssumption;
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: break;
                            case Atomic::MemoryOrder::ACQUIRE: break;
                            case Atomic::MemoryOrder::RELEASE: break;
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: break;
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: break;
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
        auto trysetret(void** const inCell, void* const inReplacement, void* const inAssumption, const enum Atomic::MemoryOrder inMemoryOrder) -> void* {
            MACRO_ENFORCE(inCell);

            #ifdef _WIN32
                #if defined(_MSC_VER) && !defined(__clang__)
                    #if defined(_M_ARM64)
                        switch (inMemoryOrder) {
                            case Atomic::MemoryOrder::RELAXED: return _InterlockedCompareExchangePointer_nf((void* volatile*) inCell, inReplacement, inAssumption);
                            case Atomic::MemoryOrder::ACQUIRE: return _InterlockedCompareExchangePointer_acq((void* volatile*) inCell, inReplacement, inAssumption);
                            case Atomic::MemoryOrder::RELEASE: return _InterlockedCompareExchangePointer_rel((void* volatile*) inCell, inReplacement, inAssumption);
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM64_BARRIER_ISH);
                                _ReadWriteBarrier();
                                return _InterlockedCompareExchangePointer_acq((void* volatile*) inCell, inReplacement, inAssumption);
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: return (void*) _InterlockedCompareExchange_nf((volatile long*) inCell, (long) inReplacement, (long) inAssumption);
                            case Atomic::MemoryOrder::ACQUIRE: return (void*) _InterlockedCompareExchange_acq((volatile long*) inCell, (long) inReplacement, (long) inAssumption);
                            case Atomic::MemoryOrder::RELEASE: return (void*) _InterlockedCompareExchange_rel((volatile long*) inCell, (long) inReplacement, (long) inAssumption);
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM_BARRIER_ISH);
                                _ReadWriteBarrier();
                                return (void*) _InterlockedCompareExchange_acq((volatile long*) inCell, (long) inReplacement, (long) inAssumption);
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: break;
                            case Atomic::MemoryOrder::ACQUIRE: break;
                            case Atomic::MemoryOrder::RELEASE: break;
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: break;
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: break;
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
    }

    namespace AtomicBool {
        auto get(const bool* const inCell, const enum Atomic::MemoryOrder inMemoryOrder) -> bool {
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
                        case Atomic::MemoryOrder::RELAXED: return __atomic_load_n((const u8*) inCell, __ATOMIC_RELAXED) != 0;
                        case Atomic::MemoryOrder::ACQUIRE: return __atomic_load_n((const u8*) inCell, __ATOMIC_ACQUIRE) != 0;
                        case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: return __atomic_load_n((const u8*) inCell, __ATOMIC_SEQ_CST) != 0;
                        default: MACRO_ENFORCE(false);
                    }
                #endif
            #else
                switch (inMemoryOrder) {
                    case Atomic::MemoryOrder::RELAXED: return __atomic_load_n((const u8*) inCell, __ATOMIC_RELAXED) != 0;
                    case Atomic::MemoryOrder::ACQUIRE: return __atomic_load_n((const u8*) inCell, __ATOMIC_ACQUIRE) != 0;
                    case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: return __atomic_load_n((const u8*) inCell, __ATOMIC_SEQ_CST) != 0;
                    default: MACRO_ENFORCE(false);
                }
            #endif
        }
        auto set(bool* const inCell, const bool inReplacement, const enum Atomic::MemoryOrder inMemoryOrder) -> void {
            MACRO_ENFORCE(inCell);

            #ifdef _WIN32
                #if defined(_MSC_VER) && !defined(__clang__)
                    #if defined(_M_ARM64)
                        switch (inMemoryOrder) {
                            case Atomic::MemoryOrder::RELAXED: {
                                __iso_volatile_store8((volatile char*) inCell, (char) (inReplacement ? 1 : 0));
                                break;
                            }
                            case Atomic::MemoryOrder::RELEASE: {
                                Internal::applyStoreBarrier(inMemoryOrder);
                                __iso_volatile_store8((volatile char*) inCell, (char) (inReplacement ? 1 : 0));
                                break;
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: {
                                __iso_volatile_store8((volatile char*) inCell, (char) (inReplacement ? 1 : 0));
                                break;
                            }
                            case Atomic::MemoryOrder::RELEASE: {
                                Internal::applyStoreBarrier(inMemoryOrder);
                                __iso_volatile_store8((volatile char*) inCell, (char) (inReplacement ? 1 : 0));
                                break;
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: {
                                *((volatile u8*) inCell) = inReplacement ? 1 : 0;
                                break;
                            }
                            case Atomic::MemoryOrder::RELEASE: {
                                Internal::applyStoreBarrier(inMemoryOrder);
                                *((volatile u8*) inCell) = inReplacement ? 1 : 0;
                                break;
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
                                (void) _InterlockedExchange8((volatile char*) inCell, (char) (inReplacement ? 1 : 0));
                                break;
                            }
                            default: MACRO_ENFORCE(false);
                        }
                    #endif
                #else
                    switch (inMemoryOrder) {
                        case Atomic::MemoryOrder::RELAXED: {
                            __atomic_store_n((u8*) inCell, inReplacement ? 1 : 0, __ATOMIC_RELAXED);
                            break;
                        }
                        case Atomic::MemoryOrder::RELEASE: {
                            __atomic_store_n((u8*) inCell, inReplacement ? 1 : 0, __ATOMIC_RELEASE);
                            break;
                        }
                        case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
                            __atomic_store_n((u8*) inCell, inReplacement ? 1 : 0, __ATOMIC_SEQ_CST);
                            break;
                        }
                        default: MACRO_ENFORCE(false);
                    }
                #endif
            #else
                switch (inMemoryOrder) {
                    case Atomic::MemoryOrder::RELAXED: {
                        __atomic_store_n((u8*) inCell, inReplacement ? 1 : 0, __ATOMIC_RELAXED);
                        break;
                    }
                    case Atomic::MemoryOrder::RELEASE: {
                        __atomic_store_n((u8*) inCell, inReplacement ? 1 : 0, __ATOMIC_RELEASE);
                        break;
                    }
                    case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
                        __atomic_store_n((u8*) inCell, inReplacement ? 1 : 0, __ATOMIC_SEQ_CST);
                        break;
                    }
                    default: MACRO_ENFORCE(false);
                }
            #endif
        }
        auto setret(bool* const inCell, const bool inReplacement, const enum Atomic::MemoryOrder inMemoryOrder) -> bool {
            MACRO_ENFORCE(inCell);

            #ifdef _WIN32
                #if defined(_MSC_VER) && !defined(__clang__)
                    #if defined(_M_ARM64)
                        switch (inMemoryOrder) {
                            case Atomic::MemoryOrder::RELAXED: return (bool) (_InterlockedExchange8_nf((volatile char*) inCell, (char) (inReplacement ? 1 : 0)) != 0);
                            case Atomic::MemoryOrder::ACQUIRE: return (bool) (_InterlockedExchange8_acq((volatile char*) inCell, (char) (inReplacement ? 1 : 0)) != 0);
                            case Atomic::MemoryOrder::RELEASE: return (bool) (_InterlockedExchange8_rel((volatile char*) inCell, (char) (inReplacement ? 1 : 0)) != 0);
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM64_BARRIER_ISH);
                                _ReadWriteBarrier();
                                return (bool) (_InterlockedExchange8_acq((volatile char*) inCell, (char) (inReplacement ? 1 : 0)) != 0);
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: return (bool) (_InterlockedExchange8_nf((volatile char*) inCell, (char) (inReplacement ? 1 : 0)) != 0);
                            case Atomic::MemoryOrder::ACQUIRE: return (bool) (_InterlockedExchange8_acq((volatile char*) inCell, (char) (inReplacement ? 1 : 0)) != 0);
                            case Atomic::MemoryOrder::RELEASE: return (bool) (_InterlockedExchange8_rel((volatile char*) inCell, (char) (inReplacement ? 1 : 0)) != 0);
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM_BARRIER_ISH);
                                _ReadWriteBarrier();
                                return (bool) (_InterlockedExchange8_acq((volatile char*) inCell, (char) (inReplacement ? 1 : 0)) != 0);
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: break;
                            case Atomic::MemoryOrder::ACQUIRE: break;
                            case Atomic::MemoryOrder::RELEASE: break;
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: break;
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: break;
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
        auto tryset(bool* const inCell, const bool inReplacement, const bool inAssumption, const enum Atomic::MemoryOrder inMemoryOrder) -> bool {
            MACRO_ENFORCE(inCell);

            #ifdef _WIN32
                #if defined(_MSC_VER) && !defined(__clang__)
                    #if defined(_M_ARM64)
                        switch (inMemoryOrder) {
                            case Atomic::MemoryOrder::RELAXED: {
                                const u8 original = (u8) _InterlockedCompareExchange8_nf((volatile char*) inCell, (char) (inReplacement ? 1 : 0), (char) (inAssumption ? 1 : 0));
                                return (original != 0) == inAssumption;
                            }
                            case Atomic::MemoryOrder::ACQUIRE: {
                                const u8 original = (u8) _InterlockedCompareExchange8_acq((volatile char*) inCell, (char) (inReplacement ? 1 : 0), (char) (inAssumption ? 1 : 0));
                                return (original != 0) == inAssumption;
                            }
                            case Atomic::MemoryOrder::RELEASE: {
                                const u8 original = (u8) _InterlockedCompareExchange8_rel((volatile char*) inCell, (char) (inReplacement ? 1 : 0), (char) (inAssumption ? 1 : 0));
                                return (original != 0) == inAssumption;
                            }
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM64_BARRIER_ISH);
                                _ReadWriteBarrier();
                                const u8 original = (u8) _InterlockedCompareExchange8_acq((volatile char*) inCell, (char) (inReplacement ? 1 : 0), (char) (inAssumption ? 1 : 0));
                                return (original != 0) == inAssumption;
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: {
                                const u8 original = (u8) _InterlockedCompareExchange8_nf((volatile char*) inCell, (char) (inReplacement ? 1 : 0), (char) (inAssumption ? 1 : 0));
                                return (original != 0) == inAssumption;
                            }
                            case Atomic::MemoryOrder::ACQUIRE: {
                                const u8 original = (u8) _InterlockedCompareExchange8_acq((volatile char*) inCell, (char) (inReplacement ? 1 : 0), (char) (inAssumption ? 1 : 0));
                                return (original != 0) == inAssumption;
                            }
                            case Atomic::MemoryOrder::RELEASE: {
                                const u8 original = (u8) _InterlockedCompareExchange8_rel((volatile char*) inCell, (char) (inReplacement ? 1 : 0), (char) (inAssumption ? 1 : 0));
                                return (original != 0) == inAssumption;
                            }
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM_BARRIER_ISH);
                                _ReadWriteBarrier();
                                const u8 original = (u8) _InterlockedCompareExchange8_acq((volatile char*) inCell, (char) (inReplacement ? 1 : 0), (char) (inAssumption ? 1 : 0));
                                return (original != 0) == inAssumption;
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: break;
                            case Atomic::MemoryOrder::ACQUIRE: break;
                            case Atomic::MemoryOrder::RELEASE: break;
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: break;
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: break;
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
        auto trysetret(bool* const inCell, const bool inReplacement, const bool inAssumption, const enum Atomic::MemoryOrder inMemoryOrder) -> bool {
            MACRO_ENFORCE(inCell);

            #ifdef _WIN32
                #if defined(_MSC_VER) && !defined(__clang__)
                    #if defined(_M_ARM64)
                        switch (inMemoryOrder) {
                            case Atomic::MemoryOrder::RELAXED: return (u8) _InterlockedCompareExchange8_nf((volatile char*) inCell, (char) (inReplacement ? 1 : 0), (char) (inAssumption ? 1 : 0)) != 0;
                            case Atomic::MemoryOrder::ACQUIRE: return (u8) _InterlockedCompareExchange8_acq((volatile char*) inCell, (char) (inReplacement ? 1 : 0), (char) (inAssumption ? 1 : 0)) != 0;
                            case Atomic::MemoryOrder::RELEASE: return (u8) _InterlockedCompareExchange8_rel((volatile char*) inCell, (char) (inReplacement ? 1 : 0), (char) (inAssumption ? 1 : 0)) != 0;
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM64_BARRIER_ISH);
                                _ReadWriteBarrier();
                                return (u8) _InterlockedCompareExchange8_acq((volatile char*) inCell, (char) (inReplacement ? 1 : 0), (char) (inAssumption ? 1 : 0)) != 0;
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: return (u8) _InterlockedCompareExchange8_nf((volatile char*) inCell, (char) (inReplacement ? 1 : 0), (char) (inAssumption ? 1 : 0)) != 0;
                            case Atomic::MemoryOrder::ACQUIRE: return (u8) _InterlockedCompareExchange8_acq((volatile char*) inCell, (char) (inReplacement ? 1 : 0), (char) (inAssumption ? 1 : 0)) != 0;
                            case Atomic::MemoryOrder::RELEASE: return (u8) _InterlockedCompareExchange8_rel((volatile char*) inCell, (char) (inReplacement ? 1 : 0), (char) (inAssumption ? 1 : 0)) != 0;
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: {
                                _ReadWriteBarrier();
                                __dmb(_ARM_BARRIER_ISH);
                                _ReadWriteBarrier();
                                return (u8) _InterlockedCompareExchange8_acq((volatile char*) inCell, (char) (inReplacement ? 1 : 0), (char) (inAssumption ? 1 : 0)) != 0;
                            }
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: {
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
                            case Atomic::MemoryOrder::RELAXED: break;
                            case Atomic::MemoryOrder::ACQUIRE: break;
                            case Atomic::MemoryOrder::RELEASE: break;
                            case Atomic::MemoryOrder::ACQUIRE_RELEASE: break;
                            case Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT: break;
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
}