#include "include_asm.h"

#include <ultra64.h>
#include "game/sys_80076000.h"
#include "shared/bt_menu_render.h"
#include "game/cart_boot.h"




inline void screenLoadImage1(void)
{
    u32 size = D_B04AC150 - D_B049DCD0;

    cartDmaRead((u32)D_B049DCD0, D_803DA800, size);
    arithDecompressBlock(size, D_803DA800, 0x25800, D_803275F4);
    audioForwardCall80079C20(6);
    musicSetVolume((D_80125794 << 28) >> 16);
    fontInitTable(1);
}

#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "shared/bt_span_1000_code_800f29f0.h"

/**
 * Draw the full screen picture with the text PRESS START.
 */
void imageScreen1Draw(void) {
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
    gDPLoadTLUT_pal256(D_803276D4++, SCREEN_PICTURE(1));
    gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(1) + 0x200), 2, 1, 320, 240, 0x20, 0x18, 0, 0, 320, 240, 0, 0, 1.0f, 1.0f);
    gfxSetTextRenderState(&D_803276D4);
    tableSelectIndex(3);
    textSetScale(1.0f, 1.0f);
    textSetPosition(0, 185);
    textDrawStringCentered(&D_803276D4, "PRESS START", 0, 320);
}

s32 menuReadAnyButton(void);

/**
 * Show the first picture screen until its time is over or a button is pressed.
 * @return TODO
 */
s32 imageScreen1Run(void) {
    u64 deadline;

    screenLoadImage1();
    deadline = osGetTime() * 1000000 / D_80145DA0 + 7000000;
    D_auto_80327EC0 = 0;
    while (osGetTime() * 1000000 / D_80145DA0 < deadline) {
        flag802E17D0Set();
        flag802E17D0WaitClear();
        D_auto_80327EC0 = menuReadAnyButton();
        frameInitTarget();
        D_803276D4 = D_803276D0 + D_803276D8 * (0x11000 / sizeof(Gfx));
        imageScreen1Draw();
        gSPEndDisplayList(D_803276D4++);
        frameCallList0(D_803276D0 + D_803276D8 * (0x11000 / sizeof(Gfx)));
        D_803276D8 = (D_803276D8 + 1 < 3) ? D_803276D8 + 1 : 0;
        audioSlotsEnableAll();
        frameSubmitFramebuffer();
        if (D_auto_80327EC0 && ++D_auto_80327EC0) {
            break;
        }
    }
    soundPlayEffectSlot(1, 0);
    if (D_auto_80327EC0) {
        D_80134E75 = 1;
        return 10;
    }
    D_80327B4C = 1;
    return 13;
}
#include "span_1000/code_800abfd0.h"

s32 menuReadAnyButton(void) {
    return (u8)menuRepeatUpdate(0, 0) != 0;
}
