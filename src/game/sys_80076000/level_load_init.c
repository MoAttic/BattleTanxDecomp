#include "game/scene_calls.h"
#include "include_asm.h"

INCLUDE_DATA("span_1000", D_8008AD0C);

#include <ultra64.h>
#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_800f29f0.h"
s32 effectKindRandomize(s32 kind) {
    if (D_80134E68 != 0) {
        switch (kind) {
            case 5:
            case 6:
            case 7:
            case 9:
            case 10:
            case 13:
            case 14:
            case 16:
                switch (randomNext() % 11) {
                    case 0:
                    case 1:
                    case 2:
                        return 0;
                    case 3:
                    case 4:
                        return 3;
                    case 5:
                    case 6:
                        return 2;
                    case 7:
                        return 4;
                    case 8:
                        return 8;
                    case 9:
                        return 12;
                    case 10:
                        return 15;
                }
                break;
        }
    }
    return kind;
}

INCLUDE_DATA("span_1000", D_80071764);
#ifdef NON_MATCHING
s32 gameStateModeIsInGroup();
s32 stringBuffer802D5BA0Clear();
s32 effectSpawnKind1F(s32, s32, s16);
s32 effectSpawnKind1C(s32, u16, s32, s32, s32, s32);

void sceneSpawnStageEffects(void *arg0, s32 arg1, s32 arg2) {
    struct {
        s32 sp28;
        s32 sp2C;
        u8 sp30;
        u8 reserved31[1187];
        u8 sp4D4;
        u8 reserved4D5[11];
        s32 sp4E0;
        s32 sp4E4;
        s32 sp4E8;
        s32 sp4EC;
        u8 reserved4F0[4];
        void * sp4F4;
        u8 reserved4F8[4];
        s32 sp4FC;
        u8 reserved500[4];
        void * sp504;
        u8 tail[32];
    } local;
    u8 *var_v0;
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_s2;
    s32 temp_s3;
    s32 temp_v0;
    s32 var_a1_2;
    s32 var_fp;
    s32 var_s1;
    s32 var_s4;
    s32 var_s4_2;
    s32 var_s4_3;
    s32 var_s4_4;
    s32 var_s5;
    s32 var_s6;
    s32 var_v1;
    u16 temp_v1_2;
    u32 temp_a1;
    u32 temp_v1_3;
    u32 temp_v1_5;
    u8 temp_s0_2;
    u8 temp_s1;
    u8 temp_v0_2;
    u8 var_a1;
    void *temp_a2;
    void *temp_s0;
    void *temp_s7;
    void *temp_v0_3;
    void *temp_v0_4;
    void *temp_v1;
    void *temp_v1_4;
    void *var_s2;
    void *var_v1_2;

    var_s5 = 0;
    var_fp = 0;
    local.sp4F4 = arg0;
    local.sp4FC = arg2;
    stringBuffer802D5BA0Clear();
    var_s4 = 0x63;
    var_v0 = &local.sp4D4;
    do {
        (*(s32 *)((u8 *)(var_v0) + 8)) = 0x17;
        var_s4 -= 1;
        var_v0 -= 0xC;
    } while (var_s4 >= 0);
    temp_v1 = (*(s32 *)((u8 *)(local.sp4F4) + 0)) + (arg1 * 0x2E0);
    local.sp504 = temp_v1;
    temp_a0 = (*(s32 *)((u8 *)(temp_v1) + 0x280));
    if (temp_a0 >= 0) {
        temp_s7 = (*(s32 *)((u8 *)(local.sp4F4) + 4)) + (temp_a0 * 0x14);
        var_s4_2 = 0;
        if ((s32) (*(u16 *)((u8 *)(temp_s7) + 0)) > 0) {
            var_s6 = 0;
            do {
                temp_s0 = (*(s32 *)((u8 *)(local.sp4F4) + 8)) + (((*(u16 *)((u8 *)(temp_s7) + 2)) + var_s4_2) * 0x1C);
                if ((!((*(u8 *)((u8 *)(temp_s0) + 0)) & 0x10) || (gameStateModeIs3To6() != 0)) && (!((*(u8 *)((u8 *)(temp_s0) + 0)) & 0x40) || (gameStateModeIs3To6() == 0))) {
                    temp_v0 = (*(s32 *)((u8 *)(temp_s0) + 8));
                    switch (temp_v0) {
                    case 25:
                        temp_v0_2 = (*(u8 *)((u8 *)(temp_s0) + 2));
                        temp_v1_2 = (*(u16 *)((u8 *)(temp_s0) + 4));
                        temp_a1 = temp_v0_2 >> 4;
                        temp_a2 = (temp_a1 * 4) + local.sp4FC;
                        temp_a0_2 = (*(s32 *)((u8 *)(temp_a2) + 0x370));
                        if (temp_a0_2 != 5) {
                            (*(s32 *)((u8 *)(temp_a2) + 0x370)) = (s32) (temp_a0_2 + 1);
                            temp_v0_3 = local.sp4FC + ((temp_a1 * 0x78) + 0x380) + (temp_a0_2 * 0x18);
                            (*(s32 *)((u8 *)(temp_v0_3) + 0)) = (s32) (*(s32 *)((u8 *)(temp_s0) + 0xC));
                            (*(s32 *)((u8 *)(temp_v0_3) + 4)) = (s32) (*(s32 *)((u8 *)(temp_s0) + 0x10));
                            (*(s32 *)((u8 *)(temp_v0_3) + 0xC)) = (s32) (temp_v0_2 & 0xF);
                            (*(s8 *)((u8 *)(temp_v0_3) + 0x10)) = (s8) (temp_v1_2 & 0xFF);
                            (*(s8 *)((u8 *)(temp_v0_3) + 0x11)) = (s8) (((s32) (temp_v1_2 << 0x10) >> 0x1C) & 3);
                            (*(u16 *)((u8 *)(temp_v0_3) + 8)) = (u16) (*(u16 *)((u8 *)(temp_s0) + 0x14));
                        }
                        break;
                    case 10:
                        if ((*(u8 *)((u8 *)(temp_s0) + 0)) & 0x10) {
                            if (gameStateModeIs3To6() == 0) {
                                if (!((*(u8 *)((u8 *)(temp_s0) + 0)) & 0x10)) {
                                    goto block_16;
                                }
                            } else {
                                goto block_17;
                            }
                        } else {
block_16:
                            if (gameStateModeIs3To6() == 0) {
block_17:
                                if ((*(u8 *)((u8 *)(temp_s0) + 2)) == 0x16) {
                                    if (var_s5 < 0x64) {
                                        temp_v0_4 = &local.sp30 + var_s6;
                                        (*(s32 *)((u8 *)(temp_v0_4) + 4)) = (s32) (*(s32 *)((u8 *)(temp_s0) + 0xC));
                                        var_s6 += 0xC;
                                        var_s5 += 1;
                                        (*(s32 *)((u8 *)(temp_v0_4) + 0)) = (s32) (*(s32 *)((u8 *)(temp_s0) + 0x10));
                                    }
                                } else {
                                    local.sp2C = (*(s32 *)((u8 *)(temp_s0) + 0xC));
                                    local.sp28 = (*(s32 *)((u8 *)(temp_s0) + 0x10));
                                    temp_s0_2 = (*(u8 *)((u8 *)(temp_s0) + 2));
                                    var_a1 = effectKindRandomize(temp_s0_2);
                                pickupEffectSpawn(&local.sp28, var_a1, 0, -1);
                                }
                            }
                        }
                        break;
                    case 23:
                        if (gameModeGet() == 1) {
                            local.sp4E4 = (*(s32 *)((u8 *)(temp_s0) + 0xC));
                            local.sp4E0 = (*(s32 *)((u8 *)(temp_s0) + 0x10));
                            effectSpawnKind1DMarker((Unknown80090A0CPart1 *) &local.sp4E0, -1);
                        }
                        break;
                    case 22:
                        if (!((*(u16 *)((u8 *)(temp_s0) + 4)) & 1) || ((gameStateModeIsInGroup() != 0) && (D_80134E67 != 0))) {
                            temp_s1 = D_801260A4[((u16) (*(u16 *)((u8 *)(temp_s0) + 4)) >> 1) & 3];
                            if ((s32) temp_s1 < playerGetCount()) {
                                local.sp4EC = (*(s32 *)((u8 *)(temp_s0) + 0xC));
                                local.sp4E8 = (*(s32 *)((u8 *)(temp_s0) + 0x10));
                                temp_s2 = (*(s32 *)((u8 *)(((temp_s1 * 4) + gameGetCurrentState())) + 0x1D4));
                                temp_s3 = ((u16) (*(u16 *)((u8 *)(temp_s0) + 4)) >> 3) & 3;
                                var_v1 = 0;
                                if (gameStateModeIs3To6() == 0) {
                                    var_v1 = (*(u8 *)((u8 *)(temp_s0) + 5)) & 1;
                                }
                                effectSpawnKind1B(temp_s2 & 0xFF, (s32) temp_s1, temp_s3, (*(u16 *)((u8 *)(temp_s0) + 0x14)), (PointZX *) &local.sp4E8, (PointZX *) &local.sp4E8, 0, var_v1, 0);
                            }
                        }
                        break;
                    case 21:
                        if (gameModeGet() == 1) {
                            effectSpawnKind1C(0, (*(u16 *)((u8 *)(temp_s0) + 4)), (*(s32 *)((u8 *)(temp_s0) + 0xC)), (*(s32 *)((u8 *)(temp_s0) + 0x10)), (s32) (*(u16 *)((u8 *)(temp_s0) + 0x14)), (s32) (*(u8 *)((u8 *)(temp_s0) + 2)));
                        }
                        break;
                    case 24:
                        if (gameModeGet() == 1) {
                            effectSpawnKind1F((*(s32 *)((u8 *)(temp_s0) + 0xC)), (*(s32 *)((u8 *)(temp_s0) + 0x10)), (s16) (*(u16 *)((u8 *)(temp_s0) + 4)));
                        }
                        break;
                    }
                }
                var_s4_2 += 1;
            } while (var_s4_2 < (s32) (*(u16 *)((u8 *)(temp_s7) + 0)));
        }
        var_s4_3 = 0;
        if (gameStateModeIs3To6() == 0) {
            var_v1_2 = local.sp504;
            do {
                var_s4_3 += 1;
                var_fp += (*(s32 *)((u8 *)(var_v1_2) + 0x284));
                var_v1_2 += 4;
            } while (var_s4_3 < 0x16);
            var_s4_4 = 0;
            if (var_s5 >= var_fp) {
                var_s2 = local.sp504;
                do {
                    var_s1 = 0;
                    if ((*(s32 *)((u8 *)(var_s2) + 0x284)) > 0) {
                        do {
loop_55:
                            temp_v1_4 = &local.sp30 + ((randomNext() % (u32) var_s5) * 0xC);
                            if ((*(s32 *)((u8 *)(temp_v1_4) + 8)) != 0x17) {
                                goto loop_55;
                            }
                            local.sp2C = (*(s32 *)((u8 *)(temp_v1_4) + 4));
                            local.sp28 = (*(s32 *)((u8 *)(temp_v1_4) + 0));
                            (*(s32 *)((u8 *)(temp_v1_4) + 8)) = var_s4_4;
                            var_a1_2 = effectKindRandomize(var_s4_4);
                            pickupEffectSpawn(&local.sp28, (u8) var_a1_2, 0, -1);
                            var_s1 += 1;
                        } while (var_s1 < (*(s32 *)((u8 *)(var_s2) + 0x284)));
                    }
                    var_s2 += 4;
                    var_s4_4 += 1;
                } while (var_s4_4 < 0x16);
            }
        }
    }
}

#include "game/object_tables.h"
#include "game/cart_boot.h"
s32 matrixPackFixed(f32 *, s32);
s32 meshDisableKind(s32);
s32 videoGetFadeColor(u8 *, u8 *, u8 *);
s32 videoSetFadeColor(u8, u8, u8);

s32 levelLoadAndInit(s32 arg0, u8 *arg1, s32 arg2, u8 *arg3, u32 arg4, void *arg5, u32 arg6, s32 arg7) {
    f32 sp28[16];
    struct {
        f32 sp68;
        u8 reserved6C[4];
        f32 sp70;
        f32 sp74;
        u8 reserved78[4];
        f32 sp7C;
        f32 sp80;
        u8 reserved84[4];
        f32 sp88;
        f32 sp8C;
        u8 reserved90[4];
        f32 sp94;
        u8 sp98;
        u8 reserved99[47];
        u8 spC8;
        u8 reservedC9[31];
        u8 spE8;
        u8 spE9;
        u8 spEA;
        u8 reservedEB[9];
        s32 spF4;
        u8 reservedF8[4];
        void * spFC;
        u8 reserved100[4];
        s32 sp104;
        u8 reserved108[4];
        s32 sp10C;
        u8 reserved110[4];
        s32 sp114;
        u8 reserved118[4];
        S * sp11C;
        u8 reserved120[4];
        void * sp124;
        u8 reserved128[60];
        s32 sp164;
        u8 tail[32];
    } local;
    s32 *var_a2_6;
    s32 *var_s0;
    s32 *var_s2;
    s32 var_a0;
    s32 var_a0_3;
    f32 *var_a3_5;
    f32 *var_s3;
    f32 temp_f0;
    f32 temp_f22;
    f32 temp_f24;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f2;
    s16 *var_a0_2;
    s16 temp_v1_11;
    s16 var_a3_6;
    s16 var_a3_7;
    s16 var_v0_3;
    s32 temp_a0_5;
    s32 temp_a0_6;
    s32 temp_a1_2;
    s32 temp_a2;
    s32 temp_a2_2;
    s32 temp_a2_3;
    s32 temp_s0;
    s32 temp_t3;
    s32 temp_v0;
    s32 temp_v0_10;
    s32 temp_v0_11;
    s32 temp_v0_17;
    s32 temp_v0_2;
    s32 temp_v1_17;
    s32 temp_v1_18;
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 temp_v1_4;
    s32 temp_v1_5;
    s32 temp_v1_6;
    s32 temp_v1_7;
    s32 temp_v1_8;
    s32 temp_v1_9;
    s32 var_a0_4;
    s32 var_a1;
    s32 var_a1_2;
    s32 var_a1_3;
    s32 var_a1_4;
    s32 var_a1_5;
    s32 var_a1_6;
    s32 var_a1_7;
    s32 var_a1_8;
    s32 var_a2_12;
    s32 var_a2_7;
    s32 var_a2_8;
    s32 var_a2_9;
    s32 var_a3_8;
    s32 var_fp;
    s32 var_fp_2;
    s32 var_fp_3;
    s32 var_fp_4;
    s32 var_fp_5;
    s32 var_fp_6;
    s32 var_fp_7;
    s32 var_fp_8;
    s32 var_s4;
    s32 var_s7;
    s32 var_t0;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v0_4;
    s32 var_v0_5;
    s32 var_v0_6;
    s32 var_v0_7;
    s32 var_v0_8;
    s32 var_v1;
    s32 var_v1_2;
    s8 temp_v0_14;
    u16 temp_a0_8;
    u32 temp_a0_2;
    u32 temp_s2;
    u32 temp_v1_13;
    u8 *temp_a0;
    u8 *temp_a0_3;
    u8 *temp_a0_4;
    u8 *temp_a1;
    u8 *temp_v0_3;
    u8 *temp_v0_4;
    u8 *temp_v0_5;
    u8 *temp_v0_6;
    u8 *temp_v0_7;
    u8 *temp_v0_8;
    u8 *temp_v1_14;
    u8 *var_a2;
    u8 *var_a2_2;
    u8 *var_a2_3;
    u8 *var_a2_4;
    u8 *var_a3;
    u8 *var_a3_2;
    u8 *var_a3_3;
    u8 *var_a3_4;
    u8 temp_s0_2;
    u8 temp_s0_4;
    u8 temp_v1_12;
    u8 temp_v1_15;
    void *temp_a0_7;
    void *temp_a3;
    void *temp_s0_3;
    void *temp_s0_5;
    void *temp_s1;
    void *temp_v0_12;
    void *temp_v0_13;
    void *temp_v0_15;
    void *temp_v0_16;
    void *temp_v0_9;
    void *temp_v1;
    void *temp_v1_10;
    void *temp_v1_16;
    void *var_a2_10;
    void *var_a2_11;
    void *var_a2_5;
    void *var_s0_2;
    void *var_s0_3;
    void *var_t1;
    void *var_v1_3;
    void *var_v1_4;
    void *var_v1_5;

    local.spF4 = arg0;
    local.sp11C = gameGetCurrentState();
    osGetTime();
    D_80135820 = 0;
    temp_v0 = local.spF4 * 3;
    D_auto_80125C30 = *(f32 *)((u8 *)&D_auto_8012596C + (local.spF4 * 4));
    local.sp114 = 0;
    videoSetFadeColor(*(u8 *)((u8 *)&D_auto_801259DC + temp_v0), *(u8 *)((u8 *)&D_auto_801259DD + temp_v0), *(u8 *)((u8 *)&D_auto_801259DE + temp_v0));
    if (arg6 > 0x1143BU) {
        bzero(arg5, 0x1143C);
        temp_v1 = arg5 + 0x2C;
        (*(void **)((u8 *)(arg5) + 0x28)) = temp_v1;
        temp_s0 = local.spF4 * 4;
        temp_a0 = ((u8 **)&D_80125A68)[temp_s0];
        local.spFC = temp_v1;
        cartDmaRead(temp_a0, arg1, ((((u8 **)&D_auto_80125A6C)[temp_s0] - temp_a0) + 7) & ~7);
        var_v0 = -1;
        if (arithDecompressBlock(((u8 **)&D_auto_80125A6C)[temp_s0] - ((u8 **)&D_80125A68)[temp_s0], arg1, arg4, arg3) >= 0) {
            (*(u8 **)((u8 *)(arg5) + 0x24)) = arg3;
            (*(u8 **)((u8 *)(arg5) + 0)) = &arg3[(*(s32 *)((u8 *)(arg3) + 0))];
            (*(u8 **)((u8 *)(arg5) + 4)) = &arg3[(*(s32 *)((u8 *)(arg3) + 4))];
            (*(u8 **)((u8 *)(arg5) + 8)) = &arg3[(*(s32 *)((u8 *)(arg3) + 8))];
            (*(u8 **)((u8 *)(arg5) + 0x10)) = &arg3[(*(s32 *)((u8 *)(arg3) + 0x10))];
            (*(u8 **)((u8 *)(arg5) + 0xC)) = &arg3[(*(s32 *)((u8 *)(arg3) + 0xC))];
            (*(u8 **)((u8 *)(arg5) + 0x14)) = &arg3[(*(s32 *)((u8 *)(arg3) + 0x14))];
            (*(u8 **)((u8 *)(arg5) + 0x18)) = &arg3[(*(s32 *)((u8 *)(arg3) + 0x18))];
            (*(u8 **)((u8 *)(arg5) + 0x1C)) = &arg3[(*(s32 *)((u8 *)(arg3) + 0x1C))];
            (*(u32 *)((u8 *)(arg5) + 0x20)) = (u32) ((u32) ((*(s32 *)((u8 *)(arg3) + 0x20)) - (*(s32 *)((u8 *)(arg3) + 0x1C))) >> 4);
            if (gameStateModeIs3To6() != 0) {
                if (local.spF4 != 0xC) {
                    var_a0 = 1;
                    if (local.spF4 >= 0xD) {

                    }
                } else {
                    goto block_7;
                }
            } else {
                var_a0 = 0;
                if ((*(s32 *)((u8 *)((*(u8 **)((u8 *)(arg5) + 0))) + 0x20)) & 1) {
block_7:
                    var_a0 = 1;
                }
            }
            value80125854Set(var_a0);
            sceneSwapPlayerTextures(arg5, 0, arg7);
            osGetTime();
            temp_v0_2 = sceneLoadResourceLayout(arg5, 0);
            var_v0 = -1;
            if (temp_v0_2 >= 0) {
                osGetTime();
                temp_v1_2 = ((*(s32 *)((u8 *)((*(u8 **)((u8 *)(arg5) + 0))) + 0x27C)) * 0x18) + ((temp_v0_2 * 0x58) + 0x63C) + ((*(s32 *)((u8 *)(local.spFC) + 4)) * 0xC) + ((*(s32 *)((u8 *)(local.spFC) + 0xE18)) * 4) + ((*(s32 *)((u8 *)(local.spFC) + 0x1020)) * 4) + ((*(s32 *)((u8 *)(local.spFC) + 0x22E8)) * 0xC) + (*(s32 *)((u8 *)(local.spFC) + 0xA370)) + (*(s32 *)((u8 *)(local.spFC) + 0x113FC)) + 0x40;
                local.sp104 = temp_v1_2;
                if (arg2 < temp_v1_2) {
                    goto block_10;
                }
                bzero(arg1, local.sp104);
                temp_v0_3 = (*(u8 **)((u8 *)(arg5) + 0));
                (*(s32 *)((u8 *)(arg1) + 0)) = (s32) (*(s32 *)((u8 *)(temp_v0_3) + 0));
                (*(s32 *)((u8 *)(arg1) + 4)) = (s32) (*(s32 *)((u8 *)(temp_v0_3) + 4));
                (*(s32 *)((u8 *)(arg1) + 8)) = (s32) (*(s32 *)((u8 *)(temp_v0_3) + 8));
                (*(s32 *)((u8 *)(arg1) + 0xC)) = (s32) (*(s32 *)((u8 *)(temp_v0_3) + 0xC));
                temp_v0_4 = (*(u8 **)((u8 *)(arg5) + 0));
                (*(f32 *)((u8 *)(arg1) + 0x10)) = (f32) (*(f32 *)((u8 *)(temp_v0_4) + 0x10));
                (*(f32 *)((u8 *)(arg1) + 0x14)) = (f32) (*(f32 *)((u8 *)(temp_v0_4) + 0x14));
                (*(s32 *)((u8 *)(arg1) + 0x18)) = (s32) (*(s32 *)((u8 *)(temp_v0_4) + 0x18));
                (*(s32 *)((u8 *)(arg1) + 0x1C)) = (s32) (*(s32 *)((u8 *)(temp_v0_4) + 0x1C));
                (*(s32 *)((u8 *)(arg1) + 0xC4)) = (s32) (*(s32 *)((u8 *)((*(u8 **)((u8 *)(arg5) + 0))) + 0x20));
                spatialGridInit((s32) -(*(f32 *)((u8 *)(arg1) + 0x10)), (s32) -(*(f32 *)((u8 *)(arg1) + 0x14)));
                temp_a0_2 = (*(u32 *)((u8 *)(arg5) + 0x20));
                if ((s32) temp_a0_2 > 0) {
                    var_v1 = 1;
                    do {
                        var_v1 += 1;
                    } while (var_v1 < (s32) temp_a0_2);
                }
                (*(s32 *)((u8 *)(arg1) + 0x638)) = 0;
                (*(s32 *)((u8 *)(arg1) + 0x634)) = (s32) (*(s32 *)((u8 *)((*(u8 **)((u8 *)(arg5) + 0))) + 0x27C));
                temp_v0_5 = (*(u8 **)((u8 *)(arg5) + 0));
                var_a3 = arg1 + 0x118;
                var_a2 = temp_v0_5 + 0x24;
                do {
                    (*(s32 *)((u8 *)(var_a3) + 0)) = (s32) (*(s32 *)((u8 *)(var_a2) + 0));
                    (*(s32 *)((u8 *)(var_a3) + 4)) = (s32) (*(s32 *)((u8 *)(var_a2) + 4));
                    (*(s32 *)((u8 *)(var_a3) + 8)) = (s32) (*(s32 *)((u8 *)(var_a2) + 8));
                    (*(s32 *)((u8 *)(var_a3) + 0xC)) = (s32) (*(s32 *)((u8 *)(var_a2) + 0xC));
                    var_a2 += 0x10;
                    var_a3 += 0x10;
                } while (var_a2 != (temp_v0_5 + 0x54));
                (*(s32 *)((u8 *)(var_a3) + 0)) = (s32) (*(s32 *)((u8 *)(var_a2) + 0));
                (*(s32 *)((u8 *)(var_a3) + 4)) = (s32) (*(s32 *)((u8 *)(var_a2) + 4));
                (*(s32 *)((u8 *)(var_a3) + 8)) = (s32) (*(s32 *)((u8 *)(var_a2) + 8));
                temp_v0_6 = (*(u8 **)((u8 *)(arg5) + 0));
                var_a3_2 = arg1 + 0x154;
                var_a2_2 = temp_v0_6 + 0x60;
                do {
                    (*(s32 *)((u8 *)(var_a3_2) + 0)) = (s32) (*(s32 *)((u8 *)(var_a2_2) + 0));
                    (*(s32 *)((u8 *)(var_a3_2) + 4)) = (s32) (*(s32 *)((u8 *)(var_a2_2) + 4));
                    (*(s32 *)((u8 *)(var_a3_2) + 8)) = (s32) (*(s32 *)((u8 *)(var_a2_2) + 8));
                    (*(s32 *)((u8 *)(var_a3_2) + 0xC)) = (s32) (*(s32 *)((u8 *)(var_a2_2) + 0xC));
                    var_a2_2 += 0x10;
                    var_a3_2 += 0x10;
                } while (var_a2_2 != (temp_v0_6 + 0xD0));
                (*(s32 *)((u8 *)(var_a3_2) + 0)) = (s32) (*(s32 *)((u8 *)(var_a2_2) + 0));
                (*(s32 *)((u8 *)(var_a3_2) + 4)) = (s32) (*(s32 *)((u8 *)(var_a2_2) + 4));
                temp_v0_7 = (*(u8 **)((u8 *)(arg5) + 0));
                var_a3_3 = arg1 + 0x1CC;
                var_a2_3 = temp_v0_7 + 0xD8;
                do {
                    (*(s32 *)((u8 *)(var_a3_3) + 0)) = (s32) (*(s32 *)((u8 *)(var_a2_3) + 0));
                    (*(s32 *)((u8 *)(var_a3_3) + 4)) = (s32) (*(s32 *)((u8 *)(var_a2_3) + 4));
                    (*(s32 *)((u8 *)(var_a3_3) + 8)) = (s32) (*(s32 *)((u8 *)(var_a2_3) + 8));
                    (*(s32 *)((u8 *)(var_a3_3) + 0xC)) = (s32) (*(s32 *)((u8 *)(var_a2_3) + 0xC));
                    var_a2_3 += 0x10;
                    var_a3_3 += 0x10;
                } while (var_a2_3 != (temp_v0_7 + 0x188));
                *var_a3_3 = (s32) *var_a2_3;
                temp_v0_8 = (*(u8 **)((u8 *)(arg5) + 0));
                var_a3_4 = arg1 + 0x280;
                var_a2_4 = temp_v0_8 + 0x18C;
                do {
                    (*(s32 *)((u8 *)(var_a3_4) + 0)) = (s32) (*(s32 *)((u8 *)(var_a2_4) + 0));
                    (*(s32 *)((u8 *)(var_a3_4) + 4)) = (s32) (*(s32 *)((u8 *)(var_a2_4) + 4));
                    (*(s32 *)((u8 *)(var_a3_4) + 8)) = (s32) (*(s32 *)((u8 *)(var_a2_4) + 8));
                    (*(s32 *)((u8 *)(var_a3_4) + 0xC)) = (s32) (*(s32 *)((u8 *)(var_a2_4) + 0xC));
                    var_a2_4 += 0x10;
                    var_a3_4 += 0x10;
                } while (var_a2_4 != (temp_v0_8 + 0x27C));
                temp_v1_3 = (s32) (arg1 + 0x643) & ~7;
                (*(s32 *)((u8 *)(arg1) + 0x564)) = temp_v1_3;
                temp_v1_4 = (temp_v1_3 + ((*(s32 *)((u8 *)((*(u8 **)((u8 *)(arg5) + 0))) + 0x27C)) * 0x18) + 7) & ~7;
                (*(s32 *)((u8 *)(arg1) + 0x568)) = temp_v1_4;
                temp_v1_5 = (temp_v1_4 + (temp_v0_2 * 0x58) + 7) & ~7;
                (*(s32 *)((u8 *)(arg1) + 0x570)) = temp_v1_5;
                temp_v1_6 = (temp_v1_5 + ((*(s32 *)((u8 *)(local.spFC) + 4)) * 0xC) + 7) & ~7;
                (*(s32 *)((u8 *)(arg1) + 0x56C)) = temp_v1_6;
                temp_v1_7 = (temp_v1_6 + ((*(s32 *)((u8 *)(local.spFC) + 0xE18)) * 4) + 7) & ~7;
                (*(s32 *)((u8 *)(arg1) + 0x574)) = temp_v1_7;
                temp_v1_8 = (temp_v1_7 + ((*(s32 *)((u8 *)(local.spFC) + 0x1020)) * 4) + 7) & ~7;
                (*(s32 *)((u8 *)(arg1) + 0x578)) = temp_v1_8;
                var_fp = 0;
                temp_v1_9 = (temp_v1_8 + ((*(s32 *)((u8 *)(local.spFC) + 0x22E8)) * 0xC) + 7) & ~7;
                (*(s32 *)((u8 *)(arg1) + 0x57C)) = temp_v1_9;
                var_a0_2 = &D_auto_802D5A30;
                (*(s32 *)((u8 *)(arg1) + 0x580)) = (s32) ((temp_v1_9 + (*(s32 *)((u8 *)(local.spFC) + 0xA370)) + 7) & ~7);
                do {
                    if (*var_a0_2 != -1) {
                        *var_a0_2 = (s16) (*(s32 *)((u8 *)((local.spFC + ((var_fp + (*(s32 *)((u8 *)((*(u8 **)((u8 *)(arg5) + 0))) + 0x2DC))) * 8))) + 8));
                    }
                    var_fp += 1;
                    var_a0_2 += 2;
                } while (var_fp < 0xB6);
                var_fp_2 = 0;
                var_a2_5 = local.spFC;
                do {
                    if ((*(s32 *)((u8 *)(var_a2_5) + 0xE20)) != 0) {
                        temp_v1_10 = (*(u8 **)((u8 *)(arg5) + 0x10)) + (var_fp_2 * 4);
                        *(u8 *)(((*(s32 *)((u8 *)(var_a2_5) + 0xE1C)) * 4) + (*(s32 *)((u8 *)(arg1) + 0x56C))) = (*(u8 *)((u8 *)(temp_v1_10) + 0));
                        (*(s16 *)((u8 *)((((*(s32 *)((u8 *)(var_a2_5) + 0xE1C)) * 4) + (*(s32 *)((u8 *)(arg1) + 0x56C)))) + 2)) = (s16) (*(s32 *)((u8 *)((local.spFC + ((*(u16 *)((u8 *)(temp_v1_10) + 2)) * 8))) + 8));
                    }
                    var_fp_2 += 1;
                    var_a2_5 += 8;
                } while (var_fp_2 < 0x40);
                var_fp_3 = 0;
                if ((*(s32 *)((u8 *)(arg1) + 0x634)) > 0) {
                    temp_f24 = D_80071894;
                    local.sp164 = 0;
                    do {
                        if ((*(s32 *)((u8 *)((*(u8 **)((u8 *)(arg5) + 0))) + 0x280)) != -1) {
                            var_v0_2 = (var_fp_3 + 1) * 5;
                        } else {
                            var_v0_2 = var_fp_3 * 5;
                        }
                        local.sp124 = (*(u8 **)((u8 *)(arg5) + 4)) + (var_v0_2 * 4);
                        *(u8 *)(local.sp164 + (*(s32 *)((u8 *)(arg1) + 0x564))) = (s8) (*(u16 *)((u8 *)(local.sp124) + 0));
                        (*(u16 *)((u8 *)((local.sp164 + (*(s32 *)((u8 *)(arg1) + 0x564)))) + 2)) = (u16)local.sp114;
                        temp_v0_9 = local.sp164 + (*(s32 *)((u8 *)(arg1) + 0x564));
                        (*(f32 *)((u8 *)(temp_v0_9) + 4)) = (f32) (*(f32 *)((u8 *)(local.sp124) + 4));
                        (*(s32 *)((u8 *)(temp_v0_9) + 8)) = (s32) (*(s32 *)((u8 *)(local.sp124) + 8));
                        (*(f32 *)((u8 *)(temp_v0_9) + 0xC)) = (f32) (*(f32 *)((u8 *)(local.sp124) + 0xC));
                        (*(s32 *)((u8 *)(temp_v0_9) + 0x10)) = (s32) (*(s32 *)((u8 *)(local.sp124) + 0x10));
                        (*(s32 *)((u8 *)((local.sp164 + (*(s32 *)((u8 *)(arg1) + 0x564)))) + 0x14)) = (s32) ((s32) ((*(f32 *)((u8 *)(local.sp124) + 4)) + (*(f32 *)((u8 *)(local.sp124) + 0xC))) / 2);
                        local.sp10C = 0;
                        if ((s32) *(u8 *)(local.sp164 + (*(s32 *)((u8 *)(arg1) + 0x564))) > 0) {
                            var_s7 = local.sp114 * 0x58;
                            do {
                                temp_s1 = (*(u8 **)((u8 *)(arg5) + 8)) + (((*(u16 *)((u8 *)(local.sp124) + 2)) + local.sp10C) * 0x1C);
                                *(u8 *)(var_s7 + (*(s32 *)((u8 *)(arg1) + 0x568))) = (*(u8 *)((u8 *)(temp_s1) + 1));
                                (*(u8 *)((u8 *)((var_s7 + (*(s32 *)((u8 *)(arg1) + 0x568)))) + 1)) = (u8) (*(u8 *)((u8 *)(temp_s1) + 3));
                                (*(s32 *)((u8 *)((var_s7 + (*(s32 *)((u8 *)(arg1) + 0x568)))) + 4)) = (s32) (*(s32 *)((u8 *)(temp_s1) + 8));
                                (*(f32 *)((u8 *)((var_s7 + (*(s32 *)((u8 *)(arg1) + 0x568)))) + 0x4C)) = (f32) (*(f32 *)((u8 *)(temp_s1) + 0xC));
                                (*(f32 *)((u8 *)((var_s7 + (*(s32 *)((u8 *)(arg1) + 0x568)))) + 0x48)) = (f32) (*(f32 *)((u8 *)(temp_s1) + 0x10));
                                (*(u16 *)((u8 *)((var_s7 + (*(s32 *)((u8 *)(arg1) + 0x568)))) + 0x50)) = (u16) (*(u16 *)((u8 *)(temp_s1) + 0x14));
                                if (!((*(u8 *)((u8 *)(temp_s1) + 3)) & 0x80) && ((*(s32 *)((u8 *)(arg1) + 0x638)) == 0)) {
                                    (*(s32 *)((u8 *)(arg1) + 0x638)) = var_fp_3;
                                }
                                matrixIdentity((f32 (*)[4]) &sp28[0]);
                                matrixSetYRotationScaled(&sp28[0], (*(f32 *)((u8 *)(temp_s1) + 0xC)), (*(f32 *)((u8 *)(temp_s1) + 0x10)), (*(u16 *)((u8 *)(temp_s1) + 0x14)));
                                matrixPackFixed(&sp28[0], (*(s32 *)((u8 *)(arg1) + 0x568)) + var_s7 + 8);
                                temp_v1_11 = (*(s16 *)((u8 *)(temp_s1) + 0x16));
                                if (temp_v1_11 == -1) {
                                    var_v1_2 = -1;
                                } else {
                                    var_v1_2 = (*(s32 *)((u8 *)((local.spFC + (temp_v1_11 * 8))) + 0xE1C));
                                }
                                (*(s16 *)((u8 *)((var_s7 + (*(s32 *)((u8 *)(arg1) + 0x568)))) + 0x52)) = (s16) var_v1_2;
                                if ((*(u8 *)((u8 *)(temp_s1) + 0)) & 1) {
                                    var_v0_3 = sceneCopyGroupSet(arg5, arg1, (*(s16 *)((u8 *)(temp_s1) + 0x18)));
                                    var_v1_3 = var_s7 + (*(s32 *)((u8 *)(arg1) + 0x568));
                                } else {
                                    var_v0_3 = (s16) (*(s32 *)((u8 *)((local.spFC + ((*(s16 *)((u8 *)(temp_s1) + 0x18)) * 8))) + 8));
                                    var_v1_3 = var_s7 + (*(s32 *)((u8 *)(arg1) + 0x568));
                                }
                                (*(s16 *)((u8 *)(var_v1_3) + 0x54)) = var_v0_3;
                                var_a3_5 = &local.sp68;
                                var_a2_6 = &D_80071864;
loop_47:
                                (*(f32 *)((u8 *)(var_a3_5) + 0)) = (*(f32 *)((u8 *)(var_a2_6) + 0));
                                (*(s32 *)((u8 *)(var_a3_5) + 4)) = (s32) (*(s32 *)((u8 *)(var_a2_6) + 4));
                                (*(s32 *)((u8 *)(var_a3_5) + 8)) = (s32) (*(s32 *)((u8 *)(var_a2_6) + 8));
                                (*(s32 *)((u8 *)(var_a3_5) + 0xC)) = (s32) (*(s32 *)((u8 *)(var_a2_6) + 0xC));
                                var_a2_6 += 0x10;
                                var_a3_5 += 0x10;
                                if (var_a2_6 != (&D_80071864 + 0x30)) {
                                    goto loop_47;
                                }
                                local.sp68 = (f32) (*(s16 *)((u8 *)((((*(s16 *)((u8 *)(temp_s1) + 0x18)) * 0xC) + (*(u8 **)((u8 *)(arg5) + 0xC)))) + 4));
                                local.sp70 = (f32) (*(s16 *)((u8 *)((((*(s16 *)((u8 *)(temp_s1) + 0x18)) * 0xC) + (*(u8 **)((u8 *)(arg5) + 0xC)))) + 6));
                                local.sp74 = (f32) (*(s16 *)((u8 *)((((*(s16 *)((u8 *)(temp_s1) + 0x18)) * 0xC) + (*(u8 **)((u8 *)(arg5) + 0xC)))) + 8));
                                local.sp7C = (f32) (*(s16 *)((u8 *)((((*(s16 *)((u8 *)(temp_s1) + 0x18)) * 0xC) + (*(u8 **)((u8 *)(arg5) + 0xC)))) + 6));
                                local.sp80 = (f32) (*(s16 *)((u8 *)((((*(s16 *)((u8 *)(temp_s1) + 0x18)) * 0xC) + (*(u8 **)((u8 *)(arg5) + 0xC)))) + 8));
                                local.sp88 = (f32) (*(s16 *)((u8 *)((((*(s16 *)((u8 *)(temp_s1) + 0x18)) * 0xC) + (*(u8 **)((u8 *)(arg5) + 0xC)))) + 0xA));
                                var_s4 = 0;
                                local.sp8C = (f32) (*(s16 *)((u8 *)((((*(s16 *)((u8 *)(temp_s1) + 0x18)) * 0xC) + (*(u8 **)((u8 *)(arg5) + 0xC)))) + 4));
                                var_s2 = &local.spC8;
                                var_s0 = &local.sp98;
                                var_s3 = &local.sp68;
                                local.sp94 = (f32) (*(s16 *)((u8 *)((((*(s16 *)((u8 *)(temp_s1) + 0x18)) * 0xC) + (*(u8 **)((u8 *)(arg5) + 0xC)))) + 0xA));
loop_49:
                                matrixTransformPoint(&sp28[0], var_s3, var_s0);
                                var_s3 += 0xC;
                                var_s4 += 1;
                                (*(f32 *)((u8 *)(var_s2) + 4)) = (f32) (*(f32 *)((u8 *)(var_s0) + 0));
                                temp_f0 = (*(f32 *)((u8 *)(var_s0) + 8));
                                var_s0 += 0xC;
                                (*(f32 *)((u8 *)(var_s2) + 0)) = temp_f0;
                                var_s2 += 8;
                                if (var_s4 < 4) {
                                    goto loop_49;
                                }
                                if (sqrtf((local.sp74 * local.sp74) + (local.sp7C * local.sp7C)) < sqrtf((local.sp68 * local.sp68) + (local.sp70 * local.sp70))) {
                                    var_f0 = local.sp70;
                                    var_f2 = local.sp68 * local.sp68;
                                } else {
                                    var_f2 = local.sp74 * local.sp74;
                                    var_f0 = local.sp7C;
                                }
                                temp_f22 = sqrtf(var_f2 + (var_f0 * var_f0));
                                if (sqrtf((local.sp8C * local.sp8C) + (local.sp94 * local.sp94)) < sqrtf((local.sp80 * local.sp80) + (local.sp88 * local.sp88))) {
                                    if (sqrtf((local.sp80 * local.sp80) + (local.sp88 * local.sp88)) < temp_f22) {
                                        goto block_57;
                                    }
                                    goto block_60;
                                }
                                if (sqrtf((local.sp8C * local.sp8C) + (local.sp94 * local.sp94)) < temp_f22) {
block_57:
                                    if (sqrtf((local.sp74 * local.sp74) + (local.sp7C * local.sp7C)) < sqrtf((local.sp68 * local.sp68) + (local.sp70 * local.sp70))) {

                                    }
                                } else {
block_60:
                                    if (sqrtf((local.sp8C * local.sp8C) + (local.sp94 * local.sp94)) < sqrtf((local.sp80 * local.sp80) + (local.sp88 * local.sp88))) {

                                    }
                                }
                                if ((((*(u8 *)((u8 *)(temp_s1) + 0)) & 0x10) && (gameStateModeIs3To6() == 0)) || (((*(u8 *)((u8 *)(temp_s1) + 0)) & 0x40) && (gameStateModeIs3To6() != 0)) || (((*(u8 *)((u8 *)(temp_s1) + 0)) & 2) && (((gameStateModeIsInGroup() == 0) && (value80137900Get() == 0)) || ((temp_v1_12 = (*(u8 *)((u8 *)(temp_s1) + 0)), ((temp_v1_12 & 2) != 0)) && (temp_s0_2 = D_801260A4[(u32) (temp_v1_12 & 0xC) >> 2], (((s32) temp_s0_2 < playerGetCount()) == 0)))))) {
                                    *(u8 *)(var_s7 + (*(s32 *)((u8 *)(arg1) + 0x568))) = 0;
                                    temp_v1_13 = (*(u32 *)((u8 *)((var_s7 + (*(s32 *)((u8 *)(arg1) + 0x568)))) + 4));
                                    if (temp_v1_13 < 0xFU) {
                                        if ((temp_v1_13 < 0xBU) && (temp_v1_13 != 5)) {

                                        } else {
                                            goto block_77;
                                        }
                                    } else if (temp_v1_13 == 0x14) {
block_77:
                                        meshDisableKind(counterNextId() & 0xFF);
                                    }
                                } else {
                                    *(u8 *)(var_s7 + (*(s32 *)((u8 *)(arg1) + 0x568))) = (*(u8 *)((u8 *)(temp_s1) + 1));
                                    if ((*(u8 *)((u8 *)(temp_s1) + 0)) & 2) {
                                        temp_v1_14 = var_s7 + (*(s32 *)((u8 *)(arg1) + 0x568));
                                        *temp_v1_14 &= 0xF0;
                                        temp_a0_3 = var_s7 + (*(s32 *)((u8 *)(arg1) + 0x568));
                                        *temp_a0_3 |= settingsGetSelectionValue(local.sp11C, D_801260A4[(u32) ((*(u8 *)((u8 *)(temp_s1) + 0)) & 0xC) >> 2]);
                                    }
                                    if (gameModeGet() >= 3) {
                                        temp_v0_10 = (*(s32 *)((u8 *)((var_s7 + (*(s32 *)((u8 *)(arg1) + 0x568)))) + 4));
                                        switch (temp_v0_10) {
                                        case 3:
                                        case 6:
                                        case 9:
                                        case 15:
                                        case 18:
                                            *(u8 *)(var_s7 + (*(s32 *)((u8 *)(arg1) + 0x568))) = 0;
                                            (*(s32 *)((u8 *)((var_s7 + (*(s32 *)((u8 *)(arg1) + 0x568)))) + 4)) = 7;
                                            break;
                                        }
                                    }
                                    temp_v0_11 = (*(s32 *)((u8 *)((var_s7 + (*(s32 *)((u8 *)(arg1) + 0x568)))) + 4));
                                    switch (temp_v0_11) {
                                    case 16:
                                        (*(s8 *)((u8 *)((arg1 + ((*(u8 *)((u8 *)(temp_s1) + 2)) * 0x14))) + 0xC8)) = 1;
                                        (*(f32 *)((u8 *)((arg1 + ((*(u8 *)((u8 *)(temp_s1) + 2)) * 0x14))) + 0xD0)) = (f32) (*(f32 *)((u8 *)(temp_s1) + 0xC));
                                        (*(f32 *)((u8 *)((arg1 + ((*(u8 *)((u8 *)(temp_s1) + 2)) * 0x14))) + 0xCC)) = (f32) (*(f32 *)((u8 *)(temp_s1) + 0x10));
                                        break;
                                    case 17:
                                        (*(s8 *)((u8 *)((arg1 + ((*(u8 *)((u8 *)(temp_s1) + 2)) * 0x14))) + 0xC8)) = 1;
                                        (*(f32 *)((u8 *)((arg1 + ((*(u8 *)((u8 *)(temp_s1) + 2)) * 0x14))) + 0xD8)) = (f32) (*(f32 *)((u8 *)(temp_s1) + 0xC));
                                        (*(f32 *)((u8 *)((arg1 + ((*(u8 *)((u8 *)(temp_s1) + 2)) * 0x14))) + 0xD4)) = (f32) (*(f32 *)((u8 *)(temp_s1) + 0x10));
                                        break;
                                    case 3:
                                        effectSpawnKind06((*(f32 *)((u8 *)(temp_s1) + 0xC)), (*(f32 *)((u8 *)(temp_s1) + 0x10)), local.sp114, (*(u16 *)((u8 *)(temp_s1) + 0x14)), 0xEA, (s32) (*(u8 *)((u8 *)(temp_s1) + 2)));
                                        break;
                                    case 1:
                                        var_a1 = (s32) (*(f32 *)((u8 *)(temp_s1) + 0xC));
                                        var_a0_3 = 0;
                                        var_f0_2 = (f32) (*(s16 *)((u8 *)((((*(s16 *)((u8 *)(temp_s1) + 0x18)) * 0xC) + (*(u8 **)((u8 *)(arg5) + 0xC)))) + 4)) - temp_f24;
block_93:
                                        var_a2_7 = (s32) (*(f32 *)((u8 *)(temp_s1) + 0x10));
                                        var_a3_6 = (s16) (s32) var_f0_2;
block_94:
                                        spatialRecordInsert(var_a0_3, var_a1, var_a2_7, (s32) var_a3_6, (s32) (*(u16 *)((u8 *)(temp_s1) + 0x14)));
                                        break;
                                    case 30:
                                        var_a3_6 = (*(s16 *)((u8 *)((((*(s16 *)((u8 *)(temp_s1) + 0x18)) * 0xC) + (*(u8 **)((u8 *)(arg5) + 0xC)))) + 4));
                                        var_a1 = (s32) (*(f32 *)((u8 *)(temp_s1) + 0xC));
                                        var_a2_7 = (s32) (*(f32 *)((u8 *)(temp_s1) + 0x10));
                                        var_a0_3 = 2;
                                        goto block_94;
                                    case 26:
                                        var_a3_6 = (*(s16 *)((u8 *)((((*(s16 *)((u8 *)(temp_s1) + 0x18)) * 0xC) + (*(u8 **)((u8 *)(arg5) + 0xC)))) + 4));
                                        var_a1 = (s32) (*(f32 *)((u8 *)(temp_s1) + 0xC));
                                        var_a2_7 = (s32) (*(f32 *)((u8 *)(temp_s1) + 0x10));
                                        var_a0_3 = 1;
                                        goto block_94;
                                    case 19:
                                    case 27:
                                        var_a1 = (s32) (*(f32 *)((u8 *)(temp_s1) + 0xC));
                                        var_a0_3 = 0;
                                        var_f0_2 = (f32) (*(s16 *)((u8 *)((((*(s16 *)((u8 *)(temp_s1) + 0x18)) * 0xC) + (*(u8 **)((u8 *)(arg5) + 0xC)))) + 4)) - temp_f24;
                                        goto block_93;
                                    case 8:
                                        temp_v0_12 = ((*(s16 *)((u8 *)(temp_s1) + 0x18)) * 0xC) + (*(u8 **)((u8 *)(arg5) + 0xC));
                                        effectSpawnKind10(local.sp114, (s32) (*(f32 *)((u8 *)(temp_s1) + 0xC)), (s32) (*(f32 *)((u8 *)(temp_s1) + 0x10)), (s32) ((f32) (*(s16 *)((u8 *)(temp_v0_12) + 4)) - temp_f24), (s32) ((f32) (*(s16 *)((u8 *)(temp_v0_12) + 8)) + temp_f24), (s32) ((f32) (*(s16 *)((u8 *)((((*(s16 *)((u8 *)(temp_s1) + 0x18)) * 0xC) + (*(u8 **)((u8 *)(arg5) + 0xC)))) + 6)) - temp_f24), (s32) ((f32) (*(s16 *)((u8 *)((((*(s16 *)((u8 *)(temp_s1) + 0x18)) * 0xC) + (*(u8 **)((u8 *)(arg5) + 0xC)))) + 0xA)) + temp_f24), (s32) (*(u16 *)((u8 *)(temp_s1) + 0x14)), 0);
                                        break;
                                    case 21:
                                        *(u8 *)(var_s7 + (*(s32 *)((u8 *)(arg1) + 0x568))) = 0;
                                        if (gameModeGet() == 1) {
                                            effectSpawnKind1C(NULL, (*(u16 *)((u8 *)(temp_s1) + 4)), (*(f32 *)((u8 *)(temp_s1) + 0xC)), (*(f32 *)((u8 *)(temp_s1) + 0x10)), (s32) (*(u16 *)((u8 *)(temp_s1) + 0x14)), (s32) (*(u8 *)((u8 *)(temp_s1) + 2)));
                                        }
                                        break;
                                    case 20:
                                        temp_v0_13 = ((*(s16 *)((u8 *)(temp_s1) + 0x18)) * 0xC) + (*(u8 **)((u8 *)(arg5) + 0xC));
                                        temp_s0_3 = effectSpawnKind05Sprite(local.sp114, (s32) (*(f32 *)((u8 *)(temp_s1) + 0xC)), (s32) (*(f32 *)((u8 *)(temp_s1) + 0x10)), (*(s16 *)((u8 *)(temp_v0_13) + 4)), (s32) (*(s16 *)((u8 *)(temp_v0_13) + 8)), (s32) (*(s16 *)((u8 *)((((*(s16 *)((u8 *)(temp_s1) + 0x18)) * 0xC) + (*(u8 **)((u8 *)(arg5) + 0xC)))) + 6)), (s32) (*(s16 *)((u8 *)((((*(s16 *)((u8 *)(temp_s1) + 0x18)) * 0xC) + (*(u8 **)((u8 *)(arg5) + 0xC)))) + 0xA)), (s32) (*(u16 *)((u8 *)(temp_s1) + 0x14)), 1, 0);
                                        temp_v0_14 = counterNextId();
                                        (*(s8 *)((u8 *)(temp_s0_3) + 0xF)) = temp_v0_14;
                                        meshDisableKind(temp_v0_14 & 0xFF);
                                        if (gameStateModeIs3To6() != 0) {
                                            effectSpawnKind1C(temp_s0_3, (*(u16 *)((u8 *)(temp_s1) + 4)), (*(f32 *)((u8 *)(temp_s1) + 0xC)), (*(f32 *)((u8 *)(temp_s1) + 0x10)), (s32) (*(u16 *)((u8 *)(temp_s1) + 0x14)), (s32) (*(u8 *)((u8 *)(temp_s1) + 2)));
                                        }
                                        break;
                                    case 11:
                                    case 12:
                                    case 13:
                                    case 14:
                                        temp_v1_15 = (*(u8 *)((u8 *)(temp_s1) + 0));
                                        temp_s2 = counterNextId();
                                        if ((temp_v1_15 & 2) && (temp_s0_4 = D_801260A4[(u32) (temp_v1_15 & 0xC) >> 2], (((s32) temp_s0_4 < playerGetCount()) == 0))) {
                                            *(u8 *)(var_s7 + (*(s32 *)((u8 *)(arg1) + 0x568))) = 0;
                                            meshDisableKind(temp_s2 & 0xFF);
                                        } else {
                                            temp_v0_15 = ((*(s16 *)((u8 *)(temp_s1) + 0x18)) * 0xC) + (*(u8 **)((u8 *)(arg5) + 0xC));
                                            (*(s8 *)((u8 *)(effectSpawnKind05Sprite(local.sp114, (s32) (*(f32 *)((u8 *)(temp_s1) + 0xC)), (s32) (*(f32 *)((u8 *)(temp_s1) + 0x10)), (*(s16 *)((u8 *)(temp_v0_15) + 4)), (s32) (*(s16 *)((u8 *)(temp_v0_15) + 8)), (s32) (*(s16 *)((u8 *)((((*(s16 *)((u8 *)(temp_s1) + 0x18)) * 0xC) + (*(u8 **)((u8 *)(arg5) + 0xC)))) + 6)), (s32) (*(s16 *)((u8 *)((((*(s16 *)((u8 *)(temp_s1) + 0x18)) * 0xC) + (*(u8 **)((u8 *)(arg5) + 0xC)))) + 0xA)), (s32) (*(u16 *)((u8 *)(temp_s1) + 0x14)), (s32) (*(u8 *)((u8 *)(temp_s1) + 2)), 0)) + 0xF)) = (s8) temp_s2;
                                        }
                                        break;
                                    case 5:
                                        temp_v0_15 = (*(u8 **)((u8 *)(arg5) + 0xC)) + (*(s16 *)((u8 *)(temp_s1) + 0x18)) * 12;
                                        var_a3_7 = (*(s16 *)((u8 *)(temp_v0_15) + 4));
                                        var_a1_2 = (s32) (*(f32 *)((u8 *)(temp_s1) + 0xC));
                                        var_a2_8 = (s32) (*(f32 *)((u8 *)(temp_s1) + 0x10));
block_106:
                                        temp_s0_5 = effectSpawnKind05Sprite(local.sp114, var_a1_2, var_a2_8, var_a3_7,
                                            (*(s16 *)((u8 *)(temp_v0_15) + 8)), (*(s16 *)((u8 *)(temp_v0_15) + 6)),
                                            (*(s16 *)((u8 *)(temp_v0_15) + 10)), (*(u16 *)((u8 *)(temp_s1) + 0x14)),
                                            (*(u8 *)((u8 *)(temp_s1) + 2)), 1);
                                        (*(s8 *)((u8 *)(temp_s0_5) + 0xF)) = counterNextId();
                                        break;
                                    case 31:
                                        temp_v0_15 = (*(u8 **)((u8 *)(arg5) + 0xC)) + (*(s16 *)((u8 *)(temp_s1) + 0x18)) * 12;
                                        var_a3_7 = (*(s16 *)((u8 *)(temp_v0_15) + 4));
                                        var_a1_2 = (s32) (*(f32 *)((u8 *)(temp_s1) + 0xC));
                                        var_a2_8 = (s32) (*(f32 *)((u8 *)(temp_s1) + 0x10));
                                        goto block_106;
                                    case 6:
                                        if ((*(u8 *)((u8 *)(temp_s1) + 2)) & 0x10) {
                                            temp_a0_4 = (*(u8 **)((u8 *)(arg5) + 0xC));
                                            effectSpawnKind21Gate((*(f32 *)((u8 *)(temp_s1) + 0xC)), (*(f32 *)((u8 *)(temp_s1) + 0x10)), temp_a0_4, local.sp114, (*(u16 *)((u8 *)(temp_s1) + 0x14)), (s32) (*(s16 *)((u8 *)((((*(s16 *)((u8 *)(temp_s1) + 0x18)) * 0xC) + (*(u8 **)((u8 *)(arg5) + 0xC)))) + 4)), (s32) (*(s16 *)((u8 *)((((*(s16 *)((u8 *)(temp_s1) + 0x18)) * 0xC) + (*(u8 **)((u8 *)(arg5) + 0xC)))) + 8)), (s32) (*(s16 *)((u8 *)((((*(s16 *)((u8 *)(temp_s1) + 0x18)) * 0xC) + (*(u8 **)((u8 *)(arg5) + 0xC)))) + 6)), (s32) (*(s16 *)((u8 *)((((*(s16 *)((u8 *)(temp_s1) + 0x18)) * 0xC) + temp_a0_4)) + 0xA)));
                                        } else {
                                            temp_v0_16 = ((*(s16 *)((u8 *)(temp_s1) + 0x18)) * 0xC) + (*(u8 **)((u8 *)(arg5) + 0xC));
                                            effectSpawnKind09(local.sp114, (s32) (*(f32 *)((u8 *)(temp_s1) + 0xC)), (s32) (*(f32 *)((u8 *)(temp_s1) + 0x10)), (*(s16 *)((u8 *)(temp_v0_16) + 4)), (s32) (*(s16 *)((u8 *)(temp_v0_16) + 8)), (s32) (*(s16 *)((u8 *)((((*(s16 *)((u8 *)(temp_s1) + 0x18)) * 0xC) + (*(u8 **)((u8 *)(arg5) + 0xC)))) + 6)), (s32) (*(s16 *)((u8 *)((((*(s16 *)((u8 *)(temp_s1) + 0x18)) * 0xC) + (*(u8 **)((u8 *)(arg5) + 0xC)))) + 0xA)), (s32) (*(u16 *)((u8 *)(temp_s1) + 0x14)), (s32) (*(u8 *)((u8 *)(temp_s1) + 2)));
                                        }
                                        break;
                                    case 15:
                                        var_a1_3 = (s32) (*(f32 *)((u8 *)(temp_s1) + 0xC));
                                        var_a2_9 = (s32) (*(f32 *)((u8 *)(temp_s1) + 0x10));
block_112:
                                        effectSpawnKind12(local.sp114, var_a1_3, var_a2_9, (*(u16 *)((u8 *)(temp_s1) + 0x14)));
                                        break;
                                    case 9:
                                        var_a1_3 = (s32) (*(f32 *)((u8 *)(temp_s1) + 0xC));
                                        var_a2_9 = (s32) (*(f32 *)((u8 *)(temp_s1) + 0x10));
                                        goto block_112;
                                    }
                                }
                                local.sp114 += 1;
                                var_s7 += 0x58;
                                temp_t3 = local.sp10C + 1;
                                local.sp10C = temp_t3;
                            } while (temp_t3 < (s32) *(u8 *)(local.sp164 + (*(s32 *)((u8 *)(arg1) + 0x564))));
                        }
                        var_fp_3 += 1;
                        local.sp164 += 0x18;
                    } while (var_fp_3 < (*(s32 *)((u8 *)(arg1) + 0x634)));
                }
                var_fp_4 = 0;
                var_a3_8 = 0;
                var_a2_10 = local.spFC;
                do {
                    if ((*(s32 *)((u8 *)(var_a2_10) + 0xC)) != 0) {
                        temp_a1 = &(*(u8 **)((u8 *)(arg5) + 0xC))[var_a3_8];
                        temp_a0_5 = (*(s32 *)((u8 *)(var_a2_10) + 8)) * 0xC;
                        *(u8 *)(temp_a0_5 + (*(s32 *)((u8 *)(arg1) + 0x570))) = (*(u8 *)((u8 *)(temp_a1) + 0));
                        (*(s16 *)((u8 *)((temp_a0_5 + (*(s32 *)((u8 *)(arg1) + 0x570)))) + 2)) = (s16) (*(s32 *)((u8 *)((local.spFC + ((*(u16 *)((u8 *)(temp_a1) + 2)) * 8))) + 0x1024));
                        (*(u16 *)((u8 *)((temp_a0_5 + (*(s32 *)((u8 *)(arg1) + 0x570)))) + 4)) = (u16) (*(u16 *)((u8 *)(temp_a1) + 4));
                        (*(u16 *)((u8 *)((temp_a0_5 + (*(s32 *)((u8 *)(arg1) + 0x570)))) + 6)) = (u16) (*(u16 *)((u8 *)(temp_a1) + 6));
                        (*(u16 *)((u8 *)((temp_a0_5 + (*(s32 *)((u8 *)(arg1) + 0x570)))) + 8)) = (u16) (*(u16 *)((u8 *)(temp_a1) + 8));
                        (*(u16 *)((u8 *)((temp_a0_5 + (*(s32 *)((u8 *)(arg1) + 0x570)))) + 0xA)) = (u16) (*(u16 *)((u8 *)(temp_a1) + 0xA));
                    }
                    var_a3_8 += 0xC;
                    var_fp_4 += 1;
                    var_a2_10 += 8;
                } while (var_fp_4 < 0x1C2);
                var_fp_5 = 0;
                var_a2_11 = local.spFC;
                do {
                    if ((*(s32 *)((u8 *)(var_a2_11) + 0x1028)) != 0) {
                        temp_v1_16 = (*(u8 **)((u8 *)(arg5) + 0x14)) + (var_fp_5 * 4);
                        temp_a0_6 = (*(s32 *)((u8 *)(var_a2_11) + 0x1024)) * 4;
                        *(u8 *)(temp_a0_6 + (*(s32 *)((u8 *)(arg1) + 0x574))) = (*(u8 *)((u8 *)(temp_v1_16) + 0));
                        (*(s16 *)((u8 *)((temp_a0_6 + (*(s32 *)((u8 *)(arg1) + 0x574)))) + 2)) = (s16) (*(s32 *)((u8 *)((local.spFC + ((*(u16 *)((u8 *)(temp_v1_16) + 2)) * 8))) + 0x22EC));
                    }
                    var_fp_5 += 1;
                    var_a2_11 += 8;
                } while (var_fp_5 < 0x258);
                var_fp_6 = 0;
                var_t1 = local.spFC;
                do {
                    if ((*(s32 *)((u8 *)(var_t1) + 0x22F0)) != 0) {
                        temp_a3 = (*(void **)((u8 *)(arg5) + 0x28));
                        temp_a2 = (*(s32 *)((u8 *)(temp_a3) + 0x936C));
                        temp_a0_7 = (*(u8 **)((u8 *)(arg5) + 0x18)) + (var_fp_6 * 0x10);
                        var_a1_4 = 0;
                        if (temp_a2 > 0) {
                            var_v1_4 = temp_a3;
loop_127:
                            if ((*(s32 *)((u8 *)(var_v1_4) + 0x9370)) == (*(s32 *)((u8 *)(temp_a0_7) + 0))) {
                                var_t0 = var_a1_4;
                            } else {
                                var_a1_4 += 1;
                                var_v1_4 += 0x10;
                                if (var_a1_4 >= temp_a2) {
                                    goto block_131;
                                }
                                goto loop_127;
                            }
                        } else {
block_131:
                            var_t0 = 0;
                        }
                        var_v1_5 = (*(void **)((u8 *)(arg5) + 0x28));
                        temp_v0_17 = (*(s32 *)((u8 *)(var_v1_5) + 0xA374));
                        var_a1_5 = 0;
                        if (temp_v0_17 > 0) {
loop_134:
                            if ((*(s32 *)((u8 *)(var_v1_5) + 0xA378)) == (*(s32 *)((u8 *)(temp_a0_7) + 8))) {
                                var_a2_12 = var_a1_5;
                            } else {
                                var_a1_5 += 1;
                                var_v1_5 += 0x10;
                                if (var_a1_5 >= temp_v0_17) {
                                    goto block_138;
                                }
                                goto loop_134;
                            }
                        } else {
block_138:
                            var_a2_12 = 0;
                        }
                        temp_a1_2 = (*(s32 *)((u8 *)(var_t1) + 0x22EC)) * 0xC;
                        *(s32 *)(temp_a1_2 + (*(s32 *)((u8 *)(arg1) + 0x578))) = 0;
                        var_v0_4 = (*(s32 *)((u8 *)((local.spFC + (var_t0 * 0x10))) + 0x9378));
                        if (var_v0_4 < 0) {
                            var_v0_4 += 7;
                        }
                        *(s32 *)(temp_a1_2 + (*(s32 *)((u8 *)(arg1) + 0x578))) = var_v0_4 >> 3;
                        var_v0_5 = (*(s32 *)((u8 *)((local.spFC + (var_a2_12 * 0x10))) + 0xA380));
                        if (var_v0_5 < 0) {
                            var_v0_5 += 7;
                        }
                        (*(s32 *)((u8 *)((temp_a1_2 + (*(s32 *)((u8 *)(arg1) + 0x578)))) + 4)) = (s32) (var_v0_5 >> 3);
                        temp_a0_8 = (*(u16 *)((u8 *)(temp_a0_7) + 4));
                        if (temp_a0_8 != 0) {
                            (*(s16 *)((u8 *)((temp_a1_2 + (*(s32 *)((u8 *)(arg1) + 0x578)))) + 8)) = (s16) (((u32) (temp_a0_8 & 0x7FF) >> 3) | (temp_a0_8 & 0xF800));
                        } else {
                            (*(s16 *)((u8 *)((temp_a1_2 + (*(s32 *)((u8 *)(arg1) + 0x578)))) + 8)) = 0;
                        }
                    }
                    var_fp_6 += 1;
                    var_t1 += 8;
                } while (var_fp_6 < 0xE10);
                var_fp_7 = 0;
                if ((*(s32 *)((u8 *)(local.spFC) + 0x936C)) > 0) {
                    var_s0_2 = local.spFC;
                    do {
                        cartDmaRead(&D_B05A1110[(*(s32 *)((u8 *)(var_s0_2) + 0x9370))], (*(s32 *)((u8 *)(arg1) + 0x57C)) + (*(s32 *)((u8 *)(var_s0_2) + 0x9378)), (*(s32 *)((u8 *)(var_s0_2) + 0x9374)));
                        temp_v1_17 = (*(s32 *)((u8 *)(var_s0_2) + 0x9378));
                        var_v0_6 = temp_v1_17;
                        if (temp_v1_17 < 0) {
                            var_v0_6 = temp_v1_17 + 7;
                        }
                        var_a1_6 = (*(s32 *)((u8 *)(var_s0_2) + 0x9374));
                        temp_a2_2 = (*(s32 *)((u8 *)(arg1) + 0x57C));
                        if (var_a1_6 < 0) {
                            var_a1_6 += 7;
                        }
                        gfxRelocateTextureCommands(temp_a2_2 + ((var_v0_6 >> 3) * 8), var_a1_6 >> 3, temp_a2_2 + temp_v1_17);
                        if (value80125854Get() & 0xFF) {
                            var_v0_7 = (*(s32 *)((u8 *)(var_s0_2) + 0x9378));
                            if (var_v0_7 < 0) {
                                var_v0_7 += 7;
                            }
                            var_a1_7 = (*(s32 *)((u8 *)(var_s0_2) + 0x9374));
                            if (var_a1_7 < 0) {
                                var_a1_7 += 7;
                            }
                            gfxListPatchApply((*(s32 *)((u8 *)(arg1) + 0x57C)) + ((var_v0_7 >> 3) * 8), var_a1_7 >> 3);
                        }
                        var_fp_7 += 1;
                        var_s0_2 += 0x10;
                    } while (var_fp_7 < (*(s32 *)((u8 *)(local.spFC) + 0x936C)));
                }
                var_fp_8 = 0;
                if ((*(s32 *)((u8 *)(local.spFC) + 0xA374)) > 0) {
                    var_s0_3 = local.spFC;
                    do {
                        cartDmaRead((*(s32 *)((u8 *)(var_s0_3) + 0xA378)) + &D_auto_B03EA970, (*(s32 *)((u8 *)(arg1) + 0x580)) + (*(s32 *)((u8 *)(var_s0_3) + 0xA380)), (*(s32 *)((u8 *)(var_s0_3) + 0xA37C)));
                        temp_v1_18 = (*(s32 *)((u8 *)(var_s0_3) + 0xA380));
                        var_v0_8 = temp_v1_18;
                        if (temp_v1_18 < 0) {
                            var_v0_8 = temp_v1_18 + 7;
                        }
                        var_a1_8 = (*(s32 *)((u8 *)(var_s0_3) + 0xA37C));
                        temp_a2_3 = (*(s32 *)((u8 *)(arg1) + 0x580));
                        if (var_a1_8 < 0) {
                            var_a1_8 += 7;
                        }
                        gfxRelocateVertexCommands(temp_a2_3 + ((var_v0_8 >> 3) * 8), var_a1_8 >> 3, temp_a2_3 + temp_v1_18);
                        var_a0_4 = (*(s32 *)((u8 *)(var_s0_3) + 0xA380));
                        if (var_a0_4 < 0) {
                            var_a0_4 += 7;
                        }
                        displayListScaleVertexColors((*(s32 *)((u8 *)(arg1) + 0x580)) + ((var_a0_4 >> 3) * 8), D_auto_80125C30);
                        var_fp_8 += 1;
                        var_s0_3 += 0x10;
                    } while (var_fp_8 < (*(s32 *)((u8 *)(local.spFC) + 0xA374)));
                }
                if (gameStateModeIs3To6() == 0) {
                    meshDisableKinds9To14();
                }
                sceneSpawnStageEffects(arg5, 0, (s32)arg1);
                effectWalkLists();
                if (D_auto_8013576B || D_auto_80135771) {
                    effectSpawnKind20(0, 0, 0, 0, 0, 0, 60, 2);
                } else if (local.spF4 == 1 && value80137900Get() == 0) {
                    videoGetFadeColor(&local.spE8, &local.spE9, &local.spEA);
                    effectSpawnKind20((s8)0x94, 33, 0, (s8)local.spE8, local.spE9, local.spEA, 1200, 0);
                }
                osGetTime();
                var_v0 = local.sp104;

                return var_v0;
            }

            return var_v0;
        }
        return var_v0;
    }
block_10:
    return -1;
}
#else
INCLUDE_ASM("span_1000", sceneSpawnStageEffects);
INCLUDE_ASM("span_1000", levelLoadAndInit);
#endif
