#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "game/rom_span.h"
#include "game/saved_settings.h"
#include "shared/bt_span_1000_code_800f29f0.h"
#include "include_asm.h"
#include "game/menu_graphics.h"
#include "shared/bt_span_1000_code_8007963c.h"
#include <ultra64.h>
#include "span_1000/code_800abfd0.h"
#include "shared/bt_menu_render.h"
#include "shared/bt_span_1000_code_8007a470.h"

void screenLoadImage3(void) {
    u32 temp_s0;

    temp_s0 = &D_auto_B04B4B00 - &D_auto_B04B39B0;
    cartDmaRead(&D_auto_B04B39B0, D_803DA800, temp_s0);
    arithDecompressBlock(temp_s0, D_803DA800, 0x25800U, D_803275F4);
    fontInitTable(1U);
}
s32 textDrawStringRightAligned(Gfx **, s32 *, s32, s32);

#ifdef NON_MATCHING
static inline s32 sliderPlace(s32 value, s32 left) {
    return value * 13 + (D_auto_803275F8 + left);
}

s32 settingsScreenDraw(s32 unused) {
    s32 mode;
    s32 x;

    x = D_auto_803275F8;
    gfxAppendFilledRect(&D_803276D4, x < 0 ? 0 : x, 70, x + 320, 170, 0, 0, 0, 255);
    mode = tableSelectMode(0);
    gDPPipeSync(D_803276D4++);
    gDPSetCycleType(D_803276D4++, G_CYC_1CYCLE);
    gDPSetColorDither(D_803276D4++, G_CD_BAYER);
    gDPSetAlphaDither(D_803276D4++, 0x20);
    gDPSetRenderMode(D_803276D4++, 0x0F0A4000, 0);
    gDPSetCombine(D_803276D4++, 0xFFFFFF, 0xFFFCF279);
    gSPTexture(D_803276D4++, 0x1000, 0x1000, 0, G_TX_RENDERTILE, G_ON);
    gDPSetTexturePersp(D_803276D4++, G_TP_NONE);
    gDPSetTextureLOD(D_803276D4++, G_TL_TILE);
    gDPSetTextureDetail(D_803276D4++, G_TD_CLAMP);
    gDPSetTextureLUT(D_803276D4++, G_TT_RGBA16);
    if (D_auto_80327674) {
        SCREEN_DRAW_PICTURE(14, 0, 0, 320, 70)
    }
    gDPSetRenderMode(D_803276D4++, 0x504240, 0);
    SCREEN_DRAW_PICTURE(16, D_auto_803275F8, 57, 320, 183)
    tableSelectMode(mode);
    SCREEN_DRAW_PICTURE(3, D_auto_803275F8 + 105, 22, 113, 30)
    SCREEN_DRAW_PICTURE(4, D_auto_803275F8 + 51, 86, 109, 9)
    SCREEN_DRAW_PICTURE(5, D_auto_803275F8 + 51, 103, 109, 9)
    gfxSetTextRenderState((Gfx **)&D_803276D4);
    tableSelectIndex(2);
    MENU_ROW_COLOR(D_80134E60 == 0)
    textDrawStringRightAligned(&D_803276D4, &D_800737C0, D_auto_803275F8 + 290, 86);
    MENU_ROW_COLOR(D_80134E60 == 1)
    textDrawStringRightAligned(&D_803276D4, &D_800737CC, D_auto_803275F8 + 290, 103);
    MENU_ROW_COLOR(D_80134E60 == 2)
    textDrawStringRightAligned(&D_803276D4, &D_800737DC, D_auto_803275F8 + 290, 120);
    MENU_ROW_COLOR(D_80134E60 == 3)
    textDrawStringRightAligned(&D_803276D4, &D_800737E8, D_auto_803275F8 + 290, 137);
    MENU_ROW_COLOR(D_80134E60 == 4)
    textDrawStringRightAligned(&D_803276D4, &D_800737F4, D_auto_803275F8 + 290, 154);
    MENU_ROW_COLOR(D_80134E60 == 5)
    textDrawStringRightAligned(&D_803276D4, &D_80073804, D_auto_803275F8 + 290, 171);
    MENU_ROW_COLOR(D_80134E60 == 6)
    textDrawStringRightAligned(&D_803276D4, &D_80073814, D_auto_803275F8 + 290, 188);
    MENU_ROW_COLOR(D_80134E60 == 7)
    textDrawStringRightAligned(&D_803276D4, &D_80073824, D_auto_803275F8 + 290, 205);
    gDPSetCombine(D_803276D4++, 0xFFFFFF, 0xFFFCF279);
    gDPSetTextureLUT(D_803276D4++, G_TT_RGBA16);
    x = sliderPlace(D_80125790, 54);
    if (D_80134E60 == 0) {
        SCREEN_DRAW_PICTURE(2, x, 85, 8, 13)
    } else {
        SCREEN_DRAW_PICTURE(1, x, 85, 8, 13)
    }
    x = sliderPlace(D_80125794, 54);
    if (D_80134E60 == 1) {
        SCREEN_DRAW_PICTURE(2, x, 102, 8, 13)
    } else {
        SCREEN_DRAW_PICTURE(1, x, 102, 8, 13)
    }
    gfxSetTextRenderState((Gfx **)&D_803276D4);
    textSetColor(255, 170, 0, 255);
    switch (D_80134E64) {
    case 0:
        textDrawStringRightAligned(&D_803276D4, &D_80073838, D_auto_803275F8 + 130, 120);
        break;
    case 1:
        textDrawStringRightAligned(&D_803276D4, &D_80073840, D_auto_803275F8 + 130, 120);
        break;
    case 2:
        textDrawStringRightAligned(&D_803276D4, &D_80073848, D_auto_803275F8 + 130, 120);
        break;
    }
    if (D_80134E65) {
        textDrawStringRightAligned(&D_803276D4, &D_80073850, D_auto_803275F8 + 130, 137);
    } else {
        textDrawStringRightAligned(&D_803276D4, &D_80073854, D_auto_803275F8 + 130, 137);
    }
    if (D_80134E66) {
        textDrawStringRightAligned(&D_803276D4, &D_80073850, D_auto_803275F8 + 130, 154);
    } else {
        textDrawStringRightAligned(&D_803276D4, &D_80073854, D_auto_803275F8 + 130, 154);
    }
    if (D_80134E67) {
        textDrawStringRightAligned(&D_803276D4, &D_80073850, D_auto_803275F8 + 130, 171);
    } else {
        textDrawStringRightAligned(&D_803276D4, &D_80073854, D_auto_803275F8 + 130, 171);
    }
    if (D_80134E69) {
        textDrawStringRightAligned(&D_803276D4, &D_80073850, D_auto_803275F8 + 130, 188);
    } else {
        textDrawStringRightAligned(&D_803276D4, &D_80073854, D_auto_803275F8 + 130, 188);
    }
    textSetColor(200, 200, 200, 255);
    tableSelectIndex(3);
    textSetPosition(D_auto_803275F8 + 49, 206);
    textDrawString((s32 *)&D_803276D4, &D_auto_80073858);
    mode = tableSelectMode(0);
    if (D_80327614) {
        gfxAppendFilledRect(&D_803276D4, 62, 76, 195, 102, 0, 0, 0, 200);
        gDPSetCombine(D_803276D4++, 0xFFFFFF, 0xFFFCF279);
        gDPSetTextureLUT(D_803276D4++, G_TT_RGBA16);
        gDPSetRenderMode(D_803276D4++, 0x504240, 0);
        SCREEN_DRAW_PICTURE(13, 71, 86, 9, 9)
        SCREEN_DRAW_PICTURE(2, 84, 86, 9, 9)
        SCREEN_DRAW_PICTURE(7, 71, 101, 9, 9)
        SCREEN_DRAW_PICTURE(9, 84, 101, 9, 9)
        SCREEN_DRAW_PICTURE(1, 84, 116, 9, 9)
        SCREEN_DRAW_PICTURE(11, 84, 131, 9, 9)
        SCREEN_DRAW_PICTURE(12, 84, 161, 9, 9)
        gfxSetTextRenderState((Gfx **)&D_803276D4);
        textSetColor(200, 200, 20, 160);
        tableSelectIndex(3);
        textSetPosition(118, 86);
        textDrawString((s32 *)&D_803276D4, &D_80073860);
        textSetPosition(118, 101);
        textDrawString((s32 *)&D_803276D4, &D_80073874);
        textSetPosition(118, 116);
        textDrawString((s32 *)&D_803276D4, &D_80073884);
        textSetPosition(118, 131);
        textDrawString((s32 *)&D_803276D4, &D_auto_80073894);
        textSetPosition(118, 161);
        textDrawString((s32 *)&D_803276D4, &D_8007389C);
    }
    gDPSetCombine(D_803276D4++, 0xFFFFFF, 0xFFFCF279);
    gDPSetTextureLUT(D_803276D4++, G_TT_RGBA16);
    gDPSetRenderMode(D_803276D4++, 0x504240, 0);
    SCREEN_DRAW_PICTURE(12, D_auto_803275F8 + 36, 206, 9, 9)
    return tableSelectMode(mode);
}
#else
INCLUDE_ASM("span_1000", settingsScreenDraw);
#endif

/**
 * Run the settings screen until it is left, then draw three more frames. The result is the next screen.
 * @return the number of the screen to show next
 */
s32 settingsScreenRun(void) {
    s32 size;
    s32 result;
    s32 i;

    size = loadRomSpan(&D_auto_B04B39B0, &D_auto_B04B4B00, D_803DA800);
    arithDecompressBlock(size, D_803DA800, 0x25800, D_803275F4);
    fontInitTable(1);
    do {
        flag802E17D0Set();
        flag802E17D0WaitClear();
        result = menuHandleSettingsInput();
        frameInitTarget();
        D_803276D4 = D_803276D0 + D_803276D8 * 0x2200;
        settingsScreenDraw(D_803276D8);
        gSPEndDisplayList(D_803276D4++);
        frameCallList0(D_803276D0 + D_803276D8 * 0x2200);
        D_803276D8 = (D_803276D8 + 1 < 3) ? D_803276D8 + 1 : 0;
        audioSlotsEnableAll();
        frameSubmitFramebuffer();
    } while ((result & 0xFF) == 0);
    for (i = 0; i < 3; i++) {
        frameInitTarget();
        D_803276D4 = D_803276D0 + D_803276D8 * 0x2200;
        settingsScreenDraw(D_803276D8);
        gSPEndDisplayList(D_803276D4++);
        frameCallList0(D_803276D0 + D_803276D8 * 0x2200);
        D_803276D8 = (D_803276D8 + 1 < 3) ? D_803276D8 + 1 : 0;
        audioSlotsEnableAll();
        frameSubmitFramebuffer();
    }
    return (result & 0xFF) == 2 ? 6 : 2;
}

s32 menuHandleSettingsInput(void)
{
    s32 buttons;
    s32 result;
    s32 delta;
    s32 value;
    buttons = menuRepeatUpdate(0, 0);
    D_80327614 ^= buttons & 0x80;
    if (D_80327614 != 0) {
        return 0;
    }
    result = 0;
    delta = 0;
    if (buttons & 1) {
        delta = -1;
        soundSlot26Volume4AAA();
    }
    if (buttons & 8) {
        delta++;
        soundSlot26Volume4AAA();
    }
    D_80134E60 += delta;
    if (D_80134E60 < 0) {
        D_80134E60 = 7;
    }
    if (D_80134E60 >= 8) {
        D_80134E60 = 0;
    }
    delta = 0;
    if (buttons & 2) {
        delta = -1;
        soundSlot26Volume6200();
    }
    if (buttons & 4) {
        delta++;
        soundSlot26Volume6200();
    }
    switch (D_80134E60) {
    case 0:
        D_80125790 += delta;
        D_80125790 = (D_80125790 < 0) ? 0 : D_80125790;
        D_80125790 = (D_80125790 >= 8) ? 7 : D_80125790;
        soundSetMasterVolume((D_80125790 << 12) & 0xF000);
        break;
    case 1:
        D_80125794 += delta;
        D_80125794 = (D_80125794 < 0) ? 0 : D_80125794;
        D_80125794 = (D_80125794 >= 8) ? 7 : D_80125794;
        musicSetVolume((D_80125794 << 28) >> 16);
        break;
    case 2:
        D_80134E64 += delta;
        if (D_80134E64 == 0xFF) {
            D_80134E64 = 2;
        }
        if (D_80134E64 >= 3) {
            D_80134E64 = 0;
        }
        break;
    case 3:
        D_80134E65 = (D_80134E65 + delta) & 1;
        break;
    case 4:
        D_80134E66 = (D_80134E66 + delta) & 1;
        break;
    case 5:
        D_80134E67 = (D_80134E67 + delta) & 1;
        break;
    case 6:
        D_80134E69 = (D_80134E69 + delta) & 1;
        break;
    case 7:
        if (buttons & 0x54) {
            result = 2;
        }
        break;
    }
    if (buttons & 0x20) {
        result = 1;
    }
    return result;
}

INCLUDE_DATA("span_1000", D_800738E8);
