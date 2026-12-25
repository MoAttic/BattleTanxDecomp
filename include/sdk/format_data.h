#ifndef SDK_FORMAT_DATA_H
#define SDK_FORMAT_DATA_H

#include <ultra64.h>

typedef struct {
    u64 value;
    u8 *buffer;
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

extern u8 D_80075FF0;
extern s32 D_80075FA0;
extern s32 D_80075FE8;
extern f64 D_80075FF8;
extern s32 D_auto_80075FEC;
extern u8 D_80147010[], D_80147024[];

extern void noopStub80123978(void);

#endif
