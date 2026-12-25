#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800e9538.h"
#include "include_asm.h"

INCLUDE_DATA("span_1000", D_80074B70);

#include "shared/bt_span_1000_code_8008b1f0.h"
#include "span_1000/code_8008f4ec.h"
#include "shared/bt_span_1000_code_800f29f0.h"

#include "game/offset_effect.h"

#include "shared/bt_span_1000_code_8008011c.h"
#include "game/effect_colors.h"

s32 effectSpawnProfile40(void *source, u32 indexX, u32 yz) {
    OffsetEffect *effect = effectAllocate(1, 40, 64);
    Vec3f *position = source;
    s16 y = yz >> 16;

    if (!effect) {
        return 1;
    }
    effect->index = indexX >> 16;
    effect->velocity.x = 0.0f;
    effect->velocity.y = 0.0f;
    effect->velocity.z = 0.0f;
    effect->gravity = 0.0f;
    effect->state[0] = 0;
    effect->state[1] = 0;
    effect->size = D_auto_80137940[effect->index]->initialSize;
    effect->timer = effect->start = (u32)value801257A0Get() >> 16;
    effect->elapsed = 0;
    effect->position = position[2];
    effect->position.x += (s16)indexX;
    effect->position.y += y;
    effect->position.z += (s16)yz;
    effect->angle = randomNext();
    effect->spin = 0;
    if (D_auto_80137940[effect->index]->flags & 0x10) {
        effectProfile40BuildEntries(&effect->position, D_auto_80137940[effect->index]->finalSize);
    }
    return 1;
}

void effectUpdateProfile40(OffsetEffect *effect, s32 *result) {
    u32 duration;
    EffectProfile *profile = D_auto_80137940[effect->index];

    effect->timer = (u32)value801257A0Get() >> 16;
    effect->elapsed = effect->timer - effect->start;
    duration = profile->timing.duration;
    if (effect->elapsed <= duration) {
        f32 step = (f32)(profile->finalSize - profile->initialSize) / duration;
        f32 delta = effect->elapsed * step;

        effect->size = profile->initialSize + delta;
        effect->angle += effect->spin;
        if (D_auto_80137940[effect->index]->flags & 0x10) {
            effectProfile40NotifyEntries(effect->size);
        }
    } else {
        *result = 2;
    }
}

#ifdef NON_MATCHING
void effectDrawProfile40(OffsetEffect *effect) {
    EffectProfile *profile = D_auto_80137940[effect->index];
    EffectMatrix16 matrix = D_80074B70;
    u32 commands[4];
    f32 scale;

    effectBlendColors(profile, (f32)effect->elapsed / profile->timing.duration, 0, 0, commands);
    sceneGet();
    matrix.m[3][0] = effect->position.x;
    matrix.m[3][1] = effect->position.y;
    matrix.m[3][2] = effect->position.z;
    scale = effect->size / D_auto_80074BC0;
    matrixScaleRows(matrix.m, scale, 1.0f, scale);
    tableInsertDefaultLimit(sceneGet(), D_auto_802D5ABE, (s32)&matrix, 0, 3, 0, (s32)commands, 2);
}
#else
INCLUDE_ASM("span_1000", effectDrawProfile40);
#endif

#include <ultra64.h>
#include "game/sys_80076000.h"

void values8033B630Clear(void) {
    D_8033B631 = 0;
    D_8033B630 = 0;
}
