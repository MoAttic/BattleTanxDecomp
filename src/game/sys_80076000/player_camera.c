#include "game/effect_calls.h"
#include "include_asm.h"
#include "shared/bt_unit.h"
#include "shared/bt_player.h"

#include <ultra64.h>
#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_800f29f0.h"
void playerOrderShuffle(void)
{
    D_801260A0[0] = randomNext() & 3;
    do {
        D_801260A0[1] = randomNext() & 3;
    } while (D_801260A0[1] == D_801260A0[0]);
    do {
        D_801260A0[2] = randomNext() & 3;
    } while (D_801260A0[2] == D_801260A0[1] || D_801260A0[2] == D_801260A0[0]);
    do {
        D_801260A0[3] = randomNext() & 3;
    } while (D_801260A0[3] == D_801260A0[1] || D_801260A0[3] == D_801260A0[0] || D_801260A0[3] == D_801260A0[2]);
    D_801260A4[D_801260A0[0]] = 0;
    D_801260A4[D_801260A0[1]] = 1;
    D_801260A4[D_801260A0[2]] = 2;
    D_801260A4[D_801260A0[3]] = 3;
}

#ifdef NON_MATCHING
#include "game/viewport_data.h"
#include "shared/bt_span_1000_code_800f29f0.h"

void playerInitCameraView(void *arg0, void *arg1) {
    StageRecord *sp24;
    GameSettings *temp_s0;
    StageRecord *temp_v0;
    Vec3f *(*var_v1_3)[3];
    f32 var_f0;
    f32 var_f20;
    f32 var_f4;
    f32 nearPlane, farPlane;
    s32 temp_a0;
    s32 temp_a0_3;
    s32 temp_a0_4;
    s32 temp_a1;
    s32 temp_s0_2;
    s32 temp_s3;
    s32 temp_v0_3;
    s32 temp_v1_10;
    s32 temp_v1_2;
    s32 temp_v1_5;
    s32 temp_v1_6;
    s32 temp_v1_7;
    s32 temp_v1_8;
    s32 temp_v1_9;
    s32 var_a0;
    s32 var_a1;
    s32 var_s2;
    s32 var_s2_2;
    s32 var_s2_3;
    s32 var_s2_4;
    s32 var_s2_5;
    s32 var_s2_6;
    s32 var_s2_7;
    s32 var_s5;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v0_3;
    s32 var_v0_5;
    s32 var_v0_7;
    s32 var_v1_2;
    s8 temp_v0_4;
    u16 *var_a1_2;
    u16 temp_v1;
    u16 temp_v1_4;
    u16 var_v1;
    u32 *temp_t0;
    u32 *var_a2;
    u32 *var_a3;
    u32 temp_v1_3;
    u8 *temp_v0_2;
    u8 var_v0_4;
    u8 var_v0_6;
    void *temp_a0_2;
    void *temp_fp;
    void *temp_s0_3;
    void *temp_s6;
    void *var_a0_2;

    temp_s3 = sceneGet();
    temp_v0 = gameGetCurrentState();
    sp24 = temp_v0;
    var_s2 = 0;
    temp_s0 = sp24 + (((*(u8 *)((u8 *)(temp_v0) + 0x217)) * 0x90) + 0x1C) + ((*(u16 *)((u8 *)(arg1) + 0)) * 0x24);
    bzero(arg0, 0x348);
    var_v1 = (*(u16 *)((u8 *)(arg1) + 2));
    do {
        ((s16 *)arg0)[(u16)var_s2] = var_v1;
        var_s2 += 1;
        var_v1 += 1;
    } while ((u32) (var_s2 & 0xFFFF) < 5U);
    (*(u16 *)((u8 *)(arg0) + 0x20)) = (u16) (*(u16 *)((u8 *)(arg1) + 2));
    (*(s32 *)((u8 *)(arg0) + 0xF4)) = (s32) (*(s32 *)((u8 *)(arg1) + 0xC));
    (*(s32 *)((u8 *)(arg0) + 0xF8)) = (s32) (*(s32 *)((u8 *)(arg1) + 8));
    (*(u16 *)((u8 *)(arg0) + 0x16)) = (u16) (*(u16 *)((u8 *)(arg1) + 0));
    (*(u8 *)((u8 *)(arg0) + 0x1BC)) = (u8) (*(u8 *)((u8 *)(arg1) + 0x1D));
    (*(u8 *)((u8 *)(arg0) + 0x1BD)) = (u8) (*(u8 *)((u8 *)(arg1) + 0x1E));
    (*(u8 *)((u8 *)(arg0) + 0x1BE)) = (u8) (*(u8 *)((u8 *)(arg1) + 0x1F));
    (*(s8 *)((u8 *)(arg0) + 0x23)) = 0;
    (*(u8 *)((u8 *)(arg0) + 0x1BF)) = (u8) (*(u8 *)((u8 *)(arg1) + 0x20));
    (*(s32 *)((u8 *)(arg0) + 0x18)) = 1;
    (*(s32 *)((u8 *)(arg0) + 0x1C)) = 1;
    (*(s16 *)((u8 *)(arg0) + 0x44)) = 1;
    (*(u8 *)((u8 *)(arg0) + 0x15)) = (u8) (*(u8 *)((u8 *)(arg1) + 0x21));
    temp_v1 = (*(u16 *)((u8 *)(arg1) + 0x2C));
    (*(u16 *)((u8 *)(arg0) + 0x3C)) = temp_v1;
    (*(u16 *)((u8 *)(arg0) + 0x3A)) = temp_v1;
    if ((D_auto_80135772 != 0) && (temp_v1 == 0) && (gameStateModeIs3To6() != 0) && ((*(u16 *)((u8 *)(arg0) + 0x16)) == 0)) {
        (*(u16 *)((u8 *)(arg0) + 0x3C)) = 1U;
        (*(u16 *)((u8 *)(arg0) + 0x3A)) = 1U;
    }
    (*(u16 *)((u8 *)(arg0) + 0x3E)) = (u16) (*(u16 *)((u8 *)(arg1) + 0x2E));
    (*(u16 *)((u8 *)(arg0) + 0x40)) = (u16) (*(u16 *)((u8 *)(arg1) + 0x30));
    (*(u16 *)((u8 *)(arg0) + 0x42)) = (u16) (*(u16 *)((u8 *)(arg1) + 0x32));
    temp_a0 = (*(s32 *)((u8 *)(arg1) + 0x14));
    (*(s32 *)((u8 *)(arg0) + 0xC)) = temp_a0;
    temp_v0_2 = tableEntry72Get(temp_a0);
    gameSettingsMerge(temp_v0_2 + 0x18, temp_s0);
    (*(s32 *)((u8 *)(arg0) + 0x10)) = 1;
    if (value80137900Get() != 0) {
        (*(s32 *)((u8 *)(arg0) + 0x148)) = 0;
        (*(s32 *)((u8 *)(arg0) + 0x144)) = 0;
    } else {
        (*(s32 *)((u8 *)(arg0) + 0x148)) = (s32) (*(s32 *)((u8 *)((*(void **)((u8 *)(arg1) + 4))) + 0));
        (*(s32 *)((u8 *)(arg0) + 0x144)) = (s32) (*(s32 *)((u8 *)((*(void **)((u8 *)(arg1) + 4))) + 4));
    }
    (*(s32 *)((u8 *)(arg0) + 0x14C)) = 1;
    slotClear(arg0 + 0x150);
    var_v1_2 = 0;
    var_v0 = 0 & 0xFFFF;
    do {
        (*(s32 *)((u8 *)(((var_v0 * 4) + arg0)) + 0x190)) = 0;
        var_v1_2 += 1;
        var_v0 = var_v1_2 & 0xFFFF;
    } while ((u32) (var_v1_2 & 0xFFFF) < 2U);
    (*(f32 *)((u8 *)(arg0) + 0x190)) = (f32) temp_s0->aggressiveness;
    (*(f32 *)((u8 *)(arg0) + 0x194)) = (f32) temp_s0->intelligence;
    (*(f32 *)((u8 *)(arg0) + 0x330)) = (f32) (temp_s0->aggressiveness * D_80072DA0);
    (*(s32 *)((u8 *)(arg0) + 0x198)) = 0;
    (*(s32 *)((u8 *)(arg0) + 0x19C)) = 0;
    (*(s32 *)((u8 *)(arg0) + 0x1A0)) = 0;
    (*(s8 *)((u8 *)(arg0) + 0x1A4)) = 1;
    (*(s8 *)((u8 *)(arg0) + 0x1A5)) = 1;
    (*(f32 *)((u8 *)(arg0) + 0x334)) = (f32) (temp_s0->intelligence * D_80072DA0);
    (*(s16 *)((u8 *)(arg0) + 0x1A8)) = 0xFF;
    (*(s16 *)((u8 *)(arg0) + 0x1AA)) = 0xFF;
    (*(s16 *)((u8 *)(arg0) + 0x1AC)) = 0;
    (*(u8 *)((u8 *)(arg0) + 0x1A6)) = (u8) (*(u8 *)((u8 *)(arg1) + 0x11));
    (*(s32 *)((u8 *)(arg0) + 0x30C)) = (s32) (*(s32 *)((u8 *)(arg1) + 0x34));
    (*(f32 *)((u8 *)(arg0) + 0x31C)) = (f32) temp_s0->aiSpeed;
    (*(f32 *)((u8 *)(arg0) + 0x320)) = (f32) temp_s0->aiFireRate;
    (*(f32 *)((u8 *)(arg0) + 0x324)) = (f32) temp_s0->railFireRate;
    (*(f32 *)((u8 *)(arg0) + 0x328)) = (f32) temp_s0->offRailFireRate;
    var_s2_2 = 0;
    (*(f32 *)((u8 *)(arg0) + 0x32C)) = (f32) temp_s0->railSpeed;
    do {
        temp_v0_3 = var_s2_2 & 0xFFFF;
        temp_a0_2 = (temp_v0_3 * 2) + arg0;
        (*(u16 *)((u8 *)(temp_a0_2) + 0x338)) = (u16) temp_s0->gunDamage[temp_v0_3];
        var_s2_2 += 1;
        (*(u16 *)((u8 *)(temp_a0_2) + 0x340)) = (u16) temp_s0->gunFireRate[temp_v0_3];
    } while ((u32) (var_s2_2 & 0xFFFF) < 4U);
    if ((*(u8 *)((u8 *)(arg0) + 0x1A6)) != 0) {
        (*(f32 *)((u8 *)(arg0) + 0x310)) = (f32) temp_s0->offense;
        (*(f32 *)((u8 *)(arg0) + 0x314)) = (f32) temp_s0->defense;
        (*(f32 *)((u8 *)(arg0) + 0x318)) = (f32) temp_s0->resurrection;
    } else {
        temp_v1_2 = (*(s32 *)((u8 *)(arg0) + 0x30C));
        switch (temp_v1_2) {
        case 0:
            var_f0 = D_auto_80072DA4;
            (*(f32 *)((u8 *)(arg0) + 0x310)) = var_f0;
            break;
        case 2:
            var_f0 = D_auto_80072DA8;
            (*(f32 *)((u8 *)(arg0) + 0x310)) = var_f0;
            break;
        default:
        case 1:
            var_f0 = D_auto_80072DAC;
            (*(f32 *)((u8 *)(arg0) + 0x310)) = var_f0;
            break;
        }
        (*(f32 *)((u8 *)(arg0) + 0x314)) = var_f0;
        (*(f32 *)((u8 *)(arg0) + 0x318)) = var_f0;
    }
    (*(u8 *)((u8 *)(arg0) + 0x1AE)) = (u8) (*(u8 *)((u8 *)(arg1) + 0x10));
    (*(s8 *)((u8 *)(arg0) + 0x1AF)) = 0;
    (*(s32 *)((u8 *)(arg0) + 0x208)) = (s32) (*(s32 *)((u8 *)(arg1) + 0x24));
    (*(s32 *)((u8 *)(arg0) + 0x210)) = (s32) (*(s32 *)((u8 *)(arg1) + 0x28));
    (*(s32 *)((u8 *)(arg0) + 0x214)) = (s32) (*(s32 *)((u8 *)(arg1) + 0x28));
    var_s2_3 = 0;
    (*(s32 *)((u8 *)(arg0) + 0x218)) = 0;
    (*(s32 *)((u8 *)(arg0) + 0x21C)) = 0;
    (*(s32 *)((u8 *)(arg0) + 0x20C)) = (s32) (*(u8 *)((u8 *)((temp_s3 + (*(u16 *)((u8 *)(arg0) + 0x16)))) + 0x560));
    var_v0_2 = 0 & 0xFFFF;
    do {
        (*(s32 *)((u8 *)(((var_v0_2 * 4) + arg0)) + 0x260)) = 0;
        var_s2_3 += 1;
        var_v0_2 = var_s2_3 & 0xFFFF;
    } while ((u32) (var_s2_3 & 0xFFFF) < 0x28U);
    (*(u8 *)((u8 *)(arg0) + 0x22)) = 0U;
    (*(s32 *)((u8 *)(arg0) + 0x304)) = 0x1E;
    (*(s8 *)((u8 *)(arg0) + 0x24)) = 0;
    (*(u8 *)((u8 *)(arg0) + 0x25)) = 0U;
    (*(u8 *)((u8 *)(arg0) + 0x38)) = (u8) (*(s32 *)((u8 *)(arg1) + 0x18));
    if (value80137900Get() != 0) {
        var_s2_4 = 0;
        if ((*(s32 *)((u8 *)(arg1) + 0x18)) > 0) {
            do {
                temp_s0_2 = var_s2_4 & 0xFFFF;
                (*(s8 *)((u8 *)(&D_801260F8) + 0)) = (s8) (temp_s0_2 == 0);
                (*(s8 *)((u8 *)(&D_801260F8) + 0x12)) = 1;
                (*(u16 *)((u8 *)(&D_801260F8) + 2)) = (u16) (*(u16 *)((u8 *)(arg1) + 0));
                (*(s16 *)((u8 *)(&D_801260F8) + 0x14)) = offsetForKind((*(u16 *)((u8 *)(arg1) + 0)), temp_s0_2);
                (*(u8 *)((u8 *)(&D_801260F8) + 0x16)) = 0U;
                (*(s32 *)((u8 *)(&D_801260F8) + 0x18)) = 0;
                (*(s8 *)((u8 *)(&D_801260F8) + 0x1E)) = 0;
                unitSpawnDeathEffectSlot(((s16 *)arg0)[temp_s0_2], &D_801260F8);
                var_s2_4 += 1;
            } while ((var_s2_4 & 0xFFFF) < (*(s32 *)((u8 *)(arg1) + 0x18)));
        }
    } else {
        temp_v1_3 = gameGetCurrentState()->mode;
        if ((temp_v1_3 < 7U) && (temp_v1_3 >= 3U)) {
            var_s5 = 0;
            if ((*(u8 *)((u8 *)(arg1) + 0x11)) == 0) {
                temp_v1_4 = (*(u16 *)((u8 *)(arg1) + 0));
                temp_a0_3 = (*(s32 *)((u8 *)(((temp_v1_4 * 4) + temp_s3)) + 0x370));
                var_s2_5 = 0;
                if (temp_a0_3 > 0) {
                    do {
                        temp_v1_5 = var_s2_5 & 0xFFFF;
                        if ((*(s32 *)((u8 *)((temp_s3 + ((temp_v1_5 * 0x18) + (temp_v1_4 * 0x78)))) + 0x38C)) == 0xA) {
                            var_s5 = temp_v1_5;
                        }
                        var_s2_5 += 1;
                    } while ((var_s2_5 & 0xFFFF) < temp_a0_3);
                }
            }
            var_v0_3 = 5;
            if ((*(u8 *)((u8 *)(arg0) + 0x1A6)) == 0) {
                var_v0_3 = (*(s32 *)((u8 *)((((*(u16 *)((u8 *)(arg1) + 0)) * 4) + temp_s3)) + 0x370));
            }
            (*(u8 *)((u8 *)(arg0) + 0x38)) = (u8) var_v0_3;
            var_s2_6 = 0;
            if ((*(s32 *)((u8 *)((((*(u16 *)((u8 *)(arg1) + 0)) * 4) + temp_s3)) + 0x370)) > 0) {
                temp_s6 = &D_801260F8 + 0x16;
                temp_fp = &D_801260F8 + 0x18;
                var_a1 = 0 & 0xFFFF;
                do {
                    temp_v0_4 = var_a1 == var_s5;
                    (*(s8 *)((u8 *)(&D_801260F8) + 0)) = temp_v0_4;
                    if (temp_v0_4 & 0xFF) {
                        (*(u16 *)((u8 *)(arg0) + 0x20)) = (u16) ((s16 *)arg0)[var_a1];
                    }
                    (*(u16 *)((u8 *)(&D_801260F8) + 2)) = (u16) (*(u16 *)((u8 *)(arg1) + 0));
                    temp_a0_4 = var_a1 * 0x18;
                    (*(s32 *)((u8 *)(&D_801260F8) + 8)) = 0;
                    (*(f32 *)((u8 *)(&D_801260F8) + 4)) = (f32) (*(f32 *)((u8 *)((temp_s3 + (temp_a0_4 + ((*(u16 *)((u8 *)(arg1) + 0)) * 0x78)))) + 0x380));
                    (*(f32 *)((u8 *)(&D_801260F8) + 0xC)) = (f32) (*(f32 *)((u8 *)((temp_s3 + (temp_a0_4 + ((*(u16 *)((u8 *)(arg1) + 0)) * 0x78)))) + 0x384));
                    (*(s8 *)((u8 *)(&D_801260F8) + 0x12)) = 0;
                    (*(u16 *)((u8 *)(&D_801260F8) + 0x10)) = (u16) (*(u16 *)((u8 *)((temp_s3 + (temp_a0_4 + ((*(u16 *)((u8 *)(arg1) + 0)) * 0x78)))) + 0x388));
                    temp_v1_6 = (*(s32 *)((u8 *)((temp_s3 + (temp_a0_4 + ((*(u16 *)((u8 *)(arg1) + 0)) * 0x78)))) + 0x38C));
                    if (temp_v1_6 < 0xA) {
                        (*(s32 *)((u8 *)(&D_801260F8) + 0x18)) = temp_v1_6;
                    } else {
                        (*(s32 *)((u8 *)(&D_801260F8) + 0x18)) = (s32) (*(s32 *)((u8 *)((temp_v0_2 + (temp_v1_6 * 4))) + -0x24));
                    }
                    temp_a1 = var_s2_6 & 0xFFFF;
                    D_auto_80126116 = (*(u8 *)((u8 *)((temp_s3 + ((((*(u16 *)((u8 *)(arg1) + 0)) * 0xF) + (temp_a1 * 3)) * 8))) + 0x390));
                    if ((*(u8 *)((u8 *)(arg1) + 0x11)) != 0) {
                        var_v0_4 = 0;
                    } else {
                        var_v0_4 = temp_a1 == var_s5;
                    }
                    (*(u8 *)((u8 *)(&D_801260F8) + 0x16)) = var_v0_4;
                    if (((*(u8 *)((u8 *)(arg1) + 0x11)) != 0) || (gameGetCurrentState()->mode == 7U)) {
                        D_80126114 = 0x40;
                    } else {
                        D_80126114 = 0;
                    }
                    var_v0_5 = var_s2_6 & 0xFFFF;
                    if ((*(u8 *)((u8 *)(arg0) + 0x1A6)) == 0) {
                        if (((*(s32 *)((u8 *)(&D_801260F8) + 0x18)) == 2) && (viewObjectIsSelectable(arg0, temp_s3) != 0)) {
                            if ((*(u8 *)((u8 *)(arg0) + 0x25)) == 0) {
                                (*(u8 *)((u8 *)(arg0) + 0x25)) = 1U;
                            } else {
                                (*(u16 *)((u8 *)(temp_fp) + 4)) = (u16) ((*(u16 *)((u8 *)(temp_fp) + 4)) | 0x100);
                            }
                        } else if ((*(u8 *)((u8 *)(&D_801260F8) + 0x16)) != 0) {
                            (*(s8 *)((u8 *)(arg0) + 0x24)) = 1;
                        } else {
                            (*(u16 *)((u8 *)(temp_s6) + 6)) = (u16) ((*(u16 *)((u8 *)(temp_s6) + 6)) | 0x100);
                        }
                        var_v0_5 = var_s2_6 & 0xFFFF;
                    }
                    var_s2_6 += 1;
                    unitSpawnDeathEffectSlot(((s16 *)arg0)[var_v0_5], &D_801260F8);
                    var_a1 = var_s2_6 & 0xFFFF;
                } while ((var_s2_6 & 0xFFFF) < (*(s32 *)((u8 *)((((*(u16 *)((u8 *)(arg1) + 0)) * 4) + temp_s3)) + 0x370)));
            }
        } else {
            var_s2_7 = 0;
            if (*temp_v0_2 != 0) {
                do {
                    temp_v1_7 = var_s2_7 & 0xFFFF;
                    if (gameGetCurrentState()->mode == 7U) {
                        var_a0 = var_s2_7 & 0xFFFF;
                    } else {
                        switch (temp_v1_7) {
                        case 0:
                            var_a0 = 0;
                            break;
                        case 1:
                            var_a0 = *temp_v0_2 - 1;
                            break;
                        default:
                            var_a0 = (var_s2_7 & 0xFFFF) - 1;
                            break;
                        }
                    }
                    if ((u8) (*(u8 *)((u8 *)(arg0) + 0x22)) < (u8) (*(u8 *)((u8 *)(arg0) + 0x38))) {
                        (*(s8 *)((u8 *)(&D_801260F8) + 0)) = (s8) ((var_s2_7 & 0xFFFF) == 0);
                        (*(u16 *)((u8 *)(&D_801260F8) + 2)) = (u16) (*(u16 *)((u8 *)(arg1) + 0));
                        temp_v1_8 = var_a0 * 0xC;
                        (*(s32 *)((u8 *)(&D_801260F8) + 8)) = 0;
                        (*(f32 *)((u8 *)(&D_801260F8) + 4)) = *(f32 *)(temp_v1_8 + (*(void **)((u8 *)(arg1) + 4)));
                        (*(f32 *)((u8 *)(&D_801260F8) + 0xC)) = (f32) (*(f32 *)((u8 *)((temp_v1_8 + (*(void **)((u8 *)(arg1) + 4)))) + 4));
                        (*(s8 *)((u8 *)(&D_801260F8) + 0x12)) = 0;
                        (*(u16 *)((u8 *)(&D_801260F8) + 0x10)) = (u16) (*(u16 *)((u8 *)((temp_v1_8 + (*(void **)((u8 *)(arg1) + 4)))) + 8));
                        if (D_80134E68 == 0) {
                            (*(s32 *)((u8 *)(&D_801260F8) + 0x18)) = (s32) (*(s32 *)((u8 *)(((var_a0 * 4) + temp_v0_2)) + 4));
                        } else {
                            (*(s32 *)((u8 *)(&D_801260F8) + 0x18)) = 0;
                        }
                        if ((*(u8 *)((u8 *)(arg1) + 0x11)) != 0) {
                            var_v0_6 = 0;
                        } else {
                            var_v0_6 = (var_s2_7 & 0xFFFF) == 0;
                        }
                        (*(u8 *)((u8 *)(&D_801260F8) + 0x16)) = var_v0_6;
                        if (((*(u8 *)((u8 *)(arg1) + 0x11)) != 0) || (gameGetCurrentState()->mode == 7U)) {
                            D_80126114 = 0x40;
                            var_v0_7 = var_s2_7 & 0xFFFF;
                        } else {
                            D_80126114 = 0;
                            var_v0_7 = var_s2_7 & 0xFFFF;
                        }
                        (*(s8 *)((u8 *)(&D_801260F8) + 0x1E)) = 0;
                        unitSpawnDeathEffectSlot(((s16 *)arg0)[var_v0_7], &D_801260F8);
                    } else if ((*(u8 *)((u8 *)(arg1) + 0x11)) == 0) {
                        (*(u16 *)((u8 *)(arg0) + 0x3A)) = (u16) ((*(u16 *)((u8 *)(arg0) + 0x3A)) + 1);
                    }
                    var_s2_7 += 1;
                } while ((u32) (var_s2_7 & 0xFFFF) < (u8) *temp_v0_2);
            }
        }
    }
    if ((*(u8 *)((u8 *)(arg1) + 0x1C)) != 0) {
        (*(s8 *)((u8 *)(arg0) + 0x308)) = 1;
        (*(s8 *)((u8 *)(arg0) + 0x309)) = 1;
    }
    temp_v1_9 = (*(s32 *)((u8 *)(arg1) + 0xC));
    if (temp_v1_9 != 0) {
        if (temp_v1_9 == &D_auto_010001E0) {
            var_f20 = D_auto_80072DB0;
        } else {
            temp_v1_10 = (*(s32 *)((u8 *)(sp24) + 0x1CC));
            if ((temp_v1_10 == 2) || ((temp_v1_10 == 3) && ((*(u16 *)((u8 *)(arg1) + 0)) == 0))) {
                var_f20 = D_auto_80072DB4;
            } else {
                var_f20 = D_auto_80072DB8;
            }
        }
        var_a0_2 = arg0 + 0x100;
        if (value80125854Get() & 0xFF) {
            nearPlane = D_auto_80072DBC;
            farPlane = viewDistanceLimit();
            var_a0_2 = arg0 + 0x100;
            var_a1_2 = arg0 + 0xFC;
            var_f4 = D_auto_80072DC0;
        } else {
            nearPlane = D_auto_80072DC4;
            farPlane = D_auto_80072DC8;
            var_f4 = D_auto_80072DCC;
            var_a1_2 = arg0 + 0xFC;
        }
        perspectiveBuildMatrix(var_a0_2, var_a1_2, 37.0f, var_f20, nearPlane, farPlane, var_f4);
        temp_s0_3 = unitGetRecord((s16) (*(u16 *)((u8 *)(arg0) + 0x20)));
        if (value80137900Get() != 0) {
            queryObjectInit(arg0 + 0x48, D_80126128[0][0], cameraEffectCreate(0, 0, 0, 1, (s32) (*(u8 *)((u8 *)(arg0) + 0x17))), 3);
        } else {
            var_v1_3 = D_80126140;
            if (gameModeGet() >= 2) {
                var_v1_3 = (Vec3f *(*)[3]) D_80126140[1];
            }
            queryObjectInit(arg0 + 0x48, (*var_v1_3)[(*(s32 *)((u8 *)(temp_s0_3) + 0x18))], (*(s32 *)((u8 *)(temp_s0_3) + 0x504)), 2);
            (*(s8 *)((u8 *)(arg0) + 0xF0)) = 1;
            (*(s32 *)((u8 *)(arg0) + 0xEC)) = (s32) (*(s32 *)((u8 *)(temp_s0_3) + 0x504));
        }
    }
    var_a3 = arg0 + 0x1C0;
    var_a2 = D_803282A8[(*(u8 *)((u8 *)(arg0) + 0x15))];
    temp_t0 = &var_a2[0x10];
    do {
        (*(u32 *)((u8 *)(var_a3) + 0)) = (*(u32 *)((u8 *)(var_a2) + 0));
        (*(u32 *)((u8 *)(var_a3) + 4)) = (u32) var_a2[1];
        (*(u32 *)((u8 *)(var_a3) + 8)) = (u32) var_a2[2];
        (*(u32 *)((u8 *)(var_a3) + 0xC)) = (u32) var_a2[3];
        var_a2 += 0x10;
        var_a3 += 0x10;
    } while (var_a2 != temp_t0);
    *var_a3 = *var_a2;
    (*(u8 *)((u8 *)(arg0) + 0x204)) = (u8) D_803283B8[(*(u8 *)((u8 *)(arg0) + 0x15))];
}
#else
INCLUDE_ASM("span_1000", playerInitCameraView);
#endif
#include "shared/bt_span_1000_code_800a27d0.h"




















#include "shared/bt_span_1000_code_8007a470.h"
#include "shared/bt_span_1000_code_80091a60.h"
#include "shared/bt_unit.h"
#include "span_1000/code_800a27d0.h"


                 /* extern */
                 /* extern */
                                /* extern */
                           /* extern */
                          /* unable to generate initializer: unknown type; const */
                          /* unable to generate initializer: unknown type; const */







void playerCameraAttachToUnit(PlayerRecord *player) {
    Vec3f **offsets;
    s32 var_v0;
    CombatUnit *unit;
    unit = unitGetRecord(player->selectedUnit);
    if (unit->visible != 0) {
        if (player->soundMode == 1) {
            var_v0 = gameModeGet();
            offsets = (var_v0 >= 3) ? D_80126140[1] : D_80126140[0];
        } else {
            var_v0 = gameModeGet();
            offsets = (var_v0 >= 3) ? D_80126128[1] : D_80126128[0];
        }
        cameraSetEyeOffsetBlended(&player->camera, offsets[unit->kind]);
        cameraSetAnchor(&player->camera, unit->effect);
    }
}
#ifdef NON_MATCHING
#include "game/vehicle_data.h"
void *controllerReadMirrored(u16);
s32 playerAdvanceSlot474(void *);
s32 unitResolveTargetRoute(s16 *);
s32 playerCameraCycleTarget(s16 *);
s32 playerCameraFindTarget(s16 *);

s32 playerUpdateCameraControl(s16 *arg0) {
    PlayerRecord *player = (PlayerRecord *)arg0;
    Vec3f *(*var_v1)[3];
    Vec3f *(*var_v1_2)[3];
    f32 temp_f2;
    s16 *temp_s0;
    s16 *temp_s0_2;
    s16 *var_s0_2;
    s16 temp_a0;
    s16 temp_a0_2;
    s32 temp_v0;
    s32 temp_v0_4;
    s32 temp_v1;
    s32 var_s0;
    s32 var_s3;
    u32 var_s2_2;
    void *temp_v0_2;
    void *temp_v0_3;
    void *var_s2;

    var_s2 = NULL;
    if (player->isAi == 0) {
        var_s2 = controllerReadMirrored(player->type);
        if (((*(s32 *)((u8 *)(var_s2) + 8)) & 0x1000) && (D_8012578C != 0)) {
            if ((u32) D_8012578C < 3U) {
                player->paused = (u8) (player->paused ^ 1);
            } else if (((u32) D_8012578C < 8U) && ((u32) D_8012578C >= 6U)) {
                D_auto_801B4AD4 = 0;
            }
        }
    }
    if (player->active != 0) {
        var_s3 = 0;
        if ((gameStateModeIs3To6() != 0) && ((player->roleReserves[0] != 0) || (player->roleReserves[1] != 0)) && ((player->count - player->mainUnitAlive) < (player->maxUnits - 1))) {
            playerCameraFindTarget(arg0);
        }
        var_s0 = 0;
        if (((player->reserves != 0) || (player->endlessReserves != 0)) && ((u8) player->count < (u8) player->maxUnits)) {
            var_s0 = 1;
        }
        if ((gameStateModeIs3To6() != 0) && (player->isAi == 0)) {
            var_s0 &= -(player->mainUnitAlive == 0);
        }
        temp_v1 = player->respawnTick;
        if (temp_v1 != 0) {
            if ((temp_v1 < D_801B4AA8) && (var_s0 != 0)) {
                if (playerCameraCycleTarget(arg0) >= 0) {
                    player->respawnTick = 0;
                }
            }
        } else if (var_s0 != 0) {
            player->respawnTick = (s32) (D_801B4AA8 + player->respawnDelay);
            if ((gameGetCurrentState()->mode == 0U) && (player->reserves <= 0)) {
                temp_f2 = ((*(f32 *)((u8 *)(arg0) + 0x318)) / D_80072DD0) * D_auto_80072DD8;
                temp_v0 = player->respawnDelay + (s32) (((*(f32 *)((u8 *)(arg0) + 0x318)) / D_80072DD0) * D_auto_80072DD4);
                player->respawnDelay = temp_v0;
                if (temp_f2 < (f32) temp_v0) {
                    player->respawnDelay = (s32) temp_f2;
                }
            }
        }
        if ((player->isAi == 0) && (player->paused == 0)) {
            if ((D_80134E68 == 0) && ((*(s32 *)((u8 *)(var_s2) + 8)) & player->controlFlags[2])) {
                temp_a0 = player->selectedUnit;
                if (temp_a0 != 0xFF) {
                    playerAdvanceSlot474(unitGetRecord(temp_a0));
                }
            }
            if (((D_8012578C == 1) | (D_8012578C == 5)) != 0) {
                if (((*(s32 *)((u8 *)(var_s2) + 8)) & player->controlFlags[4]) && (gameGetCurrentState()->mode != 2U)) {
                    unitResolveTargetRoute(arg0);
                }
                if ((*(s32 *)((u8 *)(var_s2) + 8)) & player->controlFlags[3]) {
                    temp_a0_2 = player->selectedUnit;
                    if (temp_a0_2 != 0xFF) {
                        temp_v0_2 = unitGetRecord(temp_a0_2);
                        if ((*(s32 *)((u8 *)(temp_v0_2) + 0x504)) == (*(s32 *)((u8 *)(arg0) + 0xEC))) {
                            if (player->soundMode == 0) {
                                var_v1 = D_80126140;
                                if (gameModeGet() >= 3) {
                                    var_v1 = (Vec3f *(*)[3]) D_80126140[1];
                                }
                                temp_s0 = (s16 *)&player->camera;
                                cameraSetEyeOffset((AttachedCamera *) temp_s0, (*var_v1)[(*(s32 *)((u8 *)(temp_v0_2) + 0x18))]);
                                cameraSetAnchorMode((AttachedCamera *) temp_s0, 2);
                                player->soundMode = 1U;
                            } else {
                                var_v1_2 = D_80126128;
                                if (gameModeGet() >= 3) {
                                    var_v1_2 = (Vec3f *(*)[3]) D_80126128[1];
                                }
                                temp_s0_2 = (s16 *)&player->camera;
                                cameraSetEyeOffset((AttachedCamera *) temp_s0_2, (*var_v1_2)[(*(s32 *)((u8 *)(temp_v0_2) + 0x18))]);
                                cameraSetAnchorMode((AttachedCamera *) temp_s0_2, 2);
                                player->soundMode = 0U;
                            }
                        }
                    }
                }
            }
        }
        if (player->reserves != 0) {
            var_s3 = 1;
        } else if (player->endlessReserves != 0) {
            var_s3 = 1;
        } else {
            var_s2_2 = 0;
            if (player->unitsToSpawn != 0) {
                var_s0_2 = arg0;
                if (player->spawning != 0) {
                    var_s3 = 1;
                } else {
                    goto loop_63;
                }
            } else {
                var_s0_2 = arg0;
                do {
loop_63:
                    temp_v0_3 = unitGetRecord(*var_s0_2);
                    if ((temp_v0_3 != NULL) && ((*(u8 *)((u8 *)(temp_v0_3) + 1)) != 0) && !((*(u16 *)((u8 *)(temp_v0_3) + 0x14)) & 0x100)) {
                        var_s3 = 1;
                    }
                    var_s2_2 += 1;
                    var_s0_2 += 2;
                } while (var_s2_2 < 5U);
            }
        }
        temp_v0_4 = var_s3 & 0xFFFF;
        player->active = temp_v0_4;
        if (temp_v0_4 == 0) {
            player->state = 0;
        }
    }
    if (player->isAi == 0) {
        cameraRebuildViewMatrix((s16 *)&player->camera);
    }
    return player->active;
}
#else
INCLUDE_ASM("span_1000", playerUpdateCameraControl);
#endif
#include "shared/bt_span_1000_code_800a27d0.h"
#include "span_1000/code_800a27d0.h"
#include "shared/bt_callback_state.h"
#include "shared/bt_span_1000_code_800f29f0.h"

/* playerGetCamera -- the camera a player record carries (no load: the argument plus 0x48). */
AttachedCamera *playerGetCamera(PlayerRecord *player) {
    return &player->camera;
}
struct PlayerRecord;




/* angleFromTableSigned -- the value angleFromRadiansLookup gives for the float at 0xB0, negated when the float at 0xB8 is negative, as a halfword. */


unsigned short angleFromTableSigned(PlayerRecord *a) {
    unsigned short r;
    if (a->camera.view.matrix[2][2] < 0.0f) {
        r = -angleFromRadiansLookup(a->camera.view.matrix[2][0]);
    } else {
        r = angleFromRadiansLookup(a->camera.view.matrix[2][0]);
    }
    return r;
}

s32 playerGetValue0F4(PlayerRecord *player) {
    return player->viewDisplayList;
}

s32 callbackWordValueGet(s32 arg0) {
    return ((PlayerRecord *)arg0)->state;
}

