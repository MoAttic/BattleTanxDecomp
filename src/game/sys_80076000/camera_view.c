#include "game/unit_actions.h"
#include "include_asm.h"

#ifdef NON_MATCHING
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "shared/bt_externs.h"
#include "span_1000/code_80078e30.h"
void queryObjectInit(QueryObject *arg0, s32 arg1, QueryResult *arg2, s32 arg3) {
    f32 sp30[16];
    struct {
        s32 sp28;
        s32 sp2C;
    } local;
    f32 temp_f20;
    s32 temp_v1;

    temp_f20 = 1.0f;
    (*(s32 *)((u8 *)(arg0) + 8)) = 0x25;
    arg0->prefix[0x14] = 0x40;
    (*(s32 *)((u8 *)(arg0) + 0xC)) = arg1;
    (*(s32 *)((u8 *)(arg0) + 0x10)) = arg1;
    arg0->index = arg2;
    (*(s32 *)((u8 *)(arg0) + 0x1C)) = arg3;
    (*(s32 *)((u8 *)(arg0) + 0x90)) = -1;
    (*(f32 *)((u8 *)(arg0) + 0x20)) = temp_f20;
    matrixIdentity((f32 (*)[4]) &sp30[0]);
    local.sp28 = arg3;
    local.sp2C = 0;
    temp_v1 = arg2->kind;
    if (D_802C3804[temp_v1].callback != NULL) {
        D_802C3804[temp_v1].callback(arg2, arg0, 1, &local.sp28, &sp30[0]);
    }
    matrixTransformPoint((f32 (*)[4]) &sp30[0], arg1, arg0 + 0x30);
    matrixTransformPoint((f32 (*)[4]) &sp30[0], arg1 + 0xC, arg0 + 0x24);
    (*(s32 *)((u8 *)(arg0) + 0x3C)) = 0;
    (*(f32 *)((u8 *)(arg0) + 0x40)) = temp_f20;
    (*(s32 *)((u8 *)(arg0) + 0x44)) = 0;
    (*(s16 *)((u8 *)(arg0) + 0x8C)) = 0;
    matrixBuildLookAt(arg0 + 0x48, (*(s32 *)((u8 *)(arg0) + 0x30)), (*(s32 *)((u8 *)(arg0) + 0x34)), (*(s32 *)((u8 *)(arg0) + 0x38)), (*(f32 *)((u8 *)(arg0) + 0x24)), (*(f32 *)((u8 *)(arg0) + 0x28)), (*(f32 *)((u8 *)(arg0) + 0x2C)), (*(s32 *)((u8 *)(arg0) + 0x3C)), (*(f32 *)((u8 *)(arg0) + 0x40)), (*(s32 *)((u8 *)(arg0) + 0x44)));
}

void queryRayBlocked(void *sender, Vec3f *target, Vec3f *result, f32 *start, f32 *fraction) {
    struct {
        u32 owner;
        Vec3f position;
        f32 normal[2];
    } hit;
    f32 end[2], dx, dz;
    s32 input[8], response[4];
    EffectHeader *object;
    EffectKind *kind;
    s32 i, blocked = 0;

    end[0] = target->z;
    end[1] = target->x;
    if (spatialRayCast(start, end, 1, &hit, -1)) {
        if (hit.owner < 4) {
            blocked = 1;
        } else {
            object = (EffectHeader *)hit.owner;
            kind = &D_802C3800[object->kind];
            for (i = 0; i < 4; i++) response[i] = D_80071074[i];
            if (kind->event) kind->event(object, sender, 0, input, response);
            blocked = response[0] == 0;
        }
    }
    if (!blocked) {
        *result = *target;
        *fraction = D_auto_80071088;
        return;
    }
    result->x = hit.position.x;
    result->z = hit.position.z;
    dx = target->x - start[1];
    dz = target->z - start[0];
    if ((dz < 0 ? -dz : dz) < (dx < 0 ? -dx : dx)) {
        *fraction = (result->x - start[1]) / dx;
    } else {
        *fraction = (result->z - start[0]) / dz;
    }
    result->y = (target->y - D_80071084) * *fraction + D_80071084;
}

#include "game/camera_tables.h"
#include "shared/bt_span_1000_code_800f29f0.h"

s32 cameraRebuildViewMatrix(void *camera) {
    s32 sp108[3];
    s32 spE8[3];
    s32 sp80[3];
    s32 sp28[2];
    f32 sp30[16], sp120[16];
    f32 sp70[3];
    Vec3f sp90;
    Vec3f spA0;
    Vec3f spB0;
    Vec3f spC0;
    Vec3f spD0;
    f32 spE0[2];
    f32 spF8[3];
    f32 sp118[18];
    f32 sp160[4];
    f32 sp170[3];
    QueryResult *temp_v1_2;
    f32 *temp_s2;
    f32 *temp_s4;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f10;
    f32 temp_f12;
    f32 temp_f12_2;
    f32 temp_f20;
    f32 temp_f20_2;
    f32 temp_f20_3;
    f32 temp_f20_4;
    f32 temp_f20_5;
    f32 temp_f20_6;
    f32 temp_f22;
    f32 temp_f22_2;
    f32 temp_f22_3;
    f32 temp_f22_4;
    f32 temp_f22_5;
    f32 temp_f24;
    f32 temp_f24_2;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f4_3;
    f32 temp_f6;
    f32 var_f0;
    s32 temp_s0;
    s32 temp_s0_2;
    s32 temp_v1;
    s32 temp_v1_3;
    s32 temp_v1_4;
    s32 var_s0;
    s32 var_v0;
    u8 temp_v0_3;
    void *temp_s3;
    void *temp_v0;
    void *temp_v0_2;

    spE8[0] = (*(s32 *)((u8 *)(&D_8007108C) + 0));
    spE8[1] = (*(s32 *)((u8 *)(&D_8007108C) + 4));
    spE8[2] = (*(s32 *)((u8 *)(&D_8007108C) + 8));
    temp_f0 = (*(f32 *)((u8 *)(camera) + 0x20)) + 0.05f;
    temp_s2 = camera + 0x30;
    temp_s4 = camera + 0x24;
    temp_s3 = camera + 0x3C;
    (*(f32 *)((u8 *)(camera) + 0x20)) = temp_f0;
    if (1.0f < temp_f0) {
        (*(f32 *)((u8 *)(camera) + 0x20)) = (f32) 1.0f;
    }
    sp70[0] = (*(f32 *)((u8 *)((*(void **)((u8 *)(camera) + 0xC))) + 0)) * (*(f32 *)((u8 *)(camera) + 0x20));
    temp_f20 = 50.0f;
    sp70[1] = (((*(f32 *)((u8 *)((*(void **)((u8 *)(camera) + 0xC))) + 4)) - temp_f20) * (*(f32 *)((u8 *)(camera) + 0x20))) + temp_f20;
    sp70[2] = (*(f32 *)((u8 *)((*(void **)((u8 *)(camera) + 0xC))) + 8)) * (*(f32 *)((u8 *)(camera) + 0x20));
    temp_v0 = (*(void **)((u8 *)(camera) + 0xC));
    sp80[0] = (*(s32 *)((u8 *)(temp_v0) + 0xC));
    sp80[1] = (*(s32 *)((u8 *)(temp_v0) + 0x10));
    sp80[2] = (*(s32 *)((u8 *)(temp_v0) + 0x14));
    matrixIdentity((f32 (*)[4]) &sp30[0]);
    sp28[1] = 0;
    sp28[0] = (*(s32 *)((u8 *)(camera) + 0x1C));
    temp_v1 = (*(QueryResult **)((u8 *)(camera) + 0x18))->kind;
    if (D_802C3804[temp_v1].callback != NULL) {
        D_802C3804[temp_v1].callback((*(QueryResult **)((u8 *)(camera) + 0x18)), (QueryObject *) camera, 1, sp28[0], &sp30[0]);
    }
    if ((*(s32 *)((u8 *)(camera) + 0x1C)) == 3) {
        matrixViewFromModel((f32 (*)[4]) &sp30[0], camera + 0x48, temp_s2, temp_s4);
    } else {
        if ((*(u8 *)((u8 *)(camera) + 0x14)) == 0x40) {
            matrixTransformPoint((f32 (*)[4]) &sp30[0], (Vec3f *) &sp70[0], &spD0);
            matrixTransformPoint((f32 (*)[4]) &sp30[0], (Vec3f *) sp80[0], (Vec3f *) temp_s4);
        } else {
            spF8[0] = (*(f32 *)((u8 *)((*(void **)((u8 *)(camera) + 0x10))) + 0)) * (*(f32 *)((u8 *)(camera) + 0x20));
            spF8[1] = (((*(f32 *)((u8 *)((*(void **)((u8 *)(camera) + 0x10))) + 4)) - temp_f20) * (*(f32 *)((u8 *)(camera) + 0x20))) + temp_f20;
            spF8[2] = (*(f32 *)((u8 *)((*(void **)((u8 *)(camera) + 0x10))) + 8)) * (*(f32 *)((u8 *)(camera) + 0x20));
            temp_v0_2 = (*(void **)((u8 *)(camera) + 0x10));
            sp108[0] = (*(s32 *)((u8 *)(temp_v0_2) + 0xC));
            sp108[1] = (*(s32 *)((u8 *)(temp_v0_2) + 0x10));
            sp108[2] = (*(s32 *)((u8 *)(temp_v0_2) + 0x14));
            matrixTransformPoint((f32 (*)[4]) &sp30[0], (Vec3f *) &sp70[0], &sp90);
            matrixTransformPoint((f32 (*)[4]) &sp30[0], (Vec3f *) sp80[0], &spB0);
            matrixTransformPoint((f32 (*)[4]) &sp30[0], (Vec3f *) &spF8[0], &spA0);
            matrixTransformPoint((f32 (*)[4]) &sp30[0], (Vec3f *) sp108[0], &spC0);
            spD0.x = (*(f32 *)&spA0) + ((((*(f32 *)&sp90) - (*(f32 *)&spA0)) * (f32) (*(u8 *)((u8 *)(camera) + 0x14))) / 64.0f);
            spD0.y = spA0.y + (((sp90.y - spA0.y) * (f32) (*(u8 *)((u8 *)(camera) + 0x14))) / 64.0f);
            spD0.z = spA0.z + (((sp90.z - spA0.z) * (f32) (*(u8 *)((u8 *)(camera) + 0x14))) / 64.0f);
            (*(f32 *)((u8 *)(camera) + 0x24)) = (f32) ((*(f32 *)&spC0) + ((((*(f32 *)&spB0) - (*(f32 *)&spC0)) * (f32) (*(u8 *)((u8 *)(camera) + 0x14))) / 64.0f));
            (*(f32 *)((u8 *)(camera) + 0x28)) = (f32) (spC0.y + (((spB0.y - spC0.y) * (f32) (*(u8 *)((u8 *)(camera) + 0x14))) / 64.0f));
            temp_v0_3 = (*(u8 *)((u8 *)(camera) + 0x14)) + 4;
            temp_f4 = spC0.z + (((spB0.z - spC0.z) * (f32) (*(u8 *)((u8 *)(camera) + 0x14))) / 64.0f);
            (*(u8 *)((u8 *)(camera) + 0x14)) = temp_v0_3;
            (*(f32 *)((u8 *)(camera) + 0x2C)) = temp_f4;
            if ((u32) (temp_v0_3 & 0xFF) >= 0x41U) {
                (*(u8 *)((u8 *)(camera) + 0x14)) = 0x40U;
            }
        }
        spE0[1] = sp30[12];
        spE0[0] = sp30[14];
        queryRayBlocked(camera, &spD0, temp_s2, &spE0[0], &sp118[0]);
        (*(f32 *)((u8 *)(camera) + 0x20)) = (f32) ((*(f32 *)((u8 *)(camera) + 0x20)) * sp118[0]);
        (*(f32 *)((u8 *)(camera) + 0x30)) = (f32) (spE0[1] + (((*(f32 *)((u8 *)(camera) + 0x30)) - spE0[1]) * 0.8f));
        temp_f12 = spE0[0] + ((temp_s2[2] - spE0[0]) * 0.8f);
        temp_s2[2] = temp_f12;
        if (D_auto_8013576B != 0) {
            temp_f22 = (*(f32 *)((u8 *)(camera) + 0x24)) - (*(f32 *)((u8 *)(camera) + 0x30));
            temp_f20_2 = temp_s4[2] - temp_f12;
            temp_f4_2 = sqrtf((temp_f22 * temp_f22) + (temp_f20_2 * temp_f20_2));
            temp_f22_2 = temp_f22 / temp_f4_2;
            temp_f20_3 = temp_f20_2 / temp_f4_2;
            if (temp_f22_2 < 0.0f) {
                var_s0 = -angleFromRadiansLookup(temp_f20_3);
            } else {
                var_s0 = angleFromRadiansLookup(temp_f20_3);
            }
            (*(f32 *)((u8 *)(camera) + 0x3C)) = (f32) (-temp_f20_3 * angleSin(((*(u16 *)((u8 *)(camera) + 0x8C)) + var_s0) & 0xFFFF));
            (*(f32 *)((u8 *)(temp_s3) + 8)) = (f32) (temp_f22_2 * angleSin(((*(u16 *)((u8 *)(camera) + 0x8C)) + var_s0) & 0xFFFF));
            (*(f32 *)((u8 *)(temp_s3) + 4)) = angleCos(((*(u16 *)((u8 *)(camera) + 0x8C)) + var_s0) & 0xFFFF);
            (*(u16 *)((u8 *)(camera) + 0x8C)) = (u16) ((*(u16 *)((u8 *)(camera) + 0x8C)) + 0x400);
        } else {
            temp_v1_2 = (*(QueryResult **)((u8 *)(camera) + 0x18));
            if (temp_v1_2->kind == 0) {
                temp_v1_3 = (*(s32 *)((u8 *)(temp_v1_2->object) + 0x4F4));
                if (temp_v1_3 != 0) {
                    temp_f22_3 = (*(f32 *)((u8 *)(camera) + 0x24)) - (*(f32 *)((u8 *)(camera) + 0x30));
                    temp_f20_4 = temp_s4[2] - temp_f12;
                    temp_f12_2 = (temp_f22_3 * temp_f22_3) + (temp_f20_4 * temp_f20_4);
                    var_f0 = sqrtf(temp_f12_2);
                    temp_s0 = ((D_801B4AA0 - temp_v1_3) * 0xFFFF) / 30;
                    if (var_f0 != var_f0) {
                        var_f0 = sqrtf(temp_f12_2);
                    }
                    temp_s0_2 = temp_s0 & 0xFFFF;
                    (*(f32 *)((u8 *)(camera) + 0x3C)) = (f32) (-(temp_f20_4 / var_f0) * angleSin(temp_s0_2));
                    (*(f32 *)((u8 *)(temp_s3) + 8)) = (f32) ((temp_f22_3 / var_f0) * angleSin(temp_s0_2));
                    (*(f32 *)((u8 *)(temp_s3) + 4)) = angleCos(temp_s0_2);
                } else {
                    goto block_22;
                }
            } else {
block_22:
                matrixRotateVectorArray((f32 (*)[4])sp30, (f32 *)spE8[0], temp_s3);
            }
        }
        matrixBuildLookAt(camera + 0x48, (*(f32 *)((u8 *)(camera) + 0x30)), temp_s2[1], temp_s2[2], (*(f32 *)((u8 *)(camera) + 0x24)), temp_s4[1], temp_s4[2], (*(f32 *)((u8 *)(camera) + 0x3C)), (*(f32 *)((u8 *)(temp_s3) + 4)), (*(f32 *)((u8 *)(temp_s3) + 8)));
    }
    var_v0 = 0xF;
    if ((*(s32 *)((u8 *)(camera) + 0x90)) != -1) {
        sp28[1] = 0xF;
        sp28[0] = (*(s32 *)((u8 *)(camera) + 0x1C));
        temp_v1_4 = (*(QueryResult **)((u8 *)(camera) + 0x18))->kind;
        if (D_802C3804[temp_v1_4].callback != NULL) {
            D_802C3804[temp_v1_4].callback((*(QueryResult **)((u8 *)(camera) + 0x18)), (QueryObject *) camera, 1, sp28[0], &sp30[0]);
        }
        matrixViewFromModel((f32 (*)[4]) &sp30[0], (f32 (*)[4]) &sp120[0], sp160, sp170);
        temp_f24 = sp170[0] - sp160[0];
        temp_f22_4 = sp170[1] - sp160[1];
        temp_f20_5 = sp170[2] - sp160[2];
        temp_f0_2 = sqrtf((temp_f24 * temp_f24) + (temp_f22_4 * temp_f22_4) + (temp_f20_5 * temp_f20_5));
        temp_f4_3 = sp160[0] + ((temp_f24 / temp_f0_2) * 40.0f);
        temp_f10 = sp160[1] + ((temp_f22_4 / temp_f0_2) * 40.0f);
        temp_f6 = sp160[2] + ((temp_f20_5 / temp_f0_2) * 40.0f);
        spF8[0] = temp_f4_3;
        spF8[1] = temp_f10;
        spF8[2] = temp_f6;
        temp_f24_2 = temp_f4_3 - (*(f32 *)((u8 *)(camera) + 0x98));
        temp_f22_5 = temp_f10 - (*(f32 *)((u8 *)(camera) + 0x9C));
        temp_f20_6 = temp_f6 - (*(f32 *)((u8 *)(camera) + 0xA0));
        if ((900.0f < ((temp_f24_2 * temp_f24_2) + (temp_f22_5 * temp_f22_5) + (temp_f20_6 * temp_f20_6))) || (((*(s32 *)((u8 *)(camera) + 0x94)) - (*(s32 *)((u8 *)(camera) + 0x90))) >= 0x1E)) {
            effectSpawnKind26((Vec3f *) &spF8[0], value80137908Get());
            (*(s32 *)((u8 *)(camera) + 0x90)) = (s32) (*(s32 *)((u8 *)(camera) + 0x94));
            (*(f32 *)((u8 *)(camera) + 0x98)) = spF8[0];
            (*(f32 *)((u8 *)(camera) + 0x9C)) = spF8[1];
            (*(f32 *)((u8 *)(camera) + 0xA0)) = spF8[2];
        }
        var_v0 = (*(s32 *)((u8 *)(camera) + 0x94)) + 1;
        (*(s32 *)((u8 *)(camera) + 0x94)) = var_v0;
    }
    return var_v0;
}
#else
INCLUDE_ASM("span_1000", queryObjectInit);
INCLUDE_ASM("span_1000", queryRayBlocked);
INCLUDE_ASM("span_1000", cameraRebuildViewMatrix);
#endif
#include "game/sys_80076000.h"

s32 cameraSetAnchor(AttachedCamera *camera, EffectHeader *anchor) {
    camera->anchor = anchor;
    return cameraRebuildViewMatrix(camera);
}
#include "game/sys_80076000.h"
#include "shared/bt_camera.h"
void cameraSetEyeOffset(AttachedCamera *camera, Vec3f *offset) {
    camera->previousOffset = camera->eyeOffset;
    camera->eyeOffset = offset;
    camera->blend = 0;
    cameraRebuildViewMatrix(camera);
}

void cameraSetEyeOffsetBlended(AttachedCamera *camera, Vec3f *offset) {
    camera->previousOffset = camera->eyeOffset;
    camera->eyeOffset = offset;
    camera->blend = 64;
    cameraRebuildViewMatrix(camera);
}

#include <ultra64.h>
#include "shared/bt_records.h"
#include "shared/bt_externs.h"

void cameraSetTargetOffset(AttachedCamera *record, s32 value) { record->previousOffset = value; record->blend = 0; cameraRebuildViewMatrix(record); }
void cameraSetAnchorMode(AttachedCamera *camera, s32 mode) {
    camera->anchorArg = mode;
    cameraRebuildViewMatrix(camera);
}
void planePointFromBasis(AttachedCamera *arg0, Vec3f *arg1, f32 arg2, f32 arg3, Vec3f *arg4) {
    (arg4->x) = (f32) ((arg1->x) + (arg2 * (arg0->view.matrix[0][0])) + (arg3 * (arg0->view.matrix[0][1])));
    (arg4->y) = (f32) ((arg1->y) + (arg2 * (arg0->view.matrix[1][0])) + (arg3 * (arg0->view.matrix[1][1])));
    (arg4->z) = (f32) ((arg1->z) + (arg2 * (arg0->view.matrix[2][0])) + (arg3 * (arg0->view.matrix[2][1])));
}
void cameraSetLookAt(AttachedCamera *camera, f32 eyeX, f32 eyeY, f32 eyeZ, f32 atX, f32 atY, f32 atZ) {
    matrixBuildLookAt(camera->view.matrix, eyeX, eyeY, eyeZ, atX, atY, atZ, 0.0f, D_800710B4, 0.0f);
    camera->view.fixed = 0;
    camera->eye.x = eyeX;
    camera->eye.y = eyeY;
    camera->eye.z = eyeZ;
    camera->at.x = atX;
    camera->at.y = atY;
    camera->at.z = atZ;
}
#include "game/sys_80076000.h"
#include "shared/bt_camera.h"
void cameraResetMotion(AttachedCamera *camera) {
    f32 zero = 0.0f;
    camera->floor = -1000;
    camera->count = 0;
    camera->motion.z = zero;
    camera->motion.y = zero;
    camera->motion.x = zero;
}

#include "game/mapped_calls.h"
#include "shared/bt_externs.h"

void *cameraEffectCreate(f32 x, f32 z, u16 angle, s8 mode, u8 index) {
    CameraEffect *effect;

    effect = effectSlotFree(1, 7, 0x24);
    if (effect == NULL) {
        return NULL;
    }
    effect->mode = mode;
    switch ((u8)mode) {
    case 0:
    case 2:
    case 3:
        effect->angle = angle;
        effect->x = x;
        effect->z = z;
        effect->index = index;
        break;
    }
    effect->startTick = (s32) D_801B4AA8;
    return effect;
}

#include "game/effect_drawing.h"
#include "game/mapped_data.h"
s32 pointInsideBounds(f32, f32);
f32 angleSin(u32);
f32 angleCos(u32);

#include "shared/bt_span_1000_code_80094704.h"
#include "shared/bt_span_1000_code_8008b1f0.h"
/**
 * The unit a watching player takes over: the first active one in mode 2, or by the visibility rules.
 * @param camera the camera
 * @param mode 2 for the first active unit, 0 for the rules
 * @return the unit, or NULL
 */
static inline CombatUnit *cameraPickUnit(CameraEffect *camera, s32 mode) {
    if (gameGetCurrentState()->mode == 2) {
        return squadFindActiveUnit(playerGetRecord(camera->index));
    }
    return squadSetModesFromVisibility(playerGetRecord(camera->index), mode);
}

/**
 * Move the camera of an effect for this frame, by the camera kind.
 * @param arg0 the camera effect
 * @param arg1 where the new state of the effect goes |
 */
void queryObjectUpdateByKind(QueryObject *arg0, s32 *arg1) {
    CameraEffect *camera = (CameraEffect *)arg0;
    PointZX end;
    SegmentHit hit;
    HitReport report;
    EffectReply reply;
    ButtonState *pad, *stick;
    PlayerRecord *player;
    CombatUnit *unit;
    f32 speed;
    s32 blocked;

    switch ((u8)camera->mode) {
    case 0:
        if (D_8012578C != 7) {
            camera->angle += 0x200;
        }
        break;
    case 3:
        pad = controllerReadMirrored(camera->index);
        player = playerGetRecord(camera->index);
        if (pad->pressed & player->controlFlags[4]) {
            unit = cameraPickUnit(camera, 2);
            if (unit != NULL) {
                if (player->locked == 0) {
                    if (!(unit->flags & 4)) {
                        unit->turretHeading = unit->hullHeading;
                    }
                }
                cameraAttachEffect(playerGetRecord(camera->index), unit->effect);
                *arg1 = 2;
                break;
            }
        }
        if (camera->startTick + 30 < (s32)D_801B4AA8) {
            unit = cameraPickUnit(camera, 0);
            if (unit != NULL) {
                if (player->locked == 0) {
                    if (!(unit->flags & 4)) {
                        unit->turretHeading = unit->hullHeading;
                    }
                }
                cameraAttachEffect(playerGetRecord(camera->index), unit->effect);
                *arg1 = 2;
            }
        }
        break;
    case 2:
        blocked = 0;
        stick = controllerReadMirrored(camera->index);
        camera->angle -= (u32)((s8)stick->stickX * 10 * D_801257B0);
        speed = (s8)stick->stickY * 0.6f * D_801257B0;
        end.x = camera->x + speed * angleSin(camera->angle);
        end.z = camera->z + speed * angleCos(camera->angle);
        if (pointInsideBounds(end.x, end.z)) {
            if (spatialRayCast(&camera->z, &end.z, 1, &hit.object, -1)) {
                if ((u32)hit.object < 4) {
                    blocked = 1;
                } else {
                    reply = *(EffectReply *)D_80071074;
                    report.position.y = 0;
                    report.position.x = hit.x;
                    report.position.z = hit.z;
                    report.heading = camera->angle;
                    report.damage = 0;
                    report.player = camera->index;
                    if (D_802C3804[((EffectHeader *)hit.object)->kind].callback != NULL) {
                        D_802C3804[((EffectHeader *)hit.object)->kind].callback((QueryResult *)hit.object, (QueryObject *)camera, 0, &report, &reply);
                    }
                    if (reply.code == 0) {
                        blocked = 1;
                    }
                }
            }
            if (blocked) {
                camera->x = hit.x + angleSin(camera->angle) * (speed > 0.0f ? -1 : 1);
                camera->z = hit.z + angleCos(camera->angle) * (speed > 0.0f ? -1 : 1);
            } else {
                camera->x = end.x;
                camera->z = end.z;
            }
        }
        break;
    }
}
void cameraApplyAnchorTarget(CameraEffect *record, s32 unused, AnchorFrame *source, void *target)
{
    switch ((u8)record->mode) {
    case 0:
    case 2:
    case 3:
        matrixIdentity(target);
        targetSetRotationBasis(target, *(s32 *)&record->x, 0, *(s32 *)&record->z, record->angle);
        break;
    case 1:
        modeAnimFrameMatrix(target, source->frame);
        break;
    }
}
void cameraApplyAnchorTargetIfEnabled(CameraEffect *record, s32 unused, s32 enabled,
                                       AnchorFrame *source, void *target)
{
    if (enabled == 1) {
        switch ((u8)record->mode) {
        case 0:
        case 2:
        case 3:
            matrixIdentity(target);
            targetSetRotationBasis(target, *(s32 *)&record->x, 0, *(s32 *)&record->z, record->angle);
            break;
        case 1:
            modeAnimFrameMatrix(target, source->frame);
            break;
        }
    }
}
INCLUDE_ASM("span_1000", func_80078E2C);

#include "game/mapped_data.h"
#include "span_1000/code_80078e30.h"

void videoSchedulerStart(s32 threadId, s32 priority, u8 mode, u8 retraceCount, s32 bufferCount) {
    OSThread *thread;

    osCreateMesgQueue((OSMesgQueue *)D_8014E0D0, (void **) (D_8014E0D0 + 0x18), 8);
    osCreateViManager(0xFE);
    osViSetMode((OSViMode *)(&D_auto_801462A0 + mode * sizeof(OSViMode)));
    osViSetSpecialFeatures(0x42U);
    osViBlack(1U);
    osSetEventMesg(4U, (OSMesgQueue *)D_8014E0D0, (void *)0x29B);
    osSetEventMesg(9U, (OSMesgQueue *)D_8014E0D0, (void *)0x29C);
    osSetEventMesg(0xEU, (OSMesgQueue *)D_8014E0D0, (void *)0x29E);
    osViSetEvent((OSMesgQueue *)D_8014E0D0, (void *)0x29A, retraceCount);
    D_auto_8014E2BC = (s16) bufferCount;
    recordResetState1E8((Scheduler *)D_8014E0D0);
    thread = (OSThread *)(D_8014E0D0 + 0x38);
    osCreateThread(thread, threadId, (void (*)(void *)) schedulerMessageLoop, (OSMesgQueue *)D_8014E0D0, &D_801502E0, priority);
    osStartThread(thread);
}
