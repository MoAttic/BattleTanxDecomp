#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800e9538.h"
#include "shared/bt_externs.h"
#include "shared/bt_span_1000_code_8008011c.h"
#include "span_1000/code_8008f4ec.h"
#include "shared/bt_span_1000_code_800f29f0.h"
#include "include_asm.h"

INCLUDE_RODATA("span_1000", D_80074ED4);
#include "shared/bt_span_1000_code_8008b1f0.h"

#include "shared/bt_span_1000_code_800f29f0.h"
#include "shared/bt_span_1000_code_8008b1f0.h"
#include <ultra64.h>
#include "game/sys_80076000.h"

void effectKind20Update(EffectKind20 *arg0, s32 *arg1) {
    if (arg0->value18 <= 0) {
        *arg1 = 2;
        spatialRecordRemove(arg0->value1C);
    }
}

#include "game/mapped_data.h"
#include "span_1000/code_8008f4ec.h"

typedef struct Record800F2044A {
    u8 reserved00[0xC];
    s32 value0C;
    f32 value10;
    f32 value14;
    s32 value18;
    s32 value1C;
    s32 value20;
} Record800F2044A;

void *effectSpawnKind17(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    Record800F2044A *effect;

    effect = effectAllocate(1U, 0x17, 0x24);
    if (effect == NULL) {
        return NULL;
    } else {
        effect->value14 = (f32) arg0;
        effect->value10 = (f32) arg1;
        effect->value20 = arg2;
        effect->value18 = arg3;
        effect->value0C = arg4;
        effect->value1C = spatialRecordInsert((s32) effect, arg0, arg1, -0x55, 0x55, -0x55, 0x55, 4, 0);
        return effect;
    }
}

#include <PR/abi.h>
#include "shared/bt_callback_state.h"
#include "game/sys_80076000.h"



              /* size 0x0 */

void callbackStateClear(struct CallbackState *arg0) {
    ((arg0))->state = 0;
}

void effectWallSyncBox(EffectKind17 *effect, void *sender, s32 *index)
{
    QueryBox box;
    box = D_803B8254[*index].box;
    effect->x = box.values[1];
    effect->z = box.values[2];
    spatialSampleMotionAt(effect->motion, box.values[1], box.values[2], box.values[8]);
    spatialRecordSetBounds(&D_803B8254[effect->motion], box.values[3] * D_80074E00, box.values[4] * D_80074E00,
        box.values[5] * D_80074E00, box.values[6] * D_80074E00);
}

typedef struct WallHit {
    Vec3f position;
    u16 angle;
    u16 reserved;
    s32 damage;
    s32 owner;
} WallHit;

s32 effectWallHandleHit(EffectKind17 *wall, void *sender, WallHit *hit, void *output) {
    f32 point[2];
    f32 corners[8];
    Vec3f offset;
    f32 dz, dx, length;
    s32 halfAngle, remaining;
    u16 angle;

    switch ((s32)((EffectHeader *)sender)->kind) {
    case 2:
    case 12:
    case 22:
    case 34:
        break;
    default:
        goto ignore;
    }
    if (hit->owner != wall->owner) {
        point[1] = hit->position.x + angleSin(hit->angle);
        point[0] = hit->position.z + angleCos(hit->angle);
        spatialIndexGetCorners(wall->motion, corners);
        if (quadContainsPoint(corners, &point[0]) == 0) {
            goto ignore;
        }
        dx = hit->position.x - wall->x;
        dz = hit->position.z - wall->z;
        length = sqrtf((dx * dx) + (dz * dz));
        dx /= length;
        dz /= length;
        if (-dx < 0.0f) {
            angle = -angleFromRadiansLookup(-dz);
        } else {
            angle = angleFromRadiansLookup(-dz);
        }
        halfAngle = (s32) (hit->angle + (angle & 0xFFFF) + 0x8000) >> 1;
        (*(s32 *)((u8 *)(output) + 0)) = 7;
        (*(s16 *)((u8 *)(output) + 0xC)) = (s16) (((halfAngle & 0xFFFF) * 2) - hit->angle);
        offset.x = hit->position.x - wall->x;
        offset.y = hit->position.y;
        offset.z = hit->position.z - wall->z;
        effectSpawnKind18((EffectHeader *)wall->value0C, &offset, (halfAngle + 0x4000) & 0xFFFF);
        soundSetVolumeByNearestPlayer(0x21, hit->position.x, hit->position.z);
        remaining = wall->active - hit->damage;
        wall->active = remaining;
        return remaining;
    }
ignore:
    (*(s32 *)((u8 *)(output) + 0)) = 1;
    return 1;
}
#include "game/sys_80076000.h"
void effectWallHandleEvent(EffectKind17 *effect, void *sender, u32 event, s32 *index, void *output)
{
    QueryBox box;
    switch (event) {
    case 0:
        effectWallHandleHit(effect, sender, (WallHit *)index, output);
        break;
    case 5:
    box = D_803B8254[*index].box;
    effect->x = box.values[1];
    effect->z = box.values[2];
    spatialSampleMotionAt(effect->motion, box.values[1], box.values[2], box.values[8]);
    spatialRecordSetBounds(&D_803B8254[effect->motion], box.values[3] * D_80074E04, box.values[4] * D_80074E04,
        box.values[5] * D_80074E04, box.values[6] * D_80074E04);
        break;
    case 4:
        effect->active = 0;
        break;
    }
}

#include "span_1000/code_800a6864.h"
#include "game/sys_80076000.h"
#include "span_1000/code_8008f4ec.h"
int effectKind18Update(EffectKind18 *arg0, s32 *arg1) {
    if (arg0->frame >= 0x10) {
        *arg1 = 2;
    }
}

void effectSpawnKind18(EffectHeader *owner, Vec3f *position, u16 angle)
{
    EffectKind18 *effect = effectAllocate(1, 0x18, sizeof(EffectKind18));
    if (effect != 0) {
        effect->position = *position;
        effect->angle = angle;
        effect->owner = owner;
        effect->ownerSerial = owner->serial;
        effect->frame = 0;
    }
}

#ifdef NON_MATCHING
#include "game/effect_drawing.h"

void effectKind18Draw(QueryObject *arg0) {
    struct {
        f32 sp28;
        f32 sp2C;
        f32 sp30;
        f32 sp34;
        f32 sp38;
        u8 reserved3C[4];
        u8 sp40;
        u8 sp41;
        u8 sp42;
        u8 sp43;
        u8 reserved44[4];
        u8 sp48;
        u8 sp49;
        u8 sp4A;
        u8 sp4B;
        u8 reserved4C[4];
        f32 sp50;
        f32 sp54;
        f32 sp58;
        u8 reserved5C[4];
        EffectMatrix16 sp60;
        s32 spA0;
        u8 reservedA4[4];
        EffectMatrix16 spA8;
        s32 spE8;
        s32 spEC;
        s32 spF0;
        s32 spF4;
        u8 tail[32];
    } local;
    f32 (*var_a3)[4];
    s32 *var_a1;
    s32 *var_a2_2;
    s32 *var_s0;
    s32 *var_s1;
    Scene *temp_a0;
    f32 *var_a2;
    f32 temp_f2;
    f32 var_a3_2;
    f32 var_f20;
    f32 var_f22;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 var_a2_3;
    s32 var_v0;

    var_a3 = local.sp60.m;
    var_a2 = &D_80074E08;
    do {
        var_a3[0][0] = (*(f32 *)((u8 *)(var_a2) + 0));
        var_a3[0][1] = (*(f32 *)((u8 *)(var_a2) + 4));
        var_a3[0][2] = (*(f32 *)((u8 *)(var_a2) + 8));
        var_a3[0][3] = (*(f32 *)((u8 *)(var_a2) + 0xC));
        var_a2 += 4;
        var_a3++;
    } while (var_a2 != (void *)((u8 *)&D_80074E08 + 0x40));
    local.spA0 = *(s32 *)var_a2;
    var_v0 = 0x10;
    if ((*(s32 *)((u8 *)(arg0) + 0x20)) == (*(QueryResult **)((u8 *)(arg0) + 0x1C))->unused[1]) {
        local.spA0 = 0;
        temp_v1 = (*(QueryResult **)((u8 *)(arg0) + 0x1C))->kind;
        if (D_802C3804[temp_v1].callback != NULL) {
            D_802C3804[temp_v1].callback((*(QueryResult **)((u8 *)(arg0) + 0x1C)), arg0, 6, NULL, &local.sp50);
        }
        local.sp30 = local.sp50 + (*(f32 *)((u8 *)(arg0) + 0xC));
        local.sp34 = local.sp54 + (*(f32 *)((u8 *)(arg0) + 0x10));
        local.sp38 = local.sp58 + (*(f32 *)((u8 *)(arg0) + 0x14));
        temp_v1_2 = (*(s32 *)((u8 *)(arg0) + 0x24));
        if (temp_v1_2 >= 7) {
            var_f20 = (f32) (temp_v1_2 - 6) / D_80074E4C;
            var_s1 = &D_auto_80139604;
            var_a1 = &D_auto_80139604;
            var_s0 = &D_auto_80139608;
            var_a2_2 = &D_auto_80139608;
            var_a3_2 = var_f20;
            var_f22 = (D_auto_80074E50 - var_f20) * D_auto_80074E54;
        } else {
            var_f20 = (f32) temp_v1_2 / D_auto_80074E58;
            var_s1 = &D_auto_80139600;
            var_a1 = &D_auto_80139600;
            var_s0 = &D_auto_80139604;
            var_a2_2 = &D_auto_80139604;
            var_a3_2 = var_f20;
            var_f22 = var_f20 * D_auto_80074E5C;
        }
        colorLerpRgba(&local.sp40, var_a1, var_a2_2, var_a3_2);
        colorLerpRgba(&local.sp48, var_s1, var_s0, var_f20);
        vec3CopyToUnk30(&local.sp60, &local.sp30);
        temp_f2 = (f32) (*(s32 *)((u8 *)(arg0) + 0x24)) * D_auto_80074E60;
        if (!(D_auto_80074E64 <= temp_f2)) {
            var_a2_3 = (s32) temp_f2;
        } else {
            var_a2_3 = (s32) (temp_f2 - D_auto_80074E64) | 0x80000000;
        }
        matrixRotateZByAngle(&local.sp60, &local.spA8, var_a2_3 & 0xFFFF);
        matrixRotateYByAngle((f32 (*)[4]) &local.spA8, (f32 (*)[4]) &local.sp60, (*(u16 *)((u8 *)(arg0) + 0x18)));
        matrixScaleRows((f32 (*)[4]) &local.sp60, var_f22, var_f22, var_f22);
        temp_a0 = sceneGet();
        local.spE8 = 0xFA000000;
        local.spF0 = 0xFB000000;
        local.spEC = (local.sp48 << 0x18) | (local.sp49 << 0x10) | (local.sp4A << 8) | local.sp4B;
        local.sp2C = local.sp30;
        local.sp28 = local.sp38;
        local.spF4 = (local.sp40 << 0x18) | (local.sp41 << 0x10) | (local.sp42 << 8) | local.sp43;
        sceneQueueDrawForVisibleViews(temp_a0, D_auto_802D5AB6, &local.sp60, 0, 4, 0, &local.spE8, 2, &local.sp28, var_f22);
        var_v0 = (*(s32 *)((u8 *)(arg0) + 0x24)) + 1;
    }
    (*(s32 *)((u8 *)(arg0) + 0x24)) = var_v0;
}
#else
INCLUDE_ASM("span_1000", effectKind18Draw);
#endif
INCLUDE_ASM("span_1000", func_800F29EC);

typedef struct Record800F29F0A {
    u8 reserved00[0xC];
    f32 value0C;
    f32 value10;
    f32 value14;
    f32 value18;
    f32 value1C;
    f32 value20;
    s16 value24;
    s16 value26;
    s8 value28;
    u8 reserved29[0x3];
    s32 value2C;
    s32 value30;
} Record800F29F0A;

s32 effectSpawnKind0E(f32 *origin, u16 heading, u8 player, s32 owner) {
    f32 velocity;
    f32 speed;
    u32 angle;
    Record800F29F0A *effect;

    effect = effectAllocate(1U, 0xE, 0x34);
    angle = heading & 0xFFFF;
    if (!effect) {
        return -1;
    }
    speed = D_80074E70;
    effect->value28 = player;
    velocity = angleSin(angle) * speed;
    effect->value1C = (f32) D_auto_80074E74;
    effect->value18 = velocity;
    effect->value20 = (f32) (angleCos(angle) * speed);
    effect->value0C = origin[0];
    effect->value10 = origin[1];
    effect->value14 = origin[2];
    effect->value24 = 0xC8;
    effect->value26 = 0;
    effect->value2C = owner;
    effect->value30 = -1;
    soundPlayEffectSlot(0x14, 0);
    return 0;
}

#ifdef NON_MATCHING
#include "shared/bt_span_1000_code_8008b1f0.h"

typedef struct BouncingEffect {
    u8 prefix[12];
    f32 pos[3], velocity[3];
    u16 timer, angle;
    u8 id;
    s32 ignore, sound;
} BouncingEffect;

s32 soundStopSlot(s32);
#include "game/world_data.h"

void effectKind0EUpdate(BouncingEffect *effect, s32 *state) {
    struct {
        s32 owner;
        f32 position[3], normal[2];
    } hit;
    f32 start[2], end[2], dot, drag;
    f32 *pos = effect->pos;
    f32 *v = effect->velocity;

    if (--effect->timer == 50) {
        effect->sound = soundPlayEffectSlot(20, 0);
    }
    if (!effect->timer) {
        value802C13F0Set(effect->id);
        soundStopSlot(effect->sound);
        effectSpawnKind26((Unknown800ED8C0 *)pos, 8);
        soundPlayEffectSlot(11, 0);
        *state = 2;
    }
    effect->angle += 0x800;
    v[1] -= D_80074E78;
    end[1] = pos[0] + v[0];
    end[0] = pos[2] + v[2];
    pos[1] += v[1];
    if (pos[1] <= D_auto_80074E7C) {
        v[1] = -v[1];
        pos[1] = D_auto_80074E7C;
        drag = D_auto_80074E80;
        if (D_auto_80074E84 < v[1]) {
            soundSetVolumeByNearestPlayer(26, pos[0], pos[2]);
        }
    } else {
        drag = D_auto_80074E88;
    }
    v[0] -= v[0] * drag;
    v[2] -= v[2] * drag;
    start[0] = pos[2];
    start[1] = pos[0];
    if (spatialRayCast(start, end, 16, &hit, effect->ignore)) {
        dot = hit.normal[1] * -v[0] + hit.normal[0] * -v[2];
        v[0] = 2.0f * (dot * hit.normal[1] + v[0]) - v[0];
        v[2] = 2.0f * (dot * hit.normal[0] + v[2]) - v[2];
        effect->angle = -effect->angle;
        effect->ignore = -1;
        v[0] -= v[0] * D_auto_80074E8C;
        v[2] -= v[2] * D_auto_80074E8C;
    } else {
        pos[0] = end[1];
        pos[2] = end[0];
    }
}
#else
INCLUDE_ASM("span_1000", effectKind0EUpdate);
#endif
void effectDrawRotatedModel(void *arg0) {
    f32 point[2];
    EffectTransform matrix;
    f32 cosine;
    f32 sine;
    s32 scene;

    matrix = D_80074E90;
    sine = angleSin((*(u16 *)((u8 *)(arg0) + 0x26)));
    cosine = angleCos((*(u16 *)((u8 *)(arg0) + 0x26)));
    vec3CopyToUnk30(matrix.m, arg0 + 0xC);
    matrix.m[0] = cosine;
    matrix.m[10] = cosine;
    matrix.m[8] = sine;
    matrix.m[2] = -sine;
    scene = (s32)sceneGet();
    point[1] = (*(f32 *)((u8 *)(arg0) + 0xC));
    point[0] = (*(f32 *)((u8 *)(arg0) + 0x14));
    sceneDrawModelIfVisible(scene, D_auto_802D5A7A, (s32)&matrix, 3, 0, point);
}
#include "shared/bt_records.h"
#include "shared/bt_externs.h"

void effectSpawnKind19(u8 red, u8 green, u8 blue, s32 value10, s32 value18)
{
    Unknown800F2E50 *effect;

    effect = effectAllocate(1, 0x19, sizeof(Unknown800F2E50));
    if (effect != 0) {
        effect->value0C = red;
        effect->value0D = green;
        effect->value0E = blue;
        effect->value10 = value10;
        effect->value14 = 0;
        effect->value18 = value18;
    }
}
#include "game/sys_80076000.h"
void effectKind19Update(EffectKind19 *effect, s32 *state)
{
    effect->frame++;
    if (effect->frame >= effect->frameLimit) {
        *state = 2;
    }
}

typedef struct FadeEffect {
    u8 header[12];
    u8 red, green, blue;
    s32 duration;
    s32 elapsed;
    s32 slot;
} FadeEffect;

void effectDrawFadeOverlay(void *arg0) {
    FadeEffect *fade = arg0;
    s32 slot = fade->slot;
    s32 flag;

    if (slot == -1) {
        flag = 0;
        if (value80137900Get() != 0) {
            flag = playerGetRecord(0)->value0F4 == (s32)&D_auto_010001E0;
        }
        colorSet801257F0(fade->red, fade->green, fade->blue, ~((fade->elapsed << 8) / fade->duration), flag);
    } else {
        colorTableSetRgba(fade->red, fade->green, fade->blue, ~((fade->elapsed << 8) / fade->duration), slot);
    }
}
#include "shared/bt_span_1000_code_800f29f0.h"







#include "span_1000/code_8008f4ec.h"


     /* extern */

void effectSpawnKind20(s8 arg0, s8 arg1, s8 arg2, s8 arg3, u8 arg4, u8 arg5, s32 arg6, s32 arg7) {
    EffectKind20 *effect;

    effect = effectAllocate(1, 0x20, 0x20);
    if (effect != ((void *)0)) {
        effect->value0C = arg0;
        effect->value0D = arg1;
        effect->value0E = arg2;
        effect->value0F = arg3;
        effect->value10 = arg4;
        effect->value11 = arg5;
        effect->value14 = arg6;
        effect->value18 = 0;
        effect->value1C = arg7;
    }
}

#include "shared/bt_records.h"
#include "shared/bt_externs.h"

void effectUpdateColorFade(Unknown800F30C8 *effect, s32 *state) {
    Unknown800F30C8 *next;
    s32 mode;

    if (++effect->value18 < effect->value14) {
        return;
    }
    *state = 2;
    mode = effect->value1C;
    switch (mode) {
    case 0:
        return;
    case 1: {
        u8 a = effect->value0C[3];
        u8 b = effect->value0C[4];
        u8 c = effect->value0C[5];
        u8 d = effect->value0C[0];
        u8 e = effect->value0C[1];
        u8 g = effect->value0C[2];
        s32 duration = effect->value14;

        next = effectAllocate(1, 0x20, 0x20);
        if (next == 0) {
            return;
        }
        next->value0C[0] = a;
        next->value0C[1] = b;
        next->value0C[2] = c;
        next->value0C[3] = d;
        next->value0C[4] = e;
        next->value0C[5] = g;
        next->value14 = duration;
        next->value18 = 0;
        next->value1C = mode;
        break;
    }
    case 2: {
        u8 r = randomNext();
        u8 g = randomNext();
        u8 b = randomNext();
        u8 a = effect->value0C[3];
        u8 c = effect->value0C[4];
        u8 d = effect->value0C[5];
        s32 duration = effect->value14;
        s32 nextMode = effect->value1C;

        next = effectAllocate(1, 0x20, 0x20);
        if (next == 0) {
            return;
        }
        next->value0C[0] = a;
        next->value0C[1] = c;
        next->value0C[2] = d;
        next->value0C[3] = r;
        next->value0C[4] = g;
        next->value0C[5] = b;
        next->value14 = duration;
        next->value18 = 0;
        next->value1C = nextMode;
        break;
    }
    }
}
void videoInterpolateFadeColor(Unknown800F3234 *fade) {
    s32 elapsed = fade->value18;
    s32 duration = fade->value14;

    videoSetFadeColor((u8)(fade->value0C + ((fade->value0F - fade->value0C) * elapsed) / duration),
                  (u8)(fade->value0D + ((fade->value10 - fade->value0D) * elapsed) / duration),
                  (u8)(fade->value0E + ((fade->value11 - fade->value0E) * elapsed) / duration));
}

typedef struct Record800F3344A {
    u8 reserved00[0xC];
    f32 value0C;
    f32 value10;
    f32 value14;
    f32 value18;
    f32 value1C;
    f32 value20;
    s16 value24;
    s16 value26;
    s8 value28;
    u8 reserved29[0x3];
    s32 value2C;
} Record800F3344A;

typedef struct Record800F3344B {
    f32 value00;
    f32 value04;
    f32 value08;
} Record800F3344B;

s32 effectSpawnKind0F(void *arg0, u16 arg1, s8 arg2, s32 arg3) {
    Record800F3344B *arg0Record = arg0;
    f32 temp_f20;
    f32 temp_f20_2;
    f32 temp_f24;
    f32 temp_f26;
    u32 temp_s0;
    Record800F3344A *temp_v0;

    temp_v0 = effectAllocate(1U, 0xF, 0x30);
    if (temp_v0 == NULL) {
        return -1;
    }
    temp_s0 = arg1;
    temp_f26 = D_80074ED4;
    temp_v0->value28 = arg2;
    temp_f20 = angleSin(temp_s0);
    temp_f24 = ((const f32 *)&D_80074ED4)[1];
    temp_v0->value18 = temp_f20 * temp_f24 * (randomFloatScaled(temp_f26) + ((const f32 *)&D_80074ED4)[2]);
    temp_v0->value1C = (randomFloatScaled(((const f32 *)&D_80074ED4)[3]) + ((const f32 *)&D_80074ED4)[4]) * ((const f32 *)&D_80074ED4)[5];
    temp_f20_2 = angleCos(temp_s0);
    temp_v0->value20 = temp_f20_2 * temp_f24 * (randomFloatScaled(temp_f26) + ((const f32 *)&D_80074ED4)[2]);
    temp_v0->value0C = arg0Record->value00;
    temp_v0->value10 = arg0Record->value04;
    temp_v0->value14 = arg0Record->value08;
    temp_v0->value26 = 0;
    temp_v0->value24 = 0x50;
    temp_v0->value2C = arg3;
    return 0;
}
