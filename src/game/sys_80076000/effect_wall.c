#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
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

void effectKind20Update(EffectKind17 *arg0, s32 *arg1) {
    if (arg0->strength <= 0) {
        *arg1 = 2;
        spatialRecordRemove(arg0->record);
    }
}

#include "game/mapped_data.h"
#include "span_1000/code_8008f4ec.h"

void *effectSpawnKind17(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    EffectKind17 *effect;

    effect = effectAllocate(1U, 0x17, 0x24);
    if (effect == NULL) {
        return NULL;
    } else {
        effect->x = (f32) arg0;
        effect->z = (f32) arg1;
        effect->owner = arg2;
        effect->strength = arg3;
        effect->shieldedEffect = arg4;
        effect->record = spatialRecordInsert((s32) effect, arg0, arg1, -0x55, 0x55, -0x55, 0x55, 4, 0);
        return effect;
    }
}

#include <PR/abi.h>
#include "shared/bt_callback_state.h"
#include "game/sys_80076000.h"



              /* size 0x0 */

void callbackStateClear(struct EffectKind17 *arg0) {
    ((arg0))->strength = 0;
}

void effectWallSyncBox(EffectKind17 *effect, void *sender, s32 *index)
{
    QueryBox box;
    box = D_803B8254[*index].box;
    effect->x = box.x;
    effect->z = box.z;
    spatialSampleMotionAt(effect->record, box.x, box.z, box.heading);
    spatialRecordSetBounds(&D_803B8254[effect->record], box.minX * D_80074E00, box.maxX * D_80074E00,
        box.minZ * D_80074E00, box.maxZ * D_80074E00);
}

s32 effectWallHandleHit(EffectKind17 *wall, void *sender, HitReport *hit, void *output) {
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
    if (hit->player != wall->owner) {
        point[1] = hit->position.x + angleSin(hit->heading);
        point[0] = hit->position.z + angleCos(hit->heading);
        spatialIndexGetCorners(wall->record, corners);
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
        halfAngle = (s32) (hit->heading + (angle & 0xFFFF) + 0x8000) >> 1;
        (*(s32 *)((u8 *)(output) + 0)) = 7;
        (*(s16 *)((u8 *)(output) + 0xC)) = (s16) (((halfAngle & 0xFFFF) * 2) - hit->heading);
        offset.x = hit->position.x - wall->x;
        offset.y = hit->position.y;
        offset.z = hit->position.z - wall->z;
        effectSpawnKind18((EffectHeader *)wall->shieldedEffect, &offset, (halfAngle + 0x4000) & 0xFFFF);
        soundSetVolumeByNearestPlayer(0x21, hit->position.x, hit->position.z);
        remaining = wall->strength - hit->damage;
        wall->strength = remaining;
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
        effectWallHandleHit(effect, sender, (HitReport *)index, output);
        break;
    case 5:
    box = D_803B8254[*index].box;
    effect->x = box.x;
    effect->z = box.z;
    spatialSampleMotionAt(effect->record, box.x, box.z, box.heading);
    spatialRecordSetBounds(&D_803B8254[effect->record], box.minX * D_80074E04, box.maxX * D_80074E04,
        box.minZ * D_80074E04, box.maxZ * D_80074E04);
        break;
    case 4:
        effect->strength = 0;
        break;
    }
}

#include "shared/bt_span_1000_code_8008b1f0.h"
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

#include "game/effect_drawing.h"

/**
 * Draw the flash on a shield where a shot hit it.
 * @param object the flash |
 */
void effectKind18Draw(void *object) {
    PointZX point;
    Vec3f position;
    u8 env[4];
    u8 prim[4];
    Vec3f offset;
    ViewMatrix matrix = {
        {
            { 1.0f, 0.0f, 0.0f, 0.0f },
            { 0.0f, 1.0f, 0.0f, 0.0f },
            { 0.0f, 0.0f, 1.0f, 0.0f },
            { 0.0f, 0.0f, 0.0f, 1.0f },
        },
        NULL,
    };
    EffectKind18 *effect = object;
    EffectMatrix16 rotated;
    u32 commands[4];
    Scene *scene;
    f32 phase;
    f32 size;

    if (effect->ownerSerial != effect->owner->serial) {
        effect->frame = 16;
    } else {
        matrix.fixed = NULL;
        if (D_802C3804[effect->owner->kind].callback) {
            D_802C3804[effect->owner->kind].callback((QueryResult *)effect->owner, (QueryObject *)effect, 6, NULL, &offset);
        }
        position.x = offset.x + effect->position.x;
        position.y = offset.y + effect->position.y;
        position.z = offset.z + effect->position.z;
        if (effect->frame > 6) {
            phase = (effect->frame - 6) / 10.0f;
            size = (1.0f - phase) * 48.0f;
            colorLerpRgba(env, &D_auto_80139604, &D_auto_80139608, phase);
            colorLerpRgba(prim, &D_auto_80139604, &D_auto_80139608, phase);
        } else {
            phase = effect->frame / 6.0f;
            size = phase * 48.0f;
            colorLerpRgba(env, &D_auto_80139600, &D_auto_80139604, phase);
            colorLerpRgba(prim, &D_auto_80139600, &D_auto_80139604, phase);
        }
        vec3CopyToUnk30(&matrix, &position);
        matrixRotateZByAngle((EffectMatrix16 *)&matrix, &rotated, (u32)(effect->frame * (65536.0f / 36.0f)));
        matrixRotateYByAngle(rotated.m, matrix.matrix, effect->angle);
        matrixScaleRows(matrix.matrix, size, size, size);
        scene = sceneGet();
        point.x = position.x;
        point.z = position.z;
        commands[0] = 0xFA000000;
        commands[1] = ((u32)prim[0] << 24) | ((u32)prim[1] << 16) | ((u32)prim[2] << 8) | prim[3];
        commands[2] = 0xFB000000;
        commands[3] = ((u32)env[0] << 24) | ((u32)env[1] << 16) | ((u32)env[2] << 8) | env[3];
        sceneQueueDrawForVisibleViews((s32)scene, D_auto_802D5AB6, (s32)&matrix, 0, 4, 0, (s32)commands, 2, &point, size);
        effect->frame++;
    }
}
INCLUDE_ASM("span_1000", func_800F29EC);

s32 effectSpawnKind0E(f32 *origin, u16 heading, u8 player, s32 owner) {
    f32 velocity;
    f32 speed;
    u32 angle;
    EffectKind0E *effect;

    effect = effectAllocate(1U, 0xE, 0x34);
    angle = heading & 0xFFFF;
    if (!effect) {
        return -1;
    }
    speed = D_80074E70;
    effect->player = player;
    velocity = angleSin(angle) * speed;
    effect->velocity[1] = (f32) D_auto_80074E74;
    effect->velocity[0] = velocity;
    effect->velocity[2] = (f32) (angleCos(angle) * speed);
    effect->pos[0] = origin[0];
    effect->pos[1] = origin[1];
    effect->pos[2] = origin[2];
    effect->timer = 0xC8;
    effect->angle = 0;
    effect->ignore = owner;
    effect->sound = -1;
    soundPlayEffectSlot(0x14, 0);
    return 0;
}

#include "shared/bt_span_1000_code_8008b1f0.h"

s32 soundStopSlot(s32);
#include "game/world_data.h"

/**
 * Slow a rolling grenade by a part of its ground speed.
 * @param effect the effect
 * @param drag the part of the speed to lose
 */
static inline void grenadeSlow(EffectKind0E *effect, f32 drag) {
    effect->velocity[0] -= effect->velocity[0] * drag;
    effect->velocity[2] -= effect->velocity[2] * drag;
}

/**
 * Move a rolling grenade one step: count down to the blast, fall, bounce off the ground and off walls, and lose
 * speed.
 * @param effect the grenade
 * @param state gets 2 when it blows up
 */
void effectKind0EUpdate(EffectKind0E *effect, s32 *state) {
    Vec3f next;
    PointZX start, end;
    SegmentHit hit;
    f32 dot;

    if (--effect->timer == 50) {
        effect->sound = soundPlayEffectSlot(20, 0);
    }
    if (effect->timer == 0) {
        value802C13F0Set(effect->player);
        soundStopSlot(effect->sound);
        effectSpawnKind26((Vec3f *)effect->pos, 8);
        soundPlayEffectSlot(11, 0);
        *state = 2;
    }
    effect->angle += 0x800;
    effect->velocity[1] -= D_80074E78;
    next.x = effect->pos[0] + effect->velocity[0];
    next.z = effect->pos[2] + effect->velocity[2];
    effect->pos[1] += effect->velocity[1];
    if (effect->pos[1] <= D_auto_80074E7C) {
        effect->velocity[1] = -effect->velocity[1];
        effect->velocity[0] -= effect->velocity[0] * D_auto_80074E80;
        effect->velocity[2] -= effect->velocity[2] * D_auto_80074E80;
        effect->pos[1] = D_auto_80074E7C;
        if (effect->velocity[1] > D_auto_80074E84) {
            soundSetVolumeByNearestPlayer(26, effect->pos[0], effect->pos[2]);
        }
    } else {
        effect->velocity[0] -= effect->velocity[0] * D_auto_80074E88;
        effect->velocity[2] -= effect->velocity[2] * D_auto_80074E88;
    }
    start.x = effect->pos[0];
    start.z = effect->pos[2];
    end.x = next.x;
    end.z = next.z;
    if (spatialRayCast(&start.z, &end.z, 16, &hit.object, effect->ignore)) {
        dot = hit.normalX * -effect->velocity[0] + hit.normalZ * -effect->velocity[2];
        effect->velocity[0] = (dot * hit.normalX + effect->velocity[0]) * 2.0f - effect->velocity[0];
        effect->velocity[2] = (dot * hit.normalZ + effect->velocity[2]) * 2.0f - effect->velocity[2];
        effect->angle = -effect->angle;
        effect->ignore = -1;
        effect->velocity[0] -= effect->velocity[0] * D_auto_80074E8C;
        effect->velocity[2] -= effect->velocity[2] * D_auto_80074E8C;
    } else {
        effect->pos[0] = next.x;
        effect->pos[2] = next.z;
    }
}
void effectDrawRotatedModel(void *arg0) {
    f32 point[2];
    ViewMatrix matrix;
    f32 cosine;
    f32 sine;
    s32 scene;

    matrix = D_80074E90;
    sine = angleSin((*(u16 *)((u8 *)(arg0) + 0x26)));
    cosine = angleCos((*(u16 *)((u8 *)(arg0) + 0x26)));
    vec3CopyToUnk30(matrix.matrix, arg0 + 0xC);
    matrix.matrix[0][0] = cosine;
    matrix.matrix[2][2] = cosine;
    matrix.matrix[2][0] = sine;
    matrix.matrix[0][2] = -sine;
    scene = (s32)sceneGet();
    point[1] = (*(f32 *)((u8 *)(arg0) + 0xC));
    point[0] = (*(f32 *)((u8 *)(arg0) + 0x14));
    sceneDrawModelIfVisible(scene, D_auto_802D5A7A, (s32)&matrix, 3, 0, point);
}
#include "shared/bt_records.h"
#include "shared/bt_externs.h"

void effectSpawnKind19(u8 red, u8 green, u8 blue, s32 frameLimit, s32 player)
{
    EffectKind19 *effect;

    effect = effectAllocate(1, 0x19, sizeof(EffectKind19));
    if (effect != 0) {
        effect->red = red;
        effect->green = green;
        effect->blue = blue;
        effect->frameLimit = frameLimit;
        effect->frame = 0;
        effect->player = player;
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
            flag = playerGetRecord(0)->viewDisplayList == (s32)&D_auto_010001E0;
        }
        colorSet801257F0(fade->red, fade->green, fade->blue, ~((fade->elapsed << 8) / fade->duration), flag);
    } else {
        colorTableSetRgba(fade->red, fade->green, fade->blue, ~((fade->elapsed << 8) / fade->duration), slot);
    }
}
#include "shared/bt_span_1000_code_800f29f0.h"







#include "span_1000/code_8008f4ec.h"


     /* extern */

/** Fade the screen from one color to another. */
void effectSpawnKind20(u8 fromRed, u8 fromGreen, u8 fromBlue, u8 toRed, u8 toGreen, u8 toBlue, s32 duration, s32 mode) {
    EffectKind20 *effect;

    effect = effectAllocate(1, 0x20, 0x20);
    if (effect != ((void *)0)) {
        effect->from[0] = fromRed;
        effect->from[1] = fromGreen;
        effect->from[2] = fromBlue;
        effect->to[0] = toRed;
        effect->to[1] = toGreen;
        effect->to[2] = toBlue;
        effect->duration = duration;
        effect->elapsed = 0;
        effect->mode = mode;
    }
}

#include "shared/bt_records.h"
#include "shared/bt_externs.h"

void effectUpdateColorFade(EffectKind20 *effect, s32 *state) {
    EffectKind20 *next;
    s32 mode;

    if (++effect->elapsed < effect->duration) {
        return;
    }
    *state = 2;
    mode = effect->mode;
    switch (mode) {
    case 0:
        return;
    case 1: {
        u8 a = effect->to[0];
        u8 b = effect->to[1];
        u8 c = effect->to[2];
        u8 d = effect->from[0];
        u8 e = effect->from[1];
        u8 g = effect->from[2];
        s32 duration = effect->duration;

        next = effectAllocate(1, 0x20, 0x20);
        if (next == 0) {
            return;
        }
        next->from[0] = a;
        next->from[1] = b;
        next->from[2] = c;
        next->to[0] = d;
        next->to[1] = e;
        next->to[2] = g;
        next->duration = duration;
        next->elapsed = 0;
        next->mode = mode;
        break;
    }
    case 2: {
        u8 r = randomNext();
        u8 g = randomNext();
        u8 b = randomNext();
        u8 a = effect->to[0];
        u8 c = effect->to[1];
        u8 d = effect->to[2];
        s32 duration = effect->duration;
        s32 nextMode = effect->mode;

        next = effectAllocate(1, 0x20, 0x20);
        if (next == 0) {
            return;
        }
        next->from[0] = a;
        next->from[1] = c;
        next->from[2] = d;
        next->to[0] = r;
        next->to[1] = g;
        next->to[2] = b;
        next->duration = duration;
        next->elapsed = 0;
        next->mode = nextMode;
        break;
    }
    }
}
void videoInterpolateFadeColor(EffectKind20 *fade) {
    s32 elapsed = fade->elapsed;
    s32 duration = fade->duration;

    videoSetFadeColor((u8)(fade->from[0] + ((fade->to[0] - fade->from[0]) * elapsed) / duration),
                  (u8)(fade->from[1] + ((fade->to[1] - fade->from[1]) * elapsed) / duration),
                  (u8)(fade->from[2] + ((fade->to[2] - fade->from[2]) * elapsed) / duration));
}

s32 effectSpawnKind0F(void *arg0, u16 arg1, s8 arg2, s32 arg3) {
    Vec3f *arg0Record = arg0;
    f32 temp_f20;
    f32 temp_f20_2;
    f32 temp_f24;
    f32 temp_f26;
    u32 temp_s0;
    GrenadeEffect *temp_v0;

    temp_v0 = effectAllocate(1U, 0xF, 0x30);
    if (temp_v0 == NULL) {
        return -1;
    }
    temp_s0 = arg1;
    temp_f26 = D_80074ED4;
    temp_v0->owner = arg2;
    temp_f20 = angleSin(temp_s0);
    temp_f24 = ((const f32 *)&D_80074ED4)[1];
    temp_v0->vx = temp_f20 * temp_f24 * (randomFloatScaled(temp_f26) + ((const f32 *)&D_80074ED4)[2]);
    temp_v0->vy = (randomFloatScaled(((const f32 *)&D_80074ED4)[3]) + ((const f32 *)&D_80074ED4)[4]) * ((const f32 *)&D_80074ED4)[5];
    temp_f20_2 = angleCos(temp_s0);
    temp_v0->vz = temp_f20_2 * temp_f24 * (randomFloatScaled(temp_f26) + ((const f32 *)&D_80074ED4)[2]);
    temp_v0->x = arg0Record->x;
    temp_v0->y = arg0Record->y;
    temp_v0->z = arg0Record->z;
    temp_v0->spin = 0;
    temp_v0->timer = 0x50;
    temp_v0->ignore = arg3;
    return 0;
}
