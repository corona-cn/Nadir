#pragma once
#include "../../../../common/CommonPrimitive.hpp"

namespace Nadir::src::sync::primitive {
    namespace Atomic {
        enum MemoryOrder {
            RELAXED,
            ACQUIRE, RELEASE, ACQUIRE_RELEASE,
            SEQUENTIAL_CONSISTENT,
        };
    }


    namespace Atomic8 {
        auto get(const u8* inCell, enum Atomic::MemoryOrder inMemoryOrder) -> u8;
        auto set(u8* inCell, u8 inReplacement, enum Atomic::MemoryOrder inMemoryOrder) -> void;
        auto setret(u8* inCell, u8 inReplacement, enum Atomic::MemoryOrder inMemoryOrder) -> u8;
        auto tryset(u8* inCell, u8 inReplacement, u8 inAssumption, enum Atomic::MemoryOrder inMemoryOrder) -> bool;
        auto trysetret(u8* inCell, u8 inReplacement, u8 inAssumption, enum Atomic::MemoryOrder inMemoryOrder) -> u8;
        auto add(u8* inCell, u8 inDelta, enum Atomic::MemoryOrder inMemoryOrder) -> void;
        auto addret(u8* inCell, u8 inDelta, enum Atomic::MemoryOrder inMemoryOrder) -> u8;
        auto sub(u8* inCell, u8 inDelta, enum Atomic::MemoryOrder inMemoryOrder) -> void;
        auto subret(u8* inCell, u8 inDelta, enum Atomic::MemoryOrder inMemoryOrder) -> u8;
        auto andop(u8* inCell, u8 inMask, enum Atomic::MemoryOrder inMemoryOrder) -> void;
        auto andret(u8* inCell, u8 inMask, enum Atomic::MemoryOrder inMemoryOrder) -> u8;
        auto orop(u8* inCell, u8 inMask, enum Atomic::MemoryOrder inMemoryOrder) -> void;
        auto orret(u8* inCell, u8 inMask, enum Atomic::MemoryOrder inMemoryOrder) -> u8;
        auto xorop(u8* inCell, u8 inMask, enum Atomic::MemoryOrder inMemoryOrder) -> void;
        auto xorret(u8* inCell, u8 inMask, enum Atomic::MemoryOrder inMemoryOrder) -> u8;
    }

    namespace Atomic16 {
        auto get(const u16* inCell, enum Atomic::MemoryOrder inMemoryOrder) -> u16;
        auto set(u16* inCell, u16 inReplacement, enum Atomic::MemoryOrder inMemoryOrder) -> void;
        auto setret(u16* inCell, u16 inReplacement, enum Atomic::MemoryOrder inMemoryOrder) -> u16;
        auto tryset(u16* inCell, u16 inReplacement, u16 inAssumption, enum Atomic::MemoryOrder inMemoryOrder) -> bool;
        auto trysetret(u16* inCell, u16 inReplacement, u16 inAssumption, enum Atomic::MemoryOrder inMemoryOrder) -> u16;
        auto add(u16* inCell, u16 inDelta, enum Atomic::MemoryOrder inMemoryOrder) -> void;
        auto addret(u16* inCell, u16 inDelta, enum Atomic::MemoryOrder inMemoryOrder) -> u16;
        auto sub(u16* inCell, u16 inDelta, enum Atomic::MemoryOrder inMemoryOrder) -> void;
        auto subret(u16* inCell, u16 inDelta, enum Atomic::MemoryOrder inMemoryOrder) -> u16;
        auto andop(u16* inCell, u16 inMask, enum Atomic::MemoryOrder inMemoryOrder) -> void;
        auto andret(u16* inCell, u16 inMask, enum Atomic::MemoryOrder inMemoryOrder) -> u16;
        auto orop(u16* inCell, u16 inMask, enum Atomic::MemoryOrder inMemoryOrder) -> void;
        auto orret(u16* inCell, u16 inMask, enum Atomic::MemoryOrder inMemoryOrder) -> u16;
        auto xorop(u16* inCell, u16 inMask, enum Atomic::MemoryOrder inMemoryOrder) -> void;
        auto xorret(u16* inCell, u16 inMask, enum Atomic::MemoryOrder inMemoryOrder) -> u16;
    }

    namespace Atomic32 {
        auto get(const u32* inCell, enum Atomic::MemoryOrder inMemoryOrder) -> u32;
        auto set(u32* inCell, u32 inReplacement, enum Atomic::MemoryOrder inMemoryOrder) -> void;
        auto setret(u32* inCell, u32 inReplacement, enum Atomic::MemoryOrder inMemoryOrder) -> u32;
        auto tryset(u32* inCell, u32 inReplacement, u32 inAssumption, enum Atomic::MemoryOrder inMemoryOrder) -> bool;
        auto trysetret(u32* inCell, u32 inReplacement, u32 inAssumption, enum Atomic::MemoryOrder inMemoryOrder) -> u32;
        auto add(u32* inCell, u32 inDelta, enum Atomic::MemoryOrder inMemoryOrder) -> void;
        auto addret(u32* inCell, u32 inDelta, enum Atomic::MemoryOrder inMemoryOrder) -> u32;
        auto sub(u32* inCell, u32 inDelta, enum Atomic::MemoryOrder inMemoryOrder) -> void;
        auto subret(u32* inCell, u32 inDelta, enum Atomic::MemoryOrder inMemoryOrder) -> u32;
        auto andop(u32* inCell, u32 inMask, enum Atomic::MemoryOrder inMemoryOrder) -> void;
        auto andret(u32* inCell, u32 inMask, enum Atomic::MemoryOrder inMemoryOrder) -> u32;
        auto orop(u32* inCell, u32 inMask, enum Atomic::MemoryOrder inMemoryOrder) -> void;
        auto orret(u32* inCell, u32 inMask, enum Atomic::MemoryOrder inMemoryOrder) -> u32;
        auto xorop(u32* inCell, u32 inMask, enum Atomic::MemoryOrder inMemoryOrder) -> void;
        auto xorret(u32* inCell, u32 inMask, enum Atomic::MemoryOrder inMemoryOrder) -> u32;
    }

    namespace Atomic64 {
        auto get(const u64* inCell, enum Atomic::MemoryOrder inMemoryOrder) -> u64;
        auto set(u64* inCell, u64 inReplacement, enum Atomic::MemoryOrder inMemoryOrder) -> void;
        auto setret(u64* inCell, u64 inReplacement, enum Atomic::MemoryOrder inMemoryOrder) -> u64;
        auto tryset(u64* inCell, u64 inReplacement, u64 inAssumption, enum Atomic::MemoryOrder inMemoryOrder) -> bool;
        auto trysetret(u64* inCell, u64 inReplacement, u64 inAssumption, enum Atomic::MemoryOrder inMemoryOrder) -> u64;
        auto add(u64* inCell, u64 inDelta, enum Atomic::MemoryOrder inMemoryOrder) -> void;
        auto addret(u64* inCell, u64 inDelta, enum Atomic::MemoryOrder inMemoryOrder) -> u64;
        auto sub(u64* inCell, u64 inDelta, enum Atomic::MemoryOrder inMemoryOrder) -> void;
        auto subret(u64* inCell, u64 inDelta, enum Atomic::MemoryOrder inMemoryOrder) -> u64;
        auto andop(u64* inCell, u64 inMask, enum Atomic::MemoryOrder inMemoryOrder) -> void;
        auto andret(u64* inCell, u64 inMask, enum Atomic::MemoryOrder inMemoryOrder) -> u64;
        auto orop(u64* inCell, u64 inMask, enum Atomic::MemoryOrder inMemoryOrder) -> void;
        auto orret(u64* inCell, u64 inMask, enum Atomic::MemoryOrder inMemoryOrder) -> u64;
        auto xorop(u64* inCell, u64 inMask, enum Atomic::MemoryOrder inMemoryOrder) -> void;
        auto xorret(u64* inCell, u64 inMask, enum Atomic::MemoryOrder inMemoryOrder) -> u64;
    }

    namespace AtomicPtr {
        auto get(void* const* inCell, enum Atomic::MemoryOrder inMemoryOrder) -> void*;
        auto set(void** inCell, void* inReplacement, enum Atomic::MemoryOrder inMemoryOrder) -> void;
        auto setret(void** inCell, void* inReplacement, enum Atomic::MemoryOrder inMemoryOrder) -> void*;
        auto tryset(void** inCell, void* inReplacement, void* inAssumption, enum Atomic::MemoryOrder inMemoryOrder) -> bool;
        auto trysetret(void** inCell, void* inReplacement, void* inAssumption, enum Atomic::MemoryOrder inMemoryOrder) -> void*;
    }

    namespace AtomicBool {
        auto get(const bool* inCell, enum Atomic::MemoryOrder inMemoryOrder) -> bool;
        auto set(bool* inCell, bool inReplacement, enum Atomic::MemoryOrder inMemoryOrder) -> void;
        auto setret(bool* inCell, bool inReplacement, enum Atomic::MemoryOrder inMemoryOrder) -> bool;
        auto tryset(bool* inCell, bool inReplacement, bool inAssumption, enum Atomic::MemoryOrder inMemoryOrder) -> bool;
        auto trysetret(bool* inCell, bool inReplacement, bool inAssumption, enum Atomic::MemoryOrder inMemoryOrder) -> bool;
    }
}