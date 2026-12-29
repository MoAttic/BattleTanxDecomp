/*
 * The printing routine of the library: it walks a format, turns each argument into a field of digits, zeros and spaces, and
 * hands the pieces to an output function. The file is compiled as a whole (-O3).
 */
#include <ultra64.h>

#include "sdk/format_calls.h"

#define FORMAT_PAD 32
#define IS_DIGIT(x) ((x) >= '0' && (x) <= '9')
#define IS_NEGATIVE(x) (((u16 *)&(x))[0] & 0x8000)

/* Read a number that stands in the format. */
#define FORMAT_NUMBER(number, text)                      \
    for (number = 0; IS_DIGIT(*text); text++) {          \
        if (number < 999) {                              \
            number = *text + number * 10 - '0';          \
        }                                                \
    }

/* Give some characters to the output function, and stop when it fails. */
#define FORMAT_PUT(text, size)                           \
    if (size > 0) {                                      \
        out = (*append)(out, text, size);                \
        if (out != 0) {                                  \
            state.written += (u32)(size); \
        } else {                                         \
            return state.written;                        \
        }                                                \
    }

/* Give a run of equal characters to the output function, a buffer full at a time. */
#define FORMAT_FILL(text, count)                         \
    if (count > 0) {                                     \
        s32 left, part;                                  \
                                                         \
        for (left = count; left > 0; left -= part) {     \
            part = FORMAT_PAD < (u32)left ? FORMAT_PAD : left; \
            FORMAT_PUT(text, part);                      \
        }                                                \
    }

static char spaces[] = "                                ";
static char zeros[] = "00000000000000000000000000000000";

static void formatRunConversion(FormatState *state, ArgumentList *args, u8 code, char *text);

/**
 * Print arguments by a format.
 *
 * @param append the output function: it gets its own state, some characters and their count, and gives its next state or null
 * @param out the first state of the output function
 * @param format the format
 * @param args the arguments
 * @return the count of characters printed
 */
s32 formatRun(FormatOutput append, char *out, const char *format, ArgumentList args) {
    FormatState state;

    state.written = 0;
    while (TRUE) {
        const char *cursor;
        u8 code;
        const char *flag;
        static const char flagNames[] = {' ', '+', '-', '#', '0', '\0'};
        static const s32 flagBits[] = {FORMAT_SPACE, FORMAT_PLUS, FORMAT_LEFT, FORMAT_ALTERNATE, FORMAT_ZERO, 0};
        char text[32];

        cursor = format;
        for (code = *cursor; code != 0 && code != '%';) {
            code = *++cursor;
        }
        FORMAT_PUT(format, cursor - format);
        if (code == 0) {
            return state.written;
        }
        format = ++cursor;
        state.flags = 0;
        for (; (flag = stringFindChar(flagNames, *cursor)) != NULL; cursor++) {
            state.flags |= flagBits[flag - flagNames];
        }
        if (*cursor == '*') {
            state.width = ARGUMENT_WORD(args, s32);
            if (state.width < 0) {
                state.width = -state.width;
                state.flags |= FORMAT_LEFT;
            }
            cursor++;
        } else {
            FORMAT_NUMBER(state.width, cursor);
        }
        if (*cursor != '.') {
            state.precision = -1;
        } else if (*++cursor == '*') {
            state.precision = ARGUMENT_WORD(args, s32);
            cursor++;
        } else {
            FORMAT_NUMBER(state.precision, cursor);
        }
        if (stringFindChar("hlL", *cursor) != NULL) {
            state.modifier = *cursor++;
        } else {
            state.modifier = '\0';
        }
        if (state.modifier == 'l' && *cursor == 'l') {
            state.modifier = 'L';
            cursor++;
        }
        formatRunConversion(&state, &args, *cursor, text);
        state.width -= state.prefix + state.leadingZeros + state.length + state.zeros + state.suffix + state.trailingZeros;
        if (!(state.flags & FORMAT_LEFT)) {
            FORMAT_FILL(spaces, state.width);
        }
        FORMAT_PUT(text, state.prefix);
        FORMAT_FILL(zeros, state.leadingZeros);
        FORMAT_PUT(state.buffer, state.length);
        FORMAT_FILL(zeros, state.zeros);
        FORMAT_PUT(state.buffer + state.length, state.suffix);
        FORMAT_FILL(zeros, state.trailingZeros);
        if (state.flags & FORMAT_LEFT) {
            FORMAT_FILL(spaces, state.width);
        }
        format = cursor + 1;
    }
}

/** Turn one argument into the pieces of its field. */
static void formatRunConversion(FormatState *state, ArgumentList *args, u8 code, char *text) {
    state->prefix = state->leadingZeros = state->length = state->zeros = state->suffix = state->trailingZeros = 0;

    switch (code) {
    case 'c':
        text[state->prefix++] = ARGUMENT_WORD(*args, u32);
        break;

    case 'd':
    case 'i':
        if (state->modifier == 'l') {
            state->value.whole = ARGUMENT_WORD(*args, s32);
        } else if (state->modifier == 'L') {
            state->value.whole = ARGUMENT_WIDE(*args, s64);
        } else {
            state->value.whole = ARGUMENT_WORD(*args, s32);
        }
        if (state->modifier == 'h') {
            state->value.whole = (s16)state->value.whole;
        }
        if (state->value.whole < 0) {
            text[state->prefix++] = '-';
        } else if (state->flags & FORMAT_PLUS) {
            text[state->prefix++] = '+';
        } else if (state->flags & FORMAT_SPACE) {
            text[state->prefix++] = ' ';
        }
        state->buffer = &text[state->prefix];
        formatIntegerDigits(state, code);
        break;

    case 'x':
    case 'X':
    case 'u':
    case 'o':
        if (state->modifier == 'l') {
            state->value.whole = ARGUMENT_WORD(*args, s32);
        } else if (state->modifier == 'L') {
            state->value.whole = ARGUMENT_WIDE(*args, s64);
        } else {
            state->value.whole = ARGUMENT_WORD(*args, s32);
        }
        if (state->modifier == 'h') {
            state->value.whole = (u16)state->value.whole;
        } else if (state->modifier == 0) {
            state->value.whole = (u32)state->value.whole;
        }
        if (state->flags & FORMAT_ALTERNATE) {
            text[state->prefix++] = '0';
            if (code == 'x' || code == 'X') {
                text[state->prefix++] = code;
            }
        }
        state->buffer = &text[state->prefix];
        formatIntegerDigits(state, code);
        break;

    case 'e':
    case 'f':
    case 'g':
    case 'E':
    case 'G':
        state->value.real = state->modifier == 'L' ? ARGUMENT_REAL(*args, f64) : ARGUMENT_REAL(*args, f64);
        if (IS_NEGATIVE(state->value.real)) {
            text[state->prefix++] = '-';
        } else if (state->flags & FORMAT_PLUS) {
            text[state->prefix++] = '+';
        } else if (state->flags & FORMAT_SPACE) {
            text[state->prefix++] = ' ';
        }
        state->buffer = &text[state->prefix];
        formatFloatConversion(state, code);
        break;

    case 'n':
        if (state->modifier == 'h') {
            *(ARGUMENT_WORD(*args, u16 *)) = state->written;
        } else if (state->modifier == 'l') {
            *ARGUMENT_WORD(*args, u32 *) = state->written;
        } else if (state->modifier == 'L') {
            *ARGUMENT_WORD(*args, u64 *) = (u32)state->written;
        } else {
            *ARGUMENT_WORD(*args, u32 *) = state->written;
        }
        break;

    case 'p':
        state->value.whole = (s32)ARGUMENT_WORD(*args, void *);
        state->buffer = &text[state->prefix];
        formatIntegerDigits(state, 'x');
        break;

    case 's':
        state->buffer = ARGUMENT_WORD(*args, char *);
        state->length = audioStringLength(state->buffer);
        if (state->precision >= 0 && state->precision < state->length) {
            state->length = state->precision;
        }
        break;

    case '%':
        text[state->prefix++] = '%';
        break;

    default:
        text[state->prefix++] = code;
        break;
    }
}
