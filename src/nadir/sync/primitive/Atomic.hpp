#pragma once
#include "../../../../common/CommonPrimitive.hpp"

namespace Nadir::src::sync::primitive {
    enum Atomic_MemoryOrder {
        RELAXED,
        ACQUIRE, RELEASE, ACQUIRE_RELEASE,
        SEQUENTIAL_CONSISTENT,
    };


    auto Atomic8_get(const u8* inCell, enum Atomic_MemoryOrder inMemoryOrder) -> u8;
    auto Atomic8_set(u8* inCell, u8 inReplacement, enum Atomic_MemoryOrder inMemoryOrder) -> void;
    auto Atomic8_setret(u8* inCell, u8 inReplacement, enum Atomic_MemoryOrder inMemoryOrder) -> u8;
    auto Atomic8_tryset(u8* inCell, u8 inReplacement, u8 inAssumption, enum Atomic_MemoryOrder inMemoryOrder) -> bool;
    auto Atomic8_trysetret(u8* inCell, u8 inReplacement, u8 inAssumption, enum Atomic_MemoryOrder inMemoryOrder) -> u8;
    auto Atomic8_add(u8* inCell, u8 inDelta, enum Atomic_MemoryOrder inMemoryOrder) -> void;
    auto Atomic8_addret(u8* inCell, u8 inDelta, enum Atomic_MemoryOrder inMemoryOrder) -> u8;
    auto Atomic8_sub(u8* inCell, u8 inDelta, enum Atomic_MemoryOrder inMemoryOrder) -> void;
    auto Atomic8_subret(u8* inCell, u8 inDelta, enum Atomic_MemoryOrder inMemoryOrder) -> u8;
    auto Atomic8_and(u8* inCell, u8 inMask, enum Atomic_MemoryOrder inMemoryOrder) -> void;
    auto Atomic8_andret(u8* inCell, u8 inMask, enum Atomic_MemoryOrder inMemoryOrder) -> u8;
    auto Atomic8_or(u8* inCell, u8 inMask, enum Atomic_MemoryOrder inMemoryOrder) -> void;
    auto Atomic8_orret(u8* inCell, u8 inMask, enum Atomic_MemoryOrder inMemoryOrder) -> u8;
    auto Atomic8_xor(u8* inCell, u8 inMask, enum Atomic_MemoryOrder inMemoryOrder) -> void;
    auto Atomic8_xorret(u8* inCell, u8 inMask, enum Atomic_MemoryOrder inMemoryOrder) -> u8;

    auto Atomic16_get(const u16* inCell, enum Atomic_MemoryOrder inMemoryOrder) -> u16;
    auto Atomic16_set(u16* inCell, u16 inReplacement, enum Atomic_MemoryOrder inMemoryOrder) -> void;
    auto Atomic16_setret(u16* inCell, u16 inReplacement, enum Atomic_MemoryOrder inMemoryOrder) -> u16;
    auto Atomic16_tryset(u16* inCell, u16 inReplacement, u16 inAssumption, enum Atomic_MemoryOrder inMemoryOrder) -> bool;
    auto Atomic16_trysetret(u16* inCell, u16 inReplacement, u16 inAssumption, enum Atomic_MemoryOrder inMemoryOrder) -> u16;
    auto Atomic16_add(u16* inCell, u16 inDelta, enum Atomic_MemoryOrder inMemoryOrder) -> void;
    auto Atomic16_addret(u16* inCell, u16 inDelta, enum Atomic_MemoryOrder inMemoryOrder) -> u16;
    auto Atomic16_sub(u16* inCell, u16 inDelta, enum Atomic_MemoryOrder inMemoryOrder) -> void;
    auto Atomic16_subret(u16* inCell, u16 inDelta, enum Atomic_MemoryOrder inMemoryOrder) -> u16;
    auto Atomic16_and(u16* inCell, u16 inMask, enum Atomic_MemoryOrder inMemoryOrder) -> void;
    auto Atomic16_andret(u16* inCell, u16 inMask, enum Atomic_MemoryOrder inMemoryOrder) -> u16;
    auto Atomic16_or(u16* inCell, u16 inMask, enum Atomic_MemoryOrder inMemoryOrder) -> void;
    auto Atomic16_orret(u16* inCell, u16 inMask, enum Atomic_MemoryOrder inMemoryOrder) -> u16;
    auto Atomic16_xor(u16* inCell, u16 inMask, enum Atomic_MemoryOrder inMemoryOrder) -> void;
    auto Atomic16_xorret(u16* inCell, u16 inMask, enum Atomic_MemoryOrder inMemoryOrder) -> u16;

    auto Atomic32_get(const u32* inCell, enum Atomic_MemoryOrder inMemoryOrder) -> u32;
    auto Atomic32_set(u32* inCell, u32 inReplacement, enum Atomic_MemoryOrder inMemoryOrder) -> void;
    auto Atomic32_setret(u32* inCell, u32 inReplacement, enum Atomic_MemoryOrder inMemoryOrder) -> u32;
    auto Atomic32_tryset(u32* inCell, u32 inReplacement, u32 inAssumption, enum Atomic_MemoryOrder inMemoryOrder) -> bool;
    auto Atomic32_trysetret(u32* inCell, u32 inReplacement, u32 inAssumption, enum Atomic_MemoryOrder inMemoryOrder) -> u32;
    auto Atomic32_add(u32* inCell, u32 inDelta, enum Atomic_MemoryOrder inMemoryOrder) -> void;
    auto Atomic32_addret(u32* inCell, u32 inDelta, enum Atomic_MemoryOrder inMemoryOrder) -> u32;
    auto Atomic32_sub(u32* inCell, u32 inDelta, enum Atomic_MemoryOrder inMemoryOrder) -> void;
    auto Atomic32_subret(u32* inCell, u32 inDelta, enum Atomic_MemoryOrder inMemoryOrder) -> u32;
    auto Atomic32_and(u32* inCell, u32 inMask, enum Atomic_MemoryOrder inMemoryOrder) -> void;
    auto Atomic32_andret(u32* inCell, u32 inMask, enum Atomic_MemoryOrder inMemoryOrder) -> u32;
    auto Atomic32_or(u32* inCell, u32 inMask, enum Atomic_MemoryOrder inMemoryOrder) -> void;
    auto Atomic32_orret(u32* inCell, u32 inMask, enum Atomic_MemoryOrder inMemoryOrder) -> u32;
    auto Atomic32_xor(u32* inCell, u32 inMask, enum Atomic_MemoryOrder inMemoryOrder) -> void;
    auto Atomic32_xorret(u32* inCell, u32 inMask, enum Atomic_MemoryOrder inMemoryOrder) -> u32;

    auto Atomic64_get(const u64* inCell, enum Atomic_MemoryOrder inMemoryOrder) -> u64;
    auto Atomic64_set(u64* inCell, u64 inReplacement, enum Atomic_MemoryOrder inMemoryOrder) -> void;
    auto Atomic64_setret(u64* inCell, u64 inReplacement, enum Atomic_MemoryOrder inMemoryOrder) -> u64;
    auto Atomic64_tryset(u64* inCell, u64 inReplacement, u64 inAssumption, enum Atomic_MemoryOrder inMemoryOrder) -> bool;
    auto Atomic64_trysetret(u64* inCell, u64 inReplacement, u64 inAssumption, enum Atomic_MemoryOrder inMemoryOrder) -> u64;
    auto Atomic64_add(u64* inCell, u64 inDelta, enum Atomic_MemoryOrder inMemoryOrder) -> void;
    auto Atomic64_addret(u64* inCell, u64 inDelta, enum Atomic_MemoryOrder inMemoryOrder) -> u64;
    auto Atomic64_sub(u64* inCell, u64 inDelta, enum Atomic_MemoryOrder inMemoryOrder) -> void;
    auto Atomic64_subret(u64* inCell, u64 inDelta, enum Atomic_MemoryOrder inMemoryOrder) -> u64;
    auto Atomic64_and(u64* inCell, u64 inMask, enum Atomic_MemoryOrder inMemoryOrder) -> void;
    auto Atomic64_andret(u64* inCell, u64 inMask, enum Atomic_MemoryOrder inMemoryOrder) -> u64;
    auto Atomic64_or(u64* inCell, u64 inMask, enum Atomic_MemoryOrder inMemoryOrder) -> void;
    auto Atomic64_orret(u64* inCell, u64 inMask, enum Atomic_MemoryOrder inMemoryOrder) -> u64;
    auto Atomic64_xor(u64* inCell, u64 inMask, enum Atomic_MemoryOrder inMemoryOrder) -> void;
    auto Atomic64_xorret(u64* inCell, u64 inMask, enum Atomic_MemoryOrder inMemoryOrder) -> u64;

    auto AtomicPtr_get(void* const* inCell, enum Atomic_MemoryOrder inMemoryOrder) -> void*;
    auto AtomicPtr_set(void** inCell, void* inReplacement, enum Atomic_MemoryOrder inMemoryOrder) -> void;
    auto AtomicPtr_setret(void** inCell, void* inReplacement, enum Atomic_MemoryOrder inMemoryOrder) -> void*;
    auto AtomicPtr_tryset(void** inCell, void* inReplacement, void* inAssumption, enum Atomic_MemoryOrder inMemoryOrder) -> bool;
    auto AtomicPtr_trysetret(void** inCell, void* inReplacement, void* inAssumption, enum Atomic_MemoryOrder inMemoryOrder) -> void*;

    auto AtomicBool_get(const bool* inCell, enum Atomic_MemoryOrder inMemoryOrder) -> bool;
    auto AtomicBool_set(bool* inCell, bool inReplacement, enum Atomic_MemoryOrder inMemoryOrder) -> void;
    auto AtomicBool_setret(bool* inCell, bool inReplacement, enum Atomic_MemoryOrder inMemoryOrder) -> bool;
    auto AtomicBool_tryset(bool* inCell, bool inReplacement, bool inAssumption, enum Atomic_MemoryOrder inMemoryOrder) -> bool;
    auto AtomicBool_trysetret(bool* inCell, bool inReplacement, bool inAssumption, enum Atomic_MemoryOrder inMemoryOrder) -> bool;
}