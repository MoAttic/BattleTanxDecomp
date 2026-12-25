#include "sdk/format_calls.h"
#include "include_asm.h"

INCLUDE_DATA("span_1000", D_80121F8C);

#ifdef NON_MATCHING
#include <ultra64.h>
#include "sdk/format_data.h"

void formatFloatConversion(void *, u8);
void formatIntegerDigits(void *, s32);
int audioStringLength(u8 *);

static u32 nextWord(u8 **args) {
    u32 *word = (u32 *)(((u32)*args + 3) & ~3U);
    *args = (u8 *)(word + 1);
    return *word;
}

static u64 nextWide(u8 **args) {
    u64 *word = (u64 *)(((u32)*args + 7) & ~7U);
    *args = (u8 *)(word + 1);
    return *word;
}

/* The conversion state arrives in s0. */
void formatRunConversion(FormatState *state, u8 code, u8 **args, u8 *text) {
    void *dest;
    u32 address;
    s32 floating = 0;
    state->prefix = state->leadingZeros = state->length = 0;
    state->zeros = state->suffix = state->trailingZeros = 0;
    switch (code) {
    case 'c':
        text[state->prefix++] = nextWord(args);
        return;
    case 'd':
    case 'i':
        if (state->modifier == 'L') {
            state->value = nextWide(args);
        } else {
            state->value = (s32)nextWord(args);
            if (state->modifier == 'h') {
                state->value = (s16)state->value;
            }
        }
        break;
    case 'X':
    case 'o':
    case 'u':
    case 'x':
        if (state->modifier == 'L') {
            state->value = nextWide(args);
        } else {
            state->value = (s32)nextWord(args);
            if (state->modifier == 'h') {
                state->value = (u16)state->value;
            } else if (!state->modifier) {
                state->value = (u32)state->value;
            }
        }
        if (state->flags & 8) {
            text[state->prefix++] = '0';
            if (code == 'x' || code == 'X') {
                text[state->prefix++] = code;
            }
        }
        state->buffer = text + state->prefix;
        formatIntegerDigits(state, code);
        return;
    case 'E':
    case 'G':
    case 'e':
    case 'f':
    case 'g':
        address = (u32)*args;
        if (address & 1) {
            *args += 7;
            state->value = *(u64 *)(*args - 30);
        } else if (address & 2) {
            *args += 10;
            state->value = *(u64 *)(*args - 48);
        } else {
            state->value = nextWide(args);
        }
        floating = 1;
        break;
    case 'n':
        dest = (void *)nextWord(args);
        if (state->modifier == 'h') {
            *(s16 *)dest = state->written;
        } else if (state->modifier == 'L') {
            *(u64 *)dest = (u32)state->written;
        } else {
            *(s32 *)dest = state->written;
        }
        return;
    case 'p':
        state->value = (s32)nextWord(args);
        state->buffer = text;
        formatIntegerDigits(state, 'x');
        return;
    case 's':
        state->buffer = (u8 *)nextWord(args);
        state->length = audioStringLength(state->buffer);
        if (state->precision >= 0 && state->precision < state->length) {
            state->length = state->precision;
        }
        return;
    default:
        text[state->prefix++] = code;
        return;
    }
    if ((s64)state->value < 0) {
        text[state->prefix++] = '-';
    } else if (state->flags & 2) {
        text[state->prefix++] = '+';
    } else if (state->flags & 1) {
        text[state->prefix++] = ' ';
    }
    state->buffer = text + state->prefix;
    if (floating) {
        formatFloatConversion(state, code);
    } else {
        formatIntegerDigits(state, code);
    }
}

#include "sdk/print_tables.h"

static s32 formatNumber(const u8 **cursor, u8 **args) {
    s32 number = 0;
    if (**cursor == '*') {
        (*cursor)++;
        return nextWord(args);
    }
    while (**cursor >= '0' && **cursor <= '9') {
        if (number < 999) {
            number = number * 10 + **cursor - '0';
        }
        (*cursor)++;
    }
    return number;
}

s32 formatRun(u8 *(*append)(u8 *, const u8 *, u32), u8 *out, const char *format, void *args) {
    FormatState state;
    u8 text[44];
    const u8 *cursor = (const u8 *)format;
    const u8 *start;
    const u8 *flag;
    const u8 *pieces[8];
    s32 sizes[8];
    u8 *values = args;
    s32 i;
    s32 size;

    state.written = 0;
    for (;;) {
        start = cursor;
        while (*cursor && *cursor != '%') {
            cursor++;
        }
        if (cursor != start) {
            out = append(out, start, cursor - start);
            if (!out) {
                return state.written;
            }
            state.written += cursor - start;
        }
        if (!*cursor++) {
            return state.written;
        }
        state.flags = 0;
        while ((flag = stringFindChar(D_80075EA4, *cursor)) != NULL) {
            state.flags |= D_80075EAC[flag - D_80075EA4];
            cursor++;
        }
        state.width = formatNumber(&cursor, &values);
        if (state.width < 0) {
            state.width = -state.width;
            state.flags |= 4;
        }
        state.precision = -1;
        if (*cursor == '.') {
            cursor++;
            state.precision = formatNumber(&cursor, &values);
        }
        state.modifier = stringFindChar(D_auto_80075EA0, *cursor) ? *cursor++ : 0;
        if (state.modifier == 'l' && *cursor == 'l') {
            state.modifier = 'L';
            cursor++;
        }
        state.buffer = text;
        formatRunConversion(&state, *cursor++, &values, text);
        state.width -= state.prefix + state.leadingZeros + state.length + state.zeros +
                       state.suffix + state.trailingZeros;
        pieces[0] = pieces[7] = D_80146FC0;
        pieces[2] = pieces[4] = pieces[6] = D_80146FE4;
        pieces[1] = text;
        pieces[3] = state.buffer;
        pieces[5] = state.buffer + state.length;
        sizes[0] = (state.flags & 4) ? 0 : state.width;
        sizes[1] = state.prefix;
        sizes[2] = state.leadingZeros;
        sizes[3] = state.length;
        sizes[4] = state.zeros;
        sizes[5] = state.suffix;
        sizes[6] = state.trailingZeros;
        sizes[7] = (state.flags & 4) ? state.width : 0;
        for (i = 0; i < 8; i++) {
            while (sizes[i] > 0) {
                size = sizes[i];
                if ((i == 7 || !(i & 1)) && size > 32) {
                    size = 32;
                }
                out = append(out, pieces[i], size);
                if (!out) {
                    return state.written;
                }
                state.written += size;
                sizes[i] -= size;
            }
        }
    }
}
#else
INCLUDE_ASM("span_1000", formatRunConversion);
INCLUDE_ASM("span_1000", formatRun);
#endif
