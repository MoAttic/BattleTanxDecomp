#include "game/scene_records.h"
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800e9538.h"
#include "span_1000/code_8008f4ec.h"
#include "shared/bt_span_1000_code_8008011c.h"
#include "shared/bt_span_1000_code_800f29f0.h"
#include "include_asm.h"

INCLUDE_DATA("span_1000", D_800F2004);

#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_8008011c.h"
#include "shared/bt_span_1000_code_80091a60.h"
#include "shared/bt_unit.h"
#include "span_1000/code_8008f4ec.h"
#include "shared/bt_externs.h"
static inline void releaseGate(EffectKind21 *effect)
{
    SceneObject *object = &sceneGet()->objects[effect->slot];
    if ((object->flags & 15) == 15) object->flags &= 240;
    effectMoveToFreeList(effect);
}
void effectGateHandleEvent(EffectKind21 *effect, void *sender, void *input, void *output)
{
    struct QueryResult *message = sender;
    s32 *result = output;
    CombatUnit *unit;
    s32 now;
    switch (message->kind) {
    case 2:
    case 12:
    case 22:
    case 34:
        if (effect->flags & 4) break;
        effect->flags |= 2;
        releaseGate(effect);
        *result = 0;
        break;
    case 0:
        if (effect->hits != 0) {
            unit = message->object;
            unit->value3D0 -= 6.0;
            if (effect->hits & 1) unit->value3D4 -= 2.0f;
            else unit->value3D4 += 2.0f;
            effect->hits--;
            if (effect->hits == 0) modeFlagsClear(effect->motion, 0x10);
            *result = 0;
            break;
        }
        if (effect->count == 0) {
            releaseGate(effect);
            effect->flags |= 4;
            sceneGet()->objects[effect->slot].flags &= 15;
            now = D_801B4AA8;
            if (effect->lastTick + 10 < now) {
                *result = 5;
                effect->lastTick = now;
                break;
            }
        } else {
            now = D_801B4AA8;
            if (effect->lastTick + 10 < now) {
                *result = 4;
                effect->lastTick = now;
                break;
            }
        }
        *result = 1;
        break;
    default:
        *result = 1;
        break;
    }
}

INCLUDE_RODATA("span_1000", D_80074D20);
INCLUDE_DATA("span_1000", D_80074D28);
void effectReportObjectPosition(void *arg0, s32 unused1, s32 unused2, void *arg3) {
    void *temp_v0;

    if (!((*(u8 *)((u8 *)(arg0) + 0xC)) & 4)) {
        (*(s8 *)((u8 *)(arg3) + 0)) = 1;
        temp_v0 = (*(s32 *)((u8 *)(sceneGet()) + 0x568)) + ((*(s32 *)((u8 *)(arg0) + 0x20)) * 0x58);
        (*(f32 *)((u8 *)(arg3) + 8)) = (f32) (*(f32 *)((u8 *)(temp_v0) + 0x4C));
        (*(f32 *)((u8 *)(arg3) + 4)) = (f32) (*(f32 *)((u8 *)(temp_v0) + 0x48));
    }
}
void effectGateHandleHitA(EffectKind21 *effect, void *sender, void *input, void *output) {
    SceneObject *object;
    f32 *point = input;
    f32 dx, dz;

    if (effect->flags & 4) {
        return;
    }
    effect->flags |= 3;
    object = &sceneGet()->objects[effect->slot];
    dx = point[1] - object->x;
    dz = point[0] - object->z;
    if ((dx != 0.0f) | (dz != 0.0f)) {
        effect->flags |= 8;
        if (-dx < 0.0f) {
            effect->heading = -angleFromRadiansLookup(-dz / sqrtf(dx * dx + dz * dz));
        } else {
            effect->heading = angleFromRadiansLookup(-dz / sqrtf(dx * dx + dz * dz));
        }
    }
    releaseGate(effect);
}
void effectGateHandleHitB(EffectKind21 *effect, void *sender, void *input) {
    SceneObject *object;
    f32 *point = input;
    f32 dx, dz;

    if (effect->flags & 4) {
        return;
    }
    effect->flags |= 3;
    object = &sceneGet()->objects[effect->slot];
    dx = point[1] - object->x;
    dz = point[0] - object->z;
    if ((dx != 0.0f) | (dz != 0.0f)) {
        effect->flags |= 8;
        if (-dx < 0.0f) {
            effect->heading = -angleFromRadiansLookup(-dz / sqrtf(dx * dx + dz * dz));
        } else {
            effect->heading = angleFromRadiansLookup(-dz / sqrtf(dx * dx + dz * dz));
        }
    }
    releaseGate(effect);
}
#include "shared/bt_span_1000_code_8008011c.h"
#include "shared/bt_span_1000_code_8008b1f0.h"
#include "game/sys_80076000.h"
void effectKind21Report(EffectKind21 *effect, void *sender, u32 message, void *input, PositionReport *report)
{
    SceneObject *object;
    switch (message) {
    case 0:
        effectGateHandleEvent(effect, sender, input, report);
        return;
    case 2:
        if (!(effect->flags & 4)) {
            report->valid = 1;
            object = &sceneGet()->objects[effect->slot];
            report->x = object->x;
            report->z = object->z;
        }
        return;
    case 3:
        effectGateHandleHitA(effect, 0, input, 0);
        return;
    case 7:
        effectGateHandleHitB(effect, sender, input);
        break;
    }
}

#include <ultra64.h>
#include "game/sys_80076000.h"
void effectTickSoundTimer(EffectKind0C *effect, s32 *state)
{
    f32 remaining = effect->remaining - D_80074D20;
    s32 sound;

    effect->remaining = remaining;
    if (remaining <= 0.0f) {
        sound = effect->sound;
        if (sound != -1) {
            soundPlayEffectSlot(sound, 0);
        }
        *state = 2;
    }
}

#ifdef NON_MATCHING
typedef struct BeamSegment {
    EffectHeader header;
    Vec3f position;
    u16 angle;
    f32 length;
} BeamSegment;

void sceneQueueQuadForVisibleViews(s32, s32, s32, s32, s32, void *, s32);

void effectKind0CDraw(BeamSegment *effect) {
    EffectMatrix16 matrix = D_80074D28;
    EffectMatrix16 rotated = D_auto_80074D68;
    f32 corners[4][2];
    Scene *scene;

    matrix.m[2][2] = effect->length;
    matrixRotateYByAngle(matrix.m, rotated.m, effect->angle);
    rotated.m[3][0] = effect->position.x;
    rotated.m[3][1] = effect->position.y;
    rotated.m[3][2] = effect->position.z;
    scene = sceneGet();
    corners[0][0] = corners[3][0] = effect->position.z;
    corners[0][1] = corners[1][1] = effect->position.x;
    corners[2][1] = corners[3][1] = effect->position.x + angleSin(effect->angle) * effect->length;
    corners[1][0] = corners[2][0] = effect->position.z + angleCos(effect->angle) * effect->length;
    sceneQueueQuadForVisibleViews((s32)scene, D_auto_802D5A44, (s32)&rotated, 3, 0, corners, 4);
}

void effectKind04Spawn(void *, f32, f32, s32, s32);
#include "game/contact_data.h"

s32 effectKind0CSpawn(void *spawnArgs, u16 arg1, u8 arg2, s16 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7) {
    struct {
        f32 sp20;
        f32 sp24;
        f32 sp28;
        f32 sp2C;
        u8 reserved30[24];
        f32 sp48;
        f32 sp4C;
        f32 sp50;
        u16 sp54;
        u8 reserved56[2];
        s32 sp58;
        s32 sp5C;
        u8 sp60;
        u8 reserved61[7];
        s32 sp68;
        s32 sp6C;
        s32 sp70;
        s32 sp74;
        f32 sp78;
        f32 sp7C;
        f32 sp80;
        u8 reserved84[8];
        s32 *sp8C;
        u8 tail[32];
    } local;
    struct { u32 object; f32 x, y, z, normalX, normalZ; } hit;
    QueryObject *temp_v0;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f20;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f4;
    f32 temp_f6;
    s32 temp_s2;
    s32 temp_v1;
    s32 var_s3;
    s32 var_s5;
    s32 var_s7;
    s8 temp_s4;
    u32 temp_a0;
    u32 temp_s0;
    u32 temp_s0_2;
    u32 temp_s0_3;

    var_s3 = 0;
    if ((arg5 <= 0) || (temp_v0 = effectAllocate(1U, 0xC, 0x2C), (temp_v0 == NULL))) {
        return -1;
    }
    (*(s16 *)((u8 *)(temp_v0) + 0x18)) = (s16) (arg1 + 0x8000);
    (*(u8 *)((u8 *)(temp_v0) + 0x28)) = arg2;
    (*(s32 *)((u8 *)(temp_v0) + 0x24)) = -1;
    temp_f20 = D_80074DBC;
    local.sp24 = (*(f32 *)((u8 *)(spawnArgs) + 0));
    temp_s0 = arg1 & 0xFFFF;
    local.sp20 = (*(f32 *)((u8 *)(spawnArgs) + 8));
    local.sp2C = local.sp24 + (angleSin(temp_s0) * temp_f20);
    temp_f2 = local.sp20 + (angleCos(temp_s0) * temp_f20);
    local.sp8C = &local.sp68;
    local.sp28 = temp_f2;
    do {
        var_s5 = spatialRayCast(&local.sp20, &local.sp28, 4, &hit.object, arg6);
        if (var_s5 != 0) {
            if (hit.object < 4U) {
                var_s3 = 1;
                hit.y = (*(f32 *)((u8 *)(spawnArgs) + 4));
                if (hit.object != 1) {
                    effectKind04Spawn(&hit.x, hit.normalZ, hit.normalX, hit.object, sceneTableEntryResolve());
                }
                if (hit.object == 2) {
                    playerShowTimedMessage(playerGetRecord((u16) (*(u8 *)((u8 *)(temp_v0) + 0x28))), 0x25, 3.0f);
                }
            } else {
                local.sp68 = (*(s32 *)((u8 *)(&D_auto_80074DAC) + 0));
                local.sp6C = (*(s32 *)((u8 *)(&D_auto_80074DAC) + 4));
                local.sp70 = (*(s32 *)((u8 *)(&D_auto_80074DAC) + 8));
                local.sp74 = (*(s32 *)((u8 *)(&D_auto_80074DAC) + 0xC));
                local.sp48 = hit.x;
                local.sp54 = arg1;
                local.sp5C = arg2 & 0xFF;
                local.sp58 = arg4;
                local.sp60 = (u8) arg7;
                local.sp50 = hit.z;
                local.sp4C = (*(f32 *)((u8 *)(spawnArgs) + 4));
                temp_v1 = (*(s32 *)((u8 *)(hit.object) + 8));
                if (D_802C3804[temp_v1].callback != NULL) {
                    D_802C3804[temp_v1].callback((QueryResult *) hit.object, temp_v0, 0, &local.sp48, local.sp8C);
                }
                switch (local.sp68) {
                case 0:
                    var_s3 = 1;
                    break;
                case 1:
                    local.sp24 = hit.x + angleSin(temp_s0);
                    temp_f4 = local.sp24 - local.sp2C;
                    temp_f6 = hit.z + angleCos(temp_s0);
                    temp_f2_2 = temp_f6 - local.sp28;
                    var_s5 = 0;
                    local.sp20 = temp_f6;
                    if (((temp_f4 * temp_f4) + (temp_f2_2 * temp_f2_2)) < D_auto_80074DC0) {
                        var_s3 = 1;
                    }
                    break;
                case 2:
                    hit.y = (*(f32 *)((u8 *)(spawnArgs) + 4));
                    var_s3 = 1;
                    effectKind04Spawn(&hit.x, hit.normalZ, hit.normalX, hit.object, sceneTableEntryResolve());
                    break;
                case 7:
                    local.sp7C = (*(f32 *)((u8 *)(spawnArgs) + 4));
                    local.sp78 = hit.x + angleSin((u32) (u16) local.sp74);
                    local.sp80 = hit.z + angleCos((u32) (u16) local.sp74);
                    effectKind0CSpawn(&local.sp78, (u16) local.sp74, 0xFFU, arg3, arg4, arg5 - 1, -1, (s32) (u8) arg7);
                    var_s5 = 0;
                    var_s3 = 1;
                    local.sp2C = hit.x;
                    local.sp28 = hit.z;
                    break;
                }
            }
        } else {
            var_s3 = 1;
        }
    } while (var_s3 == 0);
    if (var_s5 != 0) {
        hit.y = (*(f32 *)((u8 *)(spawnArgs) + 4));
        effectSpawnKind26((Unknown800ED8C0 *) &hit.x, (s32) arg3);
        if (arg3 == 8) {
            (*(s32 *)((u8 *)(temp_v0) + 0x24)) = 0xB;
        }
        local.sp2C = hit.x;
        local.sp28 = hit.z;
        if (arg5 >= 0x11) {
            if (hit.normalZ < 0.0f) {
                var_s7 = -angleFromRadiansLookup(hit.normalX);
            } else {
                var_s7 = angleFromRadiansLookup(hit.normalX);
            }
            temp_s4 = arg2 & 0xFF;
            temp_s0_2 = ((var_s7 + (randomNext() & 0x1FFF)) - 0x1000) & 0xFFFF;
            temp_a0 = temp_s0_2;
            local.sp4C = (*(f32 *)((u8 *)(spawnArgs) + 4));
            local.sp48 = hit.x + angleSin(temp_a0);
            local.sp50 = hit.z + angleCos(temp_s0_2);
            temp_s2 = arg5 - 1;
            effectSpawnKind0D(&local.sp48, (s16) temp_s0_2, temp_s4, arg3, arg4, temp_s2, arg6, randomNext() % 3);
            temp_s0_3 = ((var_s7 + (randomNext() & 0xFFF)) - 0x800) & 0xFFFF;
            local.sp48 = hit.x + angleSin(temp_s0_3);
            local.sp50 = hit.z + angleCos(temp_s0_3);
            effectSpawnKind0D(&local.sp48, (s16) temp_s0_3, temp_s4, arg3, arg4, temp_s2, arg6, randomNext() % 3);
        }
    }
    temp_f2_3 = local.sp2C - (*(f32 *)((u8 *)(spawnArgs) + 0));
    temp_f0 = local.sp28 - (*(f32 *)((u8 *)(spawnArgs) + 8));
    temp_f0_2 = sqrtf((temp_f2_3 * temp_f2_3) + (temp_f0 * temp_f0));
    (*(f32 *)((u8 *)(temp_v0) + 0x20)) = temp_f0_2;
    (*(f32 *)((u8 *)(temp_v0) + 0x1C)) = temp_f0_2;
    (*(f32 *)((u8 *)(temp_v0) + 0xC)) = local.sp2C;
    (*(f32 *)((u8 *)(temp_v0) + 0x10)) = (f32) (*(f32 *)((u8 *)(spawnArgs) + 4));
    (*(f32 *)((u8 *)(temp_v0) + 0x14)) = local.sp28;
    return 0;
}
#else
INCLUDE_ASM("span_1000", effectKind0CDraw);
INCLUDE_ASM("span_1000", effectKind0CSpawn);
#endif
#include "shared/bt_span_1000_code_8008b1f0.h"
#include "game/sys_80076000.h"
#include "span_1000/code_8008f4ec.h"





s32 effectSpawnKind0D(f32 *pos, s16 value18, s8 value1A, s16 value1C, s32 value20, s32 value24,
                         s32 value28, s32 value2C)
{
    EffectKind0D *effect;

    effect = effectAllocate(1, 0xD, sizeof(EffectKind0D));
    if (effect == 0) {
        return -1;
    }
    effect->value0C = pos[0];
    effect->value10 = pos[1];
    effect->value14 = pos[2];
    effect->value18 = value18;
    effect->value1A = value1A;
    effect->value1C = value1C;
    effect->value20 = value20;
    effect->value24 = value24;
    effect->value28 = value28;
    effect->value2C = value2C;
    return 1;
}

#include "shared/bt_records.h"
#include "shared/bt_externs.h"

void effectTickSpawnDelay(Unknown800F1670 *spawn, s32 *state)
{
    if (spawn->value2C == 0) {
        effectKind0CSpawn(spawn->value0C, spawn->value18, spawn->value1A, spawn->value1C, spawn->value20,
                      spawn->value24, spawn->value28, 1);
        *state = 2;
        return;
    }
    spawn->value2C--;
}
#include "game/sys_80076000.h"
void effectKind23Update(EffectKind23 *effect, s32 *state)
{
    effect->age--;
    if (effect->age == 0) {
        *state = 2;
    }
}

#ifdef NON_MATCHING

void effectKind23Draw(EffectKind23 *effect) {
    EffectMatrix16 matrix = D_auto_80074D68;
    f32 width = D_80074DC4;
    f32 length = width;
    s32 half, i;
    Scene *scene;
    u32 color[2];
    u8 region;

    if (effect->mode == 0) {
        half = (u32)effect->life >> 1;
        if (effect->age < half) {
            return;
        }
        width = (f32)effect->age / effect->life * D_auto_80074DC8 + D_auto_80074DD0;
        length = (f32)(effect->life - effect->age) / half;
    } else if (effect->mode == 1) {
        length = D_auto_80074DD8;
        width = (f32)effect->age / effect->life;
    }
    for (i = 0; i < 3; i++) {
        matrix.m[0][i] = effect->axisA[i] * width;
        matrix.m[1][i] = effect->axisB[i] * width;
    }
    matrix.m[2][0] = length * (effect->end.x - effect->position.x);
    matrix.m[2][1] = length * (effect->end.y - effect->position.y);
    matrix.m[2][2] = length * (effect->end.z - effect->position.z);
    matrix.m[3][0] = effect->position.x;
    matrix.m[3][1] = effect->position.y;
    matrix.m[3][2] = effect->position.z;
    scene = sceneGet();
    color[0] = 0xFA000000;
    color[1] = ((u32)effect->red << 24) | ((u32)effect->green << 16) |
               ((u32)effect->blue << 8) | 255;
    region = sceneSphereVisibleMask((Unknown8008488CPart1 *)scene, effect->position.x, effect->position.z, 1.0f);
    sceneQueueModelPartsMasked(scene, D_auto_802D5A44, &matrix, 3, 0, region, color, 1, &D_80125808);
}

void effectKind23Spawn(f32 *origin, f32 *position, s32 arg2, s32 arg3, u8 byte0, u8 byte1, u8 byte2) {
    f32 sp10;
    f32 sp14;
    f32 sp18;
    f32 sp20;
    f32 sp24;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f2;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f6;
    f32 temp_f6_2;
    void *temp_v0;

    temp_v0 = effectAllocate(1, 0x23, 0x44);
    if (temp_v0 != NULL) {
        (*(f32 *)((u8 *)(temp_v0) + 0xC)) = (f32) (*(f32 *)((u8 *)(origin) + 0));
        (*(f32 *)((u8 *)(temp_v0) + 0x10)) = (f32) (*(f32 *)((u8 *)(origin) + 4));
        (*(f32 *)((u8 *)(temp_v0) + 0x14)) = (f32) (*(f32 *)((u8 *)(origin) + 8));
        (*(f32 *)((u8 *)(temp_v0) + 0x18)) = (f32) (*(f32 *)((u8 *)(position) + 0));
        (*(f32 *)((u8 *)(temp_v0) + 0x1C)) = (f32) (*(f32 *)((u8 *)(position) + 4));
        (*(f32 *)((u8 *)(temp_v0) + 0x20)) = (f32) (*(f32 *)((u8 *)(position) + 8));
        (*(s8 *)((u8 *)(temp_v0) + 0x3D)) = (s8) arg2;
        (*(s8 *)((u8 *)(temp_v0) + 0x3C)) = (s8) arg2;
        (*(s8 *)((u8 *)(temp_v0) + 0x3E)) = (s8) arg3;
        temp_f4 = (*(f32 *)((u8 *)(temp_v0) + 0x18)) - (*(f32 *)((u8 *)(temp_v0) + 0xC));
        (*(u8 *)((u8 *)(temp_v0) + 0x3F)) = byte0;
        (*(u8 *)((u8 *)(temp_v0) + 0x40)) = byte1;
        (*(u8 *)((u8 *)(temp_v0) + 0x41)) = byte2;
        sp10 = temp_f4;
        temp_f0 = (*(f32 *)((u8 *)(temp_v0) + 0x1C)) - (*(f32 *)((u8 *)(temp_v0) + 0x10));
        sp14 = temp_f0;
        temp_f2 = (*(f32 *)((u8 *)(temp_v0) + 0x20)) - (*(f32 *)((u8 *)(temp_v0) + 0x14));
        temp_f6 = sqrtf((temp_f4 * temp_f4) + (temp_f0 * temp_f0) + (temp_f2 * temp_f2));
        sp18 = temp_f2;
        if (temp_f6 != 0.0f) {
            sp10 /= temp_f6;
            sp14 /= temp_f6;
            sp18 /= temp_f6;
            temp_f0_2 = (*(f32 *)((u8 *)(temp_v0) + 0x18)) - (*(f32 *)((u8 *)(temp_v0) + 0xC));
            sp24 = temp_f0_2;
            temp_f4_2 = (*(f32 *)((u8 *)(temp_v0) + 0x20)) - (*(f32 *)((u8 *)(temp_v0) + 0x14));
            temp_f6_2 = sqrtf((temp_f0_2 * temp_f0_2) + (temp_f4_2 * temp_f4_2));
            sp20 = temp_f4_2;
            if (temp_f6_2 != 0.0f) {
                temp_f0_3 = sp20 / temp_f6_2;
                sp20 = temp_f0_3;
                sp24 /= temp_f6_2;
                (*(f32 *)((u8 *)(temp_v0) + 0x28)) = 0.0f;
                (*(f32 *)((u8 *)(temp_v0) + 0x24)) = (f32) -temp_f0_3;
                (*(f32 *)((u8 *)(temp_v0) + 0x2C)) = sp24;
                (*(f32 *)((u8 *)(temp_v0) + 0x34)) = sqrtf(D_80074DDC - (sp14 * sp14));
                (*(f32 *)((u8 *)(temp_v0) + 0x30)) = (f32) (-sp10 * sp14);
                (*(f32 *)((u8 *)(temp_v0) + 0x38)) = (f32) (-sp18 * sp14);
            }
        }
    }
}
#else
INCLUDE_ASM("span_1000", effectKind23Draw);
INCLUDE_ASM("span_1000", effectKind23Spawn);
#endif
#include "game/sys_80076000.h"
void effectSpawnSparkBurst(f32 *origin, u8 byte0, u8 byte1, u8 byte2) {
    f32 range = D_80074DE0;
    f32 offset = D_80074DE4;
    f32 position[3];
    s32 i;
    for (i = 0; i < 15; i++) {
        position[0] = origin[0] + randomFloatScaled(range) - offset;
        position[1] = origin[1] + randomFloatScaled(range) - offset;
        position[2] = origin[2] + randomFloatScaled(range) - offset;
        effectKind23Spawn(origin, position, 12, 0, byte0, byte1, byte2);
    }
}

void effectUpdateSparkDrift(void *arg0, s32 *result) {
    Unknown800F1DC4Part1 *effect = arg0;
    Unknown800F1DC4 position;
    f32 offset;
    f32 range = D_auto_80074DEC;

    effect->value18.value04 -= D_80074DE8;
    position.value00 = effect->value0C.value00 + effect->value18.value00 + randomFloatScaled(range) - (offset = D_auto_80074DF0);
    position.value04 = effect->value0C.value04 + effect->value18.value04 + randomFloatScaled(range) - offset;
    position.value08 = effect->value0C.value08 + effect->value18.value08 + randomFloatScaled(range) - offset;
    effectKind23Spawn(&effect->value0C.value00, &position.value00, sizeof(position), 1,
                  effect->value24, effect->value25, effect->value26);
    effect->value0C = position;
    if (effect->value0C.value04 < 0.0f) {
        *result = 2;
    }
}
s32 effectSpawnKind24(Unknown800F1DC4 *a, Unknown800F1DC4 *b, s32 arg2, s32 arg3, u8 arg4)
{
    Unknown800F1DC4Part1 *effect = effectAllocate(1, 0x24, 0x28);

    if (effect == 0) {
        return -1;
    }
    effect->value0C = *a;
    effect->value18 = *b;
    effect->value24 = arg2;
    effect->value25 = arg3;
    effect->value26 = arg4;
    return 0;
}
#include "shared/bt_span_1000_code_800f29f0.h"

void effectSpawnColorSparks(Unknown800F1DC4 *origin) {
    Unknown800F1DC4 velocity;
    Unknown800F1E74 *effect;
    f64 scale;
    f32 sinPitch;
    u16 yaw;
    u16 pitch;
    s8 red;
    s8 green;
    s8 blue;
    s32 i;

    scale = D_80074DF8;
    for (i = 1; i < 7; i++) {
        yaw = randomNext() % 65535;
        pitch = randomNext() & 0x1FFF;
        sinPitch = angleSin(pitch);
        velocity.value00 = sinPitch * scale * angleSin(yaw);
        velocity.value04 = angleCos(pitch) * scale;
        velocity.value08 = sinPitch * scale * angleCos(yaw);
        red = (i & 1) ? -6 : 0;
        green = (i & 2) ? -6 : 0;
        blue = (i & 4) ? -6 : 0;
        effect = effectAllocate(1, 0x24, 0x28);
        if (effect != 0) {
            effect->value0C = *origin;
            effect->value18 = velocity;
            effect->value24[0] = red;
            effect->value24[1] = green;
            effect->value24[2] = blue;
        }
    }
}
