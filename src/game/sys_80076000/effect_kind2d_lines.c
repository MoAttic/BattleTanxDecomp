#include "game/unit_actions.h"
#include "game/render_calls.h"
#include "include_asm.h"

#include "shared/bt_span_1000_code_8008b1f0.h"
#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_800f29f0.h"
#include "span_1000/code_8008f4ec.h"










s32 effectSpawnKind2D(EffectKind2DParams *params)
{
    EffectKind2D *effect;
    u8 phase;

    effect = effectAllocate(1, 0x2D, 0x3C);
    if (effect == 0) {
        return -1;
    }
    effect->position = params->position;
    effect->angle = params->angle;
    effect->value1C = params->value10;
    effect->panelCount = params->panelCount;
    effect->lifetime = params->lifetime;
    effect->halfWidth = params->halfWidth;
    effect->halfHeight = params->halfHeight;
    phase = randomNext() & 7;
    effect->frame = phase;
    effect->glow = 0x80;
    effect->nextFrame = (phase + 1) % D_80142CD0;
    effect->envPhase = randomNext();
    effect->primPhase = randomNext();
    effect->frameBlend = 0;
    effect->frameBlendStep = 0x80;
    return 0;
}

#include <ultra64.h>
#include "shared/bt_records.h"
#include "shared/bt_externs.h"

void effectUpdateKind2DFrames(EffectKind2D *effect) {
    s32 timer;
    u16 phase;

    timer = effect->lifetime;
    if (timer != -1) {
        if (timer != 0) {
            effect->lifetime = timer - 1;
        }
    }
    if (effect->glow > 0) {
        effect->glow -= randomNext() & 1;
        if (effect->glow < 0) {
            effect->glow = 0;
        }
    }
    effect->envPhase++;
    effect->primPhase++;
    phase = effect->frameBlend + effect->frameBlendStep;
    effect->frameBlend = phase;
    if (phase >= 0x100) {
        effect->frame++;
        effect->nextFrame++;
        effect->frame = effect->frame % D_80142CD0;
        effect->frameBlend = 0;
        effect->nextFrame = effect->nextFrame % D_80142CD0;
    }
}
#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_800f29f0.h"
void quadCornersKind2D(EffectKind2D *quad, f32 *center, f32 corners[4][3]) {
    u16 angle = quad->angle;
    f32 cosValue = angleCos(angle);
    f32 dz = quad->halfWidth * -angleSin(angle);
    f32 h = quad->halfHeight;
    f32 dx = quad->halfWidth * cosValue;

    corners[0][2] = corners[3][2] = center[2] + dz;
    corners[0][0] = corners[3][0] = center[0] + dx;
    corners[1][2] = corners[2][2] = center[2] - dz;
    corners[1][0] = corners[2][0] = center[0] - dx;
    corners[0][1] = corners[1][1] = center[1] - h;
    corners[2][1] = corners[3][1] = center[1] + h;
}

#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800e9538.h"
#include "shared/bt_span_1000_code_8008011c.h"
#ifdef NON_MATCHING
#include "game/overlay_drawing.h"

void effectKind2DDrawLineTextured(EffectKind2D *line, f32 *pos) {
    f32 sp10;
    f32 sp14;
    f32 sp18;
    f32 sp1C;
    f32 sp20;
    f32 sp24;
    f32 sp28;
    f32 sp2C;
    f32 sp30;
    f32 sp34;
    f32 sp38;
    f32 sp3C;
    u8 sp40[4];
    u8 sp48[4];
    f32 sp50;
    f32 sp54;
    f32 sp58;
    AttachedCamera *temp_s1;
    AttachedCamera *temp_s1_2;
    PlayerRecord *temp_v0_2;
    PlayerRecord *temp_v0_3;
    ViewMatrix *var_fp;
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
    f32 temp_f24;
    f32 temp_f24_2;
    f32 temp_f26;
    f32 temp_f28;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f6;
    f32 temp_f6_2;
    f32 temp_f6_3;
    f32 temp_f6_4;
    f32 temp_f8;
    f32 temp_f8_2;
    f32 temp_f8_3;
    f32 temp_f8_4;
    s32 temp_s5;
    s32 var_s2;
    s32 var_s2_2;
    s32 var_s3;
    s32 var_s3_2;
    u16 temp_s0;
    u16 temp_s0_2;
    u16 var_s7;
    u8 temp_v0;
    u8 temp_v1;
    u8 temp_v1_2;

    temp_v1 = (*(u8 *)((u8 *)(line) + 0x34));
    temp_f20 = D_80075590;
    colorLerpRgba(sp40, &D_80142CD8, &D_auto_80142CDC, (f32) ((temp_v1 ^ ((s32) (temp_v1 << 0x18) >> 0x1F)) & 0x7F) / temp_f20);
    temp_v1_2 = (*(u8 *)((u8 *)(line) + 0x35));
    colorLerpRgba(sp48, &D_auto_80142CE0, &D_auto_80142CE4, (f32) ((temp_v1_2 ^ ((s32) (temp_v1_2 << 0x18) >> 0x1F)) & 0x7F) / temp_f20);
    frameSetVertexColor(sp48);
    frameSetOverlayEnvColor(sp40);
    temp_v0 = (*(u8 *)((u8 *)(line) + 0x33));
    D_auto_80142CD6 = temp_v0;
    D_auto_80142CD5 = temp_v0;
    D_80142CD4 = temp_v0;
    frameOverlaySetPrimColor(&D_80142CD4);
    menuAppendBackgroundList(4);
    textureLoadBlockFromTable(1, 0);
    gfxAppendSlotMatrixList1(2);
    var_s7 = 0;
    temp_s5 = gameModeGet();
    temp_f20_2 = angleCos((u32) line->angle);
    temp_f28 = temp_f20_2 * D_auto_80075594;
    var_fp = NULL;
    temp_f24 = D_auto_80075598;
    var_s3 = 0;
    temp_f26 = angleSin((u32) line->angle) * D_auto_80075594;
    do {
        temp_f2 = (f32) var_s3;
        sp50 = (*(f32 *)((u8 *)(pos) + 0)) + (temp_f26 * temp_f2);
        sp58 = (*(f32 *)((u8 *)(pos) + 8)) + (temp_f28 * temp_f2);
        sp54 = (*(f32 *)((u8 *)(pos) + 4));
        temp_s0 = line->angle;
        temp_f20_3 = angleCos((u32) temp_s0);
        temp_f8 = line->halfWidth;
        temp_f6 = (*(f32 *)((u8 *)(line) + 0x2C));
        temp_f0 = temp_f8 * -angleSin((u32) temp_s0);
        temp_f12 = sp54 - temp_f6;
        temp_f2_2 = sp54 + temp_f6;
        temp_f8_2 = temp_f8 * temp_f20_3;
        temp_f14 = sp58 + temp_f0;
        temp_f6_2 = sp50 + temp_f8_2;
        var_s2 = 0;
        sp20 = temp_f12;
        temp_f10 = sp58 - temp_f0;
        sp14 = temp_f12;
        sp38 = temp_f2_2;
        sp2C = temp_f2_2;
        temp_f4 = sp50 - temp_f8_2;
        sp3C = temp_f14;
        sp18 = temp_f14;
        sp34 = temp_f6_2;
        sp10 = temp_f6_2;
        sp30 = temp_f10;
        sp24 = temp_f10;
        sp28 = temp_f4;
        sp1C = temp_f4;
        if (temp_s5 > 0) {
            do {
                temp_v0_2 = playerGetRecord(var_s2 & 0xFFFF);
                temp_s1 = playerGetCamera(temp_v0_2);
                var_fp = &temp_v0_2->matrix;
                var_s7 = (*(u16 *)((u8 *)(temp_v0_2) + 0xFC));
                frameCallList1(playerGetValue0F4(temp_v0_2));
                frameLoadProjectionOverlay(var_fp, var_s7);
                matrixAppendCachedList1Alt(&temp_s1->view, 1);
                var_s2 += 1;
                frameBeginVertexBatch();
                frameSetViewportScale(0.0f, temp_f24);
                frameAddVertexXYZ(sp10, sp14, sp18);
                frameSetViewportScale(temp_f24, temp_f24);
                frameAddVertexXYZ(sp1C, sp20, sp24);
                frameSetViewportScale(temp_f24, 0.0f);
                frameAddVertexXYZ(sp28, sp2C, sp30);
                frameSetViewportScale(0.0f, 0.0f);
                frameAddVertexXYZ(sp34, sp38, sp3C);
                frameEmitVertexLoadOverlay();
                frameEmitTriangleOverlay(0, 1, 2);
                frameEmitTriangleOverlay(0, 2, 3);
            } while (var_s2 < temp_s5);
        }
        var_s3 += 1;
    } while (var_s3 < 2);
    menuAppendBackgroundList(3);
    temp_f24_2 = D_auto_8007559C;
    var_s3_2 = 0;
    textureLoadTileFromTable(0U, (u16) (*(u8 *)((u8 *)(line) + 0x30)), 1);
    do {
        temp_f2_3 = (f32) var_s3_2;
        sp50 = (*(f32 *)((u8 *)(pos) + 0)) + (temp_f26 * temp_f2_3);
        sp58 = (*(f32 *)((u8 *)(pos) + 8)) + (temp_f28 * temp_f2_3);
        sp54 = (*(f32 *)((u8 *)(pos) + 4));
        temp_s0_2 = line->angle;
        temp_f20_4 = angleCos((u32) temp_s0_2);
        temp_f8_3 = line->halfWidth;
        temp_f6_3 = (*(f32 *)((u8 *)(line) + 0x2C));
        temp_f0_2 = temp_f8_3 * -angleSin((u32) temp_s0_2);
        temp_f12_2 = sp54 - temp_f6_3;
        temp_f2_4 = sp54 + temp_f6_3;
        temp_f8_4 = temp_f8_3 * temp_f20_4;
        temp_f14_2 = sp58 + temp_f0_2;
        temp_f6_4 = sp50 + temp_f8_4;
        var_s2_2 = 0;
        sp20 = temp_f12_2;
        temp_f10_2 = sp58 - temp_f0_2;
        sp14 = temp_f12_2;
        sp38 = temp_f2_4;
        sp2C = temp_f2_4;
        temp_f4_2 = sp50 - temp_f8_4;
        sp3C = temp_f14_2;
        sp18 = temp_f14_2;
        sp34 = temp_f6_4;
        sp10 = temp_f6_4;
        sp30 = temp_f10_2;
        sp24 = temp_f10_2;
        sp28 = temp_f4_2;
        sp1C = temp_f4_2;
        if (temp_s5 > 0) {
            do {
                temp_v0_3 = playerGetRecord(var_s2_2 & 0xFFFF);
                temp_s1_2 = playerGetCamera(temp_v0_3);
                frameCallList1(playerGetValue0F4(temp_v0_3));
                frameLoadProjectionOverlay(var_fp, var_s7 & 0xFFFF);
                matrixAppendCachedList1Alt(&temp_s1_2->view, 1);
                var_s2_2 += 1;
                frameBeginVertexBatch();
                frameSetViewportScale(0.0f, temp_f24_2);
                frameAddVertexXYZ(sp10, sp14, sp18);
                frameSetViewportScale(temp_f24_2, temp_f24_2);
                frameAddVertexXYZ(sp1C, sp20, sp24);
                frameSetViewportScale(temp_f24_2, 0.0f);
                frameAddVertexXYZ(sp28, sp2C, sp30);
                frameSetViewportScale(0.0f, 0.0f);
                frameAddVertexXYZ(sp34, sp38, sp3C);
                frameEmitVertexLoadOverlay();
                frameEmitTriangleOverlay(0, 1, 2);
                frameEmitTriangleOverlay(0, 2, 3);
            } while (var_s2_2 < temp_s5);
        }
        var_s3_2 += 1;
    } while (var_s3_2 < 2);
}
#else
INCLUDE_ASM("span_1000", effectKind2DDrawLineTextured);
#endif
void effectKind2DDrawLine(EffectKind2D *line) {
    f32 pos[3];
    f32 c;
    f32 step;
    f32 s;
    f32 dx;
    f32 dz;
    s32 i;

    i = 0;
    c = angleCos(line->angle);
    s = angleSin(line->angle);
    step = line->halfWidth + line->halfWidth;
    dz = step * -s;
    dx = step * c;
    pos[2] = line->position.z - dz * line->panelCount / D_800755A0;
    pos[0] = line->position.x - dx * line->panelCount / D_800755A0;
    pos[1] = line->position.y;
    for (; i < line->panelCount; i++) {
        effectKind2DDrawLineTextured(line, pos);
        pos[2] += dz;
        pos[0] += dx;
    }
}
typedef struct EffectKind1C {
    EffectHeader header;
    s8 state;
    u8 index;
    s32 kind;
    s16 duration;
    s32 elapsed;
    f32 x, z;
    u16 angle;
    void *owner;
    s32 serial;
    u8 variant;
    s8 mode;
} EffectKind1C;

s32 effectSpawnKind1C(void *owner, s32 packed, f32 x, f32 z, u16 angle, u8 value) {
    s32 scale;
    u16 flags = packed;
    u32 bits;
    u8 *counts;
    EffectKind1C *effect;

    scale = 30;
    effect = effectAllocate(1, 0x1C, 0x34);
    if (!effect) {
        return -1;
    }
    if (D_80134E64 == 0) {
        scale = 45;
    }
    bits = flags;
    effect->kind = (bits >> 2) & 3;
    effect->state = 0;
    effect->index = flags & 3;
    effect->elapsed = 0;
    effect->owner = owner;
    effect->duration = scale * ((bits >> 4) & 0xFF);
    if (owner) {
        effect->serial = ((s32 *)owner)[1];
    }
    effect->x = x;
    effect->z = z;
    effect->angle = angle;
    effect->variant = value;
    effect->mode = (bits >> 12) & 3;
    counts = (u8 *)sceneGet() + effect->index;
    counts[0x560]++;
    return 0;
}

#ifdef NON_MATCHING
#include "game/vehicle_data.h"
s32 spatialQueryBox(AreaBox *, s32, u32 *, s32 *);

void effectKind1CUpdate(void *arg0, s32 *arg1) {
    u32 hits[16];
    AreaBox sp60;
    s32 sp78;
    PlayerRecord *temp_s4;
    s16 *unitId;
    s32 temp_v0;
    s32 temp_v1;
    s32 var_s1;
    u32 *var_s0;
    u32 temp_v1_2;
    u32 var_s3;
    void *temp_a0;

    temp_a0 = (*(void **)((u8 *)(arg0) + 0x28));
    temp_s4 = playerGetRecord((u16) (*(u8 *)((u8 *)(arg0) + 0xD)));
    if (temp_a0 != NULL) {
        if ((*(s32 *)((u8 *)(temp_a0) + 4)) == (*(s32 *)((u8 *)(arg0) + 0x2C))) {
            if ((*(u8 *)((u8 *)(temp_a0) + 0xE)) != 0) {
                playerShowTimedMessage(playerGetRecord(0U), 0x22, 3.0f);
                goto block_4;
            }
            goto block_5;
        }
block_4:
        *arg1 = 2;
        return;
    }
block_5:
    if (((((*(u8 *)((u8 *)(arg0) + 0x30)) != 0x45) && ((*(u8 *)((u8 *)(arg0) + 0x31)) != 1)) || (temp_s4->progressFlags & 1)) && (((*(s32 *)((u8 *)(arg0) + 0x18)) + (*(s16 *)((u8 *)(arg0) + 0x14))) < D_801B4AA8) && (var_s3 = 0, ((randomNext() & 0xF) == 0)) && (countdownIsActive(temp_s4) & 0xFF)) {
        temp_v1 = (*(s32 *)((u8 *)(arg0) + 0x10));
        switch (temp_v1) {
        case 0:
            break;
        case 1:
            var_s3 = 1;
            break;
        case 3:
            randomNext();

        case 2:
            var_s3 = 2;
            break;
        }
        areaBoxInitForShape((*(f32 *)((u8 *)(arg0) + 0x1C)), (*(f32 *)((u8 *)(arg0) + 0x20)), ((*(u16 *)((u8 *)(arg0) + 0x24)) + 0x200) & 0xFFFF, var_s3, &sp60, D_800755B0);
        var_s1 = 0;
        if ((spatialQueryBox(&sp60, 0x10, hits, &sp78) & 0xFF) && (var_s0 = hits, (sp78 > 0))) {
loop_24:
            temp_v1_2 = *var_s0;
            if (temp_v1_2 >= 4U) {
                temp_v0 = (*(s32 *)((u8 *)(temp_v1_2) + 8));
                switch (temp_v0) {
                case 26:
                    if (D_auto_802C393C != NULL) {
                        D_auto_802C393C(*var_s0, (s32) arg0, 4, 0, 0);
                    }
                    goto block_30;
                case 5:
                    if (temp_v1_2 == (*(void **)((u8 *)(arg0) + 0x28))) {
                        goto block_30;
                    }
                    break;
                }
            } else {
block_30:
                var_s1 += 1;
                var_s0++;
                if (var_s1 >= sp78) {
                    var_s1 = 0;
                    goto block_32;
                }
                goto loop_24;
            }
        } else {
block_32:
            unitId = temp_s4->unitIds;
loop_33:
            var_s1 += 1;
            if ((*(u8 *)((u8 *)(unitGetRecord(*unitId)) + 1)) != 0) {
                unitId++;
                if (var_s1 >= 5) {

                } else {
                    goto loop_33;
                }
            } else {
                unitSpawnDeathEffect(*unitId, (u16) (*(u8 *)((u8 *)(arg0) + 0xD)), arg0 + 0x1C, (s32) var_s3, (u8) (s32) (*(u8 *)((u8 *)(arg0) + 0x30)), 0U, 1U);
                (*(s32 *)((u8 *)(arg0) + 0x18)) = (s32) D_801B4AA8;
                countdownTick(temp_s4);
            }
        }
    }
}
#else
INCLUDE_ASM("span_1000", effectKind1CUpdate);
#endif
INCLUDE_DATA("span_1000", D_8010D844);
