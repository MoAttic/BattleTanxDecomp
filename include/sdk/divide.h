#ifndef SDK_DIVIDE_H
#define SDK_DIVIDE_H

#include <ultra64.h>

/** The quotient and remainder of a signed 64 bit division. */
typedef struct {
    s64 quotient;
    s64 remainder;
} Division64;

/** The quotient and remainder of a signed 32 bit division. */
typedef struct {
    s32 quotient;
    s32 remainder;
} Division32;

/** Divide and round the quotient so that the remainder is not positive for a negative quotient. */
Division64 divideWithRemainder64(s64 numerator, s64 denominator);
Division32 divideWithRemainder32(s32 numerator, s32 denominator);

#endif
