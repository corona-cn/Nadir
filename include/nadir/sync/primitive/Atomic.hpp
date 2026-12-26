#pragma once
#include "../../../../common/CommonPrimitive.hpp"
#include "../../../../src/nadir/sync/primitive/Atomic.hpp"

namespace Nadir::include::sync::primitive {
    class Atomic8 {
        public:
            explicit Atomic8(const u8 inValue = 0) {
                this->storage = inValue;
            }
            ~Atomic8() = default;
            Atomic8(const class Atomic8&) = delete;
            Atomic8(class Atomic8&&) = delete;
            class Atomic8& operator = (const class Atomic8&) = delete;
            class Atomic8& operator = (class Atomic8&&) = delete;


            auto get(const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) const -> u8 {
                return src::sync::primitive::Atomic8_get(&(this->storage), inMemoryOrder);
            }
            auto set(const u8 inReplacement, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::Atomic8_set(&(this->storage), inReplacement, inMemoryOrder);
            }
            auto setret(const u8 inReplacement, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> u8 {
                return src::sync::primitive::Atomic8_setret(&(this->storage), inReplacement, inMemoryOrder);
            }
            auto tryset(const u8 inReplacement, const u8 inAssumption, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> bool {
                return src::sync::primitive::Atomic8_tryset(&(this->storage), inReplacement, inAssumption, inMemoryOrder);
            }
            auto trysetret(const u8 inReplacement, const u8 inAssumption, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> u8 {
                return src::sync::primitive::Atomic8_trysetret(&(this->storage), inReplacement, inAssumption, inMemoryOrder);
            }
            auto add(const u8 inDelta, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::Atomic8_add(&(this->storage), inDelta, inMemoryOrder);
            }
            auto addret(const u8 inDelta, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> u8 {
                return src::sync::primitive::Atomic8_addret(&(this->storage), inDelta, inMemoryOrder);
            }
            auto sub(const u8 inDelta, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::Atomic8_sub(&(this->storage), inDelta, inMemoryOrder);
            }
            auto subret(const u8 inDelta, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> u8 {
                return src::sync::primitive::Atomic8_subret(&(this->storage), inDelta, inMemoryOrder);
            }
            auto andop(const u8 inMask, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::Atomic8_and(&(this->storage), inMask, inMemoryOrder);
            }
            auto andret(const u8 inMask, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> u8 {
                return src::sync::primitive::Atomic8_andret(&(this->storage), inMask, inMemoryOrder);
            }
            auto orop(const u8 inMask, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::Atomic8_or(&(this->storage), inMask, inMemoryOrder);
            }
            auto orret(const u8 inMask, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> u8 {
                return src::sync::primitive::Atomic8_orret(&(this->storage), inMask, inMemoryOrder);
            }
            auto xorop(const u8 inMask, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::Atomic8_xor(&(this->storage), inMask, inMemoryOrder);
            }
            auto xorret(const u8 inMask, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> u8 {
                return src::sync::primitive::Atomic8_xorret(&(this->storage), inMask, inMemoryOrder);
            }


            static auto get(const u8* inCell, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> u8 {
                return src::sync::primitive::Atomic8_get(inCell, inMemoryOrder);
            }
            static auto set(u8* inCell, const u8 inReplacement, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::Atomic8_set(inCell, inReplacement, inMemoryOrder);
            }
            static auto setret(u8* inCell, const u8 inReplacement, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> u8 {
                return src::sync::primitive::Atomic8_setret(inCell, inReplacement, inMemoryOrder);
            }
            static auto tryset(u8* inCell, const u8 inReplacement, const u8 inAssumption, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> bool {
                return src::sync::primitive::Atomic8_tryset(inCell, inReplacement, inAssumption, inMemoryOrder);
            }
            static auto trysetret(u8* inCell, const u8 inReplacement, const u8 inAssumption, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> u8 {
                return src::sync::primitive::Atomic8_trysetret(inCell, inReplacement, inAssumption, inMemoryOrder);
            }
            static auto add(u8* inCell, const u8 inDelta, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::Atomic8_add(inCell, inDelta, inMemoryOrder);
            }
            static auto addret(u8* inCell, const u8 inDelta, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> u8 {
                return src::sync::primitive::Atomic8_addret(inCell, inDelta, inMemoryOrder);
            }
            static auto sub(u8* inCell, const u8 inDelta, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::Atomic8_sub(inCell, inDelta, inMemoryOrder);
            }
            static auto subret(u8* inCell, const u8 inDelta, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> u8 {
                return src::sync::primitive::Atomic8_subret(inCell, inDelta, inMemoryOrder);
            }
            static auto andop(u8* inCell, const u8 inMask, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::Atomic8_and(inCell, inMask, inMemoryOrder);
            }
            static auto andret(u8* inCell, const u8 inMask, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> u8 {
                return src::sync::primitive::Atomic8_andret(inCell, inMask, inMemoryOrder);
            }
            static auto orop(u8* inCell, const u8 inMask, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::Atomic8_or(inCell, inMask, inMemoryOrder);
            }
            static auto orret(u8* inCell, const u8 inMask, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> u8 {
                return src::sync::primitive::Atomic8_orret(inCell, inMask, inMemoryOrder);
            }
            static auto xorop(u8* inCell, const u8 inMask, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::Atomic8_xor(inCell, inMask, inMemoryOrder);
            }
            static auto xorret(u8* inCell, const u8 inMask, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> u8 {
                return src::sync::primitive::Atomic8_xorret(inCell, inMask, inMemoryOrder);
            }
        private:
            u8 storage;
    };

    class Atomic16 {
        public:
            explicit Atomic16(const u16 inValue = 0) {
                this->storage = inValue;
            }
            ~Atomic16() = default;
            Atomic16(const class Atomic16&) = delete;
            Atomic16(class Atomic16&&) = delete;
            class Atomic16& operator = (const class Atomic16&) = delete;
            class Atomic16& operator = (class Atomic16&&) = delete;


            auto get(const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) const -> u16 {
                return src::sync::primitive::Atomic16_get(&(this->storage), inMemoryOrder);
            }
            auto set(const u16 inReplacement, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::Atomic16_set(&(this->storage), inReplacement, inMemoryOrder);
            }
            auto setret(const u16 inReplacement, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> u16 {
                return src::sync::primitive::Atomic16_setret(&(this->storage), inReplacement, inMemoryOrder);
            }
            auto tryset(const u16 inReplacement, const u16 inAssumption, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> bool {
                return src::sync::primitive::Atomic16_tryset(&(this->storage), inReplacement, inAssumption, inMemoryOrder);
            }
            auto trysetret(const u16 inReplacement, const u16 inAssumption, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> u16 {
                return src::sync::primitive::Atomic16_trysetret(&(this->storage), inReplacement, inAssumption, inMemoryOrder);
            }
            auto add(const u16 inDelta, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::Atomic16_add(&(this->storage), inDelta, inMemoryOrder);
            }
            auto addret(const u16 inDelta, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> u16 {
                return src::sync::primitive::Atomic16_addret(&(this->storage), inDelta, inMemoryOrder);
            }
            auto sub(const u16 inDelta, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::Atomic16_sub(&(this->storage), inDelta, inMemoryOrder);
            }
            auto subret(const u16 inDelta, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> u16 {
                return src::sync::primitive::Atomic16_subret(&(this->storage), inDelta, inMemoryOrder);
            }
            auto andop(const u16 inMask, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::Atomic16_and(&(this->storage), inMask, inMemoryOrder);
            }
            auto andret(const u16 inMask, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> u16 {
                return src::sync::primitive::Atomic16_andret(&(this->storage), inMask, inMemoryOrder);
            }
            auto orop(const u16 inMask, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::Atomic16_or(&(this->storage), inMask, inMemoryOrder);
            }
            auto orret(const u16 inMask, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> u16 {
                return src::sync::primitive::Atomic16_orret(&(this->storage), inMask, inMemoryOrder);
            }
            auto xorop(const u16 inMask, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::Atomic16_xor(&(this->storage), inMask, inMemoryOrder);
            }
            auto xorret(const u16 inMask, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> u16 {
                return src::sync::primitive::Atomic16_xorret(&(this->storage), inMask, inMemoryOrder);
            }


            static auto get(const u16* inCell, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> u16 {
                return src::sync::primitive::Atomic16_get(inCell, inMemoryOrder);
            }
            static auto set(u16* inCell, const u16 inReplacement, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::Atomic16_set(inCell, inReplacement, inMemoryOrder);
            }
            static auto setret(u16* inCell, const u16 inReplacement, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> u16 {
                return src::sync::primitive::Atomic16_setret(inCell, inReplacement, inMemoryOrder);
            }
            static auto tryset(u16* inCell, const u16 inReplacement, const u16 inAssumption, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> bool {
                return src::sync::primitive::Atomic16_tryset(inCell, inReplacement, inAssumption, inMemoryOrder);
            }
            static auto trysetret(u16* inCell, const u16 inReplacement, const u16 inAssumption, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> u16 {
                return src::sync::primitive::Atomic16_trysetret(inCell, inReplacement, inAssumption, inMemoryOrder);
            }
            static auto add(u16* inCell, const u16 inDelta, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::Atomic16_add(inCell, inDelta, inMemoryOrder);
            }
            static auto addret(u16* inCell, const u16 inDelta, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> u16 {
                return src::sync::primitive::Atomic16_addret(inCell, inDelta, inMemoryOrder);
            }
            static auto sub(u16* inCell, const u16 inDelta, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::Atomic16_sub(inCell, inDelta, inMemoryOrder);
            }
            static auto subret(u16* inCell, const u16 inDelta, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> u16 {
                return src::sync::primitive::Atomic16_subret(inCell, inDelta, inMemoryOrder);
            }
            static auto andop(u16* inCell, const u16 inMask, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::Atomic16_and(inCell, inMask, inMemoryOrder);
            }
            static auto andret(u16* inCell, const u16 inMask, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> u16 {
                return src::sync::primitive::Atomic16_andret(inCell, inMask, inMemoryOrder);
            }
            static auto orop(u16* inCell, const u16 inMask, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::Atomic16_or(inCell, inMask, inMemoryOrder);
            }
            static auto orret(u16* inCell, const u16 inMask, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> u16 {
                return src::sync::primitive::Atomic16_orret(inCell, inMask, inMemoryOrder);
            }
            static auto xorop(u16* inCell, const u16 inMask, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::Atomic16_xor(inCell, inMask, inMemoryOrder);
            }
            static auto xorret(u16* inCell, const u16 inMask, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> u16 {
                return src::sync::primitive::Atomic16_xorret(inCell, inMask, inMemoryOrder);
            }
        private:
            u16 storage;
    };

    class Atomic32 {
        public:
            explicit Atomic32(const u32 inValue = 0) {
                this->storage = inValue;
            }
            ~Atomic32() = default;
            Atomic32(const class Atomic32&) = delete;
            Atomic32(class Atomic32&&) = delete;
            class Atomic32& operator = (const class Atomic32&) = delete;
            class Atomic32& operator = (class Atomic32&&) = delete;


            auto get(const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) const -> u32 {
                return src::sync::primitive::Atomic32_get(&(this->storage), inMemoryOrder);
            }
            auto set(const u32 inReplacement, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::Atomic32_set(&(this->storage), inReplacement, inMemoryOrder);
            }
            auto setret(const u32 inReplacement, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> u32 {
                return src::sync::primitive::Atomic32_setret(&(this->storage), inReplacement, inMemoryOrder);
            }
            auto tryset(const u32 inReplacement, const u32 inAssumption, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> bool {
                return src::sync::primitive::Atomic32_tryset(&(this->storage), inReplacement, inAssumption, inMemoryOrder);
            }
            auto trysetret(const u32 inReplacement, const u32 inAssumption, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> u32 {
                return src::sync::primitive::Atomic32_trysetret(&(this->storage), inReplacement, inAssumption, inMemoryOrder);
            }
            auto add(const u32 inDelta, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::Atomic32_add(&(this->storage), inDelta, inMemoryOrder);
            }
            auto addret(const u32 inDelta, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> u32 {
                return src::sync::primitive::Atomic32_addret(&(this->storage), inDelta, inMemoryOrder);
            }
            auto sub(const u32 inDelta, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::Atomic32_sub(&(this->storage), inDelta, inMemoryOrder);
            }
            auto subret(const u32 inDelta, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> u32 {
                return src::sync::primitive::Atomic32_subret(&(this->storage), inDelta, inMemoryOrder);
            }
            auto andop(const u32 inMask, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::Atomic32_and(&(this->storage), inMask, inMemoryOrder);
            }
            auto andret(const u32 inMask, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> u32 {
                return src::sync::primitive::Atomic32_andret(&(this->storage), inMask, inMemoryOrder);
            }
            auto orop(const u32 inMask, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::Atomic32_or(&(this->storage), inMask, inMemoryOrder);
            }
            auto orret(const u32 inMask, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> u32 {
                return src::sync::primitive::Atomic32_orret(&(this->storage), inMask, inMemoryOrder);
            }
            auto xorop(const u32 inMask, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::Atomic32_xor(&(this->storage), inMask, inMemoryOrder);
            }
            auto xorret(const u32 inMask, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> u32 {
                return src::sync::primitive::Atomic32_xorret(&(this->storage), inMask, inMemoryOrder);
            }


            static auto get(const u32* inCell, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> u32 {
                return src::sync::primitive::Atomic32_get(inCell, inMemoryOrder);
            }
            static auto set(u32* inCell, const u32 inReplacement, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::Atomic32_set(inCell, inReplacement, inMemoryOrder);
            }
            static auto setret(u32* inCell, const u32 inReplacement, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> u32 {
                return src::sync::primitive::Atomic32_setret(inCell, inReplacement, inMemoryOrder);
            }
            static auto tryset(u32* inCell, const u32 inReplacement, const u32 inAssumption, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> bool {
                return src::sync::primitive::Atomic32_tryset(inCell, inReplacement, inAssumption, inMemoryOrder);
            }
            static auto trysetret(u32* inCell, const u32 inReplacement, const u32 inAssumption, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> u32 {
                return src::sync::primitive::Atomic32_trysetret(inCell, inReplacement, inAssumption, inMemoryOrder);
            }
            static auto add(u32* inCell, const u32 inDelta, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::Atomic32_add(inCell, inDelta, inMemoryOrder);
            }
            static auto addret(u32* inCell, const u32 inDelta, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> u32 {
                return src::sync::primitive::Atomic32_addret(inCell, inDelta, inMemoryOrder);
            }
            static auto sub(u32* inCell, const u32 inDelta, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::Atomic32_sub(inCell, inDelta, inMemoryOrder);
            }
            static auto subret(u32* inCell, const u32 inDelta, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> u32 {
                return src::sync::primitive::Atomic32_subret(inCell, inDelta, inMemoryOrder);
            }
            static auto andop(u32* inCell, const u32 inMask, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::Atomic32_and(inCell, inMask, inMemoryOrder);
            }
            static auto andret(u32* inCell, const u32 inMask, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> u32 {
                return src::sync::primitive::Atomic32_andret(inCell, inMask, inMemoryOrder);
            }
            static auto orop(u32* inCell, const u32 inMask, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::Atomic32_or(inCell, inMask, inMemoryOrder);
            }
            static auto orret(u32* inCell, const u32 inMask, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> u32 {
                return src::sync::primitive::Atomic32_orret(inCell, inMask, inMemoryOrder);
            }
            static auto xorop(u32* inCell, const u32 inMask, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::Atomic32_xor(inCell, inMask, inMemoryOrder);
            }
            static auto xorret(u32* inCell, const u32 inMask, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> u32 {
                return src::sync::primitive::Atomic32_xorret(inCell, inMask, inMemoryOrder);
            }
        private:
            u32 storage;
    };

    class Atomic64 {
        public:
            explicit Atomic64(const u64 inValue = 0) {
                this->storage = inValue;
            }
            ~Atomic64() = default;
            Atomic64(const class Atomic64&) = delete;
            Atomic64(class Atomic64&&) = delete;
            class Atomic64& operator = (const class Atomic64&) = delete;
            class Atomic64& operator = (class Atomic64&&) = delete;


            auto get(const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) const -> u64 {
                return src::sync::primitive::Atomic64_get(&(this->storage), inMemoryOrder);
            }
            auto set(const u64 inReplacement, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::Atomic64_set(&(this->storage), inReplacement, inMemoryOrder);
            }
            auto setret(const u64 inReplacement, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> u64 {
                return src::sync::primitive::Atomic64_setret(&(this->storage), inReplacement, inMemoryOrder);
            }
            auto tryset(const u64 inReplacement, const u64 inAssumption, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> bool {
                return src::sync::primitive::Atomic64_tryset(&(this->storage), inReplacement, inAssumption, inMemoryOrder);
            }
            auto trysetret(const u64 inReplacement, const u64 inAssumption, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> u64 {
                return src::sync::primitive::Atomic64_trysetret(&(this->storage), inReplacement, inAssumption, inMemoryOrder);
            }
            auto add(const u64 inDelta, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::Atomic64_add(&(this->storage), inDelta, inMemoryOrder);
            }
            auto addret(const u64 inDelta, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> u64 {
                return src::sync::primitive::Atomic64_addret(&(this->storage), inDelta, inMemoryOrder);
            }
            auto sub(const u64 inDelta, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::Atomic64_sub(&(this->storage), inDelta, inMemoryOrder);
            }
            auto subret(const u64 inDelta, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> u64 {
                return src::sync::primitive::Atomic64_subret(&(this->storage), inDelta, inMemoryOrder);
            }
            auto andop(const u64 inMask, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::Atomic64_and(&(this->storage), inMask, inMemoryOrder);
            }
            auto andret(const u64 inMask, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> u64 {
                return src::sync::primitive::Atomic64_andret(&(this->storage), inMask, inMemoryOrder);
            }
            auto orop(const u64 inMask, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::Atomic64_or(&(this->storage), inMask, inMemoryOrder);
            }
            auto orret(const u64 inMask, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> u64 {
                return src::sync::primitive::Atomic64_orret(&(this->storage), inMask, inMemoryOrder);
            }
            auto xorop(const u64 inMask, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::Atomic64_xor(&(this->storage), inMask, inMemoryOrder);
            }
            auto xorret(const u64 inMask, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> u64 {
                return src::sync::primitive::Atomic64_xorret(&(this->storage), inMask, inMemoryOrder);
            }


            static auto get(const u64* inCell, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> u64 {
                return src::sync::primitive::Atomic64_get(inCell, inMemoryOrder);
            }
            static auto set(u64* inCell, const u64 inReplacement, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::Atomic64_set(inCell, inReplacement, inMemoryOrder);
            }
            static auto setret(u64* inCell, const u64 inReplacement, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> u64 {
                return src::sync::primitive::Atomic64_setret(inCell, inReplacement, inMemoryOrder);
            }
            static auto tryset(u64* inCell, const u64 inReplacement, const u64 inAssumption, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> bool {
                return src::sync::primitive::Atomic64_tryset(inCell, inReplacement, inAssumption, inMemoryOrder);
            }
            static auto trysetret(u64* inCell, const u64 inReplacement, const u64 inAssumption, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> u64 {
                return src::sync::primitive::Atomic64_trysetret(inCell, inReplacement, inAssumption, inMemoryOrder);
            }
            static auto add(u64* inCell, const u64 inDelta, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::Atomic64_add(inCell, inDelta, inMemoryOrder);
            }
            static auto addret(u64* inCell, const u64 inDelta, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> u64 {
                return src::sync::primitive::Atomic64_addret(inCell, inDelta, inMemoryOrder);
            }
            static auto sub(u64* inCell, const u64 inDelta, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::Atomic64_sub(inCell, inDelta, inMemoryOrder);
            }
            static auto subret(u64* inCell, const u64 inDelta, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> u64 {
                return src::sync::primitive::Atomic64_subret(inCell, inDelta, inMemoryOrder);
            }
            static auto andop(u64* inCell, const u64 inMask, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::Atomic64_and(inCell, inMask, inMemoryOrder);
            }
            static auto andret(u64* inCell, const u64 inMask, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> u64 {
                return src::sync::primitive::Atomic64_andret(inCell, inMask, inMemoryOrder);
            }
            static auto orop(u64* inCell, const u64 inMask, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::Atomic64_or(inCell, inMask, inMemoryOrder);
            }
            static auto orret(u64* inCell, const u64 inMask, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> u64 {
                return src::sync::primitive::Atomic64_orret(inCell, inMask, inMemoryOrder);
            }
            static auto xorop(u64* inCell, const u64 inMask, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::Atomic64_xor(inCell, inMask, inMemoryOrder);
            }
            static auto xorret(u64* inCell, const u64 inMask, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> u64 {
                return src::sync::primitive::Atomic64_xorret(inCell, inMask, inMemoryOrder);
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
            ~AtomicPtr() = default;
            AtomicPtr(const class AtomicPtr&) = delete;
            AtomicPtr(class AtomicPtr&&) = delete;
            class AtomicPtr& operator = (const class AtomicPtr&) = delete;
            class AtomicPtr& operator = (class AtomicPtr&&) = delete;


            auto get(const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) const -> Type* {
                return (Type*) src::sync::primitive::AtomicPtr_get((void* const*) &(this->storage), inMemoryOrder);
            }
            auto set(Type* inReplacement, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::AtomicPtr_set((void**) &(this->storage), (void*) inReplacement, inMemoryOrder);
            }
            auto setret(Type* inReplacement, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> Type* {
                return (Type*) src::sync::primitive::AtomicPtr_setret((void**) &(this->storage), (void*) inReplacement, inMemoryOrder);
            }
            auto tryset(Type* inReplacement, Type* inAssumption, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> bool {
                return src::sync::primitive::AtomicPtr_tryset((void**) &(this->storage), (void*) inReplacement, (void*) inAssumption, inMemoryOrder);
            }
            auto trysetret(Type* inReplacement, Type* inAssumption, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> Type* {
                return (Type*) src::sync::primitive::AtomicPtr_trysetret((void**) &(this->storage), (void*) inReplacement, (void*) inAssumption, inMemoryOrder);
            }


            static auto get(Type* const* inCell, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> Type* {
                return (Type*) src::sync::primitive::AtomicPtr_get((void* const*) inCell, inMemoryOrder);
            }
            static auto set(Type** inCell, Type* inReplacement, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::AtomicPtr_set((void**) inCell, (void*) inReplacement, inMemoryOrder);
            }
            static auto setret(Type** inCell, Type* inReplacement, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> Type* {
                return (Type*) src::sync::primitive::AtomicPtr_setret((void**) inCell, (void*) inReplacement, inMemoryOrder);
            }
            static auto tryset(Type** inCell, Type* inReplacement, Type* inAssumption, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> bool {
                return src::sync::primitive::AtomicPtr_tryset((void**) inCell, (void*) inReplacement, (void*) inAssumption, inMemoryOrder);
            }
            static auto trysetret(Type** inCell, Type* inReplacement, Type* inAssumption, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> Type* {
                return (Type*) src::sync::primitive::AtomicPtr_trysetret((void**) inCell, (void*) inReplacement, (void*) inAssumption, inMemoryOrder);
            }
        private:
            Type* storage;
    };

    class AtomicBool {
        public:
            explicit AtomicBool(const bool inValue = false) {
                this->storage = inValue;
            }
            ~AtomicBool() = default;
            AtomicBool(const class AtomicBool&) = delete;
            AtomicBool(class AtomicBool&&) = delete;
            class AtomicBool& operator = (const class AtomicBool&) = delete;
            class AtomicBool& operator = (class AtomicBool&&) = delete;


            auto get(const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) const -> bool {
                return src::sync::primitive::AtomicBool_get(&(this->storage), inMemoryOrder);
            }
            auto set(const bool inReplacement, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::AtomicBool_set(&(this->storage), inReplacement, inMemoryOrder);
            }
            auto setret(const bool inReplacement, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> bool {
                return src::sync::primitive::AtomicBool_setret(&(this->storage), inReplacement, inMemoryOrder);
            }
            auto tryset(const bool inReplacement, const bool inAssumption, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> bool {
                return src::sync::primitive::AtomicBool_tryset(&(this->storage), inReplacement, inAssumption, inMemoryOrder);
            }
            auto trysetret(const bool inReplacement, const bool inAssumption, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> bool {
                return src::sync::primitive::AtomicBool_trysetret(&(this->storage), inReplacement, inAssumption, inMemoryOrder);
            }


            static auto get(const bool* inCell, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> bool {
                return src::sync::primitive::AtomicBool_get(inCell, inMemoryOrder);
            }
            static auto set(bool* inCell, const bool inReplacement, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::AtomicBool_set(inCell, inReplacement, inMemoryOrder);
            }
            static auto setret(bool* inCell, const bool inReplacement, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> bool {
                return src::sync::primitive::AtomicBool_setret(inCell, inReplacement, inMemoryOrder);
            }
            static auto tryset(bool* inCell, const bool inReplacement, const bool inAssumption, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> bool {
                return src::sync::primitive::AtomicBool_tryset(inCell, inReplacement, inAssumption, inMemoryOrder);
            }
            static auto trysetret(bool* inCell, const bool inReplacement, const bool inAssumption, const enum src::sync::primitive::Atomic_MemoryOrder inMemoryOrder = src::sync::primitive::Atomic_MemoryOrder::SEQUENTIAL_CONSISTENT) -> bool {
                return src::sync::primitive::AtomicBool_trysetret(inCell, inReplacement, inAssumption, inMemoryOrder);
            }
        private:
            bool storage;
    };
}


using Atomic8 = class Nadir::include::sync::primitive::Atomic8;
using Atomic16 = class Nadir::include::sync::primitive::Atomic16;
using Atomic32 = class Nadir::include::sync::primitive::Atomic32;
using Atomic64 = class Nadir::include::sync::primitive::Atomic64;
template<typename Type>
using AtomicPtr = class Nadir::include::sync::primitive::AtomicPtr<Type>;
using AtomicBool = class Nadir::include::sync::primitive::AtomicBool;