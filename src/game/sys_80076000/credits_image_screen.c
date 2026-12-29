#include "game/world_calls.h"
#include "include_asm.h"

#include <ultra64.h>
#include "shared/bt_gfx.h"

#include "shared/bt_menu_render.h"
#include "game/sys_80076000.h"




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

INCLUDE_DATA("span_1000", D_80073594);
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

#ifdef NON_MATCHING
void creditsImageDrawPaletted(void) {
    u32 *offsets = (u32 *)D_803275F4;
    u8 *palette = D_803275F4 + offsets[1];

    gDPSetRenderMode(D_803276D4++, 0x504240, 0);
    gDPSetTextureLUT(D_803276D4++, G_TT_RGBA16);
    gDPSetCombine(D_803276D4++, 0x119623, 0xFF2FFFFF);
    gDPSetPrimColor(D_803276D4++, 1, 1, 255, 255, 255, 255);
    gDPLoadTLUT_pal256(D_803276D4++, palette);
    gfxDrawTextureTileScaled(&D_803276D4, palette + 0x200, 2, 1, 0x114, 0xD2, 0x20, 0x20, 0x16, 0xF, 0x114, 0xD2, 0, 0, 1.0f, 1.0f);
}
#else
INCLUDE_ASM("span_1000", creditsImageDrawPaletted);
#endif

#include "game/menu_timing.h"

#ifdef NON_MATCHING
void creditsImageScreenDraw(f32 elapsed) {
    f32 var_f2;
    s32 temp_a2;
    u32 temp_s0_2;
    u32 temp_s1;
    u32 temp_s1_2;
    u64 temp_ret_10;
    u64 temp_ret_12;
    u64 temp_ret_2;
    u64 temp_ret_4;
    u64 temp_ret_6;
    u64 temp_ret_8;
    u64 temp_s0;

    gfxAppendFilledRect(&D_803276D4, 0, 0, 0x140, 0xF0, 0, 0, 0, 0xFF);
    gDPPipeSync(D_803276D4++);
    gDPSetCycleType(D_803276D4++, G_CYC_1CYCLE);
    gDPSetCombine(D_803276D4++, 0xFFFFFF, 0xFFFCF279);
    gDPSetRenderMode(D_803276D4++, 0x0F0A4000, 0);
    gDPSetTexturePersp(D_803276D4++, G_TP_NONE);
    gDPSetTextureLOD(D_803276D4++, G_TL_TILE);
    gDPSetTextureFilter(D_803276D4++, G_TF_POINT);
    gDPSetTextureConvert(D_803276D4++, G_TC_FILT);
    gDPSetTextureLUT(D_803276D4++, G_TT_RGBA16);
    gDPSetPrimColor(D_803276D4++, 1, 1, 255, 255, 255, 255);
    temp_ret_2 = osGetTime() * 1000000ULL / D_80145DA0;
    temp_s0 = (temp_ret_2 >> 32);
    temp_s1 = (u32) temp_ret_2;
    tableSelectIndex(3);
    switch (D_80327E50) {
    case 0:
        if ((u32) D_80327E58 >= temp_s0) {
            if ((temp_s0 != D_80327E58) || ((u32) D_auto_80327E5C >= temp_s1)) {
                if (D_80327EB2 != 0) {
                    goto block_7;
                }
                temp_s1_2 = D_auto_80327E5C - temp_s1;
                temp_s0_2 = (D_80327E58 - temp_s0) - ((u32) D_auto_80327E5C < temp_s1);
                D_80327EB8 = temp_s0_2;
                D_auto_80327EBC = temp_s1_2;
                if ((s32)temp_s0_2 >= 0) {
                var_f2 = (f32)(s64)(((u64)temp_s0_2 << 32) | (u32)temp_s1_2);
            } else {
                    temp_a2 = temp_s0_2 << 0x1F;
                    var_f2 = 2.0f * (f32)(((((u64)temp_s0_2 << 32) | (u32)temp_s1_2) >> 1) | (temp_s1_2 & 1));
                }
                D_80327E60 = (s32) ((var_f2 / 12000000.0f) * 240.0f);
                gfxSetTextRenderState((Gfx **) &D_803276D4);
                textSetColor(0xC8, 0xC8, 0xC8, 0xFF);
                textSetPosition(0, D_80327E60);
                textDrawLinesCentered(&D_803276D4, &D_80133E80, 0xB, 0xC, 0, 0x140);
                return;
            }
        D_80327E50 = 1;
        temp_ret_4 = osGetTime() * 1000000ULL / D_80145DA0;
        temp_ret_4 += 0x895440ULL;
        D_80327E68 = temp_ret_4 >> 32;
        D_auto_80327E6C = (u32)temp_ret_4;
        temp_ret_6 = osGetTime() * 1000000ULL / D_80145DA0;
        temp_ret_6 += 0x895440ULL;
        D_80327E68 = temp_ret_6 >> 32;
        D_auto_80327E6C = (u32)temp_ret_6;
        temp_ret_8 = osGetTime() * 1000000ULL / D_80145DA0;
        D_80327E70 = (temp_ret_8 >> 32);
        D_auto_80327E74 = (u32) temp_ret_8;
        temp_ret_10 = osGetTime() * 1000000ULL / D_80145DA0;
        temp_ret_10 += 0x2DC6C0ULL;
        D_80327E78 = temp_ret_10 >> 32;
        D_auto_80327E7C = (u32)temp_ret_10;
        temp_ret_12 = osGetTime() * 1000000ULL / D_80145DA0;
        D_80327E88 = 0;
        D_80327E8E = 0;
        D_80327E8D = 0;
        temp_ret_12 += 0x5B8D80ULL;
        D_80327E80 = temp_ret_12 >> 32;
        D_auto_80327E84 = (u32)temp_ret_12;
        D_80327E8C = 0xFF;
        audioForwardCall80079C20(0xD);
        musicSetVolume((s32) (s16) (D_80125794 << 0xC));
        return;
        }
block_7:
        D_80327E50 = 1;
        temp_ret_4 = osGetTime() * 1000000ULL / D_80145DA0;
        temp_ret_4 += 0x895440ULL;
        D_80327E68 = temp_ret_4 >> 32;
        D_auto_80327E6C = (u32)temp_ret_4;
        temp_ret_6 = osGetTime() * 1000000ULL / D_80145DA0;
        temp_ret_6 += 0x895440ULL;
        D_80327E68 = temp_ret_6 >> 32;
        D_auto_80327E6C = (u32)temp_ret_6;
        temp_ret_8 = osGetTime() * 1000000ULL / D_80145DA0;
        D_80327E70 = (temp_ret_8 >> 32);
        D_auto_80327E74 = (u32) temp_ret_8;
        temp_ret_10 = osGetTime() * 1000000ULL / D_80145DA0;
        temp_ret_10 += 0x2DC6C0ULL;
        D_80327E78 = temp_ret_10 >> 32;
        D_auto_80327E7C = (u32)temp_ret_10;
        temp_ret_12 = osGetTime() * 1000000ULL / D_80145DA0;
        D_80327E88 = 0;
        D_80327E8E = 0;
        D_80327E8D = 0;
        temp_ret_12 += 0x5B8D80ULL;
        D_80327E80 = temp_ret_12 >> 32;
        D_auto_80327E84 = (u32)temp_ret_12;
        D_80327E8C = 0xFF;
        audioForwardCall80079C20(0xD);
        musicSetVolume((s32) (s16) (D_80125794 << 0xC));
        break;
    case 1:
        if ((u32) D_80327E68 >= temp_s0) {
            if ((temp_s0 != D_80327E68) || ((u32) D_auto_80327E6C >= temp_s1)) {
                if (D_80327EB2 != 0) {
                    goto block_17;
                }
                if (((u32) D_80327E78 < temp_s0) || ((temp_s0 == D_80327E78) && ((u32) D_auto_80327E7C < temp_s1))) {
                    D_80327E88 = (s32) D_80327E50;
                    D_80327E8D = 0xFF;
                }
                if (((u32) D_80327E80 < temp_s0) || ((temp_s0 == D_80327E80) && ((u32) D_auto_80327E84 < temp_s1))) {
                    D_80327E88 = 2;
                    D_80327E8E = 0xFF;
                    audioForwardCall80079C20(6);
                    musicSetVolume((s32) (s16) (D_80125794 << 0xC));
                }
                creditsImageDrawPaletted();
                return;
            }
        D_80327E50 = 4;
        D_80327EB1 = 1;
        D_80327EB3 = 1;
        D_80327E98 = 0;
        D_auto_80327E9C = 0x989680;
        return;
        }
block_17:
        D_80327E50 = 4;
        D_80327EB1 = 1;
        D_80327EB3 = 1;
        D_80327E98 = 0;
        D_auto_80327E9C = 0x989680;
        break;
    }
}
#else
INCLUDE_ASM("span_1000", creditsImageScreenDraw);
#endif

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
            creditsImageScreenDraw(D_800735AC);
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

#ifdef NON_MATCHING
#include "game/menu_timing.h"
void loadingScreenDrawFrame(Gfx **arg0) {
    Gfx *sp28;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 var_f2;
    f32 var_f2_2;
    s32 temp_a2;
    s32 temp_a2_2;
    s32 var_v1;
    s32 var_v1_2;
    u32 temp_s0;
    u32 temp_s0_2;
    u32 temp_s1;
    u32 temp_s1_2;
    u32 temp_s3;
    u32 temp_v1_3;
    u32 temp_v1_7;
    u32 temp_v1_8;
    u64 temp_ret_2;
    u64 temp_ret_4;
    u64 temp_ret_6;
    u64 temp_ret_8;
    u64 temp_s2;
    u64 temp_v0_5;

    sp28 = *arg0;
    gfxAppendFilledRect(&sp28, 0, 0, 0x22, 0xF0, 0, 0, 0, 0xFF);
    gfxAppendFilledRect(&sp28, 0, 0, 0x140, 0x13, 0, 0, 0, 0xFF);
    gfxAppendFilledRect(&sp28, 0, 0x86, 0x140, 0x86, 0, 0, 0, 0xFF);
    gfxAppendFilledRect(&sp28, 0x11E, 0, 0x22, 0xF0, 0, 0, 0, 0xFF);
    tableSelectIndex(4);
    temp_ret_2 = osGetTime() * 1000000ULL / D_80145DA0;
    temp_s2 = (temp_ret_2 >> 32);
    temp_s3 = (u32) temp_ret_2;
    if (D_80327EB3 != 0) {
        temp_ret_4 = osGetTime() * 1000000ULL / D_80145DA0;
        temp_v1_3 = (u32) temp_ret_4 + D_auto_80327E9C;
        D_auto_80327E90 = (temp_ret_4 >> 32) + D_80327E98 + (temp_v1_3 < (u32) D_auto_80327E9C);
        D_auto_80327E94 = temp_v1_3;
        temp_ret_6 = osGetTime() * 1000000ULL / D_80145DA0;
        temp_ret_6 += 0x1E8480ULL;
        D_auto_80327EA0 = temp_ret_6 >> 32;
        D_auto_80327EA4 = (u32)temp_ret_6;
        temp_ret_8 = osGetTime() * 1000000ULL / D_80145DA0;
        temp_v0_5 = (temp_ret_8 >> 32);
        temp_v1_7 = (u32) temp_ret_8;
        D_80327EB3 = 0;
        D_auto_80327EB0 = 0;
        temp_v1_8 = (temp_v1_7 - 0x1E8480) + D_auto_80327E9C;
        D_auto_80327EA8 = ((temp_v0_5 - 0) - (temp_v1_7 < 0x1E8480U)) + D_80327E98 + (temp_v1_8 < (u32) D_auto_80327E9C);
        D_auto_80327EAC = temp_v1_8;
    }
    gfxSetTextRenderState((Gfx **) &sp28);
    textSetPosition(0x22, 0x96);
    if ((temp_s2 < (u32) D_auto_80327E90) || ((D_auto_80327E90 == temp_s2) && (temp_s3 < (u32) D_auto_80327E94))) {
        if (((u32) D_auto_80327EA0 >= temp_s2) && ((temp_s2 != D_auto_80327EA0) || ((u32) D_auto_80327EA4 >= temp_s3))) {
            temp_s1 = D_auto_80327EA4 - temp_s3;
            temp_s0 = (D_auto_80327EA0 - temp_s2) - ((u32) D_auto_80327EA4 < temp_s3);
            if ((s32)temp_s0 >= 0) {
                var_f2 = (f32)(s64)(((u64)temp_s0 << 32) | (u32)temp_s1);
            } else {
                temp_a2 = temp_s0 << 0x1F;
                var_f2 = 2.0f * (f32)(((((u64)temp_s0 << 32) | (u32)temp_s1) >> 1) | (temp_s1 & 1));
            }
            temp_f2 = (1.0f - (var_f2 / 2000000.0f)) * 255.0f;
            if (2147483600.0f <= temp_f2) {
                var_v1 = (s32) (temp_f2 - 2147483600.0f) | 0x80000000;
            } else {
                var_v1 = (s32) temp_f2;
            }
            D_auto_80327EB0 = (u8) var_v1;
        }
        if ((temp_s2 >= (u32) D_auto_80327EA8) && ((D_auto_80327EA8 != temp_s2) || (temp_s3 >= (u32) D_auto_80327EAC))) {
            temp_s1_2 = temp_s3 - D_auto_80327EAC;
            temp_s0_2 = (temp_s2 - D_auto_80327EA8) - (temp_s3 < (u32) D_auto_80327EAC);
            if ((s32)temp_s0_2 >= 0) {
                var_f2_2 = (f32)(s64)(((u64)temp_s0_2 << 32) | (u32)temp_s1_2);
            } else {
                temp_a2_2 = temp_s0_2 << 0x1F;
                var_f2_2 = 2.0f * (f32)(((((u64)temp_s0_2 << 32) | (u32)temp_s1_2) >> 1) | (temp_s1_2 & 1));
            }
            temp_f2_2 = (1.0f - (var_f2_2 / 2000000.0f)) * 255.0f;
            if (2147483600.0f <= temp_f2_2) {
                var_v1_2 = (s32) (temp_f2_2 - 2147483600.0f) | 0x80000000;
            } else {
                var_v1_2 = (s32) temp_f2_2;
            }
            D_auto_80327EB0 = (u8) var_v1_2;
        }
    }
    textSetColor(0xC8, 0xC8, 0xC8, (s32) D_auto_80327EB0);
    textDrawLinesCentered(&sp28, &D_80133FAC, 1, 0xC, 0, 0x140);
    *arg0 = sp28;
}
#else
INCLUDE_ASM("span_1000", loadingScreenDrawFrame);
#endif
