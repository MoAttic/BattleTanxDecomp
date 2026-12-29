#include "game/render_calls.h"
#include "include_asm.h"
#include "game/mapped_data.h"

#include <ultra64.h>
#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_800f29f0.h"
f32 angleSin(u32 angle) {
    u32 index = (angle & 0xFFFF) >> 8;
    u32 next = index + 1;
    f32 base = D_80139620[index];
    return base + (D_80139620[next] - base) * (f32)(s32)(angle & 0xFF) * (1.0f / 256.0f);
}

f32 angleCos(u32 angle) {
    u32 index = (((angle & 0xFFFF) >> 8) + 0x40) & 0xFF;
    u32 next = index + 1;
    f32 base = D_80139620[index];
    return base + (D_80139620[next] - base) * (f32)(s32)(angle & 0xFF) * (1.0f / 256.0f);
}

s32 angleFromRadiansShifted(f32 radians) {
    u32 angle;
    u16 result;

    angle = angleFromRadiansLookup(radians) + 0x4000;
    result = angle;
    if ((angle & 0xFFFF) <= 0x8000U) {
        result = 0x8000 - angle;
    }
    return result & 0xFFFF;
}

#ifdef NON_MATCHING
s32 angleFromRadiansLookup(f32 radians) {
    u16 index;
    u16 step;
    s32 next;
    f64 fraction;

    if (radians == -1.0f) {
        index = 128;
    } else {
        index = 0;
        step = 64;
        while ((radians < D_80139720[index + 1]) & (step != 0)) {
            next = index ^ step;
            index = next;
            if (D_80139720[(u16)next] < radians) {
                index = step ^ next;
            }
            step >>= 1;
        }
    }
    fraction = (D_80139720[index] - radians) * 256.0 / (D_80139720[index] - D_80139720[index + 1]);
    return (u16)((index << 8) + (u32)fraction);
}
#else
INCLUDE_ASM("span_1000", angleFromRadiansLookup);
#endif

#include "game/ai_commands.h"

u16 angleDistance(u16 a, u16 b) {
    u16 distance = a > b ? a - b : b - a;

    if (distance > 0x8000) {
        distance = (u16)~distance;
    }
    return distance;
}
