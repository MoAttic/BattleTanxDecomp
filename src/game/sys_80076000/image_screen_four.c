#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "game/cart_boot.h"
#include "include_asm.h"

inline void screenLoadImage4(void) {
    u32 temp_s0;

    fontInitTable(1U);
    temp_s0 = &D_auto_B04B39B0 - &D_auto_B04B3280;
    cartDmaRead(&D_auto_B04B3280, D_803DA800, temp_s0);
    arithDecompressBlock(temp_s0, D_803DA800, 0x25800U, D_803275F4);
    D_auto_80328280 = 0;
}
#include "shared/bt_menu_render.h"

/**
 * Draw the logo picture, or the copyright and trademark notice once the picture is done.
 */
void imageScreen4Draw(void) {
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
    gDPSetCombineLERP(D_803276D4++, 0, 0, 0, TEXEL0, 0, 0, 0, TEXEL0, 0, 0, 0, TEXEL0, 0, 0, 0, TEXEL0);
    gDPSetTextureLUT(D_803276D4++, G_TT_RGBA16);
    if (!D_auto_80328280) {
        gDPLoadTLUT_pal256(D_803276D4++, SCREEN_PICTURE(1));
        gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(1) + 0x200), 2, 1, 180, 62, 0x20, 0x20, 70, 89, 180, 62, 0, 0, 1.0f, 1.0f);
    } else {
        gfxSetTextRenderState(&D_803276D4);
        textSetColor(200, 200, 200, 255);
        tableSelectIndex(1);
        textSetPosition(30, 115);
        textDrawStringCentered(&D_803276D4, &D_80134E80, 0, 320);
        textSetPosition(30, 127);
        textDrawStringCentered(&D_803276D4, &D_auto_80134E8C, 0, 320);
        textSetPosition(30, 139);
        textDrawStringCentered(&D_803276D4, &D_auto_80134EB8, 0, 320);
        textSetPosition(30, 151);
        textDrawStringCentered(&D_803276D4, &D_auto_80134EE4, 0, 320);
        textSetPosition(30, 163);
        textDrawStringCentered(&D_803276D4, &D_80134F10, 0, 320);
        textSetPosition(30, 175);
        textDrawStringCentered(&D_803276D4, &D_auto_80134F3C, 0, 320);
        textSetPosition(30, 187);
        textDrawStringCentered(&D_803276D4, &D_80134F6C, 0, 320);
        textSetPosition(30, 199);
        textDrawStringCentered(&D_803276D4, &D_80134F9C, 0, 320);
    }
}

/**
 * Show the fourth picture screen for four seconds. The second half has its own picture.
 * @return TODO
 */
s32 imageScreen4Run(void) {
    u64 start;
    u64 elapsed;
    u8 done = 0;

    start = osGetTime();
    screenLoadImage4();
    D_auto_80328280 = 0;
    soundPlayEffectSlot(0x30, 0);
    do {
        frameInitTarget();
        D_803276D4 = D_803276D0 + D_803276D8 * 0x2200;
        imageScreen4Draw();
        gSPEndDisplayList(D_803276D4++);
        frameCallList0(D_803276D0 + D_803276D8 * 0x2200);
        D_803276D8 = (D_803276D8 + 1 < 3) ? D_803276D8 + 1 : 0;
        audioSlotsEnableAll();
        frameSubmitFramebuffer();
        elapsed = (osGetTime() - start) * 1000000ULL / D_80145DA0;
        if (elapsed > 2000000) {
            D_auto_80328280 = 1;
        }
        if (elapsed > 4000000) {
            done = 1;
        }
    } while (!done);
    return 1;
}
INCLUDE_DATA("span_1000", D_800D1404);
