#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800abfd0.h"
#include "shared/bt_menu_render.h"
#include "shared/bt_span_1000_code_800abfd0.h"
#include "include_asm.h"
#include <PR/abi.h>
#include <ultra64.h>
#include "shared/bt_common_types_d507c48987bb.h"
#include "shared/bt_gfx.h"
#include "shared/bt_span_1000_code_800a9fc4.h"
#include "span_1000/code_800aa098.h"
#include "shared/bt_span_1000_code_800f29f0.h"
#include "game/cart_boot.h"

              /* size 0x0 */


/**
 * Draw the title of the first part, under one fade.
 */
static inline void introScreenDrawFallTitle(void) {
    gfxSetTextRenderState(&D_803276D4);
    textSetColor(0xC8, 0xC8, 0xC8, D_803276E1);
    textSetPosition(0, 0x46);
    textDrawStringCentered(&D_803276D4, "\"THE FALL\"", 0, 0x140);
    gfxAppendFilledRect(&D_803276D4, 0, 0, 0x140, 0xF0, 0, 0, 0, D_80327708);
}

/**
 * Draw the title of the second part, under one fade.
 */
static inline void introScreenDrawAftermathTitle(void) {
    gfxSetTextRenderState(&D_803276D4);
    textSetColor(0xC8, 0xC8, 0xC8, D_803276E1);
    textSetPosition(0, 0x46);
    textDrawStringCentered(&D_803276D4, "\"AFTERMATH\"", 0, 0x140);
    gfxAppendFilledRect(&D_803276D4, 0, 0, 0x140, 0xF0, 0, 0, 0, D_80327708);
}

void value803276E0Clear(void) {
    D_803276E0 = 0;
}


/* Read the pictures of a scene from the cartridge and unpack them. */
#define MENU_LOAD_SCENE(start, end, capacity) \
    size = (u32)(end) - (u32)(start); \
    cartDmaRead(start, D_auto_80327604, size); \
    arithDecompressBlock(size, D_auto_80327604, capacity, D_803275F4)

/* The time in millionths of a second. */
#define TIME_TO_USEC(time) ((time) * 1000000ULL / D_80145DA0)

static inline u64 menuTimeUsec(void) {
    return TIME_TO_USEC(osGetTime());
}

static inline void menuStartMusic(s32 music) {
    gameMusicStop();
    audioForwardCall80079C20(music);
    musicSetVolume((s16)((u32)D_80125794 << 12));
}

/**
 * Get the current part of the intro ready: load its pictures, set the times of its fades and start its music.
 */
void introScreenUpdateState(void) {
    u64 scaled;
    u32 size;

    D_80327B44 = 0;
    switch (D_803276E0) {
    case 0: MENU_LOAD_SCENE(&D_auto_B04B4B00, &D_auto_B04C1930, 240000); break;
    case 4: MENU_LOAD_SCENE(&D_auto_B04C1930, &D_auto_B04E46E0, 240000); break;
    case 9: MENU_LOAD_SCENE(&D_auto_B04E46E0, &D_auto_B050D930, 300000); break;
    case 14: MENU_LOAD_SCENE(&D_auto_B050D930, &D_auto_B0533870, 240000); break;
    }
    fontInitTable(1);
    D_80327B20 = D_80327B21 = 0;
    switch (D_803276E0) {
    case 0:
        gameMusicStop();
        D_80327708 = 0;
        D_803276E1 = 0xFF;
        D_803276F0 = 0;
        D_803276F8 = menuTimeUsec() + 7000000;
        D_803276E8 = menuTimeUsec() + 2000000;
        D_80327700 = menuTimeUsec() + 5000000;
        return;
    case 4:
        D_803276E0 = 5;
        D_8032780C = 0;
        D_803277E0 = menuTimeUsec() + 12000000;
        D_803277E8 = menuTimeUsec();
        D_803277F0 = menuTimeUsec() + 4000000;
        D_803277F8 = menuTimeUsec() + 8000000;
        scaled = osGetTime() * 1000000ULL;
        D_80327808 = D_80327809 = D_8032780A = D_8032780B = 0;
        D_80327800 = scaled / D_80145DA0 + 9000000;
        D_80327810 = stringLength((u8 *)&D_80132634);
        D_80327814 = stringLength((u8 *)&D_80132660);
        D_80327818 = stringLength((u8 *)&D_8013269C);
        D_80327B30 = 0;
        if (D_80327B34 != -1) {
            soundStopSlot(D_80327B34);
        }
        D_80327B38 = soundStartWithVolumeB9C34(40, 0x7000);
        D_80327B34 = soundStartWithVolumeB9C34(36, 0x7000);
        return;
    case 9:
        D_803276E0 = 10;
        D_803278E8 = menuTimeUsec();
        D_803278E0 = menuTimeUsec() + 9000000;
        D_80327900 = menuTimeUsec();
        D_80327908 = menuTimeUsec() + 3000000;
        D_80327910 = menuTimeUsec() + 6000000;
        scaled = osGetTime() * 1000000ULL;
        D_80327922 = D_80327921 = D_80327920 = 0;
        D_803278F0 = 0;
        D_80327918 = scaled / D_80145DA0 + 6000000;
        if (D_80327B34 != -1) {
            soundStopSlot(D_80327B34);
            D_80327B34 = -1;
        }
        menuStartMusic(11);
        return;
    case 14:
        D_803276E0 = 15;
        D_80327A6C = stringLength((u8 *)&D_80132C9C);
        D_80327A60 = menuTimeUsec();
        D_80327A58 = menuTimeUsec() + 9000000;
        D_80327A78 = menuTimeUsec();
        D_80327A80 = menuTimeUsec() + 3000000;
        scaled = osGetTime() * 1000000ULL;
        D_80327A90 = D_80327A91 = D_80327A92 = 0;
        D_80327A68 = 0;
        D_80327A88 = scaled / D_80145DA0 + 6000000;
        menuStartMusic(6);
        return;
    }
}

/**
 * Draw the first intro page: one full screen picture and its text, faded in and out.
 */
void introScreenDrawState01(void) {
    f32 scale;

    scale = 1.0f;
    gDPSetRenderMode(D_803276D4++, 0x504240, 0);
    gDPSetTextureLUT(D_803276D4++, G_TT_RGBA16);
    gDPSetCombine(D_803276D4++, 0x119623, 0xFF2FFFFF);
    gDPSetPrimColor(D_803276D4++, 1, 1, 255, 255, 255, D_8032770C);
    gDPLoadTLUT_pal256(D_803276D4++, SCREEN_PICTURE(1));
    gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(1) + 0x200), 2, 1, 0x140, 0xF0, 0x20, 0x20, 0, 0, 0x140, 0xF0, 0, 0, scale, scale);
    gfxSetTextRenderState(&D_803276D4);
    textSetColor(0xC8, 0xC8, 0xC8, D_8032770C);
    textSetPosition(0, 0x3A);
    textDrawLinesCentered(&D_803276D4, &D_80132310, 0xC, 0xC, 0, 0x140);
    gfxAppendFilledRect(&D_803276D4, 0, 0, 0x140, 0xF0, 0, 0, 0, D_80327730);
}

/**
 * Draw the second intro page: one picture in the frame and its text.
 */
void introScreenDrawState02(void) {

    gDPSetRenderMode(D_803276D4++, 0x504240, 0);
    gDPSetTextureLUT(D_803276D4++, G_TT_RGBA16);
    gDPSetCombine(D_803276D4++, 0x119623, 0xFF2FFFFF);
    gDPSetPrimColor(D_803276D4++, 1, 1, 255, 255, 255, 255);
    gDPLoadTLUT_pal256(D_803276D4++, SCREEN_PICTURE(2));
    gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(2) + 0x200), 2, 1, 0xFC, 0x72, 0x20, 0x20, 0x22, 0x13, 0xFC, 0x72, 0, 0, 1.0f, 1.0f);
    gfxSetTextRenderState(&D_803276D4);
    textSetColor(0xC8, 0xC8, 0xC8, 0xFF);
    textSetPosition(0, 0x96);
    textDrawLinesCentered(&D_803276D4, &D_8013246C, 1, 0xC, 0, 0x140);
    gfxAppendFilledRect(&D_803276D4, 0, 0, 0x140, 0xF0, 0, 0, 0, D_80327764);
    gfxAppendFilledRect(&D_803276D4, 0, 0, 0x140, 0xF0, 0, 0, 0, D_80327760);
}

/**
 * Draw an intro page of three pictures that fade in one after another, with the text of the current one.
 */
void introScreenDrawState03(void) {

    gDPSetRenderMode(D_803276D4++, 0x504240, 0);
    gDPSetTextureLUT(D_803276D4++, G_TT_RGBA16);
    gDPSetCombine(D_803276D4++, 0x119623, 0xFF2FFFFF);
    gDPSetPrimColor(D_803276D4++, 1, 1, 255, 255, 255, D_80327794);
    gDPLoadTLUT_pal256(D_803276D4++, SCREEN_PICTURE(3));
    gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(3) + 0x200), 2, 1, 0x54, 0x72, 0x20, 0x20, 0x22, 0x13, 0x54, 0x72, 0, 0, 1.0f, 1.0f);
    gDPSetPrimColor(D_803276D4++, 1, 1, 255, 255, 255, D_80327795);
    gDPLoadTLUT_pal256(D_803276D4++, SCREEN_PICTURE(4));
    gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(4) + 0x200), 2, 1, 0x54, 0x72, 0x20, 0x20, 0x76, 0x13, 0x54, 0x72, 0, 0, 1.0f, 1.0f);
    gDPSetPrimColor(D_803276D4++, 1, 1, 255, 255, 255, D_80327796);
    gDPLoadTLUT_pal256(D_803276D4++, SCREEN_PICTURE(5));
    gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(5) + 0x200), 2, 1, 0x54, 0x72, 0x20, 0x20, 0xCA, 0x13, 0x54, 0x72, 0, 0, 1.0f, 1.0f);
    gfxSetTextRenderState(&D_803276D4);
    textSetColor(0xC8, 0xC8, 0xC8, 0xFF);
    textSetPosition(0, 0x96);
    switch (D_80327790) {
    case 0:
        textDrawLinesCentered(&D_803276D4, &D_80132490, 1, 0xC, 0, 0x140);
        break;
    case 1:
        textDrawLinesCentered(&D_803276D4, &D_801324A0, 1, 0xC, 0, 0x140);
        break;
    case 2:
        textDrawLinesCentered(&D_803276D4, &D_auto_801324C4, 1, 0xC, 0, 0x140);
        gfxAppendFilledRect(&D_803276D4, 0, 0, 0x140, 0xF0, 0, 0, 0, D_80327734);
        break;
    }
}

/**
 * Draw an intro page of three pictures that fade in one after another, with the text of the current one.
 */
void introScreenDrawState05(void) {

    gDPSetRenderMode(D_803276D4++, 0x504240, 0);
    gDPSetTextureLUT(D_803276D4++, G_TT_RGBA16);
    gDPSetCombine(D_803276D4++, 0x119623, 0xFF2FFFFF);
    gDPSetPrimColor(D_803276D4++, 1, 1, 255, 255, 255, D_80327808);
    gDPLoadTLUT_pal256(D_803276D4++, SCREEN_PICTURE(1));
    gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(1) + 0x200), 2, 1, 0x54, 0x72, 0x20, 0x20, 0x22, 0x13, 0x54, 0x72, 0, 0, 1.0f, 1.0f);
    gDPSetPrimColor(D_803276D4++, 1, 1, 255, 255, 255, D_80327809);
    gDPLoadTLUT_pal256(D_803276D4++, SCREEN_PICTURE(2));
    gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(2) + 0x200), 2, 1, 0x54, 0x72, 0x20, 0x20, 0x76, 0x13, 0x54, 0x72, 0, 0, 1.0f, 1.0f);
    gDPSetPrimColor(D_803276D4++, 1, 1, 255, 255, 255, D_8032780A);
    gDPLoadTLUT_pal256(D_803276D4++, SCREEN_PICTURE(3));
    gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(3) + 0x200), 2, 1, 0x54, 0x72, 0x20, 0x20, 0xCA, 0x13, 0x54, 0x72, 0, 0, 1.0f, 1.0f);
    gfxSetTextRenderState(&D_803276D4);
    textSetColor(0xC8, 0xC8, 0xC8, 0xFF);
    textSetPosition(0x28, 0x96);
    switch (D_8032780C) {
    case 0:
        textDrawLinesLeft(&D_803276D4, &D_80132634, 2, 0xC, D_80327B30);
        break;
    case 1:
        textDrawLinesLeft(&D_803276D4, &D_80132660, 2, 0xC, D_80327B30);
        break;
    case 2:
        textDrawLinesLeft(&D_803276D4, &D_8013269C, 1, 0xC, D_80327B30);
        gfxAppendFilledRect(&D_803276D4, 0, 0, 0x140, 0xF0, 0, 0, 0, (s32) D_8032780B);
        break;
    }
}

/**
 * Draw an intro page of three pictures that fade in one after another, with the text of the current one.
 */
void introScreenDrawState06(void) {

    gDPSetRenderMode(D_803276D4++, 0x504240, 0);
    gDPSetTextureLUT(D_803276D4++, G_TT_RGBA16);
    gDPSetCombine(D_803276D4++, 0x119623, 0xFF2FFFFF);
    gDPSetPrimColor(D_803276D4++, 1, 1, 255, 255, 255, D_80327848);
    gDPLoadTLUT_pal256(D_803276D4++, SCREEN_PICTURE(4));
    gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(4) + 0x200), 2, 1, 0x54, 0x72, 0x20, 0x20, 0x22, 0x13, 0x54, 0x72, 0, 0, 1.0f, 1.0f);
    gDPSetPrimColor(D_803276D4++, 1, 1, 255, 255, 255, D_80327849);
    gDPLoadTLUT_pal256(D_803276D4++, SCREEN_PICTURE(5));
    gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(5) + 0x200), 2, 1, 0x54, 0x72, 0x20, 0x20, 0x76, 0x13, 0x54, 0x72, 0, 0, 1.0f, 1.0f);
    gDPSetPrimColor(D_803276D4++, 1, 1, 255, 255, 255, D_8032784A);
    gDPLoadTLUT_pal256(D_803276D4++, SCREEN_PICTURE(6));
    gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(6) + 0x200), 2, 1, 0x54, 0x72, 0x20, 0x20, 0xCA, 0x13, 0x54, 0x72, 0, 0, 1.0f, 1.0f);
    gfxSetTextRenderState(&D_803276D4);
    textSetColor(0xC8, 0xC8, 0xC8, 0xFF);
    textSetPosition(0x28, 0x96);
    switch (D_8032784C) {
    case 0:
        textDrawLinesLeft(&D_803276D4, &D_801326C4, 2, 0xC, D_80327B30);
        break;
    case 1:
        textDrawLinesLeft(&D_803276D4, &D_80132704, 2, 0xC, D_80327B30);
        break;
    case 2:
        textDrawLinesLeft(&D_803276D4, &D_8013273C, 1, 0xC, D_80327B30);
        gfxAppendFilledRect(&D_803276D4, 0, 0, 0x140, 0xF0, 0, 0, 0, (s32) D_8032784B);
        break;
    }
}

/**
 * Draw an intro page with one picture and one line of text, under a fade.
 */
void introScreenDrawState07(void) {

    gDPSetRenderMode(D_803276D4++, 0x504240, 0);
    gDPSetTextureLUT(D_803276D4++, G_TT_RGBA16);
    gDPSetCombine(D_803276D4++, 0x119623, 0xFF2FFFFF);
    gDPSetPrimColor(D_803276D4++, 1, 1, 255, 255, 255, 255);
    gDPLoadTLUT_pal256(D_803276D4++, SCREEN_PICTURE(7));
    gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(7) + 0x200), 2, 1, 0xFC, 0x72, 0x20, 0x20, 0x22, 0x13, 0xFC, 0x72, 0, 0, 1.0f, 1.0f);
    gfxSetTextRenderState(&D_803276D4);
    textSetColor(0xC8, 0xC8, 0xC8, 0xFF);
    textSetPosition(0x28, 0x96);
    textDrawLinesCentered(&D_803276D4, (u8 *) D_80132754, 1, 0xC, 0, 0x140);
    gfxAppendFilledRect(&D_803276D4, 0, 0, 0x140, 0xF0, 0, 0, 0, D_80327880);
}

/**
 * Draw an intro page of three pictures that fade in one after another, with the text of the current one.
 */
void introScreenDrawState08(void) {

    gDPSetRenderMode(D_803276D4++, 0x504240, 0);
    gDPSetTextureLUT(D_803276D4++, G_TT_RGBA16);
    gDPSetCombine(D_803276D4++, 0x119623, 0xFF2FFFFF);
    gDPSetPrimColor(D_803276D4++, 1, 1, 255, 255, 255, D_803278B8);
    gDPLoadTLUT_pal256(D_803276D4++, SCREEN_PICTURE(8));
    gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(8) + 0x200), 2, 1, 0xFC, 0x72, 0x20, 0x20, 0x22, 0x13, 0xFC, 0x72, 0, 0, 1.0f, 1.0f);
    gDPSetPrimColor(D_803276D4++, 1, 1, 255, 255, 255, D_803278B9);
    gDPLoadTLUT_pal256(D_803276D4++, SCREEN_PICTURE(9));
    gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(9) + 0x200), 2, 1, 0xFC, 0x72, 0x20, 0x20, 0x22, 0x13, 0xFC, 0x72, 0, 0, 1.0f, 1.0f);
    gDPSetPrimColor(D_803276D4++, 1, 1, 255, 255, 255, D_803278BA);
    gDPLoadTLUT_pal256(D_803276D4++, SCREEN_PICTURE(10));
    gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(10) + 0x200), 2, 1, 0xFC, 0x72, 0x20, 0x20, 0x22, 0x13, 0xFC, 0x72, 0, 0, 1.0f, 1.0f);
    gfxSetTextRenderState(&D_803276D4);
    textSetColor(0xC8, 0xC8, 0xC8, 0xFF);
    textSetPosition(0x28, 0x96);
    switch (D_803278BC) {
    case 0:
        textDrawLinesCentered(&D_803276D4, &D_80132778, 2, 0xC, 0, 0x140);
        break;
    case 1:
        textDrawLinesCentered(&D_803276D4, &D_801327A8, 1, 0xC, 0, 0x140);
        break;
    case 2:
        textDrawLinesCentered(&D_803276D4, &D_801327C8, 1, 0xC, 0, 0x140);
        gfxAppendFilledRect(&D_803276D4, 0, 0, 0x140, 0xF0, 0, 0, 0, (s32) D_803278BB);
        break;
    }
}

/**
 * Draw an intro page of three pictures that fade in one after another, with the text of the current one.
 */
void introScreenDrawState0A(void) {

    gDPSetRenderMode(D_803276D4++, 0x504240, 0);
    gDPSetTextureLUT(D_803276D4++, G_TT_RGBA16);
    gDPSetCombine(D_803276D4++, 0x119623, 0xFF2FFFFF);
    gDPSetPrimColor(D_803276D4++, 1, 1, 255, 255, 255, D_80327920);
    gDPLoadTLUT_pal256(D_803276D4++, SCREEN_PICTURE(1));
    gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(1) + 0x200), 2, 1, 0x54, 0x72, 0x20, 0x20, 0x22, 0x13, 0x54, 0x72, 0, 0, 1.0f, 1.0f);
    gDPSetPrimColor(D_803276D4++, 1, 1, 255, 255, 255, D_80327921);
    gDPLoadTLUT_pal256(D_803276D4++, SCREEN_PICTURE(2));
    gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(2) + 0x200), 2, 1, 0x54, 0x72, 0x20, 0x20, 0x76, 0x13, 0x54, 0x72, 0, 0, 1.0f, 1.0f);
    gDPSetPrimColor(D_803276D4++, 1, 1, 255, 255, 255, D_80327922);
    gDPLoadTLUT_pal256(D_803276D4++, SCREEN_PICTURE(3));
    gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(3) + 0x200), 2, 1, 0x54, 0x72, 0x20, 0x20, 0xCA, 0x13, 0x54, 0x72, 0, 0, 1.0f, 1.0f);
    switch (D_803278F0) {
    case 0:
        gfxSetTextRenderState(&D_803276D4);
        textSetColor(0xC8, 0xC8, 0xC8, 0xFF);
        textSetPosition(0x28, 0x96);
        textDrawLinesCentered(&D_803276D4, &D_80132994, 2, 0xC, 0, 0x140);
        break;
    case 1:
        gfxSetTextRenderState(&D_803276D4);
        textSetColor(0xC8, 0xC8, 0xC8, 0xFF);
        textSetPosition(0x28, 0x96);
        textDrawLinesCentered(&D_803276D4, &D_801329C8, 2, 0xC, 0, 0x140);
        break;
    case 2:
        gfxSetTextRenderState(&D_803276D4);
        textSetColor(0xC8, 0xC8, 0xC8, 0xFF);
        textSetPosition(0x28, 0x96);
        textDrawLinesCentered(&D_803276D4, &D_80132A04, 2, 0xC, 0, 0x140);
        gfxAppendFilledRect(&D_803276D4, 0, 0, 0x140, 0xF0, 0, 0, 0, (s32) D_80327923);
        break;
    }
}

/**
 * Draw an intro page of three pictures that fade in one after another, with the text of the current one, under a
 * fade.
 */
void introScreenDrawState0B(void) {
    gDPSetRenderMode(D_803276D4++, 0x504240, 0);
    gDPSetTextureLUT(D_803276D4++, G_TT_RGBA16);
    gDPSetCombine(D_803276D4++, 0x119623, 0xFF2FFFFF);
    gDPSetPrimColor(D_803276D4++, 1, 1, 255, 255, 255, D_80327970);
    gDPLoadTLUT_pal256(D_803276D4++, SCREEN_PICTURE(4));
    gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(4) + 0x200), 2, 1, 0x54, 0x72, 0x20, 0x20, 0x22, 0x13, 0x54, 0x72, 0, 0, 1.0f, 1.0f);
    gDPSetPrimColor(D_803276D4++, 1, 1, 255, 255, 255, D_80327971);
    gDPLoadTLUT_pal256(D_803276D4++, SCREEN_PICTURE(5));
    gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(5) + 0x200), 2, 1, 0x54, 0x72, 0x20, 0x20, 0x76, 0x13, 0x54, 0x72, 0, 0, 1.0f, 1.0f);
    gDPSetPrimColor(D_803276D4++, 1, 1, 255, 255, 255, D_80327972);
    gDPLoadTLUT_pal256(D_803276D4++, SCREEN_PICTURE(6));
    gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(6) + 0x200), 2, 1, 0x54, 0x72, 0x20, 0x20, 0xCA, 0x13, 0x54, 0x72, 0, 0, 1.0f, 1.0f);
    switch (D_80327948) {
    case 0:
        gfxSetTextRenderState(&D_803276D4);
        textSetColor(0xC8, 0xC8, 0xC8, 0xFF);
        textSetPosition(0x28, 0x96);
        textDrawLinesCentered(&D_803276D4, D_80132A34, 2, 0xC, 0, 0x140);
        break;
    case 1:
        gfxSetTextRenderState(&D_803276D4);
        textSetColor(0xC8, 0xC8, 0xC8, 0xFF);
        textSetPosition(0x28, 0x96);
        textDrawLinesCentered(&D_803276D4, D_80132A78, 2, 0xC, 0, 0x140);
        break;
    case 2:
        gfxSetTextRenderState(&D_803276D4);
        textSetColor(0xC8, 0xC8, 0xC8, 0xFF);
        textSetPosition(0x28, 0x96);
        textDrawLinesCentered(&D_803276D4, D_80132AA8, 1, 0xC, 0, 0x140);
        gfxAppendFilledRect(&D_803276D4, 0, 0, 0x140, 0xF0, 0, 0, 0, D_80327978);
        break;
    }
    gfxAppendFilledRect(&D_803276D4, 0, 0, 0x140, 0xF0, 0, 0, 0, D_80327974);
}

/**
 * Draw an intro page of five pictures that fade over each other, with one white flash.
 */
void introScreenDrawState0C(void) {
    gDPSetRenderMode(D_803276D4++, 0x504240, 0);
    gDPSetTextureLUT(D_803276D4++, G_TT_RGBA16);
    gDPSetCombine(D_803276D4++, 0x119623, 0xFF2FFFFF);
    gDPSetPrimColor(D_803276D4++, 1, 1, 255, 255, 255, D_803279D8);
    gDPLoadTLUT_pal256(D_803276D4++, SCREEN_PICTURE(7));
    gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(7) + 0x200), 2, 1, 0xFC, 0x72, 0x20, 0x20, 0x22, 0x13, 0xFC, 0x72, 0, 0, 1.0f, 1.0f);
    gDPSetPrimColor(D_803276D4++, 1, 1, 255, 255, 255, D_803279D9);
    gDPLoadTLUT_pal256(D_803276D4++, SCREEN_PICTURE(8));
    gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(8) + 0x200), 2, 1, 0xFC, 0x72, 0x20, 0x20, 0x22, 0x13, 0xFC, 0x72, 0, 0, 1.0f, 1.0f);
    gDPSetPrimColor(D_803276D4++, 1, 1, 255, 255, 255, D_803279DA);
    gDPLoadTLUT_pal256(D_803276D4++, SCREEN_PICTURE(9));
    gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(9) + 0x200), 2, 1, 0xFC, 0x72, 0x20, 0x20, 0x22, 0x13, 0xFC, 0x72, 0, 0, 1.0f, 1.0f);
    gDPSetPrimColor(D_803276D4++, 1, 1, 255, 255, 255, D_803279DB);
    gDPLoadTLUT_pal256(D_803276D4++, SCREEN_PICTURE(10));
    gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(10) + 0x200), 2, 1, 0xFC, 0x72, 0x20, 0x20, 0x22, 0x13, 0xFC, 0x72, 0, 0, 1.0f, 1.0f);
    gDPSetPrimColor(D_803276D4++, 1, 1, 255, 255, 255, D_803279DC);
    gDPLoadTLUT_pal256(D_803276D4++, SCREEN_PICTURE(11));
    gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(11) + 0x200), 2, 1, 0xFC, 0x72, 0x20, 0x20, 0x22, 0x13, 0xFC, 0x72, 0, 0, 1.0f, 1.0f);
    if (D_803279E8) {
        gfxAppendFilledRect(&D_803276D4, 0, 0, 0x140, 0xF0, 0xFF, 0xFF, 0xFF, 0xFF);
        D_803279E9 = 0;
        D_803279E8 = 0;
    }
    gfxAppendFilledRect(&D_803276D4, 0, 0, 0x140, 0xF0, 0, 0, 0, D_803279E4);
}

/**
 * Draw an intro page with one full screen picture under two fades.
 */
void introScreenDrawState0D(void) {

    gDPSetRenderMode(D_803276D4++, 0x504240, 0);
    gDPSetTextureLUT(D_803276D4++, G_TT_RGBA16);
    gDPSetCombine(D_803276D4++, 0x119623, 0xFF2FFFFF);
    gDPSetPrimColor(D_803276D4++, 1, 1, 255, 255, 255, 255);
    gDPLoadTLUT_pal256(D_803276D4++, SCREEN_PICTURE(12));
    gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(12) + 0x200), 2, 1, 0x140, 0xF0, 0x20, 0x20, 0, 0, 0x140, 0xF0, 0, 0, 1.0f, 1.0f);
    gfxAppendFilledRect(&D_803276D4, 0, 0, 0x140, 0xF0, 0, 0, 0, D_80327A10);
    gfxAppendFilledRect(&D_803276D4, 0, 0, 0x140, 0xF0, 0, 0, 0, D_80327A0C);
}

/**
 * Draw an intro page of three pictures that fade in one after another, with the text of the current one.
 */
void introScreenDrawState0F(void) {

    gDPSetRenderMode(D_803276D4++, 0x504240, 0);
    gDPSetTextureLUT(D_803276D4++, G_TT_RGBA16);
    gDPSetCombine(D_803276D4++, 0x119623, 0xFF2FFFFF);
    gDPSetPrimColor(D_803276D4++, 1, 1, 255, 255, 255, D_80327A90);
    gDPLoadTLUT_pal256(D_803276D4++, SCREEN_PICTURE(1));
    gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(1) + 0x200), 2, 1, 0x54, 0x72, 0x20, 0x20, 0x22, 0x13, 0x54, 0x72, 0, 0, 1.0f, 1.0f);
    gDPSetPrimColor(D_803276D4++, 1, 1, 255, 255, 255, D_80327A91);
    gDPLoadTLUT_pal256(D_803276D4++, SCREEN_PICTURE(2));
    gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(2) + 0x200), 2, 1, 0x54, 0x72, 0x20, 0x20, 0x76, 0x13, 0x54, 0x72, 0, 0, 1.0f, 1.0f);
    gDPSetPrimColor(D_803276D4++, 1, 1, 255, 255, 255, D_80327A92);
    gDPLoadTLUT_pal256(D_803276D4++, SCREEN_PICTURE(3));
    gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(3) + 0x200), 2, 1, 0x54, 0x72, 0x20, 0x20, 0xCA, 0x13, 0x54, 0x72, 0, 0, 1.0f, 1.0f);
    switch (D_80327A68) {
    case 0:
        gfxSetTextRenderState(&D_803276D4);
        textSetColor(0xC8, 0xC8, 0xC8, 0xFF);
        textSetPosition(0x28, 0x96);
        textDrawLinesCentered(&D_803276D4, &D_80132C9C, 1, 0xC, 0, 0x140);
        break;
    case 1:
        gfxSetTextRenderState(&D_803276D4);
        textSetColor(0xC8, 0xC8, 0xC8, 0xFF);
        textSetPosition(0x28, 0x96);
        textDrawLinesCentered(&D_803276D4, &D_80132CBC, 1, 0xC, 0, 0x140);
        break;
    case 2:
        gfxSetTextRenderState(&D_803276D4);
        textSetColor(0xC8, 0xC8, 0xC8, 0xFF);
        textSetPosition(0x28, 0x96);
        textDrawLinesCentered(&D_803276D4, &D_auto_80132CD8, 1, 0xC, 0, 0x140);
        break;
    }
}

/**
 * Draw an intro page where a second picture fades in over the first, with its text.
 */
void introScreenDrawState10(void) {

    gDPSetRenderMode(D_803276D4++, 0x504240, 0);
    gDPSetTextureLUT(D_803276D4++, G_TT_RGBA16);
    gDPSetCombine(D_803276D4++, 0x119623, 0xFF2FFFFF);
    gDPSetPrimColor(D_803276D4++, 1, 1, 255, 255, 255, D_80327AA0);
    gDPLoadTLUT_pal256(D_803276D4++, SCREEN_PICTURE(4));
    gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(4) + 0x200), 2, 1, 0xFC, 0x72, 0x20, 0x20, 0x22, 0x13, 0xFC, 0x72, 0, 0, 1.0f, 1.0f);
    gDPSetPrimColor(D_803276D4++, 1, 1, 255, 255, 255, D_80327AA1);
    gDPLoadTLUT_pal256(D_803276D4++, SCREEN_PICTURE(5));
    gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(5) + 0x200), 2, 1, 0xFC, 0x72, 0x20, 0x20, 0x22, 0x13, 0xFC, 0x72, 0, 0, 1.0f, 1.0f);
    gfxSetTextRenderState(&D_803276D4);
    textSetColor(0xC8, 0xC8, 0xC8, 0xFF);
    textSetPosition(0x28, 0x96);
    textDrawLinesCentered(&D_803276D4, &D_80132CE8, 3, 0xC, 0, 0x140);
}

/**
 * Draw an intro page of three pictures that fade in one after another, with the text of the current one.
 */
void introScreenDrawState11(void) {

    gDPSetRenderMode(D_803276D4++, 0x504240, 0);
    gDPSetTextureLUT(D_803276D4++, G_TT_RGBA16);
    gDPSetCombine(D_803276D4++, 0x119623, 0xFF2FFFFF);
    gDPSetPrimColor(D_803276D4++, 1, 1, 255, 255, 255, 255);
    gDPLoadTLUT_pal256(D_803276D4++, SCREEN_PICTURE(6));
    gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(6) + 0x200), 2, 1, 0xFC, 0x72, 0x20, 0x20, 0x22, 0x13, 0xFC, 0x72, 0, 0, 1.0f, 1.0f);
    gDPSetPrimColor(D_803276D4++, 1, 1, 255, 255, 255, D_80327AD9);
    gDPLoadTLUT_pal256(D_803276D4++, SCREEN_PICTURE(7));
    gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(7) + 0x200), 2, 1, 0xFC, 0x72, 0x20, 0x20, 0x22, 0x13, 0xFC, 0x72, 0, 0, 1.0f, 1.0f);
    gDPSetPrimColor(D_803276D4++, 1, 1, 255, 255, 255, D_80327ADA);
    gDPLoadTLUT_pal256(D_803276D4++, SCREEN_PICTURE(8));
    gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(8) + 0x200), 2, 1, 0xFC, 0x72, 0x20, 0x20, 0x22, 0x13, 0xFC, 0x72, 0, 0, 1.0f, 1.0f);
    switch (D_80327AB0) {
    case 0:
        gfxSetTextRenderState(&D_803276D4);
        textSetColor(0xC8, 0xC8, 0xC8, 0xFF);
        textSetPosition(0x28, 0x96);
        textDrawLinesCentered(&D_803276D4, &D_80132D40, 2, 0xC, 0, 0x140);
        break;
    case 1:
        gfxSetTextRenderState(&D_803276D4);
        textSetColor(0xC8, 0xC8, 0xC8, 0xFF);
        textSetPosition(0x28, 0x96);
        textDrawLinesCentered(&D_803276D4, &D_80132D6C, 1, 0xC, 0, 0x140);
        break;
    case 2:
        gfxSetTextRenderState(&D_803276D4);
        textSetColor(0xC8, 0xC8, 0xC8, 0xFF);
        textSetPosition(0x28, 0x96);
        textDrawLinesCentered(&D_803276D4, &D_80132D88, 1, 0xC, 0, 0x140);
        break;
    }
}

/**
 * Draw the last intro page: one picture and the text of the current part, under two fades.
 */
void introScreenDrawState12(void) {

    gDPSetRenderMode(D_803276D4++, 0x504240, 0);
    gDPSetTextureLUT(D_803276D4++, G_TT_RGBA16);
    gDPSetCombine(D_803276D4++, 0x119623, 0xFF2FFFFF);
    gDPSetPrimColor(D_803276D4++, 1, 1, 255, 255, 255, 255);
    gDPLoadTLUT_pal256(D_803276D4++, SCREEN_PICTURE(9));
    gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(9) + 0x200), 2, 1, 0xFC, 0x72, 0x20, 0x20, 0x22, 0x13, 0xFC, 0x72, 0, 0, 1.0f, 1.0f);
    gfxSetTextRenderState(&D_803276D4);
    textSetColor(0xC8, 0xC8, 0xC8, 0xFF);
    textSetPosition(0x28, 0x96);
    switch (D_80327AF8) {
    case 0:
        textDrawLinesCentered(&D_803276D4, &D_80132DA0, 5, 0xC, 0, 0x140);
        break;
    case 1:
        textDrawLinesCentered(&D_803276D4, &D_auto_80132E58, 5, 0xC, 0, 0x140);
        break;
    }
    gfxAppendFilledRect(&D_803276D4, 0, 0, 0x140, 0xF0, 0, 0, 0, D_80327B00);
    gfxAppendFilledRect(&D_803276D4, 0, 0, 0x140, 0xF0, 0, 0, 0, D_80327AFC);
}

void introScreenDrawFrame(f32 unused) {
    char *text;
    u64 now;
    u64 delta;
    f32 ratio;
    f32 fade;
    f32 magnitude;
    s32 temp_f2_11;
    s32 temp_f2_14;
    s32 temp_f2_15;
    s32 temp_f2_18;
    s32 temp_f2_4;
    s32 temp_f2_5;
    s32 temp_f2_6;
    s32 temp_f2_7;
    s32 temp_f2_8;
    s32 temp_f2_9;
    u64 temp_ret_102;
    u64 temp_ret_120;
    u64 temp_ret_122;
    u64 temp_ret_132;
    u64 temp_ret_142;
    u64 temp_ret_14;
    u64 temp_ret_28;
    u64 temp_ret_38;
    u64 temp_ret_48;
    u64 temp_ret_58;
    u64 temp_ret_66;
    u64 temp_ret_80;
    s32 var_a0;
    s32 var_a0_10;
    s32 var_a0_11;
    s32 var_a0_2;
    s32 var_a0_3;
    s32 var_a0_4;
    s32 var_a0_5;
    s32 var_a0_6;
    s32 var_a0_7;
    s32 var_a0_8;
    s32 var_a0_9;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v0_3;
    s32 var_v0_4;
    s32 var_v0_5;
    s32 var_v0_6;
    s32 var_v0_7;
    s32 var_v1_4;

    gfxAppendFilledRect(&D_803276D4, 0, 0, 0x140, 0xF0, 0, 0, 0, 0xFF);
    gDPPipeSync(D_803276D4++);
    gDPSetCycleType(D_803276D4++, G_CYC_1CYCLE);
    gDPSetCombineLERP(D_803276D4++, 0, 0, 0, TEXEL0, 0, 0, 0, TEXEL0, 0, 0, 0, TEXEL0, 0, 0, 0, TEXEL0);
    gDPSetRenderMode(D_803276D4++, 0x0F0A4000, 0);
    gDPSetTexturePersp(D_803276D4++, G_TP_NONE);
    gDPSetTextureLOD(D_803276D4++, G_TL_TILE);
    gDPSetTextureFilter(D_803276D4++, G_TF_POINT);
    gDPSetTextureConvert(D_803276D4++, G_TC_FILT);
    gDPSetTextureLUT(D_803276D4++, G_TT_RGBA16);
    now = (osGetTime() * 1000000ULL / D_80145DA0);
    tableSelectIndex(3);
    switch ((u8) D_803276E0) {
    case 0x0:
        if (D_803276E8 < now) {
            D_803276E1 = 0xFF;
        } else {
            delta = D_803276E8 - now;
            D_80327B28 = delta;
            magnitude = (f32) delta;
            ratio = magnitude / 2000000.0f;
            ratio = 1.0f - ratio;
            fade = ratio * 255.0f;
            D_803276E1 = (u8) fade;
        }
        if (D_80327700 < now) {
            delta = now - D_80327700;
            D_80327B28 = delta;
            magnitude = (f32) delta;
            ratio = magnitude / 2000000.0f;
            D_80327708 = (s32) (ratio * 255.0f);
        }
        if (D_803276F8 < now || D_80327B21 != 0) {
block_50:
block_51:
        D_803276E0 = 1;
        D_80327730 = 0;
        D_8032770C = 0xFF;
        D_80327718 = 0;
        D_80327720 = (osGetTime() * 1000000ULL / D_80145DA0) + 0xE4E1C0ULL;
        D_80327710 = (osGetTime() * 1000000ULL / D_80145DA0) + 0x2DC6C0ULL;
        D_80327728 = (osGetTime() * 1000000ULL / D_80145DA0) + 0xB71B00ULL;
        gameMusicStop();
        audioForwardCall80079C20(0xE);
        musicSetVolume((s32) (s16) (D_80125794 << 0xC));
        return;
        } else {
            introScreenDrawFallTitle();
            return;
        }
    case 0x1:
        if (D_80327710 < now) {
            D_8032770C = 0xFF;
        } else {
            delta = D_80327710 - now;
            D_80327B28 = delta;
            magnitude = (f32) delta;
            ratio = magnitude / 3000000.0f;
            ratio = 1.0f - ratio;
            fade = ratio * 255.0f;
            D_8032770C = (u8) fade;
        }
        if (D_80327728 < now) {
            delta = now - D_80327728;
            D_80327B28 = delta;
            magnitude = (f32) delta;
            ratio = magnitude / 3000000.0f;
            D_80327730 = (s32) (ratio * 255.0f);
        }
        if (D_80327720 < now || D_80327B21 != 0) {
block_77:
block_78:
        D_803276E0 = 2;
        D_80327740 = (osGetTime() * 1000000ULL / D_80145DA0) + 0x4C4B40ULL;
        D_80327748 = (osGetTime() * 1000000ULL / D_80145DA0) + 0x1E8480ULL;
        temp_ret_14 = osGetTime();
        D_80327760 = 0;
        temp_ret_14 = temp_ret_14 * 1000000ULL / D_80145DA0;
        D_80327750 = temp_ret_14 + 0x1E8480ULL;
        D_80327764 = 0xFF;
        D_80327758 = (osGetTime() * 1000000ULL / D_80145DA0);
        gameMusicStop();
        audioForwardCall80079C20(0xD);
        musicSetVolume((s32) (s16) (D_80125794 << 0xC));
        return;
        } else {
            introScreenDrawState01();
            return;
        }
    case 0x2:
        if (now >= D_80327750) {
            D_80327764 = 0;
        } else {
            delta = D_80327750 - now;
            D_80327B28 = delta;
            magnitude = (f32) delta;
            ratio = magnitude / 2000000.0f;
            D_80327764 = (s32) (ratio * 255.0f);
        }
        if (D_80327740 < now || D_80327B21 != 0) {
block_92:
block_93:
        D_803276E0 = 3;
        D_80327790 = 0;
        D_80327768 = (osGetTime() * 1000000ULL / D_80145DA0) + 0x895440ULL;
        D_80327778 = (osGetTime() * 1000000ULL / D_80145DA0);
        D_80327780 = (osGetTime() * 1000000ULL / D_80145DA0) + 0x2DC6C0ULL;
        D_80327788 = (osGetTime() * 1000000ULL / D_80145DA0) + 0x5B8D80ULL;
        temp_ret_28 = osGetTime();
        D_80327734 = 0;
        D_80327796 = 0;
        D_80327795 = 0;
        D_80327794 = 0;
        temp_ret_28 = temp_ret_28 * 1000000ULL / D_80145DA0;
        D_80327770 = temp_ret_28 + 0x5B8D80ULL;
        return;
        } else {
            if (D_80327748 < now) {
                delta = now - D_80327748;
                D_80327B28 = delta;
                magnitude = (f32) delta;
                ratio = magnitude / 3000000.0f;
                D_80327760 = (s32) (ratio * 255.0f);
            }
            if (D_80327758 < now) {
                D_80327758 = (osGetTime() * 1000000ULL / D_80145DA0) + 0xF4240ULL;
                soundStartWithVolumeB9C34(0x29, 0x3800);
            }
            {
                u64 unused_delta = D_80327738 - now;
                D_80327B28 = unused_delta;
                magnitude = (f32) unused_delta;
            }
            introScreenDrawState02();
            return;
        }
    case 0x3:
        if (D_80327768 < now || D_80327B21 != 0) {
block_110:
block_111:
        D_803276E0 = 4;
        D_803277CC = 0;
        D_80327798 = (osGetTime() * 1000000ULL / D_80145DA0) + 0x895440ULL;
        D_803277A8 = (osGetTime() * 1000000ULL / D_80145DA0);
        D_803277B0 = (osGetTime() * 1000000ULL / D_80145DA0) + 0x2DC6C0ULL;
        D_803277B8 = (osGetTime() * 1000000ULL / D_80145DA0) + 0x5B8D80ULL;
        temp_ret_38 = osGetTime();
        D_803277CB = 0;
        D_803277CA = 0;
        D_803277C9 = 0;
        D_803277C8 = 0;
        D_803277DC = 0;
        temp_ret_38 = temp_ret_38 * 1000000ULL / D_80145DA0;
        D_803277C0 = temp_ret_38 + 0x5B8D80ULL;
        D_80327B20 = 1;
        D_80327B22 = 1;
        gameMusicStop();
        audioForwardCall80079C20(8);
        musicSetVolume((s32) (s16) (D_80125794 << 0xC));
        return;
        } else {
            if (D_80327778 < now) {
                D_80327794 = 0xFF;
            }
            if (D_80327780 < now) {
                D_80327790 = 1;
                D_80327795 = 0xFF;
            }
            if (D_80327788 < now) {
                D_80327790 = 2;
                D_80327796 = 0xFF;
            }
            if (D_80327770 < now) {
                delta = now - D_80327770;
                D_80327B28 = delta;
                magnitude = (f32) delta;
                ratio = magnitude / 3000000.0f;
                D_80327734 = (s32) (ratio * 255.0f);
                ratio = (f32) (1.0 - (f64) ratio);
                musicSetVolume((s32) (s16) (s32) (ratio * (f32) (D_80125794 << 0xC)));
            }
            introScreenDrawState03();
            return;
        }
    case 0x5:
        if (D_803277E0 < now || (D_80327B21 != 0)) {
            D_80327820 = (osGetTime() * 1000000ULL / D_80145DA0) + 0xB71B00ULL;
            D_80327828 = (osGetTime() * 1000000ULL / D_80145DA0);
            D_80327830 = (osGetTime() * 1000000ULL / D_80145DA0) + 0x3D0900ULL;
            D_80327838 = (osGetTime() * 1000000ULL / D_80145DA0) + 0x7A1200ULL;
            temp_ret_48 = osGetTime();
            D_80327849 = 0;
            D_8032784A = 0;
            D_8032784B = 0;
            temp_ret_48 = temp_ret_48 * 1000000ULL / D_80145DA0;
            D_80327840 = temp_ret_48 + 0x895440ULL;
            D_80327848 = 0xFF;
            D_80327850 = stringLength(D_801326C4);
            D_80327854 = stringLength(D_80132704);
            D_80327858 = stringLength(D_8013273C);
            D_803276E0 = 6;
            D_8032784C = 0;
            D_80327B30 = 0;
            if (D_80327B38 != -1) {
                soundStopSlot(D_80327B38);
                D_80327B38 = -1;
            }
            if (D_80327B34 != -1) {
                soundStopSlot(D_80327B34);
                D_80327B34 = -1;
            }
            soundStartWithVolumeB9C34(0x27, 0x7000);
            D_80327B38 = soundStartWithVolumeB9C34(0x28, 0x7000);
            D_80327B34 = soundStartWithVolumeB9C34(0x24, 0x7000);
            return;
        }
        if (D_80327800 < now) {
            delta = now - D_80327800;
            D_80327B28 = delta;
            magnitude = (f32) delta;
            ratio = magnitude / 3000000.0f;
            fade = ratio * 255.0f;
            D_8032780B = (u8) fade;
        }
        if (D_803277E8 < now) {
            D_80327808 = 0xFF;
            delta = now - D_803277E8;
            D_80327B28 = delta;
            magnitude = (f32) delta;
            var_a0_2 = D_80327810;
            temp_f2_4 = (s32) (magnitude / 66666.0f);
            D_80327B30 = temp_f2_4;
            if (temp_f2_4 < var_a0_2) {
                var_a0_2 = temp_f2_4;
            }
            D_80327B30 = var_a0_2;
            if ((D_8032780C == 0) && (var_a0_2 == D_80327810) && (D_80327B34 != -1)) {
                soundStopSlot(D_80327B34);
                D_80327B34 = -1;
            }
            var_v0 = D_80327B30;
            if (var_v0 <= 0) {
                var_v0 = 1;
            }
            D_80327B30 = var_v0;
        }
        if (D_803277F0 < now) {
            if (D_8032780C == 0) {
                D_80327B34 = soundStartWithVolumeB9C34(0x24, 0x7000);
                D_8032780C = 1;
            }
            D_80327809 = 0xFF;
            delta = now - D_803277F0;
            D_80327B28 = delta;
            magnitude = (f32) delta;
            var_a0_3 = D_80327814;
            temp_f2_5 = (s32) (magnitude / 66666.0f);
            D_80327B30 = temp_f2_5;
            if (temp_f2_5 < var_a0_3) {
                var_a0_3 = temp_f2_5;
            }
            D_80327B30 = var_a0_3;
            if ((D_8032780C == 1) && (var_a0_3 == D_80327814) && (D_80327B34 != -1)) {
                soundStopSlot(D_80327B34);
                D_80327B34 = -1;
            }
            var_v0_2 = D_80327B30;
            if (var_v0_2 <= 0) {
                var_v0_2 = 1;
            }
            D_80327B30 = var_v0_2;
        }
        if (D_803277F8 < now) {
            if (D_8032780C == 1) {
                D_80327B34 = soundStartWithVolumeB9C34(0x24, 0x7000);
            }
            D_8032780C = 2;
            D_8032780A = 0xFF;
            delta = now - D_803277F8;
            D_80327B28 = delta;
            magnitude = (f32) delta;
            var_a0_4 = D_80327818;
            temp_f2_6 = (s32) (magnitude / 66666.0f);
            D_80327B30 = temp_f2_6;
            if (temp_f2_6 < var_a0_4) {
                var_a0_4 = temp_f2_6;
            }
            D_80327B30 = var_a0_4;
            if ((var_a0_4 == D_80327818) && (D_80327B34 != -1)) {
                soundStopSlot(D_80327B34);
                D_80327B34 = -1;
            }
            var_v0_3 = D_80327B30;
            if (var_v0_3 <= 0) {
                var_v0_3 = 1;
            }
            D_80327B30 = var_v0_3;
        }
        introScreenDrawState05();
        return;
    case 0x6:
        if (D_80327820 < now || (D_80327B21 != 0)) {
            D_80327868 = (osGetTime() * 1000000ULL / D_80145DA0);
            D_80327860 = (osGetTime() * 1000000ULL / D_80145DA0) + 0x4C4B40ULL;
            D_80327870 = (osGetTime() * 1000000ULL / D_80145DA0) + 0x2DC6C0ULL;
            D_80327878 = stringLength(D_80132754);
            D_803276E0 = 7;
            if (D_80327B34 != -1) {
                soundStopSlot(D_80327B34);
                D_80327B34 = -1;
            }
            if (D_80327B38 != -1) {
                soundStopSlot(D_80327B38);
                D_80327B38 = -1;
            }
            gameMusicStop();
            audioForwardCall80079C20(0xD);
            musicSetVolume((s32) (s16) (D_80125794 << 0xC));
            return;
        }
        if (D_80327828 < now) {
            D_80327848 = 0xFF;
            delta = now - D_80327828;
            D_80327B28 = delta;
            magnitude = (f32) delta;
            var_a0_5 = D_80327850;
            temp_f2_7 = (s32) (magnitude / 66666.0f);
            D_80327B30 = temp_f2_7;
            if (temp_f2_7 < var_a0_5) {
                var_a0_5 = temp_f2_7;
            }
            D_80327B30 = var_a0_5;
            var_v1_4 = var_a0_5;
            if (var_v1_4 <= 0) {
                var_v1_4 = 1;
            }
            D_80327B30 = var_v1_4;
            if ((D_8032784C == 0) && (var_v1_4 == D_80327850) && (D_80327B34 != -1)) {
                soundStopSlot(D_80327B34);
                D_80327B34 = -1;
            }
        }
        if (D_80327830 < now) {
            if (D_8032784C == 0) {
                soundStartWithVolumeB9C34(0x27, 0x7000);
                D_80327B34 = soundStartWithVolumeB9C34(0x24, 0x7000);
                D_8032784C = 1;
            }
            D_80327849 = 0xFF;
            delta = now - D_80327830;
            D_80327B28 = delta;
            magnitude = (f32) delta;
            var_a0_6 = D_80327854;
            temp_f2_8 = (s32) (magnitude / 66666.0f);
            D_80327B30 = temp_f2_8;
            if (temp_f2_8 < var_a0_6) {
                var_a0_6 = temp_f2_8;
            }
            D_80327B30 = var_a0_6;
            if (var_a0_6 <= 0) {
                var_a0_6 = 1;
            }
            D_80327B30 = var_a0_6;
            if ((D_8032784C == 1) && (var_a0_6 == D_80327854) && (D_80327B34 != -1)) {
                soundStopSlot(D_80327B34);
                D_80327B34 = -1;
            }
        }
        if (D_80327838 < now) {
            if (D_8032784C == 1) {
                if (D_80327B38 != -1) {
                    soundStopSlot(D_80327B38);
                    D_80327B38 = -1;
                }
                D_80327B34 = soundStartWithVolumeB9C34(0x24, 0x7000);
                D_8032784C = 2;
            }
            D_8032784A = 0xFF;
            delta = now - D_80327838;
            D_80327B28 = delta;
            magnitude = (f32) delta;
            var_a0_7 = D_80327858;
            temp_f2_9 = (s32) (magnitude / 66666.0f);
            D_80327B30 = temp_f2_9;
            if (temp_f2_9 < var_a0_7) {
                var_a0_7 = temp_f2_9;
            }
            D_80327B30 = var_a0_7;
            if (var_a0_7 <= 0) {
                var_a0_7 = 1;
            }
            D_80327B30 = var_a0_7;
            if ((D_8032784C == 2) && (var_a0_7 == D_80327858) && (D_80327B34 != -1)) {
                soundStopSlot(D_80327B34);
                D_80327B34 = -1;
            }
        }
        if (D_80327840 < now) {
            delta = now - D_80327840;
            D_80327B28 = delta;
            magnitude = (f32) delta;
            ratio = magnitude / 3000000.0f;
            fade = ratio * 255.0f;
            D_8032784B = (u8) fade;
        }
        introScreenDrawState06();
        return;
    case 0x7:
        if (D_80327860 < now || (D_80327B21 != 0)) {
            D_80327890 = (osGetTime() * 1000000ULL / D_80145DA0);
            temp_ret_58 = osGetTime();
            D_803278BC = 0;
            temp_ret_58 = temp_ret_58 * 1000000ULL / D_80145DA0;
            D_80327888 = temp_ret_58 + 0x895440ULL;
            D_803276E0 = 8;
            D_80327898 = (osGetTime() * 1000000ULL / D_80145DA0);
            D_803278A0 = (osGetTime() * 1000000ULL / D_80145DA0) + 0x2DC6C0ULL;
            D_803278A8 = (osGetTime() * 1000000ULL / D_80145DA0) + 0x5B8D80ULL;
            temp_ret_66 = osGetTime();
            D_803278B9 = 0;
            D_803278BA = 0;
            temp_ret_66 = temp_ret_66 * 1000000ULL / D_80145DA0;
            D_803278B0 = temp_ret_66 + 0x5B8D80ULL;
            D_803278B8 = 0xFF;
            return;
        }
        if (D_80327870 < now) {
            D_80327880 = 0;
        } else {
            delta = D_80327870 - now;
            D_80327B28 = delta;
            magnitude = (f32) delta;
            ratio = magnitude / 3000000.0f;
            D_80327880 = (s32) (ratio * 255.0f);
        }
        delta = now - D_80327868;
        D_80327B28 = delta;
        magnitude = (f32) delta;
        var_a0_8 = D_80327878;
        temp_f2_11 = (s32) (magnitude / 66666.0f);
        D_8032787C = temp_f2_11;
        if (temp_f2_11 < var_a0_8) {
            var_a0_8 = temp_f2_11;
        }
        D_8032787C = var_a0_8;
        var_v0_4 = var_a0_8;
        if (var_v0_4 <= 0) {
            var_v0_4 = 1;
        }
        D_8032787C = var_v0_4;
        introScreenDrawState07();
        return;
    case 0x8:
        if (D_80327888 < now || D_80327B21 != 0) {
block_297:
block_298:
        D_803276E0 = 9;
        D_80327B23 = 1;
        D_80327B20 = 1;
        D_803278D8 = 0;
        gameMusicStop();
        audioForwardCall80079C20(8);
        musicSetVolume((s32) (s16) (D_80125794 << 0xC));
        return;
        } else {
            if (D_803278B0 < now) {
                delta = now - D_803278B0;
                D_80327B28 = delta;
                magnitude = (f32) delta;
                ratio = magnitude / 3000000.0f;
                fade = ratio * 255.0f;
                D_803278BB = (u8) fade;
                ratio = (f32) (1.0 - (f64) ratio);
                musicSetVolume((s32) (s16) (s32) (ratio * (f32) (D_80125794 << 0xC)));
            }
            if (D_80327898 < now) {
                D_803278B8 = 0xFF;
            }
            if (D_803278A0 < now) {
                D_803278BC = 1;
                D_803278B9 = 0xFF;
            }
            if (D_803278A8 < now) {
                D_803278BC = 2;
                D_803278BA = 0xFF;
            }
            introScreenDrawState08();
            return;
        }
    case 0xA:
        if (D_803278E0 < now || (D_80327B21 != 0)) {
            D_803276E0 = 0xB;
            D_8032794C = stringLength(D_80132A34);
            D_80327930 = (osGetTime() * 1000000ULL / D_80145DA0);
            D_80327928 = (osGetTime() * 1000000ULL / D_80145DA0) + 0x895440ULL;
            D_80327958 = (osGetTime() * 1000000ULL / D_80145DA0);
            D_80327960 = (osGetTime() * 1000000ULL / D_80145DA0) + 0x2DC6C0ULL;
            D_80327968 = (osGetTime() * 1000000ULL / D_80145DA0) + 0x5B8D80ULL;
            D_80327938 = (osGetTime() * 1000000ULL / D_80145DA0) + 0x2DC6C0ULL;
            temp_ret_80 = osGetTime();
            D_80327970 = 0;
            D_80327971 = 0;
            D_80327972 = 0;
            D_80327948 = 0;
            temp_ret_80 = temp_ret_80 * 1000000ULL / D_80145DA0;
            D_80327940 = temp_ret_80 + 0x5B8D80ULL;
            return;
        }
        if (D_80327918 < now) {
            delta = now - D_80327918;
            D_80327B28 = delta;
            magnitude = (f32) delta;
            ratio = magnitude / 3000000.0f;
            fade = ratio * 255.0f;
            D_80327923 = (u8) fade;
        }
        if (D_80327900 < now) {
            D_80327920 = 0xFF;
        }
        if (D_80327908 < now) {
            if (D_803278F0 == 0) {
                D_803278F4 = stringLength(D_801329C8);
                D_803278E8 = now;
                D_803278F0 = 1;
            }
            D_80327921 = 0xFF;
        }
        if (D_80327910 < now) {
            if (D_803278F0 == 1) {
                D_803278F4 = stringLength(D_80132A04);
                D_803278E8 = now;
                D_803278F0 = 2;
            }
            D_80327922 = 0xFF;
        }
        delta = now - D_803278E8;
        D_80327B28 = delta;
        magnitude = (f32) delta;
        var_a0_9 = D_803278F4;
        temp_f2_14 = (s32) (magnitude / 66666.0f);
        D_803278F8 = temp_f2_14;
        if (temp_f2_14 < var_a0_9) {
            var_a0_9 = temp_f2_14;
        }
        D_803278F8 = var_a0_9;
        var_v0_5 = var_a0_9;
        if (var_v0_5 <= 0) {
            var_v0_5 = 1;
        }
        D_803278F8 = var_v0_5;
        introScreenDrawState0A();
        return;
    case 0xB:
        if (D_80327928 < now || D_80327B21 != 0) {
block_369:
block_370:
        D_803276E0 = 0xC;
        D_80327980 = (osGetTime() * 1000000ULL / D_80145DA0) + 0xE4E1C0ULL;
        D_80327998 = (osGetTime() * 1000000ULL / D_80145DA0) + 0x2DC6C0ULL;
        D_803279A0 = (osGetTime() * 1000000ULL / D_80145DA0) + 0x5B8D80ULL;
        D_803279C0 = (osGetTime() * 1000000ULL / D_80145DA0);
        D_803279A8 = (osGetTime() * 1000000ULL / D_80145DA0) + 0x895440ULL;
        D_803279C8 = (osGetTime() * 1000000ULL / D_80145DA0) + 0x2DC6C0ULL;
        D_803279B0 = (osGetTime() * 1000000ULL / D_80145DA0) + 0xB71B00ULL;
        D_803279D0 = (osGetTime() * 1000000ULL / D_80145DA0) + 0x5B8D80ULL;
        D_803279B8 = (osGetTime() * 1000000ULL / D_80145DA0) + 0x895440ULL;
        D_80327988 = (osGetTime() * 1000000ULL / D_80145DA0) + 0x014FB180ULL;
        temp_ret_102 = osGetTime();
        D_803279D8 = 0;
        D_803279DC = 0;
        D_803279DB = 0;
        D_803279DA = 0;
        D_803279D9 = 0;
        D_803279E8 = 0;
        temp_ret_102 = temp_ret_102 * 1000000ULL / D_80145DA0;
        D_80327990 = temp_ret_102 + 0x1E8480ULL;
        D_803279E9 = 1;
        gameMusicStop();
        audioForwardCall80079C20(0xF);
        musicSetVolume((s32) (s16) (D_80125794 << 0xC));
        return;
        } else {
            if (D_80327940 < now) {
                delta = now - D_80327940;
                D_80327B28 = delta;
                magnitude = (f32) delta;
                ratio = magnitude / 3000000.0f;
                D_80327978 = (s32) (ratio * 255.0f);
            }
            if (D_80327938 < now) {
                D_80327974 = 0;
            } else {
                delta = D_80327938 - now;
                D_80327B28 = delta;
                magnitude = (f32) delta;
                ratio = magnitude / 3000000.0f;
                D_80327974 = (s32) (ratio * 255.0f);
            }
            if (D_80327958 < now) {
                D_80327970 = 0xFF;
            }
            if (D_80327960 < now) {
                if (D_80327948 == 0) {
                    D_8032794C = stringLength(D_80132A78);
                    D_80327930 = now;
                    D_80327948 = 1;
                }
                D_80327971 = 0xFF;
            }
            if (D_80327968 < now) {
                if (D_80327948 == 1) {
                    D_8032794C = stringLength(D_80132AA8);
                    D_80327930 = now;
                    D_80327948 = 2;
                }
                D_80327972 = 0xFF;
            }
            delta = now - D_80327930;
            D_80327B28 = delta;
            magnitude = (f32) delta;
            var_a0_10 = D_8032794C;
            temp_f2_15 = (s32) (magnitude / 66666.0f);
            D_80327950 = temp_f2_15;
            if (temp_f2_15 < var_a0_10) {
                var_a0_10 = temp_f2_15;
            }
            D_80327950 = var_a0_10;
            var_v0_6 = var_a0_10;
            if (var_v0_6 <= 0) {
                var_v0_6 = 1;
            }
            D_80327950 = var_v0_6;
            introScreenDrawState0B();
            return;
        }
    case 0xC:
        if (D_80327980 < now || D_80327B21 != 0) {
block_415:
block_416:
        D_803276E0 = -1;
        D_80327708 = 0;
        D_803276E1 = 0xFF;
        D_803276F0 = 0;
        D_803276F8 = (osGetTime() * 1000000ULL / D_80145DA0) + 0x6ACFC0ULL;
        D_803276E8 = (osGetTime() * 1000000ULL / D_80145DA0) + 0x1E8480ULL;
        D_80327700 = (osGetTime() * 1000000ULL / D_80145DA0) + 0x4C4B40ULL;
        return;
        } else {
            if (D_80327990 < now) {
                D_803279E4 = 0;
            } else {
                delta = D_80327990 - now;
                D_80327B28 = delta;
                magnitude = (f32) delta;
                ratio = magnitude / 2000000.0f;
                D_803279E4 = (s32) (ratio * 255.0f);
            }
            if (D_80327998 < now) {
                D_803279D8 = 0;
            } else {
                delta = D_80327998 - now;
                D_80327B28 = delta;
                magnitude = (f32) delta;
                ratio = magnitude / 3000000.0f;
                fade = ratio * 255.0f;
                D_803279D8 = (u8) fade;
            }
            if ((D_803279D9 != 0) && (D_803279E9 != 0)) {
                D_803279E8 = 1;
                soundStartWithVolumeB9C34(0xB, 0x7000);
            }
            if (D_803279A0 < now || now < D_803279C0) {
                D_803279D9 = 0;
            } else {
                delta = now - D_803279C0;
                D_80327B28 = delta;
                magnitude = (f32) delta;
                ratio = magnitude / 6000000.0f;
                if ((f64) ratio < 0.5) {
                    D_803279D9 = (u8) (ratio * 255.0f);
                } else {
                    D_803279D9 = (u8) ((1.0f - ratio) * 255.0f);
                }
            }
            if (D_803279A8 < now || now < D_803279C8) {
                D_803279DA = 0;
            } else {
                delta = now - D_803279C8;
                D_80327B28 = delta;
                magnitude = (f32) delta;
                ratio = magnitude / 6000000.0f;
                if ((f64) ratio < 0.5) {
                    D_803279DA = (u8) (ratio * 255.0f);
                } else {
                    D_803279DA = (u8) ((1.0f - ratio) * 255.0f);
                }
            }
            if (D_803279B0 < now || now < D_803279D0) {
                D_803279DB = 0;
            } else {
                delta = now - D_803279D0;
                D_80327B28 = delta;
                magnitude = (f32) delta;
                ratio = magnitude / 6000000.0f;
                if ((f64) ratio < 0.5) {
                    D_803279DB = (u8) (ratio * 255.0f);
                } else {
                    D_803279DB = (u8) ((1.0f - ratio) * 255.0f);
                }
            }
            if (D_80327988 < now) {
                delta = now - D_80327988;
                D_80327B28 = delta;
                magnitude = (f32) delta;
                ratio = magnitude / -7000000.0f;
                D_803279E0 = (s32) (ratio * 255.0f);
            }
            introScreenDrawState0C();
            return;
        }
    case 0xFF:
        if (D_803276E8 < now) {
            D_803276E1 = 0xFF;
        } else {
            delta = D_803276E8 - now;
            D_80327B28 = delta;
            magnitude = (f32) delta;
            ratio = magnitude / 2000000.0f;
            ratio = 1.0f - ratio;
            fade = ratio * 255.0f;
            D_803276E1 = (u8) fade;
        }
        if (D_80327700 < now) {
            delta = now - D_80327700;
            D_80327B28 = delta;
            magnitude = (f32) delta;
            ratio = magnitude / 2000000.0f;
            D_80327708 = (s32) (ratio * 255.0f);
        }
        if (D_803276F8 < now || D_80327B21 != 0) {
block_530:
block_531:
        D_803276E0 = 0xD;
        D_803279F0 = (osGetTime() * 1000000ULL / D_80145DA0) + 0x895440ULL;
        D_80327A00 = (osGetTime() * 1000000ULL / D_80145DA0) + 0x1E8480ULL;
        D_803279F8 = (osGetTime() * 1000000ULL / D_80145DA0) + 0x5B8D80ULL;
        D_80327A18 = (osGetTime() * 1000000ULL / D_80145DA0);
        D_80327A20 = (osGetTime() * 1000000ULL / D_80145DA0) + 0x1E8480ULL;
        temp_ret_120 = osGetTime();
        D_80327A08 = 0;
        D_80327A0C = 0;
        temp_ret_120 = temp_ret_120 * 1000000ULL / D_80145DA0;
        D_80327A28 = temp_ret_120 + 0x3D0900ULL;
        return;
        } else {
            introScreenDrawAftermathTitle();
            return;
        }
    case 0xD:
        if (now >= D_80327A00) {
            D_80327764 = 0;
        } else {
            delta = D_80327A00 - now;
            D_80327B28 = delta;
            magnitude = (f32) delta;
            ratio = magnitude / 2000000.0f;
            D_80327A10 = (s32) (ratio * 255.0f);
        }
        if (D_803279F0 < now || D_80327B21 != 0) {
block_546:
block_547:
        D_803276E0 = 0xE;
        D_80327B24 = 1;
        D_80327B20 = 1;
        D_80327A50 = 0;
        D_80327A38 = 6000000ULL;
        return;
        } else {
            if (D_803279F8 < now) {
                delta = now - D_803279F8;
                D_80327B28 = delta;
                magnitude = (f32) delta;
                ratio = magnitude / 3000000.0f;
                D_80327A0C = (s32) (ratio * 255.0f);
                ratio = (f32) (1.0 - (f64) ratio);
                musicSetVolume((s32) (s16) (s32) (ratio * (f32) (D_80125794 << 0xC)));
            }
            if (D_80327A20 < now) {
                D_80327A08 = 1;
            }
            if (D_80327A28 < now) {
                D_80327A08 = 2;
            }
            introScreenDrawState0D();
            return;
        }
    case 0xF:
        if (D_80327A58 < now || D_80327B21 != 0) {
block_568:
block_569:
        D_803276E0 = 0x10;
        temp_ret_122 = osGetTime();
        D_80327AA1 = 0;
        temp_ret_122 = temp_ret_122 * 1000000ULL / D_80145DA0;
        D_80327A98 = temp_ret_122 + 0x2DC6C0ULL;
        D_80327AA0 = 0xFF;
        return;
        } else {
            if (D_80327A78 < now) {
                D_80327A90 = 0xFF;
            }
            if (D_80327A80 < now) {
                D_80327A68 = 1;
                D_80327A91 = 0xFF;
            }
            if (D_80327A88 < now) {
                D_80327A68 = 2;
                D_80327A92 = 0xFF;
            }
            delta = now - D_80327A60;
            D_80327B28 = delta;
            magnitude = (f32) delta;
            var_a0_11 = D_80327A6C;
            temp_f2_18 = (s32) (magnitude / 66666.0f);
            D_80327A70 = temp_f2_18;
            if (temp_f2_18 < var_a0_11) {
                var_a0_11 = temp_f2_18;
            }
            D_80327A70 = var_a0_11;
            var_v0_7 = var_a0_11;
            if (var_v0_7 <= 0) {
                var_v0_7 = 1;
            }
            D_80327A70 = var_v0_7;
            introScreenDrawState0F();
            return;
        }
    case 0x10:
        if (D_80327A98 < now || D_80327B21 != 0) {
block_594:
block_595:
        D_803276E0 = 0x11;
        D_80327AB0 = 0;
        D_80327AA8 = (osGetTime() * 1000000ULL / D_80145DA0) + 0xA7D8C0ULL;
        D_80327AB8 = (osGetTime() * 1000000ULL / D_80145DA0);
        D_80327AC0 = (osGetTime() * 1000000ULL / D_80145DA0) + 0x2DC6C0ULL;
        D_80327AD0 = (osGetTime() * 1000000ULL / D_80145DA0) + 0x3D0900ULL;
        temp_ret_132 = osGetTime();
        D_80327ADA = 0;
        D_80327AD9 = 0;
        D_80327AD8 = 0;
        temp_ret_132 = temp_ret_132 * 1000000ULL / D_80145DA0;
        D_80327AC8 = temp_ret_132 + 0x5B8D80ULL;
        return;
        } else {
            if (now & 0x1111ULL) {
                D_80327AA0 = 0;
                D_80327AA1 = 0xFF;
            } else {
                D_80327AA0 = 0xFF;
                D_80327AA1 = 0;
            }
            introScreenDrawState10();
            return;
        }
    case 0x11:
        if (D_80327AA8 < now || D_80327B21 != 0) {
block_605:
block_606:
        D_80327B20 = 1;
        D_803276E0 = 0x12;
        D_80327AE0 = (osGetTime() * 1000000ULL / D_80145DA0) + 0xB71B00ULL;
        D_80327AF0 = (osGetTime() * 1000000ULL / D_80145DA0) + 0x1E8480ULL;
        D_80327AE8 = (osGetTime() * 1000000ULL / D_80145DA0) + 0x989680ULL;
        D_80327B10 = (osGetTime() * 1000000ULL / D_80145DA0);
        temp_ret_142 = osGetTime();
        D_80327AF8 = 0;
        D_80327AFC = 0;
        temp_ret_142 = temp_ret_142 * 1000000ULL / D_80145DA0;
        D_80327B18 = temp_ret_142 + 0x5B8D80ULL;
        return;
        } else {
            if (D_80327AC0 < now) {
                D_80327AB0 = 1;
                D_80327AD9 = 0xFF;
            }
            if (D_80327AC8 < now) {
                D_80327AB0 = 2;
                D_80327ADA = 0xFF;
            }
            if (now >= D_80327AC0 && D_80327AD0 >= now) {
                delta = D_80327AD0 - now;
                D_80327B28 = delta;
                magnitude = (f32) delta;
                ratio = magnitude / 1000000.0f;
                ratio = 1.0f - ratio;
                fade = ratio * 255.0f;
                D_80327AD9 = (u8) fade;
            }
            introScreenDrawState11();
            return;
        }
    case 0x12:
        if (D_80327B21 != 0) {
            D_80327AF8 += 1;
        }
        if (now >= D_80327AF0) {
            D_80327B00 = 0;
        } else {
            delta = D_80327AF0 - now;
            D_80327B28 = delta;
            magnitude = (f32) delta;
            ratio = magnitude / 2000000.0f;
            D_80327B00 = (s32) (ratio * 255.0f);
        }
        if (D_80327AE0 < now || D_80327AF8 >= 2) {
            D_80327B20 = 1;
            return;
        } else {
            if (D_80327AE8 < now) {
                delta = now - D_80327AE8;
                D_80327B28 = delta;
                magnitude = (f32) delta;
                ratio = magnitude / 2000000.0f;
                D_80327AFC = (s32) (ratio * 255.0f);
            }
            if (D_80327B10 < now) {
                D_80327B04 = 0xFF;
            }
            if (D_80327B18 < now) {
                D_80327AF8 = 1;
                D_80327B08 = 0xFF;
            }
            introScreenDrawState12();
            return;
        }
    }
}

s32 introScreenRun(void)
{
    Gfx *dl;
    Gfx *cmd;
    s32 next;
    s32 mask;

    introScreenUpdateState();
    while (D_80327B20 == 0) {
        flag802E17D0Set();
        flag802E17D0WaitClear();
        D_80327B20 = inputReadHoldFlagsC();
        frameInitTarget();
        D_803276D4 = D_803276D0 + D_803276D8 * 0x2200;
        if (D_80327B20 == 0) {
            introScreenDrawFrame(1.0f);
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
    if (D_80327B34 != -1) {
        soundStopSlot(D_80327B34);
        D_80327B34 = -1;
    }
    if (D_80327B38 != -1) {
        soundStopSlot(D_80327B38);
        D_80327B38 = -1;
    }
    cartWaitReady();
    D_80132EF0 = 0;
    if (((D_803276E0 == 4) | (D_803276E0 == 9)) || D_803276E0 == 14) {
        D_80132EF0 = 1;
        D_80327B4C = 0xF;
        D_80327B44 = 0;
        switch (D_803276E0) {
        case 4: gameModeSet80137904(1); break;
        case 9: gameModeSet80137904(2); break;
        case 14: gameModeSet80137904(3); break;
        }
        return 0xD;
    }
    if (D_80135770 != 0) {
        menuValuesReset800B9C80();
        return 0x10;
    }
    if (D_80327B20 == 2) {
        return 0x14;
    }
    return 0xB;
}
