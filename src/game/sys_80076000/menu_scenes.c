#include "include_asm.h"

#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_800a9fc4.h"
#include <ultra64.h>
#include "span_1000/code_800aa098.h"

void menuCallSceneInit1(void) {
    fontInitTable(1);
}
#include "game/sys_80076000.h"
#include "shared/bt_menu_render.h"

void menuDrawTitleText(void) {
    gfxAppendFilledRect(&D_803276D4, 0, 0, 0x140, 0xF0, 0, 0, 0, 0xFF);
    gfxSetTextRenderState(&D_803276D4);
    textSetColor(0xC8, 0xC8, 0xC8, 0xFF);
    tableSelectIndex(1);
    textSetPosition(0, 0x55);
    textDrawStringCentered(&D_803276D4, &D_800731B0, 0, 0x140);
}

#ifdef NON_MATCHING
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800e9538.h"
#include "shared/bt_span_1000_code_800f29f0.h"
s32 titleScreenRun(void) {
    u64 next = 0;
    u64 now;

    fontInitTable(1);
    do {
        do {
            frameInitTarget();
            D_803276D4 = D_803276D0 + D_803276D8 * (0x11000 / sizeof(Gfx));
            menuDrawTitleText();
            gSPEndDisplayList(D_803276D4++);
            frameCallList0(D_803276D0 + D_803276D8 * (0x11000 / sizeof(Gfx)));
            if (++D_803276D8 >= 3) {
                D_803276D8 = 0;
            }
            audioSlotsEnableAll();
            frameSubmitFramebuffer();
            now = osGetTime() * 1000000ULL / D_80145DA0;
        } while (now <= next);
        controllerSystemRescan();
        next = now + 500000;
    } while (D_80126714 == 0);
    return 0;
}
#else
INCLUDE_ASM("span_1000", titleScreenRun);
#endif

INCLUDE_ASM("span_1000", func_800AC2C8);
#include <PR/abi.h>
#include "shared/bt_span_1000_code_800abfd0.h"
#include "span_1000/code_800abfd0.h"



              /* size 0x0 */


void value803276E0Clear(void) {
    D_803276E0 = 0;
}

#ifdef NON_MATCHING
#include "game/cart_boot.h"

static void menuLoadScene(u8 *start, u8 *end, u32 capacity) {
    u32 size = end - start;

    cartDmaRead(start, D_auto_80327604, size);
    arithDecompressBlock(size, D_auto_80327604, capacity, D_803275F4);
}

static u64 menuTimeUsec(void) {
    return osGetTime() * 1000000ULL / D_80145DA0;
}

void introScreenUpdateState(void) {
    s32 music;

    D_80327B44 = 0;
    switch (D_803276E0) {
    case 0: menuLoadScene(&D_auto_B04B4B00, &D_auto_B04C1930, 240000); break;
    case 4: menuLoadScene(&D_auto_B04C1930, &D_auto_B04E46E0, 240000); break;
    case 9: menuLoadScene(&D_auto_B04E46E0, &D_auto_B050D930, 300000); break;
    case 14: menuLoadScene(&D_auto_B050D930, &D_auto_B0533870, 240000); break;
    }
    fontInitTable(1);
    D_80327B21 = D_80327B20 = 0;
    switch (D_803276E0) {
    case 0:
        gameMusicStop();
        D_80327708 = 0;
        D_803276E1 = 0xFF;
        D_803276F0 = 0;
        D_803276F8 = menuTimeUsec() + 7000000;
        D_803276E8 = menuTimeUsec() + 2000000;
        D_80327700 = menuTimeUsec() + 5000000;
        return;
    case 4:
        D_803276E0 = 5;
        D_8032780C = 0;
        D_803277E0 = menuTimeUsec() + 12000000;
        D_803277E8 = menuTimeUsec();
        D_803277F0 = menuTimeUsec() + 4000000;
        D_803277F8 = menuTimeUsec() + 8000000;
        D_80327800 = menuTimeUsec() + 9000000;
        D_8032780B = D_8032780A = D_80327809 = D_80327808 = 0;
        D_80327810 = stringLength((u8 *)&D_80132634);
        D_80327814 = stringLength((u8 *)&D_80132660);
        D_80327818 = stringLength((u8 *)&D_8013269C);
        D_80327B30 = 0;
        if (D_80327B34 != -1) {
            soundStopSlot(D_80327B34);
        }
        D_80327B38 = soundStartWithVolumeB9C34(40, 0x7000);
        D_80327B34 = soundStartWithVolumeB9C34(36, 0x7000);
        return;
    case 9:
        D_803276E0 = 10;
        D_803278E8 = menuTimeUsec();
        D_803278E0 = menuTimeUsec() + 9000000;
        D_80327900 = menuTimeUsec();
        D_80327908 = menuTimeUsec() + 3000000;
        D_80327910 = menuTimeUsec() + 6000000;
        D_80327918 = menuTimeUsec() + 6000000;
        D_80327920 = D_80327921 = D_80327922 = 0;
        D_803278F0 = 0;
        if (D_80327B34 != -1) {
            soundStopSlot(D_80327B34);
            D_80327B34 = -1;
        }
        music = 11;
        break;
    case 14:
        D_803276E0 = 15;
        D_80327A6C = stringLength((u8 *)&D_80132C9C);
        D_80327A60 = menuTimeUsec();
        D_80327A58 = menuTimeUsec() + 9000000;
        D_80327A78 = menuTimeUsec();
        D_80327A80 = menuTimeUsec() + 3000000;
        D_80327A88 = menuTimeUsec() + 6000000;
        D_80327A92 = D_80327A91 = D_80327A90 = 0;
        D_80327A68 = 0;
        music = 6;
        break;
    default:
        return;
    }
    gameMusicStop();
    audioForwardCall80079C20(music);
    musicSetVolume((s16)((u32)D_80125794 << 12));
}

void introScreenDrawState01(void) {
    Gfx *temp_v0;

    temp_v0 = D_803276D4;
    (*(s32 *)((u8 *)(temp_v0) + 8)) = 0xBA000E02;
    (*(s32 *)((u8 *)(temp_v0) + 0xC)) = 0x8000;
    (*(s32 *)((u8 *)(temp_v0) + 0x10)) = 0xFC119623;
    (*(s32 *)((u8 *)(temp_v0) + 0x18)) = 0xFA000101;
    temp_v0->words.w0 = 0xB900031D;
    temp_v0->words.w1 = 0x504240;
    (*(s32 *)((u8 *)(temp_v0) + 0x14)) = 0xFF2FFFFF;
    (*(s32 *)((u8 *)(temp_v0) + 0x1C)) = (s32) (D_8032770C | ~0xFF);
    (*(s32 *)((u8 *)(temp_v0) + 0x20)) = 0xFD100000;
    D_803276D4 = temp_v0 + 8;
    D_803276D4 = temp_v0 + 0x10;
    D_803276D4 = temp_v0 + 0x18;
    D_803276D4 = temp_v0 + 0x20;
    D_803276D4 = temp_v0 + 0x28;
    D_803276D4 = temp_v0 + 0x30;
    (*(s32 *)((u8 *)(temp_v0) + 0x28)) = 0xE8000000;
    D_803276D4 = temp_v0 + 0x38;
    (*(s32 *)((u8 *)(temp_v0) + 0x34)) = 0x07000000;
    D_803276D4 = temp_v0 + 0x40;
    (*(s32 *)((u8 *)(temp_v0) + 0x38)) = 0xE6000000;
    D_803276D4 = temp_v0 + 0x48;
    (*(s32 *)((u8 *)(temp_v0) + 0x40)) = 0xF0000000;
    (*(s32 *)((u8 *)(temp_v0) + 0x2C)) = 0;
    (*(s32 *)((u8 *)(temp_v0) + 0x30)) = 0xF5000100;
    (*(s32 *)((u8 *)(temp_v0) + 0x3C)) = 0;
    (*(s32 *)((u8 *)(temp_v0) + 0x44)) = 0x073FC000;
    D_803276D4 = temp_v0 + 0x50;
    (*(s32 *)((u8 *)(temp_v0) + 0x48)) = 0xE7000000;
    (*(u8 **)((u8 *)(temp_v0) + 0x24)) = &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 4))];
    (*(s32 *)((u8 *)(temp_v0) + 0x4C)) = 0;
    gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 4))] + 0x200, 2, 1, 0x140, 0xF0, 0x20, 0x20, 0, 0, 0x140, 0xF0, 0, 0, D_800731D8, D_800731D8);
    gfxSetTextRenderState(&D_803276D4);
    textSetColor(0xC8, 0xC8, 0xC8, D_8032770C);
    textSetPosition(0, 0x3A);
    textDrawLinesCentered(&D_803276D4, &D_80132310, 0xC, 0xC, 0, 0x140);
    gfxAppendFilledRect(&D_803276D4, 0, 0, 0x140, 0xF0, 0, 0, 0, D_80327730);
}

void introScreenDrawState02(void) {
    Gfx *temp_v0;

    temp_v0 = D_803276D4;
    (*(s32 *)((u8 *)(temp_v0) + 8)) = 0xBA000E02;
    (*(s32 *)((u8 *)(temp_v0) + 0xC)) = 0x8000;
    (*(s32 *)((u8 *)(temp_v0) + 0x1C)) = -1;
    temp_v0->words.w0 = 0xB900031D;
    temp_v0->words.w1 = 0x504240;
    (*(s32 *)((u8 *)(temp_v0) + 0x10)) = 0xFC119623;
    (*(s32 *)((u8 *)(temp_v0) + 0x14)) = 0xFF2FFFFF;
    (*(s32 *)((u8 *)(temp_v0) + 0x18)) = 0xFA000101;
    (*(s32 *)((u8 *)(temp_v0) + 0x20)) = 0xFD100000;
    (*(s32 *)((u8 *)(temp_v0) + 0x28)) = 0xE8000000;
    (*(s32 *)((u8 *)(temp_v0) + 0x34)) = 0x07000000;
    (*(s32 *)((u8 *)(temp_v0) + 0x38)) = 0xE6000000;
    (*(s32 *)((u8 *)(temp_v0) + 0x40)) = 0xF0000000;
    (*(s32 *)((u8 *)(temp_v0) + 0x48)) = 0xE7000000;
    D_803276D4 = temp_v0 + 8;
    D_803276D4 = temp_v0 + 0x10;
    D_803276D4 = temp_v0 + 0x18;
    D_803276D4 = temp_v0 + 0x20;
    D_803276D4 = temp_v0 + 0x28;
    (*(s32 *)((u8 *)(temp_v0) + 0x2C)) = 0;
    (*(s32 *)((u8 *)(temp_v0) + 0x30)) = 0xF5000100;
    (*(s32 *)((u8 *)(temp_v0) + 0x3C)) = 0;
    (*(s32 *)((u8 *)(temp_v0) + 0x44)) = 0x073FC000;
    (*(s32 *)((u8 *)(temp_v0) + 0x4C)) = 0;
    D_803276D4 = temp_v0 + 0x30;
    (*(u8 **)((u8 *)(temp_v0) + 0x24)) = &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 8))];
    D_803276D4 = temp_v0 + 0x38;
    D_803276D4 = temp_v0 + 0x40;
    D_803276D4 = temp_v0 + 0x48;
    D_803276D4 = temp_v0 + 0x50;
    gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 8))] + 0x200, 2, 1, 0xFC, 0x72, 0x20, 0x20, 0x22, 0x13, 0xFC, 0x72, 0, 0, D_800731DC, D_800731DC);
    gfxSetTextRenderState(&D_803276D4);
    textSetColor(0xC8, 0xC8, 0xC8, 0xFF);
    textSetPosition(0, 0x96);
    textDrawLinesCentered(&D_803276D4, &D_8013246C, 1, 0xC, 0, 0x140);
    gfxAppendFilledRect(&D_803276D4, 0, 0, 0x140, 0xF0, 0, 0, 0, D_80327764);
    gfxAppendFilledRect(&D_803276D4, 0, 0, 0x140, 0xF0, 0, 0, 0, D_80327760);
}

void introScreenDrawState03(void) {
    s32 *var_a1;
    f32 temp_f20;
    Gfx *temp_v0;
    Gfx *temp_v0_2;
    Gfx *temp_v0_3;

    temp_v0 = D_803276D4;
    temp_f20 = D_800731E0;
    temp_v0[1].words.w0 = 0xBA000E02;
    temp_v0[1].words.w1 = 0x8000;
    temp_v0[0].words.w0 = 0xB900031D;
    temp_v0[0].words.w1 = 0x504240;
    temp_v0[2].words.w0 = 0xFC119623;
    temp_v0[2].words.w1 = 0xFF2FFFFF;
    temp_v0[3].words.w0 = 0xFA000101;
    temp_v0[3].words.w1 = (s32) (D_80327794 | ~0xFF);
    temp_v0[4].words.w0 = 0xFD100000;
    D_803276D4 = temp_v0 + 6;
    temp_v0[5].words.w0 = 0xE8000000;
    D_803276D4 = temp_v0 + 7;
    temp_v0[5].words.w1 = 0;
    temp_v0[6].words.w0 = 0xF5000100;
    temp_v0[6].words.w1 = 0x07000000;
    D_803276D4 = temp_v0 + 9;
    temp_v0[7].words.w0 = 0xE6000000;
    temp_v0[7].words.w1 = 0;
    temp_v0[8].words.w0 = 0xF0000000;
    temp_v0[8].words.w1 = 0x073FC000;
    D_803276D4 = temp_v0 + 10;
    temp_v0[9].words.w0 = 0xE7000000;
    temp_v0[4].words.w1 = (u32) ((*(s32 *)((u8 *)(D_803275F4) + 0xC)) + D_803275F4);
    temp_v0[9].words.w1 = 0;
    gfxDrawTextureTileScaled(&D_803276D4, (*(s32 *)((u8 *)(D_803275F4) + 0xC)) + D_803275F4 + 0x200, 2, 1, 0x54, 0x72, 0x20, 0x20, 0x22, 0x13, 0x54, 0x72, 0, 0, temp_f20, temp_f20);
    temp_v0_2 = D_803276D4;
    temp_v0_2[0].words.w0 = 0xFA000101;
    temp_v0_2[0].words.w1 = (s32) (D_80327795 | ~0xFF);
    temp_v0_2[1].words.w0 = 0xFD100000;
    temp_v0_2[2].words.w0 = 0xE8000000;
    temp_v0_2[3].words.w1 = 0x07000000;
    temp_v0_2[2].words.w1 = 0;
    temp_v0_2[3].words.w0 = 0xF5000100;
    temp_v0_2[4].words.w0 = 0xE6000000;
    temp_v0_2[4].words.w1 = 0;
    temp_v0_2[5].words.w0 = 0xF0000000;
    temp_v0_2[5].words.w1 = 0x073FC000;
    temp_v0_2[6].words.w0 = 0xE7000000;
    temp_v0_2[6].words.w1 = 0;
    temp_v0_2[1].words.w1 = (u32) ((*(s32 *)((u8 *)(D_803275F4) + 0x10)) + D_803275F4);
    D_803276D4 = temp_v0_2 + 7;
    gfxDrawTextureTileScaled(&D_803276D4, (*(s32 *)((u8 *)(D_803275F4) + 0x10)) + D_803275F4 + 0x200, 2, 1, 0x54, 0x72, 0x20, 0x20, 0x76, 0x13, 0x54, 0x72, 0, 0, temp_f20, temp_f20);
    temp_v0_3 = D_803276D4;
    temp_v0_3[0].words.w0 = 0xFA000101;
    temp_v0_3[0].words.w1 = (s32) (D_80327796 | ~0xFF);
    temp_v0_3[1].words.w0 = 0xFD100000;
    temp_v0_3[2].words.w0 = 0xE8000000;
    temp_v0_3[3].words.w1 = 0x07000000;
    temp_v0_3[2].words.w1 = 0;
    temp_v0_3[3].words.w0 = 0xF5000100;
    temp_v0_3[4].words.w0 = 0xE6000000;
    temp_v0_3[4].words.w1 = 0;
    temp_v0_3[5].words.w0 = 0xF0000000;
    temp_v0_3[5].words.w1 = 0x073FC000;
    temp_v0_3[6].words.w0 = 0xE7000000;
    temp_v0_3[6].words.w1 = 0;
    temp_v0_3[1].words.w1 = (u32) ((*(s32 *)((u8 *)(D_803275F4) + 0x14)) + D_803275F4);
    D_803276D4 = temp_v0_3 + 7;
    gfxDrawTextureTileScaled(&D_803276D4, (*(s32 *)((u8 *)(D_803275F4) + 0x14)) + D_803275F4 + 0x200, 2, 1, 0x54, 0x72, 0x20, 0x20, 0xCA, 0x13, 0x54, 0x72, 0, 0, temp_f20, temp_f20);
    gfxSetTextRenderState(&D_803276D4);
    textSetColor(0xC8, 0xC8, 0xC8, 0xFF);
    textSetPosition(0, 0x96);
    switch (D_80327790) {
    case 0:
        var_a1 = &D_80132490;
block_10:
        textDrawLinesCentered(&D_803276D4, var_a1, 1, 0xC, 0, 0x140);
        return;
    case 1:
        var_a1 = &D_801324A0;
        goto block_10;
    case 2:
        textDrawLinesCentered(&D_803276D4, &D_auto_801324C4, 1, 0xC, 0, 0x140);
        gfxAppendFilledRect(&D_803276D4, 0, 0, 0x140, 0xF0, 0, 0, 0, D_80327734);
        return;
    }
}

void introScreenDrawState05(void) {
    s32 *var_a1;
    f32 temp_f20;
    Gfx *temp_v0;
    Gfx *temp_v0_2;
    Gfx *temp_v0_3;

    temp_v0 = D_803276D4;
    temp_f20 = D_800731E4;
    temp_v0[1].words.w0 = 0xBA000E02;
    temp_v0[1].words.w1 = 0x8000;
    temp_v0[0].words.w0 = 0xB900031D;
    temp_v0[0].words.w1 = 0x504240;
    temp_v0[2].words.w0 = 0xFC119623;
    temp_v0[2].words.w1 = 0xFF2FFFFF;
    temp_v0[3].words.w0 = 0xFA000101;
    temp_v0[3].words.w1 = (s32) (D_80327808 | ~0xFF);
    temp_v0[4].words.w0 = 0xFD100000;
    D_803276D4 = temp_v0 + 6;
    temp_v0[5].words.w0 = 0xE8000000;
    D_803276D4 = temp_v0 + 7;
    temp_v0[5].words.w1 = 0;
    temp_v0[6].words.w0 = 0xF5000100;
    temp_v0[6].words.w1 = 0x07000000;
    D_803276D4 = temp_v0 + 9;
    temp_v0[7].words.w0 = 0xE6000000;
    temp_v0[7].words.w1 = 0;
    temp_v0[8].words.w0 = 0xF0000000;
    temp_v0[8].words.w1 = 0x073FC000;
    D_803276D4 = temp_v0 + 10;
    temp_v0[9].words.w0 = 0xE7000000;
    temp_v0[4].words.w1 = (u32) ((*(s32 *)((u8 *)(D_803275F4) + 4)) + D_803275F4);
    temp_v0[9].words.w1 = 0;
    gfxDrawTextureTileScaled(&D_803276D4, (*(s32 *)((u8 *)(D_803275F4) + 4)) + D_803275F4 + 0x200, 2, 1, 0x54, 0x72, 0x20, 0x20, 0x22, 0x13, 0x54, 0x72, 0, 0, temp_f20, temp_f20);
    temp_v0_2 = D_803276D4;
    temp_v0_2[0].words.w0 = 0xFA000101;
    temp_v0_2[0].words.w1 = (s32) (D_80327809 | ~0xFF);
    temp_v0_2[1].words.w0 = 0xFD100000;
    temp_v0_2[2].words.w0 = 0xE8000000;
    temp_v0_2[3].words.w1 = 0x07000000;
    temp_v0_2[2].words.w1 = 0;
    temp_v0_2[3].words.w0 = 0xF5000100;
    temp_v0_2[4].words.w0 = 0xE6000000;
    temp_v0_2[4].words.w1 = 0;
    temp_v0_2[5].words.w0 = 0xF0000000;
    temp_v0_2[5].words.w1 = 0x073FC000;
    temp_v0_2[6].words.w0 = 0xE7000000;
    temp_v0_2[6].words.w1 = 0;
    temp_v0_2[1].words.w1 = (u32) ((*(s32 *)((u8 *)(D_803275F4) + 8)) + D_803275F4);
    D_803276D4 = temp_v0_2 + 7;
    gfxDrawTextureTileScaled(&D_803276D4, (*(s32 *)((u8 *)(D_803275F4) + 8)) + D_803275F4 + 0x200, 2, 1, 0x54, 0x72, 0x20, 0x20, 0x76, 0x13, 0x54, 0x72, 0, 0, temp_f20, temp_f20);
    temp_v0_3 = D_803276D4;
    temp_v0_3[0].words.w0 = 0xFA000101;
    temp_v0_3[0].words.w1 = (s32) (D_8032780A | ~0xFF);
    temp_v0_3[1].words.w0 = 0xFD100000;
    temp_v0_3[2].words.w0 = 0xE8000000;
    temp_v0_3[3].words.w1 = 0x07000000;
    temp_v0_3[2].words.w1 = 0;
    temp_v0_3[3].words.w0 = 0xF5000100;
    temp_v0_3[4].words.w0 = 0xE6000000;
    temp_v0_3[4].words.w1 = 0;
    temp_v0_3[5].words.w0 = 0xF0000000;
    temp_v0_3[5].words.w1 = 0x073FC000;
    temp_v0_3[6].words.w0 = 0xE7000000;
    temp_v0_3[6].words.w1 = 0;
    temp_v0_3[1].words.w1 = (u32) ((*(s32 *)((u8 *)(D_803275F4) + 0xC)) + D_803275F4);
    D_803276D4 = temp_v0_3 + 7;
    gfxDrawTextureTileScaled(&D_803276D4, (*(s32 *)((u8 *)(D_803275F4) + 0xC)) + D_803275F4 + 0x200, 2, 1, 0x54, 0x72, 0x20, 0x20, 0xCA, 0x13, 0x54, 0x72, 0, 0, temp_f20, temp_f20);
    gfxSetTextRenderState(&D_803276D4);
    textSetColor(0xC8, 0xC8, 0xC8, 0xFF);
    textSetPosition(0x28, 0x96);
    switch (D_8032780C) {
    case 0:
        var_a1 = &D_80132634;
block_10:
        textDrawLinesLeft(&D_803276D4, var_a1, 2, 0xC, D_80327B30);
        return;
    case 1:
        var_a1 = &D_80132660;
        goto block_10;
    case 2:
        textDrawLinesLeft(&D_803276D4, &D_8013269C, 1, 0xC, D_80327B30);
        gfxAppendFilledRect(&D_803276D4, 0, 0, 0x140, 0xF0, 0, 0, 0, (s32) D_8032780B);
        return;
    }
}

void introScreenDrawState06(void) {
    s32 *var_a1;
    f32 temp_f20;
    Gfx *temp_v0;
    Gfx *temp_v0_2;
    Gfx *temp_v0_3;

    temp_v0 = D_803276D4;
    temp_f20 = D_800731E8;
    temp_v0[1].words.w0 = 0xBA000E02;
    temp_v0[1].words.w1 = 0x8000;
    temp_v0[0].words.w0 = 0xB900031D;
    temp_v0[0].words.w1 = 0x504240;
    temp_v0[2].words.w0 = 0xFC119623;
    temp_v0[2].words.w1 = 0xFF2FFFFF;
    temp_v0[3].words.w0 = 0xFA000101;
    temp_v0[3].words.w1 = (s32) (D_80327848 | ~0xFF);
    temp_v0[4].words.w0 = 0xFD100000;
    D_803276D4 = temp_v0 + 6;
    temp_v0[5].words.w0 = 0xE8000000;
    D_803276D4 = temp_v0 + 7;
    temp_v0[5].words.w1 = 0;
    temp_v0[6].words.w0 = 0xF5000100;
    temp_v0[6].words.w1 = 0x07000000;
    D_803276D4 = temp_v0 + 9;
    temp_v0[7].words.w0 = 0xE6000000;
    temp_v0[7].words.w1 = 0;
    temp_v0[8].words.w0 = 0xF0000000;
    temp_v0[8].words.w1 = 0x073FC000;
    D_803276D4 = temp_v0 + 10;
    temp_v0[9].words.w0 = 0xE7000000;
    temp_v0[4].words.w1 = (u32) ((*(s32 *)((u8 *)(D_803275F4) + 0x10)) + D_803275F4);
    temp_v0[9].words.w1 = 0;
    gfxDrawTextureTileScaled(&D_803276D4, (*(s32 *)((u8 *)(D_803275F4) + 0x10)) + D_803275F4 + 0x200, 2, 1, 0x54, 0x72, 0x20, 0x20, 0x22, 0x13, 0x54, 0x72, 0, 0, temp_f20, temp_f20);
    temp_v0_2 = D_803276D4;
    temp_v0_2[0].words.w0 = 0xFA000101;
    temp_v0_2[0].words.w1 = (s32) (D_80327849 | ~0xFF);
    temp_v0_2[1].words.w0 = 0xFD100000;
    temp_v0_2[2].words.w0 = 0xE8000000;
    temp_v0_2[3].words.w1 = 0x07000000;
    temp_v0_2[2].words.w1 = 0;
    temp_v0_2[3].words.w0 = 0xF5000100;
    temp_v0_2[4].words.w0 = 0xE6000000;
    temp_v0_2[4].words.w1 = 0;
    temp_v0_2[5].words.w0 = 0xF0000000;
    temp_v0_2[5].words.w1 = 0x073FC000;
    temp_v0_2[6].words.w0 = 0xE7000000;
    temp_v0_2[6].words.w1 = 0;
    temp_v0_2[1].words.w1 = (u32) ((*(s32 *)((u8 *)(D_803275F4) + 0x14)) + D_803275F4);
    D_803276D4 = temp_v0_2 + 7;
    gfxDrawTextureTileScaled(&D_803276D4, (*(s32 *)((u8 *)(D_803275F4) + 0x14)) + D_803275F4 + 0x200, 2, 1, 0x54, 0x72, 0x20, 0x20, 0x76, 0x13, 0x54, 0x72, 0, 0, temp_f20, temp_f20);
    temp_v0_3 = D_803276D4;
    temp_v0_3[0].words.w0 = 0xFA000101;
    temp_v0_3[0].words.w1 = (s32) (D_8032784A | ~0xFF);
    temp_v0_3[1].words.w0 = 0xFD100000;
    temp_v0_3[2].words.w0 = 0xE8000000;
    temp_v0_3[3].words.w1 = 0x07000000;
    temp_v0_3[2].words.w1 = 0;
    temp_v0_3[3].words.w0 = 0xF5000100;
    temp_v0_3[4].words.w0 = 0xE6000000;
    temp_v0_3[4].words.w1 = 0;
    temp_v0_3[5].words.w0 = 0xF0000000;
    temp_v0_3[5].words.w1 = 0x073FC000;
    temp_v0_3[6].words.w0 = 0xE7000000;
    temp_v0_3[6].words.w1 = 0;
    temp_v0_3[1].words.w1 = (u32) ((*(s32 *)((u8 *)(D_803275F4) + 0x18)) + D_803275F4);
    D_803276D4 = temp_v0_3 + 7;
    gfxDrawTextureTileScaled(&D_803276D4, (*(s32 *)((u8 *)(D_803275F4) + 0x18)) + D_803275F4 + 0x200, 2, 1, 0x54, 0x72, 0x20, 0x20, 0xCA, 0x13, 0x54, 0x72, 0, 0, temp_f20, temp_f20);
    gfxSetTextRenderState(&D_803276D4);
    textSetColor(0xC8, 0xC8, 0xC8, 0xFF);
    textSetPosition(0x28, 0x96);
    switch (D_8032784C) {
    case 0:
        var_a1 = &D_801326C4;
block_10:
        textDrawLinesLeft(&D_803276D4, var_a1, 2, 0xC, D_80327B30);
        return;
    case 1:
        var_a1 = &D_80132704;
        goto block_10;
    case 2:
        textDrawLinesLeft(&D_803276D4, &D_8013273C, 1, 0xC, D_80327B30);
        gfxAppendFilledRect(&D_803276D4, 0, 0, 0x140, 0xF0, 0, 0, 0, (s32) D_8032784B);
        return;
    }
}

void introScreenDrawState07(void) {
    Gfx *temp_v0;

    temp_v0 = D_803276D4;
    (*(s32 *)((u8 *)(temp_v0) + 8)) = 0xBA000E02;
    (*(s32 *)((u8 *)(temp_v0) + 0xC)) = 0x8000;
    (*(s32 *)((u8 *)(temp_v0) + 0x1C)) = -1;
    temp_v0->words.w0 = 0xB900031D;
    temp_v0->words.w1 = 0x504240;
    (*(s32 *)((u8 *)(temp_v0) + 0x10)) = 0xFC119623;
    (*(s32 *)((u8 *)(temp_v0) + 0x14)) = 0xFF2FFFFF;
    (*(s32 *)((u8 *)(temp_v0) + 0x18)) = 0xFA000101;
    (*(s32 *)((u8 *)(temp_v0) + 0x20)) = 0xFD100000;
    (*(s32 *)((u8 *)(temp_v0) + 0x28)) = 0xE8000000;
    (*(s32 *)((u8 *)(temp_v0) + 0x34)) = 0x07000000;
    (*(s32 *)((u8 *)(temp_v0) + 0x38)) = 0xE6000000;
    (*(s32 *)((u8 *)(temp_v0) + 0x40)) = 0xF0000000;
    (*(s32 *)((u8 *)(temp_v0) + 0x48)) = 0xE7000000;
    D_803276D4 = temp_v0 + 8;
    D_803276D4 = temp_v0 + 0x10;
    D_803276D4 = temp_v0 + 0x18;
    D_803276D4 = temp_v0 + 0x20;
    D_803276D4 = temp_v0 + 0x28;
    D_803276D4 = temp_v0 + 0x30;
    (*(s32 *)((u8 *)(temp_v0) + 0x2C)) = 0;
    (*(s32 *)((u8 *)(temp_v0) + 0x30)) = 0xF5000100;
    (*(s32 *)((u8 *)(temp_v0) + 0x3C)) = 0;
    (*(s32 *)((u8 *)(temp_v0) + 0x44)) = 0x073FC000;
    (*(s32 *)((u8 *)(temp_v0) + 0x4C)) = 0;
    D_803276D4 = temp_v0 + 0x38;
    (*(u8 **)((u8 *)(temp_v0) + 0x24)) = &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x1C))];
    D_803276D4 = temp_v0 + 0x40;
    D_803276D4 = temp_v0 + 0x48;
    D_803276D4 = temp_v0 + 0x50;
    gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x1C))] + 0x200, 2, 1, 0xFC, 0x72, 0x20, 0x20, 0x22, 0x13, 0xFC, 0x72, 0, 0, D_800731EC, D_800731EC);
    gfxSetTextRenderState(&D_803276D4);
    textSetColor(0xC8, 0xC8, 0xC8, 0xFF);
    textSetPosition(0x28, 0x96);
    textDrawLinesCentered(&D_803276D4, (u8 *) D_80132754, 1, 0xC, 0, 0x140);
    gfxAppendFilledRect(&D_803276D4, 0, 0, 0x140, 0xF0, 0, 0, 0, D_80327880);
}

void introScreenDrawState08(void) {
    s32 *var_a1;
    s32 var_a2;
    f32 temp_f20;
    Gfx *temp_v0;
    Gfx *temp_v0_2;
    Gfx *temp_v0_3;

    temp_v0 = D_803276D4;
    temp_f20 = D_800731F0;
    temp_v0[1].words.w0 = 0xBA000E02;
    temp_v0[1].words.w1 = 0x8000;
    temp_v0[0].words.w0 = 0xB900031D;
    temp_v0[0].words.w1 = 0x504240;
    temp_v0[2].words.w0 = 0xFC119623;
    temp_v0[2].words.w1 = 0xFF2FFFFF;
    temp_v0[3].words.w0 = 0xFA000101;
    temp_v0[3].words.w1 = (s32) (D_803278B8 | ~0xFF);
    temp_v0[4].words.w0 = 0xFD100000;
    D_803276D4 = temp_v0 + 6;
    temp_v0[5].words.w0 = 0xE8000000;
    D_803276D4 = temp_v0 + 7;
    temp_v0[5].words.w1 = 0;
    temp_v0[6].words.w0 = 0xF5000100;
    temp_v0[6].words.w1 = 0x07000000;
    D_803276D4 = temp_v0 + 9;
    temp_v0[7].words.w0 = 0xE6000000;
    temp_v0[7].words.w1 = 0;
    temp_v0[8].words.w0 = 0xF0000000;
    temp_v0[8].words.w1 = 0x073FC000;
    D_803276D4 = temp_v0 + 10;
    temp_v0[9].words.w0 = 0xE7000000;
    temp_v0[4].words.w1 = (u32) ((*(s32 *)((u8 *)(D_803275F4) + 0x20)) + D_803275F4);
    temp_v0[9].words.w1 = 0;
    gfxDrawTextureTileScaled(&D_803276D4, (*(s32 *)((u8 *)(D_803275F4) + 0x20)) + D_803275F4 + 0x200, 2, 1, 0xFC, 0x72, 0x20, 0x20, 0x22, 0x13, 0xFC, 0x72, 0, 0, temp_f20, temp_f20);
    temp_v0_2 = D_803276D4;
    temp_v0_2[0].words.w0 = 0xFA000101;
    temp_v0_2[0].words.w1 = (s32) (D_803278B9 | ~0xFF);
    temp_v0_2[1].words.w0 = 0xFD100000;
    temp_v0_2[2].words.w0 = 0xE8000000;
    temp_v0_2[3].words.w1 = 0x07000000;
    temp_v0_2[2].words.w1 = 0;
    temp_v0_2[3].words.w0 = 0xF5000100;
    temp_v0_2[4].words.w0 = 0xE6000000;
    temp_v0_2[4].words.w1 = 0;
    temp_v0_2[5].words.w0 = 0xF0000000;
    temp_v0_2[5].words.w1 = 0x073FC000;
    temp_v0_2[6].words.w0 = 0xE7000000;
    temp_v0_2[6].words.w1 = 0;
    temp_v0_2[1].words.w1 = (u32) ((*(s32 *)((u8 *)(D_803275F4) + 0x24)) + D_803275F4);
    D_803276D4 = temp_v0_2 + 7;
    gfxDrawTextureTileScaled(&D_803276D4, (*(s32 *)((u8 *)(D_803275F4) + 0x24)) + D_803275F4 + 0x200, 2, 1, 0xFC, 0x72, 0x20, 0x20, 0x22, 0x13, 0xFC, 0x72, 0, 0, temp_f20, temp_f20);
    temp_v0_3 = D_803276D4;
    temp_v0_3[0].words.w0 = 0xFA000101;
    temp_v0_3[0].words.w1 = (s32) (D_803278BA | ~0xFF);
    temp_v0_3[1].words.w0 = 0xFD100000;
    temp_v0_3[2].words.w0 = 0xE8000000;
    temp_v0_3[3].words.w1 = 0x07000000;
    temp_v0_3[2].words.w1 = 0;
    temp_v0_3[3].words.w0 = 0xF5000100;
    temp_v0_3[4].words.w0 = 0xE6000000;
    temp_v0_3[4].words.w1 = 0;
    temp_v0_3[5].words.w0 = 0xF0000000;
    temp_v0_3[5].words.w1 = 0x073FC000;
    temp_v0_3[6].words.w0 = 0xE7000000;
    temp_v0_3[6].words.w1 = 0;
    temp_v0_3[1].words.w1 = (u32) ((*(s32 *)((u8 *)(D_803275F4) + 0x28)) + D_803275F4);
    D_803276D4 = temp_v0_3 + 7;
    gfxDrawTextureTileScaled(&D_803276D4, (*(s32 *)((u8 *)(D_803275F4) + 0x28)) + D_803275F4 + 0x200, 2, 1, 0xFC, 0x72, 0x20, 0x20, 0x22, 0x13, 0xFC, 0x72, 0, 0, temp_f20, temp_f20);
    gfxSetTextRenderState(&D_803276D4);
    textSetColor(0xC8, 0xC8, 0xC8, 0xFF);
    textSetPosition(0x28, 0x96);
    switch (D_803278BC) {
    case 0:
        var_a1 = &D_80132778;
        var_a2 = 2;
block_10:
        textDrawLinesCentered(&D_803276D4, var_a1, var_a2, 0xC, 0, 0x140);
        return;
    case 1:
        var_a1 = &D_801327A8;
        var_a2 = 1;
        goto block_10;
    case 2:
        textDrawLinesCentered(&D_803276D4, &D_801327C8, 1, 0xC, 0, 0x140);
        gfxAppendFilledRect(&D_803276D4, 0, 0, 0x140, 0xF0, 0, 0, 0, (s32) D_803278BB);
        return;
    }
}

void introScreenDrawState0A(void) {
    s32 *var_a1;
    f32 temp_f20;
    Gfx *temp_v0;
    Gfx *temp_v0_2;
    Gfx *temp_v0_3;

    temp_v0 = D_803276D4;
    temp_f20 = D_800731F4;
    temp_v0[1].words.w0 = 0xBA000E02;
    temp_v0[1].words.w1 = 0x8000;
    temp_v0[0].words.w0 = 0xB900031D;
    temp_v0[0].words.w1 = 0x504240;
    temp_v0[2].words.w0 = 0xFC119623;
    temp_v0[2].words.w1 = 0xFF2FFFFF;
    temp_v0[3].words.w0 = 0xFA000101;
    temp_v0[3].words.w1 = (s32) (D_80327920 | ~0xFF);
    temp_v0[4].words.w0 = 0xFD100000;
    D_803276D4 = temp_v0 + 6;
    temp_v0[5].words.w0 = 0xE8000000;
    D_803276D4 = temp_v0 + 7;
    temp_v0[5].words.w1 = 0;
    temp_v0[6].words.w0 = 0xF5000100;
    temp_v0[6].words.w1 = 0x07000000;
    D_803276D4 = temp_v0 + 9;
    temp_v0[7].words.w0 = 0xE6000000;
    temp_v0[7].words.w1 = 0;
    temp_v0[8].words.w0 = 0xF0000000;
    temp_v0[8].words.w1 = 0x073FC000;
    D_803276D4 = temp_v0 + 10;
    temp_v0[9].words.w0 = 0xE7000000;
    temp_v0[4].words.w1 = (u32) ((*(s32 *)((u8 *)(D_803275F4) + 4)) + D_803275F4);
    temp_v0[9].words.w1 = 0;
    gfxDrawTextureTileScaled(&D_803276D4, (*(s32 *)((u8 *)(D_803275F4) + 4)) + D_803275F4 + 0x200, 2, 1, 0x54, 0x72, 0x20, 0x20, 0x22, 0x13, 0x54, 0x72, 0, 0, temp_f20, temp_f20);
    temp_v0_2 = D_803276D4;
    temp_v0_2[0].words.w0 = 0xFA000101;
    temp_v0_2[0].words.w1 = (s32) (D_80327921 | ~0xFF);
    temp_v0_2[1].words.w0 = 0xFD100000;
    temp_v0_2[2].words.w0 = 0xE8000000;
    temp_v0_2[3].words.w1 = 0x07000000;
    temp_v0_2[2].words.w1 = 0;
    temp_v0_2[3].words.w0 = 0xF5000100;
    temp_v0_2[4].words.w0 = 0xE6000000;
    temp_v0_2[4].words.w1 = 0;
    temp_v0_2[5].words.w0 = 0xF0000000;
    temp_v0_2[5].words.w1 = 0x073FC000;
    temp_v0_2[6].words.w0 = 0xE7000000;
    temp_v0_2[6].words.w1 = 0;
    temp_v0_2[1].words.w1 = (u32) ((*(s32 *)((u8 *)(D_803275F4) + 8)) + D_803275F4);
    D_803276D4 = temp_v0_2 + 7;
    gfxDrawTextureTileScaled(&D_803276D4, (*(s32 *)((u8 *)(D_803275F4) + 8)) + D_803275F4 + 0x200, 2, 1, 0x54, 0x72, 0x20, 0x20, 0x76, 0x13, 0x54, 0x72, 0, 0, temp_f20, temp_f20);
    temp_v0_3 = D_803276D4;
    temp_v0_3[0].words.w0 = 0xFA000101;
    temp_v0_3[0].words.w1 = (s32) (D_80327922 | ~0xFF);
    temp_v0_3[1].words.w0 = 0xFD100000;
    temp_v0_3[2].words.w0 = 0xE8000000;
    temp_v0_3[3].words.w1 = 0x07000000;
    temp_v0_3[2].words.w1 = 0;
    temp_v0_3[3].words.w0 = 0xF5000100;
    temp_v0_3[4].words.w0 = 0xE6000000;
    temp_v0_3[4].words.w1 = 0;
    temp_v0_3[5].words.w0 = 0xF0000000;
    temp_v0_3[5].words.w1 = 0x073FC000;
    temp_v0_3[6].words.w0 = 0xE7000000;
    temp_v0_3[6].words.w1 = 0;
    temp_v0_3[1].words.w1 = (u32) ((*(s32 *)((u8 *)(D_803275F4) + 0xC)) + D_803275F4);
    D_803276D4 = temp_v0_3 + 7;
    gfxDrawTextureTileScaled(&D_803276D4, (*(s32 *)((u8 *)(D_803275F4) + 0xC)) + D_803275F4 + 0x200, 2, 1, 0x54, 0x72, 0x20, 0x20, 0xCA, 0x13, 0x54, 0x72, 0, 0, temp_f20, temp_f20);
    switch (D_803278F0) {
    case 0:
        gfxSetTextRenderState(&D_803276D4);
        textSetColor(0xC8, 0xC8, 0xC8, 0xFF);
        textSetPosition(0x28, 0x96);
        var_a1 = &D_80132994;
block_10:
        textDrawLinesCentered(&D_803276D4, var_a1, 2, 0xC, 0, 0x140);
        return;
    case 1:
        gfxSetTextRenderState(&D_803276D4);
        textSetColor(0xC8, 0xC8, 0xC8, 0xFF);
        textSetPosition(0x28, 0x96);
        var_a1 = &D_801329C8;
        goto block_10;
    case 2:
        gfxSetTextRenderState(&D_803276D4);
        textSetColor(0xC8, 0xC8, 0xC8, 0xFF);
        textSetPosition(0x28, 0x96);
        textDrawLinesCentered(&D_803276D4, &D_80132A04, 2, 0xC, 0, 0x140);
        gfxAppendFilledRect(&D_803276D4, 0, 0, 0x140, 0xF0, 0, 0, 0, (s32) D_80327923);
        return;
    }
}

static void menuBeginPanels(void) {
    gDPSetRenderMode(D_803276D4++, 0x504240, 0);
    gDPSetTextureLUT(D_803276D4++, G_TT_RGBA16);
    gDPSetCombine(D_803276D4++, 0x119623, 0xFF2FFFFF);
}

static void menuDrawPanel(s32 index, u8 alpha, s32 x, s32 width, f32 scale) {
    u8 *palette = D_803275F4 + ((u32 *)D_803275F4)[index];

    gDPSetPrimColor(D_803276D4++, 1, 1, 255, 255, 255, alpha);
    gDPLoadTLUT_pal256(D_803276D4++, palette);
    gfxDrawTextureTileScaled(&D_803276D4, palette + 512, 2, 1, width, 114, 32, 32,
                  x, 19, width, 114, 0, 0, scale, scale);
}

void introScreenDrawState0B(void) {
    char *text;

    menuBeginPanels();
    menuDrawPanel(4, D_80327970, 34, 84, D_800731F8);
    menuDrawPanel(5, D_80327971, 118, 84, D_800731F8);
    menuDrawPanel(6, D_80327972, 202, 84, D_800731F8);
    if ((u32)D_80327948 <= 2) {
        gfxSetTextRenderState((Unknown800AB128 **)&D_803276D4);
        textSetColor(200, 200, 200, 255);
        textSetPosition(40, 150);
        text = D_80327948 == 0 ? D_80132A34 : (D_80327948 == 1 ? D_80132A78 : D_80132AA8);
        textDrawLinesCentered(&D_803276D4, (u8 *)text, D_80327948 == 2 ? 1 : 2, 12, 0, 320);
        if (D_80327948 == 2) {
            gfxAppendFilledRect(&D_803276D4, 0, 0, 320, 240, 0, 0, 0, D_80327978);
        }
    }
    gfxAppendFilledRect(&D_803276D4, 0, 0, 320, 240, 0, 0, 0, D_80327974);
}

void introScreenDrawState0C(void) {
    menuBeginPanels();
    menuDrawPanel(7, D_803279D8, 34, 252, D_800731FC);
    menuDrawPanel(8, D_803279D9, 34, 252, D_800731FC);
    menuDrawPanel(9, D_803279DA, 34, 252, D_800731FC);
    menuDrawPanel(10, D_803279DB, 34, 252, D_800731FC);
    menuDrawPanel(11, D_803279DC, 34, 252, D_800731FC);
    if (D_803279E8) {
        gfxAppendFilledRect(&D_803276D4, 0, 0, 320, 240, 255, 255, 255, 255);
        D_803279E9 = D_803279E8 = 0;
    }
    gfxAppendFilledRect(&D_803276D4, 0, 0, 320, 240, 0, 0, 0, D_803279E4);
}

void introScreenDrawState0D(void) {
    Gfx *temp_v0;

    temp_v0 = D_803276D4;
    (*(s32 *)((u8 *)(temp_v0) + 8)) = 0xBA000E02;
    (*(s32 *)((u8 *)(temp_v0) + 0xC)) = 0x8000;
    (*(s32 *)((u8 *)(temp_v0) + 0x1C)) = -1;
    temp_v0->words.w0 = 0xB900031D;
    temp_v0->words.w1 = 0x504240;
    (*(s32 *)((u8 *)(temp_v0) + 0x10)) = 0xFC119623;
    (*(s32 *)((u8 *)(temp_v0) + 0x14)) = 0xFF2FFFFF;
    (*(s32 *)((u8 *)(temp_v0) + 0x18)) = 0xFA000101;
    (*(s32 *)((u8 *)(temp_v0) + 0x20)) = 0xFD100000;
    (*(s32 *)((u8 *)(temp_v0) + 0x28)) = 0xE8000000;
    (*(s32 *)((u8 *)(temp_v0) + 0x34)) = 0x07000000;
    (*(s32 *)((u8 *)(temp_v0) + 0x38)) = 0xE6000000;
    (*(s32 *)((u8 *)(temp_v0) + 0x40)) = 0xF0000000;
    (*(s32 *)((u8 *)(temp_v0) + 0x2C)) = 0;
    (*(s32 *)((u8 *)(temp_v0) + 0x30)) = 0xF5000100;
    (*(s32 *)((u8 *)(temp_v0) + 0x3C)) = 0;
    (*(s32 *)((u8 *)(temp_v0) + 0x44)) = 0x073FC000;
    (*(s32 *)((u8 *)(temp_v0) + 0x48)) = 0xE7000000;
    (*(s32 *)((u8 *)(temp_v0) + 0x4C)) = 0;
    (*(u8 **)((u8 *)(temp_v0) + 0x24)) = &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x30))];
    D_803276D4 = temp_v0 + 8;
    D_803276D4 = temp_v0 + 0x10;
    D_803276D4 = temp_v0 + 0x18;
    D_803276D4 = temp_v0 + 0x20;
    D_803276D4 = temp_v0 + 0x28;
    D_803276D4 = temp_v0 + 0x30;
    D_803276D4 = temp_v0 + 0x38;
    D_803276D4 = temp_v0 + 0x40;
    D_803276D4 = temp_v0 + 0x48;
    D_803276D4 = temp_v0 + 0x50;
    gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x30))] + 0x200, 2, 1, 0x140, 0xF0, 0x20, 0x20, 0, 0, 0x140, 0xF0, 0, 0, D_80073200, D_80073200);
    gfxAppendFilledRect(&D_803276D4, 0, 0, 0x140, 0xF0, 0, 0, 0, D_80327A10);
    gfxAppendFilledRect(&D_803276D4, 0, 0, 0x140, 0xF0, 0, 0, 0, D_80327A0C);
}

void introScreenDrawState0F(void) {
    s32 *var_a1;
    f32 temp_f20;
    Gfx *temp_v0;
    Gfx *temp_v0_2;
    Gfx *temp_v0_3;

    temp_v0 = D_803276D4;
    temp_f20 = D_80073204;
    temp_v0[1].words.w0 = 0xBA000E02;
    temp_v0[1].words.w1 = 0x8000;
    temp_v0[0].words.w0 = 0xB900031D;
    temp_v0[0].words.w1 = 0x504240;
    temp_v0[2].words.w0 = 0xFC119623;
    temp_v0[2].words.w1 = 0xFF2FFFFF;
    temp_v0[3].words.w0 = 0xFA000101;
    temp_v0[3].words.w1 = (s32) (D_80327A90 | ~0xFF);
    temp_v0[4].words.w0 = 0xFD100000;
    D_803276D4 = temp_v0 + 6;
    temp_v0[5].words.w0 = 0xE8000000;
    D_803276D4 = temp_v0 + 7;
    temp_v0[5].words.w1 = 0;
    temp_v0[6].words.w0 = 0xF5000100;
    temp_v0[6].words.w1 = 0x07000000;
    D_803276D4 = temp_v0 + 9;
    temp_v0[7].words.w0 = 0xE6000000;
    temp_v0[7].words.w1 = 0;
    temp_v0[8].words.w0 = 0xF0000000;
    temp_v0[8].words.w1 = 0x073FC000;
    D_803276D4 = temp_v0 + 10;
    temp_v0[9].words.w0 = 0xE7000000;
    temp_v0[4].words.w1 = (u32) ((*(s32 *)((u8 *)(D_803275F4) + 4)) + D_803275F4);
    temp_v0[9].words.w1 = 0;
    gfxDrawTextureTileScaled(&D_803276D4, (*(s32 *)((u8 *)(D_803275F4) + 4)) + D_803275F4 + 0x200, 2, 1, 0x54, 0x72, 0x20, 0x20, 0x22, 0x13, 0x54, 0x72, 0, 0, temp_f20, temp_f20);
    temp_v0_2 = D_803276D4;
    temp_v0_2[0].words.w0 = 0xFA000101;
    temp_v0_2[0].words.w1 = (s32) (D_80327A91 | ~0xFF);
    temp_v0_2[1].words.w0 = 0xFD100000;
    temp_v0_2[2].words.w0 = 0xE8000000;
    temp_v0_2[3].words.w1 = 0x07000000;
    temp_v0_2[2].words.w1 = 0;
    temp_v0_2[3].words.w0 = 0xF5000100;
    temp_v0_2[4].words.w0 = 0xE6000000;
    temp_v0_2[4].words.w1 = 0;
    temp_v0_2[5].words.w0 = 0xF0000000;
    temp_v0_2[5].words.w1 = 0x073FC000;
    temp_v0_2[6].words.w0 = 0xE7000000;
    temp_v0_2[6].words.w1 = 0;
    temp_v0_2[1].words.w1 = (u32) ((*(s32 *)((u8 *)(D_803275F4) + 8)) + D_803275F4);
    D_803276D4 = temp_v0_2 + 7;
    gfxDrawTextureTileScaled(&D_803276D4, (*(s32 *)((u8 *)(D_803275F4) + 8)) + D_803275F4 + 0x200, 2, 1, 0x54, 0x72, 0x20, 0x20, 0x76, 0x13, 0x54, 0x72, 0, 0, temp_f20, temp_f20);
    temp_v0_3 = D_803276D4;
    temp_v0_3[0].words.w0 = 0xFA000101;
    temp_v0_3[0].words.w1 = (s32) (D_80327A92 | ~0xFF);
    temp_v0_3[1].words.w0 = 0xFD100000;
    temp_v0_3[2].words.w0 = 0xE8000000;
    temp_v0_3[3].words.w1 = 0x07000000;
    temp_v0_3[2].words.w1 = 0;
    temp_v0_3[3].words.w0 = 0xF5000100;
    temp_v0_3[4].words.w0 = 0xE6000000;
    temp_v0_3[4].words.w1 = 0;
    temp_v0_3[5].words.w0 = 0xF0000000;
    temp_v0_3[5].words.w1 = 0x073FC000;
    temp_v0_3[6].words.w0 = 0xE7000000;
    temp_v0_3[6].words.w1 = 0;
    temp_v0_3[1].words.w1 = (u32) ((*(s32 *)((u8 *)(D_803275F4) + 0xC)) + D_803275F4);
    D_803276D4 = temp_v0_3 + 7;
    gfxDrawTextureTileScaled(&D_803276D4, (*(s32 *)((u8 *)(D_803275F4) + 0xC)) + D_803275F4 + 0x200, 2, 1, 0x54, 0x72, 0x20, 0x20, 0xCA, 0x13, 0x54, 0x72, 0, 0, temp_f20, temp_f20);
    switch (D_80327A68) {
    case 0:
        gfxSetTextRenderState(&D_803276D4);
        textSetColor(0xC8, 0xC8, 0xC8, 0xFF);
        textSetPosition(0x28, 0x96);
        var_a1 = &D_80132C9C;
block_11:
        textDrawLinesCentered(&D_803276D4, var_a1, 1, 0xC, 0, 0x140);
        return;
    case 1:
        gfxSetTextRenderState(&D_803276D4);
        textSetColor(0xC8, 0xC8, 0xC8, 0xFF);
        textSetPosition(0x28, 0x96);
        var_a1 = &D_80132CBC;
        goto block_11;
    case 2:
        gfxSetTextRenderState(&D_803276D4);
        textSetColor(0xC8, 0xC8, 0xC8, 0xFF);
        textSetPosition(0x28, 0x96);
        var_a1 = &D_auto_80132CD8;
        goto block_11;
    }
}

void introScreenDrawState10(void) {
    Gfx *temp_v0;
    Gfx *temp_v0_2;
    f32 temp_f20;

    temp_v0 = D_803276D4;
    temp_f20 = D_80073208;
    (*(s32 *)((u8 *)(temp_v0) + 8)) = 0xBA000E02;
    (*(u8 **)((u8 *)(temp_v0) + 0xC)) = (u8 *)0x8000;
    temp_v0->words.w0 = 0xB900031D;
    temp_v0->words.w1 = 0x504240;
    (*(s32 *)((u8 *)(temp_v0) + 0x10)) = 0xFC119623;
    (*(s32 *)((u8 *)(temp_v0) + 0x14)) = 0xFF2FFFFF;
    (*(s32 *)((u8 *)(temp_v0) + 0x18)) = 0xFA000101;
    (*(s32 *)((u8 *)(temp_v0) + 0x1C)) = (s32) (D_80327AA0 | ~0xFF);
    (*(s32 *)((u8 *)(temp_v0) + 0x20)) = 0xFD100000;
    D_803276D4 = temp_v0 + 8;
    D_803276D4 = temp_v0 + 0x10;
    D_803276D4 = temp_v0 + 0x18;
    D_803276D4 = temp_v0 + 0x20;
    D_803276D4 = temp_v0 + 0x28;
    D_803276D4 = temp_v0 + 0x30;
    D_803276D4 = temp_v0 + 0x38;
    (*(s32 *)((u8 *)(temp_v0) + 0x28)) = 0xE8000000;
    (*(s32 *)((u8 *)(temp_v0) + 0x2C)) = 0;
    (*(s32 *)((u8 *)(temp_v0) + 0x30)) = 0xF5000100;
    D_803276D4 = temp_v0 + 0x40;
    D_803276D4 = temp_v0 + 0x48;
    (*(s32 *)((u8 *)(temp_v0) + 0x34)) = 0x07000000;
    (*(s32 *)((u8 *)(temp_v0) + 0x38)) = 0xE6000000;
    (*(s32 *)((u8 *)(temp_v0) + 0x3C)) = 0;
    (*(s32 *)((u8 *)(temp_v0) + 0x40)) = 0xF0000000;
    (*(s32 *)((u8 *)(temp_v0) + 0x44)) = 0x073FC000;
    D_803276D4 = temp_v0 + 0x50;
    (*(s32 *)((u8 *)(temp_v0) + 0x48)) = 0xE7000000;
    (*(u8 **)((u8 *)(temp_v0) + 0x24)) = &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x10))];
    (*(s32 *)((u8 *)(temp_v0) + 0x4C)) = 0;
    gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x10))] + 0x200, 2, 1, 0xFC, 0x72, 0x20, 0x20, 0x22, 0x13, 0xFC, 0x72, 0, 0, temp_f20, temp_f20);
    temp_v0_2 = D_803276D4;
    temp_v0_2->words.w0 = 0xFA000101;
    temp_v0_2->words.w1 = D_80327AA1 | ~0xFF;
    (*(s32 *)((u8 *)(temp_v0_2) + 8)) = 0xFD100000;
    (*(s32 *)((u8 *)(temp_v0_2) + 0x10)) = 0xE8000000;
    (*(s32 *)((u8 *)(temp_v0_2) + 0x14)) = 0;
    (*(s32 *)((u8 *)(temp_v0_2) + 0x18)) = 0xF5000100;
    (*(s32 *)((u8 *)(temp_v0_2) + 0x1C)) = 0x07000000;
    (*(s32 *)((u8 *)(temp_v0_2) + 0x20)) = 0xE6000000;
    (*(s32 *)((u8 *)(temp_v0_2) + 0x24)) = 0;
    (*(s32 *)((u8 *)(temp_v0_2) + 0x28)) = 0xF0000000;
    (*(s32 *)((u8 *)(temp_v0_2) + 0x2C)) = 0x073FC000;
    (*(s32 *)((u8 *)(temp_v0_2) + 0x30)) = 0xE7000000;
    (*(s32 *)((u8 *)(temp_v0_2) + 0x34)) = 0;
    (*(u8 **)((u8 *)(temp_v0_2) + 0xC)) = &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x14))];
    D_803276D4 = temp_v0_2 + 8;
    D_803276D4 = temp_v0_2 + 0x10;
    D_803276D4 = temp_v0_2 + 0x18;
    D_803276D4 = temp_v0_2 + 0x20;
    D_803276D4 = temp_v0_2 + 0x28;
    D_803276D4 = temp_v0_2 + 0x30;
    D_803276D4 = temp_v0_2 + 0x38;
    gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x14))] + 0x200, 2, 1, 0xFC, 0x72, 0x20, 0x20, 0x22, 0x13, 0xFC, 0x72, 0, 0, temp_f20, temp_f20);
    gfxSetTextRenderState(&D_803276D4);
    textSetColor(0xC8, 0xC8, 0xC8, 0xFF);
    textSetPosition(0x28, 0x96);
    textDrawLinesCentered(&D_803276D4, &D_80132CE8, 3, 0xC, 0, 0x140);
}

void introScreenDrawState11(void) {
    s32 *var_a1;
    s32 var_a2;
    f32 temp_f20;
    Gfx *temp_v0;
    Gfx *temp_v0_2;
    Gfx *temp_v0_3;

    temp_v0 = D_803276D4;
    temp_f20 = D_8007320C;
    temp_v0[1].words.w0 = 0xBA000E02;
    temp_v0[1].words.w1 = 0x8000;
    temp_v0[0].words.w0 = 0xB900031D;
    temp_v0[0].words.w1 = 0x504240;
    temp_v0[2].words.w0 = 0xFC119623;
    temp_v0[2].words.w1 = 0xFF2FFFFF;
    temp_v0[3].words.w0 = 0xFA000101;
    temp_v0[3].words.w1 = -1;
    temp_v0[4].words.w0 = 0xFD100000;
    temp_v0[5].words.w0 = 0xE8000000;
    temp_v0[6].words.w1 = 0x07000000;
    temp_v0[7].words.w0 = 0xE6000000;
    temp_v0[8].words.w0 = 0xF0000000;
    temp_v0[5].words.w1 = 0;
    temp_v0[6].words.w0 = 0xF5000100;
    temp_v0[7].words.w1 = 0;
    temp_v0[8].words.w1 = 0x073FC000;
    temp_v0[9].words.w0 = 0xE7000000;
    temp_v0[9].words.w1 = 0;
    temp_v0[4].words.w1 = (u32) ((*(s32 *)((u8 *)(D_803275F4) + 0x18)) + D_803275F4);
    D_803276D4 = temp_v0 + 10;
    gfxDrawTextureTileScaled(&D_803276D4, (*(s32 *)((u8 *)(D_803275F4) + 0x18)) + D_803275F4 + 0x200, 2, 1, 0xFC, 0x72, 0x20, 0x20, 0x22, 0x13, 0xFC, 0x72, 0, 0, temp_f20, temp_f20);
    temp_v0_2 = D_803276D4;
    temp_v0_2[0].words.w0 = 0xFA000101;
    temp_v0_2[0].words.w1 = (s32) (D_80327AD9 | ~0xFF);
    temp_v0_2[1].words.w0 = 0xFD100000;
    temp_v0_2[2].words.w0 = 0xE8000000;
    temp_v0_2[3].words.w1 = 0x07000000;
    temp_v0_2[4].words.w0 = 0xE6000000;
    temp_v0_2[5].words.w0 = 0xF0000000;
    temp_v0_2[2].words.w1 = 0;
    temp_v0_2[3].words.w0 = 0xF5000100;
    temp_v0_2[4].words.w1 = 0;
    temp_v0_2[5].words.w1 = 0x073FC000;
    temp_v0_2[6].words.w0 = 0xE7000000;
    temp_v0_2[6].words.w1 = 0;
    temp_v0_2[1].words.w1 = (u32) ((*(s32 *)((u8 *)(D_803275F4) + 0x1C)) + D_803275F4);
    D_803276D4 = temp_v0_2 + 7;
    gfxDrawTextureTileScaled(&D_803276D4, (*(s32 *)((u8 *)(D_803275F4) + 0x1C)) + D_803275F4 + 0x200, 2, 1, 0xFC, 0x72, 0x20, 0x20, 0x22, 0x13, 0xFC, 0x72, 0, 0, temp_f20, temp_f20);
    temp_v0_3 = D_803276D4;
    temp_v0_3[0].words.w0 = 0xFA000101;
    temp_v0_3[0].words.w1 = (s32) (D_80327ADA | ~0xFF);
    temp_v0_3[1].words.w0 = 0xFD100000;
    temp_v0_3[2].words.w0 = 0xE8000000;
    temp_v0_3[3].words.w1 = 0x07000000;
    temp_v0_3[4].words.w0 = 0xE6000000;
    temp_v0_3[5].words.w0 = 0xF0000000;
    temp_v0_3[2].words.w1 = 0;
    temp_v0_3[3].words.w0 = 0xF5000100;
    temp_v0_3[4].words.w1 = 0;
    temp_v0_3[5].words.w1 = 0x073FC000;
    temp_v0_3[6].words.w0 = 0xE7000000;
    temp_v0_3[6].words.w1 = 0;
    temp_v0_3[1].words.w1 = (u32) ((*(s32 *)((u8 *)(D_803275F4) + 0x20)) + D_803275F4);
    D_803276D4 = temp_v0_3 + 7;
    gfxDrawTextureTileScaled(&D_803276D4, (*(s32 *)((u8 *)(D_803275F4) + 0x20)) + D_803275F4 + 0x200, 2, 1, 0xFC, 0x72, 0x20, 0x20, 0x22, 0x13, 0xFC, 0x72, 0, 0, temp_f20, temp_f20);
    switch (D_80327AB0) {
    case 0:
        gfxSetTextRenderState(&D_803276D4);
        textSetColor(0xC8, 0xC8, 0xC8, 0xFF);
        textSetPosition(0x28, 0x96);
        var_a1 = &D_80132D40;
        var_a2 = 2;
block_12:
        textDrawLinesCentered(&D_803276D4, var_a1, var_a2, 0xC, 0, 0x140);
        return;
    case 1:
        gfxSetTextRenderState(&D_803276D4);
        textSetColor(0xC8, 0xC8, 0xC8, 0xFF);
        textSetPosition(0x28, 0x96);
        var_a1 = &D_80132D6C;
block_11:
        var_a2 = 1;
        goto block_12;
    case 2:
        gfxSetTextRenderState(&D_803276D4);
        textSetColor(0xC8, 0xC8, 0xC8, 0xFF);
        textSetPosition(0x28, 0x96);
        var_a1 = &D_80132D88;
        goto block_11;
    }
}

void introScreenDrawState12(void) {
    Gfx *temp_v0;
    u8 *var_a1;

    temp_v0 = D_803276D4;
    (*(s32 *)((u8 *)(temp_v0) + 8)) = 0xBA000E02;
    (*(s32 *)((u8 *)(temp_v0) + 0xC)) = 0x8000;
    (*(s32 *)((u8 *)(temp_v0) + 0x1C)) = -1;
    temp_v0->words.w0 = 0xB900031D;
    temp_v0->words.w1 = 0x504240;
    (*(s32 *)((u8 *)(temp_v0) + 0x10)) = 0xFC119623;
    (*(s32 *)((u8 *)(temp_v0) + 0x14)) = 0xFF2FFFFF;
    (*(s32 *)((u8 *)(temp_v0) + 0x18)) = 0xFA000101;
    (*(s32 *)((u8 *)(temp_v0) + 0x20)) = 0xFD100000;
    (*(s32 *)((u8 *)(temp_v0) + 0x28)) = 0xE8000000;
    (*(s32 *)((u8 *)(temp_v0) + 0x34)) = 0x07000000;
    (*(s32 *)((u8 *)(temp_v0) + 0x38)) = 0xE6000000;
    (*(s32 *)((u8 *)(temp_v0) + 0x40)) = 0xF0000000;
    (*(s32 *)((u8 *)(temp_v0) + 0x48)) = 0xE7000000;
    D_803276D4 = temp_v0 + 8;
    D_803276D4 = temp_v0 + 0x10;
    D_803276D4 = temp_v0 + 0x18;
    D_803276D4 = temp_v0 + 0x20;
    D_803276D4 = temp_v0 + 0x28;
    (*(s32 *)((u8 *)(temp_v0) + 0x2C)) = 0;
    (*(s32 *)((u8 *)(temp_v0) + 0x30)) = 0xF5000100;
    (*(s32 *)((u8 *)(temp_v0) + 0x3C)) = 0;
    (*(s32 *)((u8 *)(temp_v0) + 0x44)) = 0x073FC000;
    (*(s32 *)((u8 *)(temp_v0) + 0x4C)) = 0;
    D_803276D4 = temp_v0 + 0x30;
    (*(u8 **)((u8 *)(temp_v0) + 0x24)) = &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x24))];
    D_803276D4 = temp_v0 + 0x38;
    D_803276D4 = temp_v0 + 0x40;
    D_803276D4 = temp_v0 + 0x48;
    D_803276D4 = temp_v0 + 0x50;
    gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x24))] + 0x200, 2, 1, 0xFC, 0x72, 0x20, 0x20, 0x22, 0x13, 0xFC, 0x72, 0, 0, D_auto_80073210, D_auto_80073210);
    gfxSetTextRenderState(&D_803276D4);
    textSetColor(0xC8, 0xC8, 0xC8, 0xFF);
    textSetPosition(0x28, 0x96);
    switch (D_80327AF8) {
    case 0:
        var_a1 = &D_80132DA0;
block_5:
        textDrawLinesCentered(&D_803276D4, var_a1, 5, 0xC, 0, 0x140);
        break;
    case 1:
        var_a1 = &D_auto_80132E58;
        goto block_5;
    }
    gfxAppendFilledRect(&D_803276D4, 0, 0, 0x140, 0xF0, 0, 0, 0, D_80327B00);
    gfxAppendFilledRect(&D_803276D4, 0, 0, 0x140, 0xF0, 0, 0, 0, D_80327AFC);
}
#else
INCLUDE_ASM("span_1000", introScreenUpdateState);
INCLUDE_ASM("span_1000", introScreenDrawState01);
INCLUDE_ASM("span_1000", introScreenDrawState02);
INCLUDE_ASM("span_1000", introScreenDrawState03);
INCLUDE_ASM("span_1000", introScreenDrawState05);
INCLUDE_ASM("span_1000", introScreenDrawState06);
INCLUDE_ASM("span_1000", introScreenDrawState07);
INCLUDE_ASM("span_1000", introScreenDrawState08);
INCLUDE_ASM("span_1000", introScreenDrawState0A);
INCLUDE_ASM("span_1000", introScreenDrawState0B);
INCLUDE_ASM("span_1000", introScreenDrawState0C);
INCLUDE_ASM("span_1000", introScreenDrawState0D);
INCLUDE_ASM("span_1000", introScreenDrawState0F);
INCLUDE_ASM("span_1000", introScreenDrawState10);
INCLUDE_ASM("span_1000", introScreenDrawState11);
INCLUDE_ASM("span_1000", introScreenDrawState12);
#endif
