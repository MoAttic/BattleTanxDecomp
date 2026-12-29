#include "include_asm.h"

#include "shared/bt_menu_render.h"
#include "game/sys_80076000.h"

void menuDrawLabel800D153C(void) {
    textSetColor(0xFFU, 0xFFU, 0xFFU, 0xFFU);
    textSetPosition(0x2E, 0x3A);
    textDrawString(&D_8037A174, &D_80073C8C);
}

#include "shared/bt_menu_render.h"
#include "game/sys_80076000.h"

void menuDrawLabel800D158C(void) {
    textSetColor(0xFFU, 0xFFU, 0xFFU, 0xFFU);
    textSetPosition(0x2E, 0x46);
    textDrawString(&D_8037A174, &D_80073C94);
}

#include "shared/bt_menu_render.h"
#include "game/sys_80076000.h"

void menuDrawLabel800D15DC(void) {
    textSetColor(0xFFU, 0xFFU, 0xFFU, 0xFFU);
    textSetPosition(0x2E, 0x52);
    textDrawString(&D_8037A174, &D_80073C9C);
}

#include "shared/bt_menu_render.h"
#include "game/sys_80076000.h"

void menuDrawLabel800D162C(void) {
    textSetColor(0xFFU, 0xFFU, 0xFFU, 0xFFU);
    textSetPosition(0x2E, 0x6A);
    textDrawString(&D_8037A174, &D_80073CA8);
}

#include "shared/bt_menu_render.h"
#include "game/sys_80076000.h"

void menuDrawLabel800D167C(void) {
    textSetColor(0xFFU, 0xFFU, 0xFFU, 0xFFU);
    textSetPosition(0x2E, 0x6A);
    textDrawString(&D_8037A174, &D_80073CBC);
}

#include "shared/bt_menu_render.h"
#include "game/sys_80076000.h"

void menuDrawLabel800D16CC(void) {
    textSetColor(0xFFU, 0xFFU, 0xFFU, 0xFFU);
    textSetPosition(0x2E, 0x6A);
    textDrawString(&D_8037A174, &D_80073CC8);
}

#include "shared/bt_menu_render.h"
#include "game/sys_80076000.h"

void menuDrawLabel800D171C(void) {
    textSetColor(0xFFU, 0xFFU, 0xFFU, 0xFFU);
    textSetPosition(0x2E, 0x6A);
    textDrawString(&D_8037A174, &D_80073CDC);
}

void menuDrawValueWhite6A(s32 value) {
    textSetColor(0xFF, 0xFF, 0xFF, 0xFF);
    textSetPosition(0x10C, 0x6A);
    textDrawNumberDigits(&D_8037A174, value);
}
#include "shared/bt_menu_render.h"
#include "game/sys_80076000.h"

void menuDrawLabel800D17D4(void) {
    textSetColor(0xFFU, 0xFFU, 0xFFU, 0xFFU);
    textSetPosition(0x2E, 0x6A);
    textDrawString(&D_8037A174, &D_80073CEC);
}

#include "shared/bt_menu_render.h"
#include "game/sys_80076000.h"

void menuDrawLabel800D1824(void) {
    textSetColor(0xFFU, 0xFFU, 0xFFU, 0xFFU);
    textSetPosition(0x2E, 0x6A);
    textDrawString(&D_8037A174, &D_80073CF8);
}

#include "shared/bt_menu_render.h"
#include "game/sys_80076000.h"
#include <ultra64.h>
#include "shared/bt_gfx.h"

void menuDrawLabel800D1874(void) {
    textSetColor(0xFFU, 0xFFU, 0xFFU, 0xFFU);
    textSetPosition(0x2E, 0x5E);
    textDrawString(&D_8037A174, &D_80073D08);
}

void menuDrawRowLabel(s32 arg0, void *arg1) {
    textSetColor(0, 0xFF, 0, 0xFF);
    textSetPosition(0x2E, (arg0 * 0xC) + 0x3A);
    textDrawString(&D_8037A174, arg1);
}

void menuDrawValueYellow3A(s32 value) {
    textSetColor(0xFF, 0xFF, 0, 0xFF);
    textSetPosition(0x10C, 0x3A);
    textDrawNumberDigits(&D_8037A174, value);
}

#include "shared/bt_menu_render.h"
#include "game/sys_80076000.h"


void menuDrawValueWhite46(s32 value) {
    textSetColor(0xFF, 0xFF, 0xFF, 0xFF);
    textSetPosition(0x10C, 0x46);
    textDrawNumberDigits(&D_8037A174, value);
}

#include "game/sys_80076000.h"
#include "shared/bt_menu_render.h"
void menuDrawTimeLineA(s32 ticks) {
    char secondsText[8];
    char text[0x10];
    s32 seconds;
    s32 minutes;
    seconds = ticks / 30;
    minutes = seconds / 60;
    formatString(secondsText, D_80073D14, seconds % 60 + 100);
    formatString(text, D_80073D18, minutes, secondsText + 1);
    textSetColor(0xFF, 0xFF, 0xFF, 0xFF);
    textSetPosition(0xEC, 0x52);
    textDrawDigitAware(&D_8037A174, text);
}

void menuDrawTimeLineB(s32 ticks) {
    char secondsText[8];
    char text[0x10];
    s32 seconds;
    s32 minutes;
    seconds = ticks / 30;
    minutes = seconds / 60;
    formatString(secondsText, D_80073D14, seconds % 60 + 100);
    formatString(text, D_80073D18, minutes, secondsText + 1);
    textSetColor(0xFF, 0xFF, 0xFF, 0xFF);
    textSetPosition(0xEC, 0x5E);
    textDrawDigitAware(&D_8037A174, text);
}

#include "game/mapped_data.h"

/* The marks of the results screen: their picture, with its 16 colors in the 0x20 bytes in front of it. */
#define HUD_PICTURE ((u32)D_8037ADCC - 0x34 + D_8037ADCC[0])

/**
 * Draw a row of marks on the results screen, three in a line.
 * @param count how many |
 */
void hudSetupResultsRenderState(s32 count) {
    s32 i;

    if (count != 0) {
        gDPSetCombineMode(D_8037A174++, G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM);
        gDPSetTextureLUT(D_8037A174++, G_TT_RGBA16);
        gDPSetRenderMode(D_8037A174++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
        gDPSetPrimColor(D_8037A174++, 1, 1, 255, 255, 255, 255);
        gDPLoadTextureBlock_4b(D_8037A174++, HUD_PICTURE, G_IM_FMT_CI, 64, 32, 0, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_WRAP,
                               G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        gDPLoadTLUT_pal16(D_8037A174++, 0, HUD_PICTURE - 0x20);
        for (i = 0; i < count; i++) {
            s32 column = i % 3;
            s32 row = i / 3;
            s32 along = column * 75;
            s32 left = row * 3 + 46;
            s32 y = row * 2 + 120;
            s32 x = along + left;

            gSPTextureRectangle(D_8037A174++, x << 2, y << 2, (x + 50) << 2, (y + 17) << 2, 0, 0, 0, 0x400, 0x400);
        }
    }
}
