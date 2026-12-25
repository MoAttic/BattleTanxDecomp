#include "include_asm.h"

#include <ultra64.h>
#include "game/sys_80076000.h"


void menuValuesReset800C0880(void) {
    D_80327D40 = 0;
    D_80327E30 = 0;
}

#ifdef NON_MATCHING
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800e9538.h"
#include "shared/bt_span_1000_code_800f29f0.h"
#include "game/menu_timing.h"
#include "game/cart_boot.h"
s32 soundStartWithVolumeC3EA4(s32, s16);

void creditsScreenUpdateState(void) {
    s32 *var_a0;
    u32 var_s1;
    u64 temp_ret_10;
    u64 temp_ret_12;
    u64 temp_ret_14;
    u64 temp_ret_2;
    u64 temp_ret_4;
    u64 temp_ret_6;
    u64 temp_ret_8;

    if ((u8) D_80327D40 >= 5U) {
        var_a0 = &D_auto_B058AE00;
        var_s1 = (u32)D_B0596EA0 - (u32)&D_auto_B058AE00;
    } else {
        var_a0 = &D_auto_B056FDB0;
        var_s1 = (u32)&D_auto_B058AE00 - (u32)&D_auto_B056FDB0;
    }
    cartDmaRead(var_a0, D_803DA800, var_s1);
    arithDecompressBlock(var_s1, D_803DA800, 0x3A980U, D_803275F4);
    fontInitTable(1U);
    D_80327E31 = 0;
    D_80327E30 = 0;
    switch (D_80327D40) {
    case 0:
        D_auto_80327D90 = 0;
        D_auto_80327D68 = 0xFF;
        D_auto_80327D78 = 0;
        temp_ret_2 = osGetTime() * 1000000ULL / D_80145DA0;
        temp_ret_2 += 0x6ACFC0ULL;
        D_auto_80327D80 = temp_ret_2 >> 32;
        D_auto_80327D84 = (u32)temp_ret_2;
        temp_ret_4 = osGetTime() * 1000000ULL / D_80145DA0;
        temp_ret_4 += 0x1E8480ULL;
        D_auto_80327D70 = temp_ret_4 >> 32;
        D_auto_80327D74 = (u32)temp_ret_4;
        temp_ret_6 = osGetTime() * 1000000ULL / D_80145DA0;
        temp_ret_6 += 0x4C4B40ULL;
        D_auto_80327D88 = temp_ret_6 >> 32;
        D_auto_80327D8C = (u32)temp_ret_6;
        break;
    case 5:
        D_80327D40 = 6;
        D_auto_80327E10 = 0;
        temp_ret_8 = osGetTime() * 1000000ULL / D_80145DA0;
        temp_ret_8 += 0xB71B00ULL;
        D_auto_80327DF0 = temp_ret_8 >> 32;
        D_auto_80327DF4 = (u32)temp_ret_8;
        temp_ret_10 = osGetTime() * 1000000ULL / D_80145DA0;
        D_auto_80327DF8 = (temp_ret_10 >> 32);
        D_auto_80327DFC = (u32) temp_ret_10;
        temp_ret_12 = osGetTime() * 1000000ULL / D_80145DA0;
        temp_ret_12 += 0x3D0900ULL;
        D_auto_80327E00 = temp_ret_12 >> 32;
        D_auto_80327E04 = (u32)temp_ret_12;
        temp_ret_14 = osGetTime() * 1000000ULL / D_80145DA0;
        D_auto_80327E16 = 0;
        D_auto_80327E15 = 0;
        temp_ret_14 += 0x7A1200ULL;
        D_auto_80327E08 = temp_ret_14 >> 32;
        D_auto_80327E0C = (u32)temp_ret_14;
        D_auto_80327E14 = 0xFF;
        D_auto_80327E19 = 1;
        D_auto_80327E18 = 1;
        D_auto_80327E17 = 1;
        D_80327E40 = soundStartWithVolumeC3EA4(0x2A, 0x7000);
        break;
    }
    D_80132EF0 = 1;
}

#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "shared/bt_menu_render.h"

void creditsScreenDrawState1(void) {
    u32 *offsets = (u32 *)D_803275F4;
    u8 *palette = D_803275F4 + offsets[1];

    gDPSetRenderMode(D_803276D4++, 0x504240, 0);
    gDPSetTextureLUT(D_803276D4++, G_TT_RGBA16);
    gDPSetCombine(D_803276D4++, 0x119623, 0xFF2FFFFF);
    gDPLoadTLUT_pal256(D_803276D4++, palette);
    gfxDrawTextureTileScaled(&D_803276D4, palette + 0x200, 2, 1, 0xFC, 0x72, 0x20, 0x20, 0x22, 0x13, 0xFC, 0x72, 0, 0, D_80073510, D_80073510);
    gfxSetTextRenderState(&D_803276D4);
    textSetColor(0xC8U, 0xC8U, 0xC8U, 0xFFU);
    textSetPosition(0, 0x96);
    textDrawLinesCentered(&D_803276D4, &D_80133A00, 3, 0xC, 0, 0x140);
}

void creditsScreenDrawState2(void) {
    u32 *offsets = (u32 *)D_803275F4;
    u8 *palette = D_803275F4 + offsets[2];

    gDPSetRenderMode(D_803276D4++, 0x504240, 0);
    gDPSetTextureLUT(D_803276D4++, G_TT_RGBA16);
    gDPSetCombine(D_803276D4++, 0x119623, 0xFF2FFFFF);
    gDPLoadTLUT_pal256(D_803276D4++, palette);
    gfxDrawTextureTileScaled(&D_803276D4, palette + 0x200, 2, 1, 0xFC, 0x72, 0x20, 0x20, 0x22, 0x13, 0xFC, 0x72, 0, 0, D_80073514, D_80073514);
    gfxSetTextRenderState(&D_803276D4);
    textSetColor(0xC8U, 0xC8U, 0xC8U, 0xFFU);
    textSetPosition(0, 0x96);
    textDrawLinesCentered(&D_803276D4, &D_80133A50, 5, 0xC, 0, 0x140);
}

void creditsScreenDrawState3(void) {
    s32 *var_a1;
    s32 var_a2;
    f32 temp_f20;
    Gfx *temp_v0;
    Gfx *temp_v0_2;
    Gfx *temp_v0_3;

    temp_v0 = D_803276D4;
    temp_f20 = D_80073518;
    temp_v0[1].words.w0 = 0xBA000E02;
    temp_v0[1].words.w1 = 0x8000;
    temp_v0[0].words.w0 = 0xB900031D;
    temp_v0[0].words.w1 = 0x504240;
    temp_v0[2].words.w0 = 0xFC119623;
    temp_v0[2].words.w1 = 0xFF2FFFFF;
    temp_v0[3].words.w0 = 0xFA000101;
    temp_v0[3].words.w1 = (s32) (D_auto_80327DCC | ~0xFF);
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
    temp_v0[4].words.w1 = (u32) ((*(s32 *)((u8 *)(D_803275F4) + 0xC)) + D_803275F4);
    temp_v0[9].words.w1 = 0;
    gfxDrawTextureTileScaled(&D_803276D4, (*(s32 *)((u8 *)(D_803275F4) + 0xC)) + D_803275F4 + 0x200, 2, 1, 0x54, 0x72, 0x20, 0x20, 0x22, 0x13, 0x54, 0x72, 0, 0, temp_f20, temp_f20);
    temp_v0_2 = D_803276D4;
    temp_v0_2[0].words.w0 = 0xFA000101;
    temp_v0_2[0].words.w1 = (s32) (D_auto_80327DCD | ~0xFF);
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
    temp_v0_2[1].words.w1 = (u32) ((*(s32 *)((u8 *)(D_803275F4) + 0x10)) + D_803275F4);
    D_803276D4 = temp_v0_2 + 7;
    gfxDrawTextureTileScaled(&D_803276D4, (*(s32 *)((u8 *)(D_803275F4) + 0x10)) + D_803275F4 + 0x200, 2, 1, 0x54, 0x72, 0x20, 0x20, 0x76, 0x13, 0x54, 0x72, 0, 0, temp_f20, temp_f20);
    temp_v0_3 = D_803276D4;
    temp_v0_3[0].words.w0 = 0xFA000101;
    temp_v0_3[0].words.w1 = (s32) (D_auto_80327DCE | ~0xFF);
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
    temp_v0_3[1].words.w1 = (u32) ((*(s32 *)((u8 *)(D_803275F4) + 0x14)) + D_803275F4);
    D_803276D4 = temp_v0_3 + 7;
    gfxDrawTextureTileScaled(&D_803276D4, (*(s32 *)((u8 *)(D_803275F4) + 0x14)) + D_803275F4 + 0x200, 2, 1, 0x54, 0x72, 0x20, 0x20, 0xCA, 0x13, 0x54, 0x72, 0, 0, temp_f20, temp_f20);
    gfxSetTextRenderState(&D_803276D4);
    textSetColor(0xC8, 0xC8, 0xC8, 0xFF);
    textSetPosition(0, 0x96);
    switch (D_auto_80327DC8) {
    case 0:
        var_a1 = &D_80133AF4;
        var_a2 = 3;
block_11:
        textDrawLinesCentered(&D_803276D4, var_a1, var_a2, 0xC, 0, 0x140);
        return;
    case 1:
        var_a1 = &D_auto_80133B58;
        var_a2 = 3;
        goto block_11;
    case 2:
        var_a1 = &D_80133BB0;
        var_a2 = 1;
        goto block_11;
    }
}

void creditsScreenDrawState4(void) {
    Gfx *temp_v0;
    Gfx *temp_v0_2;
    f32 temp_f20;

    temp_v0 = D_803276D4;
    temp_f20 = D_8007351C;
    (*(s32 *)((u8 *)(temp_v0) + 8)) = 0xBA000E02;
    temp_v0[1].words.w1 = 0x8000;
    temp_v0->words.w0 = 0xB900031D;
    temp_v0->words.w1 = 0x504240;
    (*(s32 *)((u8 *)(temp_v0) + 0x10)) = 0xFC119623;
    (*(s32 *)((u8 *)(temp_v0) + 0x14)) = 0xFF2FFFFF;
    (*(s32 *)((u8 *)(temp_v0) + 0x18)) = 0xFA000101;
    (*(s32 *)((u8 *)(temp_v0) + 0x1C)) = -1;
    (*(s32 *)((u8 *)(temp_v0) + 0x20)) = 0xFD100000;
    (*(s32 *)((u8 *)(temp_v0) + 0x28)) = 0xE8000000;
    (*(s32 *)((u8 *)(temp_v0) + 0x34)) = 0x07000000;
    (*(s32 *)((u8 *)(temp_v0) + 0x40)) = 0xF0000000;
    (*(s32 *)((u8 *)(temp_v0) + 0x2C)) = 0;
    (*(s32 *)((u8 *)(temp_v0) + 0x30)) = 0xF5000100;
    (*(s32 *)((u8 *)(temp_v0) + 0x38)) = 0xE6000000;
    (*(s32 *)((u8 *)(temp_v0) + 0x3C)) = 0;
    (*(s32 *)((u8 *)(temp_v0) + 0x44)) = 0x073FC000;
    (*(s32 *)((u8 *)(temp_v0) + 0x48)) = 0xE7000000;
    (*(s32 *)((u8 *)(temp_v0) + 0x4C)) = 0;
    (*(u8 **)((u8 *)(temp_v0) + 0x24)) = &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x18))];
    D_803276D4 = temp_v0 + 8;
    D_803276D4 = temp_v0 + 0x10;
    D_803276D4 = temp_v0 + 0x18;
    D_803276D4 = temp_v0 + 0x20;
    D_803276D4 = temp_v0 + 0x28;
    D_803276D4 = temp_v0 + 0x30;
    D_803276D4 = temp_v0 + 0x38;
    D_803276D4 = temp_v0 + 0x40;
    D_803276D4 = temp_v0 + 0x48;
    D_803276D4 = temp_v0 + 0x50;
    gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x18))] + 0x200, 2, 1, 0xFC, 0x72, 0x20, 0x20, 0x22, 0x13, 0xFC, 0x72, 0, 0, temp_f20, temp_f20);
    temp_v0_2 = D_803276D4;
    temp_v0_2->words.w0 = 0xFA000101;
    temp_v0_2->words.w1 = D_auto_80327DE9 | ~0xFF;
    (*(s32 *)((u8 *)(temp_v0_2) + 8)) = 0xFD100000;
    (*(s32 *)((u8 *)(temp_v0_2) + 0x10)) = 0xE8000000;
    (*(s32 *)((u8 *)(temp_v0_2) + 0x1C)) = 0x07000000;
    (*(s32 *)((u8 *)(temp_v0_2) + 0x28)) = 0xF0000000;
    (*(s32 *)((u8 *)(temp_v0_2) + 0x14)) = 0;
    (*(s32 *)((u8 *)(temp_v0_2) + 0x18)) = 0xF5000100;
    (*(s32 *)((u8 *)(temp_v0_2) + 0x20)) = 0xE6000000;
    (*(u8 **)((u8 *)(temp_v0_2) + 0x24)) = NULL;
    (*(s32 *)((u8 *)(temp_v0_2) + 0x2C)) = 0x073FC000;
    (*(s32 *)((u8 *)(temp_v0_2) + 0x30)) = 0xE7000000;
    (*(s32 *)((u8 *)(temp_v0_2) + 0x34)) = 0;
    (*(u8 **)((u8 *)(temp_v0_2) + 0xC)) = &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x1C))];
    D_803276D4 = temp_v0_2 + 8;
    D_803276D4 = temp_v0_2 + 0x10;
    D_803276D4 = temp_v0_2 + 0x18;
    D_803276D4 = temp_v0_2 + 0x20;
    D_803276D4 = temp_v0_2 + 0x28;
    D_803276D4 = temp_v0_2 + 0x30;
    D_803276D4 = temp_v0_2 + 0x38;
    gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x1C))] + 0x200, 2, 1, 0xFC, 0x72, 0x20, 0x20, 0x22, 0x13, 0xFC, 0x72, 0, 0, temp_f20, temp_f20);
    gfxSetTextRenderState(&D_803276D4);
    textSetColor(0xC8, 0xC8, 0xC8, 0xFF);
    textSetPosition(0x28, 0x96);
    textDrawLinesCentered(&D_803276D4, &D_80133BCC, 3, 0xC, 0, 0x140);
}

void creditsScreenDrawState6(void) {
    s32 *var_a1;
    s32 var_a2;
    f32 temp_f20;
    Gfx *temp_v0;
    Gfx *temp_v0_2;
    Gfx *temp_v0_3;

    temp_v0 = D_803276D4;
    temp_f20 = D_80073520;
    temp_v0[1].words.w0 = 0xBA000E02;
    temp_v0[1].words.w1 = 0x8000;
    temp_v0[0].words.w0 = 0xB900031D;
    temp_v0[0].words.w1 = 0x504240;
    temp_v0[2].words.w0 = 0xFC119623;
    temp_v0[2].words.w1 = 0xFF2FFFFF;
    temp_v0[3].words.w0 = 0xFA000101;
    temp_v0[3].words.w1 = (s32) (D_auto_80327E14 | ~0xFF);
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
    temp_v0[4].words.w1 = (u32) ((*(s32 *)((u8 *)(D_803275F4) + 8)) + D_803275F4);
    temp_v0[9].words.w1 = 0;
    gfxDrawTextureTileScaled(&D_803276D4, (*(s32 *)((u8 *)(D_803275F4) + 8)) + D_803275F4 + 0x200, 2, 1, 0x54, 0x72, 0x20, 0x20, 0x22, 0x13, 0x54, 0x72, 0, 0, temp_f20, temp_f20);
    temp_v0_2 = D_803276D4;
    temp_v0_2[0].words.w0 = 0xFA000101;
    temp_v0_2[0].words.w1 = (s32) (D_auto_80327E15 | ~0xFF);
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
    temp_v0_2[1].words.w1 = (u32) ((*(s32 *)((u8 *)(D_803275F4) + 0xC)) + D_803275F4);
    D_803276D4 = temp_v0_2 + 7;
    gfxDrawTextureTileScaled(&D_803276D4, (*(s32 *)((u8 *)(D_803275F4) + 0xC)) + D_803275F4 + 0x200, 2, 1, 0x54, 0x72, 0x20, 0x20, 0x76, 0x13, 0x54, 0x72, 0, 0, temp_f20, temp_f20);
    temp_v0_3 = D_803276D4;
    temp_v0_3[0].words.w0 = 0xFA000101;
    temp_v0_3[0].words.w1 = (s32) (D_auto_80327E16 | ~0xFF);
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
    temp_v0_3[1].words.w1 = (u32) ((*(s32 *)((u8 *)(D_803275F4) + 0x10)) + D_803275F4);
    D_803276D4 = temp_v0_3 + 7;
    gfxDrawTextureTileScaled(&D_803276D4, (*(s32 *)((u8 *)(D_803275F4) + 0x10)) + D_803275F4 + 0x200, 2, 1, 0x54, 0x72, 0x20, 0x20, 0xCA, 0x13, 0x54, 0x72, 0, 0, temp_f20, temp_f20);
    gfxSetTextRenderState(&D_803276D4);
    textSetColor(0xC8, 0xC8, 0xC8, 0xFF);
    textSetPosition(0, 0x96);
    switch (D_auto_80327E10) {
    case 0:
        var_a1 = &D_80133D2C;
block_11:
        var_a2 = 3;
block_12:
        textDrawLinesCentered(&D_803276D4, var_a1, var_a2, 0xC, 0, 0x140);
        return;
    case 1:
        var_a1 = &D_80133D7C;
        var_a2 = 2;
        goto block_12;
    case 2:
        var_a1 = &D_auto_80133DAC;
        goto block_11;
    }
}

void creditsScreenDrawState7(void) {
    u32 *offsets = (u32 *)D_803275F4;
    u8 *palette = D_803275F4 + offsets[1];

    gDPSetRenderMode(D_803276D4++, 0x504240, 0);
    gDPSetTextureLUT(D_803276D4++, G_TT_RGBA16);
    gDPSetCombine(D_803276D4++, 0x119623, 0xFF2FFFFF);
    gDPLoadTLUT_pal256(D_803276D4++, palette);
    gfxDrawTextureTileScaled(&D_803276D4, palette + 0x200, 2, 1, 0xFC, 0x72, 0x20, 0x20, 0x22, 0x13, 0xFC, 0x72, 0, 0, D_80073524, D_80073524);
    gfxSetTextRenderState(&D_803276D4);
    textSetColor(0xC8U, 0xC8U, 0xC8U, 0xFFU);
    textSetPosition(0, 0x96);
    textDrawLinesCentered(&D_803276D4, &D_80133E14, 3, 0xC, 0, 0x140);
}

#include "game/menu_transitions.h"

void creditsScreenDrawFrame(f32 arg0) {
    Gfx *temp_v0;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 var_f2;
    f32 var_f2_2;
    f32 var_f2_3;
    s32 var_a0;
    s32 var_v1;
    s32 var_v1_2;
    u32 temp_s0;
    u32 temp_s0_2;
    u32 temp_s0_3;
    u32 temp_s1;
    u32 temp_s1_2;
    u32 temp_s1_3;
    u32 temp_s3;
    u64 temp_ret_10;
    u64 temp_ret_12;
    u64 temp_ret_14;
    u64 temp_ret_16;
    u64 temp_ret_18;
    u64 temp_ret_20;
    u64 temp_ret_22;
    u64 temp_ret_24;
    u64 temp_ret_2;
    u64 temp_ret_4;
    u64 temp_ret_6;
    u64 temp_ret_8;
    u64 temp_s2;

    gfxAppendFilledRect(&D_803276D4, 0, 0, 0x140, 0xF0, 0, 0, 0, 0xFF);
    temp_v0 = D_803276D4;
    temp_v0->words.w0 = 0xE7000000;
    (*(s32 *)((u8 *)(temp_v0) + 0x3C)) = 0xC00;
    (*(s32 *)((u8 *)(temp_v0) + 0x44)) = 0x8000;
    D_803276D4 = temp_v0 + 10;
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
    temp_s2 = (u32)(temp_ret_2 >> 32);
    temp_s3 = (u32) temp_ret_2;
    tableSelectIndex(3);
    switch (D_80327D40) {
    case 0:
        if (((u32) D_auto_80327D70 < temp_s2) || ((temp_s2 == D_auto_80327D70) && ((u32) D_auto_80327D74 < temp_s3))) {
            D_auto_80327D68 = 0xFF;
        } else {
            temp_s1 = D_auto_80327D74 - temp_s3;
            temp_s0 = (D_auto_80327D70 - temp_s2) - ((u32) D_auto_80327D74 < temp_s3);
            D_auto_80327E38 = temp_s0;
            D_auto_80327E3C = temp_s1;
            var_f2 = (f32)(((u64)temp_s0 << 32) | temp_s1);
            temp_f2 = (D_auto_8007354C - (var_f2 / D_auto_80073548)) * D_auto_80073550;
            if (D_auto_80073554 <= temp_f2) {
                var_v1 = (s32) (temp_f2 - D_auto_80073554) | 0x80000000;
            } else {
                var_v1 = (s32) temp_f2;
            }
            D_auto_80327D68 = (u8) var_v1;
        }
        if (((u32) D_auto_80327D88 < temp_s2) || ((temp_s2 == D_auto_80327D88) && ((u32) D_auto_80327D8C < temp_s3))) {
            temp_s1_2 = temp_s3 - D_auto_80327D8C;
            temp_s0_2 = (temp_s2 - D_auto_80327D88) - (temp_s3 < (u32) D_auto_80327D8C);
            D_auto_80327E38 = temp_s0_2;
            D_auto_80327E3C = temp_s1_2;
            var_f2_2 = (f32)(((u64)temp_s0_2 << 32) | temp_s1_2);
            D_auto_80327D90 = (s32) ((var_f2_2 / D_auto_80073558) * D_auto_8007355C);
        }
        if ((u32) D_auto_80327D80 >= temp_s2) {
            if ((temp_s2 != D_auto_80327D80) || ((u32) D_auto_80327D84 >= temp_s3)) {
                if ((u8) D_80327E31 != 0) {
                    goto block_26;
                }
                gfxSetTextRenderState((Unknown800AB128 **) &D_803276D4);
                textSetColor(0xC8, 0xC8, 0xC8, (s32) D_auto_80327D68);
                textSetPosition(0, 0x46);
                textDrawStringCentered(&D_803276D4, &D_80073500, 0, 0x140);
                gfxAppendFilledRect(&D_803276D4, 0, 0, 0x140, 0xF0, 0, 0, 0, D_auto_80327D90);
                return;
            }
            goto block_27;
        }
block_26:
block_27:
        D_80327D40 = 1;
        temp_ret_4 = osGetTime() * 1000000ULL / D_80145DA0;
        temp_ret_4 += 0x6ACFC0;
        D_auto_80327D98 = (u32)(temp_ret_4 >> 32);
        D_auto_80327D9C = (u32)temp_ret_4;
        gameMusicStop();
        audioForwardCall80079C20(7);
        musicSetVolume((s32) (s16) (D_80125794 << 0xC));
        return;
    case 1:
        if (((u32) D_auto_80327D98 < temp_s2) || ((temp_s2 == D_auto_80327D98) && ((u32) D_auto_80327D9C < temp_s3)) || ((u8) D_80327E31 != 0)) {
            temp_ret_6 = osGetTime() * 1000000ULL / D_80145DA0;
            temp_ret_6 += 0x5B8D80;
            D_auto_80327DA0 = (u32)(temp_ret_6 >> 32);
            D_auto_80327DA4 = (u32)temp_ret_6;
            D_80327D40 = 2;
            return;
        }
        creditsScreenDrawState1();
        return;
    case 2:
        if (((u32) D_auto_80327DA0 < temp_s2) || ((temp_s2 == D_auto_80327DA0) && ((u32) D_auto_80327DA4 < temp_s3)) || ((u8) D_80327E31 != 0)) {
            D_auto_80327DC8 = 0;
            temp_ret_8 = osGetTime() * 1000000ULL / D_80145DA0;
            temp_ret_8 += 0x895440;
            D_auto_80327DA8 = (u32)(temp_ret_8 >> 32);
            D_auto_80327DAC = (u32)temp_ret_8;
            temp_ret_10 = osGetTime() * 1000000ULL / D_80145DA0;
            D_auto_80327DB0 = (u32)(temp_ret_10 >> 32);
            D_auto_80327DB4 = (u32) temp_ret_10;
            temp_ret_12 = osGetTime() * 1000000ULL / D_80145DA0;
            temp_ret_12 += 0x2DC6C0;
            D_auto_80327DB8 = (u32)(temp_ret_12 >> 32);
            D_auto_80327DBC = (u32)temp_ret_12;
            D_auto_80327DCE = 0;
            D_auto_80327DCD = 0;
            temp_ret_14 = osGetTime() * 1000000ULL / D_80145DA0;
            temp_ret_14 += 0x5B8D80;
            D_auto_80327DC0 = (u32)(temp_ret_14 >> 32);
            D_auto_80327DC4 = (u32)temp_ret_14;
            D_auto_80327DCC = 0xFF;
            D_80327D40 = 3;
            return;
        }
        creditsScreenDrawState2();
        return;
    case 3:
        if ((u32) D_auto_80327DA8 >= temp_s2) {
            if ((temp_s2 != D_auto_80327DA8) || ((u32) D_auto_80327DAC >= temp_s3)) {
                if ((u8) D_80327E31 != 0) {
                    goto block_45;
                }
                if (((u32) D_auto_80327DB8 < temp_s2) || ((temp_s2 == D_auto_80327DB8) && ((u32) D_auto_80327DBC < temp_s3))) {
                    D_auto_80327DC8 = 1;
                    D_auto_80327DCD = 0xFF;
                }
                if (((u32) D_auto_80327DC0 < temp_s2) || ((temp_s2 == D_auto_80327DC0) && ((u32) D_auto_80327DC4 < temp_s3))) {
                    D_auto_80327DC8 = 2;
                    D_auto_80327DCE = 0xFF;
                }
                creditsScreenDrawState3();
                return;
            }
            goto block_46;
        }
block_45:
block_46:
        D_80327D40 = 4;
        temp_ret_16 = osGetTime() * 1000000ULL / D_80145DA0;
        temp_ret_16 += 0x7A1200;
        D_auto_80327DD0 = (u32)(temp_ret_16 >> 32);
        D_auto_80327DD4 = (u32)temp_ret_16;
        temp_ret_18 = osGetTime() * 1000000ULL / D_80145DA0;
        temp_ret_18 += 0x1E8480;
        D_auto_80327DD8 = (u32)(temp_ret_18 >> 32);
        D_auto_80327DDC = (u32)temp_ret_18;
        D_auto_80327DE9 = 0;
        temp_ret_20 = osGetTime() * 1000000ULL / D_80145DA0;
        temp_ret_20 += 0x5B8D80;
        D_auto_80327DE0 = (u32)(temp_ret_20 >> 32);
        D_auto_80327DE4 = (u32)temp_ret_20;
        D_auto_80327DE8 = 0xFF;
        D_auto_80327DEB = 1;
        D_auto_80327DEA = 1;
        return;
    case 4:
        if ((u32) D_auto_80327DD0 >= temp_s2) {
            if ((temp_s2 != D_auto_80327DD0) || (var_a0 = 0x989680, (((u32) D_auto_80327DD4 < temp_s3) == 0))) {
                if ((u8) D_80327E31 != 0) {
                    goto block_60;
                }
                if ((temp_s2 >= (u32) D_auto_80327DD8) && ((D_auto_80327DD8 != temp_s2) || (temp_s3 >= (u32) D_auto_80327DDC)) && ((u32) D_auto_80327DE0 >= temp_s2) && ((temp_s2 != D_auto_80327DE0) || ((u32) D_auto_80327DE4 >= temp_s3))) {
                    if (D_auto_80327DEA != 0) {
                        D_auto_80327DEA = 0;
                        soundStartWithVolumeC3EA4(0x2A, 0x7000);
                    }
                    temp_s1_3 = D_auto_80327DE4 - temp_s3;
                    temp_s0_3 = (D_auto_80327DE0 - temp_s2) - ((u32) D_auto_80327DE4 < temp_s3);
                    D_auto_80327E38 = temp_s0_3;
                    D_auto_80327E3C = temp_s1_3;
                    var_f2_3 = (f32)(((u64)temp_s0_3 << 32) | temp_s1_3);
                    temp_f2_2 = (D_auto_80073564 - (var_f2_3 / D_auto_80073560)) * D_auto_80073568;
                    if (D_auto_8007356C <= temp_f2_2) {
                        var_v1_2 = (s32) (temp_f2_2 - D_auto_8007356C) | 0x80000000;
                    } else {
                        var_v1_2 = (s32) temp_f2_2;
                    }
                    D_auto_80327DE9 = (u8) var_v1_2;
                }
                creditsScreenDrawState4();
                return;
            }
            goto block_61;
        }
block_60:
        var_a0 = 0x989680;
block_61:
        D_80327E30 = 1;
        D_80327D40 = 5;
        D_80327D42 = 1;
        D_80327D41 = 0;
        D_80327D64 = var_a0;
        gameMusicStop();
        audioForwardCall80079C20(8);
        musicSetVolume((s32) (s16) (D_80125794 << 0xC));
        if (D_80327E40 != -1) {
block_102:
            soundStopSlot(D_80327E40);
            D_80327E40 = -1;
            return;
        }
    default:
        return;
    case 6:
        if ((u32) D_auto_80327DF0 >= temp_s2) {
            if ((temp_s2 != D_auto_80327DF0) || ((u32) D_auto_80327DF4 >= temp_s3)) {
                if ((u8) D_80327E31 != 0) {
                    goto block_85;
                }
                if (((u32) D_auto_80327E00 < temp_s2) || ((temp_s2 == D_auto_80327E00) && ((u32) D_auto_80327E04 < temp_s3))) {
                    D_auto_80327E10 = 1;
                    D_auto_80327E15 = 0xFF;
                }
                if (((u32) D_auto_80327E08 < temp_s2) || ((temp_s2 == D_auto_80327E08) && ((u32) D_auto_80327E0C < temp_s3))) {
                    D_auto_80327E10 = 2;
                    D_auto_80327E16 = 0xFF;
                }
                creditsScreenDrawState6();
                return;
            }
            goto block_86;
        }
block_85:
block_86:
        D_80327D40 = 7;
        temp_ret_22 = osGetTime() * 1000000ULL / D_80145DA0;
        temp_ret_22 += 0x5B8D80;
        D_auto_80327E20 = (u32)(temp_ret_22 >> 32);
        D_auto_80327E24 = (u32)temp_ret_22;
        return;
    case 7:
        if ((u32) D_auto_80327E20 >= temp_s2) {
            if ((temp_s2 != D_auto_80327E20) || ((u32) D_auto_80327E24 >= temp_s3)) {
                if ((u8) D_80327E31 != 0) {
                    goto block_100;
                }
                creditsScreenDrawState7();
            } else {
                goto block_101;
            }
        } else {
block_100:
block_101:
            D_80327E30 = 1;
            temp_ret_24 = osGetTime() * 1000000ULL / D_80145DA0;
            temp_ret_24 += 0x5B8D80;
            D_auto_80327E28 = (u32)(temp_ret_24 >> 32);
            D_auto_80327E2C = (u32)temp_ret_24;
            D_80327D40 = 8;
            if (D_80327E40 != -1) {
                goto block_102;
            }
        }
        break;
    }
}
#else
INCLUDE_ASM("span_1000", creditsScreenUpdateState);
INCLUDE_ASM("span_1000", creditsScreenDrawState1);
INCLUDE_ASM("span_1000", creditsScreenDrawState2);
INCLUDE_ASM("span_1000", creditsScreenDrawState3);
INCLUDE_ASM("span_1000", creditsScreenDrawState4);
INCLUDE_ASM("span_1000", creditsScreenDrawState6);
INCLUDE_ASM("span_1000", creditsScreenDrawState7);
INCLUDE_ASM("span_1000", creditsScreenDrawFrame);
#endif
#include "game/sys_80076000.h"
#include "shared/bt_menu_render.h"
s32 creditsScreenRun(void)
{
    Gfx *dl;
    Gfx *cmd;
    s32 next;
    s32 mask;

    creditsScreenUpdateState();
    while (D_80327E30 == 0) {
        flag802E17D0Set();
        flag802E17D0WaitClear();
        D_80327E30 = menuReadConfirmButtons();
        frameInitTarget();
        D_803276D4 = D_803276D0 + D_803276D8 * 0x2200;
        if (D_80327E30 == 0) {
            creditsScreenDrawFrame(D_80073570);
        }
        cmd = D_803276D4;
        dl = D_803276D0 + D_803276D8 * 0x2200;
        D_803276D4 = cmd + 1;
        gSPEndDisplayList(cmd);
        frameCallList0(dl);
        next = D_803276D8 + 1;
        mask = -(next < 3);
        D_803276D8 = next & mask;
        audioSlotsEnableAll();
        frameSubmitFramebuffer();
    }
    if (D_80327E40 != -1) {
        soundStopSlot(D_80327E40);
        D_80327E40 = -1;
    }
    gameMusicStop();
    cartWaitReady();
    D_80132EF0 = 0;
    if (D_80327D40 == 5) {
        D_80132EF0 = 1;
        D_80327B4C = 0x12;
        gameModeSet80137904(8);
        return 0xD;
    }
    if (D_80135770 != 0) {
        value80327E50Clear();
        return 0x13;
    }
    return 0xB;
}

#include "game/sys_80076000.h"
#include "span_1000/code_800abfd0.h"
s32 menuReadConfirmButtons(void) {
    s32 buttons;
    s32 result;
    buttons = menuRepeatUpdate(0, 0);
    result = 0;
    if (buttons & 0x40) {
        result = 1;
    }
    D_80327E31 = 0;
    if (buttons & 0x10) {
        D_80327E31 = 1;
    }
    return result;
}
