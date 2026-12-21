#include "game/unit_actions.h"
#include "include_asm.h"

#ifdef NON_MATCHING
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800e9538.h"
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

    temp_f20 = D_80071070;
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
    f32 sp30[16], sp120[16];
    struct {
        s32 sp28;
        s32 sp2C;
        u8 reserved30[64];
        f32 sp70;
        f32 sp74;
        f32 sp78;
        u8 reserved7C[4];
        s32 sp80;
        s32 sp84;
        s32 sp88;
        u8 reserved8C[4];
        Vec3f sp90;
        u8 reserved94[12];
        Vec3f spA0;
        u8 reservedA4[12];
        Vec3f spB0;
        u8 reservedB4[12];
        Vec3f spC0;
        u8 reservedC4[12];
        Vec3f spD0;
        u8 reservedD4[12];
        f32 spE0;
        f32 spE4;
        s32 spE8;
        s32 spEC;
        s32 spF0;
        u8 reservedF4[4];
        f32 spF8;
        f32 spFC;
        f32 sp100;
        u8 reserved104[4];
        s32 sp108;
        s32 sp10C;
        s32 sp110;
        u8 reserved114[4];
        f32 sp118;
        u8 reserved11C[68];
        f32 sp160;
        u8 reserved164[12];
        f32 sp170;
        u8 tail[32];
    } local;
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

    local.spE8 = (*(s32 *)((u8 *)(&D_8007108C) + 0));
    local.spEC = (*(s32 *)((u8 *)(&D_8007108C) + 4));
    local.spF0 = (*(s32 *)((u8 *)(&D_8007108C) + 8));
    temp_f0 = (*(f32 *)((u8 *)(camera) + 0x20)) + D_80071098;
    temp_s2 = camera + 0x30;
    temp_s4 = camera + 0x24;
    temp_s3 = camera + 0x3C;
    (*(f32 *)((u8 *)(camera) + 0x20)) = temp_f0;
    if (D_auto_8007109C < temp_f0) {
        (*(f32 *)((u8 *)(camera) + 0x20)) = (f32) D_auto_8007109C;
    }
    local.sp70 = (*(f32 *)((u8 *)((*(void **)((u8 *)(camera) + 0xC))) + 0)) * (*(f32 *)((u8 *)(camera) + 0x20));
    temp_f20 = D_auto_800710A0;
    local.sp74 = (((*(f32 *)((u8 *)((*(void **)((u8 *)(camera) + 0xC))) + 4)) - temp_f20) * (*(f32 *)((u8 *)(camera) + 0x20))) + temp_f20;
    local.sp78 = (*(f32 *)((u8 *)((*(void **)((u8 *)(camera) + 0xC))) + 8)) * (*(f32 *)((u8 *)(camera) + 0x20));
    temp_v0 = (*(void **)((u8 *)(camera) + 0xC));
    local.sp80 = (*(s32 *)((u8 *)(temp_v0) + 0xC));
    local.sp84 = (*(s32 *)((u8 *)(temp_v0) + 0x10));
    local.sp88 = (*(s32 *)((u8 *)(temp_v0) + 0x14));
    matrixIdentity((f32 (*)[4]) &sp30[0]);
    local.sp2C = 0;
    local.sp28 = (*(s32 *)((u8 *)(camera) + 0x1C));
    temp_v1 = (*(QueryResult **)((u8 *)(camera) + 0x18))->kind;
    if (D_802C3804[temp_v1].callback != NULL) {
        D_802C3804[temp_v1].callback((*(QueryResult **)((u8 *)(camera) + 0x18)), (QueryObject *) camera, 1, &local.sp28, &sp30[0]);
    }
    if ((*(s32 *)((u8 *)(camera) + 0x1C)) == 3) {
        matrixViewFromModel((f32 (*)[4]) &sp30[0], camera + 0x48, temp_s2, temp_s4);
    } else {
        if ((*(u8 *)((u8 *)(camera) + 0x14)) == 0x40) {
            matrixTransformPoint((f32 (*)[4]) &sp30[0], (Vec3f *) &local.sp70, &local.spD0);
            matrixTransformPoint((f32 (*)[4]) &sp30[0], (Vec3f *) &local.sp80, (Vec3f *) temp_s4);
        } else {
            local.spF8 = (*(f32 *)((u8 *)((*(void **)((u8 *)(camera) + 0x10))) + 0)) * (*(f32 *)((u8 *)(camera) + 0x20));
            local.spFC = (((*(f32 *)((u8 *)((*(void **)((u8 *)(camera) + 0x10))) + 4)) - temp_f20) * (*(f32 *)((u8 *)(camera) + 0x20))) + temp_f20;
            local.sp100 = (*(f32 *)((u8 *)((*(void **)((u8 *)(camera) + 0x10))) + 8)) * (*(f32 *)((u8 *)(camera) + 0x20));
            temp_v0_2 = (*(void **)((u8 *)(camera) + 0x10));
            local.sp108 = (*(s32 *)((u8 *)(temp_v0_2) + 0xC));
            local.sp10C = (*(s32 *)((u8 *)(temp_v0_2) + 0x10));
            local.sp110 = (*(s32 *)((u8 *)(temp_v0_2) + 0x14));
            matrixTransformPoint((f32 (*)[4]) &sp30[0], (Vec3f *) &local.sp70, &local.sp90);
            matrixTransformPoint((f32 (*)[4]) &sp30[0], (Vec3f *) &local.sp80, &local.spB0);
            matrixTransformPoint((f32 (*)[4]) &sp30[0], (Vec3f *) &local.spF8, &local.spA0);
            matrixTransformPoint((f32 (*)[4]) &sp30[0], (Vec3f *) &local.sp108, &local.spC0);
            local.spD0.x = (*(f32 *)&local.spA0) + ((((*(f32 *)&local.sp90) - (*(f32 *)&local.spA0)) * (f32) (*(u8 *)((u8 *)(camera) + 0x14))) / D_auto_800710A4);
            local.spD0.y = local.spA0.y + (((local.sp90.y - local.spA0.y) * (f32) (*(u8 *)((u8 *)(camera) + 0x14))) / D_auto_800710A4);
            local.spD0.z = local.spA0.z + (((local.sp90.z - local.spA0.z) * (f32) (*(u8 *)((u8 *)(camera) + 0x14))) / D_auto_800710A4);
            (*(f32 *)((u8 *)(camera) + 0x24)) = (f32) ((*(f32 *)&local.spC0) + ((((*(f32 *)&local.spB0) - (*(f32 *)&local.spC0)) * (f32) (*(u8 *)((u8 *)(camera) + 0x14))) / D_auto_800710A4));
            (*(f32 *)((u8 *)(camera) + 0x28)) = (f32) (local.spC0.y + (((local.spB0.y - local.spC0.y) * (f32) (*(u8 *)((u8 *)(camera) + 0x14))) / D_auto_800710A4));
            temp_v0_3 = (*(u8 *)((u8 *)(camera) + 0x14)) + 4;
            temp_f4 = local.spC0.z + (((local.spB0.z - local.spC0.z) * (f32) (*(u8 *)((u8 *)(camera) + 0x14))) / D_auto_800710A4);
            (*(u8 *)((u8 *)(camera) + 0x14)) = temp_v0_3;
            (*(f32 *)((u8 *)(camera) + 0x2C)) = temp_f4;
            if ((u32) (temp_v0_3 & 0xFF) >= 0x41U) {
                (*(u8 *)((u8 *)(camera) + 0x14)) = 0x40U;
            }
        }
        local.spE4 = sp30[12];
        local.spE0 = sp30[14];
        queryRayBlocked(camera, &local.spD0, temp_s2, &local.spE0, &local.sp118);
        (*(f32 *)((u8 *)(camera) + 0x20)) = (f32) ((*(f32 *)((u8 *)(camera) + 0x20)) * local.sp118);
        (*(f32 *)((u8 *)(camera) + 0x30)) = (f32) (local.spE4 + (((*(f32 *)((u8 *)(camera) + 0x30)) - local.spE4) * D_auto_800710A8));
        temp_f12 = local.spE0 + ((temp_s2[2] - local.spE0) * D_auto_800710A8);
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
                matrixRotateVectorArray((f32 (*)[4])sp30, (f32 *)&local.spE8, temp_s3);
            }
        }
        matrixBuildLookAt(camera + 0x48, (*(f32 *)((u8 *)(camera) + 0x30)), temp_s2[1], temp_s2[2], (*(f32 *)((u8 *)(camera) + 0x24)), temp_s4[1], temp_s4[2], (*(f32 *)((u8 *)(camera) + 0x3C)), (*(f32 *)((u8 *)(temp_s3) + 4)), (*(f32 *)((u8 *)(temp_s3) + 8)));
    }
    var_v0 = 0xF;
    if ((*(s32 *)((u8 *)(camera) + 0x90)) != -1) {
        local.sp2C = 0xF;
        local.sp28 = (*(s32 *)((u8 *)(camera) + 0x1C));
        temp_v1_4 = (*(QueryResult **)((u8 *)(camera) + 0x18))->kind;
        if (D_802C3804[temp_v1_4].callback != NULL) {
            D_802C3804[temp_v1_4].callback((*(QueryResult **)((u8 *)(camera) + 0x18)), (QueryObject *) camera, 1, &local.sp28, &sp30[0]);
        }
        matrixViewFromModel((f32 (*)[4]) &sp30[0], (f32 (*)[4]) &sp120[0], &local.sp160, &local.sp170);
        temp_f24 = local.sp170 - local.sp160;
        temp_f22_4 = ((f32 *)&local.sp170)[1] - ((f32 *)&local.sp160)[1];
        temp_f20_5 = ((f32 *)&local.sp170)[2] - ((f32 *)&local.sp160)[2];
        temp_f0_2 = sqrtf((temp_f24 * temp_f24) + (temp_f22_4 * temp_f22_4) + (temp_f20_5 * temp_f20_5));
        temp_f4_3 = local.sp160 + ((temp_f24 / temp_f0_2) * D_auto_800710AC);
        temp_f10 = ((f32 *)&local.sp160)[1] + ((temp_f22_4 / temp_f0_2) * D_auto_800710AC);
        temp_f6 = ((f32 *)&local.sp160)[2] + ((temp_f20_5 / temp_f0_2) * D_auto_800710AC);
        local.spF8 = temp_f4_3;
        local.spFC = temp_f10;
        local.sp100 = temp_f6;
        temp_f24_2 = temp_f4_3 - (*(f32 *)((u8 *)(camera) + 0x98));
        temp_f22_5 = temp_f10 - (*(f32 *)((u8 *)(camera) + 0x9C));
        temp_f20_6 = temp_f6 - (*(f32 *)((u8 *)(camera) + 0xA0));
        if ((D_auto_800710B0 < ((temp_f24_2 * temp_f24_2) + (temp_f22_5 * temp_f22_5) + (temp_f20_6 * temp_f20_6))) || (((*(s32 *)((u8 *)(camera) + 0x94)) - (*(s32 *)((u8 *)(camera) + 0x90))) >= 0x1E)) {
            effectSpawnKind26((Unknown800ED8C0 *) &local.spF8, value80137908Get());
            (*(s32 *)((u8 *)(camera) + 0x90)) = (s32) (*(s32 *)((u8 *)(camera) + 0x94));
            (*(f32 *)((u8 *)(camera) + 0x98)) = local.spF8;
            (*(f32 *)((u8 *)(camera) + 0x9C)) = local.spFC;
            (*(f32 *)((u8 *)(camera) + 0xA0)) = local.sp100;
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

void cameraSetTargetOffset(Unknown800786B0 *record, s32 value) { record->value10 = value; record->value14 = 0; cameraRebuildViewMatrix(record); }
void cameraSetAnchorMode(AttachedCamera *camera, s32 mode) {
    camera->anchorArg = mode;
    cameraRebuildViewMatrix(camera);
}
void planePointFromBasis(Unknown800786F4Raw2 *arg0, Unknown800786F4Raw1 *arg1, f32 arg2, f32 arg3, Unknown800786F4Raw0 *arg4) {
    (arg4->value00) = (f32) ((arg1->value00) + (arg2 * (arg0->value48)) + (arg3 * (arg0->value4C)));
    (arg4->value04) = (f32) ((arg1->value04) + (arg2 * (arg0->value58)) + (arg3 * (arg0->value5C)));
    (arg4->value08) = (f32) ((arg1->value08) + (arg2 * (arg0->value68)) + (arg3 * (arg0->value6C)));
}
void cameraSetLookAt(Unknown80078764 *camera, f32 eyeX, f32 eyeY, f32 eyeZ, f32 atX, f32 atY, f32 atZ) {
    matrixBuildLookAt(camera->value48, eyeX, eyeY, eyeZ, atX, atY, atZ, 0.0f, D_800710B4, 0.0f);
    camera->value88 = 0;
    camera->value30 = eyeX;
    camera->value34 = eyeY;
    camera->value38 = eyeZ;
    camera->value24 = atX;
    camera->value28 = atY;
    camera->value2C = atZ;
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
#include "shared/bt_span_1000_code_8010bfdc.h"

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

#ifdef NON_MATCHING
#include "game/effect_drawing.h"
void *controllerReadMirrored(u8);
s32 pointInsideBounds(f32, f32);
void *squadSetModesFromVisibility(PlayerRecord *, s32);
f32 angleSin(u32);
f32 angleCos(u32);

void queryObjectUpdateByKind(QueryObject *arg0, s32 *arg1) {
    struct {
        f32 sp18;
        f32 sp1C;
        u32 sp20;
        f32 sp24;
        u8 reserved28[4];
        f32 sp2C;
        u8 reserved30[8];
        f32 sp38;
        s32 sp3C;
        f32 sp40;
        u16 sp44;
        u8 reserved46[2];
        s32 sp48;
        s32 sp4C;
        u8 reserved50[8];
        s32 sp58;
        s32 sp5C;
        s32 sp60;
        s32 sp64;
        u8 tail[32];
    } local;
    PlayerRecord *temp_v0;
    f32 temp_f0;
    f32 temp_f14;
    f32 temp_f20;
    f32 temp_f2;
    f32 var_f0;
    f32 var_f0_2;
    s32 temp_v1_2;
    s32 var_s0_2;
    s32 var_v1;
    u16 temp_a0;
    u8 temp_v1;
    void *temp_s0;
    void *temp_v0_2;
    void *var_s0;

    temp_v1 = arg0->prefix[0xC];
    switch (temp_v1) {
    case 0:
        if (D_8012578C != 7) {
            (*(u16 *)((u8 *)(arg0) + 0xE)) = (u16) ((*(u16 *)((u8 *)(arg0) + 0xE)) + 0x200);
            return;
        }
        return;
    case 3:
        temp_s0 = controllerReadMirrored((*(u8 *)((u8 *)(arg0) + 0x18)));
        temp_v0 = playerGetRecord((u16) (*(u8 *)((u8 *)(arg0) + 0x18)));
        if ((*(s32 *)((u8 *)(temp_s0) + 8)) & temp_v0->controlFlags[4]) {
            if (gameGetCurrentState()->unk0 == 2U) {
                var_s0 = squadFindActiveUnit(playerGetRecord((u16) (*(u8 *)((u8 *)(arg0) + 0x18))));
            } else {
                var_s0 = squadSetModesFromVisibility(playerGetRecord((u16) (*(u8 *)((u8 *)(arg0) + 0x18))), 2);
            }
            if (var_s0 == NULL) {
                goto block_15;
            }
            goto block_20;
        }
block_15:
        if (((*(s32 *)((u8 *)(arg0) + 0x1C)) + 0x1E) < D_801B4AA8) {
            if (gameGetCurrentState()->unk0 == 2U) {
                var_s0 = squadFindActiveUnit(playerGetRecord((u16) (*(u8 *)((u8 *)(arg0) + 0x18))));
            } else {
                var_s0 = squadSetModesFromVisibility(playerGetRecord((u16) (*(u8 *)((u8 *)(arg0) + 0x18))), 0);
            }
            if (var_s0 != NULL) {
block_20:
                if ((temp_v0->locked == 0) && !((*(u16 *)((u8 *)(var_s0) + 0x14)) & 4)) {
                    (*(f32 *)((u8 *)(var_s0) + 0x3FC)) = (f32) (*(f32 *)((u8 *)(var_s0) + 0x400));
                }
                cameraAttachEffect(playerGetRecord((u16) (*(u8 *)((u8 *)(arg0) + 0x18))), (*(s32 *)((u8 *)(var_s0) + 0x504)));
                *arg1 = 2;
                return;
            }
        }
        break;
    case 2:
        var_s0_2 = 0;
        temp_v0_2 = controllerReadMirrored((*(u8 *)((u8 *)(arg0) + 0x18)));
        temp_f2 = (f32) ((*(s8 *)((u8 *)(temp_v0_2) + 0)) * 0xA) * D_801257B0;
        if (D_800710B8 <= temp_f2) {
            var_v1 = (s32) (temp_f2 - D_800710B8) | 0x80000000;
        } else {
            var_v1 = (s32) temp_f2;
        }
        temp_a0 = (*(u16 *)((u8 *)(arg0) + 0xE)) - var_v1;
        (*(u16 *)((u8 *)(arg0) + 0xE)) = temp_a0;
        temp_f20 = (f32) (*(s8 *)((u8 *)(temp_v0_2) + 1)) * D_auto_800710BC * D_801257B0;
        local.sp1C = (*(f32 *)((u8 *)(arg0) + 0x14)) + (temp_f20 * angleSin(temp_a0 & 0xFFFF));
        temp_f14 = (*(f32 *)((u8 *)(arg0) + 0x10)) + (temp_f20 * angleCos((*(u16 *)((u8 *)(arg0) + 0xE))));
        local.sp18 = temp_f14;
        if (pointInsideBounds(local.sp1C, temp_f14) != 0) {
            if (spatialRayCast(arg0 + 0x10, &local.sp18, 1, &local.sp20, -1) != 0) {
                if (local.sp20 >= 4U) {
                    local.sp58 = (*(s32 *)((u8 *)(&D_80071074) + 0));
                    local.sp5C = (*(s32 *)((u8 *)(&D_80071074) + 4));
                    local.sp60 = (*(s32 *)((u8 *)(&D_80071074) + 8));
                    local.sp64 = (*(s32 *)((u8 *)(&D_80071074) + 0xC));
                    local.sp3C = 0;
                    local.sp38 = local.sp24;
                    local.sp40 = local.sp2C;
                    local.sp48 = 0;
                    local.sp44 = (*(u16 *)((u8 *)(arg0) + 0xE));
                    local.sp4C = (s32) (*(u8 *)((u8 *)(arg0) + 0x18));
                    temp_v1_2 = (*(s32 *)((u8 *)(local.sp20) + 8));
                    if (D_802C3804[temp_v1_2].callback != NULL) {
                        D_802C3804[temp_v1_2].callback((QueryResult *) local.sp20, arg0, 0, &local.sp38, &local.sp58);
                    }
                    if (local.sp58 == 0) {
                        goto block_35;
                    }
                } else {
block_35:
                    var_s0_2 = 1;
                }
            }
            if (var_s0_2 != 0) {
                var_f0 = angleSin((*(u16 *)((u8 *)(arg0) + 0xE)));
                if (temp_f20 > 0.0f) {
                    var_f0 = -var_f0;
                }
                (*(f32 *)((u8 *)(arg0) + 0x14)) = (f32) (local.sp24 + var_f0);
                temp_f0 = angleCos((*(u16 *)((u8 *)(arg0) + 0xE)));
                if (!(temp_f20 > 0.0f)) {
                    var_f0_2 = local.sp2C + temp_f0;
                } else {
                    var_f0_2 = local.sp2C + -temp_f0;
                }
            } else {
                (*(f32 *)((u8 *)(arg0) + 0x14)) = local.sp1C;
                var_f0_2 = local.sp18;
            }
            (*(f32 *)((u8 *)(arg0) + 0x10)) = var_f0_2;
        }
        break;
    }
}
#else
INCLUDE_ASM("span_1000", queryObjectUpdateByKind);
#endif
void cameraApplyAnchorTarget(Unknown80078CF8 *record, s32 unused, Unknown80078CF8Part1 *source, void *target)
{
    switch (record->value0C) {
    case 0:
    case 2:
    case 3:
        matrixIdentity(target);
        targetSetRotationBasis(target, record->value14, 0, record->value10, record->value0E);
        break;
    case 1:
        modeAnimFrameMatrix(target, source->value04);
        break;
    }
}
void cameraApplyAnchorTargetIfEnabled(Unknown80078CF8 *record, s32 unused, s32 enabled,
                                       Unknown80078CF8Part1 *source, void *target)
{
    if (enabled == 1) {
        switch (record->value0C) {
        case 0:
        case 2:
        case 3:
            matrixIdentity(target);
            targetSetRotationBasis(target, record->value14, 0, record->value10, record->value0E);
            break;
        case 1:
            modeAnimFrameMatrix(target, source->value04);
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
    recordResetState1E8((Unknown8007902C *)D_8014E0D0);
    thread = (OSThread *)(D_8014E0D0 + 0x38);
    osCreateThread(thread, threadId, (void (*)(void *)) schedulerMessageLoop, (OSMesgQueue *)D_8014E0D0, &D_801502E0, priority);
    osStartThread(thread);
}
