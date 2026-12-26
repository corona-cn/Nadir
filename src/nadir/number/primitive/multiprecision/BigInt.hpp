#pragma once
#include "../../../../../common/CommonPrimitive.hpp"

namespace Nadir::src::number::primitive::multiprecision {
    struct BigInt {
        bool valid;

        u32* limbs;
        u32 limbCount;
        u32 limbCapacity;

        i32 sign;
    };


    auto BigInt_construct(struct BigInt* inSelf) -> void;
    auto BigInt_destruct(struct BigInt* inSelf) -> void;
    auto BigInt_copy(const struct BigInt* inSelf) -> struct BigInt;
    auto BigInt_move(struct BigInt* inSelf) -> struct BigInt;


    auto BigInt_setu64(struct BigInt* inSelf, const u64 inValue) -> void;
    auto BigInt_seti64(struct BigInt* inSelf, const i64 inValue) -> void;
    auto BigInt_tou64(const struct BigInt* inSelf, u64* outValue) -> bool;
    auto BigInt_toi64(const struct BigInt* inSelf, i64* outValue) -> bool;

    auto BigInt_setstr(struct BigInt* inSelf, const char* inText, const u32 inRadix) -> bool;
    auto BigInt_getstr(const struct BigInt* inSelf, char* outBuffer, const u32 inCapacity, const u32 inRadix) -> bool;
    auto BigInt_getstrlen(const struct BigInt* inSelf, const u32 inRadix, u32* outLen) -> bool;

    auto BigInt_getSign(const struct BigInt* inSelf) -> i32;
    auto BigInt_isZero(const struct BigInt* inSelf) -> bool;
    auto BigInt_bitlen(const struct BigInt* inSelf) -> u64;

    auto BigInt_compare(const struct BigInt* inSelf, const struct BigInt* inOther) -> i32;

    auto BigInt_neg(struct BigInt* inSelf) -> void;
    auto BigInt_abs(struct BigInt* inSelf) -> void;

    auto BigInt_add(struct BigInt* inSelf, const struct BigInt* inOther) -> void;
    auto BigInt_sub(struct BigInt* inSelf, const struct BigInt* inOther) -> void;
    auto BigInt_mul(struct BigInt* inSelf, const struct BigInt* inOther) -> void;
    auto BigInt_div(struct BigInt* inSelf, const struct BigInt* inDivisor) -> void;
    auto BigInt_mod(struct BigInt* inSelf, const struct BigInt* inDivisor) -> void;
    auto BigInt_divmod(struct BigInt* inSelf, struct BigInt* outRemainder, const struct BigInt* inDivisor) -> void;

    auto BigInt_shl(struct BigInt* inSelf, const u32 inBits) -> bool;
    auto BigInt_shr(struct BigInt* inSelf, const u32 inBits) -> void;

    auto BigInt_and(struct BigInt* inSelf, const struct BigInt* inOther) -> void;
    auto BigInt_or(struct BigInt* inSelf, const struct BigInt* inOther) -> void;
    auto BigInt_xor(struct BigInt* inSelf, const struct BigInt* inOther) -> void;
    auto BigInt_not(struct BigInt* inSelf) -> void;

    auto BigInt_getBit(const struct BigInt* inSelf, const u64 inIndex) -> bool;
    auto BigInt_setBit(struct BigInt* inSelf, const u64 inIndex) -> void;
    auto BigInt_clearBit(struct BigInt* inSelf, const u64 inIndex) -> void;
}