#pragma once
#include "../../../../../src/nadir/sync/primitive/atomic/Atomic.hpp"

namespace Nadir::include::sync::primitive::atomic {
    using namespace src::sync::primitive::atomic;

    class Atomic8 {
        public:
            explicit Atomic8(const u8 inValue = 0) {
                this->storage = inValue;
            }
            Atomic8(const Atomic8&) = delete;
            Atomic8(Atomic8&&) = delete;
            Atomic8& operator = (const Atomic8&) = delete;
            Atomic8& operator = (Atomic8&&) = delete;

            auto get(const enum MemoryOrder inMemoryOrder = MemoryOrder::SEQUENTIAL_CONSISTENT) const -> u8 {
                return Atomic8_get(&this->storage, inMemoryOrder);
            }
            auto set(const u8 inReplacement, const enum MemoryOrder inMemoryOrder = MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                Atomic8_set(&this->storage, inReplacement, inMemoryOrder);
            }
            auto setret(const u8 inReplacement, const enum MemoryOrder inMemoryOrder = MemoryOrder::SEQUENTIAL_CONSISTENT) -> u8 {
                return Atomic8_setret(&this->storage, inReplacement, inMemoryOrder);
            }
            auto tryset(const u8 inReplacement, const u8 inAssumption, const enum MemoryOrder inMemoryOrder = MemoryOrder::SEQUENTIAL_CONSISTENT) -> bool {
                return Atomic8_tryset(&this->storage, inReplacement, inAssumption, inMemoryOrder);
            }
            auto trysetret(const u8 inReplacement, const u8 inAssumption, const enum MemoryOrder inMemoryOrder = MemoryOrder::SEQUENTIAL_CONSISTENT) -> u8 {
                return Atomic8_trysetret(&this->storage, inReplacement, inAssumption, inMemoryOrder);
            }
            auto add(const u8 inDelta, const enum MemoryOrder inMemoryOrder = MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                Atomic8_add(&this->storage, inDelta, inMemoryOrder);
            }
            auto addret(const u8 inDelta, const enum MemoryOrder inMemoryOrder = MemoryOrder::SEQUENTIAL_CONSISTENT) -> u8 {
                return Atomic8_addret(&this->storage, inDelta, inMemoryOrder);
            }
            auto sub(const u8 inDelta, const enum MemoryOrder inMemoryOrder = MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                Atomic8_sub(&this->storage, inDelta, inMemoryOrder);
            }
            auto subret(const u8 inDelta, const enum MemoryOrder inMemoryOrder = MemoryOrder::SEQUENTIAL_CONSISTENT) -> u8 {
                return Atomic8_subret(&this->storage, inDelta, inMemoryOrder);
            }
            auto andwith(const u8 inMask, const enum MemoryOrder inMemoryOrder = MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                Atomic8_and(&this->storage, inMask, inMemoryOrder);
            }
            auto andwithret(const u8 inMask, const enum MemoryOrder inMemoryOrder = MemoryOrder::SEQUENTIAL_CONSISTENT) -> u8 {
                return Atomic8_andret(&this->storage, inMask, inMemoryOrder);
            }
            auto orwith(const u8 inMask, const enum MemoryOrder inMemoryOrder = MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                Atomic8_or(&this->storage, inMask, inMemoryOrder);
            }
            auto orwithret(const u8 inMask, const enum MemoryOrder inMemoryOrder = MemoryOrder::SEQUENTIAL_CONSISTENT) -> u8 {
                return Atomic8_orret(&this->storage, inMask, inMemoryOrder);
            }
            auto xorwith(const u8 inMask, const enum MemoryOrder inMemoryOrder = MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                Atomic8_xor(&this->storage, inMask, inMemoryOrder);
            }
            auto xorwithret(const u8 inMask, const enum MemoryOrder inMemoryOrder = MemoryOrder::SEQUENTIAL_CONSISTENT) -> u8 {
                return Atomic8_xorret(&this->storage, inMask, inMemoryOrder);
            }

        private:
            u8 storage;
    };

    class Atomic16 {
        public:
            explicit Atomic16(const u16 inValue = 0) {
                this->storage = inValue;
            }
            Atomic16(const Atomic16&) = delete;
            Atomic16(Atomic16&&) = delete;
            Atomic16& operator = (const Atomic16&) = delete;
            Atomic16& operator = (Atomic16&&) = delete;

            auto get(const enum MemoryOrder inMemoryOrder = MemoryOrder::SEQUENTIAL_CONSISTENT) const -> u16 {
                return Atomic16_get(&this->storage, inMemoryOrder);
            }
            auto set(const u16 inReplacement, const enum MemoryOrder inMemoryOrder = MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                Atomic16_set(&this->storage, inReplacement, inMemoryOrder);
            }
            auto setret(const u16 inReplacement, const enum MemoryOrder inMemoryOrder = MemoryOrder::SEQUENTIAL_CONSISTENT) -> u16 {
                return Atomic16_setret(&this->storage, inReplacement, inMemoryOrder);
            }
            auto tryset(const u16 inReplacement, const u16 inAssumption, const enum MemoryOrder inMemoryOrder = MemoryOrder::SEQUENTIAL_CONSISTENT) -> bool {
                return Atomic16_tryset(&this->storage, inReplacement, inAssumption, inMemoryOrder);
            }
            auto trysetret(const u16 inReplacement, const u16 inAssumption, const enum MemoryOrder inMemoryOrder = MemoryOrder::SEQUENTIAL_CONSISTENT) -> u16 {
                return Atomic16_trysetret(&this->storage, inReplacement, inAssumption, inMemoryOrder);
            }
            auto add(const u16 inDelta, const enum MemoryOrder inMemoryOrder = MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                Atomic16_add(&this->storage, inDelta, inMemoryOrder);
            }
            auto addret(const u16 inDelta, const enum MemoryOrder inMemoryOrder = MemoryOrder::SEQUENTIAL_CONSISTENT) -> u16 {
                return Atomic16_addret(&this->storage, inDelta, inMemoryOrder);
            }
            auto sub(const u16 inDelta, const enum MemoryOrder inMemoryOrder = MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                Atomic16_sub(&this->storage, inDelta, inMemoryOrder);
            }
            auto subret(const u16 inDelta, const enum MemoryOrder inMemoryOrder = MemoryOrder::SEQUENTIAL_CONSISTENT) -> u16 {
                return Atomic16_subret(&this->storage, inDelta, inMemoryOrder);
            }
            auto andwith(const u16 inMask, const enum MemoryOrder inMemoryOrder = MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                Atomic16_and(&this->storage, inMask, inMemoryOrder);
            }
            auto andwithret(const u16 inMask, const enum MemoryOrder inMemoryOrder = MemoryOrder::SEQUENTIAL_CONSISTENT) -> u16 {
                return Atomic16_andret(&this->storage, inMask, inMemoryOrder);
            }
            auto orwith(const u16 inMask, const enum MemoryOrder inMemoryOrder = MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                Atomic16_or(&this->storage, inMask, inMemoryOrder);
            }
            auto orwithret(const u16 inMask, const enum MemoryOrder inMemoryOrder = MemoryOrder::SEQUENTIAL_CONSISTENT) -> u16 {
                return Atomic16_orret(&this->storage, inMask, inMemoryOrder);
            }
            auto xorwith(const u16 inMask, const enum MemoryOrder inMemoryOrder = MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                Atomic16_xor(&this->storage, inMask, inMemoryOrder);
            }
            auto xorwithret(const u16 inMask, const enum MemoryOrder inMemoryOrder = MemoryOrder::SEQUENTIAL_CONSISTENT) -> u16 {
                return Atomic16_xorret(&this->storage, inMask, inMemoryOrder);
            }

        private:
            u16 storage;
    };

    class Atomic32 {
        public:
            explicit Atomic32(const u32 inValue = 0) {
                this->storage = inValue;
            }
            Atomic32(const Atomic32&) = delete;
            Atomic32(Atomic32&&) = delete;
            Atomic32& operator = (const Atomic32&) = delete;
            Atomic32& operator = (Atomic32&&) = delete;

            auto get(const enum MemoryOrder inMemoryOrder = MemoryOrder::SEQUENTIAL_CONSISTENT) const -> u32 {
                return Atomic32_get(&this->storage, inMemoryOrder);
            }
            auto set(const u32 inReplacement, const enum MemoryOrder inMemoryOrder = MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                Atomic32_set(&this->storage, inReplacement, inMemoryOrder);
            }
            auto setret(const u32 inReplacement, const enum MemoryOrder inMemoryOrder = MemoryOrder::SEQUENTIAL_CONSISTENT) -> u32 {
                return Atomic32_setret(&this->storage, inReplacement, inMemoryOrder);
            }
            auto tryset(const u32 inReplacement, const u32 inAssumption, const enum MemoryOrder inMemoryOrder = MemoryOrder::SEQUENTIAL_CONSISTENT) -> bool {
                return Atomic32_tryset(&this->storage, inReplacement, inAssumption, inMemoryOrder);
            }
            auto trysetret(const u32 inReplacement, const u32 inAssumption, const enum MemoryOrder inMemoryOrder = MemoryOrder::SEQUENTIAL_CONSISTENT) -> u32 {
                return Atomic32_trysetret(&this->storage, inReplacement, inAssumption, inMemoryOrder);
            }
            auto add(const u32 inDelta, const enum MemoryOrder inMemoryOrder = MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                Atomic32_add(&this->storage, inDelta, inMemoryOrder);
            }
            auto addret(const u32 inDelta, const enum MemoryOrder inMemoryOrder = MemoryOrder::SEQUENTIAL_CONSISTENT) -> u32 {
                return Atomic32_addret(&this->storage, inDelta, inMemoryOrder);
            }
            auto sub(const u32 inDelta, const enum MemoryOrder inMemoryOrder = MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                Atomic32_sub(&this->storage, inDelta, inMemoryOrder);
            }
            auto subret(const u32 inDelta, const enum MemoryOrder inMemoryOrder = MemoryOrder::SEQUENTIAL_CONSISTENT) -> u32 {
                return Atomic32_subret(&this->storage, inDelta, inMemoryOrder);
            }
            auto andwith(const u32 inMask, const enum MemoryOrder inMemoryOrder = MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                Atomic32_and(&this->storage, inMask, inMemoryOrder);
            }
            auto andwithret(const u32 inMask, const enum MemoryOrder inMemoryOrder = MemoryOrder::SEQUENTIAL_CONSISTENT) -> u32 {
                return Atomic32_andret(&this->storage, inMask, inMemoryOrder);
            }
            auto orwith(const u32 inMask, const enum MemoryOrder inMemoryOrder = MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                Atomic32_or(&this->storage, inMask, inMemoryOrder);
            }
            auto orwithret(const u32 inMask, const enum MemoryOrder inMemoryOrder = MemoryOrder::SEQUENTIAL_CONSISTENT) -> u32 {
                return Atomic32_orret(&this->storage, inMask, inMemoryOrder);
            }
            auto xorwith(const u32 inMask, const enum MemoryOrder inMemoryOrder = MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                Atomic32_xor(&this->storage, inMask, inMemoryOrder);
            }
            auto xorwithret(const u32 inMask, const enum MemoryOrder inMemoryOrder = MemoryOrder::SEQUENTIAL_CONSISTENT) -> u32 {
                return Atomic32_xorret(&this->storage, inMask, inMemoryOrder);
            }

        private:
            u32 storage;
    };

    class Atomic64 {
        public:
            explicit Atomic64(const u64 inValue = 0) {
                this->storage = inValue;
            }
            Atomic64(const Atomic64&) = delete;
            Atomic64(Atomic64&&) = delete;
            Atomic64& operator = (const Atomic64&) = delete;
            Atomic64& operator = (Atomic64&&) = delete;

            auto get(const enum MemoryOrder inMemoryOrder = MemoryOrder::SEQUENTIAL_CONSISTENT) const -> u64 {
                return Atomic64_get(&this->storage, inMemoryOrder);
            }
            auto set(const u64 inReplacement, const enum MemoryOrder inMemoryOrder = MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                Atomic64_set(&this->storage, inReplacement, inMemoryOrder);
            }
            auto setret(const u64 inReplacement, const enum MemoryOrder inMemoryOrder = MemoryOrder::SEQUENTIAL_CONSISTENT) -> u64 {
                return Atomic64_setret(&this->storage, inReplacement, inMemoryOrder);
            }
            auto tryset(const u64 inReplacement, const u64 inAssumption, const enum MemoryOrder inMemoryOrder = MemoryOrder::SEQUENTIAL_CONSISTENT) -> bool {
                return Atomic64_tryset(&this->storage, inReplacement, inAssumption, inMemoryOrder);
            }
            auto trysetret(const u64 inReplacement, const u64 inAssumption, const enum MemoryOrder inMemoryOrder = MemoryOrder::SEQUENTIAL_CONSISTENT) -> u64 {
                return Atomic64_trysetret(&this->storage, inReplacement, inAssumption, inMemoryOrder);
            }
            auto add(const u64 inDelta, const enum MemoryOrder inMemoryOrder = MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                Atomic64_add(&this->storage, inDelta, inMemoryOrder);
            }
            auto addret(const u64 inDelta, const enum MemoryOrder inMemoryOrder = MemoryOrder::SEQUENTIAL_CONSISTENT) -> u64 {
                return Atomic64_addret(&this->storage, inDelta, inMemoryOrder);
            }
            auto sub(const u64 inDelta, const enum MemoryOrder inMemoryOrder = MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                Atomic64_sub(&this->storage, inDelta, inMemoryOrder);
            }
            auto subret(const u64 inDelta, const enum MemoryOrder inMemoryOrder = MemoryOrder::SEQUENTIAL_CONSISTENT) -> u64 {
                return Atomic64_subret(&this->storage, inDelta, inMemoryOrder);
            }
            auto andwith(const u64 inMask, const enum MemoryOrder inMemoryOrder = MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                Atomic64_and(&this->storage, inMask, inMemoryOrder);
            }
            auto andwithret(const u64 inMask, const enum MemoryOrder inMemoryOrder = MemoryOrder::SEQUENTIAL_CONSISTENT) -> u64 {
                return Atomic64_andret(&this->storage, inMask, inMemoryOrder);
            }
            auto orwith(const u64 inMask, const enum MemoryOrder inMemoryOrder = MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                Atomic64_or(&this->storage, inMask, inMemoryOrder);
            }
            auto orwithret(const u64 inMask, const enum MemoryOrder inMemoryOrder = MemoryOrder::SEQUENTIAL_CONSISTENT) -> u64 {
                return Atomic64_orret(&this->storage, inMask, inMemoryOrder);
            }
            auto xorwith(const u64 inMask, const enum MemoryOrder inMemoryOrder = MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                Atomic64_xor(&this->storage, inMask, inMemoryOrder);
            }
            auto xorwithret(const u64 inMask, const enum MemoryOrder inMemoryOrder = MemoryOrder::SEQUENTIAL_CONSISTENT) -> u64 {
                return Atomic64_xorret(&this->storage, inMask, inMemoryOrder);
            }

        private:
            alignas(8) u64 storage;
    };

    template<typename Type>
    class AtomicPtr {
        public:
            explicit AtomicPtr(Type* inValue = nullptr) {
                this->storage = inValue;
            }
            AtomicPtr(const AtomicPtr&) = delete;
            AtomicPtr(AtomicPtr&&) = delete;
            AtomicPtr& operator = (const AtomicPtr&) = delete;
            AtomicPtr& operator = (AtomicPtr&&) = delete;

            auto get(const enum MemoryOrder inMemoryOrder = MemoryOrder::SEQUENTIAL_CONSISTENT) const -> Type* {
                return (Type*) AtomicPtr_get((void* const*) &this->storage, inMemoryOrder);
            }
            auto set(Type* inReplacement, const enum MemoryOrder inMemoryOrder = MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                AtomicPtr_set((void**) &this->storage, (void*) inReplacement, inMemoryOrder);
            }
            auto setret(Type* inReplacement, const enum MemoryOrder inMemoryOrder = MemoryOrder::SEQUENTIAL_CONSISTENT) -> Type* {
                return (Type*) AtomicPtr_setret((void**) &this->storage, (void*) inReplacement, inMemoryOrder);
            }
            auto tryset(Type* inReplacement, Type* inAssumption, const enum MemoryOrder inMemoryOrder = MemoryOrder::SEQUENTIAL_CONSISTENT) -> bool {
                return AtomicPtr_tryset((void**) &this->storage, (void*) inReplacement, (void*) inAssumption, inMemoryOrder);
            }
            auto trysetret(Type* inReplacement, Type* inAssumption, const enum MemoryOrder inMemoryOrder = MemoryOrder::SEQUENTIAL_CONSISTENT) -> Type* {
                return (Type*) AtomicPtr_trysetret((void**) &this->storage, (void*) inReplacement, (void*) inAssumption, inMemoryOrder);
            }

        private:
            Type* storage;
    };

    class AtomicBool {
        public:
            explicit AtomicBool(const bool inValue = false) {
                this->storage = inValue;
            }
            AtomicBool(const AtomicBool&) = delete;
            AtomicBool(AtomicBool&&) = delete;
            AtomicBool& operator = (const AtomicBool&) = delete;
            AtomicBool& operator = (AtomicBool&&) = delete;

            auto get(const enum MemoryOrder inMemoryOrder = MemoryOrder::SEQUENTIAL_CONSISTENT) const -> bool {
                return AtomicBool_get(&this->storage, inMemoryOrder);
            }
            auto set(const bool inReplacement, const enum MemoryOrder inMemoryOrder = MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                AtomicBool_set(&this->storage, inReplacement, inMemoryOrder);
            }
            auto setret(const bool inReplacement, const enum MemoryOrder inMemoryOrder = MemoryOrder::SEQUENTIAL_CONSISTENT) -> bool {
                return AtomicBool_setret(&this->storage, inReplacement, inMemoryOrder);
            }
            auto tryset(const bool inReplacement, const bool inAssumption, const enum MemoryOrder inMemoryOrder = MemoryOrder::SEQUENTIAL_CONSISTENT) -> bool {
                return AtomicBool_tryset(&this->storage, inReplacement, inAssumption, inMemoryOrder);
            }
            auto trysetret(const bool inReplacement, const bool inAssumption, const enum MemoryOrder inMemoryOrder = MemoryOrder::SEQUENTIAL_CONSISTENT) -> bool {
                return AtomicBool_trysetret(&this->storage, inReplacement, inAssumption, inMemoryOrder);
            }

        private:
            bool storage;
    };
}