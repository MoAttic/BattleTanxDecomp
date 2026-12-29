#include "include_asm.h"

#include <ultra64.h>
#include "game/sys_80076000.h"


void menuValuesReset800BD1F0(void) {
    D_80327C30 = 0xFF;
    D_80327D2C = 0;
}

#ifdef NON_MATCHING
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800e9538.h"
#include "shared/bt_menu_render.h"
#include "game/menu_timing.h"
#include "game/cart_boot.h"

s32 warningScreenUpdateState(void) {
    u32 temp_s0;
    u64 temp_ret_10;
    u64 temp_ret_12;
    u64 temp_ret_14;
    u64 temp_ret_16;
    u64 temp_ret_18;
    u64 temp_ret_2;
    u64 temp_ret_4;
    u64 temp_ret_6;
    u64 temp_ret_8;

    temp_s0 = (u32)&D_auto_B056FDB0 - (u32)&D_auto_B0554D00;
    cartDmaRead(&D_auto_B0554D00, D_803DA800, temp_s0);
    arithDecompressBlock(temp_s0, D_803DA800, 0x25800U, D_803275F4);
    fontInitTable(1U);
    D_80327D2D = 0;
    D_80327D2C = 0;
    if (D_80327C30 != 1) {
        if (D_80327C30 == 0xFF) {
            D_80327C30 = 0;
            D_auto_80327C80 = 0;
            D_auto_80327C58 = 0xFF;
            D_auto_80327C68 = 0;
            temp_ret_2 = osGetTime() * 1000000ULL / D_80145DA0;
            temp_ret_2 += 0x6ACFC0ULL;
            D_auto_80327C70 = temp_ret_2 >> 32;
            D_auto_80327C74 = (u32)temp_ret_2;
            temp_ret_4 = osGetTime() * 1000000ULL / D_80145DA0;
            temp_ret_4 += 0x1E8480ULL;
            D_auto_80327C60 = temp_ret_4 >> 32;
            D_auto_80327C64 = (u32)temp_ret_4;
            temp_ret_6 = osGetTime() * 1000000ULL / D_80145DA0;
            temp_ret_6 += 0x4C4B40ULL;
            D_auto_80327C78 = temp_ret_6 >> 32;
            D_auto_80327C7C = (u32)temp_ret_6;
        }
    } else {
        D_80327C30 = 2;
        temp_ret_8 = osGetTime() * 1000000ULL / D_80145DA0;
        temp_ret_8 += 0xB71B00ULL;
        D_auto_80327C88 = temp_ret_8 >> 32;
        D_auto_80327C8C = (u32)temp_ret_8;
        temp_ret_10 = osGetTime() * 1000000ULL / D_80145DA0;
        D_auto_80327C90 = (temp_ret_10 >> 32);
        D_auto_80327C94 = (u32) temp_ret_10;
        temp_ret_12 = osGetTime() * 1000000ULL / D_80145DA0;
        temp_ret_12 += 0x3D0900ULL;
        D_auto_80327C98 = temp_ret_12 >> 32;
        D_auto_80327C9C = (u32)temp_ret_12;
        temp_ret_14 = osGetTime() * 1000000ULL / D_80145DA0;
        D_auto_80327CA8 = 0;
        D_auto_80327CAE = 0;
        D_auto_80327CAD = 0;
        temp_ret_14 += 0x7A1200ULL;
        D_auto_80327CA0 = temp_ret_14 >> 32;
        D_auto_80327CA4 = (u32)temp_ret_14;
        D_auto_80327CAC = 0xFF;
        temp_ret_16 = osGetTime() * 1000000ULL / D_80145DA0;
        temp_ret_16 += 0xF4240ULL;
        D_auto_80327CB0 = temp_ret_16 >> 32;
        D_auto_80327CB4 = (u32)temp_ret_16;
        temp_ret_18 = osGetTime() * 1000000ULL / D_80145DA0;
        temp_ret_18 += 0x6ACFC0ULL;
        D_auto_80327CB8 = temp_ret_18 >> 32;
        D_auto_80327CBC = (u32)temp_ret_18;
        gameMusicStop();
        audioForwardCall80079C20(0xD);
        musicSetVolume((s32) (s16) (D_80125794 << 0xC));
    }
    D_80132EF0 = 1;
    return 1;
}

void warningScreenDrawState2(void) {
    s32 *var_a1;
    s32 var_a2;
    f32 temp_f20;
    Gfx *temp_v0;
    Gfx *temp_v0_2;
    Gfx *temp_v0_3;

    temp_v0 = D_803276D4;
    temp_f20 = D_8007347C;
    temp_v0[1].words.w0 = 0xBA000E02;
    temp_v0[1].words.w1 = 0x8000;
    temp_v0[0].words.w0 = 0xB900031D;
    temp_v0[0].words.w1 = 0x504240;
    temp_v0[2].words.w0 = 0xFC119623;
    temp_v0[2].words.w1 = 0xFF2FFFFF;
    temp_v0[3].words.w0 = 0xFA000101;
    temp_v0[3].words.w1 = (s32) (D_auto_80327CAC | ~0xFF);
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
    temp_v0_2[0].words.w1 = (s32) (D_auto_80327CAD | ~0xFF);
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
    temp_v0_3[0].words.w1 = (s32) (D_auto_80327CAE | ~0xFF);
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
    switch (D_auto_80327CA8) {
    case 0:
        var_a1 = &D_80133620;
        var_a2 = 2;
block_12:
        textDrawLinesCentered(&D_803276D4, var_a1, var_a2, 0xC, 0, 0x140);
        break;
    case 1:
        var_a1 = &D_auto_8013365C;
block_11:
        var_a2 = 3;
        goto block_12;
    case 2:
        var_a1 = &D_801336A0;
        goto block_11;
    }
    gfxAppendFilledRect(&D_803276D4, 0, 0, 0x140, 0xF0, 0, 0, 0, (s32) D_auto_80327CAF);
    gfxAppendFilledRect(&D_803276D4, 0, 0, 0x140, 0xF0, 0, 0, 0, D_auto_80327CC0);
}

void warningScreenDrawState3(void) {
    s32 *var_a1;
    s32 var_a2;
    f32 temp_f20;
    Gfx *temp_v0;
    Gfx *temp_v0_2;
    Gfx *temp_v0_3;

    temp_v0 = D_803276D4;
    temp_f20 = D_80073480;
    temp_v0[1].words.w0 = 0xBA000E02;
    temp_v0[1].words.w1 = 0x8000;
    temp_v0[0].words.w0 = 0xB900031D;
    temp_v0[0].words.w1 = 0x504240;
    temp_v0[2].words.w0 = 0xFC119623;
    temp_v0[2].words.w1 = 0xFF2FFFFF;
    temp_v0[3].words.w0 = 0xFA000101;
    temp_v0[3].words.w1 = (s32) ((*(u8 *)((u8 *)(&D_80327C30) + 1)) | ~0xFF);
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
    temp_v0[4].words.w1 = (u32) ((*(s32 *)((u8 *)(D_803275F4) + 0x14)) + D_803275F4);
    temp_v0[9].words.w1 = 0;
    gfxDrawTextureTileScaled(&D_803276D4, (*(s32 *)((u8 *)(D_803275F4) + 0x14)) + D_803275F4 + 0x200, 2, 1, 0x54, 0x72, 0x20, 0x20, 0x22, 0x13, 0x54, 0x72, 0, 0, temp_f20, temp_f20);
    temp_v0_2 = D_803276D4;
    temp_v0_2[0].words.w0 = 0xFA000101;
    temp_v0_2[0].words.w1 = (s32) ((*(u8 *)((u8 *)(&D_80327C30) + 2)) | ~0xFF);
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
    temp_v0_2[1].words.w1 = (u32) ((*(s32 *)((u8 *)(D_803275F4) + 0x18)) + D_803275F4);
    D_803276D4 = temp_v0_2 + 7;
    gfxDrawTextureTileScaled(&D_803276D4, (*(s32 *)((u8 *)(D_803275F4) + 0x18)) + D_803275F4 + 0x200, 2, 1, 0x54, 0x72, 0x20, 0x20, 0x76, 0x13, 0x54, 0x72, 0, 0, temp_f20, temp_f20);
    temp_v0_3 = D_803276D4;
    temp_v0_3[0].words.w0 = 0xFA000101;
    temp_v0_3[0].words.w1 = (s32) ((*(u8 *)((u8 *)(&D_80327C30) + 3)) | ~0xFF);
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
    temp_v0_3[1].words.w1 = (u32) ((*(s32 *)((u8 *)(D_803275F4) + 0x1C)) + D_803275F4);
    D_803276D4 = temp_v0_3 + 7;
    gfxDrawTextureTileScaled(&D_803276D4, (*(s32 *)((u8 *)(D_803275F4) + 0x1C)) + D_803275F4 + 0x200, 2, 1, 0x54, 0x72, 0x20, 0x20, 0xCA, 0x13, 0x54, 0x72, 0, 0, temp_f20, temp_f20);
    gfxSetTextRenderState(&D_803276D4);
    textSetColor(0xC8, 0xC8, 0xC8, 0xFF);
    textSetPosition(0, 0x96);
    switch (D_auto_80327CE8) {
    case 0:
        var_a1 = &D_801336F0;
        var_a2 = 5;
block_12:
        textDrawLinesCentered(&D_803276D4, var_a1, var_a2, 0xC, 0, 0x140);
        break;
    case 1:
        var_a1 = &D_80133778;
block_11:
        var_a2 = 3;
        goto block_12;
    case 2:
        var_a1 = &D_801337C8;
        goto block_11;
    }
    gfxAppendFilledRect(&D_803276D4, 0, 0, 0x140, 0xF0, 0, 0, 0, (s32) D_auto_80327CEC);
    gfxAppendFilledRect(&D_803276D4, 0, 0, 0x140, 0xF0, 0, 0, 0, D_auto_80327D00);
}

void warningScreenDrawState4(void) {
    s32 *var_a1;
    Gfx *temp_t0;

    temp_t0 = D_803276D4;
    D_803276D4 = temp_t0 + 2;
    temp_t0[1].words.w1 = 0x8000;
    D_803276D4 = temp_t0 + 3;
    temp_t0[0].words.w0 = 0xB900031D;
    temp_t0[0].words.w1 = 0x504240;
    temp_t0[1].words.w0 = 0xBA000E02;
    temp_t0[2].words.w0 = 0xFC119623;
    temp_t0[2].words.w1 = 0xFF2FFFFF;
    switch (D_auto_80327D28) {
    case 0:
        temp_t0[3].words.w0 = 0xFA000101;
        temp_t0[3].words.w1 = -1;
        temp_t0[4].words.w0 = 0xFD100000;
        temp_t0[5].words.w0 = 0xE8000000;
        temp_t0[6].words.w1 = 0x07000000;
        temp_t0[7].words.w0 = 0xE6000000;
        temp_t0[8].words.w0 = 0xF0000000;
        temp_t0[8].words.w1 = 0x073FC000;
        temp_t0[9].words.w0 = 0xE7000000;
        D_803276D4 = temp_t0 + 10;
        temp_t0[5].words.w1 = 0;
        temp_t0[6].words.w0 = 0xF5000100;
        temp_t0[7].words.w1 = 0;
        temp_t0[9].words.w1 = 0;
        temp_t0[4].words.w1 = (u32) ((*(s32 *)((u8 *)(D_803275F4) + 0x20)) + D_803275F4);
        gfxDrawTextureTileScaled(&D_803276D4, (*(s32 *)((u8 *)(D_803275F4) + 0x20)) + D_803275F4 + 0x200, 2, 1, 0xFC, 0x72, 0x20, 0x20, 0x22, 0x13, 0xFC, 0x72, 0, 0, D_80073484, D_80073484);
        gfxSetTextRenderState(&D_803276D4);
        textSetColor(0xC8, 0xC8, 0xC8, 0xFF);
        textSetPosition(0, 0x96);
        var_a1 = &D_80133820;
block_11:
        textDrawLinesCentered(&D_803276D4, var_a1, 5, 0xC, 0, 0x140);
        return;
    case 1:
        temp_t0[3].words.w0 = 0xFA000101;
        temp_t0[3].words.w1 = -1;
        temp_t0[4].words.w0 = 0xFD100000;
        temp_t0[5].words.w0 = 0xE8000000;
        temp_t0[6].words.w1 = 0x07000000;
        temp_t0[7].words.w0 = 0xE6000000;
        temp_t0[8].words.w0 = 0xF0000000;
        temp_t0[8].words.w1 = 0x073FC000;
        temp_t0[9].words.w0 = 0xE7000000;
        D_803276D4 = temp_t0 + 10;
        temp_t0[5].words.w1 = 0;
        temp_t0[6].words.w0 = 0xF5000100;
        temp_t0[7].words.w1 = 0;
        temp_t0[9].words.w1 = 0;
        temp_t0[4].words.w1 = (u32) ((*(s32 *)((u8 *)(D_803275F4) + 4)) + D_803275F4);
        gfxDrawTextureTileScaled(&D_803276D4, (*(s32 *)((u8 *)(D_803275F4) + 4)) + D_803275F4 + 0x200, 2, 1, 0xFC, 0x72, 0x20, 0x20, 0x22, 0x13, 0xFC, 0x72, 0, 0, D_auto_80073488, D_auto_80073488);
        gfxSetTextRenderState(&D_803276D4);
        textSetColor(0xC8, 0xC8, 0xC8, 0xFF);
        textSetPosition(0, 0x96);
        var_a1 = &D_801338BC;
        goto block_11;
    case 2:
        temp_t0[3].words.w0 = 0xFA000101;
        temp_t0[3].words.w1 = -1;
        temp_t0[4].words.w0 = 0xFD100000;
        temp_t0[5].words.w0 = 0xE8000000;
        temp_t0[6].words.w1 = 0x07000000;
        temp_t0[7].words.w0 = 0xE6000000;
        temp_t0[8].words.w0 = 0xF0000000;
        temp_t0[8].words.w1 = 0x073FC000;
        temp_t0[9].words.w0 = 0xE7000000;
        D_803276D4 = temp_t0 + 10;
        temp_t0[5].words.w1 = 0;
        temp_t0[6].words.w0 = 0xF5000100;
        temp_t0[7].words.w1 = 0;
        temp_t0[9].words.w1 = 0;
        temp_t0[4].words.w1 = (u32) ((*(s32 *)((u8 *)(D_803275F4) + 0x24)) + D_803275F4);
        gfxDrawTextureTileScaled(&D_803276D4, (*(s32 *)((u8 *)(D_803275F4) + 0x24)) + D_803275F4 + 0x200, 2, 1, 0xFC, 0x72, 0x20, 0x20, 0x22, 0x13, 0xFC, 0x72, 0, 0, D_auto_8007348C, D_auto_8007348C);
        gfxSetTextRenderState(&D_803276D4);
        textSetColor(0xC8, 0xC8, 0xC8, 0xFF);
        textSetPosition(0, 0x96);
        var_a1 = &D_80133964;
        goto block_11;
    }
}

s32 soundPlayAtVolumeB(s32, s32);
#include "game/menu_transitions.h"

void warningScreenDrawFrame(f32 unused) {
    Gfx *temp_v0;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 var_f2;
    f32 var_f2_2;
    f32 var_f2_3;
    f32 var_f2_4;
    f32 var_f2_5;
    f32 var_f2_6;
    s32 var_v1;
    s32 var_v1_2;
    s32 var_v1_3;
    u32 temp_s0;
    u32 temp_s0_2;
    u32 temp_s0_3;
    u32 temp_s0_4;
    u32 temp_s0_5;
    u32 temp_s0_6;
    u32 temp_s1;
    u32 temp_s1_2;
    u32 temp_s1_3;
    u32 temp_s1_4;
    u32 temp_s1_5;
    u32 temp_s1_6;
    u32 temp_s3;
    u64 temp_ret_10;
    u64 temp_ret_12;
    u64 temp_ret_14;
    u64 temp_ret_16;
    u64 temp_ret_18;
    u64 temp_ret_20;
    u64 temp_ret_22;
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
    switch ((*(u8 *)((u8 *)(&D_80327C30) + 0))) {
    case 0:
        if (((u32) D_auto_80327C60 < temp_s2) || ((temp_s2 == D_auto_80327C60) && ((u32) D_auto_80327C64 < temp_s3))) {
            D_auto_80327C58 = 0xFF;
        } else {
            temp_s1 = D_auto_80327C64 - temp_s3;
            temp_s0 = (D_auto_80327C60 - temp_s2) - ((u32) D_auto_80327C64 < temp_s3);
            D_auto_80327D30 = temp_s0;
            D_auto_80327D34 = temp_s1;
            var_f2 = (f32)(((u64)temp_s0 << 32) | temp_s1);
            temp_f2 = (D_auto_80073494 - (var_f2 / D_80073490)) * D_auto_80073498;
            if (D_auto_8007349C <= temp_f2) {
                var_v1 = (s32) (temp_f2 - D_auto_8007349C) | 0x80000000;
            } else {
                var_v1 = (s32) temp_f2;
            }
            D_auto_80327C58 = (u8) var_v1;
        }
        if (((u32) D_auto_80327C78 < temp_s2) || ((temp_s2 == D_auto_80327C78) && ((u32) D_auto_80327C7C < temp_s3))) {
            temp_s1_2 = temp_s3 - D_auto_80327C7C;
            temp_s0_2 = (temp_s2 - D_auto_80327C78) - (temp_s3 < (u32) D_auto_80327C7C);
            D_auto_80327D30 = temp_s0_2;
            D_auto_80327D34 = temp_s1_2;
            var_f2_2 = (f32)(((u64)temp_s0_2 << 32) | temp_s1_2);
            D_auto_80327C80 = (s32) ((var_f2_2 / D_auto_800734A0) * D_auto_800734A4);
        }
        if ((u32) D_auto_80327C70 >= temp_s2) {
            if ((temp_s2 != D_auto_80327C70) || ((u32) D_auto_80327C74 >= temp_s3)) {
                if ((u8) D_80327D2D != 0) {
                    goto block_33;
                }
                gfxSetTextRenderState((Gfx **) &D_803276D4);
                textSetColor(0xC8, 0xC8, 0xC8, (s32) D_auto_80327C58);
                textSetPosition(0, 0x46);
                textDrawStringCentered(&D_803276D4, &D_80073470, 0, 0x140);
                gfxAppendFilledRect(&D_803276D4, 0, 0, 0x140, 0xF0, 0, 0, 0, D_auto_80327C80);
                return;
            }
            goto block_34;
        }
block_33:
block_34:
        D_80327D2C = 1;
        (*(u8 *)((u8 *)(&D_80327C30) + 0)) = 1;
        D_80327C35 = 1;
        D_80327C34 = 0;
        D_80327C54 = 0x4C4B40;
        gameMusicStop();
        audioForwardCall80079C20(6);
        musicSetVolume((s32) (s16) (D_80125794 << 0xC));
        return;
    case 2:
        if ((u32) D_auto_80327C88 >= temp_s2) {
            if ((temp_s2 != D_auto_80327C88) || ((u32) D_auto_80327C8C >= temp_s3)) {
                if ((u8) D_80327D2D != 0) {
                    goto block_40;
                }
                if (((u32) D_auto_80327C98 < temp_s2) || ((temp_s2 == D_auto_80327C98) && ((u32) D_auto_80327C9C < temp_s3))) {
                    D_auto_80327CA8 = 1;
                    D_auto_80327CAD = 0xFF;
                }
                if (((u32) D_auto_80327CA0 < temp_s2) || ((temp_s2 == D_auto_80327CA0) && ((u32) D_auto_80327CA4 < temp_s3))) {
                    D_auto_80327CA8 = 2;
                    D_auto_80327CAE = 0xFF;
                }
                if (((u32) D_auto_80327CB0 < temp_s2) || ((temp_s2 == D_auto_80327CB0) && ((u32) D_auto_80327CB4 < temp_s3))) {
                    D_auto_80327CAF = 0;
                } else {
                    temp_s1_3 = D_auto_80327CB4 - temp_s3;
                    temp_s0_3 = (D_auto_80327CB0 - temp_s2) - ((u32) D_auto_80327CB4 < temp_s3);
                    D_auto_80327D30 = temp_s0_3;
                    D_auto_80327D34 = temp_s1_3;
                    var_f2_3 = (f32)(((u64)temp_s0_3 << 32) | temp_s1_3);
                    temp_f2_2 = (var_f2_3 / D_auto_800734A8) * D_auto_800734AC;
                    if (D_auto_800734B0 <= temp_f2_2) {
                        var_v1_2 = (s32) (temp_f2_2 - D_auto_800734B0) | 0x80000000;
                    } else {
                        var_v1_2 = (s32) temp_f2_2;
                    }
                    D_auto_80327CAF = (u8) var_v1_2;
                }
                if (((u32) D_auto_80327CB8 < temp_s2) || ((temp_s2 == D_auto_80327CB8) && ((u32) D_auto_80327CBC < temp_s3))) {
                    temp_s1_4 = temp_s3 - D_auto_80327CBC;
                    temp_s0_4 = (temp_s2 - D_auto_80327CB8) - (temp_s3 < (u32) D_auto_80327CBC);
                    D_auto_80327D30 = temp_s0_4;
                    D_auto_80327D34 = temp_s1_4;
                    var_f2_4 = (f32)(((u64)temp_s0_4 << 32) | temp_s1_4);
                    D_auto_80327CC0 = (s32) ((var_f2_4 / D_auto_800734B4) * D_auto_800734B8);
                }
                warningScreenDrawState2();
                return;
            }
            goto block_41;
        }
block_40:
block_41:
        (*(u8 *)((u8 *)(&D_80327C30) + 0)) = 3;
        temp_ret_4 = osGetTime() * 1000000ULL / D_80145DA0;
        temp_ret_4 += 0xB71B00;
        D_auto_80327CC8 = (u32)(temp_ret_4 >> 32);
        D_auto_80327CCC = (u32)temp_ret_4;
        temp_ret_6 = osGetTime() * 1000000ULL / D_80145DA0;
        D_auto_80327CD0 = (u32)(temp_ret_6 >> 32);
        D_auto_80327CD4 = (u32) temp_ret_6;
        temp_ret_8 = osGetTime() * 1000000ULL / D_80145DA0;
        temp_ret_8 += 0x3D0900;
        D_auto_80327CD8 = (u32)(temp_ret_8 >> 32);
        D_auto_80327CDC = (u32)temp_ret_8;
        D_auto_80327CE8 = 0;
        (*(s8 *)((u8 *)(&D_80327C30) + 3)) = 0;
        (*(u8 *)((u8 *)(&D_80327C30) + 2)) = 0U;
        temp_ret_10 = osGetTime() * 1000000ULL / D_80145DA0;
        temp_ret_10 += 0x7A1200;
        D_auto_80327CE0 = (u32)(temp_ret_10 >> 32);
        D_auto_80327CE4 = (u32)temp_ret_10;
        (*(s8 *)((u8 *)(&D_80327C30) + 1)) = 0xFF;
        temp_ret_12 = osGetTime() * 1000000ULL / D_80145DA0;
        temp_ret_12 += 0xF4240;
        D_auto_80327CF0 = (u32)(temp_ret_12 >> 32);
        D_auto_80327CF4 = (u32)temp_ret_12;
        D_auto_80327CEC = 0;
        D_auto_80327D00 = 0;
        temp_ret_14 = osGetTime() * 1000000ULL / D_80145DA0;
        temp_ret_14 += 0x989680;
        D_auto_80327CF8 = (u32)(temp_ret_14 >> 32);
        D_auto_80327CFC = (u32)temp_ret_14;
        return;
    case 3:
        if ((u32) D_auto_80327CC8 >= temp_s2) {
            if ((temp_s2 != D_auto_80327CC8) || ((u32) D_auto_80327CCC >= temp_s3)) {
                if ((u8) D_80327D2D != 0) {
                    goto block_75;
                }
                if (((u32) D_auto_80327CD8 < temp_s2) || ((temp_s2 == D_auto_80327CD8) && ((u32) D_auto_80327CDC < temp_s3))) {
                    if ((*(u8 *)((u8 *)(&D_80327C30) + 2)) == 0) {
                        D_auto_80327D38 = soundPlayAtVolumeB(0x2A, 0x7000);
                    }
                    D_auto_80327CE8 = 1;
                    (*(u8 *)((u8 *)(&D_80327C30) + 2)) = 0xFFU;
                }
                if (((u32) D_auto_80327CE0 < temp_s2) || ((temp_s2 == D_auto_80327CE0) && ((u32) D_auto_80327CE4 < temp_s3))) {
                    D_auto_80327CE8 = 2;
                    (*(s8 *)((u8 *)(&D_80327C30) + 3)) = 0xFF;
                }
                if (((u32) D_auto_80327CF0 < temp_s2) || ((temp_s2 == D_auto_80327CF0) && ((u32) D_auto_80327CF4 < temp_s3))) {
                    D_auto_80327CEC = 0;
                } else {
                    temp_s1_5 = D_auto_80327CF4 - temp_s3;
                    temp_s0_5 = (D_auto_80327CF0 - temp_s2) - ((u32) D_auto_80327CF4 < temp_s3);
                    D_auto_80327D30 = temp_s0_5;
                    D_auto_80327D34 = temp_s1_5;
                    var_f2_5 = (f32)(((u64)temp_s0_5 << 32) | temp_s1_5);
                    temp_f2_3 = (var_f2_5 / D_auto_800734BC) * D_auto_800734C0;
                    if (D_auto_800734C4 <= temp_f2_3) {
                        var_v1_3 = (s32) (temp_f2_3 - D_auto_800734C4) | 0x80000000;
                    } else {
                        var_v1_3 = (s32) temp_f2_3;
                    }
                    D_auto_80327CEC = (u8) var_v1_3;
                }
                if (((u32) D_auto_80327CF8 < temp_s2) || ((temp_s2 == D_auto_80327CF8) && ((u32) D_auto_80327CFC < temp_s3))) {
                    temp_s1_6 = temp_s3 - D_auto_80327CFC;
                    temp_s0_6 = (temp_s2 - D_auto_80327CF8) - (temp_s3 < (u32) D_auto_80327CFC);
                    D_auto_80327D30 = temp_s0_6;
                    D_auto_80327D34 = temp_s1_6;
                    var_f2_6 = (f32)(((u64)temp_s0_6 << 32) | temp_s1_6);
                    D_auto_80327D00 = (s32) ((var_f2_6 / D_auto_800734C8) * D_auto_800734CC);
                }
                warningScreenDrawState3();
                return;
            }
            goto block_76;
        }
block_75:
block_76:
        (*(u8 *)((u8 *)(&D_80327C30) + 0)) = 4;
        temp_ret_16 = osGetTime() * 1000000ULL / D_80145DA0;
        temp_ret_16 += 0xE4E1C0;
        D_auto_80327D08 = (u32)(temp_ret_16 >> 32);
        D_auto_80327D0C = (u32)temp_ret_16;
        temp_ret_18 = osGetTime() * 1000000ULL / D_80145DA0;
        temp_ret_18 += 0x4C4B40;
        D_auto_80327D10 = (u32)(temp_ret_18 >> 32);
        D_auto_80327D14 = (u32)temp_ret_18;
        temp_ret_20 = osGetTime() * 1000000ULL / D_80145DA0;
        temp_ret_20 += 0x4C4B40;
        D_auto_80327D18 = (u32)(temp_ret_20 >> 32);
        D_auto_80327D1C = (u32)temp_ret_20;
        D_auto_80327D28 = 0;
        temp_ret_22 = osGetTime() * 1000000ULL / D_80145DA0;
        temp_ret_22 += 0x4C4B40;
        D_auto_80327D20 = (u32)(temp_ret_22 >> 32);
        D_auto_80327D24 = (u32)temp_ret_22;
        gameMusicStop();
        audioForwardCall80079C20(0);
        musicSetVolume((s32) (s16) (D_80125794 << 0xC));
        if (D_auto_80327D38 != -1) {
            soundStopSlot(D_auto_80327D38);
            D_auto_80327D38 = -1;
            return;
        }
        return;
    case 4:
        if ((u32) D_auto_80327D08 >= temp_s2) {
            if ((temp_s2 != D_auto_80327D08) || ((u32) D_auto_80327D0C >= temp_s3)) {
                if ((u8) D_80327D2D != 0) {
                    goto block_113;
                }
                if (((u32) D_auto_80327D18 < temp_s2) || ((temp_s2 == D_auto_80327D18) && ((u32) D_auto_80327D1C < temp_s3))) {
                    D_auto_80327D28 = 1;
                }
                if (((u32) D_auto_80327D20 < temp_s2) || ((temp_s2 == D_auto_80327D20) && ((u32) D_auto_80327D24 < temp_s3))) {
                    D_auto_80327D28 = 2;
                }
                warningScreenDrawState4();
            } else {
                goto block_114;
            }
        } else {
block_113:
block_114:
            D_80327D2C = 1;
            return;
        }
        break;
    }
}
#else
INCLUDE_ASM("span_1000", warningScreenUpdateState);
INCLUDE_ASM("span_1000", warningScreenDrawState2);
INCLUDE_ASM("span_1000", warningScreenDrawState3);
INCLUDE_ASM("span_1000", warningScreenDrawState4);
INCLUDE_ASM("span_1000", warningScreenDrawFrame);
#endif
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "shared/bt_menu_render.h"

s32 warningScreenRun(void)
{
    Gfx *dl;
    Gfx *cmd;
    s32 next;
    s32 mask;

    warningScreenUpdateState();
    while (D_80327D2C == 0) {
        flag802E17D0Set();
        flag802E17D0WaitClear();
        D_80327D2C = inputReadHoldFlagsB();
        frameInitTarget();
        D_803276D4 = D_803276D0 + D_803276D8 * 0x2200;
        if (D_80327D2C == 0) {
            warningScreenDrawFrame(D_800734D0);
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
    if (D_auto_80327D38 != -1) {
        soundStopSlot(D_auto_80327D38);
        D_auto_80327D38 = -1;
    }
    gameMusicStop();
    cartWaitReady();
    D_80132EF0 = 0;
    if (D_80327C30 == 1) {
        D_80132EF0 = 1;
        D_80327B4C = 0x11;
        gameModeSet80137904(7);
        return 0xD;
    }
    if (D_80135770 != 0) {
        menuValuesReset800C0880();
        return 0x12;
    }
    return 0xB;
}
