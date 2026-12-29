#include "include_asm.h"

#include "game/sys_80076000.h"
#include <ultra64.h>

s32 soundStartWithVolumeB9C34(s32 arg0, s16 arg1) {
    s32 temp_v0;

    temp_v0 = soundPlayEffectSlot(arg0, 0);
    soundSetVolume(temp_v0, (s32) arg1);
    return temp_v0;
}

void menuValuesReset800B9C80(void) {
    D_80327B50 = 0xFF;
    D_80327C0F = 0;
}

#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "shared/bt_span_1000_code_800f29f0.h"
#include "game/menu_timing.h"
#include "game/cart_boot.h"
#include "shared/bt_menu_render.h"

#ifdef NON_MATCHING
void legalScreenUpdateState(void) {
    u32 temp_s0;
    u64 temp_ret_10;
    u64 temp_ret_12;
    u64 temp_ret_14;
    u64 temp_ret_16;
    u64 temp_ret_18;
    u64 temp_ret_20;
    u64 temp_ret_22;
    u64 temp_ret_24;
    u64 temp_ret_26;
    u64 temp_ret_2;
    u64 temp_ret_4;
    u64 temp_ret_6;
    u64 temp_ret_8;

    temp_s0 = (u32)&D_auto_B0554D00 - (u32)&D_auto_B0533870;
    cartDmaRead(&D_auto_B0533870, D_803DA800, temp_s0);
    arithDecompressBlock(temp_s0, D_803DA800, 0x3A980U, D_803275F4);
    fontInitTable(1U);
    D_80327C10 = 0;
    D_80327C0F = 0;
    switch (D_80327B50) {
    case 0xFF:
        D_80327B78 = 0;
        D_80327B51 = 0xFF;
        D_auto_80327B60 = 0;
        temp_ret_2 = osGetTime() * 1000000ULL / D_80145DA0;
        temp_ret_2 += 0x6ACFC0ULL;
        D_80327B68 = temp_ret_2 >> 32;
        D_auto_80327B6C = (u32)temp_ret_2;
        temp_ret_4 = osGetTime() * 1000000ULL / D_80145DA0;
        temp_ret_4 += 0x1E8480ULL;
        D_80327B58 = temp_ret_4 >> 32;
        D_auto_80327B5C = (u32)temp_ret_4;
        temp_ret_6 = osGetTime() * 1000000ULL / D_80145DA0;
        temp_ret_6 += 0x4C4B40ULL;
        D_80327B70 = temp_ret_6 >> 32;
        D_auto_80327B74 = (u32)temp_ret_6;
        break;
    case 0x0:
        temp_ret_8 = osGetTime() * 1000000ULL / D_80145DA0;
        temp_ret_8 += 0x4C4B40ULL;
        D_80327B80 = temp_ret_8 >> 32;
        D_auto_80327B84 = (u32)temp_ret_8;
        D_80327B50 = 1;
        break;
    case 0x4:
        D_80327B50 = 5;
        temp_ret_10 = osGetTime() * 1000000ULL / D_80145DA0;
        D_80327BB8 = 0;
        temp_ret_10 += 0xB71B00ULL;
        D_80327B98 = temp_ret_10 >> 32;
        D_auto_80327B9C = (u32)temp_ret_10;
        temp_ret_12 = osGetTime() * 1000000ULL / D_80145DA0;
        D_80327BA0 = (temp_ret_12 >> 32);
        D_auto_80327BA4 = (u32) temp_ret_12;
        temp_ret_14 = osGetTime() * 1000000ULL / D_80145DA0;
        temp_ret_14 += 0x3D0900ULL;
        D_80327BA8 = temp_ret_14 >> 32;
        D_auto_80327BAC = (u32)temp_ret_14;
        temp_ret_16 = osGetTime() * 1000000ULL / D_80145DA0;
        D_80327BBE = 0;
        D_80327BBD = 0;
        D_80327BBC = 0;
        temp_ret_16 += 0x7A1200ULL;
        D_80327BB0 = temp_ret_16 >> 32;
        D_auto_80327BB4 = (u32)temp_ret_16;
        gameMusicStop();
        break;
    case 0x6:
        D_80327B50 = 7;
        temp_ret_18 = osGetTime() * 1000000ULL / D_80145DA0;
        temp_ret_18 += 0x4C4B40ULL;
        D_80327BC0 = temp_ret_18 >> 32;
        D_auto_80327BC4 = (u32)temp_ret_18;
        gameMusicStop();
        audioForwardCall80079C20(6);
        musicSetVolume((s32) (s16) (D_80125794 << 0xC));
        break;
    case 0x8:
        D_80327B50 = 9;
        temp_ret_20 = osGetTime() * 1000000ULL / D_80145DA0;
        D_auto_80327C08 = 0;
        temp_ret_20 += 0x895440ULL;
        D_80327BE8 = temp_ret_20 >> 32;
        D_auto_80327BEC = (u32)temp_ret_20;
        temp_ret_22 = osGetTime() * 1000000ULL / D_80145DA0;
        D_80327BF0 = (temp_ret_22 >> 32);
        D_auto_80327BF4 = (u32) temp_ret_22;
        temp_ret_24 = osGetTime() * 1000000ULL / D_80145DA0;
        temp_ret_24 += 0x2DC6C0ULL;
        D_auto_80327BF8 = temp_ret_24 >> 32;
        D_auto_80327BFC = (u32)temp_ret_24;
        temp_ret_26 = osGetTime() * 1000000ULL / D_80145DA0;
        (*(s8 *)((u8 *)(&D_80327C0C) + 2)) = 0;
        (*(s8 *)((u8 *)(&D_80327C0C) + 1)) = 0;
        (*(s8 *)((u8 *)(&D_80327C0C) + 0)) = 0;
        temp_ret_26 += 0x5B8D80ULL;
        D_auto_80327C00 = temp_ret_26 >> 32;
        D_auto_80327C04 = (u32)temp_ret_26;
        break;
    }
    D_80132EF0 = 1;
}
#else
INCLUDE_ASM("span_1000", legalScreenUpdateState);
#endif

void legalScreenDrawState1(void) {
    u32 base;
    f32 scale;

    scale = D_80073410;
    gDPSetRenderMode(D_803276D4++, 0x504240, 0);
    gDPSetTextureLUT(D_803276D4++, G_TT_RGBA16);
    base = (u32)D_803275F4;
    gDPSetCombine(D_803276D4++, 0x119623, 0xFF2FFFFF);
    gDPLoadTLUT_pal256(D_803276D4++, ((u32 *)base)[1] + base);
    gfxDrawTextureTileScaled(&D_803276D4, ((u32 *)base)[1] + base + 0x200, 2, 1, 0xFC, 0x72, 0x20, 0x20, 0x22, 0x13, 0xFC, 0x72, 0, 0, scale, scale);
    gfxSetTextRenderState(&D_803276D4);
    textSetColor(0xC8U, 0xC8U, 0xC8U, 0xFFU);
    textSetPosition(0, 0x96);
    textDrawLinesCentered(&D_803276D4, &D_80132FE0, 3, 0xC, 0, 0x140);
}

void legalScreenDrawState2(void) {
    u32 base;
    f32 scale;

    scale = D_80073414;
    gDPSetRenderMode(D_803276D4++, 0x504240, 0);
    gDPSetTextureLUT(D_803276D4++, G_TT_RGBA16);
    base = (u32)D_803275F4;
    gDPSetCombine(D_803276D4++, 0x119623, 0xFF2FFFFF);
    gDPLoadTLUT_pal256(D_803276D4++, ((u32 *)base)[2] + base);
    gfxDrawTextureTileScaled(&D_803276D4, ((u32 *)base)[2] + base + 0x200, 2, 1, 0xFC, 0x72, 0x20, 0x20, 0x22, 0x13, 0xFC, 0x72, 0, 0, scale, scale);
    gfxSetTextRenderState(&D_803276D4);
    textSetColor(0xC8U, 0xC8U, 0xC8U, 0xFFU);
    textSetPosition(0, 0x96);
    textDrawLinesCentered(&D_803276D4, &D_80133030, 2, 0xC, 0, 0x140);
}

void legalScreenDrawState3(void) {
    u32 base;
    f32 scale;

    scale = D_80073418;
    gDPSetRenderMode(D_803276D4++, 0x504240, 0);
    gDPSetTextureLUT(D_803276D4++, G_TT_RGBA16);
    base = (u32)D_803275F4;
    gDPSetCombine(D_803276D4++, 0x119623, 0xFF2FFFFF);
    gDPLoadTLUT_pal256(D_803276D4++, ((u32 *)base)[3] + base);
    gfxDrawTextureTileScaled(&D_803276D4, ((u32 *)base)[3] + base + 0x200, 2, 1, 0xFC, 0x72, 0x20, 0x20, 0x22, 0x13, 0xFC, 0x72, 0, 0, scale, scale);
    gfxSetTextRenderState(&D_803276D4);
    textSetColor(0xC8U, 0xC8U, 0xC8U, 0xFFU);
    textSetPosition(0, 0x96);
    textDrawLinesCentered(&D_803276D4, &D_80133070, 3, 0xC, 0, 0x140);
}

#ifdef NON_MATCHING
void legalScreenDrawState5(void) {
    s32 *var_a1;
    s32 var_a2;
    f32 temp_f20;
    Gfx *temp_v0;
    Gfx *temp_v0_2;
    Gfx *temp_v0_3;

    temp_v0 = D_803276D4;
    temp_f20 = D_8007341C;
    temp_v0[1].words.w0 = 0xBA000E02;
    temp_v0[1].words.w1 = 0x8000;
    temp_v0[0].words.w0 = 0xB900031D;
    temp_v0[0].words.w1 = 0x504240;
    temp_v0[2].words.w0 = 0xFC119623;
    temp_v0[2].words.w1 = 0xFF2FFFFF;
    temp_v0[3].words.w0 = 0xFA000101;
    temp_v0[3].words.w1 = (s32) (D_80327BBC | ~0xFF);
    temp_v0[4].words.w0 = 0xFD100000;
    D_803276D4 = temp_v0 + 6;
    temp_v0[5].words.w0 = 0xE8000000;
    D_803276D4 = temp_v0 + 7;
    temp_v0[5].words.w1 = 0;
    temp_v0[6].words.w0 = 0xF5000100;
    temp_v0[6].words.w1 = 0x07000000;
    D_803276D4 = temp_v0 + 9;
    temp_v0[7].words.w0 = 0xE6000000;
    temp_v0[7].words.w1 = 0;
    temp_v0[8].words.w0 = 0xF0000000;
    temp_v0[8].words.w1 = 0x073FC000;
    D_803276D4 = temp_v0 + 10;
    temp_v0[9].words.w0 = 0xE7000000;
    temp_v0[4].words.w1 = (u32) ((*(s32 *)((u8 *)(D_803275F4) + 0x10)) + D_803275F4);
    temp_v0[9].words.w1 = 0;
    gfxDrawTextureTileScaled(&D_803276D4, (*(s32 *)((u8 *)(D_803275F4) + 0x10)) + D_803275F4 + 0x200, 2, 1, 0x54, 0x72, 0x20, 0x20, 0x22, 0x13, 0x54, 0x72, 0, 0, temp_f20, temp_f20);
    temp_v0_2 = D_803276D4;
    temp_v0_2[0].words.w0 = 0xFA000101;
    temp_v0_2[0].words.w1 = (s32) (D_80327BBD | ~0xFF);
    temp_v0_2[1].words.w0 = 0xFD100000;
    temp_v0_2[2].words.w0 = 0xE8000000;
    temp_v0_2[3].words.w1 = 0x07000000;
    temp_v0_2[2].words.w1 = 0;
    temp_v0_2[3].words.w0 = 0xF5000100;
    temp_v0_2[4].words.w0 = 0xE6000000;
    temp_v0_2[4].words.w1 = 0;
    temp_v0_2[5].words.w0 = 0xF0000000;
    temp_v0_2[5].words.w1 = 0x073FC000;
    temp_v0_2[6].words.w0 = 0xE7000000;
    temp_v0_2[6].words.w1 = 0;
    temp_v0_2[1].words.w1 = (u32) ((*(s32 *)((u8 *)(D_803275F4) + 0x14)) + D_803275F4);
    D_803276D4 = temp_v0_2 + 7;
    gfxDrawTextureTileScaled(&D_803276D4, (*(s32 *)((u8 *)(D_803275F4) + 0x14)) + D_803275F4 + 0x200, 2, 1, 0x54, 0x72, 0x20, 0x20, 0x76, 0x13, 0x54, 0x72, 0, 0, temp_f20, temp_f20);
    temp_v0_3 = D_803276D4;
    temp_v0_3[0].words.w0 = 0xFA000101;
    temp_v0_3[0].words.w1 = (s32) (D_80327BBE | ~0xFF);
    temp_v0_3[1].words.w0 = 0xFD100000;
    temp_v0_3[2].words.w0 = 0xE8000000;
    temp_v0_3[3].words.w1 = 0x07000000;
    temp_v0_3[2].words.w1 = 0;
    temp_v0_3[3].words.w0 = 0xF5000100;
    temp_v0_3[4].words.w0 = 0xE6000000;
    temp_v0_3[4].words.w1 = 0;
    temp_v0_3[5].words.w0 = 0xF0000000;
    temp_v0_3[5].words.w1 = 0x073FC000;
    temp_v0_3[6].words.w0 = 0xE7000000;
    temp_v0_3[6].words.w1 = 0;
    temp_v0_3[1].words.w1 = (u32) ((*(s32 *)((u8 *)(D_803275F4) + 0x18)) + D_803275F4);
    D_803276D4 = temp_v0_3 + 7;
    gfxDrawTextureTileScaled(&D_803276D4, (*(s32 *)((u8 *)(D_803275F4) + 0x18)) + D_803275F4 + 0x200, 2, 1, 0x54, 0x72, 0x20, 0x20, 0xCA, 0x13, 0x54, 0x72, 0, 0, temp_f20, temp_f20);
    gfxSetTextRenderState(&D_803276D4);
    textSetColor(0xC8, 0xC8, 0xC8, 0xFF);
    textSetPosition(0, 0x96);
    switch (D_80327BB8) {
    case 0:
        var_a1 = &D_80133148;
block_11:
        var_a2 = 3;
block_12:
        textDrawLinesCentered(&D_803276D4, var_a1, var_a2, 0xC, 0, 0x140);
        return;
    case 1:
        var_a1 = &D_801331A8;
        var_a2 = 2;
        goto block_12;
    case 2:
        var_a1 = &D_801331D0;
        goto block_11;
    }
}
#else
INCLUDE_ASM("span_1000", legalScreenDrawState5);
#endif

/** Draw the frame of the legal screen in state 7. */
void legalScreenDrawState7(void) {
    u32 base;
    f32 scale;

    scale = D_80073420;
    gDPSetRenderMode(D_803276D4++, 0x504240, 0);
    gDPSetTextureLUT(D_803276D4++, G_TT_RGBA16);
    base = (u32)D_803275F4;
    gDPSetCombine(D_803276D4++, 0x119623, 0xFF2FFFFF);
    gDPLoadTLUT_pal256(D_803276D4++, ((u32 *)base)[7] + base);
    gfxDrawTextureTileScaled(&D_803276D4, ((u32 *)base)[7] + base + 0x200, 2, 1, 0xFC, 0x72, 0x20, 0x20, 0x22, 0x13, 0xFC, 0x72, 0, 0, scale, scale);
    gfxSetTextRenderState(&D_803276D4);
    textSetColor(0xC8U, 0xC8U, 0xC8U, 0xFFU);
    textSetPosition(0, 0x96);
    textDrawLinesCentered(&D_803276D4, &D_80133298, 3, 0xC, 0, 0x140);
}

#ifdef NON_MATCHING
void legalScreenDrawState9(void) {
    Gfx *temp_v0;
    s32 var_a2;
    u8 *var_a1;

    temp_v0 = D_803276D4;
    (*(s32 *)((u8 *)(temp_v0) + 8)) = 0xBA000E02;
    (*(s32 *)((u8 *)(temp_v0) + 0xC)) = 0x8000;
    (*(s32 *)((u8 *)(temp_v0) + 0x1C)) = -1;
    temp_v0->words.w0 = 0xB900031D;
    temp_v0->words.w1 = 0x504240;
    (*(s32 *)((u8 *)(temp_v0) + 0x10)) = 0xFC119623;
    (*(s32 *)((u8 *)(temp_v0) + 0x14)) = 0xFF2FFFFF;
    (*(s32 *)((u8 *)(temp_v0) + 0x18)) = 0xFA000101;
    (*(s32 *)((u8 *)(temp_v0) + 0x20)) = 0xFD100000;
    (*(s32 *)((u8 *)(temp_v0) + 0x28)) = 0xE8000000;
    (*(s32 *)((u8 *)(temp_v0) + 0x34)) = 0x07000000;
    (*(s32 *)((u8 *)(temp_v0) + 0x38)) = 0xE6000000;
    (*(s32 *)((u8 *)(temp_v0) + 0x40)) = 0xF0000000;
    (*(s32 *)((u8 *)(temp_v0) + 0x48)) = 0xE7000000;
    D_803276D4 = temp_v0 + 8;
    D_803276D4 = temp_v0 + 0x10;
    D_803276D4 = temp_v0 + 0x18;
    D_803276D4 = temp_v0 + 0x20;
    D_803276D4 = temp_v0 + 0x28;
    D_803276D4 = temp_v0 + 0x30;
    (*(s32 *)((u8 *)(temp_v0) + 0x2C)) = 0;
    (*(s32 *)((u8 *)(temp_v0) + 0x30)) = 0xF5000100;
    (*(s32 *)((u8 *)(temp_v0) + 0x3C)) = 0;
    (*(s32 *)((u8 *)(temp_v0) + 0x44)) = 0x073FC000;
    (*(s32 *)((u8 *)(temp_v0) + 0x4C)) = 0;
    D_803276D4 = temp_v0 + 0x38;
    (*(u8 **)((u8 *)(temp_v0) + 0x24)) = &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x20))];
    D_803276D4 = temp_v0 + 0x40;
    D_803276D4 = temp_v0 + 0x48;
    D_803276D4 = temp_v0 + 0x50;
    gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x20))] + 0x200, 2, 1, 0xFC, 0x72, 0x20, 0x20, 0x22, 0x13, 0xFC, 0x72, 0, 0, D_80073424, D_80073424);
    gfxSetTextRenderState(&D_803276D4);
    textSetColor(0xC8, 0xC8, 0xC8, 0xFF);
    textSetPosition(0, 0x96);
    switch (D_auto_80327C08) {
    case 0:
        var_a1 = &D_80133394;
        var_a2 = 4;
block_5:
        textDrawLinesCentered(&D_803276D4, var_a1, var_a2, 0xC, 0, 0x140);
        return;
    case 1:
        var_a1 = &D_80133418;
        var_a2 = 5;
        goto block_5;
    }
}
#else
INCLUDE_ASM("span_1000", legalScreenDrawState9);
#endif

s32 soundPlayAtVolumeA(s32, s32);

#ifdef NON_MATCHING
void legalScreenDrawFrame(f32 arg0) {
    Gfx *temp_v0;
    f32 temp_f2;
    f32 var_f2;
    f32 var_f2_2;
    s32 temp_a2;
    s32 temp_a2_2;
    s32 var_v0;
    s32 var_v1;
    u32 temp_s0;
    u32 temp_s0_2;
    u32 temp_s1;
    u32 temp_s1_2;
    u32 temp_s3;
    u64 temp_ret_2;
    u64 temp_ret_4;
    u64 temp_ret_6;
    u64 temp_s2;

    gfxAppendFilledRect(&D_803276D4, 0, 0, 0x140, 0xF0, 0, 0, 0, 0xFF);
    temp_v0 = D_803276D4;
    D_803276D4 = temp_v0 + 8;
    temp_v0->words.w0 = 0xE7000000;
    D_803276D4 = temp_v0 + 0x10;
    D_803276D4 = temp_v0 + 0x18;
    D_803276D4 = temp_v0 + 0x20;
    D_803276D4 = temp_v0 + 0x28;
    D_803276D4 = temp_v0 + 0x30;
    D_803276D4 = temp_v0 + 0x38;
    D_803276D4 = temp_v0 + 0x40;
    (*(s32 *)((u8 *)(temp_v0) + 0x3C)) = 0xC00;
    D_803276D4 = temp_v0 + 0x48;
    (*(s32 *)((u8 *)(temp_v0) + 0x44)) = 0x8000;
    D_803276D4 = temp_v0 + 0x50;
    temp_v0->words.w1 = 0;
    (*(s32 *)((u8 *)(temp_v0) + 8)) = 0xBA001402;
    (*(s32 *)((u8 *)(temp_v0) + 0xC)) = 0;
    (*(s32 *)((u8 *)(temp_v0) + 0x10)) = 0xFCFFFFFF;
    (*(s32 *)((u8 *)(temp_v0) + 0x14)) = 0xFFFCF279;
    (*(s32 *)((u8 *)(temp_v0) + 0x18)) = 0xB900031D;
    (*(s32 *)((u8 *)(temp_v0) + 0x1C)) = 0x0F0A4000;
    (*(s32 *)((u8 *)(temp_v0) + 0x20)) = 0xBA001301;
    (*(s32 *)((u8 *)(temp_v0) + 0x24)) = 0;
    (*(s32 *)((u8 *)(temp_v0) + 0x28)) = 0xBA001001;
    (*(s32 *)((u8 *)(temp_v0) + 0x2C)) = 0;
    (*(s32 *)((u8 *)(temp_v0) + 0x30)) = 0xBA000C02;
    (*(s32 *)((u8 *)(temp_v0) + 0x34)) = 0;
    (*(s32 *)((u8 *)(temp_v0) + 0x38)) = 0xBA000903;
    (*(s32 *)((u8 *)(temp_v0) + 0x40)) = 0xBA000E02;
    (*(s32 *)((u8 *)(temp_v0) + 0x48)) = 0xFA000101;
    (*(s32 *)((u8 *)(temp_v0) + 0x4C)) = -1;
    temp_ret_2 = osGetTime() * 1000000ULL / D_80145DA0;
    temp_s2 = (temp_ret_2 >> 32);
    temp_s3 = (u32) temp_ret_2;
    tableSelectIndex(3);
    switch (D_80327B50) {
    case 0xFF:
        if (((u32) D_80327B58 < temp_s2) || ((temp_s2 == D_80327B58) && ((u32) D_auto_80327B5C < temp_s3))) {
            D_80327B51 = 0xFF;
        } else {
            temp_s1 = D_auto_80327B5C - temp_s3;
            temp_s0 = (D_80327B58 - temp_s2) - ((u32) D_auto_80327B5C < temp_s3);
            D_80327C18 = temp_s0;
            D_auto_80327C1C = temp_s1;
            if ((s32)temp_s0 >= 0) {
                var_f2 = (f32)(s64)(((u64)temp_s0 << 32) | (u32)temp_s1);
            } else {
                temp_a2 = temp_s0 << 0x1F;
                var_f2 = 2.0f * (f32)(((((u64)temp_s0 << 32) | (u32)temp_s1) >> 1) | (temp_s1 & 1));
            }
            temp_f2 = (D_auto_8007342C - (var_f2 / D_80073428)) * D_auto_80073430;
            if (D_auto_80073434 <= temp_f2) {
                var_v1 = (s32) (temp_f2 - D_auto_80073434) | 0x80000000;
            } else {
                var_v1 = (s32) temp_f2;
            }
            D_80327B51 = (u8) var_v1;
        }
        if (((u32) D_80327B70 < temp_s2) || ((temp_s2 == D_80327B70) && ((u32) D_auto_80327B74 < temp_s3))) {
            temp_s1_2 = temp_s3 - D_auto_80327B74;
            temp_s0_2 = (temp_s2 - D_80327B70) - (temp_s3 < (u32) D_auto_80327B74);
            D_80327C18 = temp_s0_2;
            D_auto_80327C1C = temp_s1_2;
            if ((s32)temp_s0_2 >= 0) {
                var_f2_2 = (f32)(s64)(((u64)temp_s0_2 << 32) | (u32)temp_s1_2);
            } else {
                temp_a2_2 = temp_s0_2 << 0x1F;
                var_f2_2 = 2.0f * (f32)(((((u64)temp_s0_2 << 32) | (u32)temp_s1_2) >> 1) | (temp_s1_2 & 1));
            }
            D_80327B78 = (s32) ((var_f2_2 / D_auto_80073438) * D_auto_8007343C);
        }
        if ((u32) D_80327B68 >= temp_s2) {
            if ((temp_s2 != D_80327B68) || ((u32) D_auto_80327B6C >= temp_s3)) {
                if ((u8) D_80327C10 != 0) {
                    goto block_37;
                }
                gfxSetTextRenderState((Gfx **) &D_803276D4);
                textSetColor(0xC8, 0xC8, 0xC8, (s32) D_80327B51);
                textSetPosition(0, 0x46);
                textDrawStringCentered(&D_803276D4, &D_80073400, 0, 0x140);
                gfxAppendFilledRect(&D_803276D4, 0, 0, 0x140, 0xF0, 0, 0, 0, D_80327B78);
                return;
            }
            goto block_38;
        }
block_37:
block_38:
        D_80327C12 = 1;
        D_80327C0F = 1;
        D_80327B50 = 0;
        D_80327C11 = 0;
        D_80327BE4 = 0x4C4B40;
        gameMusicStop();
        audioForwardCall80079C20(0xA);
        musicSetVolume((s32) (s16) (D_80125794 << 0xC));
        return;
    case 0x1:
        if ((u32) D_80327B80 >= temp_s2) {
            if ((temp_s2 != D_80327B80) || ((u32) D_auto_80327B84 >= temp_s3)) {
                if ((u8) D_80327C10 != 0) {
                    goto block_44;
                }
                legalScreenDrawState1();
                return;
            }
            goto block_45;
        }
block_44:
block_45:
        D_80327B50 = 2;
        temp_ret_4 = osGetTime() * 1000000ULL / D_80145DA0;
        temp_ret_4 += 0x4C4B40ULL;
        D_80327B88 = temp_ret_4 >> 32;
        D_auto_80327B8C = (u32)temp_ret_4;
        return;
    case 0x2:
        if ((u32) D_80327B88 >= temp_s2) {
            if ((temp_s2 != D_80327B88) || ((u32) D_auto_80327B8C >= temp_s3)) {
                if ((u8) D_80327C10 != 0) {
                    goto block_51;
                }
                legalScreenDrawState2();
                return;
            }
            goto block_52;
        }
block_51:
block_52:
        D_80327B50 = 3;
        temp_ret_6 = osGetTime() * 1000000ULL / D_80145DA0;
        temp_ret_6 += 0x4C4B40ULL;
        D_80327B90 = temp_ret_6 >> 32;
        D_auto_80327B94 = (u32)temp_ret_6;
        return;
    case 0x3:
        if ((u32) D_80327B90 >= temp_s2) {
            if ((temp_s2 != D_80327B90) || ((u32) D_auto_80327B94 >= temp_s3)) {
                if ((u8) D_80327C10 != 0) {
                    goto block_58;
                }
                legalScreenDrawState3();
                return;
            }
            goto block_59;
        }
block_58:
block_59:
        D_80327B50 = 4;
        D_80327C12 = 1;
        D_80327C0F = 1;
        var_v0 = 0x3D0900;
block_89:
        D_80327C11 = 0;
        D_80327BE4 = var_v0;
        return;
    case 0x5:
        if ((u32) D_80327B98 >= temp_s2) {
            if ((temp_s2 != D_80327B98) || ((u32) D_auto_80327B9C >= temp_s3)) {
                if ((u8) D_80327C10 != 0) {
                    goto block_65;
                }
                if (((u32) D_80327BA0 < temp_s2) || ((temp_s2 == D_80327BA0) && ((u32) D_auto_80327BA4 < temp_s3))) {
                    if (D_80327BBC == 0) {
                        D_80327C20 = soundPlayAtVolumeA(0x28, 0x7000);
                    }
                    D_80327BBC = 0xFF;
                }
                if (((u32) D_80327BA8 < temp_s2) || ((temp_s2 == D_80327BA8) && ((u32) D_auto_80327BAC < temp_s3))) {
                    D_80327BB8 = 1;
                    D_80327BBD = 0xFF;
                }
                if (((u32) D_80327BB0 < temp_s2) || ((temp_s2 == D_80327BB0) && ((u32) D_auto_80327BB4 < temp_s3))) {
                    D_80327BB8 = 2;
                    D_80327BBE = 0xFF;
                }
                legalScreenDrawState5();
                return;
            }
            goto block_66;
        }
block_65:
block_66:
        D_80327B50 = 6;
        D_80327C0F = 1;
        D_80327C12 = 1;
        D_80327C11 = 0;
        D_80327BE4 = 0x6ACFC0;
        gameMusicStop();
        audioForwardCall80079C20(0xA);
        musicSetVolume((s32) (s16) (D_80125794 << 0xC));
        if (D_80327C20 != -1) {
            soundStopSlot(D_80327C20);
            D_80327C20 = -1;
            return;
        }
        return;
    case 0x7:
        if ((u32) D_80327BC0 >= temp_s2) {
            if ((temp_s2 != D_80327BC0) || ((u32) D_auto_80327BC4 >= temp_s3)) {
                if ((u8) D_80327C10 != 0) {
                    goto block_87;
                }
                legalScreenDrawState7();
                return;
            }
            goto block_88;
        }
block_87:
block_88:
        var_v0 = 0x4C4B40;
        D_80327B50 = 8;
        D_80327C0F = 1;
        D_80327C12 = 1;
        goto block_89;
    case 0x9:
        if ((u32) D_80327BE8 >= temp_s2) {
            if ((temp_s2 != D_80327BE8) || ((u32) D_auto_80327BEC >= temp_s3)) {
                if ((u8) D_80327C10 != 0) {
                    goto block_95;
                }
                if (((u32) D_80327BF0 < temp_s2) || ((temp_s2 == D_80327BF0) && ((u32) D_auto_80327BF4 < temp_s3))) {
                    D_80327C0C = 0xFF;
                }
                legalScreenDrawState9();
            } else {
                goto block_96;
            }
        } else {
block_95:
block_96:
            D_80327C0F = 1;
            return;
        }
        break;
    }
}
#else
INCLUDE_ASM("span_1000", legalScreenDrawFrame);
#endif
