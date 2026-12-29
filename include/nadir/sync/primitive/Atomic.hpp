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


            auto get(const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) const -> u8 {
                return src::sync::primitive::Atomic8::get(&(this->storage), inMemoryOrder);
            }
            auto set(const u8 inReplacement, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::Atomic8::set(&(this->storage), inReplacement, inMemoryOrder);
            }
            auto setret(const u8 inReplacement, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> u8 {
                return src::sync::primitive::Atomic8::setret(&(this->storage), inReplacement, inMemoryOrder);
            }
            auto tryset(const u8 inReplacement, const u8 inAssumption, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> bool {
                return src::sync::primitive::Atomic8::tryset(&(this->storage), inReplacement, inAssumption, inMemoryOrder);
            }
            auto trysetret(const u8 inReplacement, const u8 inAssumption, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> u8 {
                return src::sync::primitive::Atomic8::trysetret(&(this->storage), inReplacement, inAssumption, inMemoryOrder);
            }
            auto add(const u8 inDelta, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::Atomic8::add(&(this->storage), inDelta, inMemoryOrder);
            }
            auto addret(const u8 inDelta, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> u8 {
                return src::sync::primitive::Atomic8::addret(&(this->storage), inDelta, inMemoryOrder);
            }
            auto sub(const u8 inDelta, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::Atomic8::sub(&(this->storage), inDelta, inMemoryOrder);
            }
            auto subret(const u8 inDelta, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> u8 {
                return src::sync::primitive::Atomic8::subret(&(this->storage), inDelta, inMemoryOrder);
            }
            auto andop(const u8 inMask, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::Atomic8::andop(&(this->storage), inMask, inMemoryOrder);
            }
            auto andret(const u8 inMask, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> u8 {
                return src::sync::primitive::Atomic8::andret(&(this->storage), inMask, inMemoryOrder);
            }
            auto orop(const u8 inMask, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::Atomic8::orop(&(this->storage), inMask, inMemoryOrder);
            }
            auto orret(const u8 inMask, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> u8 {
                return src::sync::primitive::Atomic8::orret(&(this->storage), inMask, inMemoryOrder);
            }
            auto xorop(const u8 inMask, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::Atomic8::xorop(&(this->storage), inMask, inMemoryOrder);
            }
            auto xorret(const u8 inMask, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> u8 {
                return src::sync::primitive::Atomic8::xorret(&(this->storage), inMask, inMemoryOrder);
            }


            static auto get(const u8* inCell, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> u8 {
                return src::sync::primitive::Atomic8::get(inCell, inMemoryOrder);
            }
            static auto set(u8* inCell, const u8 inReplacement, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::Atomic8::set(inCell, inReplacement, inMemoryOrder);
            }
            static auto setret(u8* inCell, const u8 inReplacement, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> u8 {
                return src::sync::primitive::Atomic8::setret(inCell, inReplacement, inMemoryOrder);
            }
            static auto tryset(u8* inCell, const u8 inReplacement, const u8 inAssumption, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> bool {
                return src::sync::primitive::Atomic8::tryset(inCell, inReplacement, inAssumption, inMemoryOrder);
            }
            static auto trysetret(u8* inCell, const u8 inReplacement, const u8 inAssumption, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> u8 {
                return src::sync::primitive::Atomic8::trysetret(inCell, inReplacement, inAssumption, inMemoryOrder);
            }
            static auto add(u8* inCell, const u8 inDelta, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::Atomic8::add(inCell, inDelta, inMemoryOrder);
            }
            static auto addret(u8* inCell, const u8 inDelta, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> u8 {
                return src::sync::primitive::Atomic8::addret(inCell, inDelta, inMemoryOrder);
            }
            static auto sub(u8* inCell, const u8 inDelta, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::Atomic8::sub(inCell, inDelta, inMemoryOrder);
            }
            static auto subret(u8* inCell, const u8 inDelta, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> u8 {
                return src::sync::primitive::Atomic8::subret(inCell, inDelta, inMemoryOrder);
            }
            static auto andop(u8* inCell, const u8 inMask, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::Atomic8::andop(inCell, inMask, inMemoryOrder);
            }
            static auto andret(u8* inCell, const u8 inMask, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> u8 {
                return src::sync::primitive::Atomic8::andret(inCell, inMask, inMemoryOrder);
            }
            static auto orop(u8* inCell, const u8 inMask, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::Atomic8::orop(inCell, inMask, inMemoryOrder);
            }
            static auto orret(u8* inCell, const u8 inMask, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> u8 {
                return src::sync::primitive::Atomic8::orret(inCell, inMask, inMemoryOrder);
            }
            static auto xorop(u8* inCell, const u8 inMask, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::Atomic8::xorop(inCell, inMask, inMemoryOrder);
            }
            static auto xorret(u8* inCell, const u8 inMask, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> u8 {
                return src::sync::primitive::Atomic8::xorret(inCell, inMask, inMemoryOrder);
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


            auto get(const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) const -> u16 {
                return src::sync::primitive::Atomic16::get(&(this->storage), inMemoryOrder);
            }
            auto set(const u16 inReplacement, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::Atomic16::set(&(this->storage), inReplacement, inMemoryOrder);
            }
            auto setret(const u16 inReplacement, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> u16 {
                return src::sync::primitive::Atomic16::setret(&(this->storage), inReplacement, inMemoryOrder);
            }
            auto tryset(const u16 inReplacement, const u16 inAssumption, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> bool {
                return src::sync::primitive::Atomic16::tryset(&(this->storage), inReplacement, inAssumption, inMemoryOrder);
            }
            auto trysetret(const u16 inReplacement, const u16 inAssumption, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> u16 {
                return src::sync::primitive::Atomic16::trysetret(&(this->storage), inReplacement, inAssumption, inMemoryOrder);
            }
            auto add(const u16 inDelta, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::Atomic16::add(&(this->storage), inDelta, inMemoryOrder);
            }
            auto addret(const u16 inDelta, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> u16 {
                return src::sync::primitive::Atomic16::addret(&(this->storage), inDelta, inMemoryOrder);
            }
            auto sub(const u16 inDelta, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::Atomic16::sub(&(this->storage), inDelta, inMemoryOrder);
            }
            auto subret(const u16 inDelta, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> u16 {
                return src::sync::primitive::Atomic16::subret(&(this->storage), inDelta, inMemoryOrder);
            }
            auto andop(const u16 inMask, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::Atomic16::andop(&(this->storage), inMask, inMemoryOrder);
            }
            auto andret(const u16 inMask, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> u16 {
                return src::sync::primitive::Atomic16::andret(&(this->storage), inMask, inMemoryOrder);
            }
            auto orop(const u16 inMask, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::Atomic16::orop(&(this->storage), inMask, inMemoryOrder);
            }
            auto orret(const u16 inMask, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> u16 {
                return src::sync::primitive::Atomic16::orret(&(this->storage), inMask, inMemoryOrder);
            }
            auto xorop(const u16 inMask, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::Atomic16::xorop(&(this->storage), inMask, inMemoryOrder);
            }
            auto xorret(const u16 inMask, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> u16 {
                return src::sync::primitive::Atomic16::xorret(&(this->storage), inMask, inMemoryOrder);
            }


            static auto get(const u16* inCell, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> u16 {
                return src::sync::primitive::Atomic16::get(inCell, inMemoryOrder);
            }
            static auto set(u16* inCell, const u16 inReplacement, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::Atomic16::set(inCell, inReplacement, inMemoryOrder);
            }
            static auto setret(u16* inCell, const u16 inReplacement, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> u16 {
                return src::sync::primitive::Atomic16::setret(inCell, inReplacement, inMemoryOrder);
            }
            static auto tryset(u16* inCell, const u16 inReplacement, const u16 inAssumption, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> bool {
                return src::sync::primitive::Atomic16::tryset(inCell, inReplacement, inAssumption, inMemoryOrder);
            }
            static auto trysetret(u16* inCell, const u16 inReplacement, const u16 inAssumption, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> u16 {
                return src::sync::primitive::Atomic16::trysetret(inCell, inReplacement, inAssumption, inMemoryOrder);
            }
            static auto add(u16* inCell, const u16 inDelta, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::Atomic16::add(inCell, inDelta, inMemoryOrder);
            }
            static auto addret(u16* inCell, const u16 inDelta, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> u16 {
                return src::sync::primitive::Atomic16::addret(inCell, inDelta, inMemoryOrder);
            }
            static auto sub(u16* inCell, const u16 inDelta, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::Atomic16::sub(inCell, inDelta, inMemoryOrder);
            }
            static auto subret(u16* inCell, const u16 inDelta, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> u16 {
                return src::sync::primitive::Atomic16::subret(inCell, inDelta, inMemoryOrder);
            }
            static auto andop(u16* inCell, const u16 inMask, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::Atomic16::andop(inCell, inMask, inMemoryOrder);
            }
            static auto andret(u16* inCell, const u16 inMask, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> u16 {
                return src::sync::primitive::Atomic16::andret(inCell, inMask, inMemoryOrder);
            }
            static auto orop(u16* inCell, const u16 inMask, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::Atomic16::orop(inCell, inMask, inMemoryOrder);
            }
            static auto orret(u16* inCell, const u16 inMask, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> u16 {
                return src::sync::primitive::Atomic16::orret(inCell, inMask, inMemoryOrder);
            }
            static auto xorop(u16* inCell, const u16 inMask, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::Atomic16::xorop(inCell, inMask, inMemoryOrder);
            }
            static auto xorret(u16* inCell, const u16 inMask, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> u16 {
                return src::sync::primitive::Atomic16::xorret(inCell, inMask, inMemoryOrder);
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


            auto get(const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) const -> u32 {
                return src::sync::primitive::Atomic32::get(&(this->storage), inMemoryOrder);
            }
            auto set(const u32 inReplacement, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::Atomic32::set(&(this->storage), inReplacement, inMemoryOrder);
            }
            auto setret(const u32 inReplacement, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> u32 {
                return src::sync::primitive::Atomic32::setret(&(this->storage), inReplacement, inMemoryOrder);
            }
            auto tryset(const u32 inReplacement, const u32 inAssumption, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> bool {
                return src::sync::primitive::Atomic32::tryset(&(this->storage), inReplacement, inAssumption, inMemoryOrder);
            }
            auto trysetret(const u32 inReplacement, const u32 inAssumption, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> u32 {
                return src::sync::primitive::Atomic32::trysetret(&(this->storage), inReplacement, inAssumption, inMemoryOrder);
            }
            auto add(const u32 inDelta, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::Atomic32::add(&(this->storage), inDelta, inMemoryOrder);
            }
            auto addret(const u32 inDelta, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> u32 {
                return src::sync::primitive::Atomic32::addret(&(this->storage), inDelta, inMemoryOrder);
            }
            auto sub(const u32 inDelta, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::Atomic32::sub(&(this->storage), inDelta, inMemoryOrder);
            }
            auto subret(const u32 inDelta, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> u32 {
                return src::sync::primitive::Atomic32::subret(&(this->storage), inDelta, inMemoryOrder);
            }
            auto andop(const u32 inMask, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::Atomic32::andop(&(this->storage), inMask, inMemoryOrder);
            }
            auto andret(const u32 inMask, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> u32 {
                return src::sync::primitive::Atomic32::andret(&(this->storage), inMask, inMemoryOrder);
            }
            auto orop(const u32 inMask, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::Atomic32::orop(&(this->storage), inMask, inMemoryOrder);
            }
            auto orret(const u32 inMask, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> u32 {
                return src::sync::primitive::Atomic32::orret(&(this->storage), inMask, inMemoryOrder);
            }
            auto xorop(const u32 inMask, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::Atomic32::xorop(&(this->storage), inMask, inMemoryOrder);
            }
            auto xorret(const u32 inMask, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> u32 {
                return src::sync::primitive::Atomic32::xorret(&(this->storage), inMask, inMemoryOrder);
            }


            static auto get(const u32* inCell, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> u32 {
                return src::sync::primitive::Atomic32::get(inCell, inMemoryOrder);
            }
            static auto set(u32* inCell, const u32 inReplacement, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::Atomic32::set(inCell, inReplacement, inMemoryOrder);
            }
            static auto setret(u32* inCell, const u32 inReplacement, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> u32 {
                return src::sync::primitive::Atomic32::setret(inCell, inReplacement, inMemoryOrder);
            }
            static auto tryset(u32* inCell, const u32 inReplacement, const u32 inAssumption, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> bool {
                return src::sync::primitive::Atomic32::tryset(inCell, inReplacement, inAssumption, inMemoryOrder);
            }
            static auto trysetret(u32* inCell, const u32 inReplacement, const u32 inAssumption, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> u32 {
                return src::sync::primitive::Atomic32::trysetret(inCell, inReplacement, inAssumption, inMemoryOrder);
            }
            static auto add(u32* inCell, const u32 inDelta, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::Atomic32::add(inCell, inDelta, inMemoryOrder);
            }
            static auto addret(u32* inCell, const u32 inDelta, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> u32 {
                return src::sync::primitive::Atomic32::addret(inCell, inDelta, inMemoryOrder);
            }
            static auto sub(u32* inCell, const u32 inDelta, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::Atomic32::sub(inCell, inDelta, inMemoryOrder);
            }
            static auto subret(u32* inCell, const u32 inDelta, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> u32 {
                return src::sync::primitive::Atomic32::subret(inCell, inDelta, inMemoryOrder);
            }
            static auto andop(u32* inCell, const u32 inMask, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::Atomic32::andop(inCell, inMask, inMemoryOrder);
            }
            static auto andret(u32* inCell, const u32 inMask, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> u32 {
                return src::sync::primitive::Atomic32::andret(inCell, inMask, inMemoryOrder);
            }
            static auto orop(u32* inCell, const u32 inMask, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::Atomic32::orop(inCell, inMask, inMemoryOrder);
            }
            static auto orret(u32* inCell, const u32 inMask, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> u32 {
                return src::sync::primitive::Atomic32::orret(inCell, inMask, inMemoryOrder);
            }
            static auto xorop(u32* inCell, const u32 inMask, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::Atomic32::xorop(inCell, inMask, inMemoryOrder);
            }
            static auto xorret(u32* inCell, const u32 inMask, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> u32 {
                return src::sync::primitive::Atomic32::xorret(inCell, inMask, inMemoryOrder);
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


            auto get(const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) const -> u64 {
                return src::sync::primitive::Atomic64::get(&(this->storage), inMemoryOrder);
            }
            auto set(const u64 inReplacement, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::Atomic64::set(&(this->storage), inReplacement, inMemoryOrder);
            }
            auto setret(const u64 inReplacement, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> u64 {
                return src::sync::primitive::Atomic64::setret(&(this->storage), inReplacement, inMemoryOrder);
            }
            auto tryset(const u64 inReplacement, const u64 inAssumption, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> bool {
                return src::sync::primitive::Atomic64::tryset(&(this->storage), inReplacement, inAssumption, inMemoryOrder);
            }
            auto trysetret(const u64 inReplacement, const u64 inAssumption, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> u64 {
                return src::sync::primitive::Atomic64::trysetret(&(this->storage), inReplacement, inAssumption, inMemoryOrder);
            }
            auto add(const u64 inDelta, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::Atomic64::add(&(this->storage), inDelta, inMemoryOrder);
            }
            auto addret(const u64 inDelta, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> u64 {
                return src::sync::primitive::Atomic64::addret(&(this->storage), inDelta, inMemoryOrder);
            }
            auto sub(const u64 inDelta, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::Atomic64::sub(&(this->storage), inDelta, inMemoryOrder);
            }
            auto subret(const u64 inDelta, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> u64 {
                return src::sync::primitive::Atomic64::subret(&(this->storage), inDelta, inMemoryOrder);
            }
            auto andop(const u64 inMask, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::Atomic64::andop(&(this->storage), inMask, inMemoryOrder);
            }
            auto andret(const u64 inMask, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> u64 {
                return src::sync::primitive::Atomic64::andret(&(this->storage), inMask, inMemoryOrder);
            }
            auto orop(const u64 inMask, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::Atomic64::orop(&(this->storage), inMask, inMemoryOrder);
            }
            auto orret(const u64 inMask, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> u64 {
                return src::sync::primitive::Atomic64::orret(&(this->storage), inMask, inMemoryOrder);
            }
            auto xorop(const u64 inMask, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::Atomic64::xorop(&(this->storage), inMask, inMemoryOrder);
            }
            auto xorret(const u64 inMask, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> u64 {
                return src::sync::primitive::Atomic64::xorret(&(this->storage), inMask, inMemoryOrder);
            }


            static auto get(const u64* inCell, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> u64 {
                return src::sync::primitive::Atomic64::get(inCell, inMemoryOrder);
            }
            static auto set(u64* inCell, const u64 inReplacement, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::Atomic64::set(inCell, inReplacement, inMemoryOrder);
            }
            static auto setret(u64* inCell, const u64 inReplacement, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> u64 {
                return src::sync::primitive::Atomic64::setret(inCell, inReplacement, inMemoryOrder);
            }
            static auto tryset(u64* inCell, const u64 inReplacement, const u64 inAssumption, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> bool {
                return src::sync::primitive::Atomic64::tryset(inCell, inReplacement, inAssumption, inMemoryOrder);
            }
            static auto trysetret(u64* inCell, const u64 inReplacement, const u64 inAssumption, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> u64 {
                return src::sync::primitive::Atomic64::trysetret(inCell, inReplacement, inAssumption, inMemoryOrder);
            }
            static auto add(u64* inCell, const u64 inDelta, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::Atomic64::add(inCell, inDelta, inMemoryOrder);
            }
            static auto addret(u64* inCell, const u64 inDelta, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> u64 {
                return src::sync::primitive::Atomic64::addret(inCell, inDelta, inMemoryOrder);
            }
            static auto sub(u64* inCell, const u64 inDelta, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::Atomic64::sub(inCell, inDelta, inMemoryOrder);
            }
            static auto subret(u64* inCell, const u64 inDelta, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> u64 {
                return src::sync::primitive::Atomic64::subret(inCell, inDelta, inMemoryOrder);
            }
            static auto andop(u64* inCell, const u64 inMask, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::Atomic64::andop(inCell, inMask, inMemoryOrder);
            }
            static auto andret(u64* inCell, const u64 inMask, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> u64 {
                return src::sync::primitive::Atomic64::andret(inCell, inMask, inMemoryOrder);
            }
            static auto orop(u64* inCell, const u64 inMask, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::Atomic64::orop(inCell, inMask, inMemoryOrder);
            }
            static auto orret(u64* inCell, const u64 inMask, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> u64 {
                return src::sync::primitive::Atomic64::orret(inCell, inMask, inMemoryOrder);
            }
            static auto xorop(u64* inCell, const u64 inMask, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::Atomic64::xorop(inCell, inMask, inMemoryOrder);
            }
            static auto xorret(u64* inCell, const u64 inMask, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> u64 {
                return src::sync::primitive::Atomic64::xorret(inCell, inMask, inMemoryOrder);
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


            auto get(const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) const -> Type* {
                return (Type*) src::sync::primitive::AtomicPtr::get((void* const*) &(this->storage), inMemoryOrder);
            }
            auto set(Type* inReplacement, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::AtomicPtr::set((void**) &(this->storage), (void*) inReplacement, inMemoryOrder);
            }
            auto setret(Type* inReplacement, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> Type* {
                return (Type*) src::sync::primitive::AtomicPtr::setret((void**) &(this->storage), (void*) inReplacement, inMemoryOrder);
            }
            auto tryset(Type* inReplacement, Type* inAssumption, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> bool {
                return src::sync::primitive::AtomicPtr::tryset((void**) &(this->storage), (void*) inReplacement, (void*) inAssumption, inMemoryOrder);
            }
            auto trysetret(Type* inReplacement, Type* inAssumption, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> Type* {
                return (Type*) src::sync::primitive::AtomicPtr::trysetret((void**) &(this->storage), (void*) inReplacement, (void*) inAssumption, inMemoryOrder);
            }


            static auto get(Type* const* inCell, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> Type* {
                return (Type*) src::sync::primitive::AtomicPtr::get((void* const*) inCell, inMemoryOrder);
            }
            static auto set(Type** inCell, Type* inReplacement, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::AtomicPtr::set((void**) inCell, (void*) inReplacement, inMemoryOrder);
            }
            static auto setret(Type** inCell, Type* inReplacement, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> Type* {
                return (Type*) src::sync::primitive::AtomicPtr::setret((void**) inCell, (void*) inReplacement, inMemoryOrder);
            }
            static auto tryset(Type** inCell, Type* inReplacement, Type* inAssumption, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> bool {
                return src::sync::primitive::AtomicPtr::tryset((void**) inCell, (void*) inReplacement, (void*) inAssumption, inMemoryOrder);
            }
            static auto trysetret(Type** inCell, Type* inReplacement, Type* inAssumption, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> Type* {
                return (Type*) src::sync::primitive::AtomicPtr::trysetret((void**) inCell, (void*) inReplacement, (void*) inAssumption, inMemoryOrder);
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


            auto get(const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) const -> bool {
                return src::sync::primitive::AtomicBool::get(&(this->storage), inMemoryOrder);
            }
            auto set(const bool inReplacement, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::AtomicBool::set(&(this->storage), inReplacement, inMemoryOrder);
            }
            auto setret(const bool inReplacement, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> bool {
                return src::sync::primitive::AtomicBool::setret(&(this->storage), inReplacement, inMemoryOrder);
            }
            auto tryset(const bool inReplacement, const bool inAssumption, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> bool {
                return src::sync::primitive::AtomicBool::tryset(&(this->storage), inReplacement, inAssumption, inMemoryOrder);
            }
            auto trysetret(const bool inReplacement, const bool inAssumption, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> bool {
                return src::sync::primitive::AtomicBool::trysetret(&(this->storage), inReplacement, inAssumption, inMemoryOrder);
            }


            static auto get(const bool* inCell, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> bool {
                return src::sync::primitive::AtomicBool::get(inCell, inMemoryOrder);
            }
            static auto set(bool* inCell, const bool inReplacement, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> void {
                src::sync::primitive::AtomicBool::set(inCell, inReplacement, inMemoryOrder);
            }
            static auto setret(bool* inCell, const bool inReplacement, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> bool {
                return src::sync::primitive::AtomicBool::setret(inCell, inReplacement, inMemoryOrder);
            }
            static auto tryset(bool* inCell, const bool inReplacement, const bool inAssumption, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> bool {
                return src::sync::primitive::AtomicBool::tryset(inCell, inReplacement, inAssumption, inMemoryOrder);
            }
            static auto trysetret(bool* inCell, const bool inReplacement, const bool inAssumption, const enum src::sync::primitive::Atomic::MemoryOrder inMemoryOrder = src::sync::primitive::Atomic::MemoryOrder::SEQUENTIAL_CONSISTENT) -> bool {
                return src::sync::primitive::AtomicBool::trysetret(inCell, inReplacement, inAssumption, inMemoryOrder);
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