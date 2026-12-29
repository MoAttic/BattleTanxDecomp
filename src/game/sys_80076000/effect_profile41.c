#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "include_asm.h"

#include "shared/bt_span_1000_code_8008b1f0.h"
#include "span_1000/code_8008f4ec.h"
#include "shared/bt_span_1000_code_800f29f0.h"

#include "game/offset_effect.h"

typedef struct PulseEffect {
    EffectHeader header;
    u8 index;
    u8 state[2];
    u16 start, timer, elapsed;
    s32 size;
    Vec3f position;
    u16 angles[3];
    s16 steps[3];
    s8 direction;
    s16 base, countdown;
} PulseEffect;

s32 effectSpawnProfile41Pulse(void *source, u32 indexX, u32 yz) {
    PulseEffect *effect = effectAllocate(1, 41, 64);
    Vec3f *position = source;
    s16 y = yz >> 16;

    if (!effect) {
        return 1;
    }
    effect->index = indexX >> 16;
    effect->state[0] = 0;
    effect->state[1] = 0;
    effect->size = D_auto_80137940[effect->index]->initialSize;
    effect->timer = effect->start = gameGetTick();
    effect->elapsed = 0;
    effect->position = position[2];
    effect->position.x += (s16)indexX;
    effect->position.y += y;
    effect->position.z += (s16)yz;
    if (effect->position.z < 0.0f) {
        D_8033B631 = 1;
    } else {
        D_8033B630 = 1;
    }
    effect->angles[0] = randomNext();
    effect->angles[1] = randomNext();
    effect->angles[2] = randomNext();
    effect->steps[0] = (u16)randomNext() * 5500 / 65535 + 14450;
    effect->steps[1] = (u16)randomNext() * 1300 / 65535 + 5250;
    effect->steps[2] = (u16)randomNext() * 350 / 65535 + 1375;
    effect->direction = 1;
    effect->base = effect->size;
    effect->countdown = 30;
    spatialRecordInsert((s32)effect, effect->position.x, effect->position.z, -50, 50, -50, 50, 0x400, 0);
    return 1;
}

void effectUpdateProfile41Pulse(PulseEffect *effect) {
    EffectProfile *profile = D_auto_80137940[effect->index];
    u32 period;
    u32 elapsed;

    effect->timer = gameGetTick();
    effect->elapsed = effect->timer - effect->start;
    if (effect->countdown != 0) {
        effect->countdown--;
    }
    elapsed = effect->elapsed;
    period = profile->timing.period;
    if (elapsed <= period) {
        f32 rate = (f32)effect->direction * (profile->finalSize - profile->initialSize) / period;
        f32 delta = effect->elapsed * rate;
        effect->size = effect->base + delta;
    } else {
        effect->start = effect->timer;
        effect->elapsed = 0;
        effect->direction *= -1;
        effect->base = effect->direction > 0 ? profile->initialSize : profile->finalSize;
    }
    effect->angles[0] += (u16)effect->steps[0];
    effect->angles[1] += (u16)effect->steps[1];
    effect->angles[2] += (u16)effect->steps[2];
}

#ifdef NON_MATCHING
#include "shared/bt_span_1000_code_8008011c.h"
#include "game/effect_colors.h"

void effectDrawProfile41(PulseEffect *effect) {
    EffectProfile *profile = D_auto_80137940[effect->index];
    EffectMatrix16 matrix, rotated = D_80074B70;
    u32 period = profile->timing.period;
    u32 commands[4];
    f32 point[2], scale;

    effectBlendColors(profile, (f32)effect->elapsed / period, effect->direction <= 0,
                      effect->countdown, commands);
    matrixIdentity(matrix.m);
    matrix.m[3][0] = effect->position.x;
    matrix.m[3][1] = effect->position.y;
    matrix.m[3][2] = effect->position.z;
    scale = effect->size / D_auto_80074BD8;
    matrixScaleRows(matrix.m, scale, 1.0f, scale);
    matrixRotateYByAngle(matrix.m, rotated.m, effect->angles[0]);
    matrixRotateZByAngle(&rotated, &matrix, effect->angles[1]);
    matrixRotateYByAngle(matrix.m, rotated.m, effect->angles[2]);
    point[0] = effect->position.z;
    point[1] = effect->position.x;
    sceneQueueDrawForVisibleViews((s32)sceneGet(), D_auto_802D5ABE, (s32)&rotated, 0, 3, 0,
                  (s32)commands, 2, point, D_auto_80074BDC);
}
#else
INCLUDE_ASM("span_1000", effectDrawProfile41);
#endif
void effectCollisionHandlerA(void *arg0, void *arg1, s32 unused2, void *arg3) {
    if ((*(s32 *)((u8 *)(arg1) + 8)) == 0) {
        if (unitIsState1((*(CombatUnit **)((u8 *)(arg1) + 0xC))) != 0) {
            if ((*(f32 *)((u8 *)(arg0) + 0x24)) < 0.0f) {
                if (D_8033B630 != 0) {
                    (*(s32 *)((u8 *)(arg3) + 0)) = 0xA;
                    (*(s32 **)((u8 *)(arg3) + 4)) = &D_auto_8013957C;
                    return;
                }
                goto block_7;
            }
            if (D_8033B631 != 0) {
                (*(s32 *)((u8 *)(arg3) + 0)) = 0xA;
                (*(s32 **)((u8 *)(arg3) + 4)) = &D_801395B8;
                return;
            }
            goto block_7;
        }
block_7:
        (*(s32 *)((u8 *)(arg3) + 0)) = 1;
    }
}

typedef struct EffectResponse {
    s32 type;
    u8 *data;
} EffectResponse;

void effectCollisionHandlerB(void *arg0, void *arg1, s32 arg2, s32 unused3, void *arg4) {
    EffectResponse *record = arg4;
    EffectContact *contact = arg1;

    if (arg2 == 0 && contact->header.kind == 0) {
        if (unitIsState1(contact->unit) != 0) {
            if ((*(f32 *)((u8 *)(arg0) + 0x24)) < 0.0f) {
                if (D_8033B630 != 0) {
                    record->type = 0xA;
                    record->data = &D_auto_8013957C;
                    return;
                }
                goto finish;
            }
            if (D_8033B631 != 0) {
                record->type = 0xA;
                record->data = &D_801395B8;
                return;
            }
            goto finish;
        }
finish:
        record->type = 1;
    }
}
void effectSpawnProfile42Muzzle(void *data, s32 unused) {
    u8 *owner = data;
    Vec3f offset;
    Vec3f position;
    OffsetEffect *effect;

    offset.x = 0.0f;
    offset.z = D_80074BE0;
    offset.y = D_auto_80074BE4;
    matrixTransformPoint((f32 (*)[4])(owner + 0x40C), &offset, &position);
    effect = effectAllocate(1, 42, 64);
    if (!effect) {
        return;
    }
    effect->index = 36;
    effect->owner = owner;
    effect->velocity.x = 0.0f;
    effect->velocity.y = 0.0f;
    effect->velocity.z = 0.0f;
    effect->gravity = 0.0f;
    effect->state[0] = 0;
    effect->state[1] = 1;
    effect->size = D_auto_80137940[effect->index]->initialSize;
    effect->timer = effect->start = (u32)value801257A0Get() >> 16;
    effect->elapsed = 0;
    effect->position.x = position.x;
    effect->position.y = position.y;
    effect->position.z = position.z;
    effect->angle = randomNext();
    if (effect->angle & 1) {
        effect->spin = -100;
    } else {
        effect->spin = 100;
    }
}
