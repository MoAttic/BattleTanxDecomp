#include "game/legal_screen_state.h"
#include "game/sys_80076000.h"
#include <ultra64.h>
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "shared/bt_span_1000_code_800f29f0.h"
#include "game/menu_timing.h"
#include "game/cart_boot.h"
#include "shared/bt_menu_render.h"

s32 soundPlayAtVolumeA(s32, s32);

/**
 * Draw one frame of the legal screen: go to the next part when its time is over or a button is pressed.
 * @param arg0 not read
 */
void legalScreenDrawFrame(f32 arg0) {
    u64 now, delta;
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
    switch (D_80327B50) {
    case 0xFF:
        if (D_80327B58 < now) {
            D_80327B51 = 0xFF;
        } else {
            delta = D_80327B58 - now;
            D_80327C18 = delta;
            level = (f32)delta / 2000000.0f;
            level = 1.0f - level;
            level = level * 255.0f;
            D_80327B51 = (u8)level;
        }
        if (D_80327B70 < now) {
            delta = now - D_80327B70;
            D_80327C18 = delta;
            level = (f32)delta / 2000000.0f;
            D_80327B78 = (s32)(level * 255.0f);
        }
        if (D_80327B68 < now || D_80327C10 != 0) {
            D_80327C12 = 1;
            D_80327C0F = 1;
            D_80327B50 = 0;
            D_80327C11 = 0;
            D_80327BE4 = 0x4C4B40;
            gameMusicStop();
            audioForwardCall80079C20(0xA);
            musicSetVolume((s32) (s16) (D_80125794 << 0xC));
        } else {
            gfxSetTextRenderState(&D_803276D4);
            textSetColor(0xC8, 0xC8, 0xC8, (s32) D_80327B51);
            textSetPosition(0, 0x46);
            textDrawStringCentered(&D_803276D4, &D_80073400, 0, 0x140);
            gfxAppendFilledRect(&D_803276D4, 0, 0, 0x140, 0xF0, 0, 0, 0, D_80327B78);
        }
        break;
    case 0x1:
        if (D_80327B80 < now || D_80327C10 != 0) {
            D_80327B50 = 2;
            D_80327B88 = osGetTime() * 1000000ULL / D_80145DA0 + 0x4C4B40ULL;
        } else {
            legalScreenDrawState1();
        }
        break;
    case 0x2:
        if (D_80327B88 < now || D_80327C10 != 0) {
            D_80327B50 = 3;
            D_80327B90 = osGetTime() * 1000000ULL / D_80145DA0 + 0x4C4B40ULL;
        } else {
            legalScreenDrawState2();
        }
        break;
    case 0x3:
        if (D_80327B90 < now || D_80327C10 != 0) {
            D_80327B50 = 4;
            D_80327C12 = 1;
            D_80327C0F = 1;
            D_80327C11 = 0;
            D_80327BE4 = 0x3D0900;
        } else {
            legalScreenDrawState3();
        }
        break;
    case 0x5:
        if (D_80327B98 < now || D_80327C10 != 0) {
            D_80327B50 = 6;
            D_80327C0F = 1;
            D_80327C12 = 1;
            D_80327C11 = 0;
            D_80327BE4 = 0x6ACFC0;
            gameMusicStop();
            audioForwardCall80079C20(0xA);
            musicSetVolume((s32) (s16) (D_80125794 << 0xC));
            if (D_80327C20 != -1) {
                soundStopSlot(D_80327C20);
                D_80327C20 = -1;
            }
        } else {
            if (D_80327BA0 < now) {
                if (D_80327BBC == 0) {
                    D_80327C20 = soundPlayAtVolumeA(0x28, 0x7000);
                }
                D_80327BBC = 0xFF;
            }
            if (D_80327BA8 < now) {
                D_80327BB8 = 1;
                D_80327BBD = 0xFF;
            }
            if (D_80327BB0 < now) {
                D_80327BB8 = 2;
                D_80327BBE = 0xFF;
            }
            legalScreenDrawState5();
        }
        break;
    case 0x7:
        if (D_80327BC0 < now || D_80327C10 != 0) {
            D_80327B50 = 8;
            D_80327C0F = 1;
            D_80327C12 = 1;
            D_80327C11 = 0;
            D_80327BE4 = 0x4C4B40;
        } else {
            legalScreenDrawState7();
        }
        break;
    case 0x9:
        if (D_80327BE8 < now || D_80327C10 != 0) {
            D_80327C0F = 1;
        } else {
            if (D_80327BF0 < now) {
                D_80327C0C = 0xFF;
            }
            legalScreenDrawState9();
        }
        break;
    }
}
