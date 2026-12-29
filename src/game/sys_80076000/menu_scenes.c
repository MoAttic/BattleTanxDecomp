#include "include_asm.h"

#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_800a9fc4.h"
#include <ultra64.h>
#include "span_1000/code_800aa098.h"

void menuCallSceneInit1(void) {
    fontInitTable(1);
}
#include "game/sys_80076000.h"
#include "shared/bt_menu_render.h"

inline void menuDrawTitleText(void) {
    gfxAppendFilledRect(&D_803276D4, 0, 0, 0x140, 0xF0, 0, 0, 0, 0xFF);
    gfxSetTextRenderState(&D_803276D4);
    textSetColor(0xC8, 0xC8, 0xC8, 0xFF);
    tableSelectIndex(1);
    textSetPosition(0, 0x55);
    textDrawStringCentered(&D_803276D4, &D_800731B0, 0, 0x140);
}

#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "shared/bt_span_1000_code_800f29f0.h"

/**
 * Show the title until the controllers are read: draw it each frame and look for the pads twice a second.
 * @return TODO
 */
s32 titleScreenRun(void) {
    u64 next;
    u64 now;

    fontInitTable(1);
    next = 0;
    do {
        do {
            frameInitTarget();
            D_803276D4 = D_803276D0 + D_803276D8 * (0x11000 / sizeof(Gfx));
            menuDrawTitleText();
            gSPEndDisplayList(D_803276D4++);
            frameCallList0(D_803276D0 + D_803276D8 * (0x11000 / sizeof(Gfx)));
            D_803276D8 = ++D_803276D8 < 3 ? D_803276D8 : 0;
            audioSlotsEnableAll();
            frameSubmitFramebuffer();
            now = osGetTime() * 1000000ULL / D_80145DA0;
        } while (now <= next);
        controllerSystemRescan();
        next = now + 500000;
    } while (D_80126714 == 0);
    return 0;
}

INCLUDE_ASM("span_1000", func_800AC2C8);
#include <PR/abi.h>
#include "shared/bt_span_1000_code_800abfd0.h"
#include "span_1000/code_800abfd0.h"



              /* size 0x0 */


void value803276E0Clear(void) {
    D_803276E0 = 0;
}

#include "game/cart_boot.h"

static inline void menuLoadScene(u8 *start, u8 *end, u32 capacity) {
    u32 size = end - start;

    cartDmaRead(start, D_auto_80327604, size);
    arithDecompressBlock(size, D_auto_80327604, capacity, D_803275F4);
}

static inline u64 menuTimeUsec(void) {
    return osGetTime() * 1000000ULL / D_80145DA0;
}

#ifdef NON_MATCHING
void introScreenUpdateState(void) {
    s32 music;

    D_80327B44 = 0;
    switch (D_803276E0) {
    case 0: menuLoadScene(&D_auto_B04B4B00, &D_auto_B04C1930, 240000); break;
    case 4: menuLoadScene(&D_auto_B04C1930, &D_auto_B04E46E0, 240000); break;
    case 9: menuLoadScene(&D_auto_B04E46E0, &D_auto_B050D930, 300000); break;
    case 14: menuLoadScene(&D_auto_B050D930, &D_auto_B0533870, 240000); break;
    }
    fontInitTable(1);
    D_80327B21 = D_80327B20 = 0;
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
        D_80327800 = menuTimeUsec() + 9000000;
        D_8032780B = D_8032780A = D_80327809 = D_80327808 = 0;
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
        D_80327918 = menuTimeUsec() + 6000000;
        D_80327920 = D_80327921 = D_80327922 = 0;
        D_803278F0 = 0;
        if (D_80327B34 != -1) {
            soundStopSlot(D_80327B34);
            D_80327B34 = -1;
        }
        music = 11;
        break;
    case 14:
        D_803276E0 = 15;
        D_80327A6C = stringLength((u8 *)&D_80132C9C);
        D_80327A60 = menuTimeUsec();
        D_80327A58 = menuTimeUsec() + 9000000;
        D_80327A78 = menuTimeUsec();
        D_80327A80 = menuTimeUsec() + 3000000;
        D_80327A88 = menuTimeUsec() + 6000000;
        D_80327A92 = D_80327A91 = D_80327A90 = 0;
        D_80327A68 = 0;
        music = 6;
        break;
    default:
        return;
    }
    gameMusicStop();
    audioForwardCall80079C20(music);
    musicSetVolume((s16)((u32)D_80125794 << 12));
}
#else
INCLUDE_ASM("span_1000", introScreenUpdateState);
#endif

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

#ifdef NON_MATCHING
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
#else
INCLUDE_ASM("span_1000", introScreenDrawState12);
#endif
