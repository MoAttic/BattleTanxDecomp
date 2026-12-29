#include "game/credits_screen_state.h"
#include "include_asm.h"

#include <ultra64.h>
#include "game/sys_80076000.h"


void menuValuesReset800C0880(void) {
    D_80327D40 = 0;
    D_80327E30 = 0;
}

#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "shared/bt_span_1000_code_800f29f0.h"
#include "game/menu_timing.h"
#include "game/cart_boot.h"
#include "shared/bt_menu_render.h"
#include "game/menu_transitions.h"

#ifdef NON_MATCHING
s32 soundStartWithVolumeC3EA4(s32, s16);

/**
 * Read a part of the cartridge into memory.
 * @param start where it begins
 * @param end where it ends
 * @param dst where it goes
 * @return its size
 */
static inline s32 loadRomSpan(u8 *start, u8 *end, u8 *dst) {
    s32 size = end - start;

    cartDmaRead(start, dst, size);
    return size;
}

void creditsScreenUpdateState(void) {
    s32 size;
    u8 *start, *end;
    u64 temp_ret_10;
    u64 temp_ret_12;
    u64 temp_ret_14;
    u64 temp_ret_2;
    u64 temp_ret_4;
    u64 temp_ret_6;
    u64 temp_ret_8;

    if ((u8) D_80327D40 >= 5U) {
        end = (u8 *)D_B0596EA0;
        start = (u8 *)&D_auto_B058AE00;
        size = end - start;
    } else {
        end = (u8 *)&D_auto_B058AE00;
        start = (u8 *)&D_auto_B056FDB0;
        size = end - start;
    }
    cartDmaRead(start, D_803DA800, size);
    arithDecompressBlock(size, D_803DA800, 0x3A980U, D_803275F4);
    fontInitTable(1U);
    D_80327E31 = 0;
    D_80327E30 = 0;
    switch (D_80327D40) {
    case 0:
        D_auto_80327D90 = 0;
        D_auto_80327D68 = 0xFF;
        D_auto_80327D78 = 0;
        D_auto_80327D80 = osGetTime() * 1000000ULL / D_80145DA0 + 0x6ACFC0ULL;
        D_auto_80327D70 = osGetTime() * 1000000ULL / D_80145DA0 + 0x1E8480ULL;
        D_auto_80327D88 = osGetTime() * 1000000ULL / D_80145DA0 + 0x4C4B40ULL;
        break;
    case 5:
        D_80327D40 = 6;
        D_auto_80327E10 = 0;
        D_auto_80327DF0 = osGetTime() * 1000000ULL / D_80145DA0 + 0xB71B00ULL;
        D_auto_80327DF8 = osGetTime() * 1000000ULL / D_80145DA0;
        D_auto_80327E00 = osGetTime() * 1000000ULL / D_80145DA0 + 0x3D0900ULL;
        temp_ret_14 = osGetTime() * 1000000ULL / D_80145DA0;
        D_auto_80327E16 = 0;
        D_auto_80327E15 = 0;
        temp_ret_14 += 0x7A1200ULL;
        D_auto_80327E08 = temp_ret_14;
        D_auto_80327E14 = 0xFF;
        D_auto_80327E19 = 1;
        D_auto_80327E18 = 1;
        D_auto_80327E17 = 1;
        D_80327E40 = soundStartWithVolumeC3EA4(0x2A, 0x7000);
        break;
    }
    D_80132EF0 = 1;
}
#else
INCLUDE_ASM("span_1000", creditsScreenUpdateState);
#endif

void creditsScreenDrawState1(void) {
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
    textDrawLinesCentered(&D_803276D4, &D_80133A00, 3, 0xC, 0, 0x140);
}

void creditsScreenDrawState2(void) {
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
    textDrawLinesCentered(&D_803276D4, &D_80133A50, 5, 0xC, 0, 0x140);
}

/**
 * Draw a credits page of three pictures that fade in one after another, with the text of the current one.
 */
void creditsScreenDrawState3(void) {

    gDPSetRenderMode(D_803276D4++, 0x504240, 0);
    gDPSetTextureLUT(D_803276D4++, G_TT_RGBA16);
    gDPSetCombine(D_803276D4++, 0x119623, 0xFF2FFFFF);
    gDPSetPrimColor(D_803276D4++, 1, 1, 255, 255, 255, D_auto_80327DCC);
    gDPLoadTLUT_pal256(D_803276D4++, SCREEN_PICTURE(3));
    gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(3) + 0x200), 2, 1, 0x54, 0x72, 0x20, 0x20, 0x22, 0x13, 0x54, 0x72, 0, 0, 1.0f, 1.0f);
    gDPSetPrimColor(D_803276D4++, 1, 1, 255, 255, 255, D_auto_80327DCD);
    gDPLoadTLUT_pal256(D_803276D4++, SCREEN_PICTURE(4));
    gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(4) + 0x200), 2, 1, 0x54, 0x72, 0x20, 0x20, 0x76, 0x13, 0x54, 0x72, 0, 0, 1.0f, 1.0f);
    gDPSetPrimColor(D_803276D4++, 1, 1, 255, 255, 255, D_auto_80327DCE);
    gDPLoadTLUT_pal256(D_803276D4++, SCREEN_PICTURE(5));
    gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(5) + 0x200), 2, 1, 0x54, 0x72, 0x20, 0x20, 0xCA, 0x13, 0x54, 0x72, 0, 0, 1.0f, 1.0f);
    gfxSetTextRenderState(&D_803276D4);
    textSetColor(0xC8, 0xC8, 0xC8, 0xFF);
    textSetPosition(0, 0x96);
    switch (D_auto_80327DC8) {
    case 0:
        textDrawLinesCentered(&D_803276D4, &D_80133AF4, 3, 0xC, 0, 0x140);
        break;
    case 1:
        textDrawLinesCentered(&D_803276D4, &D_auto_80133B58, 3, 0xC, 0, 0x140);
        break;
    case 2:
        textDrawLinesCentered(&D_803276D4, &D_80133BB0, 1, 0xC, 0, 0x140);
        break;
    }
}

/**
 * Draw a credits page where a second picture fades in over the first, with its text.
 */
void creditsScreenDrawState4(void) {

    gDPSetRenderMode(D_803276D4++, 0x504240, 0);
    gDPSetTextureLUT(D_803276D4++, G_TT_RGBA16);
    gDPSetCombine(D_803276D4++, 0x119623, 0xFF2FFFFF);
    gDPSetPrimColor(D_803276D4++, 1, 1, 255, 255, 255, 255);
    gDPLoadTLUT_pal256(D_803276D4++, SCREEN_PICTURE(6));
    gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(6) + 0x200), 2, 1, 0xFC, 0x72, 0x20, 0x20, 0x22, 0x13, 0xFC, 0x72, 0, 0, 1.0f, 1.0f);
    gDPSetPrimColor(D_803276D4++, 1, 1, 255, 255, 255, D_auto_80327DE9);
    gDPLoadTLUT_pal256(D_803276D4++, SCREEN_PICTURE(7));
    gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(7) + 0x200), 2, 1, 0xFC, 0x72, 0x20, 0x20, 0x22, 0x13, 0xFC, 0x72, 0, 0, 1.0f, 1.0f);
    gfxSetTextRenderState(&D_803276D4);
    textSetColor(0xC8, 0xC8, 0xC8, 0xFF);
    textSetPosition(0x28, 0x96);
    textDrawLinesCentered(&D_803276D4, &D_80133BCC, 3, 0xC, 0, 0x140);
}

/**
 * Draw a credits page of three pictures that fade in one after another, with the text of the current one.
 */
void creditsScreenDrawState6(void) {

    gDPSetRenderMode(D_803276D4++, 0x504240, 0);
    gDPSetTextureLUT(D_803276D4++, G_TT_RGBA16);
    gDPSetCombine(D_803276D4++, 0x119623, 0xFF2FFFFF);
    gDPSetPrimColor(D_803276D4++, 1, 1, 255, 255, 255, D_auto_80327E14);
    gDPLoadTLUT_pal256(D_803276D4++, SCREEN_PICTURE(2));
    gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(2) + 0x200), 2, 1, 0x54, 0x72, 0x20, 0x20, 0x22, 0x13, 0x54, 0x72, 0, 0, 1.0f, 1.0f);
    gDPSetPrimColor(D_803276D4++, 1, 1, 255, 255, 255, D_auto_80327E15);
    gDPLoadTLUT_pal256(D_803276D4++, SCREEN_PICTURE(3));
    gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(3) + 0x200), 2, 1, 0x54, 0x72, 0x20, 0x20, 0x76, 0x13, 0x54, 0x72, 0, 0, 1.0f, 1.0f);
    gDPSetPrimColor(D_803276D4++, 1, 1, 255, 255, 255, D_auto_80327E16);
    gDPLoadTLUT_pal256(D_803276D4++, SCREEN_PICTURE(4));
    gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(4) + 0x200), 2, 1, 0x54, 0x72, 0x20, 0x20, 0xCA, 0x13, 0x54, 0x72, 0, 0, 1.0f, 1.0f);
    gfxSetTextRenderState(&D_803276D4);
    textSetColor(0xC8, 0xC8, 0xC8, 0xFF);
    textSetPosition(0, 0x96);
    switch (D_auto_80327E10) {
    case 0:
        textDrawLinesCentered(&D_803276D4, &D_80133D2C, 3, 0xC, 0, 0x140);
        break;
    case 1:
        textDrawLinesCentered(&D_803276D4, &D_80133D7C, 2, 0xC, 0, 0x140);
        break;
    case 2:
        textDrawLinesCentered(&D_803276D4, &D_auto_80133DAC, 3, 0xC, 0, 0x140);
        break;
    }
}

/** Draw the frame of the credits screen in state 7. */
void creditsScreenDrawState7(void) {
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
    textDrawLinesCentered(&D_803276D4, &D_80133E14, 3, 0xC, 0, 0x140);
}
