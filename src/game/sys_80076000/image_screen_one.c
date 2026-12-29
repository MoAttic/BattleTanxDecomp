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

#ifdef NON_MATCHING
void imageScreen1Draw(void) {
    Gfx *temp_v0;
    f32 temp_f20;

    temp_v0 = D_803276D4;
    temp_f20 = 1.0f;
    D_803276D4 = temp_v0 + 8;
    D_803276D4 = temp_v0 + 0x10;
    D_803276D4 = temp_v0 + 0x18;
    D_803276D4 = temp_v0 + 0x20;
    D_803276D4 = temp_v0 + 0x28;
    D_803276D4 = temp_v0 + 0x30;
    D_803276D4 = temp_v0 + 0x38;
    D_803276D4 = temp_v0 + 0x40;
    (*(s32 *)((u8 *)(temp_v0) + 0x3C)) = 0xC00;
    (*(s32 *)((u8 *)(temp_v0) + 8)) = 0xBA001402;
    D_803276D4 = temp_v0 + 0x48;
    D_803276D4 = temp_v0 + 0x50;
    temp_v0->words.w0 = 0xE7000000;
    temp_v0->words.w1 = 0;
    (*(s32 *)((u8 *)(temp_v0) + 0xC)) = 0;
    (*(s32 *)((u8 *)(temp_v0) + 0x10)) = 0xFCFFFFFF;
    (*(s32 *)((u8 *)(temp_v0) + 0x14)) = 0xFFFCF279;
    (*(s32 *)((u8 *)(temp_v0) + 0x18)) = 0xB900031D;
    (*(s32 *)((u8 *)(temp_v0) + 0x1C)) = 0x0F0A4000;
    (*(s32 *)((u8 *)(temp_v0) + 0x20)) = 0xBA001301;
    (*(s32 *)((u8 *)(temp_v0) + 0x24)) = 0;
    (*(s32 *)((u8 *)(temp_v0) + 0x28)) = 0xBA001001;
    (*(s32 *)((u8 *)(temp_v0) + 0x2C)) = 0;
    (*(s32 *)((u8 *)(temp_v0) + 0x30)) = 0xBA000C02;
    (*(s32 *)((u8 *)(temp_v0) + 0x34)) = 0;
    (*(s32 *)((u8 *)(temp_v0) + 0x38)) = 0xBA000903;
    (*(s32 *)((u8 *)(temp_v0) + 0x40)) = 0xBA000E02;
    (*(s32 *)((u8 *)(temp_v0) + 0x44)) = 0x8000;
    (*(s32 *)((u8 *)(temp_v0) + 0x48)) = 0xFCFFFFFF;
    (*(s32 *)((u8 *)(temp_v0) + 0x4C)) = 0xFFFCF279;
    D_803276D4 = temp_v0 + 0x58;
    (*(s32 *)((u8 *)(temp_v0) + 0x50)) = 0xBA000E02;
    (*(s32 *)((u8 *)(temp_v0) + 0x54)) = 0x8000;
    (*(s32 *)((u8 *)(temp_v0) + 0x58)) = 0xFD100000;
    (*(s32 *)((u8 *)(temp_v0) + 0x60)) = 0xE8000000;
    (*(s32 *)((u8 *)(temp_v0) + 0x6C)) = 0x07000000;
    (*(s32 *)((u8 *)(temp_v0) + 0x70)) = 0xE6000000;
    (*(s32 *)((u8 *)(temp_v0) + 0x78)) = 0xF0000000;
    D_803276D4 = temp_v0 + 0x60;
    D_803276D4 = temp_v0 + 0x68;
    D_803276D4 = temp_v0 + 0x70;
    D_803276D4 = temp_v0 + 0x78;
    (*(s32 *)((u8 *)(temp_v0) + 0x64)) = 0;
    (*(s32 *)((u8 *)(temp_v0) + 0x68)) = 0xF5000100;
    (*(s32 *)((u8 *)(temp_v0) + 0x74)) = 0;
    (*(s32 *)((u8 *)(temp_v0) + 0x7C)) = 0x073FC000;
    (*(s32 *)((u8 *)(temp_v0) + 0x80)) = 0xE7000000;
    (*(s32 *)((u8 *)(temp_v0) + 0x84)) = 0;
    D_803276D4 = temp_v0 + 0x80;
    (*(u8 **)((u8 *)(temp_v0) + 0x5C)) = &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 4))];
    D_803276D4 = temp_v0 + 0x88;
    gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 4))] + 0x200, 2, 1, 0x140, 0xF0, 0x20, 0x18, 0, 0, 0x140, 0xF0, 0, 0, temp_f20, temp_f20);
    gfxSetTextRenderState(&D_803276D4);
    tableSelectIndex(3);
    textSetScale(temp_f20, temp_f20);
    textSetPosition(0, 0xB9);
    textDrawStringCentered(&D_803276D4, &D_800735D0, 0, 0x140);
}
#else
INCLUDE_ASM("span_1000", imageScreen1Draw);
#endif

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
