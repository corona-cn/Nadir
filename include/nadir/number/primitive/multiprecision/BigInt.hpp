#pragma once
#include "../../../../../common/CommonMacro.hpp"
#include "../../../../../common/CommonPrimitive.hpp"
#include "../../../../../src/nadir/number/primitive/multiprecision/BigInt.hpp"

#include <string.h>

namespace Nadir::include::number::primitive::multiprecision {
    struct BigInt {
        public:
            BigInt() {
                memset(&this->storage, 0, sizeof(this->storage));

                src::number::primitive::multiprecision::BigInt_construct(&this->storage);
            }
            ~BigInt() {
                src::number::primitive::multiprecision::BigInt_destruct(&this->storage);
            }
            BigInt(const struct BigInt& inOther) {
                this->storage = src::number::primitive::multiprecision::BigInt_copy(&inOther.storage);
            }
            BigInt(struct BigInt&& inOther) {
                this->storage = src::number::primitive::multiprecision::BigInt_move(&inOther.storage);
            }
            struct BigInt& operator = (const struct BigInt& inOther) {
                if (this != &inOther) {
                    const auto copied = src::number::primitive::multiprecision::BigInt_copy(&inOther.storage);

                    src::number::primitive::multiprecision::BigInt_destruct(&this->storage);
                    this->storage = copied;
                }

                return *this;
            }
            struct BigInt& operator = (struct BigInt&& inOther) {
                if (this != &inOther) {
                    src::number::primitive::multiprecision::BigInt_destruct(&this->storage);

                    this->storage = src::number::primitive::multiprecision::BigInt_move(&inOther.storage);
                }

                return *this;
            }

            static auto fromu64(const u64 inValue) -> struct BigInt {
                auto result = BigInt();

                src::number::primitive::multiprecision::BigInt_setu64(&result.storage, inValue);

                return result;
            }
            static auto fromi64(const i64 inValue) -> struct BigInt {
                auto result = BigInt();

                src::number::primitive::multiprecision::BigInt_seti64(&result.storage, inValue);

                return result;
            }


            auto setu64(const u64 inValue) -> void {
                src::number::primitive::multiprecision::BigInt_setu64(&this->storage, inValue);
            }
            auto seti64(const i64 inValue) -> void {
                src::number::primitive::multiprecision::BigInt_seti64(&this->storage, inValue);
            }
            auto tou64(u64& outValue) const -> bool {
                return src::number::primitive::multiprecision::BigInt_tou64(&this->storage, &outValue);
            }
            auto toi64(i64& outValue) const -> bool {
                return src::number::primitive::multiprecision::BigInt_toi64(&this->storage, &outValue);
            }

            auto setstr(const char* const inText, const u32 inRadix) -> bool {
                return src::number::primitive::multiprecision::BigInt_setstr(&this->storage, inText, inRadix);
            }
            auto getstr(char* const outBuffer, const u32 inCapacity, const u32 inRadix) const -> bool {
                return src::number::primitive::multiprecision::BigInt_getstr(&this->storage, outBuffer, inCapacity, inRadix);
            }
            auto getstrlen(const u32 inRadix, u32& outLen) const -> bool {
                return src::number::primitive::multiprecision::BigInt_getstrlen(&this->storage, inRadix, &outLen);
            }

            auto getsign() const -> i32 {
                return src::number::primitive::multiprecision::BigInt_getsign(&this->storage);
            }
            auto iszero() const -> bool {
                return src::number::primitive::multiprecision::BigInt_iszero(&this->storage);
            }
            auto bitlen() const -> u64 {
                return src::number::primitive::multiprecision::BigInt_bitlen(&this->storage);
            }
            auto compare(const struct BigInt& inOther) const -> i32 {
                return src::number::primitive::multiprecision::BigInt_compare(&this->storage, &inOther.storage);
            }

            auto neg() const -> struct BigInt {
                auto result = BigInt(*this);

                src::number::primitive::multiprecision::BigInt_neg(&result.storage);

                return result;
            }
            auto abs() const -> struct BigInt {
                auto result = BigInt(*this);

                src::number::primitive::multiprecision::BigInt_abs(&result.storage);

                return result;
            }
            auto add(const struct BigInt& inOther) const -> struct BigInt {
                auto result = BigInt(*this);

                src::number::primitive::multiprecision::BigInt_add(&result.storage, &inOther.storage);

                return result;
            }
            auto sub(const struct BigInt& inOther) const -> struct BigInt {
                auto result = BigInt(*this);

                src::number::primitive::multiprecision::BigInt_sub(&result.storage, &inOther.storage);

                return result;
            }
            auto mul(const struct BigInt& inOther) const -> struct BigInt {
                auto result = BigInt(*this);

                src::number::primitive::multiprecision::BigInt_mul(&result.storage, &inOther.storage);

                return result;
            }
            auto div(const struct BigInt& inDivisor) const -> struct BigInt {
                auto result = BigInt(*this);

                src::number::primitive::multiprecision::BigInt_div(&result.storage, &inDivisor.storage);

                return result;
            }
            auto mod(const struct BigInt& inDivisor) const -> struct BigInt {
                auto result = BigInt(*this);

                src::number::primitive::multiprecision::BigInt_mod(&result.storage, &inDivisor.storage);

                return result;
            }
            auto divmod(const struct BigInt& inDivisor, struct BigInt& outRemainder) const -> struct BigInt {
                MACRO_ENFORCE(&outRemainder != this);
                MACRO_ENFORCE(&outRemainder != &inDivisor);

                auto quotient = BigInt(*this);

                src::number::primitive::multiprecision::BigInt_divmod(&quotient.storage, &outRemainder.storage, &inDivisor.storage);

                return quotient;
            }

            auto shl(const u32 inBits) -> bool {
                return src::number::primitive::multiprecision::BigInt_shl(&this->storage, inBits);
            }
            auto shr(const u32 inBits) -> void {
                src::number::primitive::multiprecision::BigInt_shr(&this->storage, inBits);
            }

            auto andwith(const struct BigInt& inOther) const -> struct BigInt {
                auto result = BigInt(*this);

                src::number::primitive::multiprecision::BigInt_and(&result.storage, &inOther.storage);

                return result;
            }
            auto orwith(const struct BigInt& inOther) const -> struct BigInt {
                auto result = BigInt(*this);

                src::number::primitive::multiprecision::BigInt_or(&result.storage, &inOther.storage);

                return result;
            }
            auto xorwith(const struct BigInt& inOther) const -> struct BigInt {
                auto result = BigInt(*this);

                src::number::primitive::multiprecision::BigInt_xor(&result.storage, &inOther.storage);

                return result;
            }
            auto invert() const -> struct BigInt {
                auto result = BigInt(*this);

                src::number::primitive::multiprecision::BigInt_not(&result.storage);

                return result;
            }

            auto getbit(const u64 inIndex) const -> bool {
                return src::number::primitive::multiprecision::BigInt_getbit(&this->storage, inIndex);
            }
            auto setbit(const u64 inIndex) -> void {
                src::number::primitive::multiprecision::BigInt_setbit(&this->storage, inIndex);
            }
            auto clearbit(const u64 inIndex) -> void {
                src::number::primitive::multiprecision::BigInt_clearbit(&this->storage, inIndex);
            }


            auto operator + (const struct BigInt& inOther) const -> struct BigInt {
                return this->add(inOther);
            }
            auto operator - (const struct BigInt& inOther) const -> struct BigInt {
                return this->sub(inOther);
            }
            auto operator * (const struct BigInt& inOther) const -> struct BigInt {
                return this->mul(inOther);
            }
            auto operator / (const struct BigInt& inDivisor) const -> struct BigInt {
                return this->div(inDivisor);
            }
            auto operator % (const struct BigInt& inDivisor) const -> struct BigInt {
                return this->mod(inDivisor);
            }
            auto operator - () const -> struct BigInt {
                return this->neg();
            }

            struct BigInt& operator += (const struct BigInt& inOther) {
                src::number::primitive::multiprecision::BigInt_add(&this->storage, &inOther.storage);

                return *this;
            }
            struct BigInt& operator -= (const struct BigInt& inOther) {
                src::number::primitive::multiprecision::BigInt_sub(&this->storage, &inOther.storage);

                return *this;
            }
            struct BigInt& operator *= (const struct BigInt& inOther) {
                src::number::primitive::multiprecision::BigInt_mul(&this->storage, &inOther.storage);

                return *this;
            }
            struct BigInt& operator /= (const struct BigInt& inDivisor) {
                src::number::primitive::multiprecision::BigInt_div(&this->storage, &inDivisor.storage);

                return *this;
            }
            struct BigInt& operator %= (const struct BigInt& inDivisor) {
                src::number::primitive::multiprecision::BigInt_mod(&this->storage, &inDivisor.storage);

                return *this;
            }
            struct BigInt& operator &= (const struct BigInt& inOther) {
                src::number::primitive::multiprecision::BigInt_and(&this->storage, &inOther.storage);

                return *this;
            }
            struct BigInt& operator |= (const struct BigInt& inOther) {
                src::number::primitive::multiprecision::BigInt_or(&this->storage, &inOther.storage);

                return *this;
            }
            struct BigInt& operator ^= (const struct BigInt& inOther) {
                src::number::primitive::multiprecision::BigInt_xor(&this->storage, &inOther.storage);

                return *this;
            }

            auto operator == (const struct BigInt& inOther) const -> bool {
                return this->compare(inOther) == 0;
            }
            auto operator != (const struct BigInt& inOther) const -> bool {
                return this->compare(inOther) != 0;
            }
            auto operator < (const struct BigInt& inOther) const -> bool {
                return this->compare(inOther) < 0;
            }
            auto operator <= (const struct BigInt& inOther) const -> bool {
                return this->compare(inOther) <= 0;
            }
            auto operator > (const struct BigInt& inOther) const -> bool {
                return this->compare(inOther) > 0;
            }
            auto operator >= (const struct BigInt& inOther) const -> bool {
                return this->compare(inOther) >= 0;
            }

            auto operator & (const struct BigInt& inOther) const -> struct BigInt {
                return this->andwith(inOther);
            }
            auto operator | (const struct BigInt& inOther) const -> struct BigInt {
                return this->orwith(inOther);
            }
            auto operator ^ (const struct BigInt& inOther) const -> struct BigInt {
                return this->xorwith(inOther);
            }
            auto operator ~ () const -> struct BigInt {
                return this->invert();
            }
        private:
            struct src::number::primitive::multiprecision::BigInt storage;
    };
}


using BigInt = class Nadir::include::number::primitive::multiprecision::BigInt;