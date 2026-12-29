#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "game/rom_span.h"
#include "game/saved_settings.h"
#include "shared/bt_span_1000_code_800f29f0.h"
#include "include_asm.h"

void screenLoadImage7(void) {
    u32 temp_s0;

    temp_s0 = &D_auto_B03DC430 - D_B03D6940;
    D_auto_80327ED8 = -1;
    D_80327EE4 = -1;
    D_auto_80327EEC = 0xFF;
    D_auto_80327ED0 = 0;
    D_auto_80327ED4 = 0;
    D_auto_80327EDC = 0;
    D_auto_80327EE0 = 0;
    D_80327EE8 = 0;
    D_80327EF0 = 0xF;
    cartDmaRead(D_B03D6940, D_803DA800, temp_s0);
    arithDecompressBlock(temp_s0, D_803DA800, 0x25800U, D_803275F4);
    menuLoadBundleForDigit();
    fontInitTable(1U);
}
#include "game/menu_graphics.h"

/* Draw a picture of the screen file, made larger. */
#define SCREEN_DRAW_LARGER(index, x, y, width, height, drawnWidth, drawnHeight) \
    gDPLoadTLUT_pal256(D_803276D4++, SCREEN_PICTURE(index)); \
    gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(index) + 0x200), 2, 1, width, height, 32, 32, x, y, drawnWidth, drawnHeight, \
                             0, 0, 0.8f, 0.8f);

s32 digitScreenDraw(f32 unused) {
    s32 mode;
    s32 i, j;
    s32 icon;
    s32 width, left;

    gDPPipeSync(D_803276D4++);
    gDPSetCycleType(D_803276D4++, G_CYC_1CYCLE);
    gDPSetCombine(D_803276D4++, 0xFFFFFF, 0xFFFCF279);
    gDPSetRenderMode(D_803276D4++, 0x0F0A4000, 0);
    gDPSetTexturePersp(D_803276D4++, G_TP_NONE);
    gDPSetTextureLOD(D_803276D4++, G_TL_TILE);
    gDPSetTextureFilter(D_803276D4++, G_TF_POINT);
    gDPSetTextureConvert(D_803276D4++, G_TC_FILT);
    gDPSetTextureLUT(D_803276D4++, G_TT_RGBA16);
    gDPSetCombine(D_803276D4++, 0xFFFFFF, 0xFFFCF279);
    gDPSetTextureLUT(D_803276D4++, G_TT_RGBA16);
    gDPLoadTLUT_pal256(D_803276D4++, SCREEN_PICTURE(29));
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 6; j++) {
            gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(29) + 0x200), 2, 1, 64, 64, 32, 32, j * 64, i * 64, 64, 64, 0, 0,
                                     1.0f, 1.0f);
        }
    }
    gDPSetRenderMode(D_803276D4++, 0x504240, 0);
    D_auto_80327EEC += D_80327EF0;
    if (D_auto_80327EEC >= 256) {
        D_auto_80327EEC = 255;
    }
    if (D_auto_80327EEC < 0) {
        D_auto_80327EEC = 0;
    }
    gDPSetTextureFilter(D_803276D4++, G_TF_BILERP);
    gDPSetCombine(D_803276D4++, 0x119623, 0xFF2FFFFF);
    angleSin((u16)((u16)D_80133FE0 << 8));
    gDPSetPrimColor(D_803276D4++, 1, 1, 255, 255, 255, D_auto_80327EEC);
    mode = tableSelectMode(4);
    SCREEN_DRAW_LARGER(1, 30, 22, 129, 72, 162, 92)
    tableSelectMode(mode);
    gDPSetPrimColor(D_803276D4++, 1, 1, 255, 255, 255, 255 - D_auto_80327EEC);
    SCREEN_DRAW_LARGER(1, 30, 22, 129, 72, 162, 92)
    mode = tableSelectMode(4);
    gDPLoadTLUT_pal16(D_803276D4++, 0, SCREEN_PICTURE(3));
    gfxDrawTextureTileScaledAlt(&D_803276D4, (u8 *)(SCREEN_PICTURE(3) + 0xA0), (u8 *)SCREEN_PICTURE(3), 130, 51, 32, 32, 30, 32, 162, 63, 0, 0,
                                0.8f, 0.8f);
    D_80133FE0 = (u16)D_80133FE0 + 1;
    tableSelectMode(mode);
    icon = D_auto_80134A28[D_80134010[D_80327EE8]];
    if (icon) {
        SCREEN_DRAW_LARGER(icon, 164, 22, 23, 23, 28, 28)
    }
    icon = D_auto_80134A50[D_80134010[D_80327EE8]];
    if (icon) {
        SCREEN_DRAW_LARGER(icon, 136, 22, 23, 23, 28, 28)
    }
    gDPSetCombine(D_803276D4++, 0xFFFFFF, 0xFFFCF279);
    SCREEN_DRAW_PICTURE(12, 23, 14, 169, 8)
    SCREEN_DRAW_PICTURE(13, 23, 22, 7, 87)
    SCREEN_DRAW_PICTURE(6, 23, 109, 169, 7)
    gDPSetCombine(D_803276D4++, 0xFFFFFF, 0xFFFCF279);
    SCREEN_DRAW_PICTURE(14, 192, 22, 8, 87)
    SCREEN_DRAW_PICTURE(15, 192, 14, 106, 8)
    SCREEN_DRAW_PICTURE(16, 291, 22, 7, 94)
    SCREEN_DRAW_PICTURE(17, 192, 84, 99, 32)
    gDPLoadTLUT_pal256(D_803276D4++, SCREEN_PICTURE(26));
    gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(26) + 0x200), 2, 1, 30, 8, 32, 32, 259, 28, 30, 8, 0, 0, 1.0f, 1.0f);
    gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(26) + 0x200), 2, 1, 30, 8, 32, 32, 259, 42, 30, 8, 0, 0, 1.0f, 1.0f);
    gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(26) + 0x200), 2, 1, 30, 8, 32, 32, 259, 56, 30, 8, 0, 0, 1.0f, 1.0f);
    gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(26) + 0x200), 2, 1, 30, 8, 32, 32, 259, 70, 30, 8, 0, 0, 1.0f, 1.0f);
    SCREEN_DRAW_PICTURE(27, 202, 29, 55, 50)
    gfxAppendFilledRect(&D_803276D4, 260, 29, (s32)(D_auto_80134988[D_80134010[D_80327EE8]][0] * 28.0f), 6, 255, 0, 0, 255);
    gfxAppendFilledRect(&D_803276D4, 260, 43, (s32)(D_auto_80134988[D_80134010[D_80327EE8]][1] * 28.0f), 6, 255, 0, 0, 255);
    gfxAppendFilledRect(&D_803276D4, 260, 57, (s32)(D_auto_80134988[D_80134010[D_80327EE8]][2] * 28.0f), 6, 255, 0, 0, 255);
    gfxAppendFilledRect(&D_803276D4, 260, 71, (s32)(D_auto_80134988[D_80134010[D_80327EE8]][3] * 28.0f), 6, 255, 0, 0, 255);
    gDPSetCombine(D_803276D4++, 0xFFFFFF, 0xFFFCF279);
    SCREEN_DRAW_PICTURE(9, 210, 116, 88, 38)
    SCREEN_DRAW_PICTURE(10, 291, 116, 7, 38)
    SCREEN_DRAW_PICTURE(7, 23, 116, 7, 31)
    width = D_auto_80134030[D_80134010[D_80327EE8]];
    left = (172 - width) / 2;
    gDPSetRenderMode(D_803276D4++, 0x504240, 0);
    mode = tableSelectMode(4);
    SCREEN_DRAW_PICTURE(6, left + 33, 121, width, 21)
    tableSelectMode(mode);
    gDPSetTextureLUT(D_803276D4++, G_TT_RGBA16);
    gDPSetCombine(D_803276D4++, 0xFFFFFF, 0xFFFCF279);
    SCREEN_DRAW_PICTURE(3, 23, 154, 7, 63)
    SCREEN_DRAW_PICTURE(4, 28, 217, 275, 8)
    SCREEN_DRAW_PICTURE(5, 291, 154, 7, 63)
    SCREEN_DRAW_PICTURE(8, 23, 147, 187, 7)
    gfxSetTextRenderState((Gfx **)&D_803276D4);
    tableSelectIndex(1);
    textSetColor(255, 191, 23, 255);
    textSetPosition(35, 160);
    textDrawLinesLeft(&D_803276D4, D_auto_80134960[D_80134010[D_80327EE8]], 5, 10, 0);
    gDPSetCombine(D_803276D4++, 0xFFFFFF, 0xFFFCF279);
    gDPSetTextureLUT(D_803276D4++, G_TT_RGBA16);
    gDPSetRenderMode(D_803276D4++, 0x504240, 0);
    mode = tableSelectMode(4);
    SCREEN_DRAW_PICTURE(2, 218, 93, 55, 55)
    return tableSelectMode(mode);
}

/**
 * Run the unit selection until it is left, then keep the chosen counts.
 * @return TODO
 */
s32 digitScreenRun(void) {
    s32 size;
    u8 result;
    s32 i;

    D_auto_80327ED8 = -1;
    D_80327EE4 = -1;
    D_auto_80327EEC = 0xFF;
    D_auto_80327ED0 = 0;
    D_auto_80327ED4 = 0;
    D_auto_80327EDC = 0;
    D_auto_80327EE0 = 0;
    D_80327EE8 = 0;
    D_80327EF0 = 15;
    size = loadRomSpan((u8 *)D_B03D6940, (u8 *)&D_auto_B03DC430, D_803DA800);
    arithDecompressBlock(size, D_803DA800, 0x25800, D_803275F4);
    menuLoadBundleForDigit();
    fontInitTable(1);
    do {
        flag802E17D0Set();
        flag802E17D0WaitClear();
        result = menuHandleDigitInput();
        frameInitTarget();
        D_803276D4 = D_803276D0 + D_803276D8 * 0x2200;
        digitScreenDraw(1.0f);
        gSPEndDisplayList(D_803276D4++);
        frameCallList0(D_803276D0 + D_803276D8 * 0x2200);
        D_803276D8 = (D_803276D8 + 1 < 3) ? D_803276D8 + 1 : 0;
        audioSlotsEnableAll();
        frameSubmitFramebuffer();
    } while (!result);
    for (i = 0; i < 4; i++) {
        D_80134020[i] = ((s32 *)&D_80133FE4)[D_80134010[i]];
    }
    if (result == 1) {
        if (D_80134E58 == 1 && D_80134E5C == 0) {
            saveSettingsInitDefaults();
            ((SavedSettings *)D_80134E78)->lives = D_80134020[0];
            if (D_auto_80135767) {
                return 8;
            }
        }
        return 11;
    }
    return 2;
}
#include <ultra64.h>
#include "game/sys_80076000.h"
#include "span_1000/code_800abfd0.h"
s32 menuHandleDigitInput(void);
s32 menuHandleDigitInput(void)
{
    s32 buttons;
    s32 result;
    s32 delta;
    s32 left;
    s32 right;
    s32 digit;
    s32 masked;
    u16 held;
    buttons = menuRepeatUpdate(0, 0);
    result = 0;
    held = buttons;
    if (buttons & 1) {
        D_80327EF0 = -D_80327EF0;
    }
    if (buttons & 8) {
        D_80327EF0 = -D_80327EF0;
    }
    left = (buttons & 2) > 0;
    right = (buttons & 4) > 0;
    delta = right - left;
    D_80134010[D_80327EE8] += delta;
    if (D_80135773 == 0 &&
        D_80134010[D_80327EE8] == 1) {
        D_80134010[D_80327EE8] = delta + 1;
    }
    digit = D_80134010[D_80327EE8];
    if (digit < 0) {
        digit = 9;
    }
    masked = -(digit < 10) & digit;
    D_80134010[D_80327EE8] = masked;
    menuLoadBundleForDigit();
    if (held & 0x50) {
        result = 1;
    }
    if (held & 0x20) {
        result = 2;
    }
    return result;
}

#include "game/cart_boot.h"




void menuLoadBundleForDigit(void) {
    s32 previousMode;
    u32 romStart;
    u32 size;
    s32 bundle;

    if (D_80134010[D_80327EE8] >= 10) {
        D_80134010[D_80327EE8] = 0;
    }
    if (D_80134010[D_80327EE8] != D_80327EE4) {
        previousMode = tableSelectMode(4);
        bundle = D_80134010[D_80327EE8];
        size = D_80134080[bundle] - D_80134058[bundle];
        romStart = D_80134058[bundle];
        cartDmaRead(romStart, D_803DA800, size);
        arithDecompressBlock(size, D_803DA800, 0x25800, D_803275F4);
        tableSelectMode(previousMode);
        D_80133FE0 = 0x40;
        D_80327EE4 = D_80134010[D_80327EE8];
    }
}

INCLUDE_ASM("span_1000", func_800C8204);
