#include "game/world_calls.h"
#include "include_asm.h"
#include <ultra64.h>
#include "shared/bt_gfx.h"
#include "shared/bt_menu_render.h"
#include "game/sys_80076000.h"
#include "game/sys_80076000.h"
#include "shared/bt_menu_render.h"


s32 soundStartWithVolumeC3EA4(s32 arg0, s16 arg1) {
    s32 temp_v0;

    temp_v0 = soundPlayEffectSlot(arg0, 0);
    soundSetVolume(temp_v0, (s32) arg1);
    return temp_v0;
}

void value80327E50Clear(void) {
    D_80327E50 = 0;
}

#include "game/cart_boot.h"
inline void creditsScreenLoadImage(void) {
    s32 size;
    size = D_B05A1110 - D_B0596EA0;
    cartDmaRead(D_B0596EA0, D_803DA800, size);
    arithDecompressBlock(size, D_803DA800, 0x25800, D_803275F4);
    fontInitTable(1);
    D_80327EB2 = 0;
    D_80327EB1 = 0;
    switch (D_80327E50) {
    case 0:
        D_80327E58 = osGetTime() * 1000000 / D_80145DA0 + 12000000;
        D_80327E60 = 0xF0;
        break;
    case 4:
        D_80327EB1 = 1;
        D_80327E50 = 5;
        break;
    }
    D_80132EF0 = 1;
}

#include "game/mapped_calls.h"
#include "game/mapped_data.h"

/**
 * Draw the small credits picture in the lower right corner.
 */
void creditsImageDrawPaletted(void) {
    gDPSetRenderMode(D_803276D4++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
    gDPSetTextureLUT(D_803276D4++, G_TT_RGBA16);
    gDPSetCombineMode(D_803276D4++, G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM);
    gDPSetPrimColor(D_803276D4++, 1, 1, 255, 255, 255, 255);
    gDPLoadTLUT_pal256(D_803276D4++, SCREEN_PICTURE(1));
    gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(1) + 0x200), 2, 1, 0x114, 0xD2, 0x20, 0x20, 0x16, 0xF, 0x114, 0xD2, 0, 0, 1.0f, 1.0f);
}

#include "game/menu_timing.h"

/**
 * Draw one frame of the credits screen: roll the names up, then show the picture.
 * @param elapsed not read |
 */
void creditsImageScreenDraw(f32 elapsed) {
    u64 now, delta, clock;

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
    gDPSetPrimColor(D_803276D4++, 1, 1, 255, 255, 255, 255);
    now = osGetTime() * 1000000ULL / D_80145DA0;
    tableSelectIndex(3);
    switch (D_80327E50) {
    case 0:
        if (D_80327E58 < now || D_80327EB2 != 0) {
            D_80327E50 = 1;
            D_80327E68 = osGetTime() * 1000000ULL / D_80145DA0 + 9000000ULL;
            D_80327E68 = osGetTime() * 1000000ULL / D_80145DA0 + 9000000ULL;
            D_80327E70 = osGetTime() * 1000000ULL / D_80145DA0;
            D_80327E78 = osGetTime() * 1000000ULL / D_80145DA0 + 3000000ULL;
            clock = osGetTime();
            D_80327E88 = 0;
            D_80327E8E = 0;
            D_80327E8D = 0;
            D_80327E80 = clock * 1000000ULL / D_80145DA0 + 6000000ULL;
            D_80327E8C = 0xFF;
            audioForwardCall80079C20(0xD);
            musicSetVolume((s32)(s16)(D_80125794 << 0xC));
        } else {
            delta = D_80327E58 - now;
            D_80327EB8 = delta;
            D_80327E60 = (f32)delta / 12000000.0f * 240.0f;
            gfxSetTextRenderState(&D_803276D4);
            textSetColor(0xC8, 0xC8, 0xC8, 0xFF);
            textSetPosition(0, D_80327E60);
            textDrawLinesCentered(&D_803276D4, &D_80133E80, 11, 12, 0, 320);
        }
        break;
    case 1:
        if (D_80327E68 < now || D_80327EB2 != 0) {
            D_80327E50 = 4;
            D_80327EB1 = 1;
            D_80327EB3 = 1;
            D_80327E98 = 10000000ULL;
        } else {
            if (D_80327E78 < now) {
                D_80327E88 = 1;
                D_80327E8D = 0xFF;
            }
            if (D_80327E80 < now) {
                D_80327E88 = 2;
                D_80327E8E = 0xFF;
                audioForwardCall80079C20(6);
                musicSetVolume((s32)(s16)(D_80125794 << 0xC));
            }
            creditsImageDrawPaletted();
        }
        break;
    }
}

#include "shared/bt_span_1000_code_800abfd0.h"
void creditsImageScreenDraw(f32);
s32 menuReadConfirmButtonsB(void);

/**
 * Show the credits picture until a button is pressed.
 * @return TODO
 */
s32 creditsImageScreenRun(void) {
    creditsScreenLoadImage();
    while (!D_80327EB1) {
        flag802E17D0Set();
        flag802E17D0WaitClear();
        D_80327EB1 = menuReadConfirmButtonsB();
        frameInitTarget();
        D_803276D4 = D_803276D0 + D_803276D8 * (0x11000 / sizeof(Gfx));
        if (!D_80327EB1) {
            creditsImageScreenDraw(1.0f);
        }
        gSPEndDisplayList(D_803276D4++);
        frameCallList0(D_803276D0 + D_803276D8 * (0x11000 / sizeof(Gfx)));
        D_803276D8 = D_803276D8 + 1 < 3 ? D_803276D8 + 1 : 0;
        audioSlotsEnableAll();
        frameSubmitFramebuffer();
    }
    gameMusicStop();
    cartWaitReady();
    D_80132EF0 = 0;
    if (D_80327E50 == 4) {
        D_80132EF0 = 1;
        D_80327B4C = 19;
        gameModeSet80137904(9);
        return 13;
    }
    if (D_80135770) {
        value803276E0Clear();
        return 15;
    }
    gameModeSet80137904(11);
    value801416F0SetFA();
    D_80327B4C = 2;
    return 13;
}
#include "span_1000/code_800abfd0.h"
#include "game/sys_80076000.h"

s32 menuReadConfirmButtonsB(void) {
    s32 buttons = menuRepeatUpdate(0, 0);
    s32 confirm = (buttons & 0x40) > 0;
    D_80327EB2 = 0;
    if (buttons & 0x10) {
        D_80327EB2 = 1;
    }
    return confirm;
}

#include "game/menu_timing.h"

/**
 * Draw four black borders and one line of text that fades in and out.
 * @param list the display list to add to |
 */
void loadingScreenDrawFrame(Gfx **list) {
    Gfx *gfx = *list;
    u64 now, fadeOut;
    f32 level;

    gfxAppendFilledRect(&gfx, 0, 0, 34, 240, 0, 0, 0, 255);
    gfxAppendFilledRect(&gfx, 0, 0, 320, 19, 0, 0, 0, 255);
    gfxAppendFilledRect(&gfx, 0, 134, 320, 134, 0, 0, 0, 255);
    gfxAppendFilledRect(&gfx, 286, 0, 34, 240, 0, 0, 0, 255);
    tableSelectIndex(4);
    now = osGetTime() * 1000000ULL / D_80145DA0;
    if (D_80327EB3) {
        D_auto_80327E90 = osGetTime() * 1000000ULL / D_80145DA0 + D_80327E98;
        D_auto_80327EA0 = osGetTime() * 1000000ULL / D_80145DA0 + 2000000ULL;
        fadeOut = osGetTime() * 1000000ULL / D_80145DA0 - 2000000ULL;
        D_80327EB3 = 0;
        D_auto_80327EB0 = 0;
        D_auto_80327EA8 = fadeOut + D_80327E98;
    }
    gfxSetTextRenderState(&gfx);
    textSetPosition(34, 150);
    if (now < D_auto_80327E90) {
        if (now <= D_auto_80327EA0) {
            level = (f32)(D_auto_80327EA0 - now) / 2000000.0f;
            level = 1.0f - level;
            D_auto_80327EB0 = level * 255.0f;
        }
        if (now >= D_auto_80327EA8) {
            level = (f32)(now - D_auto_80327EA8) / 2000000.0f;
            level = 1.0f - level;
            D_auto_80327EB0 = level * 255.0f;
        }
    }
    textSetColor(200, 200, 200, D_auto_80327EB0);
    textDrawLinesCentered(&gfx, &D_80133FAC, 1, 12, 0, 320);
    *list = gfx;
}
