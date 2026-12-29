#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "game/cart_boot.h"
#include "game/saved_settings.h"
#include "shared/bt_span_1000_code_800f29f0.h"
#include "include_asm.h"
#include "game/menu_graphics.h"
#include <ultra64.h>
#include "span_1000/code_800abfd0.h"
#include "shared/bt_menu_render.h"

inline void screenLoadImage2(void)
{
    u32 size = D_B049DCD0 - D_B049C740;

    if (size <= 0x3A980) {
        cartDmaRead((u32)D_B049C740, D_803275F4, size);
        fontInitTable(1);
        D_80327F40 = 0;
        D_80327F44 = 1;
        audioForwardCall80079C20(6);
        musicSetVolume((D_80125794 << 28) >> 16);
    }
}

void optionsScreenDraw(s32 unused) {
    s32 mode;

    gDPPipeSync(D_803276D4++);
    gDPSetCycleType(D_803276D4++, G_CYC_1CYCLE);
    gDPSetCombine(D_803276D4++, 0xFFFFFF, 0xFFFCF279);
    gDPSetRenderMode(D_803276D4++, 0x0F0A4000, 0);
    gDPSetTexturePersp(D_803276D4++, G_TP_NONE);
    gDPSetTextureLOD(D_803276D4++, G_TL_TILE);
    gDPSetTextureFilter(D_803276D4++, G_TF_POINT);
    gDPSetTextureConvert(D_803276D4++, G_TC_FILT);
    gDPSetTextureLUT(D_803276D4++, G_TT_RGBA16);
    gfxAppendFilledRect(&D_803276D4, D_auto_803275F8 < 0 ? 0 : D_auto_803275F8, 70, D_auto_803275F8 + 320, 170, 0, 0, 0, 255);
    gDPSetCombine(D_803276D4++, 0xFFFFFF, 0xFFFCF279);
    gDPSetTextureLUT(D_803276D4++, G_TT_RGBA16);
    mode = tableSelectMode(0);
    if (D_auto_80327674) {
        SCREEN_DRAW_PICTURE(14, 0, 0, 320, 70)
    }
    gDPSetRenderMode(D_803276D4++, 0x504240, 0);
    SCREEN_DRAW_PICTURE(15, D_auto_803275F8, 57, 320, 183)
    tableSelectMode(mode);
    SCREEN_DRAW_PICTURE(1, D_auto_803275F8 + 77, 22, 166, 30)
    gfxSetTextRenderState((Gfx **)&D_803276D4);
    tableSelectIndex(2);
    MENU_ROW_COLOR(D_80134E54 == 0)
    textSetPosition(D_auto_803275F8 + 52, 79);
    textDrawString((s32 *)&D_803276D4, "Players");
    MENU_ROW_COLOR(D_80134E54 == 1)
    textSetPosition(D_auto_803275F8 + 52, 96);
    textDrawString((s32 *)&D_803276D4, "Playmode");
    MENU_ROW_COLOR(D_80134E54 == 2)
    textSetPosition(D_auto_803275F8 + 52, 113);
    textDrawString((s32 *)&D_803276D4, "Options");
    MENU_ROW_COLOR(D_80134E54 == 4)
    textSetPosition(D_auto_803275F8 + 52, 147);
    textDrawString((s32 *)&D_803276D4, "Input Code");
    if (D_80134E74 == 0 || D_80134E5C != 0) {
        textSetColor(64, 64, 64, 255);
    } else {
        MENU_ROW_COLOR(D_80134E54 == 5)
    }
    textSetPosition(D_auto_803275F8 + 52, 164);
    textDrawString((s32 *)&D_803276D4, "Load Game");
    MENU_ROW_COLOR(D_80134E54 == 6)
    textSetPosition(D_auto_803275F8 + 52, 181);
    textDrawString((s32 *)&D_803276D4, "Start Game");
    MENU_ROW_COLOR(D_80134E54 == 3)
    textSetPosition(D_auto_803275F8 + 52, 130);
    textDrawString((s32 *)&D_803276D4, "Credits");
    textSetColor(255, 170, 0, 255);
    textSetPosition(D_auto_803275F8 + 184, 79);
    textDrawNumberReversed(&D_803276D4, D_80134E58);
    textSetPosition(D_auto_803275F8 + 184, 96);
    textDrawString((s32 *)&D_803276D4, *(s32 *)((u8 *)&D_auto_80134E40 + D_80134E5C * 4));
    textSetColor(200, 200, 200, 255);
    tableSelectIndex(3);
    textSetPosition(D_auto_803275F8 + 49, 206);
    textDrawString((s32 *)&D_803276D4, "HELP");
    if (D_auto_80135766) {
        gDPLoadTLUT_pal16(D_803276D4++, 0, &D_auto_80134DE0);
        gDPLoadTextureBlock_4b(D_803276D4++, &D_auto_80134BE0, G_IM_FMT_CI, 64, 16, 0, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_WRAP,
                               G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        gSPTextureRectangle(D_803276D4++, (D_auto_803275F8 + 30) * 4, 60 * 4, (D_auto_803275F8 + 94) * 4, 76 * 4, G_TX_RENDERTILE, 0, 0,
                            1 << 10, 1 << 10);
    }
    mode = tableSelectMode(0);
    gfxSetTextRenderState((Gfx **)&D_803276D4);
    textSetColor(200, 200, 20, 160);
    tableSelectIndex(3);
    if (D_80327614) {
        gfxAppendFilledRect(&D_803276D4, 62, 76, 195, 85, 0, 0, 0, 200);
        gDPSetCombine(D_803276D4++, 0xFFFFFF, 0xFFFCF279);
        gDPSetTextureLUT(D_803276D4++, G_TT_RGBA16);
        gDPSetRenderMode(D_803276D4++, 0x504240, 0);
        SCREEN_DRAW_PICTURE(13, 86, 86, 9, 9)
        SCREEN_DRAW_PICTURE(2, 99, 86, 9, 9)
        SCREEN_DRAW_PICTURE(7, 86, 101, 9, 9)
        SCREEN_DRAW_PICTURE(9, 99, 101, 9, 9)
        SCREEN_DRAW_PICTURE(11, 99, 116, 9, 9)
        SCREEN_DRAW_PICTURE(12, 99, 146, 9, 9)
        gfxSetTextRenderState((Gfx **)&D_803276D4);
        textSetColor(200, 200, 20, 160);
        tableSelectIndex(3);
        textSetPosition(118, 86);
        textDrawString((s32 *)&D_803276D4, "HIGHLIGHT OPTION");
        textSetPosition(118, 101);
        textDrawString((s32 *)&D_803276D4, "CHANGE OPTION");
        textSetPosition(118, 116);
        textDrawString((s32 *)&D_803276D4, "SELECT");
        textSetPosition(118, 146);
        textDrawString((s32 *)&D_803276D4, "EXIT HELP");
    }
    gDPSetCombine(D_803276D4++, 0xFFFFFF, 0xFFFCF279);
    gDPSetTextureLUT(D_803276D4++, G_TT_RGBA16);
    gDPSetRenderMode(D_803276D4++, 0x504240, 0);
    SCREEN_DRAW_PICTURE(12, D_auto_803275F8 + 36, 206, 9, 9)
    tableSelectMode(mode);
}

#include "shared/bt_menu_render.h"
void optionsScreenDraw(s32);

/**
 * Run the options until they are left, then draw three more frames and prepare the choice.
 * @return TODO
 */
s32 optionsScreenRun(void) {
    s32 next = 2;
    s32 i;
    u8 done;
    s32 shown;

    screenLoadImage2();
    shown = 1;
    do {
        flag802E17D0Set();
        flag802E17D0WaitClear();
        done = menuHandleOptionsInput();
        frameInitTarget();
        D_803276D4 = D_803276D0 + D_803276D8 * 0x2200;
        optionsScreenDraw(D_803276D8);
        gSPEndDisplayList(D_803276D4++);
        frameCallList0(D_803276D0 + D_803276D8 * 0x2200);
        D_803276D8 = (D_803276D8 + 1 < 3) ? D_803276D8 + 1 : 0;
        audioSlotsEnableAll();
        frameSubmitFramebuffer();
    } while (done == 0 && shown);
    for (i = 0; i < 3; i++) {
        frameInitTarget();
        D_803276D4 = D_803276D0 + D_803276D8 * 0x2200;
        optionsScreenDraw(D_803276D8);
        gSPEndDisplayList(D_803276D4++);
        frameCallList0(D_803276D0 + D_803276D8 * 0x2200);
        D_803276D8 = (D_803276D8 + 1 < 3) ? D_803276D8 + 1 : 0;
        audioSlotsEnableAll();
        frameSubmitFramebuffer();
    }
    switch (D_80134E54) {
    case 2:
        next = 5;
        break;
    case 4:
        textEntryReset();
        next = 9;
        break;
    case 5:
        if (!controllerPakFindSaveEntryAlt()) {
            if (!D_8012579D) {
                D_803283B8[0] = ((SavedSettings *)D_80134E78)->controllerPreset;
                *(SavedPreset *)D_803282A8 = ((SavedSettings *)D_80134E78)->preset;
            }
            next = 11;
        } else {
            D_80134E75 = 2;
            next = 10;
        }
        break;
    case 6:
        if (D_80134E5C == 4) {
            return 7;
        }
        if (D_80134E5C != 0) {
            next = 7;
        } else if (D_auto_8012579A) {
            next = 3;
        } else {
            if (!D_auto_80135774) {
                saveSettingsInitDefaults();
            } else {
                D_80134E64 = ((SavedSettings *)D_80134E78)->difficulty;
            }
            D_auto_80135774 = 0;
            if (D_auto_80135767) {
                next = 8;
            } else {
                if (D_auto_80135769 != 0xFF) {
                    ((SavedSettings *)D_80134E78)->level = D_auto_80135769;
                }
                if (D_80135768) {
                    next = 11;
                } else if (D_auto_8013576F) {
                    next = 19;
                } else {
                    next = 12;
                }
            }
        }
        break;
    case 3:
        gameModeSet80137904(11);
        value801416F0SetFA();
        next = 13;
        D_80327B4C = 2;
        break;
    }
    return next;
}
#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_8007a470.h"
#include "span_1000/code_800abfd0.h"
s32 menuHandleOptionsInput(void)
{
    s32 buttons;
    s32 delta;
    s32 item;
    buttons = menuRepeatUpdate(0, 0);
    D_80327614 ^= buttons & 0x80;
    if (D_80327614 != 0) {
        return 0;
    }
    delta = 0;
    if (buttons & 1) {
        delta = -1;
        soundSlot26Volume4AAA();
    }
    if (buttons & 8) {
        delta++;
        soundSlot26Volume4AAA();
    }
    D_80134E54 += delta;
    if ((D_80134E74 == 0 || D_80134E5C != 0) && D_80134E54 == 5) {
        D_80134E54 = delta + 5;
    }
    if (D_80134E54 < 0) {
        D_80134E54 = 6;
    }
    if (D_80134E54 >= 7) {
        D_80134E54 = 0;
    }
    delta = 0;
    if (buttons & 2) {
        delta--;
    }
    if (buttons & 4) {
        delta++;
    }
    item = D_80134E54;
    switch (item) {
    case 0:
        if (delta != 0) {
            soundSlot26Volume6200();
            D_80134E58 += delta;
            controllerSystemRescan();
            if (D_80134E58 <= 0) {
                D_80134E58 = D_80126714;
            }
            if (D_80134E58 > D_80126714) {
                D_80134E58 = 1;
            }
            if (D_80134E58 >= 2) {
                D_80134E5C = (D_80134E5C <= 0) ? 1 : D_80134E5C;
            }
        }
        break;
    case 1:
        if (delta != 0) {
            soundSlot26Volume6200();
        }
        if (D_80134E58 >= 2) {
            D_80134E5C += delta;
            if (D_80134E5C >= 5) {
                D_80134E5C = item;
            }
            if (D_80134E5C <= 0) {
                D_80134E5C = 4;
            }
        } else {
            D_80134E5C += delta;
            if (D_80134E5C >= 5) {
                D_80134E5C = 0;
            }
            if (D_80134E5C < 0) {
                D_80134E5C = 4;
            }
        }
        break;
    }
    if (buttons & 0x40) {
        D_80134E54 = 6;
        soundPlaySlot26();
        return 1;
    }
    if (D_80134E54 >= 2) {
        delta = buttons & 0x10;
        if (delta) {
            soundPlaySlot26();
        }
        return delta;
    }
    return 0;
}
