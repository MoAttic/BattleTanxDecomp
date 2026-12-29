#include "game/credits_screen_draw.h"
#include <ultra64.h>
#include "game/sys_80076000.h"
#include "game/world_calls.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "shared/bt_span_1000_code_800f29f0.h"
#include "game/menu_timing.h"
#include "game/cart_boot.h"
#include "shared/bt_menu_render.h"
#include "game/menu_transitions.h"
#include "span_1000/code_800abfd0.h"

/**
 * Draw one frame of the credits: go to the next part when its time is over or a button is pressed.
 * @param arg0 not read
 */
void creditsScreenDrawFrame(f32 arg0) {
    u64 now, delta, clock1, clock2, clock3;
    f32 level;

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
    switch (D_80327D40) {
    case 0:
        if (D_auto_80327D70 < now) {
            D_auto_80327D68 = 0xFF;
        } else {
            delta = D_auto_80327D70 - now;
            D_auto_80327E38 = delta;
            level = (f32)delta / 2000000.0f;
            level = 1.0f - level;
                level = level * 255.0f;
            D_auto_80327D68 = (u8)level;
        }
        if (D_auto_80327D88 < now) {
            delta = now - D_auto_80327D88;
            D_auto_80327E38 = delta;
            level = (f32)delta / 2000000.0f;
            D_auto_80327D90 = (s32)(level * 255.0f);
        }
        if (D_auto_80327D80 < now || D_80327E31 != 0) {
            D_80327D40 = 1;
            D_auto_80327D98 = osGetTime() * 1000000ULL / D_80145DA0 + 0x6ACFC0;
            gameMusicStop();
            audioForwardCall80079C20(7);
            musicSetVolume((s32) (s16) (D_80125794 << 0xC));
        } else {
            gfxSetTextRenderState(&D_803276D4);
            textSetColor(0xC8, 0xC8, 0xC8, (s32) D_auto_80327D68);
            textSetPosition(0, 0x46);
            textDrawStringCentered(&D_803276D4, &D_80073500, 0, 0x140);
            gfxAppendFilledRect(&D_803276D4, 0, 0, 0x140, 0xF0, 0, 0, 0, D_auto_80327D90);
        }
        break;
    case 1:
        if (D_auto_80327D98 < now || D_80327E31 != 0) {
            D_auto_80327DA0 = osGetTime() * 1000000ULL / D_80145DA0 + 0x5B8D80;
            D_80327D40 = 2;
        } else {
            creditsScreenDrawState1();
        }
        break;
    case 2:
        if (D_auto_80327DA0 < now || D_80327E31 != 0) {
            D_auto_80327DC8 = 0;
            D_auto_80327DA8 = osGetTime() * 1000000ULL / D_80145DA0 + 0x895440;
            D_auto_80327DB0 = osGetTime() * 1000000ULL / D_80145DA0;
            D_auto_80327DB8 = osGetTime() * 1000000ULL / D_80145DA0 + 0x2DC6C0;
            clock2 = osGetTime();
            D_auto_80327DCE = 0;
            D_auto_80327DCD = 0;
            clock2 = clock2 * 1000000ULL / D_80145DA0;
            D_auto_80327DC0 = clock2 + 0x5B8D80;
            D_auto_80327DCC = 0xFF;
            D_80327D40 = 3;
        } else {
            creditsScreenDrawState2();
        }
        break;
    case 3:
        if (D_auto_80327DA8 < now || D_80327E31 != 0) {
            D_80327D40 = 4;
            D_auto_80327DD0 = osGetTime() * 1000000ULL / D_80145DA0 + 0x7A1200;
            D_auto_80327DD8 = osGetTime() * 1000000ULL / D_80145DA0 + 0x1E8480;
            clock3 = osGetTime();
            D_auto_80327DE9 = 0;
            clock3 = clock3 * 1000000ULL / D_80145DA0;
            D_auto_80327DE0 = clock3 + 0x5B8D80;
            D_auto_80327DE8 = 0xFF;
            D_auto_80327DEB = 1;
            D_auto_80327DEA = 1;
        } else {
            if (D_auto_80327DB8 < now) {
                D_auto_80327DC8 = 1;
                D_auto_80327DCD = 0xFF;
            }
            if (D_auto_80327DC0 < now) {
                D_auto_80327DC8 = 2;
                D_auto_80327DCE = 0xFF;
            }
            creditsScreenDrawState3();
        }
        break;
    case 4:
        if (D_auto_80327DD0 < now || D_80327E31 != 0) {
            D_80327E30 = 1;
            D_80327D40 = 5;
            D_80327D42 = 1;
            D_80327D41 = 0;
            D_80327D64 = 10000000;
            gameMusicStop();
            audioForwardCall80079C20(8);
            musicSetVolume((s32) (s16) (D_80125794 << 0xC));
            if (D_80327E40 != -1) {
                soundStopSlot(D_80327E40);
                D_80327E40 = -1;
            }
        } else {
            if (now >= D_auto_80327DD8 && D_auto_80327DE0 >= now) {
                if (D_auto_80327DEA != 0) {
                    D_auto_80327DEA = 0;
                    soundStartWithVolumeC3EA4(0x2A, 0x7000);
                }
                delta = D_auto_80327DE0 - now;
                D_auto_80327E38 = delta;
                level = (f32)delta / 4000000.0f;
                level = 1.0f - level;
                level = level * 255.0f;
                D_auto_80327DE9 = (u8)level;
            }
            creditsScreenDrawState4();
        }
        break;
    case 6:
        if (D_auto_80327DF0 < now || D_80327E31 != 0) {
            D_80327D40 = 7;
            D_auto_80327E20 = osGetTime() * 1000000ULL / D_80145DA0 + 0x5B8D80;
        } else {
            if (D_auto_80327E00 < now) {
                D_auto_80327E10 = 1;
                D_auto_80327E15 = 0xFF;
            }
            if (D_auto_80327E08 < now) {
                D_auto_80327E10 = 2;
                D_auto_80327E16 = 0xFF;
            }
            creditsScreenDrawState6();
        }
        break;
    case 7:
        if (D_auto_80327E20 < now || D_80327E31 != 0) {
            D_80327E30 = 1;
            D_auto_80327E28 = osGetTime() * 1000000ULL / D_80145DA0 + 0x5B8D80;
            D_80327D40 = 8;
            if (D_80327E40 != -1) {
                soundStopSlot(D_80327E40);
                D_80327E40 = -1;
            }
        } else {
            creditsScreenDrawState7();
        }
        break;
    }
}

s32 creditsScreenRun(void)
{
    Gfx *dl;
    Gfx *cmd;
    s32 next;
    s32 mask;

    creditsScreenUpdateState();
    while (D_80327E30 == 0) {
        flag802E17D0Set();
        flag802E17D0WaitClear();
        D_80327E30 = menuReadConfirmButtons();
        frameInitTarget();
        D_803276D4 = D_803276D0 + D_803276D8 * 0x2200;
        if (D_80327E30 == 0) {
            creditsScreenDrawFrame(1.0f);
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
    if (D_80327E40 != -1) {
        soundStopSlot(D_80327E40);
        D_80327E40 = -1;
    }
    gameMusicStop();
    cartWaitReady();
    D_80132EF0 = 0;
    if (D_80327D40 == 5) {
        D_80132EF0 = 1;
        D_80327B4C = 0x12;
        gameModeSet80137904(8);
        return 0xD;
    }
    if (D_80135770 != 0) {
        value80327E50Clear();
        return 0x13;
    }
    return 0xB;
}

s32 menuReadConfirmButtons(void) {
    s32 buttons;
    s32 result;
    buttons = menuRepeatUpdate(0, 0);
    result = 0;
    if (buttons & 0x40) {
        result = 1;
    }
    D_80327E31 = 0;
    if (buttons & 0x10) {
        D_80327E31 = 1;
    }
    return result;
}

#include "shared/bt_gfx.h"

void creditsScreenOverlayDraw(Gfx **list) {
    Gfx *gfx = *list;
    u64 now;
    f32 f;
    tableSelectIndex(4);
    now = (osGetTime() * 1000000 / D_80145DA0);
    if (D_80327D42) {
        D_80327D42 = 0;
        D_80327D48 = (osGetTime() * 1000000 / D_80145DA0) + D_80327D64;
        D_80327D50 = (osGetTime() * 1000000 / D_80145DA0) + 2000000;
        D_80327D58 = (osGetTime() * 1000000 / D_80145DA0) + (D_80327D64 - 2000000);
        D_80327D60 = 0;
    }
    if (now < D_80327D48) {
        if (now <= D_80327D50) {
            f = (f32)(D_80327D50 - now) / 2000000.0f;
            f = 1.0f - f;
            D_80327D60 = f * 255.0f;
        }
        if (now >= D_80327D58) {
            f = (f32)(now - D_80327D58) / 2000000.0f;
            f = 1.0f - f;
            D_80327D60 = f * 255.0f;
        }
    }
    if (D_80327D40 == 5) {
        gfxAppendFilledRect(&gfx, 0, 0, 34, 240, 0, 0, 0, 255);
        gfxAppendFilledRect(&gfx, 0, 0, 320, 19, 0, 0, 0, 255);
        gfxAppendFilledRect(&gfx, 0, 134, 320, 134, 0, 0, 0, 255);
        gfxAppendFilledRect(&gfx, 286, 0, 34, 240, 0, 0, 0, 255);
        gfxSetTextRenderState(&gfx);
        textSetPosition(0, 150);
        textSetColor(200, 200, 200, D_80327D60);
        switch (D_80327D41) {
        case 0:
            if (now > D_80327D48) {
                D_80327D42 = 1;
                D_80327D41 = 1;
                D_80327D64 = 10000000;
            }
            textDrawLinesCentered(&gfx, D_80133C38, 4, 12, 0, 320);
            break;
        case 1:
            if (now > D_80327D48) {
                D_80327D42 = 1;
                D_80327D41 = 2;
            }
            textDrawLinesCentered(&gfx, D_80133CAC, 4, 12, 0, 320);
            break;
        }
    }
    *list = gfx;
}

#include "include_asm.h"

INCLUDE_DATA("span_1000", D_80073594);
