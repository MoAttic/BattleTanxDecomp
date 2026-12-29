#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "game/saved_settings.h"
#include "sdk/format_calls.h"
#include "game/rom_span.h"
#include "include_asm.h"

void screenLoadImage9(void) {
    s32 var_v1;
    u32 temp_s0;

    temp_s0 = &D_auto_B03EA970 - &D_auto_B03DFD10;
    cartDmaRead(&D_auto_B03DFD10, D_803DA800, temp_s0);
    arithDecompressBlock(temp_s0, D_803DA800, 0x25800U, D_803275F4);
    fontInitTable(1U);
    if (D_80134E5C == 0) {
        D_80328410 = 0x1C;
        return;
    }
    var_v1 = 8;
    if (D_80134E58 >= 3) {
        var_v1 = 6;
    }
    D_80328410 = var_v1;
}
#include "game/results_display.h"

s32 indexScreenDraw(f32 unused) {
    s32 mode;
    s32 i, j;
    s32 map;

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
    gDPSetPrimColor(D_803276D4++, 1, 1, 255, 255, 255, 255);
    gDPLoadTLUT_pal256(D_803276D4++, SCREEN_PICTURE(12));
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 6; j++) {
            gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(12) + 0x200), 2, 1, 64, 64, 32, 32, j * 64, i * 64, 64, 64, 0, 0,
                                     1.0f, 1.0f);
        }
    }
    SCREEN_DRAW_PICTURE(4, 22, 14, 276, 8)
    SCREEN_DRAW_PICTURE(1, 22, 57, 276, 8)
    SCREEN_DRAW_PICTURE(1, 22, 217, 276, 8)
    SCREEN_DRAW_PICTURE(2, 22, 22, 8, 195)
    SCREEN_DRAW_PICTURE(3, 290, 22, 8, 195)
    gDPSetRenderMode(D_803276D4++, 0x504240, 0);
    SCREEN_DRAW_PICTURE(14, 42, 78, 209, 127)
    SCREEN_DRAW_PICTURE(13, 31, 25, 256, 25)
    gDPSetCombine(D_803276D4++, 0x119623, 0xFF2FFFFF);
    map = D_auto_80135570[D_8013566C];
    if (map != -1) {
        gDPSetPrimColor(D_803276D4++, 1, 1, 255, 255, 255, 255);
        SCREEN_DRAW_PICTURE(D_auto_8013555C[map], 223, 149, 64, 64)
        gDPLoadTLUT_pal256(D_803276D4++, SCREEN_PICTURE(11));
        for (i = 0; i < D_80328410; i++) {
            if (D_auto_80135570[i] == map) {
                if (i == D_8013566C) {
                    gDPSetPrimColor(D_803276D4++, 1, 1, 200, 200, 200, 255);
                } else {
                    gDPSetPrimColor(D_803276D4++, 1, 1, 80, 80, 80, 255);
                }
                gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(11) + 0x200), 2, 1, 6, 6, 32, 32, D_auto_801355E4[i][0] + 223,
                                         D_auto_801355E4[i][1] + 149, 6, 6, 0, 0, 1.0f, 1.0f);
            }
        }
    }
    gfxSetTextRenderState((Gfx **)&D_803276D4);
    textSetColor(255, 170, 0, 255);
    tableSelectIndex(3);
    textSetPosition(223, 135);
    switch (D_auto_801355F4[D_8013566C]) {
    case 0:
        textDrawStringCentered(&D_803276D4, "Easy", 223, 287);
        break;
    case 1:
        textDrawStringCentered(&D_803276D4, "Medium", 223, 287);
        break;
    case 2:
        textDrawStringCentered(&D_803276D4, "Hard", 223, 287);
        break;
    }
    tableSelectIndex(3);
    textSetPosition(34, 66);
    textDrawString((s32 *)&D_803276D4, D_801354EC[D_8013566C]);
    gDPSetCombine(D_803276D4++, 0xFFFFFF, 0xFFFCF279);
    gDPSetTextureLUT(D_803276D4++, G_TT_RGBA16);
    gDPSetCombine(D_803276D4++, 0x119623, 0xFF2FFFFF);
    gDPLoadTLUT_pal256(D_803276D4++, SCREEN_PICTURE(10));
    for (i = 0; i < D_80328410; i++) {
        if (i == D_8013566C) {
            gDPSetPrimColor(D_803276D4++, 1, 1, 200, 200, 200, 255);
        } else {
            gDPSetPrimColor(D_803276D4++, 1, 1, 80, 80, 80, 255);
        }
        gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(10) + 0x200), 2, 1, 8, 7, 32, 32, D_auto_801352CC[i][0],
                                 D_auto_801352CC[i][1], 8, 7, 0, 0, 1.0f, 1.0f);
    }
    gfxSetTextRenderState((Gfx **)&D_803276D4);
    textSetColor(200, 200, 200, 255);
    tableSelectIndex(3);
    textSetPosition(49, 206);
    textDrawString((s32 *)&D_803276D4, "HELP");
    mode = tableSelectMode(0);
    if (D_80327614) {
        gfxAppendFilledRect(&D_803276D4, 62, 76, 195, 85, 0, 0, 0, 200);
        gDPSetCombine(D_803276D4++, 0xFFFFFF, 0xFFFCF279);
        gDPSetTextureLUT(D_803276D4++, G_TT_RGBA16);
        gDPSetRenderMode(D_803276D4++, 0x504240, 0);
        SCREEN_DRAW_PICTURE(7, 71, 86, 9, 9)
        SCREEN_DRAW_PICTURE(9, 84, 86, 9, 9)
        SCREEN_DRAW_PICTURE(1, 84, 101, 9, 9)
        SCREEN_DRAW_PICTURE(11, 84, 116, 9, 9)
        SCREEN_DRAW_PICTURE(12, 84, 146, 9, 9)
        gfxSetTextRenderState((Gfx **)&D_803276D4);
        textSetColor(200, 200, 20, 160);
        tableSelectIndex(3);
        textSetPosition(103, 86);
        textDrawString((s32 *)&D_803276D4, "HIGHLIGHT TERRITORY");
        textSetPosition(103, 101);
        textDrawString((s32 *)&D_803276D4, "PREVIOUS SCREEN");
        textSetPosition(103, 116);
        textDrawString((s32 *)&D_803276D4, "SELECT");
        textSetPosition(103, 146);
        textDrawString((s32 *)&D_803276D4, "EXIT HELP");
    }
    gDPSetCombine(D_803276D4++, 0xFFFFFF, 0xFFFCF279);
    gDPSetTextureLUT(D_803276D4++, G_TT_RGBA16);
    gDPSetRenderMode(D_803276D4++, 0x504240, 0);
    SCREEN_DRAW_PICTURE(12, 36, 206, 9, 9)
    return tableSelectMode(mode);
}

/**
 * Run the password and level selection until it is left. Entries that stand for no unit move to the end.
 * @return TODO
 */
s32 indexScreenRun(void) {
    s32 size;
    u8 result = 0;
    s32 i, next, value;

    size = loadRomSpan((u8 *)&D_auto_B03DFD10, (u8 *)&D_auto_B03EA970, D_803DA800);
    arithDecompressBlock(size, D_803DA800, 0x25800, D_803275F4);
    fontInitTable(1);
    if (D_80134E5C == 0) {
        D_80328410 = 28;
    } else {
        D_80328410 = D_80134E58 >= 3 ? 6 : 8;
    }
    while (!result) {
        flag802E17D0Set();
        flag802E17D0WaitClear();
        result = menuHandleIndexInput();
        frameInitTarget();
        D_803276D4 = D_803276D0 + D_803276D8 * 0x2200;
        indexScreenDraw(1.0f);
        gSPEndDisplayList(D_803276D4++);
        frameCallList0(D_803276D0 + D_803276D8 * 0x2200);
        D_803276D8 = (D_803276D8 + 1 < 3) ? D_803276D8 + 1 : 0;
        audioSlotsEnableAll();
        frameSubmitFramebuffer();
    }
    if (result == 1) {
        if (D_80134E5C == 0) {
            menuSelectionReset();
            if (D_auto_80135767) {
                ((SavedSettings *)D_80134E78)->level = D_80135674;
            }
        } else {
            for (i = 0; i < D_803283C4; i++) {
                value = D_80328400[i];
                if (value == 4) {
                    next = i + 1;
                    next += D_80328400[next] == 4;
                    D_80328400[i] = D_80328400[next];
                    D_80134020[i] = D_80134020[next];
                    D_80328400[next] = value;
                }
            }
        }
        return 11;
    }
    return D_80134E5C == 4 ? 7 : 4;
}

#include <ultra64.h>
#include "game/sys_80076000.h"
#include "span_1000/code_800abfd0.h"
s32 menuHandleIndexInput(void)
{
    s32 buttons;
    s32 result;
    s32 delta;
    s32 index;
    buttons = menuRepeatUpdate(0, 0);
    D_80327614 ^= buttons & 0x80;
    if (D_80327614 != 0) {
        return 0;
    }
    result = 0;
    delta = 0;
    if (buttons & 2) {
        delta = -1;
        soundSlot26Volume6200();
    }
    if (buttons & 4) {
        delta++;
        soundSlot26Volume6200();
    }
    index = D_8013566C += delta;
    if (index < 0) {
        index = D_80328410 - 1;
    }
    D_8013566C = index;
    if (index >= D_80328410) {
        index = 0;
    }
    D_8013566C = index;
    if (buttons & 0x50) {
        result = 1;
        D_80135674 = D_801352B0[index];
    }
    if (buttons & 0x20) {
        result = 2;
    }
    return result;
}

INCLUDE_ASM("span_1000", func_800DAD5C);
