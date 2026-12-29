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

#ifdef NON_MATCHING
void imageScreen4Draw(void) {
    Gfx *temp_t5;

    gfxAppendFilledRect(&D_803276D4, 0, 0, 0x140, 0xF0, 0, 0, 0, 0xFF);
    temp_t5 = D_803276D4;
    D_803276D4 = temp_t5 + 8;
    temp_t5[7].words.w1 = 0xC00;
    temp_t5[1].words.w0 = 0xBA001402;
    D_803276D4 = temp_t5 + 10;
    temp_t5[0].words.w0 = 0xE7000000;
    temp_t5[0].words.w1 = 0;
    temp_t5[1].words.w1 = 0;
    temp_t5[2].words.w0 = 0xFCFFFFFF;
    temp_t5[2].words.w1 = 0xFFFCF279;
    temp_t5[3].words.w0 = 0xB900031D;
    temp_t5[3].words.w1 = 0x0F0A4000;
    temp_t5[4].words.w0 = 0xBA001301;
    temp_t5[4].words.w1 = 0;
    temp_t5[5].words.w0 = 0xBA001001;
    temp_t5[5].words.w1 = 0;
    temp_t5[6].words.w0 = 0xBA000C02;
    temp_t5[6].words.w1 = 0;
    temp_t5[7].words.w0 = 0xBA000903;
    temp_t5[8].words.w0 = 0xBA000E02;
    temp_t5[8].words.w1 = 0x8000;
    temp_t5[9].words.w0 = 0xFCFFFFFF;
    temp_t5[9].words.w1 = 0xFFFCF279;
    D_803276D4 = temp_t5 + 11;
    temp_t5[10].words.w0 = 0xBA000E02;
    temp_t5[10].words.w1 = 0x8000;
    if (D_auto_80328280 == 0) {
        temp_t5[11].words.w0 = 0xFD100000;
        temp_t5[12].words.w0 = 0xE8000000;
        temp_t5[13].words.w1 = 0x07000000;
        temp_t5[14].words.w0 = 0xE6000000;
        temp_t5[15].words.w1 = 0x073FC000;
        temp_t5[15].words.w0 = 0xF0000000;
        D_803276D4 = temp_t5 + 16;
        temp_t5[12].words.w1 = 0;
        temp_t5[13].words.w0 = 0xF5000100;
        temp_t5[14].words.w1 = 0;
        temp_t5[16].words.w0 = 0xE7000000;
        temp_t5[16].words.w1 = 0;
        D_803276D4 = temp_t5 + 17;
        temp_t5[11].words.w1 = (u32) ((*(s32 *)((u8 *)(D_803275F4) + 4)) + D_803275F4);
        gfxDrawTextureTileScaled(&D_803276D4, (*(s32 *)((u8 *)(D_803275F4) + 4)) + D_803275F4 + 0x200, 2, 1, 0xB4, 0x3E, 0x20, 0x20, 0x46, 0x59, 0xB4, 0x3E, 0, 0, 1.0f, 1.0f);
        return;
    }
    gfxSetTextRenderState(&D_803276D4);
    textSetColor(0xC8, 0xC8, 0xC8, 0xFF);
    tableSelectIndex(1);
    textSetPosition(0x1E, 0x73);
    textDrawStringCentered(&D_803276D4, &D_80134E80, 0, 0x140);
    textSetPosition(0x1E, 0x7F);
    textDrawStringCentered(&D_803276D4, &D_auto_80134E8C, 0, 0x140);
    textSetPosition(0x1E, 0x8B);
    textDrawStringCentered(&D_803276D4, &D_auto_80134EB8, 0, 0x140);
    textSetPosition(0x1E, 0x97);
    textDrawStringCentered(&D_803276D4, &D_auto_80134EE4, 0, 0x140);
    textSetPosition(0x1E, 0xA3);
    textDrawStringCentered(&D_803276D4, &D_80134F10, 0, 0x140);
    textSetPosition(0x1E, 0xAF);
    textDrawStringCentered(&D_803276D4, &D_auto_80134F3C, 0, 0x140);
    textSetPosition(0x1E, 0xBB);
    textDrawStringCentered(&D_803276D4, &D_80134F6C, 0, 0x140);
    textSetPosition(0x1E, 0xC7);
    textDrawStringCentered(&D_803276D4, &D_80134F9C, 0, 0x140);
}
#else
INCLUDE_ASM("span_1000", imageScreen4Draw);
#endif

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
