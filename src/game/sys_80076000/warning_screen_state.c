#include "game/warning_screen_state.h"
#include "include_asm.h"

#include <ultra64.h>
#include "game/sys_80076000.h"


void menuValuesReset800BD1F0(void) {
    D_80327C30 = 0xFF;
    D_80327D2C = 0;
}

#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "shared/bt_menu_render.h"
#include "game/menu_timing.h"
#include "game/cart_boot.h"

/**
 * Load the pictures of the warning screen and set the times of the part that begins. |
 */
void warningScreenUpdateState(void) {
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
            D_auto_80327C70 = osGetTime() * 1000000ULL / D_80145DA0 + 0x6ACFC0ULL;
            D_auto_80327C60 = osGetTime() * 1000000ULL / D_80145DA0 + 0x1E8480ULL;
            D_auto_80327C78 = osGetTime() * 1000000ULL / D_80145DA0 + 0x4C4B40ULL;
        }
    } else {
        D_80327C30 = 2;
        D_auto_80327C88 = osGetTime() * 1000000ULL / D_80145DA0 + 0xB71B00ULL;
        D_auto_80327C90 = osGetTime() * 1000000ULL / D_80145DA0;
        D_auto_80327C98 = osGetTime() * 1000000ULL / D_80145DA0 + 0x3D0900ULL;
        temp_ret_14 = osGetTime() * 1000000ULL / D_80145DA0;
        D_auto_80327CA8 = 0;
        D_auto_80327CAE = 0;
        D_auto_80327CAD = 0;
        temp_ret_14 += 0x7A1200ULL;
        D_auto_80327CA0 = temp_ret_14;
        D_auto_80327CAC = 0xFF;
        D_auto_80327CB0 = osGetTime() * 1000000ULL / D_80145DA0 + 0xF4240ULL;
        D_auto_80327CB8 = osGetTime() * 1000000ULL / D_80145DA0 + 0x6ACFC0ULL;
        gameMusicStop();
        audioForwardCall80079C20(0xD);
        musicSetVolume((s32) (s16) (D_80125794 << 0xC));
    }
    D_80132EF0 = 1;
}

/**
 * Draw a warning page of three pictures that fade in one after another, with the text of the current one.
 */
void warningScreenDrawState2(void) {

    gDPSetRenderMode(D_803276D4++, 0x504240, 0);
    gDPSetTextureLUT(D_803276D4++, G_TT_RGBA16);
    gDPSetCombine(D_803276D4++, 0x119623, 0xFF2FFFFF);
    gDPSetPrimColor(D_803276D4++, 1, 1, 255, 255, 255, D_auto_80327CAC);
    gDPLoadTLUT_pal256(D_803276D4++, SCREEN_PICTURE(2));
    gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(2) + 0x200), 2, 1, 0x54, 0x72, 0x20, 0x20, 0x22, 0x13, 0x54, 0x72, 0, 0, 1.0f, 1.0f);
    gDPSetPrimColor(D_803276D4++, 1, 1, 255, 255, 255, D_auto_80327CAD);
    gDPLoadTLUT_pal256(D_803276D4++, SCREEN_PICTURE(3));
    gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(3) + 0x200), 2, 1, 0x54, 0x72, 0x20, 0x20, 0x76, 0x13, 0x54, 0x72, 0, 0, 1.0f, 1.0f);
    gDPSetPrimColor(D_803276D4++, 1, 1, 255, 255, 255, D_auto_80327CAE);
    gDPLoadTLUT_pal256(D_803276D4++, SCREEN_PICTURE(4));
    gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(4) + 0x200), 2, 1, 0x54, 0x72, 0x20, 0x20, 0xCA, 0x13, 0x54, 0x72, 0, 0, 1.0f, 1.0f);
    gfxSetTextRenderState(&D_803276D4);
    textSetColor(0xC8, 0xC8, 0xC8, 0xFF);
    textSetPosition(0, 0x96);
    switch (D_auto_80327CA8) {
    case 0:
        textDrawLinesCentered(&D_803276D4, &D_80133620, 2, 0xC, 0, 0x140);
        break;
    case 1:
        textDrawLinesCentered(&D_803276D4, &D_auto_8013365C, 3, 0xC, 0, 0x140);
        break;
    case 2:
        textDrawLinesCentered(&D_803276D4, &D_801336A0, 3, 0xC, 0, 0x140);
        break;
    }
    gfxAppendFilledRect(&D_803276D4, 0, 0, 0x140, 0xF0, 0, 0, 0, (s32) D_auto_80327CAF);
    gfxAppendFilledRect(&D_803276D4, 0, 0, 0x140, 0xF0, 0, 0, 0, D_auto_80327CC0);
}

/**
 * Draw a warning page of three pictures that fade in one after another, with the text of the current one, under two
 * fades.
 */
void warningScreenDrawState3(void) {

    gDPSetRenderMode(D_803276D4++, 0x504240, 0);
    gDPSetTextureLUT(D_803276D4++, G_TT_RGBA16);
    gDPSetCombine(D_803276D4++, 0x119623, 0xFF2FFFFF);
    gDPSetPrimColor(D_803276D4++, 1, 1, 255, 255, 255, D_auto_80327C31);
    gDPLoadTLUT_pal256(D_803276D4++, SCREEN_PICTURE(5));
    gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(5) + 0x200), 2, 1, 0x54, 0x72, 0x20, 0x20, 0x22, 0x13, 0x54, 0x72, 0, 0, 1.0f, 1.0f);
    gDPSetPrimColor(D_803276D4++, 1, 1, 255, 255, 255, D_auto_80327C32);
    gDPLoadTLUT_pal256(D_803276D4++, SCREEN_PICTURE(6));
    gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(6) + 0x200), 2, 1, 0x54, 0x72, 0x20, 0x20, 0x76, 0x13, 0x54, 0x72, 0, 0, 1.0f, 1.0f);
    gDPSetPrimColor(D_803276D4++, 1, 1, 255, 255, 255, D_auto_80327C33);
    gDPLoadTLUT_pal256(D_803276D4++, SCREEN_PICTURE(7));
    gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(7) + 0x200), 2, 1, 0x54, 0x72, 0x20, 0x20, 0xCA, 0x13, 0x54, 0x72, 0, 0, 1.0f, 1.0f);
    gfxSetTextRenderState(&D_803276D4);
    textSetColor(0xC8, 0xC8, 0xC8, 0xFF);
    textSetPosition(0, 0x96);
    switch (D_auto_80327CE8) {
    case 0:
        textDrawLinesCentered(&D_803276D4, &D_801336F0, 5, 0xC, 0, 0x140);
        break;
    case 1:
        textDrawLinesCentered(&D_803276D4, &D_80133778, 3, 0xC, 0, 0x140);
        break;
    case 2:
        textDrawLinesCentered(&D_803276D4, &D_801337C8, 3, 0xC, 0, 0x140);
        break;
    }
    gfxAppendFilledRect(&D_803276D4, 0, 0, 0x140, 0xF0, 0, 0, 0, (s32) D_auto_80327CEC);
    gfxAppendFilledRect(&D_803276D4, 0, 0, 0x140, 0xF0, 0, 0, 0, D_auto_80327D00);
}

/**
 * Draw the last warning page: the picture and the text of the current part.
 */
void warningScreenDrawState4(void) {
    gDPSetRenderMode(D_803276D4++, 0x504240, 0);
    gDPSetTextureLUT(D_803276D4++, G_TT_RGBA16);
    gDPSetCombine(D_803276D4++, 0x119623, 0xFF2FFFFF);
    switch (D_auto_80327D28) {
    case 0:
        gDPSetPrimColor(D_803276D4++, 1, 1, 255, 255, 255, 255);
        gDPLoadTLUT_pal256(D_803276D4++, SCREEN_PICTURE(8));
        gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(8) + 0x200), 2, 1, 0xFC, 0x72, 0x20, 0x20, 0x22, 0x13, 0xFC, 0x72, 0, 0, 1.0f, 1.0f);
        gfxSetTextRenderState(&D_803276D4);
        textSetColor(0xC8, 0xC8, 0xC8, 0xFF);
        textSetPosition(0, 0x96);
        textDrawLinesCentered(&D_803276D4, &D_80133820, 5, 0xC, 0, 0x140);
        break;
    case 1:
        gDPSetPrimColor(D_803276D4++, 1, 1, 255, 255, 255, 255);
        gDPLoadTLUT_pal256(D_803276D4++, SCREEN_PICTURE(1));
        gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(1) + 0x200), 2, 1, 0xFC, 0x72, 0x20, 0x20, 0x22, 0x13, 0xFC, 0x72, 0, 0, 1.0f, 1.0f);
        gfxSetTextRenderState(&D_803276D4);
        textSetColor(0xC8, 0xC8, 0xC8, 0xFF);
        textSetPosition(0, 0x96);
        textDrawLinesCentered(&D_803276D4, &D_801338BC, 5, 0xC, 0, 0x140);
        break;
    case 2:
        gDPSetPrimColor(D_803276D4++, 1, 1, 255, 255, 255, 255);
        gDPLoadTLUT_pal256(D_803276D4++, SCREEN_PICTURE(9));
        gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(9) + 0x200), 2, 1, 0xFC, 0x72, 0x20, 0x20, 0x22, 0x13, 0xFC, 0x72, 0, 0, 1.0f, 1.0f);
        gfxSetTextRenderState(&D_803276D4);
        textSetColor(0xC8, 0xC8, 0xC8, 0xFF);
        textSetPosition(0, 0x96);
        textDrawLinesCentered(&D_803276D4, &D_80133964, 5, 0xC, 0, 0x140);
        break;
    }
}
