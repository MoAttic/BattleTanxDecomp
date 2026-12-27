#include "include_asm.h"

#include <ultra64.h>
#include "game/sys_80076000.h"
/**
 * Raise an integer to a non negative integer power.
 *
 * @behavior Multiply a result of one by the base once for each step of the exponent and return it. An exponent of
 * zero or less returns one.
 *
 * @param base number to multiply by
 * @param exponent count of multiplications
 * @return base raised to the exponent
 */
inline s32 intPower(s32 base, s32 exponent)
{
    s32 result;
    s32 i;

    result = 1;
    for (i = 0; i < exponent; i++) {
        result *= base;
    }
    return result;
}
char *formatZeroPadded(s32 value, s32 digits, char *out)
{
    char buffer[16];

    formatString(buffer, D_80071560, value + intPower(10, digits));
    formatString(out, D_80071564, buffer + 1);
    return out;
}

