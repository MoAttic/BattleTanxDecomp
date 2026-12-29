#include "game/warning_screen_draw.h"
#include <ultra64.h>
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "shared/bt_menu_render.h"
#include "game/menu_timing.h"
#include "game/cart_boot.h"
#include "game/menu_transitions.h"

s32 soundPlayAtVolumeB(s32, s32);

/**
 * Draw one frame of the warning screen: go to the next part when its time is over or a button is pressed.
 * @param unused not read
 */
void warningScreenDrawFrame(f32 unused) {
    u64 now, delta, clock1, clock2;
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
    switch (D_80327C30) {
    case 0:
        if (D_auto_80327C60 < now) {
            D_auto_80327C58 = 0xFF;
        } else {
            delta = D_auto_80327C60 - now;
            D_auto_80327D30 = delta;
            level = (f32)delta / 2000000.0f;
            level = 1.0f - level;
                level = level * 255.0f;
            D_auto_80327C58 = (u8)level;
        }
        if (D_auto_80327C78 < now) {
            delta = now - D_auto_80327C78;
            D_auto_80327D30 = delta;
            level = (f32)delta / 2000000.0f;
            D_auto_80327C80 = (s32)(level * 255.0f);
        }
        if (D_auto_80327C70 < now || D_80327D2D != 0) {
            D_80327D2C = 1;
            D_80327C30 = 1;
            D_80327C35 = 1;
            D_80327C34 = 0;
            D_80327C54 = 0x4C4B40;
            gameMusicStop();
            audioForwardCall80079C20(6);
            musicSetVolume((s32) (s16) (D_80125794 << 0xC));
        } else {
            gfxSetTextRenderState(&D_803276D4);
            textSetColor(0xC8, 0xC8, 0xC8, (s32) D_auto_80327C58);
            textSetPosition(0, 0x46);
            textDrawStringCentered(&D_803276D4, &D_80073470, 0, 0x140);
            gfxAppendFilledRect(&D_803276D4, 0, 0, 0x140, 0xF0, 0, 0, 0, D_auto_80327C80);
        }
        break;
    case 2:
        if (D_auto_80327C88 < now || D_80327D2D != 0) {
            D_80327C30 = 3;
            D_auto_80327CC8 = osGetTime() * 1000000ULL / D_80145DA0 + 0xB71B00;
            D_auto_80327CD0 = osGetTime() * 1000000ULL / D_80145DA0;
            D_auto_80327CD8 = osGetTime() * 1000000ULL / D_80145DA0 + 0x3D0900;
            clock1 = osGetTime();
            D_auto_80327CE8 = 0;
            D_auto_80327C33 = 0;
            D_auto_80327C32 = 0U;
            clock1 = clock1 * 1000000ULL / D_80145DA0;
            D_auto_80327CE0 = clock1 + 0x7A1200;
            D_auto_80327C31 = 0xFF;
            D_auto_80327CF0 = osGetTime() * 1000000ULL / D_80145DA0 + 0xF4240;
            clock2 = osGetTime();
            D_auto_80327CEC = 0;
            D_auto_80327D00 = 0;
            clock2 = clock2 * 1000000ULL / D_80145DA0;
            D_auto_80327CF8 = clock2 + 0x989680;
        } else {
            if (D_auto_80327C98 < now) {
                D_auto_80327CA8 = 1;
                D_auto_80327CAD = 0xFF;
            }
            if (D_auto_80327CA0 < now) {
                D_auto_80327CA8 = 2;
                D_auto_80327CAE = 0xFF;
            }
            if (D_auto_80327CB0 < now) {
                D_auto_80327CAF = 0;
            } else {
                delta = D_auto_80327CB0 - now;
                D_auto_80327D30 = delta;
                level = (f32)delta / 1000000.0f;
                level = level * 255.0f;
                D_auto_80327CAF = (u8)level;
            }
            if (D_auto_80327CB8 < now) {
                delta = now - D_auto_80327CB8;
                D_auto_80327D30 = delta;
                level = (f32)delta / 5000000.0f;
                D_auto_80327CC0 = (s32)(level * 255.0f);
            }
            warningScreenDrawState2();
        }
        break;
    case 3:
        if (D_auto_80327CC8 < now || D_80327D2D != 0) {
            D_80327C30 = 4;
            D_auto_80327D08 = osGetTime() * 1000000ULL / D_80145DA0 + 0xE4E1C0;
            D_auto_80327D10 = osGetTime() * 1000000ULL / D_80145DA0 + 0x4C4B40;
            D_auto_80327D18 = osGetTime() * 1000000ULL / D_80145DA0 + 0x4C4B40;
            D_auto_80327D20 = osGetTime() * 1000000ULL / D_80145DA0 + 0x4C4B40;
            D_auto_80327D28 = 0;
            gameMusicStop();
            audioForwardCall80079C20(0);
            musicSetVolume((s32) (s16) (D_80125794 << 0xC));
            if (D_auto_80327D38 != -1) {
                soundStopSlot(D_auto_80327D38);
                D_auto_80327D38 = -1;
            }
        } else {
            if (D_auto_80327CD8 < now) {
                if (D_auto_80327C32 == 0) {
                    D_auto_80327D38 = soundPlayAtVolumeB(0x2A, 0x7000);
                }
                D_auto_80327CE8 = 1;
                D_auto_80327C32 = 0xFFU;
            }
            if (D_auto_80327CE0 < now) {
                D_auto_80327CE8 = 2;
                D_auto_80327C33 = 0xFF;
            }
            if (D_auto_80327CF0 < now) {
                D_auto_80327CEC = 0;
            } else {
                delta = D_auto_80327CF0 - now;
                D_auto_80327D30 = delta;
                level = (f32)delta / 1000000.0f;
                level = level * 255.0f;
                D_auto_80327CEC = (u8)level;
            }
            if (D_auto_80327CF8 < now) {
                delta = now - D_auto_80327CF8;
                D_auto_80327D30 = delta;
                level = (f32)delta / 2000000.0f;
                D_auto_80327D00 = (s32)(level * 255.0f);
            }
            warningScreenDrawState3();
        }
        break;
    case 4:
        if (D_auto_80327D08 < now || D_80327D2D != 0) {
            D_80327D2C = 1;
        } else {
            if (D_auto_80327D18 < now) {
                D_auto_80327D28 = 1;
            }
            if (D_auto_80327D20 < now) {
                D_auto_80327D28 = 2;
            }
            warningScreenDrawState4();
        }
        break;
    }
}

s32 warningScreenRun(void)
{
    Gfx *dl;
    Gfx *cmd;
    s32 next;
    s32 mask;

    warningScreenUpdateState();
    while (D_80327D2C == 0) {
        flag802E17D0Set();
        flag802E17D0WaitClear();
        D_80327D2C = inputReadHoldFlagsB();
        frameInitTarget();
        D_803276D4 = D_803276D0 + D_803276D8 * 0x2200;
        if (D_80327D2C == 0) {
            warningScreenDrawFrame(1.0f);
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
    if (D_auto_80327D38 != -1) {
        soundStopSlot(D_auto_80327D38);
        D_auto_80327D38 = -1;
    }
    gameMusicStop();
    cartWaitReady();
    D_80132EF0 = 0;
    if (D_80327C30 == 1) {
        D_80132EF0 = 1;
        D_80327B4C = 0x11;
        gameModeSet80137904(7);
        return 0xD;
    }
    if (D_80135770 != 0) {
        menuValuesReset800C0880();
        return 0x12;
    }
    return 0xB;
}
