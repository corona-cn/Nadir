#include "BigInt.hpp"
#include "../../../../../common/CommonMacro.hpp"

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

namespace Nadir::src::number::primitive::multiprecision {
    namespace {
        namespace Internal {
            namespace {
                constexpr u32 LIMB_BIT_COUNT = 32;
                constexpr u64 LIMB_BASE = 0x100000000ULL;
                constexpr u64 MAXIMUM_LIMB_COUNT = 0xFFFFFFFFULL;
                constexpr usize MAXIMUM_ALLOCATABLE_LIMB_COUNT = ((usize) -1) / sizeof(u32);
                constexpr u32 LIMB_TOP_BIT = 0x80000000U;
                constexpr u32 LIMB_ALL_ONES = 0xFFFFFFFFU;
                constexpr u64 MAXIMUM_USABLE_LIMB_COUNT = (((u64) MAXIMUM_ALLOCATABLE_LIMB_COUNT) < MAXIMUM_LIMB_COUNT) ? ((u64) MAXIMUM_ALLOCATABLE_LIMB_COUNT) : MAXIMUM_LIMB_COUNT;
            }

            namespace {
                auto ensureLimbCapacity(struct BigInt* const inSelf, const u64 inRequiredLimbCount) -> void {
                    if (inRequiredLimbCount <= ((u64) inSelf->limbCapacity)) {
                        return;
                    }

                    MACRO_ENFORCE(inRequiredLimbCount <= MAXIMUM_USABLE_LIMB_COUNT);

                    const u64 doubledCapacity = ((u64) inSelf->limbCapacity) * 2ULL;
                    const u64 chosenCapacity = (inRequiredLimbCount > doubledCapacity) ? inRequiredLimbCount : doubledCapacity;
                    MACRO_ENFORCE(chosenCapacity <= MAXIMUM_USABLE_LIMB_COUNT);

                    u32* const grownLimbs = (u32*) realloc(inSelf->limbs, ((usize) chosenCapacity) * sizeof(u32));
                    MACRO_ENFORCE(grownLimbs);

                    inSelf->limbs = grownLimbs;
                    inSelf->limbCapacity = (u32) chosenCapacity;
                }
                auto extendZeroedLimbs(struct BigInt* const inSelf, const u64 inRequiredLimbCount) -> void {
                    if (inRequiredLimbCount <= ((u64) inSelf->limbCount)) {
                        return;
                    }

                    ensureLimbCapacity(inSelf, inRequiredLimbCount);
                    const u32 requiredLimbCount = (u32) inRequiredLimbCount;

                    memset(inSelf->limbs + inSelf->limbCount, 0, (((usize) requiredLimbCount) - inSelf->limbCount) * sizeof(u32));
                    inSelf->limbCount = requiredLimbCount;
                }

                auto adoptMagnitude(
                    struct BigInt* const inSelf,
                    u32* const inLimbs, const u32 inLimbCapacity, const u32 inLimbCount,
                    const i32 inSign
                ) -> void {
                    free(inSelf->limbs);

                    inSelf->limbs = inLimbs;
                    inSelf->limbCapacity = inLimbCapacity;
                    inSelf->limbCount = inLimbCount;
                    inSelf->sign = (inLimbCount == 0) ? 0 : inSign;
                }
            }

            namespace {
                auto compareMagnitudeLimbs(
                    const u32* const inLeft, const u32 inLeftCount,
                    const u32* const inRight, const u32 inRightCount
                ) -> i32 {
                    if (inLeftCount != inRightCount) {
                        return (inLeftCount < inRightCount) ? -1 : 1;
                    }

                    for (u32 i = inLeftCount; i > 0; --i) {
                        const u32 index = i - 1;
                        if (inLeft[index] != inRight[index]) {
                            return (inLeft[index] < inRight[index]) ? -1 : 1;
                        }
                    }

                    return 0;
                }
                auto compareMagnitude(const struct BigInt* const inLeft, const struct BigInt* const inRight) -> i32 {
                    return compareMagnitudeLimbs(
                        inLeft->limbs, inLeft->limbCount,
                        inRight->limbs, inRight->limbCount
                    );
                }
            }

            namespace {
                auto addMagnitude(struct BigInt* const inSelf, const struct BigInt* const inOther) -> void {
                    const u32 selfLimbCount = inSelf->limbCount;
                    const u32 otherLimbCount = inOther->limbCount;
                    const u32 widerLimbCount = (selfLimbCount > otherLimbCount) ? selfLimbCount : otherLimbCount;
                    ensureLimbCapacity(inSelf, ((u64) widerLimbCount) + 1ULL);

                    u64 carry = 0;
                    for (u32 i = 0; i < widerLimbCount; ++i) {
                        const u32 selfLimb = (i < selfLimbCount) ? inSelf->limbs[i] : 0;
                        const u32 otherLimb = (i < otherLimbCount) ? inOther->limbs[i] : 0;
                        const u64 sum = ((u64) selfLimb) + ((u64) otherLimb) + carry;
                        inSelf->limbs[i] = (u32) sum;
                        carry = sum >> LIMB_BIT_COUNT;
                    }

                    u32 resultLimbCount = widerLimbCount;
                    if (carry != 0) {
                        inSelf->limbs[resultLimbCount] = (u32) carry;
                        ++resultLimbCount;
                    }
                    inSelf->limbCount = resultLimbCount;
                }
                auto subtractMagnitudeFromSelf(struct BigInt* const inSelf, const struct BigInt* const inOther) -> void {
                    const u32 selfLimbCount = inSelf->limbCount;
                    const u32 otherLimbCount = inOther->limbCount;

                    u32 borrow = 0;
                    for (u32 i = 0; i < selfLimbCount; ++i) {
                        const u32 selfLimb = inSelf->limbs[i];
                        const u32 otherLimb = (i < otherLimbCount) ? inOther->limbs[i] : 0;
                        const u64 subtrahend = ((u64) otherLimb) + ((u64) borrow);
                        if (((u64) selfLimb) >= subtrahend) {
                            inSelf->limbs[i] = (u32) (((u64) selfLimb) - subtrahend);
                            borrow = 0;
                        } else {
                            inSelf->limbs[i] = (u32) ((((u64) selfLimb) + LIMB_BASE) - subtrahend);
                            borrow = 1;
                        }
                    }

                    u32 resultLimbCount = selfLimbCount;
                    while ((resultLimbCount > 0) && (inSelf->limbs[resultLimbCount - 1] == 0)) {
                        --resultLimbCount;
                    }
                    inSelf->limbCount = resultLimbCount;
                }
                auto subtractMagnitudeFromOther(struct BigInt* const inSelf, const struct BigInt* const inOther) -> void {
                    const u32 selfLimbCount = inSelf->limbCount;
                    const u32 otherLimbCount = inOther->limbCount;
                    ensureLimbCapacity(inSelf, (u64) otherLimbCount);

                    u32 borrow = 0;
                    for (u32 i = 0; i < otherLimbCount; ++i) {
                        const u32 otherLimb = inOther->limbs[i];
                        const u32 selfLimb = (i < selfLimbCount) ? inSelf->limbs[i] : 0;
                        const u64 subtrahend = ((u64) selfLimb) + ((u64) borrow);
                        if (((u64) otherLimb) >= subtrahend) {
                            inSelf->limbs[i] = (u32) (((u64) otherLimb) - subtrahend);
                            borrow = 0;
                        } else {
                            inSelf->limbs[i] = (u32) ((((u64) otherLimb) + LIMB_BASE) - subtrahend);
                            borrow = 1;
                        }
                    }

                    u32 resultLimbCount = otherLimbCount;
                    while ((resultLimbCount > 0) && (inSelf->limbs[resultLimbCount - 1] == 0)) {
                        --resultLimbCount;
                    }
                    inSelf->limbCount = resultLimbCount;
                }
            }

            namespace {
                auto assignSmallMagnitude(struct BigInt* const inSelf, const u64 inMagnitude, const i32 inSign) -> void {
                    if (inMagnitude == 0) {
                        inSelf->sign = 0;
                        inSelf->limbCount = 0;
                        return;
                    }

                    const u32 lowLimb = (u32) inMagnitude;
                    const u32 highLimb = (u32) (inMagnitude >> LIMB_BIT_COUNT);
                    const u32 requiredLimbCount = (highLimb != 0) ? 2 : 1;
                    ensureLimbCapacity(inSelf, (u64) requiredLimbCount);

                    inSelf->limbs[0] = lowLimb;
                    if (highLimb != 0) {
                        inSelf->limbs[1] = highLimb;
                    }
                    inSelf->limbCount = requiredLimbCount;
                    inSelf->sign = inSign;
                }
            }

            namespace {
                constexpr u64 MAXIMUM_STRING_LEN = 0xFFFFFFFEULL;

                auto parseDigit(const char inChar) -> i32 {
                    if ((inChar >= '0') && (inChar <= '9')) {
                        return (i32) (inChar - '0');
                    }
                    if ((inChar >= 'a') && (inChar <= 'z')) {
                        return ((i32) (inChar - 'a')) + 10;
                    }
                    if ((inChar >= 'A') && (inChar <= 'Z')) {
                        return ((i32) (inChar - 'A')) + 10;
                    }

                    return -1;
                }

                auto divideByRadix(u32* const inLimbs, u32* const ioLimbCount, const u32 inRadix) -> u32 {
                    u32 radixRemainder = 0;
                    for (u32 i = *ioLimbCount; i > 0; --i) {
                        const u32 index = i - 1;
                        const u64 windowValue = (((u64) radixRemainder) << LIMB_BIT_COUNT) | ((u64) inLimbs[index]);
                        inLimbs[index] = (u32) (windowValue / ((u64) inRadix));
                        radixRemainder = (u32) (windowValue % ((u64) inRadix));
                    }

                    u32 limbCount = *ioLimbCount;
                    while ((limbCount > 0) && (inLimbs[limbCount - 1] == 0)) {
                        --limbCount;
                    }
                    *ioLimbCount = limbCount;

                    return radixRemainder;
                }
                auto countRadixDigits(const struct BigInt* const inSelf, const u32 inRadix) -> u64 {
                    MACRO_ENFORCE(((u64) inSelf->limbCount) <= MAXIMUM_USABLE_LIMB_COUNT);

                    u32* const magnitudeCopy = (u32*) malloc(((usize) inSelf->limbCount) * sizeof(u32));
                    MACRO_ENFORCE(magnitudeCopy);
                    memcpy(magnitudeCopy, inSelf->limbs, ((usize) inSelf->limbCount) * sizeof(u32));

                    u32 remainingLimbCount = inSelf->limbCount;
                    u64 digitCount = 0;
                    while (remainingLimbCount > 0) {
                        (void) divideByRadix(magnitudeCopy, &remainingLimbCount, inRadix);
                        ++digitCount;
                    }

                    free(magnitudeCopy);
                    return digitCount;
                }
            }

            namespace {
                auto convertToTwosComplement(const struct BigInt* const inSelf, u32* const outTwos, const u32 inTwosLimbCount) -> void {
                    const u32 selfLimbCount = inSelf->limbCount;
                    u64 carry = (inSelf->sign < 0) ? 1ULL : 0ULL;
                    for (u32 i = 0; i < inTwosLimbCount; ++i) {
                        const u32 magnitudeLimb = (i < selfLimbCount) ? inSelf->limbs[i] : 0;
                        if (inSelf->sign < 0) {
                            const u64 sum = ((u64) (magnitudeLimb ^ LIMB_ALL_ONES)) + carry;
                            outTwos[i] = (u32) sum;
                            carry = sum >> LIMB_BIT_COUNT;
                        } else {
                            outTwos[i] = magnitudeLimb;
                        }
                    }
                }
                auto adoptTwosComplement(struct BigInt* const inSelf, u32* const inTwos, const u32 inTwosLimbCount) -> void {
                    const i32 resultSign = ((inTwos[inTwosLimbCount - 1] & LIMB_TOP_BIT) != 0) ? -1 : 1;
                    if (resultSign < 0) {
                        u64 negateCarry = 1;
                        for (u32 i = 0; i < inTwosLimbCount; ++i) {
                            const u64 sum = ((u64) (inTwos[i] ^ LIMB_ALL_ONES)) + negateCarry;
                            inTwos[i] = (u32) sum;
                            negateCarry = sum >> LIMB_BIT_COUNT;
                        }
                    }

                    u32 resultLimbCount = inTwosLimbCount;
                    while ((resultLimbCount > 0) && (inTwos[resultLimbCount - 1] == 0)) {
                        --resultLimbCount;
                    }

                    adoptMagnitude(
                        inSelf,
                        inTwos, inTwosLimbCount, resultLimbCount,
                        resultSign
                    );
                }
            }

            namespace {
                enum BitwiseOperation {
                    AND, OR, XOR,
                };

                auto applyBinaryBitwise(struct BigInt* const inSelf, const struct BigInt* const inOther, const enum BitwiseOperation inOperation) -> void {
                    const u32 selfLimbCount = inSelf->limbCount;
                    const u32 otherLimbCount = inOther->limbCount;
                    const u32 widerLimbCount = (selfLimbCount > otherLimbCount) ? selfLimbCount : otherLimbCount;
                    const u64 twosLimbCount64 = ((u64) widerLimbCount) + 1ULL;
                    MACRO_ENFORCE(twosLimbCount64 <= MAXIMUM_USABLE_LIMB_COUNT);
                    const u32 twosLimbCount = (u32) twosLimbCount64;

                    u32* const selfTwos = (u32*) malloc(((usize) twosLimbCount) * sizeof(u32));
                    MACRO_ENFORCE(selfTwos);
                    u32* const otherTwos = (u32*) malloc(((usize) twosLimbCount) * sizeof(u32));
                    MACRO_ENFORCE(otherTwos);

                    convertToTwosComplement(inSelf, selfTwos, twosLimbCount);
                    convertToTwosComplement(inOther, otherTwos, twosLimbCount);

                    if (inOperation == BitwiseOperation::AND) {
                        for (u32 i = 0; i < twosLimbCount; ++i) {
                            selfTwos[i] = selfTwos[i] & otherTwos[i];
                        }
                    } else if (inOperation == BitwiseOperation::OR) {
                        for (u32 i = 0; i < twosLimbCount; ++i) {
                            selfTwos[i] = selfTwos[i] | otherTwos[i];
                        }
                    } else {
                        for (u32 i = 0; i < twosLimbCount; ++i) {
                            selfTwos[i] = selfTwos[i] ^ otherTwos[i];
                        }
                    }

                    free(otherTwos);
                    adoptTwosComplement(inSelf, selfTwos, twosLimbCount);
                }
            }

            namespace {
                struct DivideResult {
                    u32* quotientLimbs;
                    u32 quotientLimbCapacity;
                    u32 quotientLimbCount;

                    u32* remainderLimbs;
                    u32 remainderLimbCapacity;
                    u32 remainderLimbCount;
                };

                enum DivisionOutput {
                    QUOTIENT_ONLY, REMAINDER_ONLY, QUOTIENT_AND_REMAINDER,
                };

                auto divideMagnitude(
                    const u32* const inDividend, const u32 inDividendCount,
                    const u32* const inDivisor, const u32 inDivisorCount,
                    const enum DivisionOutput inOutput
                ) -> struct DivideResult {
                    struct DivideResult result;
                    result.quotientLimbs = nullptr;
                    result.quotientLimbCapacity = 0;
                    result.quotientLimbCount = 0;
                    result.remainderLimbs = nullptr;
                    result.remainderLimbCapacity = 0;
                    result.remainderLimbCount = 0;

                    const bool needQuotient = inOutput != DivisionOutput::REMAINDER_ONLY;
                    const bool needRemainder = inOutput != DivisionOutput::QUOTIENT_ONLY;
                    const i32 magnitudeOrder = compareMagnitudeLimbs(
                        inDividend, inDividendCount,
                        inDivisor, inDivisorCount
                    );

                    if (magnitudeOrder < 0) {
                        if (needRemainder) {
                            MACRO_ENFORCE(((u64) inDividendCount) <= MAXIMUM_USABLE_LIMB_COUNT);

                            result.remainderLimbs = (u32*) malloc(((usize) inDividendCount) * sizeof(u32));
                            MACRO_ENFORCE(result.remainderLimbs);
                            memcpy(result.remainderLimbs, inDividend, ((usize) inDividendCount) * sizeof(u32));
                            result.remainderLimbCapacity = inDividendCount;
                            result.remainderLimbCount = inDividendCount;
                        }

                        return result;
                    }

                    if (magnitudeOrder == 0) {
                        if (needQuotient) {
                            result.quotientLimbs = (u32*) malloc(sizeof(u32));
                            MACRO_ENFORCE(result.quotientLimbs);
                            result.quotientLimbs[0] = 1;
                            result.quotientLimbCapacity = 1;
                            result.quotientLimbCount = 1;
                        }

                        return result;
                    }

                    if (inDivisorCount == 1) {
                        const u32 divisorValue = inDivisor[0];
                        MACRO_ENFORCE(((u64) inDividendCount) <= MAXIMUM_USABLE_LIMB_COUNT);

                        u32* quotientLimbs = nullptr;
                        if (needQuotient) {
                            quotientLimbs = (u32*) malloc(((usize) inDividendCount) * sizeof(u32));
                            MACRO_ENFORCE(quotientLimbs);
                        }

                        u64 remainder = 0;
                        for (u32 i = inDividendCount; i > 0; --i) {
                            const u32 index = i - 1;
                            const u64 windowValue = (remainder << LIMB_BIT_COUNT) | ((u64) inDividend[index]);
                            if (needQuotient) {
                                quotientLimbs[index] = (u32) (windowValue / ((u64) divisorValue));
                            }
                            remainder = windowValue % ((u64) divisorValue);
                        }

                        if (needQuotient) {
                            u32 quotientLimbCount = inDividendCount;
                            while ((quotientLimbCount > 0) && (quotientLimbs[quotientLimbCount - 1] == 0)) {
                                --quotientLimbCount;
                            }

                            if (quotientLimbCount == 0) {
                                free(quotientLimbs);
                            } else {
                                result.quotientLimbs = quotientLimbs;
                                result.quotientLimbCapacity = inDividendCount;
                                result.quotientLimbCount = quotientLimbCount;
                            }
                        }

                        if (needRemainder && (remainder != 0)) {
                            result.remainderLimbs = (u32*) malloc(sizeof(u32));
                            MACRO_ENFORCE(result.remainderLimbs);
                            result.remainderLimbs[0] = (u32) remainder;
                            result.remainderLimbCapacity = 1;
                            result.remainderLimbCount = 1;
                        }

                        return result;
                    }

                    u32 normalizeShift = 0;
                    u32 topProbe = inDivisor[inDivisorCount - 1];
                    while ((topProbe & LIMB_TOP_BIT) == 0) {
                        topProbe <<= 1;
                        ++normalizeShift;
                    }

                    const u64 normalizedDividendCapacity64 = ((u64) inDividendCount) + 1ULL;
                    MACRO_ENFORCE(normalizedDividendCapacity64 <= MAXIMUM_USABLE_LIMB_COUNT);
                    const u32 normalizedDividendCapacity = (u32) normalizedDividendCapacity64;
                    const u32 quotientLimbLimit = inDividendCount - inDivisorCount + 1;

                    u32* const normalizedDivisorLimbs = (u32*) malloc(((usize) inDivisorCount) * sizeof(u32));
                    MACRO_ENFORCE(normalizedDivisorLimbs);
                    u32* const normalizedDividendLimbs = (u32*) malloc(((usize) normalizedDividendCapacity) * sizeof(u32));
                    MACRO_ENFORCE(normalizedDividendLimbs);
                    u32* quotientLimbs = nullptr;
                    if (needQuotient) {
                        quotientLimbs = (u32*) malloc(((usize) quotientLimbLimit) * sizeof(u32));
                        MACRO_ENFORCE(quotientLimbs);
                    }

                    u32 shiftCarry = 0;
                    for (u32 i = 0; i < inDivisorCount; ++i) {
                        const u64 shifted = ((((u64) inDivisor[i]) << normalizeShift) | ((u64) shiftCarry));
                        normalizedDivisorLimbs[i] = (u32) shifted;
                        shiftCarry = (u32) (shifted >> LIMB_BIT_COUNT);
                    }

                    shiftCarry = 0;
                    for (u32 i = 0; i < inDividendCount; ++i) {
                        const u64 shifted = ((((u64) inDividend[i]) << normalizeShift) | ((u64) shiftCarry));
                        normalizedDividendLimbs[i] = (u32) shifted;
                        shiftCarry = (u32) (shifted >> LIMB_BIT_COUNT);
                    }
                    normalizedDividendLimbs[inDividendCount] = shiftCarry;

                    const u64 divisorTopLimb = (u64) normalizedDivisorLimbs[inDivisorCount - 1];
                    for (u32 step = 0; step < quotientLimbLimit; ++step) {
                        const u32 j = (inDividendCount - inDivisorCount) - step;
                        const u64 dividendWindow = (((u64) normalizedDividendLimbs[j + inDivisorCount]) << LIMB_BIT_COUNT) | ((u64) normalizedDividendLimbs[j + inDivisorCount - 1]);
                        u64 quotientGuess = dividendWindow / divisorTopLimb;
                        u64 remainderGuess = dividendWindow % divisorTopLimb;
                        while (true) {
                            if ((quotientGuess < LIMB_BASE) && ((((u64) normalizedDivisorLimbs[inDivisorCount - 2]) * quotientGuess) <= ((remainderGuess << LIMB_BIT_COUNT) + ((u64) normalizedDividendLimbs[j + inDivisorCount - 2])))) {
                                break;
                            }

                            --quotientGuess;
                            remainderGuess += divisorTopLimb;
                            if (remainderGuess >= LIMB_BASE) {
                                break;
                            }
                        }

                        u32 multiplyCarry = 0;
                        u32 subtractBorrow = 0;
                        for (u32 i = 0; i < inDivisorCount; ++i) {
                            const u64 product = (((u64) quotientGuess) * ((u64) normalizedDivisorLimbs[i])) + ((u64) multiplyCarry);
                            const u32 productLow = (u32) product;
                            multiplyCarry = (u32) (product >> LIMB_BIT_COUNT);

                            const u64 minuend = (u64) normalizedDividendLimbs[j + i];
                            const u64 subtrahend = ((u64) productLow) + ((u64) subtractBorrow);
                            if (minuend >= subtrahend) {
                                normalizedDividendLimbs[j + i] = (u32) (minuend - subtrahend);
                                subtractBorrow = 0;
                            } else {
                                normalizedDividendLimbs[j + i] = (u32) ((minuend + LIMB_BASE) - subtrahend);
                                subtractBorrow = 1;
                            }
                        }

                        const u64 topMinuend = (u64) normalizedDividendLimbs[j + inDivisorCount];
                        const u64 topSubtrahend = ((u64) multiplyCarry) + ((u64) subtractBorrow);
                        if (topMinuend < topSubtrahend) {
                            --quotientGuess;
                            normalizedDividendLimbs[j + inDivisorCount] = (u32) ((topMinuend + LIMB_BASE) - topSubtrahend);

                            u32 addCarry = 0;
                            for (u32 i = 0; i < inDivisorCount; ++i) {
                                const u64 sum = (((u64) normalizedDividendLimbs[j + i]) + ((u64) normalizedDivisorLimbs[i])) + ((u64) addCarry);
                                normalizedDividendLimbs[j + i] = (u32) sum;
                                addCarry = (u32) (sum >> LIMB_BIT_COUNT);
                            }
                            normalizedDividendLimbs[j + inDivisorCount] = (u32) (((u64) normalizedDividendLimbs[j + inDivisorCount]) + ((u64) addCarry));
                        } else {
                            normalizedDividendLimbs[j + inDivisorCount] = (u32) (topMinuend - topSubtrahend);
                        }

                        if (needQuotient) {
                            quotientLimbs[j] = (u32) quotientGuess;
                        }
                    }

                    if (needQuotient) {
                        u32 quotientLimbCount = quotientLimbLimit;
                        while ((quotientLimbCount > 0) && (quotientLimbs[quotientLimbCount - 1] == 0)) {
                            --quotientLimbCount;
                        }

                        if (quotientLimbCount == 0) {
                            free(quotientLimbs);
                        } else {
                            result.quotientLimbs = quotientLimbs;
                            result.quotientLimbCapacity = quotientLimbLimit;
                            result.quotientLimbCount = quotientLimbCount;
                        }
                    }

                    if (needRemainder) {
                        if (normalizeShift != 0) {
                            u32 denormalizeCarry = 0;
                            for (u32 i = inDivisorCount; i > 0; --i) {
                                const u32 index = i - 1;
                                const u32 limb = normalizedDividendLimbs[index];
                                normalizedDividendLimbs[index] = (u32) ((limb >> normalizeShift) | denormalizeCarry);
                                denormalizeCarry = (u32) (limb << (LIMB_BIT_COUNT - normalizeShift));
                            }
                        }

                        u32 remainderLimbCount = inDivisorCount;
                        while ((remainderLimbCount > 0) && (normalizedDividendLimbs[remainderLimbCount - 1] == 0)) {
                            --remainderLimbCount;
                        }

                        if (remainderLimbCount == 0) {
                            free(normalizedDividendLimbs);
                        } else {
                            result.remainderLimbs = normalizedDividendLimbs;
                            result.remainderLimbCapacity = normalizedDividendCapacity;
                            result.remainderLimbCount = remainderLimbCount;
                        }
                    } else {
                        free(normalizedDividendLimbs);
                    }

                    free(normalizedDivisorLimbs);
                    return result;
                }
            }
        }
    }


    auto BigInt_construct(struct BigInt* const inSelf) -> void {
        MACRO_ENFORCE(inSelf);
        MACRO_ENFORCE(!inSelf->valid);

        inSelf->sign = 0;
        inSelf->limbCount = 0;
        inSelf->limbCapacity = 0;
        inSelf->limbs = nullptr;
        inSelf->valid = true;
    }
    auto BigInt_destruct(struct BigInt* const inSelf) -> void {
        MACRO_ENFORCE(inSelf);
        MACRO_ENFORCE(inSelf->valid);

        free(inSelf->limbs);

        inSelf->limbs = nullptr;
        inSelf->limbCapacity = 0;
        inSelf->limbCount = 0;
        inSelf->sign = 0;
        inSelf->valid = false;
    }
    auto BigInt_copy(const struct BigInt* const inSelf) -> struct BigInt {
        MACRO_ENFORCE(inSelf);
        MACRO_ENFORCE(inSelf->valid);

        struct BigInt result;
        result.valid = true;
        result.sign = inSelf->sign;
        result.limbCount = inSelf->limbCount;
        result.limbCapacity = inSelf->limbCount;
        result.limbs = nullptr;

        if (inSelf->limbCount > 0) {
            MACRO_ENFORCE(((u64) inSelf->limbCount) <= Internal::MAXIMUM_USABLE_LIMB_COUNT);

            result.limbs = (u32*) malloc(((usize) inSelf->limbCount) * sizeof(u32));
            MACRO_ENFORCE(result.limbs);

            memcpy(result.limbs, inSelf->limbs, ((usize) inSelf->limbCount) * sizeof(u32));
        }

        return result;
    }
    auto BigInt_move(struct BigInt* const inSelf) -> struct BigInt {
        MACRO_ENFORCE(inSelf);
        MACRO_ENFORCE(inSelf->valid);

        struct BigInt result;
        result.valid = true;
        result.sign = inSelf->sign;
        result.limbCount = inSelf->limbCount;
        result.limbCapacity = inSelf->limbCapacity;
        result.limbs = inSelf->limbs;

        inSelf->sign = 0;
        inSelf->limbCount = 0;
        inSelf->limbCapacity = 0;
        inSelf->limbs = nullptr;

        return result;
    }


    auto BigInt_setu64(struct BigInt* const inSelf, const u64 inValue) -> void {
        MACRO_ENFORCE(inSelf);
        MACRO_ENFORCE(inSelf->valid);

        Internal::assignSmallMagnitude(inSelf, inValue, 1);
    }
    auto BigInt_seti64(struct BigInt* const inSelf, const i64 inValue) -> void {
        MACRO_ENFORCE(inSelf);
        MACRO_ENFORCE(inSelf->valid);

        u64 magnitude = 0;
        i32 sign = 1;
        if (inValue < 0) {
            magnitude = ((u64) (-(inValue + 1))) + 1ULL;
            sign = -1;
        } else {
            magnitude = (u64) inValue;
        }

        Internal::assignSmallMagnitude(inSelf, magnitude, sign);
    }
    auto BigInt_tou64(const struct BigInt* const inSelf, u64* const outValue) -> bool {
        MACRO_ENFORCE(inSelf);
        MACRO_ENFORCE(inSelf->valid);
        MACRO_ENFORCE(outValue);

        if (inSelf->sign < 0) {
            return false;
        }

        if (inSelf->limbCount > 2) {
            return false;
        }

        u64 value = 0;
        if (inSelf->limbCount >= 1) {
            value = (u64) inSelf->limbs[0];
        }
        if (inSelf->limbCount == 2) {
            value |= (((u64) inSelf->limbs[1]) << Internal::LIMB_BIT_COUNT);
        }

        *outValue = value;
        return true;
    }
    auto BigInt_toi64(const struct BigInt* const inSelf, i64* const outValue) -> bool {
        MACRO_ENFORCE(inSelf);
        MACRO_ENFORCE(inSelf->valid);
        MACRO_ENFORCE(outValue);

        if (inSelf->limbCount > 2) {
            return false;
        }

        u64 magnitude = 0;
        if (inSelf->limbCount >= 1) {
            magnitude = (u64) inSelf->limbs[0];
        }
        if (inSelf->limbCount == 2) {
            magnitude |= (((u64) inSelf->limbs[1]) << Internal::LIMB_BIT_COUNT);
        }

        if (inSelf->sign >= 0) {
            if (magnitude > (u64) INT64_MAX) {
                return false;
            }

            *outValue = (i64) magnitude;
            return true;
        }

        if (magnitude > ((u64) INT64_MAX) + 1ULL) {
            return false;
        }
        if (magnitude == ((u64) INT64_MAX) + 1ULL) {
            *outValue = INT64_MIN;
            return true;
        }

        *outValue = -((i64) magnitude);
        return true;
    }

    auto BigInt_setstr(struct BigInt* const inSelf, const char* const inText, const u32 inRadix) -> bool {
        MACRO_ENFORCE(inSelf);
        MACRO_ENFORCE(inSelf->valid);
        MACRO_ENFORCE(inText);

        if ((inRadix < 2) || (inRadix > 36)) {
            return false;
        }

        const char* textCursor = inText;
        i32 parsedSign = 1;
        if (*textCursor == '-') {
            parsedSign = -1;
            ++textCursor;
        }
        if (*textCursor == '\0') {
            return false;
        }

        while (*textCursor != '\0') {
            const i32 digitValue = Internal::parseDigit(*textCursor);
            if ((digitValue < 0) || (((u32) digitValue) >= inRadix)) {
                return false;
            }

            ++textCursor;
        }

        inSelf->sign = 0;
        inSelf->limbCount = 0;

        textCursor = inText;
        if (*textCursor == '-') {
            ++textCursor;
        }
        while (*textCursor != '\0') {
            const u32 columnValue = (u32) Internal::parseDigit(*textCursor);
            if ((inSelf->limbCount == 0) && (columnValue == 0)) {
                ++textCursor;
                continue;
            }

            const u32 currentLimbCount = inSelf->limbCount;
            u32 carry = columnValue;
            for (u32 i = 0; i < currentLimbCount; ++i) {
                const u64 productColumn = (((u64) inSelf->limbs[i]) * ((u64) inRadix)) + ((u64) carry);
                inSelf->limbs[i] = (u32) productColumn;
                carry = (u32) (productColumn >> Internal::LIMB_BIT_COUNT);
            }

            if (carry != 0) {
                const u64 requiredLimbCount64 = ((u64) currentLimbCount) + 1ULL;
                Internal::ensureLimbCapacity(inSelf, requiredLimbCount64);

                inSelf->limbs[currentLimbCount] = carry;
                inSelf->limbCount = (u32) requiredLimbCount64;
            }

            ++textCursor;
        }

        if (inSelf->limbCount == 0) {
            inSelf->sign = 0;
        } else {
            inSelf->sign = parsedSign;
        }

        return true;
    }
    auto BigInt_getstr(const struct BigInt* const inSelf, char* const outBuffer, const u32 inCapacity, const u32 inRadix) -> bool {
        MACRO_ENFORCE(inSelf);
        MACRO_ENFORCE(inSelf->valid);
        MACRO_ENFORCE(outBuffer);

        if ((inRadix < 2) || (inRadix > 36)) {
            return false;
        }

        if (inSelf->sign == 0) {
            if (inCapacity < 2) {
                return false;
            }

            outBuffer[0] = '0';
            outBuffer[1] = '\0';
            return true;
        }

        MACRO_ENFORCE(((u64) inSelf->limbCount) <= Internal::MAXIMUM_USABLE_LIMB_COUNT);

        u32* const magnitudeCopy = (u32*) malloc(((usize) inSelf->limbCount) * sizeof(u32));
        MACRO_ENFORCE(magnitudeCopy);
        memcpy(magnitudeCopy, inSelf->limbs, ((usize) inSelf->limbCount) * sizeof(u32));

        const u64 bitLen = BigInt_bitlen(inSelf);

        u32 radixFloorBits = 0;
        u32 radixProbe = inRadix;
        while (radixProbe != 0) {
            radixProbe >>= 1;
            ++radixFloorBits;
        }
        --radixFloorBits;

        const u64 digitMaxLen = (bitLen / ((u64) radixFloorBits)) + 1ULL;
        const u64 digitCapacity64 = (digitMaxLen > Internal::MAXIMUM_STRING_LEN) ? Internal::MAXIMUM_STRING_LEN : digitMaxLen;
        const u32 digitCapacity = (u32) digitCapacity64;

        char* const reversedDigits = (char*) malloc((usize) digitCapacity);
        MACRO_ENFORCE(reversedDigits);

        u32 remainingLimbCount = inSelf->limbCount;
        u32 digitCount = 0;
        while (remainingLimbCount > 0) {
            if (digitCount >= digitCapacity) {
                free(reversedDigits);
                free(magnitudeCopy);
                return false;
            }

            const u32 radixRemainder = Internal::divideByRadix(magnitudeCopy, &remainingLimbCount, inRadix);
            reversedDigits[digitCount] = (radixRemainder < 10U) ? ((char) ('0' + radixRemainder)) : ((char) ('a' + (radixRemainder - 10U)));
            ++digitCount;
        }

        const u64 totalLen = ((u64) digitCount) + ((inSelf->sign) < 0 ? 1ULL : 0ULL);
        if ((totalLen > Internal::MAXIMUM_STRING_LEN) || (((u64) inCapacity) < totalLen + 1ULL)) {
            free(reversedDigits);
            free(magnitudeCopy);
            return false;
        }

        u64 writeIndex = totalLen;
        outBuffer[writeIndex] = '\0';
        for (u32 i = 0; i < digitCount; ++i) {
            --writeIndex;
            outBuffer[writeIndex] = reversedDigits[i];
        }

        if (inSelf->sign < 0) {
            --writeIndex;
            outBuffer[writeIndex] = '-';
        }

        MACRO_ENFORCE(writeIndex == 0);

        free(reversedDigits);
        free(magnitudeCopy);
        return true;
    }
    auto BigInt_getstrlen(const struct BigInt* const inSelf, const u32 inRadix, u32* const outLen) -> bool {
        MACRO_ENFORCE(inSelf);
        MACRO_ENFORCE(inSelf->valid);
        MACRO_ENFORCE(outLen);

        if ((inRadix < 2) || (inRadix > 36)) {
            return false;
        }

        if (inSelf->sign == 0) {
            *outLen = 1;
            return true;
        }

        const u64 digitCount = Internal::countRadixDigits(inSelf, inRadix);
        const u64 totalLen = digitCount + ((inSelf->sign < 0) ? 1ULL : 0ULL);
        if (totalLen > Internal::MAXIMUM_STRING_LEN) {
            return false;
        }

        *outLen = (u32) totalLen;
        return true;
    }

    auto BigInt_getSign(const struct BigInt* const inSelf) -> i32 {
        MACRO_ENFORCE(inSelf);
        MACRO_ENFORCE(inSelf->valid);

        return inSelf->sign;
    }
    auto BigInt_isZero(const struct BigInt* const inSelf) -> bool {
        MACRO_ENFORCE(inSelf);
        MACRO_ENFORCE(inSelf->valid);

        return inSelf->sign == 0;
    }
    auto BigInt_bitlen(const struct BigInt* const inSelf) -> u64 {
        MACRO_ENFORCE(inSelf);
        MACRO_ENFORCE(inSelf->valid);

        if (inSelf->limbCount == 0) {
            return 0;
        }

        const u32 topLimb = inSelf->limbs[inSelf->limbCount - 1];
        u32 topBitCount = 0;
        u32 probe = topLimb;
        while (probe != 0) {
            probe >>= 1;
            ++topBitCount;
        }

        return (((u64) (inSelf->limbCount - 1)) * ((u64) Internal::LIMB_BIT_COUNT)) + ((u64) topBitCount);
    }

    auto BigInt_compare(const struct BigInt* const inSelf, const struct BigInt* const inOther) -> i32 {
        MACRO_ENFORCE(inSelf);
        MACRO_ENFORCE(inSelf->valid);
        MACRO_ENFORCE(inOther);
        MACRO_ENFORCE(inOther->valid);

        if (inSelf->sign != inOther->sign) {
            return (inSelf->sign < inOther->sign) ? -1 : 1;
        }

        if (inSelf->sign == 0) {
            return 0;
        }

        const i32 magnitudeOrder = Internal::compareMagnitude(inSelf, inOther);
        if (inSelf->sign > 0) {
            return magnitudeOrder;
        }

        return -magnitudeOrder;
    }

    auto BigInt_neg(struct BigInt* const inSelf) -> void {
        MACRO_ENFORCE(inSelf);
        MACRO_ENFORCE(inSelf->valid);

        inSelf->sign = -(inSelf->sign);
    }
    auto BigInt_abs(struct BigInt* const inSelf) -> void {
        MACRO_ENFORCE(inSelf);
        MACRO_ENFORCE(inSelf->valid);

        if (inSelf->sign < 0) {
            inSelf->sign = 1;
        }
    }

    auto BigInt_add(struct BigInt* const inSelf, const struct BigInt* const inOther) -> void {
        MACRO_ENFORCE(inSelf);
        MACRO_ENFORCE(inSelf->valid);
        MACRO_ENFORCE(inOther);
        MACRO_ENFORCE(inOther->valid);

        if (inOther->sign == 0) {
            return;
        }

        if (inSelf->sign == 0) {
            const u32 requiredLimbCount = inOther->limbCount;
            Internal::ensureLimbCapacity(inSelf, (u64) requiredLimbCount);

            memcpy(inSelf->limbs, inOther->limbs, ((usize) requiredLimbCount) * sizeof(u32));
            inSelf->limbCount = requiredLimbCount;
            inSelf->sign = inOther->sign;
            return;
        }

        if ((inSelf->sign > 0) == (inOther->sign > 0)) {
            Internal::addMagnitude(inSelf, inOther);
            return;
        }

        const i32 magnitudeOrder = Internal::compareMagnitude(inSelf, inOther);
        if (magnitudeOrder == 0) {
            inSelf->sign = 0;
            inSelf->limbCount = 0;
            return;
        }

        if (magnitudeOrder > 0) {
            Internal::subtractMagnitudeFromSelf(inSelf, inOther);
            return;
        }

        Internal::subtractMagnitudeFromOther(inSelf, inOther);
        inSelf->sign = inOther->sign;
    }
    auto BigInt_sub(struct BigInt* const inSelf, const struct BigInt* const inOther) -> void {
        MACRO_ENFORCE(inSelf);
        MACRO_ENFORCE(inSelf->valid);
        MACRO_ENFORCE(inOther);
        MACRO_ENFORCE(inOther->valid);

        if (inOther->sign == 0) {
            return;
        }

        if (inSelf->sign == 0) {
            const u32 requiredLimbCount = inOther->limbCount;
            Internal::ensureLimbCapacity(inSelf, (u64) requiredLimbCount);

            memcpy(inSelf->limbs, inOther->limbs, ((usize) requiredLimbCount) * sizeof(u32));
            inSelf->limbCount = requiredLimbCount;
            inSelf->sign = -(inOther->sign);
            return;
        }

        if ((inSelf->sign > 0) != (inOther->sign > 0)) {
            Internal::addMagnitude(inSelf, inOther);
            return;
        }

        const i32 magnitudeOrder = Internal::compareMagnitude(inSelf, inOther);
        if (magnitudeOrder == 0) {
            inSelf->sign = 0;
            inSelf->limbCount = 0;
            return;
        }

        if (magnitudeOrder > 0) {
            Internal::subtractMagnitudeFromSelf(inSelf, inOther);
            return;
        }

        Internal::subtractMagnitudeFromOther(inSelf, inOther);
        inSelf->sign = -(inOther->sign);
    }
    auto BigInt_mul(struct BigInt* const inSelf, const struct BigInt* const inOther) -> void {
        MACRO_ENFORCE(inSelf);
        MACRO_ENFORCE(inSelf->valid);
        MACRO_ENFORCE(inOther);
        MACRO_ENFORCE(inOther->valid);

        if ((inSelf->sign == 0) || (inOther->sign == 0)) {
            inSelf->sign = 0;
            inSelf->limbCount = 0;
            return;
        }

        const u32 selfLimbCount = inSelf->limbCount;
        const u32 otherLimbCount = inOther->limbCount;
        const u64 productLimbCount64 = ((u64) selfLimbCount) + ((u64) otherLimbCount);
        MACRO_ENFORCE(productLimbCount64 <= Internal::MAXIMUM_USABLE_LIMB_COUNT);
        const u32 productLimbCount = (u32) productLimbCount64;

        u32* const productLimbs = (u32*) calloc((usize) productLimbCount, sizeof(u32));
        MACRO_ENFORCE(productLimbs);

        for (u32 i = 0; i < selfLimbCount; ++i) {
            const u32 selfLimb = inSelf->limbs[i];
            u64 carry = 0;
            for (u32 j = 0; j < otherLimbCount; ++j) {
                const u32 otherLimb = inOther->limbs[j];
                const u64 productColumn = (((u64) selfLimb) * ((u64) otherLimb)) + ((u64) productLimbs[i + j]) + carry;
                productLimbs[i + j] = (u32) productColumn;
                carry = productColumn >> Internal::LIMB_BIT_COUNT;
            }
            productLimbs[i + otherLimbCount] = (u32) carry;
        }

        u32 resultLimbCount = productLimbCount;
        while ((resultLimbCount > 0) && (productLimbs[resultLimbCount - 1] == 0)) {
            --resultLimbCount;
        }

        const i32 resultSign = inSelf->sign * inOther->sign;

        Internal::adoptMagnitude(
            inSelf,
            productLimbs, productLimbCount, resultLimbCount,
            resultSign
        );
    }
    auto BigInt_div(struct BigInt* const inSelf, const struct BigInt* const inDivisor) -> void {
        MACRO_ENFORCE(inSelf);
        MACRO_ENFORCE(inSelf->valid);
        MACRO_ENFORCE(inDivisor);
        MACRO_ENFORCE(inDivisor->valid);
        MACRO_ENFORCE(inDivisor->sign != 0);

        const i32 dividendSign = inSelf->sign;
        const i32 divisorSign = inDivisor->sign;

        if (dividendSign == 0) {
            return;
        }

        const struct Internal::DivideResult division = Internal::divideMagnitude(
            inSelf->limbs, inSelf->limbCount,
            inDivisor->limbs, inDivisor->limbCount,
            Internal::DivisionOutput::QUOTIENT_ONLY
        );

        free(division.remainderLimbs);
        Internal::adoptMagnitude(
            inSelf,
            division.quotientLimbs, division.quotientLimbCapacity, division.quotientLimbCount,
            dividendSign * divisorSign
        );
    }
    auto BigInt_mod(struct BigInt* const inSelf, const struct BigInt* const inDivisor) -> void {
        MACRO_ENFORCE(inSelf);
        MACRO_ENFORCE(inSelf->valid);
        MACRO_ENFORCE(inDivisor);
        MACRO_ENFORCE(inDivisor->valid);
        MACRO_ENFORCE(inDivisor->sign != 0);

        const i32 dividendSign = inSelf->sign;

        if (dividendSign == 0) {
            return;
        }

        const struct Internal::DivideResult division = Internal::divideMagnitude(
            inSelf->limbs, inSelf->limbCount,
            inDivisor->limbs, inDivisor->limbCount,
            Internal::DivisionOutput::REMAINDER_ONLY
        );

        free(division.quotientLimbs);
        Internal::adoptMagnitude(
            inSelf,
            division.remainderLimbs, division.remainderLimbCapacity, division.remainderLimbCount,
            dividendSign
        );
    }
    auto BigInt_divmod(struct BigInt* const inSelf, struct BigInt* const outRemainder, const struct BigInt* const inDivisor) -> void {
        MACRO_ENFORCE(inSelf);
        MACRO_ENFORCE(inSelf->valid);
        MACRO_ENFORCE(outRemainder);
        MACRO_ENFORCE(outRemainder->valid);
        MACRO_ENFORCE(inDivisor);
        MACRO_ENFORCE(inDivisor->valid);
        MACRO_ENFORCE(inDivisor->sign != 0);
        MACRO_ENFORCE(outRemainder != inSelf);
        MACRO_ENFORCE(outRemainder != inDivisor);

        const i32 dividendSign = inSelf->sign;
        const i32 divisorSign = inDivisor->sign;

        if (dividendSign == 0) {
            inSelf->sign = 0;
            inSelf->limbCount = 0;
            outRemainder->sign = 0;
            outRemainder->limbCount = 0;
            return;
        }

        const struct Internal::DivideResult division = Internal::divideMagnitude(
            inSelf->limbs, inSelf->limbCount,
            inDivisor->limbs, inDivisor->limbCount,
            Internal::DivisionOutput::QUOTIENT_AND_REMAINDER
        );

        Internal::adoptMagnitude(
            inSelf,
            division.quotientLimbs, division.quotientLimbCapacity, division.quotientLimbCount,
            dividendSign * divisorSign
        );
        Internal::adoptMagnitude(
            outRemainder,
            division.remainderLimbs, division.remainderLimbCapacity, division.remainderLimbCount,
            dividendSign
        );
    }

    auto BigInt_shl(struct BigInt* const inSelf, const u32 inBits) -> bool {
        MACRO_ENFORCE(inSelf);
        MACRO_ENFORCE(inSelf->valid);

        if ((inBits == 0) || (inSelf->sign == 0)) {
            return true;
        }

        const u32 previousLimbCount = inSelf->limbCount;
        const u32 limbShift = inBits / Internal::LIMB_BIT_COUNT;
        const u32 bitShift = inBits % Internal::LIMB_BIT_COUNT;

        const u64 baseLimbCount = ((u64) previousLimbCount) + ((u64) limbShift);
        if (baseLimbCount > Internal::MAXIMUM_LIMB_COUNT) {
            return false;
        }

        bool topCarryPresent = false;
        if (bitShift != 0) {
            topCarryPresent = (inSelf->limbs[previousLimbCount - 1] >> (Internal::LIMB_BIT_COUNT - bitShift)) != 0;
        }

        const u64 resultLimbCount64 = baseLimbCount + (topCarryPresent ? 1ULL : 0ULL);
        if (resultLimbCount64 > Internal::MAXIMUM_LIMB_COUNT) {
            return false;
        }

        if (resultLimbCount64 > ((u64) inSelf->limbCapacity)) {
            Internal::ensureLimbCapacity(inSelf, resultLimbCount64);
        }

        const u32 resultLimbCount = (u32) resultLimbCount64;
        for (u32 i = resultLimbCount; i > 0; --i) {
            const u32 destIndex = i - 1;
            u32 value = 0;
            if (destIndex >= limbShift) {
                const u32 sourceIndex = destIndex - limbShift;
                if (sourceIndex < previousLimbCount) {
                    value = inSelf->limbs[sourceIndex] << bitShift;
                }
                if ((bitShift != 0) && (sourceIndex > 0) && ((sourceIndex - 1) < previousLimbCount)) {
                    value |= inSelf->limbs[sourceIndex - 1] >> (Internal::LIMB_BIT_COUNT - bitShift);
                }
            }
            inSelf->limbs[destIndex] = value;
        }

        inSelf->limbCount = resultLimbCount;
        return true;
    }
    auto BigInt_shr(struct BigInt* const inSelf, const u32 inBits) -> void {
        MACRO_ENFORCE(inSelf);
        MACRO_ENFORCE(inSelf->valid);

        if ((inBits == 0) || (inSelf->sign == 0)) {
            return;
        }

        const u32 previousLimbCount = inSelf->limbCount;
        const u32 limbShift = inBits / Internal::LIMB_BIT_COUNT;
        const u32 bitShift = inBits % Internal::LIMB_BIT_COUNT;

        if (inSelf->sign > 0) {
            if (limbShift >= previousLimbCount) {
                inSelf->sign = 0;
                inSelf->limbCount = 0;
                return;
            }

            const u32 resultLimbCount = previousLimbCount - limbShift;
            if (bitShift == 0) {
                for (u32 i = 0; i < resultLimbCount; ++i) {
                    inSelf->limbs[i] = inSelf->limbs[i + limbShift];
                }
            } else {
                for (u32 i = 0; i < resultLimbCount; ++i) {
                    const u32 lowerPart = inSelf->limbs[i + limbShift] >> bitShift;
                    const u32 upperPart = ((i + limbShift + 1) < previousLimbCount) ? (inSelf->limbs[i + limbShift + 1] << (Internal::LIMB_BIT_COUNT - bitShift)) : 0;
                    inSelf->limbs[i] = lowerPart | upperPart;
                }
            }

            u32 trimmedCount = resultLimbCount;
            while ((trimmedCount > 0) && (inSelf->limbs[trimmedCount - 1] == 0)) {
                --trimmedCount;
            }

            inSelf->limbCount = trimmedCount;
            if (trimmedCount == 0) {
                inSelf->sign = 0;
            }
            return;
        }

        bool shiftedOutNonZero = false;
        if (limbShift >= previousLimbCount) {
            shiftedOutNonZero = true;
        } else {
            for (u32 i = 0; i < limbShift; ++i) {
                if (inSelf->limbs[i] != 0) {
                    shiftedOutNonZero = true;
                    break;
                }
            }
            if (bitShift != 0) {
                const u32 lowMask = (1U << bitShift) - 1U;
                if ((inSelf->limbs[limbShift] & lowMask) != 0) {
                    shiftedOutNonZero = true;
                }
            }
        }

        u32 resultLimbCount = 0;
        if (limbShift < previousLimbCount) {
            resultLimbCount = previousLimbCount - limbShift;
            if (bitShift == 0) {
                for (u32 i = 0; i < resultLimbCount; ++i) {
                    inSelf->limbs[i] = inSelf->limbs[i + limbShift];
                }
            } else {
                for (u32 i = 0; i < resultLimbCount; ++i) {
                    const u32 lowerPart = inSelf->limbs[i + limbShift] >> bitShift;
                    const u32 upperPart = ((i + limbShift + 1) < previousLimbCount) ? (inSelf->limbs[i + limbShift + 1] << (Internal::LIMB_BIT_COUNT - bitShift)) : 0;
                    inSelf->limbs[i] = lowerPart | upperPart;
                }
            }
        }

        while ((resultLimbCount > 0) && (inSelf->limbs[resultLimbCount - 1] == 0)) {
            --resultLimbCount;
        }

        if (shiftedOutNonZero) {
            Internal::ensureLimbCapacity(inSelf, ((u64) resultLimbCount) + 1ULL);

            u64 addValue = 1;
            u32 addIndex = 0;
            while (addValue != 0) {
                if (addIndex >= resultLimbCount) {
                    inSelf->limbs[addIndex] = (u32) addValue;
                    ++resultLimbCount;
                    break;
                }

                const u64 sum = ((u64) inSelf->limbs[addIndex]) + addValue;
                inSelf->limbs[addIndex] = (u32) sum;
                addValue = sum >> Internal::LIMB_BIT_COUNT;
                ++addIndex;
            }
        }

        inSelf->limbCount = resultLimbCount;
    }

    auto BigInt_and(struct BigInt* const inSelf, const struct BigInt* const inOther) -> void {
        MACRO_ENFORCE(inSelf);
        MACRO_ENFORCE(inSelf->valid);
        MACRO_ENFORCE(inOther);
        MACRO_ENFORCE(inOther->valid);

        Internal::applyBinaryBitwise(inSelf, inOther, Internal::BitwiseOperation::AND);
    }
    auto BigInt_or(struct BigInt* const inSelf, const struct BigInt* const inOther) -> void {
        MACRO_ENFORCE(inSelf);
        MACRO_ENFORCE(inSelf->valid);
        MACRO_ENFORCE(inOther);
        MACRO_ENFORCE(inOther->valid);

        Internal::applyBinaryBitwise(inSelf, inOther, Internal::BitwiseOperation::OR);
    }
    auto BigInt_xor(struct BigInt* const inSelf, const struct BigInt* const inOther) -> void {
        MACRO_ENFORCE(inSelf);
        MACRO_ENFORCE(inSelf->valid);
        MACRO_ENFORCE(inOther);
        MACRO_ENFORCE(inOther->valid);

        Internal::applyBinaryBitwise(inSelf, inOther, Internal::BitwiseOperation::XOR);
    }
    auto BigInt_not(struct BigInt* const inSelf) -> void {
        MACRO_ENFORCE(inSelf);
        MACRO_ENFORCE(inSelf->valid);

        const u32 selfLimbCount = inSelf->limbCount;
        const u64 twosLimbCount64 = ((u64) selfLimbCount) + 1ULL;
        MACRO_ENFORCE(twosLimbCount64 <= Internal::MAXIMUM_USABLE_LIMB_COUNT);
        const u32 twosLimbCount = (u32) twosLimbCount64;

        u32* const selfTwos = (u32*) malloc(((usize) twosLimbCount) * sizeof(u32));
        MACRO_ENFORCE(selfTwos);

        Internal::convertToTwosComplement(inSelf, selfTwos, twosLimbCount);
        for (u32 i = 0; i < twosLimbCount; ++i) {
            selfTwos[i] = ~selfTwos[i];
        }

        Internal::adoptTwosComplement(inSelf, selfTwos, twosLimbCount);
    }

    auto BigInt_getBit(const struct BigInt* const inSelf, const u64 inIndex) -> bool {
        MACRO_ENFORCE(inSelf);
        MACRO_ENFORCE(inSelf->valid);

        const u64 targetLimbIndex = inIndex / ((u64) Internal::LIMB_BIT_COUNT);
        const u32 targetBitIndex = (u32) (inIndex % ((u64) Internal::LIMB_BIT_COUNT));

        if (inSelf->sign >= 0) {
            if (targetLimbIndex >= ((u64) inSelf->limbCount)) {
                return false;
            }

            return ((inSelf->limbs[(u32) targetLimbIndex] >> targetBitIndex) & 1U) != 0;
        }

        if (targetLimbIndex >= ((u64) inSelf->limbCount)) {
            return true;
        }

        u32 borrowInto = 1;
        for (u32 i = 0; i < (u32) targetLimbIndex; ++i) {
            if (inSelf->limbs[i] != 0) {
                borrowInto = 0;
                break;
            }
        }

        const u32 invertedLimb = ~inSelf->limbs[(u32) targetLimbIndex];
        const u32 targetLimb = invertedLimb + borrowInto;

        return ((targetLimb >> targetBitIndex) & 1U) != 0;
    }
    auto BigInt_setBit(struct BigInt* const inSelf, const u64 inIndex) -> void {
        MACRO_ENFORCE(inSelf);
        MACRO_ENFORCE(inSelf->valid);

        if (BigInt_getBit(inSelf, inIndex)) {
            return;
        }

        const u64 targetLimbIndex64 = inIndex / ((u64) Internal::LIMB_BIT_COUNT);
        const u32 targetBitIndex = (u32) (inIndex % ((u64) Internal::LIMB_BIT_COUNT));

        if (inSelf->sign >= 0) {
            Internal::extendZeroedLimbs(inSelf, targetLimbIndex64 + 1ULL);

            inSelf->limbs[(u32) targetLimbIndex64] |= (1U << targetBitIndex);
            inSelf->sign = 1;
            return;
        }

        const u32 targetLimbIndex = (u32) targetLimbIndex64;
        const u32 targetBitMask = 1U << targetBitIndex;
        if (inSelf->limbs[targetLimbIndex] >= targetBitMask) {
            inSelf->limbs[targetLimbIndex] = inSelf->limbs[targetLimbIndex] - targetBitMask;
        } else {
            inSelf->limbs[targetLimbIndex] = (u32) ((((u64) inSelf->limbs[targetLimbIndex]) + Internal::LIMB_BASE) - ((u64) targetBitMask));

            u32 borrowIndex = targetLimbIndex + 1;
            while (borrowIndex < inSelf->limbCount) {
                if (inSelf->limbs[borrowIndex] > 0) {
                    inSelf->limbs[borrowIndex] = inSelf->limbs[borrowIndex] - 1;
                    break;
                }

                inSelf->limbs[borrowIndex] = Internal::LIMB_ALL_ONES;
                ++borrowIndex;
            }
        }

        u32 resultLimbCount = inSelf->limbCount;
        while ((resultLimbCount > 0) && (inSelf->limbs[resultLimbCount - 1] == 0)) {
            --resultLimbCount;
        }
        inSelf->limbCount = resultLimbCount;
        if (resultLimbCount == 0) {
            inSelf->sign = 0;
        }
    }
    auto BigInt_clearBit(struct BigInt* const inSelf, const u64 inIndex) -> void {
        MACRO_ENFORCE(inSelf);
        MACRO_ENFORCE(inSelf->valid);

        if (!BigInt_getBit(inSelf, inIndex)) {
            return;
        }

        const u64 targetLimbIndex64 = inIndex / ((u64) Internal::LIMB_BIT_COUNT);
        const u32 targetBitIndex = (u32) (inIndex % ((u64) Internal::LIMB_BIT_COUNT));

        if (inSelf->sign > 0) {
            inSelf->limbs[(u32) targetLimbIndex64] &= ~(1U << targetBitIndex);

            u32 resultLimbCount = inSelf->limbCount;
            while ((resultLimbCount > 0) && (inSelf->limbs[resultLimbCount - 1] == 0)) {
                --resultLimbCount;
            }
            inSelf->limbCount = resultLimbCount;
            if (resultLimbCount == 0) {
                inSelf->sign = 0;
            }
            return;
        }

        Internal::extendZeroedLimbs(inSelf, targetLimbIndex64 + 1ULL);

        const u32 targetLimbIndex = (u32) targetLimbIndex64;
        u64 addValue = (u64) (1U << targetBitIndex);
        u32 addIndex = targetLimbIndex;
        while (addValue != 0) {
            if (addIndex >= inSelf->limbCount) {
                Internal::ensureLimbCapacity(inSelf, ((u64) addIndex) + 1ULL);

                inSelf->limbs[addIndex] = (u32) addValue;
                inSelf->limbCount = addIndex + 1;
                break;
            }

            const u64 sum = ((u64) inSelf->limbs[addIndex]) + addValue;
            inSelf->limbs[addIndex] = (u32) sum;
            addValue = sum >> Internal::LIMB_BIT_COUNT;
            ++addIndex;
        }
    }
}