#include <ultra64.h>

#include "sdk/divide.h"

Division64 divideWithRemainder64(s64 numerator, s64 denominator) {
    Division64 result;

    result.quotient = numerator / denominator;
    result.remainder = numerator - denominator * result.quotient;
    if (result.quotient < 0 && result.remainder > 0) {
        result.quotient++;
        result.remainder -= denominator;
    }
    return result;
}
Division32 divideWithRemainder32(s32 numerator, s32 denominator) {
    Division32 result;

    result.quotient = numerator / denominator;
    result.remainder = numerator - denominator * result.quotient;
    if (result.quotient < 0 && result.remainder > 0) {
        result.quotient++;
        result.remainder -= denominator;
    }
    return result;
}
