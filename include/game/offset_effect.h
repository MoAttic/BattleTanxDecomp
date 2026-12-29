#ifndef GAME_OFFSET_EFFECT_H
#define GAME_OFFSET_EFFECT_H

#include "shared/bt_span_1000_code_8008b1f0.h"

typedef struct EffectProfile {
    u8 unreadHead[4];
    union {
        u16 duration;
        u32 period;
    } timing;
    s16 initialSize;
    s16 finalSize;
    u16 flags;
    u8 envStart, envEnd, primStart, primEnd;
} EffectProfile;

extern EffectProfile *D_auto_80137940[];

typedef struct OffsetEffect {
    EffectHeader header;
    u8 index;
    u8 state[2];
    u16 start;
    u16 timer;
    u16 elapsed;
    s32 size;
    Vec3f position;
    u16 angle;
    u16 spin;
    Vec3f velocity;
    f32 gravity;
    u8 *owner;
} OffsetEffect;

#endif
