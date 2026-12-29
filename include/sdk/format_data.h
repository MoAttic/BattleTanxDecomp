#ifndef SDK_FORMAT_DATA_H
#define SDK_FORMAT_DATA_H

#include <ultra64.h>

/* What the characters between the percent sign and the width ask for. */
enum {
    FORMAT_SPACE = 1,
    FORMAT_PLUS = 2,
    FORMAT_LEFT = 4,
    FORMAT_ALTERNATE = 8,
    FORMAT_ZERO = 16
};

/* One field: its value, the size of each of its pieces in the order they are printed, and what the format asks for. */
typedef struct {
    union {
        s64 whole;
        f64 real;
    } value;
    char *buffer;
    s32 prefix;
    s32 leadingZeros;
    s32 length;
    s32 zeros;
    s32 suffix;
    s32 trailingZeros;
    s32 precision;
    s32 width;
    s32 written;
    s32 flags;
    u8 modifier;
} FormatState;

/* Takes its own state, some characters and their count, and gives its next state, or null to stop. */
typedef char *(*FormatOutput)(char *state, const char *text, u32 size);

extern u8 D_80147010[], D_80147024[];

#endif
