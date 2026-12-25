#include "game/scene_records.h"
#include "include_asm.h"

INCLUDE_DATA("span_1000", D_8010CB5C);

#include "shared/bt_span_1000_code_8008b1f0.h"
#include "game/sys_80076000.h"





void effectKind2BTick(EffectKind2B *effect, s32 *result)
{
    s32 lifetime = effect->lifetime;

    if (lifetime != -1) {
        if (lifetime != 0) {
            effect->lifetime = lifetime - 1;
        } else {
            *result = 2;
            return;
        }
    }
    if (effect->mode == 1) {
        effect->value3E += (u32)effect->drift;
    }
    if (effect->mode != 3) {
        effect->blend += effect->blendStep;
        if (effect->blend >= 0x100) {
            effect->currentIndex = effect->nextIndex;
            effect->nextIndex = D_80142B70[effect->nextIndex];
            effect->blend = 0;
        }
    }
}

INCLUDE_DATA("span_1000", D_80075520);
#ifdef NON_MATCHING
s32 sceneGet(s32, s32, s32 *, s32 *);
s32 pointInsideRadius(s32, s32, f32, f32);
s32 matrixSetYRotationTranslation(s32 *, f32, s32, s32, f32, f32);
#include "game/display_state.h"

void effectDrawOverlayDisc(Unknown8010CAE8 *obj) {
    struct {
        u8 sp18;
        u8 reserved19[2];
        s8 sp1B;
        u8 reserved1C[4];
        u8 sp20;
        u8 reserved21[2];
        s8 sp23;
        u8 reserved24[4];
        s32 sp28;
        u8 reserved2C[72];
        s32 *sp74;
        u8 tail[32];
    } local;
    AttachedCamera *temp_s2;
    s32 *var_s2;
    s32 *var_s3;
    s32 *var_s5;
    PlayerRecord *temp_v0_2;
    Unknown8010CAE8 *temp_s6;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 var_f20;
    f32 var_f22;
    s32 *var_a2;
    s32 *var_a3;
    s32 temp_a0;
    s32 temp_a1;
    s32 temp_fp;
    s32 temp_s7;
    s32 temp_v1_3;
    s32 var_a0;
    s32 var_s1;
    s32 var_s3_2;
    s32 var_s5_2;
    u16 temp_s1;
    u16 temp_v0;
    u16 temp_v0_3;
    u16 temp_v0_5;
    u16 temp_v1_2;
    u16 temp_v1_4;
    u32 var_a0_2;
    u8 temp_v0_4;
    u8 temp_v1;

    var_s2 = &D_auto_80142C98;
    var_s3 = &D_auto_80142C9C;
    var_s5 = &D_auto_80142CA0;
    var_a3 = &local.sp28;
    var_a2 = &D_80075520;
    local.sp74 = &D_auto_80142CA4;
    do {
        temp_a0 = (*(s32 *)((u8 *)(var_a2) + 8));
        temp_a1 = (*(s32 *)((u8 *)(var_a2) + 0xC));
        (*(s32 *)((u8 *)(var_a3) + 0)) = (*(s32 *)((u8 *)(var_a2) + 0));
        (*(s32 *)((u8 *)(var_a3) + 4)) = (s32) (*(s32 *)((u8 *)(var_a2) + 4));
        (*(s32 *)((u8 *)(var_a3) + 8)) = temp_a0;
        (*(s32 *)((u8 *)(var_a3) + 0xC)) = temp_a1;
        var_a2 += 0x10;
        var_a3 += 0x10;
    } while (var_a2 != (&D_80075520 + 0x40));
    *var_a3 = *var_a2;
    var_f20 = D_80075564;
    var_s1 = 0xFF;
    temp_v1 = (*(u8 *)((u8 *)(obj) + 0x30));
    temp_fp = sceneGet(temp_a0, temp_a1, var_a2, var_a3);
    switch (temp_v1) {
    case 0:
        temp_v0 = (*(u16 *)((u8 *)(obj) + 0x32));
        temp_v1_2 = temp_v0 - 1;
        (*(u16 *)((u8 *)(obj) + 0x32)) = temp_v1_2;
        if ((temp_v0 << 0x10) > 0) {
            var_f20 -= (f32) (s16) temp_v1_2 * (*(f32 *)((u8 *)(obj) + 0x38));
        } else {
            var_a0 = 1;
            do {
                temp_v1_3 = (s32) ((f64) ((f32) var_a0 * (D_auto_80075570 / (f32) (*(s16 *)((u8 *)(obj) + 0x34)))) + D_auto_80075568);
                var_a0 += 2;
            } while (temp_v1_3 < 2);
            (*(f32 *)((u8 *)(obj) + 0x38)) = (f32) temp_v1_3;
            (*(u8 *)((u8 *)(obj) + 0x30)) = 1U;
        }
    case 3:
block_25:
        matrixSetYRotationTranslation(&local.sp28, (*(f32 *)((u8 *)(obj) + 0x10)), (*(s32 *)((u8 *)(obj) + 0x14)), (*(s32 *)((u8 *)(obj) + 0x18)), (*(f32 *)((u8 *)(obj) + 0x28)), (*(f32 *)((u8 *)(obj) + 0x24)));
        matrixAppendCachedList1(&local.sp28, 2);
        temp_s6 = obj + 0x10;
        temp_s7 = gameModeGet();
        if ((*(u8 *)((u8 *)(obj) + 0x30)) != 3) {
            menuAppendBackgroundList(1);
            if (obj->value0C != 0) {
                var_f22 = D_auto_80075584;
                textureLoadTileFromTable(0U, (u16) (*(u8 *)((u8 *)(obj) + 0x3C)), 0);
                var_a0_2 = 0;
            } else {
                var_f22 = D_auto_80075580;
                textureLoadTileFromTable(2U, (u16) (*(u8 *)((u8 *)(obj) + 0x3C)), 0);
                var_a0_2 = 2;
            }
            textureLoadTileFromTable(var_a0_2, (u16) (*(u8 *)((u8 *)(obj) + 0x3D)), 1);
            colorLerpRgba(&local.sp18, var_s2, var_s3, var_f20);
            local.sp1B = (s8) var_s1;
            colorLerpRgba(&local.sp20, var_s5, local.sp74, var_f20);
            var_s3_2 = 0;
            local.sp23 = (s8) (*(u16 *)((u8 *)(obj) + 0x40));
            frameSetOverlayEnvColor(&local.sp18);
            frameOverlaySetPrimColor(&local.sp20);
            var_s5_2 = 0x584;
            if (temp_s7 > 0) {
                do {
                    if (pointInsideRadius(temp_fp, var_s3_2, (*(f32 *)((u8 *)(obj) + 0x10)), (*(f32 *)((u8 *)(temp_s6) + 8))) == 0) {
                        var_s3_2 += 1;
                    } else if (sceneViewSphereIsCulled((*(f32 *)((u8 *)(obj) + 0x10)), (*(f32 *)((u8 *)(temp_s6) + 8)), var_f22, temp_fp + var_s5_2) != 0) {
                        var_s3_2 += 1;
                    } else {
                        temp_v0_2 = playerGetRecord(var_s3_2 & 0xFFFF);
                        temp_s1 = (*(u16 *)((u8 *)(temp_v0_2) + 0xFC));
                        temp_s2 = playerGetCamera(temp_v0_2);
                        frameCallList1(playerGetValue0F4(temp_v0_2));
                        frameLoadProjectionOverlay(&temp_v0_2->matrix, temp_s1);
                        matrixAppendCachedList1Alt(&temp_s2->view, 1);
                        var_s3_2 += 1;
                        frameCallList1((*(s32 *)((u8 *)(obj) + 0x2C)));
                    }
                    var_s5_2 += 0x2C;
                } while (var_s3_2 < temp_s7);
            }
        }
        return;
    case 1:
        temp_v0_3 = (u16) (*(s16 *)((u8 *)(obj) + 0x34));
        (*(s16 *)((u8 *)(obj) + 0x34)) = (s16) (temp_v0_3 - 1);
        if ((temp_v0_3 << 0x10) > 0) {
            temp_v0_4 = (*(u8 *)((u8 *)(obj) + 0x3E));
            var_f20 = (f32) ((temp_v0_4 ^ ((s32) (temp_v0_4 << 0x18) >> 0x1F)) & 0x7F) / D_auto_80075574;
        } else {
            (*(u8 *)((u8 *)(obj) + 0x30)) = 2U;
            (*(f32 *)((u8 *)(obj) + 0x38)) = (f32) (var_f20 / (f32) (s16) (*(u16 *)((u8 *)(obj) + 0x36)));
        }
        goto block_25;
    case 2:
        var_s2 = &D_auto_80142C9C;
        var_s3 = &D_auto_80142CA8;
        temp_v0_5 = (*(u16 *)((u8 *)(obj) + 0x36));
        var_s5 = &D_auto_80142CA4;
        local.sp74 = &D_80142CAC;
        temp_v1_4 = temp_v0_5 - 1;
        (*(u16 *)((u8 *)(obj) + 0x36)) = temp_v1_4;
        if ((temp_v0_5 << 0x10) > 0) {
            temp_f2 = var_f20;
            var_f20 -= (f32) (s16) temp_v1_4 * (*(f32 *)((u8 *)(obj) + 0x38));
            temp_f2_2 = (temp_f2 - var_f20) * D_auto_80075578;
            if (D_auto_8007557C <= temp_f2_2) {
                var_s1 = (s32) (temp_f2_2 - D_auto_8007557C) | 0x80000000;
            } else {
                var_s1 = (s32) temp_f2_2;
            }
        } else {
            (*(u8 *)((u8 *)(obj) + 0x30)) = 3U;
            var_s1 = 0;
        }
        goto block_25;
    }
}

#include "game/overlay_drawing.h"

void effectDrawOverlayQuad(void *obj) {
    struct {
        f32 sp18[3];
        f32 sp24[3];
        f32 sp30[3];
        f32 sp3C[3];
        u8 sp48;
        u8 reserved49[7];
        u8 sp50;
        u8 reserved51[2];
        s8 sp53;
        u8 reserved54[8];
        s32 sp5C;
        u8 tail[32];
    } local;
    AttachedCamera *temp_s3;
    PlayerRecord *temp_v0;
    f32 temp_f20;
    f32 temp_f20_2;
    f32 temp_f22;
    f32 temp_f24;
    f32 temp_f26;
    s32 var_a0;
    s32 var_a0_2;
    s32 var_s0;
    s32 var_s0_2;
    s32 var_s5;
    u16 temp_s1;
    u32 temp_v1;
    u8 temp_a0;
    u8 temp_a0_2;
    void *temp_a0_3;
    void *temp_a0_4;
    void *temp_s2;
    void *temp_v0_2;
    void *temp_v0_3;
    void *temp_v0_4;
    void *temp_v0_5;
    void *temp_v0_6;
    void *temp_v0_7;
    void *temp_v0_8;
    void *temp_v0_9;

    menuAppendBackgroundList(1);
    textureLoadTileFromTable(2U, (u16) (*(u8 *)((u8 *)(obj) + 0x3C)), 0);
    textureLoadTileFromTable(2U, (u16) (*(u8 *)((u8 *)(obj) + 0x3D)), 1);
    gfxAppendSlotMatrixList1(2);
    var_s5 = 0;
    temp_a0 = (*(u8 *)((u8 *)(obj) + 0x3E));
    temp_f20 = D_80075588;
    local.sp5C = gameModeGet();
    colorLerpRgba(&local.sp48, &D_80142CB0, &D_auto_80142CB4, (f32) ((temp_a0 ^ ((s32) (temp_a0 << 0x18) >> 0x1F)) & 0x7F) / temp_f20);
    temp_a0_2 = (*(u8 *)((u8 *)(obj) + 0x3F));
    colorLerpRgba(&local.sp50, &D_auto_80142CB8, &D_auto_80142CBC, (f32) ((temp_a0_2 ^ ((s32) (temp_a0_2 << 0x18) >> 0x1F)) & 0x7F) / temp_f20);
    local.sp53 = (s8) (*(u16 *)((u8 *)(obj) + 0x40));
    frameSetOverlayEnvColor(&local.sp48);
    frameOverlaySetPrimColor(&local.sp50);
    temp_f24 = (f32) (*(u16 *)((u8 *)(obj) + 0x20));
    temp_f26 = (f32) (*(u16 *)((u8 *)(obj) + 0x22));
    temp_s2 = obj + 0x10;
    if (local.sp5C > 0) {
        do {
            temp_v0 = playerGetRecord(var_s5 & 0xFFFF);
            temp_s1 = (*(u16 *)((u8 *)(temp_v0) + 0xFC));
            temp_s3 = playerGetCamera(temp_v0);
            frameCallList1(playerGetValue0F4(temp_v0));
            frameLoadProjectionOverlay(&temp_v0->matrix, temp_s1);
            matrixAppendCachedList1Alt(&temp_s3->view, 1);
            temp_v1 = (*(u32 *)((u8 *)(obj) + 0xC));
            switch (temp_v1) {
            case 2:
                temp_f22 = -temp_f24;
                temp_f20_2 = -temp_f26;
                planePointFromBasis(temp_s3, temp_s2, temp_f22, temp_f20_2, (f32 (*)[3]) &local.sp18[0]);
                planePointFromBasis(temp_s3, temp_s2, temp_f24, temp_f20_2, (f32 (*)[3]) &local.sp24[0]);
                planePointFromBasis(temp_s3, temp_s2, temp_f24, temp_f26, (f32 (*)[3]) &local.sp30[0]);
                planePointFromBasis(temp_s3, temp_s2, temp_f22, temp_f26, (f32 (*)[3]) &local.sp3C[0]);
                frameEmitQuad((s32) obj, (f32 (*)[3]) &local.sp18[0]);
                break;
            default:
                var_s0 = 0;
                if (temp_v1 != 4) {

                } else {
                    var_a0 = 0 * 0x10;
                    do {
                        temp_a0_3 = var_a0 + &D_auto_80142BE0;
                        temp_v0_2 = ((*(s32 *)((u8 *)(temp_a0_3) + 0)) * 0xC) + &D_auto_80142B80;
                        local.sp18[0] = (*(f32 *)((u8 *)(obj) + 0x10)) + (temp_f24 * (*(f32 *)((u8 *)(temp_v0_2) + 0)));
                        local.sp18[1] = (*(f32 *)((u8 *)(temp_s2) + 4)) + (temp_f26 * (*(f32 *)((u8 *)(temp_v0_2) + 4)));
                        local.sp18[2] = (*(f32 *)((u8 *)(temp_s2) + 8)) + (temp_f24 * (*(f32 *)((u8 *)(temp_v0_2) + 8)));
                        temp_v0_3 = ((*(s32 *)((u8 *)(temp_a0_3) + 4)) * 0xC) + &D_auto_80142B80;
                        local.sp24[0] = (*(f32 *)((u8 *)(obj) + 0x10)) + (temp_f24 * (*(f32 *)((u8 *)(temp_v0_3) + 0)));
                        local.sp24[1] = (*(f32 *)((u8 *)(temp_s2) + 4)) + (temp_f26 * (*(f32 *)((u8 *)(temp_v0_3) + 4)));
                        local.sp24[2] = (*(f32 *)((u8 *)(temp_s2) + 8)) + (temp_f24 * (*(f32 *)((u8 *)(temp_v0_3) + 8)));
                        temp_v0_4 = ((*(s32 *)((u8 *)(temp_a0_3) + 8)) * 0xC) + &D_auto_80142B80;
                        local.sp30[0] = (*(f32 *)((u8 *)(obj) + 0x10)) + (temp_f24 * (*(f32 *)((u8 *)(temp_v0_4) + 0)));
                        local.sp30[1] = (*(f32 *)((u8 *)(temp_s2) + 4)) + (temp_f26 * (*(f32 *)((u8 *)(temp_v0_4) + 4)));
                        local.sp30[2] = (*(f32 *)((u8 *)(temp_s2) + 8)) + (temp_f24 * (*(f32 *)((u8 *)(temp_v0_4) + 8)));
                        temp_v0_5 = ((*(s32 *)((u8 *)(temp_a0_3) + 0xC)) * 0xC) + &D_auto_80142B80;
                        local.sp3C[0] = (*(f32 *)((u8 *)(obj) + 0x10)) + (temp_f24 * (*(f32 *)((u8 *)(temp_v0_5) + 0)));
                        local.sp3C[1] = (*(f32 *)((u8 *)(temp_s2) + 4)) + (temp_f26 * (*(f32 *)((u8 *)(temp_v0_5) + 4)));
                        var_s0 += 1;
                        local.sp3C[2] = (*(f32 *)((u8 *)(temp_s2) + 8)) + (temp_f24 * (*(f32 *)((u8 *)(temp_v0_5) + 8)));
                        frameEmitQuad((s32) obj, (f32 (*)[3]) &local.sp18[0]);
                        var_a0 = var_s0 * 0x10;
                    } while (var_s0 < 4);
                }
                break;
            case 3:
                var_s0_2 = 0;
                var_a0_2 = 0 * 0x10;
                do {
                    temp_a0_4 = var_a0_2 + &D_auto_80142C68;
                    temp_v0_6 = ((*(s32 *)((u8 *)(temp_a0_4) + 0)) * 0xC) + &D_auto_80142C20;
                    local.sp18[0] = (*(f32 *)((u8 *)(obj) + 0x10)) + (temp_f24 * (*(f32 *)((u8 *)(temp_v0_6) + 0)));
                    local.sp18[1] = (*(f32 *)((u8 *)(temp_s2) + 4)) + (temp_f26 * (*(f32 *)((u8 *)(temp_v0_6) + 4)));
                    local.sp18[2] = (*(f32 *)((u8 *)(temp_s2) + 8)) + (temp_f24 * (*(f32 *)((u8 *)(temp_v0_6) + 8)));
                    temp_v0_7 = ((*(s32 *)((u8 *)(temp_a0_4) + 4)) * 0xC) + &D_auto_80142C20;
                    local.sp24[0] = (*(f32 *)((u8 *)(obj) + 0x10)) + (temp_f24 * (*(f32 *)((u8 *)(temp_v0_7) + 0)));
                    local.sp24[1] = (*(f32 *)((u8 *)(temp_s2) + 4)) + (temp_f26 * (*(f32 *)((u8 *)(temp_v0_7) + 4)));
                    local.sp24[2] = (*(f32 *)((u8 *)(temp_s2) + 8)) + (temp_f24 * (*(f32 *)((u8 *)(temp_v0_7) + 8)));
                    temp_v0_8 = ((*(s32 *)((u8 *)(temp_a0_4) + 8)) * 0xC) + &D_auto_80142C20;
                    local.sp30[0] = (*(f32 *)((u8 *)(obj) + 0x10)) + (temp_f24 * (*(f32 *)((u8 *)(temp_v0_8) + 0)));
                    local.sp30[1] = (*(f32 *)((u8 *)(temp_s2) + 4)) + (temp_f26 * (*(f32 *)((u8 *)(temp_v0_8) + 4)));
                    local.sp30[2] = (*(f32 *)((u8 *)(temp_s2) + 8)) + (temp_f24 * (*(f32 *)((u8 *)(temp_v0_8) + 8)));
                    temp_v0_9 = ((*(s32 *)((u8 *)(temp_a0_4) + 0xC)) * 0xC) + &D_auto_80142C20;
                    local.sp3C[0] = (*(f32 *)((u8 *)(obj) + 0x10)) + (temp_f24 * (*(f32 *)((u8 *)(temp_v0_9) + 0)));
                    local.sp3C[1] = (*(f32 *)((u8 *)(temp_s2) + 4)) + (temp_f26 * (*(f32 *)((u8 *)(temp_v0_9) + 4)));
                    var_s0_2 += 1;
                    local.sp3C[2] = (*(f32 *)((u8 *)(temp_s2) + 8)) + (temp_f24 * (*(f32 *)((u8 *)(temp_v0_9) + 8)));
                    frameEmitQuad((s32) obj, (f32 (*)[3]) &local.sp18[0]);
                    var_a0_2 = var_s0_2 * 0x10;
                } while (var_s0_2 < 3);
                break;
            }
            var_s5 += 1;
        } while (var_s5 < local.sp5C);
    }
}
#else
INCLUDE_ASM("span_1000", effectDrawOverlayDisc);
INCLUDE_ASM("span_1000", effectDrawOverlayQuad);
#endif
#include <ultra64.h>
#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_800a9fc4.h"

void frameEmitQuad(s32 unused, f32 (*v)[3]) {
    f32 one = D_8007558C;
    D_80142CC0 += 0x64;
    frameBeginVertexBatch();
    frameSetViewportScale(one, one);
    frameAddVertexXYZ((*v)[0], (*v)[1], (*v)[2]);
    v++;
    frameSetViewportScale(0.0f, one);
    frameAddVertexXYZ((*v)[0], (*v)[1], (*v)[2]);
    v++;
    frameSetViewportScale(0.0f, 0.0f);
    frameAddVertexXYZ((*v)[0], (*v)[1], (*v)[2]);
    v++;
    frameSetViewportScale(one, 0.0f);
    frameAddVertexXYZ((*v)[0], (*v)[1], (*v)[2]);
    frameEmitVertexLoadOverlay();
    frameEmitTriangleOverlay(0, 1, 2);
    frameEmitTriangleOverlay(0, 2, 3);
}

#include "shared/bt_records.h"
#include "shared/bt_externs.h"

void effectDispatchIfListNotFull(Unknown8010CAE8 *obj) {
    void *other = obj;

    if (frameListsIsFull() == 0) {
        if (obj->value0C < 2) {
            effectDrawOverlayDisc(obj);
        } else {
            effectDrawOverlayQuad(other);
        }
    }
}
void unitCancelValue1C(Unknown8009F34C *record, s32 enabled)
{
    if (enabled == 0) {
        record->value1C = 0;
    }
}
