#include "game/render_calls.h"
#include "include_asm.h"

#include <ultra64.h>
#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_800f29f0.h"
void demoCameraInit(void)
{
    u8 first;
    first = randomNext() % (u32)D_80141050;
    D_8035BC72 = 0;
    D_8035BC70 = first;
    D_8035BC71 = (u32)(first + 1) % (u32)D_80141050;
    D_8035BC74 = randomNext();
    D_8035BC75 = randomNext();
    D_8035BC76 = 0;
    D_8035BC78 = 0x80;
    D_8035BC68 = D_80074F78;
    D_8035BC6C = D_80074F78;
    perspectiveBuildMatrix(&D_8035BC80, &D_8035BCC4, 37.0f, 4.0f / 3.0f, D_80074F7C, D_80074F80, D_80074F84);
}

#include "shared/bt_records.h"
#include "shared/bt_externs.h"

void quadCornersFromExtents(EffectKind2D *extents, Vec3f *center, Vec3f *corners) {
    f32 cosine = angleCos(0);
    f32 offsetZ = extents->halfWidth * -angleSin(0);
    f32 halfHeight = extents->halfHeight;
    f32 offsetX = extents->halfWidth * cosine;

    corners[0].z = corners[3].z = center->z + offsetZ;
    corners[0].x = corners[3].x = center->x + offsetX;
    corners[1].z = corners[2].z = center->z - offsetZ;
    corners[1].x = corners[2].x = center->x - offsetX;
    corners[0].y = corners[1].y = center->y - halfHeight;
    corners[2].y = corners[3].y = center->y + halfHeight;
}
#ifdef NON_MATCHING
#include "game/overlay_drawing.h"

void hudDrawRotatingOverlay(s32 arg0) {
    struct {
        f32 sp28;
        f32 sp2C;
        f32 sp30;
        f32 sp34;
        f32 sp38;
        f32 sp3C;
        f32 sp40;
        f32 sp44;
        f32 sp48;
        f32 sp4C;
        f32 sp50;
        f32 sp54;
        f32 sp58;
        f32 sp5C;
        f32 sp60;
        u8 reserved64[4];
        u8 sp68;
        u8 reserved69[7];
        u8 sp70;
        u8 reserved71[7];
        f32 sp78[17];
        u8 tail[32];
    } local;
    f32 *var_a2;
    f32 *var_a3;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f10;
    f32 temp_f10_2;
    f32 temp_f12;
    f32 temp_f12_2;
    f32 temp_f14;
    f32 temp_f14_2;
    f32 temp_f20;
    f32 temp_f20_2;
    f32 temp_f20_3;
    f32 temp_f20_4;
    f32 temp_f22;
    f32 temp_f28;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f30;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f4_3;
    f32 temp_f4_4;
    f32 temp_f6;
    f32 temp_f6_2;
    f32 temp_f8;
    f32 temp_f8_2;
    s16 temp_v0;
    s32 var_s0;
    s32 var_s0_2;
    s32 var_v0;
    u8 temp_a1;
    u8 temp_a3;
    u8 temp_v1;

    var_a3 = &local.sp78[0];
    var_a2 = &D_80074F88;
    do {
        (*(f32 *)((u8 *)(var_a3) + 0)) = (*(f32 *)((u8 *)(var_a2) + 0));
        (*(s32 *)((u8 *)(var_a3) + 4)) = (s32) (*(s32 *)((u8 *)(var_a2) + 4));
        (*(s32 *)((u8 *)(var_a3) + 8)) = (s32) (*(s32 *)((u8 *)(var_a2) + 8));
        (*(s32 *)((u8 *)(var_a3) + 0xC)) = (s32) (*(s32 *)((u8 *)(var_a2) + 0xC));
        var_a2 += 4;
        var_a3 += 4;
    } while (var_a2 != (void *)((u8 *)&D_80074F88 + 0x40));
    *var_a3 = *var_a2;
    D_auto_8035BCC0 = 0;
    matrixIdentity((f32 (*)[4]) &local.sp78[0]);
    temp_f22 = D_auto_80074FD8;
    matrixBuildLookAt((f32 (*)[4]) &local.sp78[0], D_80074FCC, D_auto_80074FD0, -1500.0f, D_80074FCC, D_auto_80074FD0, D_auto_80074FD4, 0.0f, temp_f22, 0.0f);
    temp_a3 = (*(u8 *)((u8 *)(&D_8035BC74) + 0)) + 1;
    temp_v0 = (u16) D_8035BC76 + (u16) D_8035BC78;
    (*(u8 *)((u8 *)(&D_8035BC74) + 0)) = temp_a3;
    (*(u8 *)((u8 *)(&D_8035BC74) + 1)) = (u8) ((*(u8 *)((u8 *)(&D_8035BC74) + 1)) + 1);
    D_8035BC76 = temp_v0;
    var_v0 = temp_a3 << 0x18;
    if ((u32) (temp_v0 & 0xFFFF) >= 0x100U) {
        temp_a1 = D_8035BC70 + 1;
        temp_v1 = D_8035BC71 + 1;
        D_8035BC76 = 0;
        D_8035BC70 = temp_a1;
        D_8035BC71 = temp_v1;
        D_8035BC70 = (u8) ((u32) (temp_a1 & 0xFF) % (u32) D_80141050);
        D_8035BC71 = (u8) ((u32) (temp_v1 & 0xFF) % (u32) D_80141050);
        var_v0 = temp_a3 << 0x18;
    }
    temp_f20 = D_auto_80074FDC;
    colorLerpRgba(&local.sp68, &D_80141124, &D_auto_80141128, (f32) ((temp_a3 ^ (var_v0 >> 0x1F)) & 0x7F) / temp_f20);
    colorLerpRgba(&local.sp70, &D_auto_8014112C, &D_auto_80141130, (f32) (((*(u8 *)((u8 *)(&D_8035BC74) + 1)) ^ ((s32) ((*(u8 *)((u8 *)(&D_8035BC74) + 1)) << 0x18) >> 0x1F)) & 0x7F) / temp_f20);
    frameSetVertexColor(&local.sp70);
    frameSetOverlayEnvColor(&local.sp68);
    D_auto_80141122 = (*(u8 *)((u8 *)(&D_8035BC72) + 1));
    D_auto_80141121 = (*(u8 *)((u8 *)(&D_8035BC72) + 1));
    D_80141120[0] = (*(u8 *)((u8 *)(&D_8035BC72) + 1));
    frameOverlaySetPrimColor(D_80141120);
    var_s0 = 0;
    frameCallList1(&D_auto_801410B8);
    textureLoadBlockFromTable(3, arg0 & 0xFFFF);
    gfxAppendSlotMatrixList1(2);
    temp_f20_2 = angleCos(0U);
    temp_f30 = temp_f20_2 * D_auto_80074FE0;
    temp_f28 = angleSin(0U) * D_auto_80074FE0;
    do {
        temp_f2 = (f32) var_s0;
        temp_f4 = (temp_f28 * temp_f2) + D_auto_80074FE4;
        local.sp5C = D_auto_80074FEC;
        local.sp58 = temp_f4;
        local.sp60 = (temp_f30 * temp_f2) + D_auto_80074FE8;
        temp_f20_3 = angleCos(0U);
        temp_f0 = D_8035BC68 * -angleSin(0U);
        temp_f12 = local.sp5C - D_8035BC6C;
        temp_f2_2 = local.sp5C + D_8035BC6C;
        temp_f8 = D_8035BC68 * temp_f20_3;
        temp_f14 = local.sp60 + temp_f0;
        temp_f6 = temp_f4 + temp_f8;
        local.sp38 = temp_f12;
        temp_f10 = local.sp60 - temp_f0;
        local.sp2C = temp_f12;
        local.sp50 = temp_f2_2;
        local.sp44 = temp_f2_2;
        temp_f4_2 = temp_f4 - temp_f8;
        local.sp54 = temp_f14;
        local.sp30 = temp_f14;
        local.sp4C = temp_f6;
        local.sp28 = temp_f6;
        local.sp48 = temp_f10;
        local.sp3C = temp_f10;
        local.sp40 = temp_f4_2;
        local.sp34 = temp_f4_2;
        playerGetCamera(playerGetRecord(0U));
        var_s0 += 1;
        frameLoadProjectionOverlay(D_8035BC80, D_8035BCC4);
        matrixAppendCachedList1Alt(&local.sp78[0], 1);
        frameBeginVertexBatch();
        frameSetViewportScale(0.0f, temp_f22);
        frameAddVertexXYZ(local.sp28, local.sp2C, local.sp30);
        frameSetViewportScale(temp_f22, temp_f22);
        frameAddVertexXYZ(local.sp34, local.sp38, local.sp3C);
        frameSetViewportScale(temp_f22, 0.0f);
        frameAddVertexXYZ(local.sp40, local.sp44, local.sp48);
        frameSetViewportScale(0.0f, 0.0f);
        frameAddVertexXYZ(local.sp4C, local.sp50, local.sp54);
        frameEmitVertexLoadOverlay();
        frameEmitTriangleOverlay(0, 1, 2);
        frameEmitTriangleOverlay(0, 2, 3);
    } while (var_s0 < 2);
    var_s0_2 = 0;
    frameCallList1(&D_auto_80141058);
    textureLoadTileFromTable(0U, (u16) D_8035BC70, 1);
    do {
        temp_f2_3 = (f32) var_s0_2;
        temp_f4_3 = (temp_f28 * temp_f2_3) + D_auto_80074FF0;
        local.sp5C = D_auto_80074FF8;
        local.sp58 = temp_f4_3;
        local.sp60 = (temp_f30 * temp_f2_3) + D_auto_80074FF4;
        temp_f20_4 = angleCos(0U);
        temp_f0_2 = D_8035BC68 * -angleSin(0U);
        temp_f12_2 = local.sp5C - D_8035BC6C;
        temp_f2_4 = local.sp5C + D_8035BC6C;
        temp_f8_2 = D_8035BC68 * temp_f20_4;
        temp_f14_2 = local.sp60 + temp_f0_2;
        temp_f6_2 = temp_f4_3 + temp_f8_2;
        local.sp38 = temp_f12_2;
        temp_f10_2 = local.sp60 - temp_f0_2;
        local.sp2C = temp_f12_2;
        local.sp50 = temp_f2_4;
        local.sp44 = temp_f2_4;
        temp_f4_4 = temp_f4_3 - temp_f8_2;
        local.sp54 = temp_f14_2;
        local.sp30 = temp_f14_2;
        local.sp4C = temp_f6_2;
        local.sp28 = temp_f6_2;
        local.sp48 = temp_f10_2;
        local.sp3C = temp_f10_2;
        local.sp40 = temp_f4_4;
        local.sp34 = temp_f4_4;
        playerGetCamera(playerGetRecord(0U));
        var_s0_2 += 1;
        frameLoadProjectionOverlay(D_8035BC80, D_8035BCC4);
        matrixAppendCachedList1Alt(&local.sp78[0], 1);
        frameBeginVertexBatch();
        frameSetViewportScale(0.0f, temp_f22);
        frameAddVertexXYZ(local.sp28, local.sp2C, local.sp30);
        frameSetViewportScale(temp_f22, temp_f22);
        frameAddVertexXYZ(local.sp34, local.sp38, local.sp3C);
        frameSetViewportScale(temp_f22, 0.0f);
        frameAddVertexXYZ(local.sp40, local.sp44, local.sp48);
        frameSetViewportScale(0.0f, 0.0f);
        frameAddVertexXYZ(local.sp4C, local.sp50, local.sp54);
        frameEmitVertexLoadOverlay();
        frameEmitTriangleOverlay(0, 1, 2);
        frameEmitTriangleOverlay(0, 2, 3);
    } while (var_s0_2 < 2);
}

typedef struct Record800F4DFCA {
    s32 value00;
    s32 value04;
    s32 value08;
} Record800F4DFCA;

typedef struct Record800F4DFCB {
    u8 reserved00[0x4];
    s32 value04;
    s32 value08;
} Record800F4DFCB;

typedef struct Record800F4DFCC {
    u8 reserved00[0x4];
    s32 value04;
} Record800F4DFCC;

void gfxAppendFilledRect(Gfx **arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8) {
    void *temp_t1;
    void *temp_t1_2;
    void *temp_t1_3;
    void *temp_t1_4;
    void *temp_t1_5;
    void *temp_t1_6;
    void *temp_t1_7;

    temp_t1 = *arg0;
    temp_t1_2 = temp_t1 + 8;
    temp_t1_3 = temp_t1_2 + 8;
    temp_t1_4 = temp_t1_3 + 8;
    temp_t1_5 = temp_t1_4 + 8;
    temp_t1_6 = temp_t1_5 + 8;
    temp_t1_7 = temp_t1_6 + 8;
    ((Record800F4DFCA *)temp_t1)->value00 = 0xE7000000;
    ((Record800F4DFCA *)temp_t1)->value04 = 0;
    ((Record800F4DFCA *)temp_t1)->value08 = 0xFCFFFFFF;
    ((Record800F4DFCB *)temp_t1_2)->value04 = 0xFFFDF6FB;
    ((Record800F4DFCB *)temp_t1_2)->value08 = 0xB900031D;
    ((Record800F4DFCB *)temp_t1_3)->value04 = 0x504240;
    ((Record800F4DFCB *)temp_t1_3)->value08 = 0xFA000101;
    ((Record800F4DFCB *)temp_t1_4)->value04 = (s32) ((arg5 << 0x18) | ((arg6 & 0xFF) << 0x10) | ((arg7 & 0xFF) << 8) | (arg8 & 0xFF));
    ((Record800F4DFCB *)temp_t1_4)->value08 = (s32) (((((arg1 + arg3) * 4) & 0xFFF) << 0xC) | ((((arg2 + arg4) * 4) & 0xFFF) | 0xE4000000));
    ((Record800F4DFCB *)temp_t1_5)->value04 = (s32) ((((arg1 * 4) & 0xFFF) << 0xC) | ((arg2 * 4) & 0xFFF));
    ((Record800F4DFCB *)temp_t1_5)->value08 = 0xB4000000;
    ((Record800F4DFCB *)temp_t1_6)->value04 = 0;
    ((Record800F4DFCB *)temp_t1_6)->value08 = 0xB3000000;
    ((Record800F4DFCC *)temp_t1_7)->value04 = 0x04000400;
    *arg0 = temp_t1_7 + 8;
}

#include "game/frame_state.h"
#include "game/mapped_data.h"
#include "shared/bt_span_1000_code_800f45c8.h"


s32 arithDecompressBlock(u32 sourceSize, u8 *source, u32 destinationSize, u8 *destination) {
    s32 i, symbol, offset, length;
    s32 cursor;
    u32 written;
    u8 value;

    D_auto_8035CD1C = 0;
    D_auto_8035CD20 = 0x20000;
    D_8035CD24 = 0;
    D_80362104 = 0;
    D_80362108 = 0;
    D_auto_803620F4 = sourceSize;
    D_803620FC = source;
    D_auto_803620F8 = destinationSize;
    D_auto_80362100 = destination;
    D_auto_8035BCD0 = ((u32)source[0] << 24) | ((u32)source[1] << 16) |
                     ((u32)source[2] << 8) | source[3];
    D_803620FC += 4;
    if (D_auto_8035BCD0 == 0 || destinationSize < D_auto_8035BCD0) {
        return -1;
    }
    randomFillState();
    compressInitModel();
    for (i = 4096 - 60 - 1; i >= 0; i--) {
        D_auto_8035BCE0[i] = ' ';
    }
    cursor = 4096 - 60;
    written = 0;
    while (written < D_auto_8035BCD0) {
        symbol = arithDecodeSymbol();
        if (symbol < 256) {
            *D_auto_80362100++ = symbol;
            D_auto_8035BCE0[cursor] = symbol;
            cursor = (cursor + 1) & 0xFFF;
            written++;
        } else {
            offset = (cursor - arithDecodePosition() - 1) & 0xFFF;
            length = symbol - 253;
            for (i = 0; i < length; i++) {
                value = D_auto_8035BCE0[(offset + i) & 0xFFF];
                *D_auto_80362100++ = value;
                D_auto_8035BCE0[cursor] = value;
                cursor = (cursor + 1) & 0xFFF;
                written++;
            }
        }
    }
    return 0;
}
#else
INCLUDE_ASM("span_1000", hudDrawRotatingOverlay);
INCLUDE_ASM("span_1000", gfxAppendFilledRect);
INCLUDE_ASM("span_1000", arithDecompressBlock);
#endif
