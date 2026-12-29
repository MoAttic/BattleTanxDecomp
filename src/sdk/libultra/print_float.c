/*
 * The digits of a number with a fraction for the printing routine. The file is compiled as a whole (-O3).
 */
#include <ultra64.h>

#include "sdk/device_state.h"
#include "sdk/divide.h"
#include "sdk/format_calls.h"

/* The first half word of a number of 64 bits: a sign, eleven bits of exponent and the first four of the fraction. */
#define EXPONENT_SHIFT 4
#define EXPONENT_BIAS 0x3FF
#define FRACTION_BITS ((1 << EXPONENT_SHIFT) - 1)
#define EXPONENT_BITS (0x7FFF & ~FRACTION_BITS)
#define EXPONENT_LIMIT ((1 << (15 - EXPONENT_SHIFT)) - 1)

#define MOST_DIGITS 19

/* What a number is. */
enum {
    NUMBER_FINITE = -1,
    NUMBER_ZERO,
    NUMBER_INFINITE,
    NUMBER_NONE
};

/* Ten to the powers of two, from which every power is made. */
static const f64 powers[] = {10e0, 10e1, 10e3, 10e7, 10e15, 10e31, 10e63, 10e127, 10e255};

static s16 floatUnscale(s16 *exponent, FormatState *state);
static void formatFloatDigitsEmit(FormatState *state, char code, u8 *digits, s16 count, s16 exponent);

/**
 * Turn a number with a fraction into the pieces of its field.
 *
 * @param state the field, with the number
 * @param code the letter of the conversion: e, f or g, or a capital
 */
void formatFloatConversion(FormatState *state, char code) {
    char text[32];
    char *digit = text;
    f64 number = state->value.real;
    s16 kind;
    s16 count;
    s16 exponent;

    if (state->precision < 0) {
        state->precision = 6;
    } else if (state->precision == 0 && (code == 'g' || code == 'G')) {
        state->precision = 1;
    }

    kind = floatUnscale(&exponent, state);
    if (kind > 0) {
        byteCopyForward(state->buffer, kind == NUMBER_NONE ? "NaN" : "Inf", state->length = 3);
        return;
    }

    if (kind == 0) {
        count = 0;
        exponent = 0;
    } else {
        {
            s32 i;
            s32 bits;

            if (number < 0) {
                number = -number;
            }
            exponent = exponent * 30103 / 0x186A0 - 4;
            if (exponent < 0) {
                bits = (-exponent + 3) & ~3;
                exponent = -bits;
                for (i = 0; bits > 0; bits >>= 1, i++) {
                    if (bits & 1) {
                        number *= powers[i];
                    }
                }
            } else if (exponent > 0) {
                f64 factor = 1;

                exponent &= ~3;
                for (bits = exponent, i = 0; bits > 0; bits >>= 1, i++) {
                    if (bits & 1) {
                        factor *= powers[i];
                    }
                }
                number /= factor;
            }
        }
        {
            s32 wanted = state->precision + ((code == 'f') ? exponent + 10 : 6);

            if (wanted > MOST_DIGITS) {
                wanted = MOST_DIGITS;
            }
            *digit++ = '0';
            while (wanted > 0 && 0 < number) {
                s32 i;
                s32 whole = number;

                if ((wanted -= 8) > 0) {
                    number = (number - whole) * 1.0e8;
                }
                digit += 8;
                for (i = 8; whole > 0 && --i >= 0;) {
                    Division32 division;

                    division = divideWithRemainder32(whole, 10);
                    *--digit = division.remainder + '0';
                    whole = division.quotient;
                }
                while (--i >= 0) {
                    *--digit = '0';
                }
                digit += 8;
            }

            wanted = digit - &text[1];
            for (digit = &text[1], exponent += 7; *digit == '0'; digit++) {
                --wanted, --exponent;
            }

            count = state->precision + ((code == 'f') ? exponent + 1 : ((code == 'e' || code == 'E') ? 1 : 0));
            if (wanted < count) {
                count = wanted;
            }
            if (count > 0) {
                const char drop = count < wanted && '5' <= digit[count] ? '9' : '0';
                s32 last;

                for (last = count; digit[--last] == drop;) {
                    count--;
                }
                if (drop == '9') {
                    digit[last]++;
                }
                if (last < 0) {
                    --digit, ++count, ++exponent;
                }
            }
        }
    }
    formatFloatDigitsEmit(state, code, (u8 *)digit, count, exponent);
}

/** Take the exponent out of a number and leave its fraction, from one half to one. */
static s16 floatUnscale(s16 *exponent, FormatState *state) {
    u16 *words = (u16 *)state;
    s16 bits = (words[0] & EXPONENT_BITS) >> EXPONENT_SHIFT;

    if (bits == EXPONENT_LIMIT) {
        *exponent = 0;
        return (words[0] & FRACTION_BITS) || words[1] || words[2] || words[3] ? NUMBER_NONE : NUMBER_INFINITE;
    } else if (0 < bits) {
        words[0] = (words[0] & ~EXPONENT_BITS) | (EXPONENT_BIAS << EXPONENT_SHIFT);
        *exponent = bits - (EXPONENT_BIAS - 1);
        return NUMBER_FINITE;
    } else if (0 > bits) {
        return NUMBER_NONE;
    } else {
        *exponent = 0;
        return NUMBER_ZERO;
    }
}

/** Write the digits of a number with their point, their zeros and their exponent. */
static void formatFloatDigitsEmit(FormatState *state, char code, u8 *digits, s16 count, s16 exponent) {
    const u8 point = '.';

    if (count <= 0) {
        count = 1, digits = (u8 *)"0";
    }

    if (code == 'f' || ((code == 'g' || code == 'G') && (-4 <= exponent) && (exponent < state->precision))) {
        ++exponent;
        if (code != 'f') {
            if (!(state->flags & FORMAT_ALTERNATE) && count < state->precision) {
                state->precision = count;
            }
            if ((state->precision -= exponent) < 0) {
                state->precision = 0;
            }
        }

        if (exponent <= 0) {
            state->buffer[state->length++] = '0';
            if (0 < state->precision || state->flags & FORMAT_ALTERNATE) {
                state->buffer[state->length++] = point;
            }
            if (state->precision < -exponent) {
                exponent = -state->precision;
            }
            state->zeros = -exponent;
            state->precision += exponent;
            if (state->precision < count) {
                count = state->precision;
            }
            byteCopyForward(&state->buffer[state->length], digits, state->suffix = count);
            state->trailingZeros = state->precision - count;
        } else if (count < exponent) {
            byteCopyForward(&state->buffer[state->length], digits, count);
            state->length += count;
            state->zeros = exponent - count;
            if (0 < state->precision || state->flags & FORMAT_ALTERNATE) {
                state->buffer[state->length] = point, ++state->suffix;
            }
            state->trailingZeros = state->precision;
        } else {
            byteCopyForward(&state->buffer[state->length], digits, exponent);
            state->length += exponent;
            count -= exponent;
            if (0 < state->precision || state->flags & FORMAT_ALTERNATE) {
                state->buffer[state->length++] = point;
            }
            if (state->precision < count) {
                count = state->precision;
            }
            byteCopyForward(&state->buffer[state->length], digits + exponent, count);
            state->length += count;
            state->zeros = state->precision - count;
        }
    } else {
        if (code == 'g' || code == 'G') {
            if (count < state->precision) {
                state->precision = count;
            }
            if (--state->precision < 0) {
                state->precision = 0;
            }
            code = code == 'g' ? 'e' : 'E';
        }

        state->buffer[state->length++] = *digits++;
        if (0 < state->precision || state->flags & FORMAT_ALTERNATE) {
            state->buffer[state->length++] = point;
        }
        if (0 < state->precision) {
            if (state->precision < --count) {
                count = state->precision;
            }
            byteCopyForward(&state->buffer[state->length], digits, count);
            state->length += count;
            state->zeros = state->precision - count;
        }

        digits = (u8 *)&state->buffer[state->length];
        *digits++ = code;
        if (0 <= exponent) {
            *digits++ = '+';
        } else {
            *digits++ = '-';
            exponent = -exponent;
        }
        if (100 <= exponent) {
            if (1000 <= exponent) {
                *digits++ = exponent / 1000 + '0', exponent %= 1000;
            }
            *digits++ = exponent / 100 + '0', exponent %= 100;
        }
        *digits++ = exponent / 10 + '0', exponent %= 10;
        *digits++ = exponent + '0';
        state->suffix = digits - (u8 *)&state->buffer[state->length];
    }

    if ((state->flags & (FORMAT_ZERO | FORMAT_LEFT)) == FORMAT_ZERO) {
        s32 size = state->prefix + state->length + state->zeros + state->suffix + state->trailingZeros;

        if (size < state->width) {
            state->leadingZeros = state->width - size;
        }
    }
}
