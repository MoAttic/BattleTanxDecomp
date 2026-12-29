#include "sdk/device_state.h"
#include "sdk/divide.h"
#include "sdk/format_calls.h"

/**
 * Write the digits of an integer conversion.
 *
 * @behavior Take the radix and digit set from the conversion code, write the value of the state into its buffer and
 * set the digit count and the zeros that the precision or the zero flag ask for.
 */
void formatIntegerDigits(FormatState *state, char code) {
    char digits[24];
    const char *alphabet;
    int base;
    int i;
    u64 value;

    alphabet = (code == 'X') ? (const char *)D_80147024 : (const char *)D_80147010;
    base = (code == 'o') ? 8 : ((code != 'x' && code != 'X') ? 10 : 16);
    i = 24;
    value = state->value.whole;
    if ((code == 'd' || code == 'i') && state->value.whole < 0) {
        value = -value;
    }
    if (value != 0 || state->precision != 0) {
        digits[--i] = alphabet[value % base];
    }
    state->value.whole = value / base;
    while (state->value.whole > 0 && i > 0) {
        Division64 division;

        division = divideWithRemainder64(state->value.whole, base);
        state->value.whole = division.quotient;
        digits[--i] = alphabet[division.remainder];
    }
    state->length = 24 - i;
    byteCopyForward((u8 *)state->buffer, (u8 *)digits + i, state->length);
    if (state->length < state->precision) {
        state->leadingZeros = state->precision - state->length;
    }
    if (state->precision < 0 && (state->flags & 0x14) == 0x10) {
        i = state->width - state->prefix - state->leadingZeros - state->length;
        if (i > 0) {
            state->leadingZeros += i;
        }
    }
}
