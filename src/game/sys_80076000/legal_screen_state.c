#include "game/legal_screen_state.h"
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

/**
 * Load the pictures of the legal screen and set the times of the part that begins. |
 */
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
        D_80327B68 = osGetTime() * 1000000ULL / D_80145DA0 + 0x6ACFC0ULL;
        D_80327B58 = osGetTime() * 1000000ULL / D_80145DA0 + 0x1E8480ULL;
        D_80327B70 = osGetTime() * 1000000ULL / D_80145DA0 + 0x4C4B40ULL;
        break;
    case 0x0:
        D_80327B80 = osGetTime() * 1000000ULL / D_80145DA0 + 0x4C4B40ULL;
        D_80327B50 = 1;
        break;
    case 0x4:
        D_80327B50 = 5;
        temp_ret_10 = osGetTime() * 1000000ULL / D_80145DA0;
        D_80327BB8 = 0;
        temp_ret_10 += 0xB71B00ULL;
        D_80327B98 = temp_ret_10;
        D_80327BA0 = osGetTime() * 1000000ULL / D_80145DA0;
        D_80327BA8 = osGetTime() * 1000000ULL / D_80145DA0 + 0x3D0900ULL;
        temp_ret_16 = osGetTime() * 1000000ULL / D_80145DA0;
        D_80327BBE = 0;
        D_80327BBD = 0;
        D_80327BBC = 0;
        temp_ret_16 += 0x7A1200ULL;
        D_80327BB0 = temp_ret_16;
        gameMusicStop();
        break;
    case 0x6:
        D_80327B50 = 7;
        D_80327BC0 = osGetTime() * 1000000ULL / D_80145DA0 + 0x4C4B40ULL;
        gameMusicStop();
        audioForwardCall80079C20(6);
        musicSetVolume((s32) (s16) (D_80125794 << 0xC));
        break;
    case 0x8:
        D_80327B50 = 9;
        temp_ret_20 = osGetTime() * 1000000ULL / D_80145DA0;
        D_auto_80327C08 = 0;
        temp_ret_20 += 0x895440ULL;
        D_80327BE8 = temp_ret_20;
        D_80327BF0 = osGetTime() * 1000000ULL / D_80145DA0;
        D_auto_80327BF8 = osGetTime() * 1000000ULL / D_80145DA0 + 0x2DC6C0ULL;
        temp_ret_26 = osGetTime() * 1000000ULL / D_80145DA0;
        (*(s8 *)((u8 *)(&D_80327C0C) + 2)) = 0;
        (*(s8 *)((u8 *)(&D_80327C0C) + 1)) = 0;
        (*(s8 *)((u8 *)(&D_80327C0C) + 0)) = 0;
        temp_ret_26 += 0x5B8D80ULL;
        D_auto_80327C00 = temp_ret_26;
        break;
    }
    D_80132EF0 = 1;
}

void legalScreenDrawState1(void) {
    u32 base;
    f32 scale;

    scale = 1.0f;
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

    scale = 1.0f;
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

    scale = 1.0f;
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

/**
 * Draw a legal page of three pictures that fade in one after another, with the text of the current one.
 */
void legalScreenDrawState5(void) {

    gDPSetRenderMode(D_803276D4++, 0x504240, 0);
    gDPSetTextureLUT(D_803276D4++, G_TT_RGBA16);
    gDPSetCombine(D_803276D4++, 0x119623, 0xFF2FFFFF);
    gDPSetPrimColor(D_803276D4++, 1, 1, 255, 255, 255, D_80327BBC);
    gDPLoadTLUT_pal256(D_803276D4++, SCREEN_PICTURE(4));
    gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(4) + 0x200), 2, 1, 0x54, 0x72, 0x20, 0x20, 0x22, 0x13, 0x54, 0x72, 0, 0, 1.0f, 1.0f);
    gDPSetPrimColor(D_803276D4++, 1, 1, 255, 255, 255, D_80327BBD);
    gDPLoadTLUT_pal256(D_803276D4++, SCREEN_PICTURE(5));
    gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(5) + 0x200), 2, 1, 0x54, 0x72, 0x20, 0x20, 0x76, 0x13, 0x54, 0x72, 0, 0, 1.0f, 1.0f);
    gDPSetPrimColor(D_803276D4++, 1, 1, 255, 255, 255, D_80327BBE);
    gDPLoadTLUT_pal256(D_803276D4++, SCREEN_PICTURE(6));
    gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(6) + 0x200), 2, 1, 0x54, 0x72, 0x20, 0x20, 0xCA, 0x13, 0x54, 0x72, 0, 0, 1.0f, 1.0f);
    gfxSetTextRenderState(&D_803276D4);
    textSetColor(0xC8, 0xC8, 0xC8, 0xFF);
    textSetPosition(0, 0x96);
    switch (D_80327BB8) {
    case 0:
        textDrawLinesCentered(&D_803276D4, &D_80133148, 3, 0xC, 0, 0x140);
        break;
    case 1:
        textDrawLinesCentered(&D_803276D4, &D_801331A8, 2, 0xC, 0, 0x140);
        break;
    case 2:
        textDrawLinesCentered(&D_803276D4, &D_801331D0, 3, 0xC, 0, 0x140);
        break;
    }
}

/** Draw the frame of the legal screen in state 7. */
void legalScreenDrawState7(void) {
    u32 base;
    f32 scale;

    scale = 1.0f;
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

/**
 * Draw the last legal page: one picture and its text.
 */
void legalScreenDrawState9(void) {

    gDPSetRenderMode(D_803276D4++, 0x504240, 0);
    gDPSetTextureLUT(D_803276D4++, G_TT_RGBA16);
    gDPSetCombine(D_803276D4++, 0x119623, 0xFF2FFFFF);
    gDPSetPrimColor(D_803276D4++, 1, 1, 255, 255, 255, 255);
    gDPLoadTLUT_pal256(D_803276D4++, SCREEN_PICTURE(8));
    gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(8) + 0x200), 2, 1, 0xFC, 0x72, 0x20, 0x20, 0x22, 0x13, 0xFC, 0x72, 0, 0, 1.0f, 1.0f);
    gfxSetTextRenderState(&D_803276D4);
    textSetColor(0xC8, 0xC8, 0xC8, 0xFF);
    textSetPosition(0, 0x96);
    switch (D_auto_80327C08) {
    case 0:
        textDrawLinesCentered(&D_803276D4, &D_80133394, 4, 0xC, 0, 0x140);
        break;
    case 1:
        textDrawLinesCentered(&D_803276D4, &D_80133418, 5, 0xC, 0, 0x140);
        break;
    }
}
