#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800e9538.h"
#include "game/cart_boot.h"
#include "game/saved_settings.h"
#include "shared/bt_span_1000_code_800f29f0.h"
#include "include_asm.h"

void screenLoadImage7(void) {
    u32 temp_s0;

    temp_s0 = &D_auto_B03DC430 - D_B03D6940;
    D_auto_80327ED8 = -1;
    D_80327EE4 = -1;
    D_auto_80327EEC = 0xFF;
    D_auto_80327ED0 = 0;
    D_auto_80327ED4 = 0;
    D_auto_80327EDC = 0;
    D_auto_80327EE0 = 0;
    D_80327EE8 = 0;
    D_80327EF0 = 0xF;
    cartDmaRead(D_B03D6940, D_803DA800, temp_s0);
    arithDecompressBlock(temp_s0, D_803DA800, 0x25800U, D_803275F4);
    menuLoadBundleForDigit();
    fontInitTable(1U);
}
#ifdef NON_MATCHING
#include "game/menu_graphics.h"

s32 digitScreenDraw(s32 unused) {
    u32 sp44;
    u32 sp4C;
    s32 sp54;
    s32 *sp5C;
    s32 sp6C;
    s32 sp74;
    Gfx *temp_a1;
    Gfx *temp_a3;
    Gfx *temp_v0;
    Gfx *temp_v0_10;
    Gfx *temp_v0_11;
    Gfx *temp_v0_12;
    Gfx *temp_v0_13;
    Gfx *temp_v0_14;
    Gfx *temp_v0_15;
    Gfx *temp_v0_16;
    Gfx *temp_v0_17;
    Gfx *temp_v0_18;
    Gfx *temp_v0_19;
    Gfx *temp_v0_20;
    Gfx *temp_v0_21;
    Gfx *temp_v0_22;
    Gfx *temp_v0_23;
    Gfx *temp_v0_4;
    Gfx *temp_v0_5;
    Gfx *temp_v0_6;
    Gfx *temp_v0_7;
    Gfx *temp_v0_8;
    Gfx *temp_v0_9;
    Gfx *temp_v1;
    Gfx *temp_v1_2;
    Gfx *temp_v1_7;
    Gfx *temp_v1_8;
    Gfx *temp_v1_9;
    f32 temp_f20;
    f32 temp_f20_2;
    f32 temp_f20_3;
    f32 temp_f22;
    s32 *temp_v1_4;
    s32 *temp_v1_6;
    s32 temp_s0;
    s32 temp_s1;
    s32 temp_s6;
    s32 temp_s6_2;
    s32 temp_s6_3;
    s32 temp_s6_4;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v1_3;
    s32 temp_v1_5;
    s32 var_s0;
    s32 var_s3;
    u8 *temp_a2;

    temp_v0 = D_803276D4;
    temp_f20 = D_800735E0;
    var_s3 = 0;
    D_803276D4 = temp_v0 + 7;
    temp_v0->words.w0 = 0xE7000000;
    temp_v0->words.w1 = 0;
    (*(s32 *)((u8 *)(temp_v0) + 8)) = 0xBA001402;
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
    D_803276D4 = temp_v0 + 8;
    (*(s32 *)((u8 *)(temp_v0) + 0x3C)) = 0xC00;
    D_803276D4 = temp_v0 + 10;
    (*(s32 *)((u8 *)(temp_v0) + 0x38)) = 0xBA000903;
    (*(s32 *)((u8 *)(temp_v0) + 0x40)) = 0xBA000E02;
    (*(s32 *)((u8 *)(temp_v0) + 0x44)) = 0x8000;
    (*(s32 *)((u8 *)(temp_v0) + 0x48)) = 0xFCFFFFFF;
    (*(s32 *)((u8 *)(temp_v0) + 0x4C)) = 0xFFFCF279;
    D_803276D4 = temp_v0 + 11;
    (*(s32 *)((u8 *)(temp_v0) + 0x50)) = 0xBA000E02;
    (*(s32 *)((u8 *)(temp_v0) + 0x54)) = 0x8000;
    (*(s32 *)((u8 *)(temp_v0) + 0x58)) = 0xFD100000;
    D_803276D4 = temp_v0 + 17;
    (*(s32 *)((u8 *)(temp_v0) + 0x60)) = 0xE8000000;
    (*(s32 *)((u8 *)(temp_v0) + 0x6C)) = 0x07000000;
    (*(s32 *)((u8 *)(temp_v0) + 0x70)) = 0xE6000000;
    (*(s32 *)((u8 *)(temp_v0) + 0x64)) = 0;
    (*(s32 *)((u8 *)(temp_v0) + 0x68)) = 0xF5000100;
    (*(s32 *)((u8 *)(temp_v0) + 0x74)) = 0;
    (*(s32 *)((u8 *)(temp_v0) + 0x78)) = 0xF0000000;
    (*(s32 *)((u8 *)(temp_v0) + 0x7C)) = 0x073FC000;
    (*(s32 *)((u8 *)(temp_v0) + 0x80)) = 0xE7000000;
    (*(s32 *)((u8 *)(temp_v0) + 0x84)) = 0;
    (*(u8 **)((u8 *)(temp_v0) + 0x5C)) = &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x74))];
    do {
        var_s0 = 0;
loop_2:
        temp_v0_2 = var_s0 << 6;
        var_s0 += 1;
        gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x74))] + 0x200, 2, 1, 0x40, 0x40, 0x20, 0x20, temp_v0_2, var_s3 << 6, 0x40, 0x40, 0, 0, temp_f20, temp_f20);
        if (var_s0 < 6) {
            goto loop_2;
        }
        var_s3 += 1;
    } while (var_s3 < 4);
    temp_a3 = D_803276D4;
    sp44 = 0xB900031D;
    sp4C = 0x504240;
    temp_a3->words.w0 = 0xB900031D;
    temp_v0_3 = D_auto_80327EEC + D_80327EF0;
    D_auto_80327EEC = temp_v0_3;
    D_803276D4 = temp_a3 + 1;
    temp_a3->words.w1 = 0x504240;
    if (temp_v0_3 >= 0x100) {
        D_auto_80327EEC = 0xFF;
    }
    if (D_auto_80327EEC < 0) {
        D_auto_80327EEC = 0;
    }
    D_803276D4 = temp_a3 + 2;
    sp54 = 0xFA000101;
    (*(s32 *)((u8 *)(temp_a3) + 0xC)) = 0x2000;
    (*(s32 *)((u8 *)(temp_a3) + 8)) = 0xBA000C02;
    D_803276D4 = temp_a3 + 3;
    (*(s32 *)((u8 *)(temp_a3) + 0x10)) = 0xFC119623;
    (*(s32 *)((u8 *)(temp_a3) + 0x14)) = 0xFF2FFFFF;
    angleSin(((u16) D_80133FE0 << 8) & 0xFF00);
    temp_a1 = D_803276D4;
    D_803276D4 = temp_a1 + 1;
    temp_a1->words.w0 = 0xFA000101;
    temp_a1->words.w1 = D_auto_80327EEF | ~0xFF;
    temp_s6_2 = tableSelectMode(4U);
    temp_v0_4 = D_803276D4;
    temp_f20_2 = D_auto_800735E4;
    temp_v0_4->words.w0 = 0xFD100000;
    (*(s32 *)((u8 *)(temp_v0_4) + 8)) = 0xE8000000;
    (*(u8 **)((u8 *)(temp_v0_4) + 0x14)) = (u8 *)0x07000000;
    (*(s32 *)((u8 *)(temp_v0_4) + 0x18)) = 0xE6000000;
    (*(s32 *)((u8 *)(temp_v0_4) + 0x20)) = 0xF0000000;
    (*(u8 **)((u8 *)(temp_v0_4) + 0xC)) = NULL;
    (*(u32 *)((u8 *)(temp_v0_4) + 0x10)) = 0xF5000100U;
    (*(s32 *)((u8 *)(temp_v0_4) + 0x1C)) = 0;
    (*(s32 *)((u8 *)(temp_v0_4) + 0x24)) = 0x073FC000;
    (*(s32 *)((u8 *)(temp_v0_4) + 0x28)) = 0xE7000000;
    (*(s32 *)((u8 *)(temp_v0_4) + 0x2C)) = 0;
    temp_v0_4->words.w1 = (u32) &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 4))];
    D_803276D4 = temp_v0_4 + 6;
    gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 4))] + 0x200, 2, 1, 0x81, 0x48, 0x20, 0x20, 0x1E, 0x16, 0xA2, 0x5C, 0, 0, temp_f20_2, temp_f20_2);
    tableSelectMode((u32) temp_s6_2);
    temp_v1 = D_803276D4;
    temp_v1->words.w0 = 0xFA000101;
    temp_v1->words.w1 = ((0xFF - D_auto_80327EEC) & 0xFF) | ~0xFF;
    (*(s32 *)((u8 *)(temp_v1) + 8)) = 0xFD100000;
    (*(u32 *)((u8 *)(temp_v1) + 0x10)) = 0xE8000000U;
    (*(s32 *)((u8 *)(temp_v1) + 0x1C)) = 0x07000000;
    (*(s32 *)((u8 *)(temp_v1) + 0x20)) = 0xE6000000;
    (*(s32 *)((u8 *)(temp_v1) + 0x28)) = 0xF0000000;
    (*(u8 **)((u8 *)(temp_v1) + 0x14)) = NULL;
    (*(s32 *)((u8 *)(temp_v1) + 0x18)) = 0xF5000100;
    (*(s32 *)((u8 *)(temp_v1) + 0x24)) = 0;
    (*(s32 *)((u8 *)(temp_v1) + 0x2C)) = 0x073FC000;
    (*(s32 *)((u8 *)(temp_v1) + 0x30)) = 0xE7000000;
    (*(s32 *)((u8 *)(temp_v1) + 0x34)) = 0;
    (*(u8 **)((u8 *)(temp_v1) + 0xC)) = &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 4))];
    D_803276D4 = temp_v1 + 7;
    gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 4))] + 0x200, 2, 1, 0x81, 0x48, 0x20, 0x20, 0x1E, 0x16, 0xA2, 0x5C, 0, 0, temp_f20_2, temp_f20_2);
    temp_v1_2 = D_803276D4;
    temp_s6_3 = tableSelectMode(4U);
    temp_v1_2->words.w0 = 0xFD100000;
    (*(s32 *)((u8 *)(temp_v1_2) + 8)) = 0xE8000000;
    (*(u8 **)((u8 *)(temp_v1_2) + 0x14)) = (u8 *)0x07000000;
    (*(s32 *)((u8 *)(temp_v1_2) + 0x18)) = 0xE6000000;
    (*(s32 *)((u8 *)(temp_v1_2) + 0x20)) = 0xF0000000;
    (*(u8 **)((u8 *)(temp_v1_2) + 0xC)) = NULL;
    (*(u32 *)((u8 *)(temp_v1_2) + 0x10)) = 0xF5000100U;
    (*(s32 *)((u8 *)(temp_v1_2) + 0x1C)) = 0;
    (*(s32 *)((u8 *)(temp_v1_2) + 0x24)) = 0x0703C000;
    (*(s32 *)((u8 *)(temp_v1_2) + 0x28)) = 0xE7000000;
    (*(s32 *)((u8 *)(temp_v1_2) + 0x2C)) = 0;
    temp_v1_2->words.w1 = (u32) &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0xC))];
    D_803276D4 = temp_v1_2 + 6;
    temp_a2 = &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0xC))];
    gfxDrawTextureTileScaledAlt(&D_803276D4, temp_a2 + 0xA0, temp_a2, 0x82, 0x33, 0x20, 0x20, 0x1E, 0x20, 0xA2, 0x3F, 0, 0, temp_f20_2, temp_f20_2);
    D_80133FE0 = (u16) D_80133FE0 + 1;
    tableSelectMode((u32) temp_s6_3);
    temp_v1_3 = *(s32 *)((u8 *)&D_auto_80134A28 + (D_80134010[D_80327EE8] * 4));
    sp5C = D_80134010;
    if (temp_v1_3 != 0) {
        temp_v0_5 = D_803276D4;
        temp_v1_4 = (temp_v1_3 * 4) + D_803275F4;
        temp_v0_5->words.w0 = 0xFD100000;
        (*(s32 *)((u8 *)(temp_v0_5) + 8)) = 0xE8000000;
        (*(u8 **)((u8 *)(temp_v0_5) + 0x14)) = (u8 *)0x07000000;
        (*(s32 *)((u8 *)(temp_v0_5) + 0x18)) = 0xE6000000;
        (*(s32 *)((u8 *)(temp_v0_5) + 0x20)) = 0xF0000000;
        (*(u8 **)((u8 *)(temp_v0_5) + 0xC)) = NULL;
        (*(u32 *)((u8 *)(temp_v0_5) + 0x10)) = 0xF5000100U;
        (*(s32 *)((u8 *)(temp_v0_5) + 0x1C)) = 0;
        (*(s32 *)((u8 *)(temp_v0_5) + 0x24)) = 0x073FC000;
        (*(s32 *)((u8 *)(temp_v0_5) + 0x28)) = 0xE7000000;
        (*(s32 *)((u8 *)(temp_v0_5) + 0x2C)) = 0;
        temp_v0_5->words.w1 = (u32) &D_803275F4[*temp_v1_4];
        D_803276D4 = temp_v0_5 + 6;
        gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[*temp_v1_4] + 0x200, 2, 1, 0x17, 0x17, 0x20, 0x20, 0xA4, 0x16, 0x1C, 0x1C, 0, 0, temp_f20_2, temp_f20_2);
    }
    temp_v1_5 = *(s32 *)((u8 *)&D_auto_80134A50 + (sp5C[D_80327EE8] * 4));
    if (temp_v1_5 != 0) {
        temp_v0_6 = D_803276D4;
        temp_v1_6 = (temp_v1_5 * 4) + D_803275F4;
        temp_v0_6->words.w0 = 0xFD100000;
        (*(s32 *)((u8 *)(temp_v0_6) + 8)) = 0xE8000000;
        (*(u8 **)((u8 *)(temp_v0_6) + 0x14)) = (u8 *)0x07000000;
        (*(s32 *)((u8 *)(temp_v0_6) + 0x18)) = 0xE6000000;
        (*(s32 *)((u8 *)(temp_v0_6) + 0x20)) = 0xF0000000;
        (*(u8 **)((u8 *)(temp_v0_6) + 0xC)) = NULL;
        (*(u32 *)((u8 *)(temp_v0_6) + 0x10)) = 0xF5000100U;
        (*(s32 *)((u8 *)(temp_v0_6) + 0x1C)) = 0;
        (*(s32 *)((u8 *)(temp_v0_6) + 0x24)) = 0x073FC000;
        (*(s32 *)((u8 *)(temp_v0_6) + 0x28)) = 0xE7000000;
        (*(s32 *)((u8 *)(temp_v0_6) + 0x2C)) = 0;
        temp_v0_6->words.w1 = (u32) &D_803275F4[*temp_v1_6];
        D_803276D4 = temp_v0_6 + 6;
        gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[*temp_v1_6] + 0x200, 2, 1, 0x17, 0x17, 0x20, 0x20, 0x88, 0x16, 0x1C, 0x1C, 0, 0, temp_f20_2, temp_f20_2);
    }
    temp_v0_7 = D_803276D4;
    sp6C = 0xFCFFFFFF;
    sp74 = 0xFFFCF279;
    temp_f20_3 = D_auto_800735E8;
    temp_v0_7->words.w0 = 0xFCFFFFFF;
    temp_v0_7->words.w1 = 0xFFFCF279;
    (*(s32 *)((u8 *)(temp_v0_7) + 8)) = 0xFD100000;
    (*(u32 *)((u8 *)(temp_v0_7) + 0x10)) = 0xE8000000U;
    (*(s32 *)((u8 *)(temp_v0_7) + 0x1C)) = 0x07000000;
    (*(s32 *)((u8 *)(temp_v0_7) + 0x20)) = 0xE6000000;
    (*(s32 *)((u8 *)(temp_v0_7) + 0x28)) = 0xF0000000;
    (*(u8 **)((u8 *)(temp_v0_7) + 0x14)) = NULL;
    (*(s32 *)((u8 *)(temp_v0_7) + 0x18)) = 0xF5000100;
    (*(s32 *)((u8 *)(temp_v0_7) + 0x24)) = 0;
    (*(s32 *)((u8 *)(temp_v0_7) + 0x2C)) = 0x073FC000;
    (*(s32 *)((u8 *)(temp_v0_7) + 0x30)) = 0xE7000000;
    (*(s32 *)((u8 *)(temp_v0_7) + 0x34)) = 0;
    (*(u8 **)((u8 *)(temp_v0_7) + 0xC)) = &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x30))];
    D_803276D4 = temp_v0_7 + 7;
    gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x30))] + 0x200, 2, 1, 0xA9, 8, 0x20, 0x20, 0x17, 0xE, 0xA9, 8, 0, 0, temp_f20_3, temp_f20_3);
    temp_v0_8 = D_803276D4;
    temp_v0_8->words.w0 = 0xFD100000;
    (*(s32 *)((u8 *)(temp_v0_8) + 8)) = 0xE8000000;
    (*(u8 **)((u8 *)(temp_v0_8) + 0x14)) = (u8 *)0x07000000;
    (*(s32 *)((u8 *)(temp_v0_8) + 0x18)) = 0xE6000000;
    (*(s32 *)((u8 *)(temp_v0_8) + 0x20)) = 0xF0000000;
    (*(u8 **)((u8 *)(temp_v0_8) + 0xC)) = NULL;
    (*(u32 *)((u8 *)(temp_v0_8) + 0x10)) = 0xF5000100U;
    (*(s32 *)((u8 *)(temp_v0_8) + 0x1C)) = 0;
    (*(s32 *)((u8 *)(temp_v0_8) + 0x24)) = 0x073FC000;
    (*(s32 *)((u8 *)(temp_v0_8) + 0x28)) = 0xE7000000;
    (*(s32 *)((u8 *)(temp_v0_8) + 0x2C)) = 0;
    temp_v0_8->words.w1 = (u32) &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x34))];
    D_803276D4 = temp_v0_8 + 6;
    gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x34))] + 0x200, 2, 1, 7, 0x57, 0x20, 0x20, 0x17, 0x16, 7, 0x57, 0, 0, temp_f20_3, temp_f20_3);
    temp_v0_9 = D_803276D4;
    temp_v0_9->words.w0 = 0xFD100000;
    (*(s32 *)((u8 *)(temp_v0_9) + 8)) = 0xE8000000;
    (*(u8 **)((u8 *)(temp_v0_9) + 0x14)) = (u8 *)0x07000000;
    (*(s32 *)((u8 *)(temp_v0_9) + 0x18)) = 0xE6000000;
    (*(s32 *)((u8 *)(temp_v0_9) + 0x20)) = 0xF0000000;
    (*(u8 **)((u8 *)(temp_v0_9) + 0xC)) = NULL;
    (*(u32 *)((u8 *)(temp_v0_9) + 0x10)) = 0xF5000100U;
    (*(s32 *)((u8 *)(temp_v0_9) + 0x1C)) = 0;
    (*(s32 *)((u8 *)(temp_v0_9) + 0x24)) = 0x073FC000;
    (*(s32 *)((u8 *)(temp_v0_9) + 0x28)) = 0xE7000000;
    (*(s32 *)((u8 *)(temp_v0_9) + 0x2C)) = 0;
    temp_v0_9->words.w1 = (u32) &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x18))];
    D_803276D4 = temp_v0_9 + 6;
    gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x18))] + 0x200, 2, 1, 0xA9, 7, 0x20, 0x20, 0x17, 0x6D, 0xA9, 7, 0, 0, temp_f20_3, temp_f20_3);
    temp_v0_10 = D_803276D4;
    temp_v0_10->words.w0 = 0xFCFFFFFF;
    temp_v0_10->words.w1 = 0xFFFCF279;
    (*(s32 *)((u8 *)(temp_v0_10) + 8)) = 0xFD100000;
    (*(u32 *)((u8 *)(temp_v0_10) + 0x10)) = 0xE8000000U;
    (*(s32 *)((u8 *)(temp_v0_10) + 0x1C)) = 0x07000000;
    (*(s32 *)((u8 *)(temp_v0_10) + 0x20)) = 0xE6000000;
    (*(s32 *)((u8 *)(temp_v0_10) + 0x28)) = 0xF0000000;
    (*(u8 **)((u8 *)(temp_v0_10) + 0x14)) = NULL;
    (*(s32 *)((u8 *)(temp_v0_10) + 0x18)) = 0xF5000100;
    (*(s32 *)((u8 *)(temp_v0_10) + 0x24)) = 0;
    (*(s32 *)((u8 *)(temp_v0_10) + 0x2C)) = 0x073FC000;
    (*(s32 *)((u8 *)(temp_v0_10) + 0x30)) = 0xE7000000;
    (*(s32 *)((u8 *)(temp_v0_10) + 0x34)) = 0;
    (*(u8 **)((u8 *)(temp_v0_10) + 0xC)) = &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x38))];
    D_803276D4 = temp_v0_10 + 7;
    gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x38))] + 0x200, 2, 1, 8, 0x57, 0x20, 0x20, 0xC0, 0x16, 8, 0x57, 0, 0, temp_f20_3, temp_f20_3);
    temp_v0_11 = D_803276D4;
    temp_v0_11->words.w0 = 0xFD100000;
    (*(s32 *)((u8 *)(temp_v0_11) + 8)) = 0xE8000000;
    (*(u8 **)((u8 *)(temp_v0_11) + 0x14)) = (u8 *)0x07000000;
    (*(s32 *)((u8 *)(temp_v0_11) + 0x18)) = 0xE6000000;
    (*(s32 *)((u8 *)(temp_v0_11) + 0x20)) = 0xF0000000;
    (*(u8 **)((u8 *)(temp_v0_11) + 0xC)) = NULL;
    (*(u32 *)((u8 *)(temp_v0_11) + 0x10)) = 0xF5000100U;
    (*(s32 *)((u8 *)(temp_v0_11) + 0x1C)) = 0;
    (*(s32 *)((u8 *)(temp_v0_11) + 0x24)) = 0x073FC000;
    (*(s32 *)((u8 *)(temp_v0_11) + 0x28)) = 0xE7000000;
    (*(s32 *)((u8 *)(temp_v0_11) + 0x2C)) = 0;
    temp_v0_11->words.w1 = (u32) &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x3C))];
    D_803276D4 = temp_v0_11 + 6;
    gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x3C))] + 0x200, 2, 1, 0x6A, 8, 0x20, 0x20, 0xC0, 0xE, 0x6A, 8, 0, 0, temp_f20_3, temp_f20_3);
    temp_v0_12 = D_803276D4;
    temp_v0_12->words.w0 = 0xFD100000;
    (*(s32 *)((u8 *)(temp_v0_12) + 8)) = 0xE8000000;
    (*(u8 **)((u8 *)(temp_v0_12) + 0x14)) = (u8 *)0x07000000;
    (*(s32 *)((u8 *)(temp_v0_12) + 0x18)) = 0xE6000000;
    (*(s32 *)((u8 *)(temp_v0_12) + 0x20)) = 0xF0000000;
    (*(u8 **)((u8 *)(temp_v0_12) + 0xC)) = NULL;
    (*(u32 *)((u8 *)(temp_v0_12) + 0x10)) = 0xF5000100U;
    (*(s32 *)((u8 *)(temp_v0_12) + 0x1C)) = 0;
    (*(s32 *)((u8 *)(temp_v0_12) + 0x24)) = 0x073FC000;
    (*(s32 *)((u8 *)(temp_v0_12) + 0x28)) = 0xE7000000;
    (*(s32 *)((u8 *)(temp_v0_12) + 0x2C)) = 0;
    temp_v0_12->words.w1 = (u32) &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x40))];
    D_803276D4 = temp_v0_12 + 6;
    gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x40))] + 0x200, 2, 1, 7, 0x5E, 0x20, 0x20, 0x123, 0x16, 7, 0x5E, 0, 0, temp_f20_3, temp_f20_3);
    temp_v0_13 = D_803276D4;
    temp_v0_13->words.w0 = 0xFD100000;
    (*(s32 *)((u8 *)(temp_v0_13) + 8)) = 0xE8000000;
    (*(u8 **)((u8 *)(temp_v0_13) + 0x14)) = (u8 *)0x07000000;
    (*(s32 *)((u8 *)(temp_v0_13) + 0x18)) = 0xE6000000;
    (*(s32 *)((u8 *)(temp_v0_13) + 0x20)) = 0xF0000000;
    (*(u8 **)((u8 *)(temp_v0_13) + 0xC)) = NULL;
    (*(u32 *)((u8 *)(temp_v0_13) + 0x10)) = 0xF5000100U;
    (*(s32 *)((u8 *)(temp_v0_13) + 0x1C)) = 0;
    (*(s32 *)((u8 *)(temp_v0_13) + 0x24)) = 0x073FC000;
    (*(s32 *)((u8 *)(temp_v0_13) + 0x28)) = 0xE7000000;
    (*(s32 *)((u8 *)(temp_v0_13) + 0x2C)) = 0;
    temp_v0_13->words.w1 = (u32) &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x44))];
    D_803276D4 = temp_v0_13 + 6;
    gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x44))] + 0x200, 2, 1, 0x63, 0x20, 0x20, 0x20, 0xC0, 0x54, 0x63, 0x20, 0, 0, temp_f20_3, temp_f20_3);
    temp_v0_14 = D_803276D4;
    temp_v0_14->words.w0 = 0xFD100000;
    (*(s32 *)((u8 *)(temp_v0_14) + 8)) = 0xE8000000;
    (*(u8 **)((u8 *)(temp_v0_14) + 0x14)) = (u8 *)0x07000000;
    (*(s32 *)((u8 *)(temp_v0_14) + 0x18)) = 0xE6000000;
    (*(s32 *)((u8 *)(temp_v0_14) + 0x20)) = 0xF0000000;
    (*(u8 **)((u8 *)(temp_v0_14) + 0xC)) = NULL;
    (*(u32 *)((u8 *)(temp_v0_14) + 0x10)) = 0xF5000100U;
    (*(s32 *)((u8 *)(temp_v0_14) + 0x1C)) = 0;
    (*(s32 *)((u8 *)(temp_v0_14) + 0x24)) = 0x073FC000;
    (*(s32 *)((u8 *)(temp_v0_14) + 0x28)) = 0xE7000000;
    (*(s32 *)((u8 *)(temp_v0_14) + 0x2C)) = 0;
    temp_v0_14->words.w1 = (u32) &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x68))];
    D_803276D4 = temp_v0_14 + 6;
    gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x68))] + 0x200, 2, 1, 0x1E, 8, 0x20, 0x20, 0x103, 0x1C, 0x1E, 8, 0, 0, temp_f20_3, temp_f20_3);
    gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x68))] + 0x200, 2, 1, 0x1E, 8, 0x20, 0x20, 0x103, 0x2A, 0x1E, 8, 0, 0, temp_f20_3, temp_f20_3);
    gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x68))] + 0x200, 2, 1, 0x1E, 8, 0x20, 0x20, 0x103, 0x38, 0x1E, 8, 0, 0, temp_f20_3, temp_f20_3);
    gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x68))] + 0x200, 2, 1, 0x1E, 8, 0x20, 0x20, 0x103, 0x46, 0x1E, 8, 0, 0, temp_f20_3, temp_f20_3);
    temp_v0_15 = D_803276D4;
    temp_v0_15->words.w0 = 0xFD100000;
    (*(s32 *)((u8 *)(temp_v0_15) + 8)) = 0xE8000000;
    (*(u8 **)((u8 *)(temp_v0_15) + 0x14)) = (u8 *)0x07000000;
    (*(s32 *)((u8 *)(temp_v0_15) + 0x18)) = 0xE6000000;
    (*(s32 *)((u8 *)(temp_v0_15) + 0x20)) = 0xF0000000;
    (*(u8 **)((u8 *)(temp_v0_15) + 0xC)) = NULL;
    (*(u32 *)((u8 *)(temp_v0_15) + 0x10)) = 0xF5000100U;
    (*(s32 *)((u8 *)(temp_v0_15) + 0x1C)) = 0;
    (*(s32 *)((u8 *)(temp_v0_15) + 0x24)) = 0x073FC000;
    (*(s32 *)((u8 *)(temp_v0_15) + 0x28)) = 0xE7000000;
    (*(s32 *)((u8 *)(temp_v0_15) + 0x2C)) = 0;
    temp_v0_15->words.w1 = (u32) &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x6C))];
    D_803276D4 = temp_v0_15 + 6;
    gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x6C))] + 0x200, 2, 1, 0x37, 0x32, 0x20, 0x20, 0xCA, 0x1D, 0x37, 0x32, 0, 0, temp_f20_3, temp_f20_3);
    temp_f22 = D_auto_800735EC;
    gfxAppendFilledRect(&D_803276D4, 0x104, 0x1D, (s32) (*(f32 *)((u8 *)&D_auto_80134988 + (sp5C[D_80327EE8] * 0x10)) * temp_f22), 6, 0xFF, 0, 0, 0xFF);
    gfxAppendFilledRect(&D_803276D4, 0x104, 0x2B, (s32) (*(f32 *)((u8 *)&D_auto_8013498C + (sp5C[D_80327EE8] * 0x10)) * temp_f22), 6, 0xFF, 0, 0, 0xFF);
    gfxAppendFilledRect(&D_803276D4, 0x104, 0x39, (s32) (*(f32 *)((u8 *)&D_auto_80134990 + (sp5C[D_80327EE8] * 0x10)) * temp_f22), 6, 0xFF, 0, 0, 0xFF);
    gfxAppendFilledRect(&D_803276D4, 0x104, 0x47, (s32) (*(f32 *)((u8 *)&D_auto_80134994 + (sp5C[D_80327EE8] * 0x10)) * temp_f22), 6, 0xFF, 0, 0, 0xFF);
    temp_v0_16 = D_803276D4;
    temp_v0_16->words.w0 = 0xFCFFFFFF;
    temp_v0_16->words.w1 = 0xFFFCF279;
    (*(s32 *)((u8 *)(temp_v0_16) + 8)) = 0xFD100000;
    (*(u32 *)((u8 *)(temp_v0_16) + 0x10)) = 0xE8000000U;
    (*(s32 *)((u8 *)(temp_v0_16) + 0x1C)) = 0x07000000;
    (*(s32 *)((u8 *)(temp_v0_16) + 0x20)) = 0xE6000000;
    (*(s32 *)((u8 *)(temp_v0_16) + 0x28)) = 0xF0000000;
    (*(u8 **)((u8 *)(temp_v0_16) + 0x14)) = NULL;
    (*(s32 *)((u8 *)(temp_v0_16) + 0x18)) = 0xF5000100;
    (*(s32 *)((u8 *)(temp_v0_16) + 0x24)) = 0;
    (*(s32 *)((u8 *)(temp_v0_16) + 0x2C)) = 0x073FC000;
    (*(s32 *)((u8 *)(temp_v0_16) + 0x30)) = 0xE7000000;
    (*(s32 *)((u8 *)(temp_v0_16) + 0x34)) = 0;
    (*(u8 **)((u8 *)(temp_v0_16) + 0xC)) = &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x24))];
    D_803276D4 = temp_v0_16 + 7;
    gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x24))] + 0x200, 2, 1, 0x58, 0x26, 0x20, 0x20, 0xD2, 0x74, 0x58, 0x26, 0, 0, temp_f20_3, temp_f20_3);
    temp_v0_17 = D_803276D4;
    temp_v0_17->words.w0 = 0xFD100000;
    (*(s32 *)((u8 *)(temp_v0_17) + 8)) = 0xE8000000;
    (*(u8 **)((u8 *)(temp_v0_17) + 0x14)) = (u8 *)0x07000000;
    (*(s32 *)((u8 *)(temp_v0_17) + 0x18)) = 0xE6000000;
    (*(s32 *)((u8 *)(temp_v0_17) + 0x20)) = 0xF0000000;
    (*(u8 **)((u8 *)(temp_v0_17) + 0xC)) = NULL;
    (*(u32 *)((u8 *)(temp_v0_17) + 0x10)) = 0xF5000100U;
    (*(s32 *)((u8 *)(temp_v0_17) + 0x1C)) = 0;
    (*(s32 *)((u8 *)(temp_v0_17) + 0x24)) = 0x073FC000;
    (*(s32 *)((u8 *)(temp_v0_17) + 0x28)) = 0xE7000000;
    (*(s32 *)((u8 *)(temp_v0_17) + 0x2C)) = 0;
    temp_v0_17->words.w1 = (u32) &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x28))];
    D_803276D4 = temp_v0_17 + 6;
    gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x28))] + 0x200, 2, 1, 7, 0x26, 0x20, 0x20, 0x123, 0x74, 7, 0x26, 0, 0, temp_f20_3, temp_f20_3);
    temp_v0_18 = D_803276D4;
    temp_v0_18->words.w0 = 0xFD100000;
    (*(s32 *)((u8 *)(temp_v0_18) + 8)) = 0xE8000000;
    (*(u8 **)((u8 *)(temp_v0_18) + 0x14)) = (u8 *)0x07000000;
    (*(s32 *)((u8 *)(temp_v0_18) + 0x18)) = 0xE6000000;
    (*(s32 *)((u8 *)(temp_v0_18) + 0x20)) = 0xF0000000;
    (*(u8 **)((u8 *)(temp_v0_18) + 0xC)) = NULL;
    (*(u32 *)((u8 *)(temp_v0_18) + 0x10)) = 0xF5000100U;
    (*(s32 *)((u8 *)(temp_v0_18) + 0x1C)) = 0;
    (*(s32 *)((u8 *)(temp_v0_18) + 0x24)) = 0x073FC000;
    (*(s32 *)((u8 *)(temp_v0_18) + 0x28)) = 0xE7000000;
    (*(s32 *)((u8 *)(temp_v0_18) + 0x2C)) = 0;
    temp_v0_18->words.w1 = (u32) &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x1C))];
    D_803276D4 = temp_v0_18 + 6;
    gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x1C))] + 0x200, 2, 1, 7, 0x1F, 0x20, 0x20, 0x17, 0x74, 7, 0x1F, 0, 0, temp_f20_3, temp_f20_3);
    temp_v1_7 = D_803276D4;
    temp_s1 = *(s32 *)((u8 *)&D_auto_80134030 + (sp5C[D_80327EE8] * 4));
    temp_v1_7->words.w0 = sp44;
    D_803276D4 = temp_v1_7 + 1;
    temp_s0 = (s32) (0xAC - temp_s1) / 2;
    temp_v1_7->words.w1 = sp4C;
    temp_v1_8 = D_803276D4;
    temp_s6_4 = tableSelectMode(4U);
    temp_v1_8->words.w0 = 0xFD100000;
    (*(s32 *)((u8 *)(temp_v1_8) + 8)) = 0xE8000000;
    (*(u8 **)((u8 *)(temp_v1_8) + 0x14)) = (u8 *)0x07000000;
    (*(s32 *)((u8 *)(temp_v1_8) + 0x18)) = 0xE6000000;
    (*(s32 *)((u8 *)(temp_v1_8) + 0x20)) = 0xF0000000;
    (*(u8 **)((u8 *)(temp_v1_8) + 0xC)) = NULL;
    (*(u32 *)((u8 *)(temp_v1_8) + 0x10)) = 0xF5000100U;
    (*(s32 *)((u8 *)(temp_v1_8) + 0x1C)) = 0;
    (*(s32 *)((u8 *)(temp_v1_8) + 0x24)) = 0x073FC000;
    (*(s32 *)((u8 *)(temp_v1_8) + 0x28)) = 0xE7000000;
    (*(s32 *)((u8 *)(temp_v1_8) + 0x2C)) = 0;
    temp_v1_8->words.w1 = (u32) &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x18))];
    D_803276D4 = temp_v1_8 + 6;
    gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x18))] + 0x200, 2, 1, temp_s1, 0x15, 0x20, 0x20, temp_s0 + 0x21, 0x79, temp_s1, 0x15, 0, 0, temp_f20_3, temp_f20_3);
    tableSelectMode((u32) temp_s6_4);
    temp_v0_19 = D_803276D4;
    temp_v0_19->words.w0 = 0xBA000E02;
    temp_v0_19->words.w1 = 0x8000;
    (*(s32 *)((u8 *)(temp_v0_19) + 8)) = 0xFCFFFFFF;
    (*(u8 **)((u8 *)(temp_v0_19) + 0xC)) = (u8 *)0xFFFCF279;
    (*(u32 *)((u8 *)(temp_v0_19) + 0x10)) = 0xFD100000U;
    (*(s32 *)((u8 *)(temp_v0_19) + 0x18)) = 0xE8000000;
    (*(s32 *)((u8 *)(temp_v0_19) + 0x24)) = 0x07000000;
    (*(s32 *)((u8 *)(temp_v0_19) + 0x28)) = 0xE6000000;
    (*(s32 *)((u8 *)(temp_v0_19) + 0x30)) = 0xF0000000;
    (*(s32 *)((u8 *)(temp_v0_19) + 0x1C)) = 0;
    (*(s32 *)((u8 *)(temp_v0_19) + 0x20)) = 0xF5000100;
    (*(s32 *)((u8 *)(temp_v0_19) + 0x2C)) = 0;
    (*(s32 *)((u8 *)(temp_v0_19) + 0x34)) = 0x073FC000;
    (*(s32 *)((u8 *)(temp_v0_19) + 0x38)) = 0xE7000000;
    (*(s32 *)((u8 *)(temp_v0_19) + 0x3C)) = 0;
    (*(u8 **)((u8 *)(temp_v0_19) + 0x14)) = &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0xC))];
    D_803276D4 = temp_v0_19 + 8;
    gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0xC))] + 0x200, 2, 1, 7, 0x3F, 0x20, 0x20, 0x17, 0x9A, 7, 0x3F, 0, 0, temp_f20_3, temp_f20_3);
    temp_v0_20 = D_803276D4;
    temp_v0_20->words.w0 = 0xFD100000;
    (*(s32 *)((u8 *)(temp_v0_20) + 8)) = 0xE8000000;
    (*(u8 **)((u8 *)(temp_v0_20) + 0x14)) = (u8 *)0x07000000;
    (*(s32 *)((u8 *)(temp_v0_20) + 0x18)) = 0xE6000000;
    (*(s32 *)((u8 *)(temp_v0_20) + 0x20)) = 0xF0000000;
    (*(u8 **)((u8 *)(temp_v0_20) + 0xC)) = NULL;
    (*(u32 *)((u8 *)(temp_v0_20) + 0x10)) = 0xF5000100U;
    (*(s32 *)((u8 *)(temp_v0_20) + 0x1C)) = 0;
    (*(s32 *)((u8 *)(temp_v0_20) + 0x24)) = 0x073FC000;
    (*(s32 *)((u8 *)(temp_v0_20) + 0x28)) = 0xE7000000;
    (*(s32 *)((u8 *)(temp_v0_20) + 0x2C)) = 0;
    temp_v0_20->words.w1 = (u32) &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x10))];
    D_803276D4 = temp_v0_20 + 6;
    gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x10))] + 0x200, 2, 1, 0x113, 8, 0x20, 0x20, 0x1C, 0xD9, 0x113, 8, 0, 0, temp_f20_3, temp_f20_3);
    temp_v0_21 = D_803276D4;
    temp_v0_21->words.w0 = 0xFD100000;
    (*(s32 *)((u8 *)(temp_v0_21) + 8)) = 0xE8000000;
    (*(u8 **)((u8 *)(temp_v0_21) + 0x14)) = (u8 *)0x07000000;
    (*(s32 *)((u8 *)(temp_v0_21) + 0x18)) = 0xE6000000;
    (*(s32 *)((u8 *)(temp_v0_21) + 0x20)) = 0xF0000000;
    (*(u8 **)((u8 *)(temp_v0_21) + 0xC)) = NULL;
    (*(u32 *)((u8 *)(temp_v0_21) + 0x10)) = 0xF5000100U;
    (*(s32 *)((u8 *)(temp_v0_21) + 0x1C)) = 0;
    (*(s32 *)((u8 *)(temp_v0_21) + 0x24)) = 0x073FC000;
    (*(s32 *)((u8 *)(temp_v0_21) + 0x28)) = 0xE7000000;
    (*(s32 *)((u8 *)(temp_v0_21) + 0x2C)) = 0;
    temp_v0_21->words.w1 = (u32) &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x14))];
    D_803276D4 = temp_v0_21 + 6;
    gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x14))] + 0x200, 2, 1, 7, 0x3F, 0x20, 0x20, 0x123, 0x9A, 7, 0x3F, 0, 0, temp_f20_3, temp_f20_3);
    temp_v0_22 = D_803276D4;
    temp_v0_22->words.w0 = 0xFD100000;
    (*(s32 *)((u8 *)(temp_v0_22) + 8)) = 0xE8000000;
    (*(u8 **)((u8 *)(temp_v0_22) + 0x14)) = (u8 *)0x07000000;
    (*(s32 *)((u8 *)(temp_v0_22) + 0x18)) = 0xE6000000;
    (*(s32 *)((u8 *)(temp_v0_22) + 0x20)) = 0xF0000000;
    (*(u8 **)((u8 *)(temp_v0_22) + 0xC)) = NULL;
    (*(u32 *)((u8 *)(temp_v0_22) + 0x10)) = 0xF5000100U;
    (*(s32 *)((u8 *)(temp_v0_22) + 0x1C)) = 0;
    (*(s32 *)((u8 *)(temp_v0_22) + 0x24)) = 0x073FC000;
    (*(s32 *)((u8 *)(temp_v0_22) + 0x28)) = 0xE7000000;
    (*(s32 *)((u8 *)(temp_v0_22) + 0x2C)) = 0;
    temp_v0_22->words.w1 = (u32) &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x20))];
    D_803276D4 = temp_v0_22 + 6;
    gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x20))] + 0x200, 2, 1, 0xBB, 7, 0x20, 0x20, 0x17, 0x93, 0xBB, 7, 0, 0, temp_f20_3, temp_f20_3);
    gfxSetTextRenderState((Unknown800AB128 **) &D_803276D4);
    tableSelectIndex(1);
    textSetColor(0xFF, 0xBF, 0x17, 0xFF);
    textSetPosition(0x23, 0xA0);
    textDrawLinesLeft(&D_803276D4, *(s32 *)((u8 *)&D_auto_80134960 + (sp5C[D_80327EE8] * 4)), 5, 0xA, 0);
    temp_v0_23 = D_803276D4;
    temp_v0_23->words.w0 = 0xFCFFFFFF;
    temp_v0_23->words.w1 = 0xFFFCF279;
    (*(s32 *)((u8 *)(temp_v0_23) + 8)) = 0xBA000E02;
    (*(u8 **)((u8 *)(temp_v0_23) + 0xC)) = (u8 *)0x8000;
    (*(u32 *)((u8 *)(temp_v0_23) + 0x10)) = sp44;
    D_803276D4 = temp_v0_23 + 3;
    (*(u32 *)((u8 *)(temp_v0_23) + 0x14)) = sp4C;
    temp_v1_9 = D_803276D4;
    temp_s6 = tableSelectMode(4U);
    temp_v1_9->words.w0 = 0xFD100000;
    (*(s32 *)((u8 *)(temp_v1_9) + 8)) = 0xE8000000;
    (*(u8 **)((u8 *)(temp_v1_9) + 0x14)) = (u8 *)0x07000000;
    (*(s32 *)((u8 *)(temp_v1_9) + 0x18)) = 0xE6000000;
    (*(s32 *)((u8 *)(temp_v1_9) + 0x20)) = 0xF0000000;
    (*(u8 **)((u8 *)(temp_v1_9) + 0xC)) = NULL;
    (*(u32 *)((u8 *)(temp_v1_9) + 0x10)) = 0xF5000100U;
    (*(s32 *)((u8 *)(temp_v1_9) + 0x1C)) = 0;
    (*(s32 *)((u8 *)(temp_v1_9) + 0x24)) = 0x073FC000;
    (*(s32 *)((u8 *)(temp_v1_9) + 0x28)) = 0xE7000000;
    (*(s32 *)((u8 *)(temp_v1_9) + 0x2C)) = 0;
    temp_v1_9->words.w1 = (u32) &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 8))];
    D_803276D4 = temp_v1_9 + 6;
    gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 8))] + 0x200, 2, 1, 0x37, 0x37, 0x20, 0x20, 0xDA, 0x5D, 0x37, 0x37, 0, 0, temp_f20_3, temp_f20_3);
    return tableSelectMode((u32) temp_s6);
}

s32 digitScreenRun(void) {
    Gfx *temp_v1;
    s32 *var_a0;
    s32 *var_v1;
    s32 temp_s0_2;
    s32 temp_v0;
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 var_a1;
    s32 var_v0;
    u32 temp_s0;

    temp_s0 = &D_auto_B03DC430 - D_B03D6940;
    D_auto_80327ED8 = -1;
    D_80327EE4 = -1;
    D_auto_80327EEC = 0xFF;
    D_auto_80327ED0 = 0;
    D_auto_80327ED4 = 0;
    D_auto_80327EDC = 0;
    D_auto_80327EE0 = 0;
    D_80327EE8 = 0;
    D_80327EF0 = 0xF;
    cartDmaRead(D_B03D6940, D_803DA800, temp_s0);
    arithDecompressBlock(temp_s0, D_803DA800, 0x25800U, D_803275F4);
    menuLoadBundleForDigit();
    fontInitTable(1U);
    do {
        flag802E17D0Set();
        flag802E17D0WaitClear();
        temp_s0_2 = menuHandleDigitInput();
        frameInitTarget();
        D_803276D4 = D_803276D0 + (D_803276D8 * 0x11000);
        digitScreenDraw(D_800735F0);
        temp_v1 = D_803276D4;
        D_803276D4 = temp_v1 + 8;
        temp_v1->words.w0 = 0xB8000000;
        temp_v1->words.w1 = 0;
        frameCallList0(D_803276D0 + (D_803276D8 * 0x11000));
        temp_v1_2 = D_803276D8 + 1;
        D_803276D8 = temp_v1_2 & -(temp_v1_2 < 3);
        audioSlotsEnableAll();
        frameSubmitFramebuffer();
        var_a1 = 0;
    } while (!(temp_s0_2 & 0xFF));
    var_a0 = D_80134020;
    var_v1 = D_80134010;
    do {
        temp_v0 = *((*var_v1 * 4) + &D_80133FE4);
        var_v1 += 1;
        var_a1 += 1;
        *var_a0 = temp_v0;
        var_a0 += 1;
    } while (var_a1 < 4);
    temp_v1_3 = temp_s0_2 & 0xFF;
    var_v0 = 2;
    if (temp_v1_3 == 1) {
        var_v0 = 0xB;
        if (D_80134E58 == temp_v1_3) {
            var_v0 = 0xB;
            if (D_80134E5C == 0) {
                saveSettingsInitDefaults();
                (*(s32 *)((u8 *)(D_80134E78) + 0x10)) = (s32) *D_80134020;
                if (D_auto_80135767 != 0) {
                    return 8;
                }
                var_v0 = 0xB;

                return var_v0;
            }
        }
    }
    return var_v0;
}
#else
INCLUDE_ASM("span_1000", digitScreenDraw);
INCLUDE_ASM("span_1000", digitScreenRun);
#endif
#include <ultra64.h>
#include "game/sys_80076000.h"
#include "span_1000/code_800abfd0.h"
s32 menuHandleDigitInput(void);
s32 menuHandleDigitInput(void)
{
    s32 buttons;
    s32 result;
    s32 delta;
    s32 left;
    s32 right;
    s32 digit;
    s32 masked;
    u16 held;
    buttons = menuRepeatUpdate(0, 0);
    result = 0;
    held = buttons;
    if (buttons & 1) {
        D_80327EF0 = -D_80327EF0;
    }
    if (buttons & 8) {
        D_80327EF0 = -D_80327EF0;
    }
    left = (buttons & 2) > 0;
    right = (buttons & 4) > 0;
    delta = right - left;
    D_80134010[D_80327EE8] += delta;
    if (D_80135773 == 0 &&
        D_80134010[D_80327EE8] == 1) {
        D_80134010[D_80327EE8] = delta + 1;
    }
    digit = D_80134010[D_80327EE8];
    if (digit < 0) {
        digit = 9;
    }
    masked = -(digit < 10) & digit;
    D_80134010[D_80327EE8] = masked;
    menuLoadBundleForDigit();
    if (held & 0x50) {
        result = 1;
    }
    if (held & 0x20) {
        result = 2;
    }
    return result;
}

#include "game/cart_boot.h"




void menuLoadBundleForDigit(void) {
    s32 previousMode;
    u32 romStart;
    u32 size;
    s32 bundle;

    if (D_80134010[D_80327EE8] >= 10) {
        D_80134010[D_80327EE8] = 0;
    }
    if (D_80134010[D_80327EE8] != D_80327EE4) {
        previousMode = tableSelectMode(4);
        bundle = D_80134010[D_80327EE8];
        size = D_80134080[bundle] - D_80134058[bundle];
        romStart = D_80134058[bundle];
        cartDmaRead(romStart, D_803DA800, size);
        arithDecompressBlock(size, D_803DA800, 0x25800, D_803275F4);
        tableSelectMode(previousMode);
        D_80133FE0 = 0x40;
        D_80327EE4 = D_80134010[D_80327EE8];
    }
}

INCLUDE_ASM("span_1000", func_800C8204);
#ifdef NON_MATCHING
void screenLoad03Assets(void) {
    s32 *var_s1;
    s32 *var_s1_2;
    s32 temp_a0;
    s32 var_s0;
    s32 var_s0_2;
    s32 var_s0_3;
    s8 *var_v0_2;
    u32 temp_hi;
    u32 temp_s0;
    u32 var_v0;

    if (D_80135773 != 0) {
        var_v0 = 0xA;
    } else {
        var_v0 = 9;
    }
    D_80134AA8 = var_v0;
    var_s0 = D_80134E58;
    if (var_s0 < 4) {
        var_s1 = &D_80134010[var_s0];
        do {
            temp_hi = randomNext() % (u32) D_80134AA8;
            *var_s1 = (s32) temp_hi;
            if ((D_80135773 == 0) && ((s32) temp_hi > 0)) {
                *var_s1 = temp_hi + 1;
            }
            var_s0 += 1;
            var_s1 += 1;
        } while (var_s0 < 4);
    }
    temp_s0 = &D_auto_B03DFD10 - &D_auto_B03DC430;
    cartDmaRead(&D_auto_B03DC430, D_803DA800, temp_s0);
    var_s0_2 = 9;
    arithDecompressBlock(temp_s0, D_803DA800, 0x25800U, D_803275F4);
    var_v0_2 = &D_auto_80327F39;
    do {
        *var_v0_2 = 0;
        var_s0_2 -= 1;
        var_v0_2 -= 1;
    } while (var_s0_2 >= 0);
    var_s0_3 = 0;
    var_s1_2 = D_80134010;
    do {
        temp_a0 = *var_s1_2;
        var_s1_2 += 1;
        var_s0_3 += 1;
        loadMenuAssetOnce(temp_a0);
    } while (var_s0_3 < 4);
    fontInitTable(1U);
    D_80327F3C = -2;
    D_auto_80327F0C = 0xFF;
    D_auto_80327F08 = 0xFF;
    D_auto_80327F04 = 0xFF;
    D_auto_80327F00 = 0xFF;
    D_80327F20[3] = 0;
    D_80327F20[2] = 0;
    D_80327F20[1] = 0;
    D_80327F20[0] = 0;
    D_auto_80327F1C = -0xF;
    D_auto_80327F18 = -0xF;
    D_auto_80327F14 = -0xF;
    D_80327F10[0] = -0xF;
}


void screenDraw03Menu(f32 arg0) {
    s32 sp44;
    s32 sp4C;
    s32 sp54;
    u32 sp5C;
    s32 sp64;
    s32 sp6C;
    u32 sp7C;
    u32 sp84;
    s32 sp8C;
    s32 sp94;
    s32 sp9C;
    Gfx *temp_t0;
    Gfx *temp_t0_2;
    Gfx *temp_v0;
    Gfx *temp_v0_14;
    Gfx *temp_v0_15;
    Gfx *temp_v0_16;
    Gfx *temp_v0_17;
    Gfx *temp_v0_18;
    Gfx *temp_v0_19;
    Gfx *temp_v0_20;
    Gfx *temp_v0_21;
    Gfx *temp_v0_22;
    Gfx *temp_v0_23;
    Gfx *temp_v0_24;
    Gfx *temp_v0_3;
    Gfx *temp_v0_4;
    Gfx *temp_v0_5;
    Gfx *temp_v0_6;
    Gfx *temp_v0_7;
    Gfx *temp_v0_8;
    Gfx *temp_v1;
    Gfx *temp_v1_2;
    Gfx *temp_v1_3;
    f32 temp_f20;
    f32 temp_f20_2;
    f32 temp_f20_3;
    s32 *temp_s0_2;
    s32 *temp_s1;
    s32 *temp_s1_2;
    s32 *temp_s2;
    s32 *temp_s2_2;
    s32 *temp_s4;
    s32 *temp_s5;
    s32 *temp_v0_10;
    s32 *temp_v0_12;
    s32 temp_a0;
    s32 temp_a1;
    s32 temp_v0_11;
    s32 temp_v0_13;
    s32 temp_v0_2;
    s32 temp_v0_9;
    s32 temp_v1_4;
    s32 temp_v1_5;
    s32 var_a0;
    s32 var_a1;
    s32 var_a2;
    s32 var_fp;
    s32 var_fp_2;
    s32 var_s0;
    s32 var_s3;
    void *temp_s0;
    void *temp_t1;

    temp_v0 = D_803276D4;
    temp_f20 = D_800736F4;
    var_fp = 0;
    D_803276D4 = temp_v0 + 7;
    temp_v0->words.w0 = 0xE7000000;
    temp_v0->words.w1 = 0;
    (*(s32 *)((u8 *)(temp_v0) + 8)) = 0xBA001402;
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
    D_803276D4 = temp_v0 + 8;
    (*(s32 *)((u8 *)(temp_v0) + 0x3C)) = 0xC00;
    D_803276D4 = temp_v0 + 10;
    (*(s32 *)((u8 *)(temp_v0) + 0x38)) = 0xBA000903;
    (*(s32 *)((u8 *)(temp_v0) + 0x40)) = 0xBA000E02;
    (*(s32 *)((u8 *)(temp_v0) + 0x44)) = 0x8000;
    (*(s32 *)((u8 *)(temp_v0) + 0x48)) = 0xFCFFFFFF;
    (*(s32 *)((u8 *)(temp_v0) + 0x4C)) = 0xFFFCF279;
    D_803276D4 = temp_v0 + 11;
    (*(s32 *)((u8 *)(temp_v0) + 0x50)) = 0xBA000E02;
    (*(s32 *)((u8 *)(temp_v0) + 0x54)) = 0x8000;
    (*(s32 *)((u8 *)(temp_v0) + 0x58)) = 0xFD100000;
    D_803276D4 = temp_v0 + 17;
    (*(s32 *)((u8 *)(temp_v0) + 0x60)) = 0xE8000000;
    (*(s32 *)((u8 *)(temp_v0) + 0x6C)) = 0x07000000;
    (*(s32 *)((u8 *)(temp_v0) + 0x70)) = 0xE6000000;
    (*(s32 *)((u8 *)(temp_v0) + 0x64)) = 0;
    (*(s32 *)((u8 *)(temp_v0) + 0x68)) = 0xF5000100;
    (*(s32 *)((u8 *)(temp_v0) + 0x74)) = 0;
    (*(s32 *)((u8 *)(temp_v0) + 0x78)) = 0xF0000000;
    (*(s32 *)((u8 *)(temp_v0) + 0x7C)) = 0x073FC000;
    (*(s32 *)((u8 *)(temp_v0) + 0x80)) = 0xE7000000;
    (*(s32 *)((u8 *)(temp_v0) + 0x84)) = 0;
    (*(u8 **)((u8 *)(temp_v0) + 0x5C)) = &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x4C))];
    var_s0 = 0;
    do {
loop_2:
        temp_v0_2 = var_s0 << 6;
        var_s0 += 1;
        gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x4C))] + 0x200, 2, 1, 0x40, 0x40, 0x20, 0x20, temp_v0_2, var_fp << 6, 0x40, 0x40, 0, 0, temp_f20, temp_f20);
        if (var_s0 < 6) {
            goto loop_2;
        }
        var_fp += 1;
        var_s0 = 0;
    } while (var_fp < 4);
    sp4C = 0xF5000100;
    temp_v0_3 = D_803276D4;
    temp_f20_2 = D_auto_800736F8;
    sp54 = 0x073FC000;
    sp5C = 0xFA000101;
    sp64 = 0xF5000100;
    sp6C = 0x073F0000;
    temp_v0_3->words.w0 = 0xFD100000;
    sp6C = 0x073FC000;
    (*(s32 *)((u8 *)(temp_v0_3) + 8)) = 0xE8000000;
    (*(void **)((u8 *)(temp_v0_3) + 0xC)) = NULL;
    (*(u8 **)((u8 *)(temp_v0_3) + 0x1C)) = NULL;
    (*(s32 *)((u8 *)(temp_v0_3) + 0x20)) = 0xF0000000;
    (*(s32 *)((u8 *)(temp_v0_3) + 0x10)) = 0xF5000100;
    (*(s32 *)((u8 *)(temp_v0_3) + 0x14)) = 0x07000000;
    (*(s32 *)((u8 *)(temp_v0_3) + 0x18)) = 0xE6000000;
    temp_v0_3->words.w1 = (u32) &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0xC))];
    D_803276D4 = temp_v0_3 + 4;
    (*(s32 *)((u8 *)(temp_v0_3) + 0x28)) = 0xE7000000;
    (*(s32 *)((u8 *)(temp_v0_3) + 0x2C)) = 0;
    D_803276D4 = temp_v0_3 + 5;
    (*(s32 *)((u8 *)(temp_v0_3) + 0x24)) = 0x073FC000;
    D_803276D4 = temp_v0_3 + 6;
    gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0xC))] + 0x200, 2, 1, 0x114, 6, 0x20, 0x20, 0x16, 0xC8, 0x114, 6, 0, 0, temp_f20_2, temp_f20_2);
    temp_v0_4 = D_803276D4;
    temp_v0_4->words.w0 = 0xFD100000;
    (*(s32 *)((u8 *)(temp_v0_4) + 8)) = 0xE8000000;
    (*(void **)((u8 *)(temp_v0_4) + 0xC)) = NULL;
    (*(u8 **)((u8 *)(temp_v0_4) + 0x1C)) = NULL;
    (*(s32 *)((u8 *)(temp_v0_4) + 0x20)) = 0xF0000000;
    (*(s32 *)((u8 *)(temp_v0_4) + 0x10)) = 0xF5000100;
    (*(s32 *)((u8 *)(temp_v0_4) + 0x14)) = 0x07000000;
    (*(s32 *)((u8 *)(temp_v0_4) + 0x18)) = 0xE6000000;
    temp_v0_4->words.w1 = (u32) &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x10))];
    D_803276D4 = temp_v0_4 + 4;
    (*(s32 *)((u8 *)(temp_v0_4) + 0x28)) = 0xE7000000;
    (*(s32 *)((u8 *)(temp_v0_4) + 0x2C)) = 0;
    D_803276D4 = temp_v0_4 + 5;
    (*(s32 *)((u8 *)(temp_v0_4) + 0x24)) = 0x073FC000;
    D_803276D4 = temp_v0_4 + 6;
    gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x10))] + 0x200, 2, 1, 0x114, 6, 0x20, 0x20, 0x16, 0x7A, 0x114, 6, 0, 0, temp_f20_2, temp_f20_2);
    temp_v0_5 = D_803276D4;
    temp_v0_5->words.w0 = 0xFD100000;
    (*(s32 *)((u8 *)(temp_v0_5) + 8)) = 0xE8000000;
    (*(void **)((u8 *)(temp_v0_5) + 0xC)) = NULL;
    (*(u8 **)((u8 *)(temp_v0_5) + 0x1C)) = NULL;
    (*(s32 *)((u8 *)(temp_v0_5) + 0x20)) = 0xF0000000;
    (*(s32 *)((u8 *)(temp_v0_5) + 0x10)) = 0xF5000100;
    (*(s32 *)((u8 *)(temp_v0_5) + 0x14)) = 0x07000000;
    (*(s32 *)((u8 *)(temp_v0_5) + 0x18)) = 0xE6000000;
    temp_v0_5->words.w1 = (u32) &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x14))];
    D_803276D4 = temp_v0_5 + 4;
    (*(s32 *)((u8 *)(temp_v0_5) + 0x28)) = 0xE7000000;
    (*(s32 *)((u8 *)(temp_v0_5) + 0x2C)) = 0;
    D_803276D4 = temp_v0_5 + 5;
    (*(s32 *)((u8 *)(temp_v0_5) + 0x24)) = 0x073FC000;
    D_803276D4 = temp_v0_5 + 6;
    gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x14))] + 0x200, 2, 1, 6, 0x97, 0x20, 0x20, 0x16, 0x32, 6, 0x97, 0, 0, temp_f20_2, temp_f20_2);
    temp_v0_6 = D_803276D4;
    temp_v0_6->words.w0 = 0xFD100000;
    (*(s32 *)((u8 *)(temp_v0_6) + 8)) = 0xE8000000;
    (*(void **)((u8 *)(temp_v0_6) + 0xC)) = NULL;
    (*(u8 **)((u8 *)(temp_v0_6) + 0x1C)) = NULL;
    (*(s32 *)((u8 *)(temp_v0_6) + 0x20)) = 0xF0000000;
    (*(s32 *)((u8 *)(temp_v0_6) + 0x10)) = 0xF5000100;
    (*(s32 *)((u8 *)(temp_v0_6) + 0x14)) = 0x07000000;
    (*(s32 *)((u8 *)(temp_v0_6) + 0x18)) = 0xE6000000;
    (*(s32 *)((u8 *)(temp_v0_6) + 0x28)) = 0xE7000000;
    (*(s32 *)((u8 *)(temp_v0_6) + 0x2C)) = 0;
    temp_v0_6->words.w1 = (u32) &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x18))];
    (*(s32 *)((u8 *)(temp_v0_6) + 0x24)) = 0x073FC000;
    D_803276D4 = temp_v0_6 + 6;
    gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x18))] + 0x200, 2, 1, 6, 0x97, 0x20, 0x20, 0x124, 0x32, 6, 0x97, 0, 0, temp_f20_2, temp_f20_2);
    temp_v0_7 = D_803276D4;
    temp_v0_7->words.w0 = 0xFD100000;
    (*(s32 *)((u8 *)(temp_v0_7) + 8)) = 0xE8000000;
    (*(void **)((u8 *)(temp_v0_7) + 0xC)) = NULL;
    (*(u8 **)((u8 *)(temp_v0_7) + 0x1C)) = NULL;
    (*(s32 *)((u8 *)(temp_v0_7) + 0x20)) = 0xF0000000;
    (*(s32 *)((u8 *)(temp_v0_7) + 0x10)) = 0xF5000100;
    (*(s32 *)((u8 *)(temp_v0_7) + 0x14)) = 0x07000000;
    (*(s32 *)((u8 *)(temp_v0_7) + 0x18)) = 0xE6000000;
    temp_v0_7->words.w1 = (u32) &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x1C))];
    D_803276D4 = temp_v0_7 + 4;
    (*(s32 *)((u8 *)(temp_v0_7) + 0x28)) = 0xE7000000;
    (*(s32 *)((u8 *)(temp_v0_7) + 0x2C)) = 0;
    D_803276D4 = temp_v0_7 + 5;
    (*(s32 *)((u8 *)(temp_v0_7) + 0x24)) = 0x073FC000;
    D_803276D4 = temp_v0_7 + 6;
    gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x1C))] + 0x200, 2, 1, 0x114, 6, 0x20, 0x20, 0x16, 0x2C, 0x114, 6, 0, 0, temp_f20_2, temp_f20_2);
    temp_v0_8 = D_803276D4;
    var_fp_2 = 0;
    temp_v0_8->words.w0 = 0xFD100000;
    (*(s32 *)((u8 *)(temp_v0_8) + 8)) = 0xE8000000;
    (*(void **)((u8 *)(temp_v0_8) + 0xC)) = NULL;
    var_s3 = 0;
    (*(s32 *)((u8 *)(temp_v0_8) + 0x10)) = 0xF5000100;
    (*(s32 *)((u8 *)(temp_v0_8) + 0x14)) = 0x07000000;
    (*(s32 *)((u8 *)(temp_v0_8) + 0x18)) = 0xE6000000;
    (*(u8 **)((u8 *)(temp_v0_8) + 0x1C)) = NULL;
    (*(s32 *)((u8 *)(temp_v0_8) + 0x20)) = 0xF0000000;
    (*(s32 *)((u8 *)(temp_v0_8) + 0x24)) = 0x073FC000;
    (*(s32 *)((u8 *)(temp_v0_8) + 0x28)) = 0xE7000000;
    (*(s32 *)((u8 *)(temp_v0_8) + 0x2C)) = 0;
    temp_v0_8->words.w1 = (u32) &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x20))];
    D_803276D4 = temp_v0_8 + 6;
    gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x20))] + 0x200, 2, 1, 6, 0x97, 0x20, 0x20, 0x9D, 0x32, 6, 0x97, 0, 0, temp_f20_2, temp_f20_2);
    do {
        temp_s2 = var_s3 + D_80328400;
        if (*temp_s2 != 4) {
            temp_v1 = D_803276D4;
            D_803276D4 = temp_v1 + 1;
            temp_v1->words.w0 = 0xBA000E02;
            temp_v1->words.w1 = 0x8000;
            (*(s32 *)((u8 *)(temp_v1) + 8)) = 0xFC119623;
            (*(s32 *)((u8 *)(temp_v1) + 0xC)) = 0xFF2FFFFF;
            (*(s32 *)((u8 *)(temp_v1) + 0x10)) = 0xB900031D;
            (*(s32 *)((u8 *)(temp_v1) + 0x14)) = 0x504240;
            D_803276D4 = temp_v1 + 4;
            temp_s0 = var_s3 + &D_auto_80327F00;
            (*(u32 *)((u8 *)(temp_v1) + 0x18)) = sp5C;
            (*(s32 *)((u8 *)(temp_v1) + 0x20)) = 0xFD100000;
            (*(s32 *)((u8 *)(temp_v1) + 0x1C)) = (s32) ((*(u8 *)((u8 *)(temp_s0) + 3)) | ~0xFF);
            (*(s32 *)((u8 *)(temp_v1) + 0x28)) = 0xE8000000;
            (*(s32 *)((u8 *)(temp_v1) + 0x2C)) = 0;
            D_803276D4 = temp_v1 + 10;
            (*(s32 *)((u8 *)(temp_v1) + 0x3C)) = 0;
            (*(s32 *)((u8 *)(temp_v1) + 0x30)) = sp64;
            (*(s32 *)((u8 *)(temp_v1) + 0x34)) = 0x07000000;
            (*(s32 *)((u8 *)(temp_v1) + 0x38)) = 0xE6000000;
            (*(s32 *)((u8 *)(temp_v1) + 0x40)) = 0xF0000000;
            (*(s32 *)((u8 *)(temp_v1) + 0x44)) = sp6C;
            (*(s32 *)((u8 *)(temp_v1) + 0x48)) = 0xE7000000;
            (*(u8 **)((u8 *)(temp_v1) + 0x24)) = &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 4))];
            (*(s32 *)((u8 *)(temp_v1) + 0x4C)) = 0;
            temp_s4 = var_s3 + &D_auto_80134B38;
            temp_s5 = var_s3 + &D_auto_80134B48;
            gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 4))] + 0x200, 2, 1, 0x81, 0x48, 0x20, 0x20, *temp_s4, *temp_s5, 0x81, 0x48, 0, 0, temp_f20_2, temp_f20_2);
            temp_t0 = D_803276D4;
            temp_s1 = var_s3 + D_80134010;
            temp_t0->words.w0 = 0xFD100000;
            temp_a0 = *temp_s1 * 0xBC00;
            (*(s32 *)((u8 *)(temp_t0) + 8)) = 0xE8000000;
            (*(void **)((u8 *)(temp_t0) + 0xC)) = NULL;
            (*(u8 **)((u8 *)(temp_t0) + 0x1C)) = NULL;
            (*(s32 *)((u8 *)(temp_t0) + 0x24)) = 0x0703C000;
            (*(s32 *)((u8 *)(temp_t0) + 0x2C)) = 0;
            (*(s32 *)((u8 *)(temp_t0) + 0x10)) = sp64;
            (*(s32 *)((u8 *)(temp_t0) + 0x14)) = 0x07000000;
            (*(s32 *)((u8 *)(temp_t0) + 0x18)) = 0xE6000000;
            (*(s32 *)((u8 *)(temp_t0) + 0x20)) = 0xF0000000;
            (*(s32 *)((u8 *)(temp_t0) + 0x28)) = 0xE7000000;
            temp_t0->words.w1 = (u32) ((*(s32 *)((u8 *)((temp_a0 + D_803275F4)) + 0xA00C)) + (D_803275F4 + (temp_a0 + 0xA000)) + (*((*temp_s2 * 4) + &D_auto_80134B24) << 5));
            temp_a1 = *temp_s1 * 0xBC00;
            D_803276D4 = temp_t0 + 6;
            temp_t1 = (*(s32 *)((u8 *)((temp_a1 + D_803275F4)) + 0xA00C)) + (D_803275F4 + (temp_a1 + 0xA000));
            gfxDrawTextureTileScaledAlt(&D_803276D4, temp_t1 + 0xA0, temp_t1 + (*((*temp_s2 * 4) + &D_auto_80134B24) << 5), 0x82, 0x33, 0x20, 0x20, *temp_s4, *temp_s5 + 8, 0x81, 0x33, 0, 0, temp_f20_2, temp_f20_2);
            temp_v0_9 = *(s32 *)((u8 *)&D_auto_80134AD4 + (*temp_s1 * 4));
            if (temp_v0_9 != 0) {
                temp_v1_2 = D_803276D4;
                temp_v0_10 = (temp_v0_9 * 4) + D_803275F4;
                temp_v1_2->words.w0 = 0xFD100000;
                (*(s32 *)((u8 *)(temp_v1_2) + 8)) = 0xE8000000;
                (*(void **)((u8 *)(temp_v1_2) + 0xC)) = NULL;
                (*(u8 **)((u8 *)(temp_v1_2) + 0x1C)) = NULL;
                (*(s32 *)((u8 *)(temp_v1_2) + 0x10)) = sp64;
                (*(s32 *)((u8 *)(temp_v1_2) + 0x14)) = 0x07000000;
                (*(s32 *)((u8 *)(temp_v1_2) + 0x18)) = 0xE6000000;
                (*(s32 *)((u8 *)(temp_v1_2) + 0x20)) = 0xF0000000;
                (*(s32 *)((u8 *)(temp_v1_2) + 0x2C)) = 0;
                temp_v1_2->words.w1 = (u32) &D_803275F4[*temp_v0_10];
                (*(s32 *)((u8 *)(temp_v1_2) + 0x24)) = sp6C;
                (*(s32 *)((u8 *)(temp_v1_2) + 0x28)) = 0xE7000000;
                D_803276D4 = temp_v1_2 + 6;
                gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[*temp_v0_10] + 0x200, 2, 1, 0x17, 0x17, 0x20, 0x20, *temp_s4 + 0x6A, *temp_s5, 0x17, 0x17, 0, 0, temp_f20_2, temp_f20_2);
            }
            temp_v0_11 = *(s32 *)((u8 *)&D_auto_80134AFC + (*temp_s1 * 4));
            if (temp_v0_11 != 0) {
                temp_v1_3 = D_803276D4;
                temp_v0_12 = (temp_v0_11 * 4) + D_803275F4;
                temp_v1_3->words.w0 = 0xFD100000;
                (*(s32 *)((u8 *)(temp_v1_3) + 8)) = 0xE8000000;
                (*(void **)((u8 *)(temp_v1_3) + 0xC)) = NULL;
                (*(u8 **)((u8 *)(temp_v1_3) + 0x1C)) = NULL;
                (*(s32 *)((u8 *)(temp_v1_3) + 0x10)) = sp64;
                (*(s32 *)((u8 *)(temp_v1_3) + 0x14)) = 0x07000000;
                (*(s32 *)((u8 *)(temp_v1_3) + 0x18)) = 0xE6000000;
                (*(s32 *)((u8 *)(temp_v1_3) + 0x20)) = 0xF0000000;
                (*(s32 *)((u8 *)(temp_v1_3) + 0x2C)) = 0;
                temp_v1_3->words.w1 = (u32) &D_803275F4[*temp_v0_12];
                (*(s32 *)((u8 *)(temp_v1_3) + 0x24)) = sp6C;
                (*(s32 *)((u8 *)(temp_v1_3) + 0x28)) = 0xE7000000;
                D_803276D4 = temp_v1_3 + 6;
                gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[*temp_v0_12] + 0x200, 2, 1, 0x17, 0x17, 0x20, 0x20, *temp_s4 + 0x53, *temp_s5, 0x17, 0x17, 0, 0, temp_f20_2, temp_f20_2);
            }
            temp_t0_2 = D_803276D4;
            temp_t0_2->words.w0 = sp5C;
            (*(s32 *)((u8 *)(temp_t0_2) + 8)) = 0xFD100000;
            temp_t0_2->words.w1 = ((0xFF - (*(s32 *)((u8 *)(temp_s0) + 0))) & 0xFF) | ~0xFF;
            temp_v1_4 = *temp_s1 * 0xBC00;
            (*(s32 *)((u8 *)(temp_t0_2) + 0x10)) = 0xE8000000;
            (*(s32 *)((u8 *)(temp_t0_2) + 0x14)) = 0;
            (*(s32 *)((u8 *)(temp_t0_2) + 0x24)) = 0;
            (*(s32 *)((u8 *)(temp_t0_2) + 0x18)) = sp64;
            (*(u8 **)((u8 *)(temp_t0_2) + 0x1C)) = (u8 *)0x07000000;
            (*(s32 *)((u8 *)(temp_t0_2) + 0x20)) = 0xE6000000;
            (*(s32 *)((u8 *)(temp_t0_2) + 0x28)) = 0xF0000000;
            (*(s32 *)((u8 *)(temp_t0_2) + 0x34)) = 0;
            (*(s32 *)((u8 *)(temp_t0_2) + 0x2C)) = sp6C;
            (*(s32 *)((u8 *)(temp_t0_2) + 0x30)) = 0xE7000000;
            (*(void **)((u8 *)(temp_t0_2) + 0xC)) = (void *) ((*(s32 *)((u8 *)((temp_v1_4 + D_803275F4)) + 0xA004)) + (D_803275F4 + (temp_v1_4 + 0xA000)));
            temp_v1_5 = *temp_s1 * 0xBC00;
            D_803276D4 = temp_t0_2 + 7;
            gfxDrawTextureTileScaled(&D_803276D4, (*(s32 *)((u8 *)((temp_v1_5 + D_803275F4)) + 0xA004)) + (D_803275F4 + (temp_v1_5 + 0xA000)) + 0x200, 2, 1, 0x81, 0x48, 0x20, 0x20, *temp_s4, *temp_s5, 0x81, 0x48, 0, 0, temp_f20_2, temp_f20_2);
            temp_v0_13 = (*(s32 *)((u8 *)(temp_s0) + 0)) + *(D_80327F10 + var_s3);
            (*(s32 *)((u8 *)(temp_s0) + 0)) = temp_v0_13;
            if (temp_v0_13 >= 0x100) {
                (*(s32 *)((u8 *)(temp_s0) + 0)) = 0xFF;
            }
            if ((*(s32 *)((u8 *)(temp_s0) + 0)) < 0) {
                (*(s32 *)((u8 *)(temp_s0) + 0)) = 0;
            }
            gfxSetTextRenderState((Unknown800AB128 **) &D_803276D4);
            if (var_fp_2 == 0) {
                if (D_80327F3C != -2) {
                    var_a0 = 0x64;
                    goto block_27;
                }
                goto block_18;
            }
block_18:
            if (var_fp_2 < D_80134E58) {
                if (D_80327F20[var_fp_2] != 0) {
                    var_a0 = 0x64;
                    goto block_27;
                }
                var_a0 = 0xC8;
                goto block_28;
            }
            var_a0 = 0x64;
            if (*D_80327F20 == 0) {
                if (var_fp_2 == D_80327F3C) {
                    var_a0 = 0xC8;
block_28:
                    var_a1 = 0xC8;
                    var_a2 = 0xC8;
                } else {
                    goto block_27;
                }
            } else {
block_27:
                var_a1 = 0x64;
                var_a2 = 0x64;
            }
            textSetColor(var_a0, var_a1, var_a2, 0xFF);
            temp_s2_2 = var_s3 + &D_auto_80134B78;
            textSetPosition(0, *temp_s2_2);
            temp_s1_2 = var_s3 + &D_auto_80134B58;
            temp_s0_2 = var_s3 + &D_auto_80134B68;
            textDrawStringCentered(&D_803276D4, *(s32 *)((u8 *)&D_80134AAC + (*(D_80134010 + var_s3) * 4)), *temp_s1_2, *temp_s0_2);
            if ((D_80327F20[var_fp_2] != 0) || ((var_fp_2 >= D_80134E58) && (*D_80327F20 != 0))) {
                textSetPosition(0, *temp_s2_2 - 0xF);
                textDrawStringCentered(&D_803276D4, &D_80073698, *temp_s1_2, *temp_s0_2);
            }
        }
        var_fp_2 += 1;
        var_s3 += 4;
    } while (var_fp_2 < 4);
    temp_v0_14 = D_803276D4;
    sp7C = 0xFCFFFFFF;
    sp84 = 0xFFFCF279;
    sp8C = 0xBA000E02;
    sp94 = 0xB900031D;
    sp9C = 0x504240;
    temp_f20_3 = D_auto_800736FC;
    temp_v0_14->words.w0 = 0xFCFFFFFF;
    temp_v0_14->words.w1 = 0xFFFCF279;
    (*(s32 *)((u8 *)(temp_v0_14) + 8)) = 0xBA000E02;
    (*(void **)((u8 *)(temp_v0_14) + 0xC)) = (void *)0x8000;
    (*(s32 *)((u8 *)(temp_v0_14) + 0x10)) = 0xB900031D;
    (*(s32 *)((u8 *)(temp_v0_14) + 0x14)) = 0x504240;
    (*(s32 *)((u8 *)(temp_v0_14) + 0x18)) = 0xFD100000;
    (*(s32 *)((u8 *)(temp_v0_14) + 0x20)) = 0xE8000000;
    (*(s32 *)((u8 *)(temp_v0_14) + 0x2C)) = 0x07000000;
    (*(s32 *)((u8 *)(temp_v0_14) + 0x30)) = 0xE6000000;
    (*(s32 *)((u8 *)(temp_v0_14) + 0x24)) = 0;
    (*(s32 *)((u8 *)(temp_v0_14) + 0x28)) = 0xF5000100;
    (*(s32 *)((u8 *)(temp_v0_14) + 0x34)) = 0;
    (*(s32 *)((u8 *)(temp_v0_14) + 0x38)) = 0xF0000000;
    (*(s32 *)((u8 *)(temp_v0_14) + 0x3C)) = 0x073FC000;
    (*(s32 *)((u8 *)(temp_v0_14) + 0x40)) = 0xE7000000;
    (*(s32 *)((u8 *)(temp_v0_14) + 0x44)) = 0;
    (*(u8 **)((u8 *)(temp_v0_14) + 0x1C)) = &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x24))];
    D_803276D4 = temp_v0_14 + 9;
    gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x24))] + 0x200, 2, 1, 0x8F, 0x18, 0x20, 0x20, 0x59, 0x12, 0x8F, 0x18, 0, 0, temp_f20_3, temp_f20_3);
    gfxSetTextRenderState((Unknown800AB128 **) &D_803276D4);
    textSetColor(0xC8, 0xC8, 0xC8, 0xFF);
    tableSelectIndex(3);
    textSetPosition(0x24, 0xD1);
    textDrawString((s32 *) &D_803276D4, &D_800736A0);
    sp44 = tableSelectMode(0U);
    if (D_80327614 != 0) {
        gfxAppendFilledRect(&D_803276D4, 0x3E, 0x4C, 0xC3, 0x69, 0, 0, 0, 0xC8);
        temp_v0_15 = D_803276D4;
        temp_v0_15->words.w0 = sp7C;
        temp_v0_15->words.w1 = sp84;
        (*(s32 *)((u8 *)(temp_v0_15) + 8)) = sp8C;
        (*(void **)((u8 *)(temp_v0_15) + 0xC)) = (void *)0x8000;
        (*(s32 *)((u8 *)(temp_v0_15) + 0x10)) = sp94;
        (*(s32 *)((u8 *)(temp_v0_15) + 0x14)) = sp9C;
        (*(s32 *)((u8 *)(temp_v0_15) + 0x18)) = 0xFD100000;
        (*(s32 *)((u8 *)(temp_v0_15) + 0x20)) = 0xE8000000;
        (*(s32 *)((u8 *)(temp_v0_15) + 0x2C)) = 0x07000000;
        (*(s32 *)((u8 *)(temp_v0_15) + 0x30)) = 0xE6000000;
        (*(s32 *)((u8 *)(temp_v0_15) + 0x24)) = 0;
        (*(s32 *)((u8 *)(temp_v0_15) + 0x28)) = 0xF5000100;
        (*(s32 *)((u8 *)(temp_v0_15) + 0x34)) = 0;
        (*(s32 *)((u8 *)(temp_v0_15) + 0x38)) = 0xF0000000;
        (*(s32 *)((u8 *)(temp_v0_15) + 0x3C)) = 0x073FC000;
        (*(s32 *)((u8 *)(temp_v0_15) + 0x40)) = 0xE7000000;
        (*(s32 *)((u8 *)(temp_v0_15) + 0x44)) = 0;
        (*(u8 **)((u8 *)(temp_v0_15) + 0x1C)) = &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x20))];
        D_803276D4 = temp_v0_15 + 9;
        gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x20))] + 0x200, 2, 1, 9, 9, 0x20, 0x20, 0x51, 0x52, 9, 9, 0, 0, temp_f20_3, temp_f20_3);
        temp_v0_16 = D_803276D4;
        temp_v0_16->words.w0 = 0xFD100000;
        (*(s32 *)((u8 *)(temp_v0_16) + 8)) = 0xE8000000;
        (*(s32 *)((u8 *)(temp_v0_16) + 0x14)) = 0x07000000;
        (*(s32 *)((u8 *)(temp_v0_16) + 0x18)) = 0xE6000000;
        (*(void **)((u8 *)(temp_v0_16) + 0xC)) = NULL;
        (*(s32 *)((u8 *)(temp_v0_16) + 0x10)) = 0xF5000100;
        (*(u8 **)((u8 *)(temp_v0_16) + 0x1C)) = NULL;
        (*(s32 *)((u8 *)(temp_v0_16) + 0x20)) = 0xF0000000;
        (*(s32 *)((u8 *)(temp_v0_16) + 0x24)) = 0x073FC000;
        (*(s32 *)((u8 *)(temp_v0_16) + 0x28)) = 0xE7000000;
        (*(s32 *)((u8 *)(temp_v0_16) + 0x2C)) = 0;
        temp_v0_16->words.w1 = (u32) &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x28))];
        D_803276D4 = temp_v0_16 + 6;
        gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x28))] + 0x200, 2, 1, 9, 9, 0x20, 0x20, 0x5E, 0x52, 9, 9, 0, 0, temp_f20_3, temp_f20_3);
        temp_v0_17 = D_803276D4;
        temp_v0_17->words.w0 = 0xFD100000;
        (*(s32 *)((u8 *)(temp_v0_17) + 8)) = 0xE8000000;
        (*(s32 *)((u8 *)(temp_v0_17) + 0x14)) = 0x07000000;
        (*(s32 *)((u8 *)(temp_v0_17) + 0x18)) = 0xE6000000;
        (*(void **)((u8 *)(temp_v0_17) + 0xC)) = NULL;
        (*(s32 *)((u8 *)(temp_v0_17) + 0x10)) = 0xF5000100;
        (*(u8 **)((u8 *)(temp_v0_17) + 0x1C)) = NULL;
        (*(s32 *)((u8 *)(temp_v0_17) + 0x20)) = 0xF0000000;
        (*(s32 *)((u8 *)(temp_v0_17) + 0x24)) = 0x073FC000;
        (*(s32 *)((u8 *)(temp_v0_17) + 0x28)) = 0xE7000000;
        (*(s32 *)((u8 *)(temp_v0_17) + 0x2C)) = 0;
        temp_v0_17->words.w1 = (u32) &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x34))];
        D_803276D4 = temp_v0_17 + 6;
        gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x34))] + 0x200, 2, 1, 9, 9, 0x20, 0x20, 0x51, 0x61, 9, 9, 0, 0, temp_f20_3, temp_f20_3);
        temp_v0_18 = D_803276D4;
        temp_v0_18->words.w0 = 0xFD100000;
        (*(s32 *)((u8 *)(temp_v0_18) + 8)) = 0xE8000000;
        (*(s32 *)((u8 *)(temp_v0_18) + 0x14)) = 0x07000000;
        (*(s32 *)((u8 *)(temp_v0_18) + 0x18)) = 0xE6000000;
        (*(void **)((u8 *)(temp_v0_18) + 0xC)) = NULL;
        (*(s32 *)((u8 *)(temp_v0_18) + 0x10)) = 0xF5000100;
        (*(u8 **)((u8 *)(temp_v0_18) + 0x1C)) = NULL;
        (*(s32 *)((u8 *)(temp_v0_18) + 0x20)) = 0xF0000000;
        (*(s32 *)((u8 *)(temp_v0_18) + 0x24)) = 0x073FC000;
        (*(s32 *)((u8 *)(temp_v0_18) + 0x28)) = 0xE7000000;
        (*(s32 *)((u8 *)(temp_v0_18) + 0x2C)) = 0;
        temp_v0_18->words.w1 = (u32) &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 8))];
        D_803276D4 = temp_v0_18 + 6;
        gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 8))] + 0x200, 2, 1, 9, 9, 0x20, 0x20, 0x5E, 0x61, 9, 9, 0, 0, temp_f20_3, temp_f20_3);
        temp_v0_19 = D_803276D4;
        temp_v0_19->words.w0 = 0xFD100000;
        (*(s32 *)((u8 *)(temp_v0_19) + 8)) = 0xE8000000;
        (*(s32 *)((u8 *)(temp_v0_19) + 0x14)) = 0x07000000;
        (*(s32 *)((u8 *)(temp_v0_19) + 0x18)) = 0xE6000000;
        (*(void **)((u8 *)(temp_v0_19) + 0xC)) = NULL;
        (*(s32 *)((u8 *)(temp_v0_19) + 0x10)) = 0xF5000100;
        (*(u8 **)((u8 *)(temp_v0_19) + 0x1C)) = NULL;
        (*(s32 *)((u8 *)(temp_v0_19) + 0x20)) = 0xF0000000;
        (*(s32 *)((u8 *)(temp_v0_19) + 0x24)) = 0x073FC000;
        (*(s32 *)((u8 *)(temp_v0_19) + 0x28)) = 0xE7000000;
        (*(s32 *)((u8 *)(temp_v0_19) + 0x2C)) = 0;
        temp_v0_19->words.w1 = (u32) &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x1C))];
        D_803276D4 = temp_v0_19 + 6;
        gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x1C))] + 0x200, 2, 1, 9, 9, 0x20, 0x20, 0x51, 0x70, 9, 9, 0, 0, temp_f20_3, temp_f20_3);
        temp_v0_20 = D_803276D4;
        temp_v0_20->words.w0 = 0xFD100000;
        (*(s32 *)((u8 *)(temp_v0_20) + 8)) = 0xE8000000;
        (*(s32 *)((u8 *)(temp_v0_20) + 0x14)) = 0x07000000;
        (*(s32 *)((u8 *)(temp_v0_20) + 0x18)) = 0xE6000000;
        (*(void **)((u8 *)(temp_v0_20) + 0xC)) = NULL;
        (*(s32 *)((u8 *)(temp_v0_20) + 0x10)) = 0xF5000100;
        (*(u8 **)((u8 *)(temp_v0_20) + 0x1C)) = NULL;
        (*(s32 *)((u8 *)(temp_v0_20) + 0x20)) = 0xF0000000;
        (*(s32 *)((u8 *)(temp_v0_20) + 0x24)) = 0x073FC000;
        (*(s32 *)((u8 *)(temp_v0_20) + 0x28)) = 0xE7000000;
        (*(s32 *)((u8 *)(temp_v0_20) + 0x2C)) = 0;
        temp_v0_20->words.w1 = (u32) &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x24))];
        D_803276D4 = temp_v0_20 + 6;
        gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x24))] + 0x200, 2, 1, 9, 9, 0x20, 0x20, 0x5E, 0x70, 9, 9, 0, 0, temp_f20_3, temp_f20_3);
        temp_v0_21 = D_803276D4;
        temp_v0_21->words.w0 = 0xFD100000;
        (*(s32 *)((u8 *)(temp_v0_21) + 8)) = 0xE8000000;
        (*(s32 *)((u8 *)(temp_v0_21) + 0x14)) = 0x07000000;
        (*(s32 *)((u8 *)(temp_v0_21) + 0x18)) = 0xE6000000;
        (*(void **)((u8 *)(temp_v0_21) + 0xC)) = NULL;
        (*(s32 *)((u8 *)(temp_v0_21) + 0x10)) = 0xF5000100;
        (*(u8 **)((u8 *)(temp_v0_21) + 0x1C)) = NULL;
        (*(s32 *)((u8 *)(temp_v0_21) + 0x20)) = 0xF0000000;
        (*(s32 *)((u8 *)(temp_v0_21) + 0x24)) = 0x073FC000;
        (*(s32 *)((u8 *)(temp_v0_21) + 0x28)) = 0xE7000000;
        (*(s32 *)((u8 *)(temp_v0_21) + 0x2C)) = 0;
        temp_v0_21->words.w1 = (u32) &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 4))];
        D_803276D4 = temp_v0_21 + 6;
        gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 4))] + 0x200, 2, 1, 9, 9, 0x20, 0x20, 0x5E, 0x7F, 9, 9, 0, 0, temp_f20_3, temp_f20_3);
        temp_v0_22 = D_803276D4;
        temp_v0_22->words.w0 = 0xFD100000;
        (*(s32 *)((u8 *)(temp_v0_22) + 8)) = 0xE8000000;
        (*(s32 *)((u8 *)(temp_v0_22) + 0x14)) = 0x07000000;
        (*(s32 *)((u8 *)(temp_v0_22) + 0x18)) = 0xE6000000;
        (*(void **)((u8 *)(temp_v0_22) + 0xC)) = NULL;
        (*(s32 *)((u8 *)(temp_v0_22) + 0x10)) = 0xF5000100;
        (*(u8 **)((u8 *)(temp_v0_22) + 0x1C)) = NULL;
        (*(s32 *)((u8 *)(temp_v0_22) + 0x20)) = 0xF0000000;
        (*(s32 *)((u8 *)(temp_v0_22) + 0x24)) = 0x073FC000;
        (*(s32 *)((u8 *)(temp_v0_22) + 0x28)) = 0xE7000000;
        (*(s32 *)((u8 *)(temp_v0_22) + 0x2C)) = 0;
        temp_v0_22->words.w1 = (u32) &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x2C))];
        D_803276D4 = temp_v0_22 + 6;
        gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x2C))] + 0x200, 2, 1, 9, 9, 0x20, 0x20, 0x5E, 0x8E, 9, 9, 0, 0, temp_f20_3, temp_f20_3);
        temp_v0_23 = D_803276D4;
        temp_v0_23->words.w0 = 0xFD100000;
        (*(s32 *)((u8 *)(temp_v0_23) + 8)) = 0xE8000000;
        (*(s32 *)((u8 *)(temp_v0_23) + 0x14)) = 0x07000000;
        (*(s32 *)((u8 *)(temp_v0_23) + 0x18)) = 0xE6000000;
        (*(void **)((u8 *)(temp_v0_23) + 0xC)) = NULL;
        (*(s32 *)((u8 *)(temp_v0_23) + 0x10)) = 0xF5000100;
        (*(u8 **)((u8 *)(temp_v0_23) + 0x1C)) = NULL;
        (*(s32 *)((u8 *)(temp_v0_23) + 0x20)) = 0xF0000000;
        (*(s32 *)((u8 *)(temp_v0_23) + 0x24)) = 0x073FC000;
        (*(s32 *)((u8 *)(temp_v0_23) + 0x28)) = 0xE7000000;
        (*(s32 *)((u8 *)(temp_v0_23) + 0x2C)) = 0;
        temp_v0_23->words.w1 = (u32) &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x30))];
        D_803276D4 = temp_v0_23 + 6;
        gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x30))] + 0x200, 2, 1, 9, 9, 0x20, 0x20, 0x5E, 0xA5, 9, 9, 0, 0, temp_f20_3, temp_f20_3);
        gfxSetTextRenderState((Unknown800AB128 **) &D_803276D4);
        textSetColor(0xC8, 0xC8, 0x14, 0xA0);
        tableSelectIndex(3);
        textSetPosition(0x73, 0x52);
        textDrawString((s32 *) &D_803276D4, &D_800736A8);
        textSetPosition(0x73, 0x61);
        textDrawString((s32 *) &D_803276D4, &D_auto_800736B4);
        textSetPosition(0x73, 0x70);
        textDrawString((s32 *) &D_803276D4, &D_auto_800736C4);
        textSetPosition(0x73, 0x7F);
        textDrawString((s32 *) &D_803276D4, &D_auto_800736D0);
        textSetPosition(0x73, 0x8E);
        textDrawString((s32 *) &D_803276D4, &D_auto_800736E0);
        textSetPosition(0x73, 0xA5);
        textDrawString((s32 *) &D_803276D4, &D_800736E8);
    }
    temp_v0_24 = D_803276D4;
    temp_v0_24->words.w0 = sp7C;
    temp_v0_24->words.w1 = sp84;
    (*(s32 *)((u8 *)(temp_v0_24) + 8)) = sp8C;
    (*(void **)((u8 *)(temp_v0_24) + 0xC)) = (void *)0x8000;
    (*(s32 *)((u8 *)(temp_v0_24) + 0x10)) = sp94;
    (*(s32 *)((u8 *)(temp_v0_24) + 0x14)) = sp9C;
    (*(s32 *)((u8 *)(temp_v0_24) + 0x18)) = 0xFD100000;
    (*(s32 *)((u8 *)(temp_v0_24) + 0x20)) = 0xE8000000;
    (*(s32 *)((u8 *)(temp_v0_24) + 0x2C)) = 0x07000000;
    (*(s32 *)((u8 *)(temp_v0_24) + 0x30)) = 0xE6000000;
    (*(s32 *)((u8 *)(temp_v0_24) + 0x24)) = 0;
    (*(s32 *)((u8 *)(temp_v0_24) + 0x28)) = 0xF5000100;
    (*(s32 *)((u8 *)(temp_v0_24) + 0x34)) = 0;
    (*(s32 *)((u8 *)(temp_v0_24) + 0x38)) = 0xF0000000;
    (*(s32 *)((u8 *)(temp_v0_24) + 0x3C)) = 0x073FC000;
    (*(s32 *)((u8 *)(temp_v0_24) + 0x40)) = 0xE7000000;
    (*(s32 *)((u8 *)(temp_v0_24) + 0x44)) = 0;
    (*(u8 **)((u8 *)(temp_v0_24) + 0x1C)) = &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x30))];
    D_803276D4 = temp_v0_24 + 9;
    gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x30))] + 0x200, 2, 1, 9, 9, 0x20, 0x20, 0x17, 0xD1, 9, 9, 0, 0, temp_f20_3, temp_f20_3);
    tableSelectMode((u32) sp44);
}
#else
INCLUDE_ASM("span_1000", screenLoad03Assets);
INCLUDE_ASM("span_1000", screenDraw03Menu);
#endif
#include "game/sys_80076000.h"
#include "shared/bt_menu_render.h"
static inline void drawFrame(f32 *value)
{
    Gfx *dl;
    Gfx *cmd;
    s32 next;
    s32 mask;

    frameInitTarget();
    D_803276D4 = D_803276D0 + D_803276D8 * 0x2200;
    screenDraw03Menu(*value);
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
s32 menuRunSelectionScreen(void) {
    u8 result;
    s32 i;

    screenLoad03Assets();
    do {
        flag802E17D0Set();
        flag802E17D0WaitClear();
        result = menuSelectionHandleInput();
        drawFrame(&D_80073700);
    } while (result == 0);
    for (i = 0; i < 3; i++) {
        drawFrame(&D_80073704);
    }
    if (result == 2) {
        return 7;
    }
    for (i = 0; i < 4; i++) {
        D_80134020[i] = D_80134A80[D_80134010[i]];
    }
    return 8;
}

#ifdef NON_MATCHING
u8 menuSelectionHandleInput(void) {
    s32 buttons = menuRepeatUpdate(0, 0);
    s32 player;
    s32 target;
    s32 delta;
    s32 choice;

    D_80327614 ^= buttons & 0x80;
    if (D_80327614) {
        return 0;
    }
    for (player = 0; player < D_80134E58; player++) {
        if (player != 0) {
            buttons = menuRepeatUpdate(player, 0);
        }
        if (!D_80327F20[player]) {
            target = player;
            if (player == 0) {
                do {
                    if (buttons & 0x100) {
                        D_80327F3C--;
                    }
                    if (buttons & 0x200) {
                        D_80327F3C++;
                    }
                    if (D_80327F3C < -2) {
                        D_80327F3C = 3;
                    }
                    if (D_80327F3C == -1) {
                        D_80327F3C = D_80134E58;
                    }
                    if (D_80327F3C < D_80134E58 || D_80327F3C == 4) {
                        D_80327F3C = -2;
                    }
                } while (D_80327F3C != -2 && D_80328400[D_80327F3C] == 4);
                if (D_80327F3C != -2) {
                    target = D_80327F3C;
                }
            }
            if (buttons & 1) {
                D_80327F10[target] = -D_80327F10[target];
            }
            if (buttons & 8) {
                D_80327F10[target] = -D_80327F10[target];
            }
            delta = ((buttons & 4) != 0) - ((buttons & 2) != 0);
            choice = D_80134010[target] + delta;
            if (!D_80135773 && choice == 1) {
                choice += delta;
            }
            if (choice < 0) {
                choice = 9;
            }
            if (choice >= 10) {
                choice = 0;
            }
            D_80134010[target] = choice;
            loadMenuAssetOnce(choice);
        }
        if (buttons & 0x10) {
            D_80327F20[player] ^= 1;
        }
        if (player == 0 && (buttons & 0x20)) {
            return 2;
        }
    }
    for (player = 0; player < D_80134E58; player++) {
        if (!D_80327F20[player]) {
            return 0;
        }
    }
    return 1;
}
#else
INCLUDE_ASM("span_1000", menuSelectionHandleInput);
#endif


void loadMenuAssetOnce(s32 index) {
    u32 start;
    u32 size;

    if (!D_auto_80327F30[index]) {
        size = D_auto_80134BB0[index];
        start = D_auto_80134B88[index];
        size -= start;
        D_auto_80327F30[index] = 1;
        cartDmaRead(start, (s32)D_803DA800, size);
        arithDecompressBlock(size, D_803DA800, 0xBC00, D_803275F4 + 0xA000 + index * 0xBC00);
    }
}
#include "game/sys_80076000.h"
#include "shared/bt_menu_render.h"





void screenLoadImage2(void)
{
    u32 size = D_B049DCD0 - D_B049C740;

    if (size <= 0x3A980) {
        cartDmaRead((u32)D_B049C740, D_803275F4, size);
        fontInitTable(1);
        D_80327F40 = 0;
        D_80327F44 = 1;
        audioForwardCall80079C20(6);
        musicSetVolume((D_80125794 << 28) >> 16);
    }
}

#ifdef NON_MATCHING

void optionsScreenDraw(s32 unused) {
    s32 sp44;
    s32 sp4C;
    s32 sp54;
    Gfx *temp_v0;
    Gfx *temp_v0_10;
    Gfx *temp_v0_11;
    Gfx *temp_v0_2;
    Gfx *temp_v0_3;
    Gfx *temp_v0_4;
    Gfx *temp_v0_5;
    Gfx *temp_v0_6;
    Gfx *temp_v0_7;
    Gfx *temp_v0_8;
    Gfx *temp_v0_9;
    Gfx *temp_v1;
    Gfx *temp_v1_2;
    f32 temp_f20;
    f32 temp_f20_2;
    s32 var_a0;
    s32 var_a0_2;
    s32 var_a0_3;
    s32 var_a0_4;
    s32 var_a0_5;
    s32 var_a0_6;
    s32 var_a0_7;
    s32 var_a1;
    s32 var_a1_2;
    s32 var_a1_3;
    s32 var_a1_4;
    s32 var_a1_5;
    s32 var_a1_6;
    s32 var_a1_7;
    s32 var_a2;

    temp_v0 = D_803276D4;
    D_803276D4 = temp_v0 + 7;
    temp_v0->words.w0 = 0xE7000000;
    temp_v0->words.w1 = 0;
    (*(s32 *)((u8 *)(temp_v0) + 8)) = 0xBA001402;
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
    D_803276D4 = temp_v0 + 8;
    (*(s32 *)((u8 *)(temp_v0) + 0x3C)) = 0xC00;
    (*(s32 *)((u8 *)(temp_v0) + 0x38)) = 0xBA000903;
    (*(s32 *)((u8 *)(temp_v0) + 0x40)) = 0xBA000E02;
    (*(s32 *)((u8 *)(temp_v0) + 0x44)) = 0x8000;
    D_803276D4 = temp_v0 + 9;
    gfxAppendFilledRect(&D_803276D4, D_auto_803275F8 & ((s32) ~D_auto_803275F8 >> 0x1F), 0x46, D_auto_803275F8 + 0x140, 0xAA, 0, 0, 0, 0xFF);
    temp_v1 = D_803276D4;
    D_803276D4 = temp_v1 + 1;
    temp_v1->words.w0 = 0xFCFFFFFF;
    temp_v1->words.w1 = 0xFFFCF279;
    D_803276D4 = temp_v1 + 2;
    (*(s32 *)((u8 *)(temp_v1) + 8)) = 0xBA000E02;
    (*(s32 *)((u8 *)(temp_v1) + 0xC)) = 0x8000;
    sp44 = tableSelectMode(0U);
    if (D_auto_80327674 != 0) {
        temp_v0_2 = D_803276D4;
        temp_v0_2->words.w0 = 0xFD100000;
        (*(s32 *)((u8 *)(temp_v0_2) + 8)) = 0xE8000000;
        (*(s32 *)((u8 *)(temp_v0_2) + 0x14)) = 0x07000000;
        (*(s32 *)((u8 *)(temp_v0_2) + 0x18)) = 0xE6000000;
        (*(s32 *)((u8 *)(temp_v0_2) + 0x10)) = 0xF5000100;
        (*(s32 *)((u8 *)(temp_v0_2) + 0x20)) = 0xF0000000;
        D_803276D4 = temp_v0_2 + 4;
        (*(s32 *)((u8 *)(temp_v0_2) + 0x24)) = 0x073FC000;
        (*(s32 *)((u8 *)(temp_v0_2) + 0xC)) = 0;
        (*(s32 *)((u8 *)(temp_v0_2) + 0x1C)) = 0;
        (*(s32 *)((u8 *)(temp_v0_2) + 0x28)) = 0xE7000000;
        (*(s32 *)((u8 *)(temp_v0_2) + 0x2C)) = 0;
        D_803276D4 = temp_v0_2 + 5;
        temp_v0_2->words.w1 = (u32) &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x38))];
        D_803276D4 = temp_v0_2 + 6;
        gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x38))] + 0x200, 2, 1, 0x140, 0x46, 0x20, 0x20, 0, 0, 0x140, 0x46, 0, 0, D_80073798, D_80073798);
    }
    sp4C = 0xF5000100;
    temp_v0_3 = D_803276D4;
    temp_f20 = D_auto_8007379C;
    sp54 = 0x073FC000;
    temp_v0_3->words.w0 = 0xB900031D;
    temp_v0_3->words.w1 = 0x504240;
    (*(s32 *)((u8 *)(temp_v0_3) + 8)) = 0xFD100000;
    (*(s32 *)((u8 *)(temp_v0_3) + 0x10)) = 0xE8000000;
    (*(s32 *)((u8 *)(temp_v0_3) + 0x14)) = 0;
    (*(u8 **)((u8 *)(temp_v0_3) + 0x1C)) = (u8 *)0x07000000;
    (*(s32 *)((u8 *)(temp_v0_3) + 0x20)) = 0xE6000000;
    (*(s32 *)((u8 *)(temp_v0_3) + 0x24)) = 0;
    (*(s32 *)((u8 *)(temp_v0_3) + 0x28)) = 0xF0000000;
    (*(s32 *)((u8 *)(temp_v0_3) + 0x18)) = 0xF5000100;
    (*(u8 **)((u8 *)(temp_v0_3) + 0xC)) = &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x3C))];
    D_803276D4 = temp_v0_3 + 5;
    (*(s32 *)((u8 *)(temp_v0_3) + 0x30)) = 0xE7000000;
    (*(s32 *)((u8 *)(temp_v0_3) + 0x34)) = 0;
    D_803276D4 = temp_v0_3 + 6;
    (*(s32 *)((u8 *)(temp_v0_3) + 0x2C)) = 0x073FC000;
    D_803276D4 = temp_v0_3 + 7;
    gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x3C))] + 0x200, 2, 1, 0x140, 0xB7, 0x20, 0x20, D_auto_803275F8, 0x39, 0x140, 0xB7, 0, 0, temp_f20, temp_f20);
    tableSelectMode((u32) sp44);
    temp_v0_4 = D_803276D4;
    temp_v0_4->words.w0 = 0xFD100000;
    (*(s32 *)((u8 *)(temp_v0_4) + 8)) = 0xE8000000;
    (*(u8 **)((u8 *)(temp_v0_4) + 0xC)) = NULL;
    (*(s32 *)((u8 *)(temp_v0_4) + 0x10)) = 0xF5000100;
    (*(s32 *)((u8 *)(temp_v0_4) + 0x14)) = 0x07000000;
    (*(s32 *)((u8 *)(temp_v0_4) + 0x18)) = 0xE6000000;
    (*(u8 **)((u8 *)(temp_v0_4) + 0x1C)) = NULL;
    (*(s32 *)((u8 *)(temp_v0_4) + 0x20)) = 0xF0000000;
    (*(s32 *)((u8 *)(temp_v0_4) + 0x24)) = 0x073FC000;
    (*(s32 *)((u8 *)(temp_v0_4) + 0x28)) = 0xE7000000;
    (*(s32 *)((u8 *)(temp_v0_4) + 0x2C)) = 0;
    temp_v0_4->words.w1 = (u32) &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 4))];
    D_803276D4 = temp_v0_4 + 6;
    gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 4))] + 0x200, 2, 1, 0xA6, 0x1E, 0x20, 0x20, D_auto_803275F8 + 0x4D, 0x16, 0xA6, 0x1E, 0, 0, temp_f20, temp_f20);
    gfxSetTextRenderState((Unknown800AB128 **) &D_803276D4);
    tableSelectIndex(2);
    if (D_80134E54 != 0) {
        var_a0 = 0x96;
        var_a1 = 0xA;
    } else {
        var_a0 = 0xFF;
        var_a1 = 0x50;
    }
    textSetColor(var_a0, var_a1, 0, 0xFF);
    textSetPosition(D_auto_803275F8 + 0x34, 0x4F);
    textDrawString((s32 *) &D_803276D4, &D_80073710);
    if (D_80134E54 != 1) {
        var_a0_2 = 0x96;
        var_a1_2 = 0xA;
    } else {
        var_a0_2 = 0xFF;
        var_a1_2 = 0x50;
    }
    textSetColor(var_a0_2, var_a1_2, 0, 0xFF);
    textSetPosition(D_auto_803275F8 + 0x34, 0x60);
    textDrawString((s32 *) &D_803276D4, &D_auto_80073718);
    if (D_80134E54 != 2) {
        var_a0_3 = 0x96;
        var_a1_3 = 0xA;
    } else {
        var_a0_3 = 0xFF;
        var_a1_3 = 0x50;
    }
    textSetColor(var_a0_3, var_a1_3, 0, 0xFF);
    textSetPosition(D_auto_803275F8 + 0x34, 0x71);
    textDrawString((s32 *) &D_803276D4, &D_80073724);
    if (D_80134E54 != 4) {
        var_a0_4 = 0x96;
        var_a1_4 = 0xA;
    } else {
        var_a0_4 = 0xFF;
        var_a1_4 = 0x50;
    }
    textSetColor(var_a0_4, var_a1_4, 0, 0xFF);
    textSetPosition(D_auto_803275F8 + 0x34, 0x93);
    textDrawString((s32 *) &D_803276D4, &D_auto_8007372C);
    var_a0_5 = 0x40;
    if ((D_80134E74 == 0) || (D_80134E5C != 0)) {
        var_a1_5 = 0x40;
        var_a2 = 0x40;
    } else {
        if (D_80134E54 != 5) {
            var_a0_5 = 0x96;
            var_a1_5 = 0xA;
        } else {
            var_a0_5 = 0xFF;
            var_a1_5 = 0x50;
        }
        var_a2 = 0;
    }
    textSetColor(var_a0_5, var_a1_5, var_a2, 0xFF);
    textSetPosition(D_auto_803275F8 + 0x34, 0xA4);
    textDrawString((s32 *) &D_803276D4, &D_80073738);
    if (D_80134E54 != 6) {
        var_a0_6 = 0x96;
        var_a1_6 = 0xA;
    } else {
        var_a0_6 = 0xFF;
        var_a1_6 = 0x50;
    }
    textSetColor(var_a0_6, var_a1_6, 0, 0xFF);
    textSetPosition(D_auto_803275F8 + 0x34, 0xB5);
    textDrawString((s32 *) &D_803276D4, &D_80073744);
    if (D_80134E54 != 3) {
        var_a0_7 = 0x96;
        var_a1_7 = 0xA;
    } else {
        var_a0_7 = 0xFF;
        var_a1_7 = 0x50;
    }
    textSetColor(var_a0_7, var_a1_7, 0, 0xFF);
    textSetPosition(D_auto_803275F8 + 0x34, 0x82);
    textDrawString((s32 *) &D_803276D4, &D_80073750);
    textSetColor(0xFF, 0xAA, 0, 0xFF);
    textSetPosition(D_auto_803275F8 + 0xB8, 0x4F);
    textDrawNumberReversed(&D_803276D4, D_80134E58);
    textSetPosition(D_auto_803275F8 + 0xB8, 0x60);
    textDrawString((s32 *) &D_803276D4, *(s32 *)((u8 *)&D_auto_80134E40 + (D_80134E5C * 4)));
    textSetColor(0xC8, 0xC8, 0xC8, 0xFF);
    tableSelectIndex(3);
    textSetPosition(D_auto_803275F8 + 0x31, 0xCE);
    textDrawString((s32 *) &D_803276D4, &D_auto_80073758);
    if (D_auto_80135766 != 0) {
        temp_v1_2 = D_803276D4;
        D_803276D4 = temp_v1_2 + 1;
        temp_v1_2->words.w0 = 0xFD100000;
        temp_v1_2->words.w1 = (u32) &D_auto_80134DE0;
        D_803276D4 = temp_v1_2 + 2;
        (*(s32 *)((u8 *)(temp_v1_2) + 8)) = 0xE8000000;
        D_803276D4 = temp_v1_2 + 3;
        (*(s32 *)((u8 *)(temp_v1_2) + 0x14)) = 0x07000000;
        D_803276D4 = temp_v1_2 + 5;
        (*(s32 *)((u8 *)(temp_v1_2) + 0x20)) = 0xF0000000;
        (*(s32 *)((u8 *)(temp_v1_2) + 0x10)) = 0xF5000100;
        D_803276D4 = temp_v1_2 + 7;
        (*(s32 *)((u8 *)(temp_v1_2) + 0x30)) = 0xFD500000;
        (*(s32 **)((u8 *)(temp_v1_2) + 0x34)) = &D_auto_80134BE0;
        D_803276D4 = temp_v1_2 + 8;
        (*(s32 *)((u8 *)(temp_v1_2) + 0x38)) = 0xF5500000;
        D_803276D4 = temp_v1_2 + 10;
        (*(s32 *)((u8 *)(temp_v1_2) + 0x48)) = 0xF3000000;
        (*(s32 *)((u8 *)(temp_v1_2) + 0xC)) = 0;
        (*(s32 *)((u8 *)(temp_v1_2) + 0x18)) = 0xE6000000;
        (*(s32 *)((u8 *)(temp_v1_2) + 0x1C)) = 0;
        (*(s32 *)((u8 *)(temp_v1_2) + 0x24)) = 0x0703C000;
        (*(s32 *)((u8 *)(temp_v1_2) + 0x28)) = 0xE7000000;
        (*(s32 *)((u8 *)(temp_v1_2) + 0x2C)) = 0;
        (*(s32 *)((u8 *)(temp_v1_2) + 0x3C)) = 0x07000200;
        (*(s32 *)((u8 *)(temp_v1_2) + 0x40)) = 0xE6000000;
        (*(s32 *)((u8 *)(temp_v1_2) + 0x44)) = 0;
        (*(s32 *)((u8 *)(temp_v1_2) + 0x4C)) = 0x070FF200;
        D_803276D4 = temp_v1_2 + 11;
        (*(s32 *)((u8 *)(temp_v1_2) + 0x50)) = 0xE7000000;
        (*(s32 *)((u8 *)(temp_v1_2) + 0x54)) = 0;
        D_803276D4 = temp_v1_2 + 12;
        (*(s32 *)((u8 *)(temp_v1_2) + 0x5C)) = 0x200;
        D_803276D4 = temp_v1_2 + 13;
        (*(s32 *)((u8 *)(temp_v1_2) + 0x60)) = 0xF2000000;
        D_803276D4 = temp_v1_2 + 15;
        (*(s32 *)((u8 *)(temp_v1_2) + 0x70)) = 0xB4000000;
        D_803276D4 = temp_v1_2 + 16;
        (*(s32 *)((u8 *)(temp_v1_2) + 0x58)) = 0xF5400800;
        (*(s32 *)((u8 *)(temp_v1_2) + 0x64)) = 0xFC03C;
        (*(s32 *)((u8 *)(temp_v1_2) + 0x74)) = 0;
        (*(s32 *)((u8 *)(temp_v1_2) + 0x78)) = 0xB3000000;
        (*(s32 *)((u8 *)(temp_v1_2) + 0x7C)) = 0x04000400;
        (*(s32 *)((u8 *)(temp_v1_2) + 0x68)) = (s32) (((((D_auto_803275F8 + 0x5E) * 4) & 0xFFF) << 0xC) | 0xE4000130);
        (*(s32 *)((u8 *)(temp_v1_2) + 0x6C)) = (s32) (((((D_auto_803275F8 + 0x1E) * 4) & 0xFFF) << 0xC) | 0xF0);
    }
    sp44 = tableSelectMode(0U);
    gfxSetTextRenderState((Unknown800AB128 **) &D_803276D4);
    textSetColor(0xC8, 0xC8, 0x14, 0xA0);
    tableSelectIndex(3);
    if (D_80327614 != 0) {
        gfxAppendFilledRect(&D_803276D4, 0x3E, 0x4C, 0xC3, 0x55, 0, 0, 0, 0xC8);
        temp_v0_5 = D_803276D4;
        temp_f20_2 = D_auto_800737A0;
        (*(s32 *)((u8 *)(temp_v0_5) + 8)) = 0xBA000E02;
        temp_v0_5->words.w0 = 0xFCFFFFFF;
        temp_v0_5->words.w1 = 0xFFFCF279;
        (*(u8 **)((u8 *)(temp_v0_5) + 0xC)) = (u8 *)0x8000;
        (*(s32 *)((u8 *)(temp_v0_5) + 0x10)) = 0xB900031D;
        (*(s32 *)((u8 *)(temp_v0_5) + 0x14)) = 0x504240;
        (*(s32 *)((u8 *)(temp_v0_5) + 0x18)) = 0xFD100000;
        (*(s32 *)((u8 *)(temp_v0_5) + 0x20)) = 0xE8000000;
        (*(s32 *)((u8 *)(temp_v0_5) + 0x24)) = 0;
        (*(s32 *)((u8 *)(temp_v0_5) + 0x28)) = 0xF5000100;
        (*(s32 *)((u8 *)(temp_v0_5) + 0x2C)) = 0x07000000;
        (*(s32 *)((u8 *)(temp_v0_5) + 0x30)) = 0xE6000000;
        (*(s32 *)((u8 *)(temp_v0_5) + 0x34)) = 0;
        (*(s32 *)((u8 *)(temp_v0_5) + 0x38)) = 0xF0000000;
        (*(s32 *)((u8 *)(temp_v0_5) + 0x3C)) = 0x073FC000;
        (*(s32 *)((u8 *)(temp_v0_5) + 0x40)) = 0xE7000000;
        (*(s32 *)((u8 *)(temp_v0_5) + 0x44)) = 0;
        (*(u8 **)((u8 *)(temp_v0_5) + 0x1C)) = &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x34))];
        D_803276D4 = temp_v0_5 + 9;
        gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x34))] + 0x200, 2, 1, 9, 9, 0x20, 0x20, 0x56, 0x56, 9, 9, 0, 0, temp_f20_2, temp_f20_2);
        temp_v0_6 = D_803276D4;
        temp_v0_6->words.w0 = 0xFD100000;
        (*(s32 *)((u8 *)(temp_v0_6) + 8)) = 0xE8000000;
        (*(u8 **)((u8 *)(temp_v0_6) + 0xC)) = NULL;
        (*(s32 *)((u8 *)(temp_v0_6) + 0x10)) = 0xF5000100;
        (*(s32 *)((u8 *)(temp_v0_6) + 0x14)) = 0x07000000;
        (*(s32 *)((u8 *)(temp_v0_6) + 0x18)) = 0xE6000000;
        (*(u8 **)((u8 *)(temp_v0_6) + 0x1C)) = NULL;
        (*(s32 *)((u8 *)(temp_v0_6) + 0x20)) = 0xF0000000;
        (*(s32 *)((u8 *)(temp_v0_6) + 0x24)) = 0x073FC000;
        (*(s32 *)((u8 *)(temp_v0_6) + 0x28)) = 0xE7000000;
        (*(s32 *)((u8 *)(temp_v0_6) + 0x2C)) = 0;
        temp_v0_6->words.w1 = (u32) &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 8))];
        D_803276D4 = temp_v0_6 + 6;
        gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 8))] + 0x200, 2, 1, 9, 9, 0x20, 0x20, 0x63, 0x56, 9, 9, 0, 0, temp_f20_2, temp_f20_2);
        temp_v0_7 = D_803276D4;
        temp_v0_7->words.w0 = 0xFD100000;
        (*(s32 *)((u8 *)(temp_v0_7) + 8)) = 0xE8000000;
        (*(u8 **)((u8 *)(temp_v0_7) + 0xC)) = NULL;
        (*(s32 *)((u8 *)(temp_v0_7) + 0x10)) = 0xF5000100;
        (*(s32 *)((u8 *)(temp_v0_7) + 0x14)) = 0x07000000;
        (*(s32 *)((u8 *)(temp_v0_7) + 0x18)) = 0xE6000000;
        (*(u8 **)((u8 *)(temp_v0_7) + 0x1C)) = NULL;
        (*(s32 *)((u8 *)(temp_v0_7) + 0x20)) = 0xF0000000;
        (*(s32 *)((u8 *)(temp_v0_7) + 0x24)) = 0x073FC000;
        (*(s32 *)((u8 *)(temp_v0_7) + 0x28)) = 0xE7000000;
        (*(s32 *)((u8 *)(temp_v0_7) + 0x2C)) = 0;
        temp_v0_7->words.w1 = (u32) &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x1C))];
        D_803276D4 = temp_v0_7 + 6;
        gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x1C))] + 0x200, 2, 1, 9, 9, 0x20, 0x20, 0x56, 0x65, 9, 9, 0, 0, temp_f20_2, temp_f20_2);
        temp_v0_8 = D_803276D4;
        temp_v0_8->words.w0 = 0xFD100000;
        (*(s32 *)((u8 *)(temp_v0_8) + 8)) = 0xE8000000;
        (*(u8 **)((u8 *)(temp_v0_8) + 0xC)) = NULL;
        (*(s32 *)((u8 *)(temp_v0_8) + 0x10)) = 0xF5000100;
        (*(s32 *)((u8 *)(temp_v0_8) + 0x14)) = 0x07000000;
        (*(s32 *)((u8 *)(temp_v0_8) + 0x18)) = 0xE6000000;
        (*(u8 **)((u8 *)(temp_v0_8) + 0x1C)) = NULL;
        (*(s32 *)((u8 *)(temp_v0_8) + 0x20)) = 0xF0000000;
        (*(s32 *)((u8 *)(temp_v0_8) + 0x24)) = 0x073FC000;
        (*(s32 *)((u8 *)(temp_v0_8) + 0x28)) = 0xE7000000;
        (*(s32 *)((u8 *)(temp_v0_8) + 0x2C)) = 0;
        temp_v0_8->words.w1 = (u32) &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x24))];
        D_803276D4 = temp_v0_8 + 6;
        gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x24))] + 0x200, 2, 1, 9, 9, 0x20, 0x20, 0x63, 0x65, 9, 9, 0, 0, temp_f20_2, temp_f20_2);
        temp_v0_9 = D_803276D4;
        temp_v0_9->words.w0 = 0xFD100000;
        (*(s32 *)((u8 *)(temp_v0_9) + 8)) = 0xE8000000;
        (*(u8 **)((u8 *)(temp_v0_9) + 0xC)) = NULL;
        (*(s32 *)((u8 *)(temp_v0_9) + 0x10)) = 0xF5000100;
        (*(s32 *)((u8 *)(temp_v0_9) + 0x14)) = 0x07000000;
        (*(s32 *)((u8 *)(temp_v0_9) + 0x18)) = 0xE6000000;
        (*(u8 **)((u8 *)(temp_v0_9) + 0x1C)) = NULL;
        (*(s32 *)((u8 *)(temp_v0_9) + 0x20)) = 0xF0000000;
        (*(s32 *)((u8 *)(temp_v0_9) + 0x24)) = 0x073FC000;
        (*(s32 *)((u8 *)(temp_v0_9) + 0x28)) = 0xE7000000;
        (*(s32 *)((u8 *)(temp_v0_9) + 0x2C)) = 0;
        temp_v0_9->words.w1 = (u32) &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x2C))];
        D_803276D4 = temp_v0_9 + 6;
        gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x2C))] + 0x200, 2, 1, 9, 9, 0x20, 0x20, 0x63, 0x74, 9, 9, 0, 0, temp_f20_2, temp_f20_2);
        temp_v0_10 = D_803276D4;
        temp_v0_10->words.w0 = 0xFD100000;
        (*(s32 *)((u8 *)(temp_v0_10) + 8)) = 0xE8000000;
        (*(u8 **)((u8 *)(temp_v0_10) + 0xC)) = NULL;
        (*(s32 *)((u8 *)(temp_v0_10) + 0x10)) = 0xF5000100;
        (*(s32 *)((u8 *)(temp_v0_10) + 0x14)) = 0x07000000;
        (*(s32 *)((u8 *)(temp_v0_10) + 0x18)) = 0xE6000000;
        (*(u8 **)((u8 *)(temp_v0_10) + 0x1C)) = NULL;
        (*(s32 *)((u8 *)(temp_v0_10) + 0x20)) = 0xF0000000;
        (*(s32 *)((u8 *)(temp_v0_10) + 0x24)) = 0x073FC000;
        (*(s32 *)((u8 *)(temp_v0_10) + 0x28)) = 0xE7000000;
        (*(s32 *)((u8 *)(temp_v0_10) + 0x2C)) = 0;
        temp_v0_10->words.w1 = (u32) &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x30))];
        D_803276D4 = temp_v0_10 + 6;
        gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x30))] + 0x200, 2, 1, 9, 9, 0x20, 0x20, 0x63, 0x92, 9, 9, 0, 0, temp_f20_2, temp_f20_2);
        gfxSetTextRenderState((Unknown800AB128 **) &D_803276D4);
        textSetColor(0xC8, 0xC8, 0x14, 0xA0);
        tableSelectIndex(3);
        textSetPosition(0x76, 0x56);
        textDrawString((s32 *) &D_803276D4, &D_80073760);
        textSetPosition(0x76, 0x65);
        textDrawString((s32 *) &D_803276D4, &D_80073774);
        textSetPosition(0x76, 0x74);
        textDrawString((s32 *) &D_803276D4, &D_80073784);
        textSetPosition(0x76, 0x92);
        textDrawString((s32 *) &D_803276D4, &D_8007378C);
    }
    temp_v0_11 = D_803276D4;
    (*(s32 *)((u8 *)(temp_v0_11) + 8)) = 0xBA000E02;
    (*(u8 **)((u8 *)(temp_v0_11) + 0xC)) = (u8 *)0x8000;
    temp_v0_11->words.w0 = 0xFCFFFFFF;
    temp_v0_11->words.w1 = 0xFFFCF279;
    (*(s32 *)((u8 *)(temp_v0_11) + 0x10)) = 0xB900031D;
    (*(s32 *)((u8 *)(temp_v0_11) + 0x14)) = 0x504240;
    (*(s32 *)((u8 *)(temp_v0_11) + 0x18)) = 0xFD100000;
    (*(s32 *)((u8 *)(temp_v0_11) + 0x20)) = 0xE8000000;
    (*(s32 *)((u8 *)(temp_v0_11) + 0x2C)) = 0x07000000;
    (*(s32 *)((u8 *)(temp_v0_11) + 0x30)) = 0xE6000000;
    (*(s32 *)((u8 *)(temp_v0_11) + 0x38)) = 0xF0000000;
    (*(s32 *)((u8 *)(temp_v0_11) + 0x40)) = 0xE7000000;
    D_803276D4 = temp_v0_11 + 7;
    (*(s32 *)((u8 *)(temp_v0_11) + 0x24)) = 0;
    (*(s32 *)((u8 *)(temp_v0_11) + 0x28)) = 0xF5000100;
    (*(s32 *)((u8 *)(temp_v0_11) + 0x34)) = 0;
    (*(s32 *)((u8 *)(temp_v0_11) + 0x3C)) = 0x073FC000;
    (*(s32 *)((u8 *)(temp_v0_11) + 0x44)) = 0;
    D_803276D4 = temp_v0_11 + 8;
    (*(u8 **)((u8 *)(temp_v0_11) + 0x1C)) = &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x30))];
    D_803276D4 = temp_v0_11 + 9;
    gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x30))] + 0x200, 2, 1, 9, 9, 0x20, 0x20, D_auto_803275F8 + 0x24, 0xCE, 9, 9, 0, 0, D_auto_800737A4, D_auto_800737A4);
    tableSelectMode((u32) sp44);
}

#include "shared/bt_menu_render.h"
void optionsScreenDraw(s32);

s32 optionsScreenRun(void) {
    s32 i;
    u8 done;
    u8 *settings;

    screenLoadImage2();
    do {
        flag802E17D0Set();
        flag802E17D0WaitClear();
        done = menuHandleOptionsInput();
        frameInitTarget();
        D_803276D4 = D_803276D0 + D_803276D8 * (0x11000 / sizeof(Gfx));
        optionsScreenDraw(D_803276D8);
        gSPEndDisplayList(D_803276D4++);
        frameCallList0(D_803276D0 + D_803276D8 * (0x11000 / sizeof(Gfx)));
        D_803276D8 = (D_803276D8 + 1) % 3;
        audioSlotsEnableAll();
        frameSubmitFramebuffer();
    } while (!done);
    for (i = 0; i < 3; i++) {
        frameInitTarget();
        D_803276D4 = D_803276D0 + D_803276D8 * (0x11000 / sizeof(Gfx));
        optionsScreenDraw(D_803276D8);
        gSPEndDisplayList(D_803276D4++);
        frameCallList0(D_803276D0 + D_803276D8 * (0x11000 / sizeof(Gfx)));
        D_803276D8 = (D_803276D8 + 1) % 3;
        audioSlotsEnableAll();
        frameSubmitFramebuffer();
    }
    switch (D_80134E54) {
    case 2:
        return 5;
    case 3:
        gameModeSet80137904(11);
        value801416F0SetFA();
        D_80327B4C = 2;
        return 13;
    case 4:
        textEntryReset();
        return 9;
    case 5:
        if (controllerPakFindSaveEntryAlt()) {
            D_80134E75 = 2;
            return 10;
        }
        if (!D_8012579D) {
            settings = D_80134E78;
            D_803283B8[0] = settings[0x19];
            memcpy(D_803282A8[0], settings + 0x24, sizeof(D_803282A8[0]));
        }
        return 11;
    case 6:
        if (D_80134E5C) {
            return 7;
        }
        if (D_auto_8012579A) {
            return 3;
        }
        settings = D_80134E78;
        if (!D_auto_80135774) {
            saveSettingsInitDefaults();
        } else {
            D_80134E64 = settings[0x16];
        }
        D_auto_80135774 = 0;
        if (D_auto_80135767) {
            return 8;
        }
        if (D_auto_80135769 != 0xFF) {
            ((SavedSettings *)D_80134E78)->value08 = D_auto_80135769;
        }
        if (D_80135768) {
            return 11;
        }
        return D_auto_8013576F ? 19 : 12;
    default:
        return 2;
    }
}
#else
INCLUDE_ASM("span_1000", optionsScreenDraw);
INCLUDE_ASM("span_1000", optionsScreenRun);
#endif
#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_8007a470.h"
#include "span_1000/code_800abfd0.h"
s32 menuHandleOptionsInput(void)
{
    s32 buttons;
    s32 delta;
    s32 item;
    buttons = menuRepeatUpdate(0, 0);
    D_80327614 ^= buttons & 0x80;
    if (D_80327614 != 0) {
        return 0;
    }
    delta = 0;
    if (buttons & 1) {
        delta = -1;
        soundSlot26Volume4AAA();
    }
    if (buttons & 8) {
        delta++;
        soundSlot26Volume4AAA();
    }
    D_80134E54 += delta;
    if ((D_80134E74 == 0 || D_80134E5C != 0) && D_80134E54 == 5) {
        D_80134E54 = delta + 5;
    }
    if (D_80134E54 < 0) {
        D_80134E54 = 6;
    }
    if (D_80134E54 >= 7) {
        D_80134E54 = 0;
    }
    delta = 0;
    if (buttons & 2) {
        delta--;
    }
    if (buttons & 4) {
        delta++;
    }
    item = D_80134E54;
    switch (item) {
    case 0:
        if (delta != 0) {
            soundSlot26Volume6200();
            D_80134E58 += delta;
            controllerSystemRescan();
            if (D_80134E58 <= 0) {
                D_80134E58 = D_80126714;
            }
            if (D_80134E58 > D_80126714) {
                D_80134E58 = 1;
            }
            if (D_80134E58 >= 2) {
                D_80134E5C = (D_80134E5C <= 0) ? 1 : D_80134E5C;
            }
        }
        break;
    case 1:
        if (delta != 0) {
            soundSlot26Volume6200();
        }
        if (D_80134E58 >= 2) {
            D_80134E5C += delta;
            if (D_80134E5C >= 5) {
                D_80134E5C = item;
            }
            if (D_80134E5C <= 0) {
                D_80134E5C = 4;
            }
        } else {
            D_80134E5C += delta;
            if (D_80134E5C >= 5) {
                D_80134E5C = 0;
            }
            if (D_80134E5C < 0) {
                D_80134E5C = 4;
            }
        }
        break;
    }
    if (buttons & 0x40) {
        D_80134E54 = 6;
        soundPlaySlot26();
        return 1;
    }
    if (D_80134E54 >= 2) {
        delta = buttons & 0x10;
        if (delta) {
            soundPlaySlot26();
        }
        return delta;
    }
    return 0;
}

void screenLoadImage3(void) {
    u32 temp_s0;

    temp_s0 = &D_auto_B04B4B00 - &D_auto_B04B39B0;
    cartDmaRead(&D_auto_B04B39B0, D_803DA800, temp_s0);
    arithDecompressBlock(temp_s0, D_803DA800, 0x25800U, D_803275F4);
    fontInitTable(1U);
}
#ifdef NON_MATCHING
s32 textDrawStringRightAligned(Gfx **, s32 *, s32, s32);

s32 settingsScreenDraw(s32 unused) {
    s32 sp44;
    s32 sp4C;
    Gfx *temp_s0;
    Gfx *temp_t0;
    Gfx *temp_v0_10;
    Gfx *temp_v0_11;
    Gfx *temp_v0_12;
    Gfx *temp_v0_13;
    Gfx *temp_v0_2;
    Gfx *temp_v0_3;
    Gfx *temp_v0_4;
    Gfx *temp_v0_5;
    Gfx *temp_v0_6;
    Gfx *temp_v0_7;
    Gfx *temp_v0_8;
    Gfx *temp_v0_9;
    Gfx *var_v0;
    s32 *var_a1_11;
    s32 *var_a1_12;
    s32 *var_a1_13;
    s32 *var_a1_14;
    s32 *var_a1_15;
    f32 temp_f20;
    f32 temp_f20_2;
    f32 var_f0;
    f32 var_f0_2;
    s32 temp_v0;
    s32 var_a0;
    s32 var_a0_2;
    s32 var_a0_3;
    s32 var_a0_4;
    s32 var_a0_5;
    s32 var_a0_6;
    s32 var_a0_7;
    s32 var_a0_8;
    s32 var_a1;
    s32 var_a1_10;
    s32 var_a1_2;
    s32 var_a1_3;
    s32 var_a1_4;
    s32 var_a1_5;
    s32 var_a1_6;
    s32 var_a1_7;
    s32 var_a1_8;
    s32 var_a1_9;

    gfxAppendFilledRect(&D_803276D4, D_auto_803275F8 & ((s32) ~D_auto_803275F8 >> 0x1F), 0x46, D_auto_803275F8 + 0x140, 0xAA, 0, 0, 0, 0xFF);
    temp_v0 = tableSelectMode(0U);
    temp_s0 = D_803276D4;
    D_803276D4 = temp_s0 + 3;
    (*(s32 *)((u8 *)(temp_s0) + 0x14)) = 0x40;
    D_803276D4 = temp_s0 + 11;
    temp_s0->words.w0 = 0xE7000000;
    temp_s0->words.w1 = 0;
    (*(s32 *)((u8 *)(temp_s0) + 8)) = 0xBA001402;
    (*(s32 *)((u8 *)(temp_s0) + 0xC)) = 0;
    (*(s32 *)((u8 *)(temp_s0) + 0x10)) = 0xBA000602;
    (*(s32 *)((u8 *)(temp_s0) + 0x18)) = 0xBA000402;
    (*(s32 *)((u8 *)(temp_s0) + 0x1C)) = 0x20;
    (*(s32 *)((u8 *)(temp_s0) + 0x20)) = 0xB900031D;
    (*(s32 *)((u8 *)(temp_s0) + 0x24)) = 0x0F0A4000;
    (*(s32 *)((u8 *)(temp_s0) + 0x28)) = 0xFCFFFFFF;
    (*(s32 *)((u8 *)(temp_s0) + 0x2C)) = 0xFFFCF279;
    (*(s32 *)((u8 *)(temp_s0) + 0x30)) = 0xBB000001;
    (*(s32 *)((u8 *)(temp_s0) + 0x34)) = 0x10001000;
    (*(s32 *)((u8 *)(temp_s0) + 0x38)) = 0xBA001301;
    (*(s32 *)((u8 *)(temp_s0) + 0x3C)) = 0;
    (*(s32 *)((u8 *)(temp_s0) + 0x40)) = 0xBA001001;
    (*(s32 *)((u8 *)(temp_s0) + 0x44)) = 0;
    (*(s32 *)((u8 *)(temp_s0) + 0x48)) = 0xBA001102;
    (*(s32 *)((u8 *)(temp_s0) + 0x4C)) = 0;
    (*(s32 *)((u8 *)(temp_s0) + 0x50)) = 0xBA000E02;
    (*(s32 *)((u8 *)(temp_s0) + 0x54)) = 0x8000;
    sp44 = temp_v0;
    if (D_auto_80327674 != 0) {
        (*(s32 *)((u8 *)(temp_s0) + 0x58)) = 0xFD100000;
        (*(s32 *)((u8 *)(temp_s0) + 0x60)) = 0xE8000000;
        (*(s32 *)((u8 *)(temp_s0) + 0x6C)) = 0x07000000;
        (*(s32 *)((u8 *)(temp_s0) + 0x70)) = 0xE6000000;
        (*(s32 *)((u8 *)(temp_s0) + 0x7C)) = 0x073FC000;
        (*(s32 *)((u8 *)(temp_s0) + 0x78)) = 0xF0000000;
        D_803276D4 = temp_s0 + 16;
        (*(s32 *)((u8 *)(temp_s0) + 0x64)) = 0;
        (*(s32 *)((u8 *)(temp_s0) + 0x68)) = 0xF5000100;
        (*(s32 *)((u8 *)(temp_s0) + 0x74)) = 0;
        (*(s32 *)((u8 *)(temp_s0) + 0x80)) = 0xE7000000;
        (*(s32 *)((u8 *)(temp_s0) + 0x84)) = 0;
        D_803276D4 = temp_s0 + 17;
        (*(u8 **)((u8 *)(temp_s0) + 0x5C)) = &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x38))];
        gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x38))] + 0x200, 2, 1, 0x140, 0x46, 0x20, 0x20, 0, 0, 0x140, 0x46, 0, 0, D_800738A8, D_800738A8);
    }
    temp_v0_2 = D_803276D4;
    temp_f20 = D_auto_800738AC;
    sp4C = 0xF5000100;
    temp_v0_2->words.w0 = 0xB900031D;
    temp_v0_2->words.w1 = 0x504240;
    (*(s32 *)((u8 *)(temp_v0_2) + 8)) = 0xFD100000;
    (*(s32 *)((u8 *)(temp_v0_2) + 0x10)) = 0xE8000000;
    (*(s32 *)((u8 *)(temp_v0_2) + 0x14)) = 0;
    (*(s32 *)((u8 *)(temp_v0_2) + 0x24)) = 0;
    (*(s32 *)((u8 *)(temp_v0_2) + 0x2C)) = 0x073FC000;
    (*(s32 *)((u8 *)(temp_v0_2) + 0x34)) = 0;
    (*(s32 *)((u8 *)(temp_v0_2) + 0x18)) = 0xF5000100;
    (*(u8 **)((u8 *)(temp_v0_2) + 0x1C)) = (u8 *)0x07000000;
    (*(s32 *)((u8 *)(temp_v0_2) + 0x20)) = 0xE6000000;
    (*(s32 *)((u8 *)(temp_v0_2) + 0x28)) = 0xF0000000;
    (*(s32 *)((u8 *)(temp_v0_2) + 0x30)) = 0xE7000000;
    (*(u8 **)((u8 *)(temp_v0_2) + 0xC)) = &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x40))];
    D_803276D4 = temp_v0_2 + 7;
    gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x40))] + 0x200, 2, 1, 0x140, 0xB7, 0x20, 0x20, D_auto_803275F8, 0x39, 0x140, 0xB7, 0, 0, temp_f20, temp_f20);
    tableSelectMode((u32) sp44);
    temp_v0_3 = D_803276D4;
    temp_v0_3->words.w0 = 0xFD100000;
    (*(s32 *)((u8 *)(temp_v0_3) + 8)) = 0xE8000000;
    (*(u8 **)((u8 *)(temp_v0_3) + 0xC)) = NULL;
    (*(u8 **)((u8 *)(temp_v0_3) + 0x1C)) = NULL;
    (*(s32 *)((u8 *)(temp_v0_3) + 0x24)) = 0x073FC000;
    (*(s32 *)((u8 *)(temp_v0_3) + 0x2C)) = 0;
    (*(s32 *)((u8 *)(temp_v0_3) + 0x10)) = 0xF5000100;
    (*(s32 *)((u8 *)(temp_v0_3) + 0x14)) = 0x07000000;
    (*(s32 *)((u8 *)(temp_v0_3) + 0x18)) = 0xE6000000;
    (*(s32 *)((u8 *)(temp_v0_3) + 0x20)) = 0xF0000000;
    (*(s32 *)((u8 *)(temp_v0_3) + 0x28)) = 0xE7000000;
    temp_v0_3->words.w1 = (u32) &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0xC))];
    D_803276D4 = temp_v0_3 + 6;
    gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0xC))] + 0x200, 2, 1, 0x71, 0x1E, 0x20, 0x20, D_auto_803275F8 + 0x69, 0x16, 0x71, 0x1E, 0, 0, temp_f20, temp_f20);
    temp_v0_4 = D_803276D4;
    temp_v0_4->words.w0 = 0xFD100000;
    (*(s32 *)((u8 *)(temp_v0_4) + 8)) = 0xE8000000;
    (*(u8 **)((u8 *)(temp_v0_4) + 0xC)) = NULL;
    (*(u8 **)((u8 *)(temp_v0_4) + 0x1C)) = NULL;
    (*(s32 *)((u8 *)(temp_v0_4) + 0x24)) = 0x073FC000;
    (*(s32 *)((u8 *)(temp_v0_4) + 0x2C)) = 0;
    (*(s32 *)((u8 *)(temp_v0_4) + 0x10)) = 0xF5000100;
    (*(s32 *)((u8 *)(temp_v0_4) + 0x14)) = 0x07000000;
    (*(s32 *)((u8 *)(temp_v0_4) + 0x18)) = 0xE6000000;
    (*(s32 *)((u8 *)(temp_v0_4) + 0x20)) = 0xF0000000;
    (*(s32 *)((u8 *)(temp_v0_4) + 0x28)) = 0xE7000000;
    temp_v0_4->words.w1 = (u32) &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x10))];
    D_803276D4 = temp_v0_4 + 6;
    gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x10))] + 0x200, 2, 1, 0x6D, 9, 0x20, 0x20, D_auto_803275F8 + 0x33, 0x56, 0x6D, 9, 0, 0, temp_f20, temp_f20);
    temp_v0_5 = D_803276D4;
    temp_v0_5->words.w0 = 0xFD100000;
    (*(s32 *)((u8 *)(temp_v0_5) + 8)) = 0xE8000000;
    (*(u8 **)((u8 *)(temp_v0_5) + 0xC)) = NULL;
    (*(s32 *)((u8 *)(temp_v0_5) + 0x10)) = 0xF5000100;
    (*(s32 *)((u8 *)(temp_v0_5) + 0x14)) = 0x07000000;
    (*(s32 *)((u8 *)(temp_v0_5) + 0x18)) = 0xE6000000;
    (*(s32 *)((u8 *)(temp_v0_5) + 0x20)) = 0xF0000000;
    (*(u8 **)((u8 *)(temp_v0_5) + 0x1C)) = NULL;
    (*(s32 *)((u8 *)(temp_v0_5) + 0x24)) = 0x073FC000;
    (*(s32 *)((u8 *)(temp_v0_5) + 0x28)) = 0xE7000000;
    (*(s32 *)((u8 *)(temp_v0_5) + 0x2C)) = 0;
    temp_v0_5->words.w1 = (u32) &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x14))];
    D_803276D4 = temp_v0_5 + 6;
    gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x14))] + 0x200, 2, 1, 0x6D, 9, 0x20, 0x20, D_auto_803275F8 + 0x33, 0x67, 0x6D, 9, 0, 0, temp_f20, temp_f20);
    gfxSetTextRenderState((Unknown800AB128 **) &D_803276D4);
    tableSelectIndex(2);
    var_a0 = 0x96;
    if (D_80134E60 == 0) {
        var_a0 = 0xFF;
        var_a1 = 0x50;
    } else {
        var_a1 = 0xA;
    }
    textSetColor(var_a0, var_a1, 0, 0xFF);
    textDrawStringRightAligned(&D_803276D4, &D_800737C0, D_auto_803275F8 + 0x122, 0x56);
    var_a0_2 = 0x96;
    if (D_80134E60 == 1) {
        var_a0_2 = 0xFF;
        var_a1_2 = 0x50;
    } else {
        var_a1_2 = 0xA;
    }
    textSetColor(var_a0_2, var_a1_2, 0, 0xFF);
    textDrawStringRightAligned(&D_803276D4, &D_800737CC, D_auto_803275F8 + 0x122, 0x67);
    var_a0_3 = 0x96;
    if (D_80134E60 == 2) {
        var_a0_3 = 0xFF;
        var_a1_3 = 0x50;
    } else {
        var_a1_3 = 0xA;
    }
    textSetColor(var_a0_3, var_a1_3, 0, 0xFF);
    textDrawStringRightAligned(&D_803276D4, &D_800737DC, D_auto_803275F8 + 0x122, 0x78);
    var_a0_4 = 0x96;
    if (D_80134E60 == 3) {
        var_a0_4 = 0xFF;
        var_a1_4 = 0x50;
    } else {
        var_a1_4 = 0xA;
    }
    textSetColor(var_a0_4, var_a1_4, 0, 0xFF);
    textDrawStringRightAligned(&D_803276D4, &D_800737E8, D_auto_803275F8 + 0x122, 0x89);
    var_a0_5 = 0x96;
    if (D_80134E60 == 4) {
        var_a0_5 = 0xFF;
        var_a1_5 = 0x50;
    } else {
        var_a1_5 = 0xA;
    }
    textSetColor(var_a0_5, var_a1_5, 0, 0xFF);
    textDrawStringRightAligned(&D_803276D4, &D_800737F4, D_auto_803275F8 + 0x122, 0x9A);
    var_a0_6 = 0x96;
    if (D_80134E60 == 5) {
        var_a0_6 = 0xFF;
        var_a1_6 = 0x50;
    } else {
        var_a1_6 = 0xA;
    }
    textSetColor(var_a0_6, var_a1_6, 0, 0xFF);
    textDrawStringRightAligned(&D_803276D4, &D_80073804, D_auto_803275F8 + 0x122, 0xAB);
    var_a0_7 = 0x96;
    if (D_80134E60 == 6) {
        var_a0_7 = 0xFF;
        var_a1_7 = 0x50;
    } else {
        var_a1_7 = 0xA;
    }
    textSetColor(var_a0_7, var_a1_7, 0, 0xFF);
    textDrawStringRightAligned(&D_803276D4, &D_80073814, D_auto_803275F8 + 0x122, 0xBC);
    var_a0_8 = 0x96;
    if (D_80134E60 == 7) {
        var_a0_8 = 0xFF;
        var_a1_8 = 0x50;
    } else {
        var_a1_8 = 0xA;
    }
    textSetColor(var_a0_8, var_a1_8, 0, 0xFF);
    textDrawStringRightAligned(&D_803276D4, &D_80073824, D_auto_803275F8 + 0x122, 0xCD);
    temp_t0 = D_803276D4;
    D_803276D4 = temp_t0 + 2;
    temp_t0->words.w0 = 0xFCFFFFFF;
    temp_t0->words.w1 = 0xFFFCF279;
    (*(s32 *)((u8 *)(temp_t0) + 8)) = 0xBA000E02;
    (*(s32 *)((u8 *)(temp_t0) + 0xC)) = 0x8000;
    if (D_80134E60 == 0) {
        var_f0 = D_auto_800738B0;
        (*(s32 *)((u8 *)(temp_t0) + 0x10)) = 0xFD100000;
        (*(s32 *)((u8 *)(temp_t0) + 0x18)) = 0xE8000000;
        (*(s32 *)((u8 *)(temp_t0) + 0x24)) = 0x07000000;
        (*(s32 *)((u8 *)(temp_t0) + 0x28)) = 0xE6000000;
        (*(s32 *)((u8 *)(temp_t0) + 0x30)) = 0xF0000000;
        (*(s32 *)((u8 *)(temp_t0) + 0x34)) = 0x073FC000;
        (*(s32 *)((u8 *)(temp_t0) + 0x38)) = 0xE7000000;
        D_803276D4 = temp_t0 + 8;
        (*(s32 *)((u8 *)(temp_t0) + 0x1C)) = 0;
        (*(s32 *)((u8 *)(temp_t0) + 0x20)) = 0xF5000100;
        (*(s32 *)((u8 *)(temp_t0) + 0x2C)) = 0;
        (*(s32 *)((u8 *)(temp_t0) + 0x3C)) = 0;
        (*(u8 **)((u8 *)(temp_t0) + 0x14)) = &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 8))];
        var_a1_9 = (*(s32 *)((u8 *)(D_803275F4) + 8));
    } else {
        var_f0 = D_auto_800738B4;
        (*(s32 *)((u8 *)(temp_t0) + 0x10)) = 0xFD100000;
        (*(s32 *)((u8 *)(temp_t0) + 0x18)) = 0xE8000000;
        (*(s32 *)((u8 *)(temp_t0) + 0x24)) = 0x07000000;
        (*(s32 *)((u8 *)(temp_t0) + 0x28)) = 0xE6000000;
        (*(s32 *)((u8 *)(temp_t0) + 0x30)) = 0xF0000000;
        (*(s32 *)((u8 *)(temp_t0) + 0x34)) = 0x073FC000;
        (*(s32 *)((u8 *)(temp_t0) + 0x38)) = 0xE7000000;
        D_803276D4 = temp_t0 + 8;
        (*(s32 *)((u8 *)(temp_t0) + 0x1C)) = 0;
        (*(s32 *)((u8 *)(temp_t0) + 0x20)) = 0xF5000100;
        (*(s32 *)((u8 *)(temp_t0) + 0x2C)) = 0;
        (*(s32 *)((u8 *)(temp_t0) + 0x3C)) = 0;
        (*(u8 **)((u8 *)(temp_t0) + 0x14)) = &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 4))];
        var_a1_9 = (*(s32 *)((u8 *)(D_803275F4) + 4));
    }
    gfxDrawTextureTileScaled(&D_803276D4, var_a1_9 + D_803275F4 + 0x200, 2, 1, 8, 0xD, 0x20, 0x20, (D_80125790 * 0xD) + (D_auto_803275F8 + 0x36), 0x55, 8, 0xD, 0, 0, var_f0, var_f0);
    if (D_80134E60 == 1) {
        var_v0 = D_803276D4;
        var_f0_2 = D_auto_800738B8;
        var_v0->words.w0 = 0xFD100000;
        (*(s32 *)((u8 *)(var_v0) + 8)) = 0xE8000000;
        (*(s32 *)((u8 *)(var_v0) + 0x14)) = 0x07000000;
        (*(s32 *)((u8 *)(var_v0) + 0x18)) = 0xE6000000;
        (*(s32 *)((u8 *)(var_v0) + 0x20)) = 0xF0000000;
        (*(s32 *)((u8 *)(var_v0) + 0x10)) = 0xF5000100;
        (*(s32 *)((u8 *)(var_v0) + 0x28)) = 0xE7000000;
        D_803276D4 = var_v0 + 4;
        (*(s32 *)((u8 *)(var_v0) + 0x24)) = 0x073FC000;
        (*(u8 **)((u8 *)(var_v0) + 0xC)) = NULL;
        (*(u8 **)((u8 *)(var_v0) + 0x1C)) = NULL;
        (*(s32 *)((u8 *)(var_v0) + 0x2C)) = 0;
        D_803276D4 = var_v0 + 5;
        var_v0->words.w1 = (u32) &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 8))];
        var_a1_10 = (*(s32 *)((u8 *)(D_803275F4) + 8));
    } else {
        var_v0 = D_803276D4;
        var_f0_2 = D_auto_800738BC;
        var_v0->words.w0 = 0xFD100000;
        (*(s32 *)((u8 *)(var_v0) + 8)) = 0xE8000000;
        (*(s32 *)((u8 *)(var_v0) + 0x14)) = 0x07000000;
        (*(s32 *)((u8 *)(var_v0) + 0x18)) = 0xE6000000;
        (*(s32 *)((u8 *)(var_v0) + 0x20)) = 0xF0000000;
        (*(s32 *)((u8 *)(var_v0) + 0x10)) = 0xF5000100;
        (*(s32 *)((u8 *)(var_v0) + 0x28)) = 0xE7000000;
        D_803276D4 = var_v0 + 4;
        (*(s32 *)((u8 *)(var_v0) + 0x24)) = 0x073FC000;
        (*(u8 **)((u8 *)(var_v0) + 0xC)) = NULL;
        (*(u8 **)((u8 *)(var_v0) + 0x1C)) = NULL;
        (*(s32 *)((u8 *)(var_v0) + 0x2C)) = 0;
        D_803276D4 = var_v0 + 5;
        var_v0->words.w1 = (u32) &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 4))];
        var_a1_10 = (*(s32 *)((u8 *)(D_803275F4) + 4));
    }
    D_803276D4 = var_v0 + 6;
    gfxDrawTextureTileScaled(&D_803276D4, var_a1_10 + D_803275F4 + 0x200, 2, 1, 8, 0xD, 0x20, 0x20, (D_80125794 * 0xD) + (D_auto_803275F8 + 0x36), 0x66, 8, 0xD, 0, 0, var_f0_2, var_f0_2);
    gfxSetTextRenderState((Unknown800AB128 **) &D_803276D4);
    textSetColor(0xFF, 0xAA, 0, 0xFF);
    switch (D_80134E64) {
    case 0:
        var_a1_11 = &D_80073838;
block_43:
        textDrawStringRightAligned(&D_803276D4, var_a1_11, D_auto_803275F8 + 0x82, 0x78);
        break;
    case 1:
        var_a1_11 = &D_80073840;
        goto block_43;
    case 2:
        var_a1_11 = &D_80073848;
        goto block_43;
    }
    if (D_80134E65 != 0) {
        var_a1_12 = &D_80073850;
    } else {
        var_a1_12 = &D_80073854;
    }
    textDrawStringRightAligned(&D_803276D4, var_a1_12, D_auto_803275F8 + 0x82, 0x89);
    if (D_80134E66 != 0) {
        var_a1_13 = &D_80073850;
    } else {
        var_a1_13 = &D_80073854;
    }
    textDrawStringRightAligned(&D_803276D4, var_a1_13, D_auto_803275F8 + 0x82, 0x9A);
    if (D_80134E67 != 0) {
        var_a1_14 = &D_80073850;
    } else {
        var_a1_14 = &D_80073854;
    }
    textDrawStringRightAligned(&D_803276D4, var_a1_14, D_auto_803275F8 + 0x82, 0xAB);
    if (D_80134E69 != 0) {
        var_a1_15 = &D_80073850;
    } else {
        var_a1_15 = &D_80073854;
    }
    textDrawStringRightAligned(&D_803276D4, var_a1_15, D_auto_803275F8 + 0x82, 0xBC);
    textSetColor(0xC8, 0xC8, 0xC8, 0xFF);
    tableSelectIndex(3);
    textSetPosition(D_auto_803275F8 + 0x31, 0xCE);
    textDrawString((s32 *) &D_803276D4, &D_auto_80073858);
    sp44 = tableSelectMode(0U);
    if (D_80327614 != 0) {
        gfxAppendFilledRect(&D_803276D4, 0x3E, 0x4C, 0xC3, 0x66, 0, 0, 0, 0xC8);
        temp_v0_6 = D_803276D4;
        temp_f20_2 = D_auto_800738C0;
        (*(s32 *)((u8 *)(temp_v0_6) + 8)) = 0xBA000E02;
        temp_v0_6->words.w0 = 0xFCFFFFFF;
        temp_v0_6->words.w1 = 0xFFFCF279;
        (*(u8 **)((u8 *)(temp_v0_6) + 0xC)) = (u8 *)0x8000;
        (*(s32 *)((u8 *)(temp_v0_6) + 0x10)) = 0xB900031D;
        (*(s32 *)((u8 *)(temp_v0_6) + 0x14)) = 0x504240;
        (*(s32 *)((u8 *)(temp_v0_6) + 0x18)) = 0xFD100000;
        (*(s32 *)((u8 *)(temp_v0_6) + 0x20)) = 0xE8000000;
        (*(s32 *)((u8 *)(temp_v0_6) + 0x2C)) = 0x07000000;
        (*(s32 *)((u8 *)(temp_v0_6) + 0x30)) = 0xE6000000;
        (*(s32 *)((u8 *)(temp_v0_6) + 0x38)) = 0xF0000000;
        (*(s32 *)((u8 *)(temp_v0_6) + 0x24)) = 0;
        (*(s32 *)((u8 *)(temp_v0_6) + 0x28)) = 0xF5000100;
        (*(s32 *)((u8 *)(temp_v0_6) + 0x34)) = 0;
        (*(s32 *)((u8 *)(temp_v0_6) + 0x3C)) = 0x073FC000;
        (*(s32 *)((u8 *)(temp_v0_6) + 0x40)) = 0xE7000000;
        (*(s32 *)((u8 *)(temp_v0_6) + 0x44)) = 0;
        (*(u8 **)((u8 *)(temp_v0_6) + 0x1C)) = &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x34))];
        D_803276D4 = temp_v0_6 + 9;
        gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x34))] + 0x200, 2, 1, 9, 9, 0x20, 0x20, 0x47, 0x56, 9, 9, 0, 0, temp_f20_2, temp_f20_2);
        temp_v0_7 = D_803276D4;
        temp_v0_7->words.w0 = 0xFD100000;
        (*(s32 *)((u8 *)(temp_v0_7) + 8)) = 0xE8000000;
        (*(s32 *)((u8 *)(temp_v0_7) + 0x14)) = 0x07000000;
        (*(s32 *)((u8 *)(temp_v0_7) + 0x18)) = 0xE6000000;
        (*(s32 *)((u8 *)(temp_v0_7) + 0x20)) = 0xF0000000;
        (*(u8 **)((u8 *)(temp_v0_7) + 0xC)) = NULL;
        (*(s32 *)((u8 *)(temp_v0_7) + 0x10)) = 0xF5000100;
        (*(u8 **)((u8 *)(temp_v0_7) + 0x1C)) = NULL;
        (*(s32 *)((u8 *)(temp_v0_7) + 0x24)) = 0x073FC000;
        (*(s32 *)((u8 *)(temp_v0_7) + 0x28)) = 0xE7000000;
        (*(s32 *)((u8 *)(temp_v0_7) + 0x2C)) = 0;
        temp_v0_7->words.w1 = (u32) &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 8))];
        D_803276D4 = temp_v0_7 + 6;
        gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 8))] + 0x200, 2, 1, 9, 9, 0x20, 0x20, 0x54, 0x56, 9, 9, 0, 0, temp_f20_2, temp_f20_2);
        temp_v0_8 = D_803276D4;
        temp_v0_8->words.w0 = 0xFD100000;
        (*(s32 *)((u8 *)(temp_v0_8) + 8)) = 0xE8000000;
        (*(s32 *)((u8 *)(temp_v0_8) + 0x14)) = 0x07000000;
        (*(s32 *)((u8 *)(temp_v0_8) + 0x18)) = 0xE6000000;
        (*(s32 *)((u8 *)(temp_v0_8) + 0x20)) = 0xF0000000;
        (*(u8 **)((u8 *)(temp_v0_8) + 0xC)) = NULL;
        (*(s32 *)((u8 *)(temp_v0_8) + 0x10)) = 0xF5000100;
        (*(u8 **)((u8 *)(temp_v0_8) + 0x1C)) = NULL;
        (*(s32 *)((u8 *)(temp_v0_8) + 0x24)) = 0x073FC000;
        (*(s32 *)((u8 *)(temp_v0_8) + 0x28)) = 0xE7000000;
        (*(s32 *)((u8 *)(temp_v0_8) + 0x2C)) = 0;
        temp_v0_8->words.w1 = (u32) &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x1C))];
        D_803276D4 = temp_v0_8 + 6;
        gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x1C))] + 0x200, 2, 1, 9, 9, 0x20, 0x20, 0x47, 0x65, 9, 9, 0, 0, temp_f20_2, temp_f20_2);
        temp_v0_9 = D_803276D4;
        temp_v0_9->words.w0 = 0xFD100000;
        (*(s32 *)((u8 *)(temp_v0_9) + 8)) = 0xE8000000;
        (*(s32 *)((u8 *)(temp_v0_9) + 0x14)) = 0x07000000;
        (*(s32 *)((u8 *)(temp_v0_9) + 0x18)) = 0xE6000000;
        (*(s32 *)((u8 *)(temp_v0_9) + 0x20)) = 0xF0000000;
        (*(u8 **)((u8 *)(temp_v0_9) + 0xC)) = NULL;
        (*(s32 *)((u8 *)(temp_v0_9) + 0x10)) = 0xF5000100;
        (*(u8 **)((u8 *)(temp_v0_9) + 0x1C)) = NULL;
        (*(s32 *)((u8 *)(temp_v0_9) + 0x24)) = 0x073FC000;
        (*(s32 *)((u8 *)(temp_v0_9) + 0x28)) = 0xE7000000;
        (*(s32 *)((u8 *)(temp_v0_9) + 0x2C)) = 0;
        temp_v0_9->words.w1 = (u32) &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x24))];
        D_803276D4 = temp_v0_9 + 6;
        gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x24))] + 0x200, 2, 1, 9, 9, 0x20, 0x20, 0x54, 0x65, 9, 9, 0, 0, temp_f20_2, temp_f20_2);
        temp_v0_10 = D_803276D4;
        temp_v0_10->words.w0 = 0xFD100000;
        (*(s32 *)((u8 *)(temp_v0_10) + 8)) = 0xE8000000;
        (*(s32 *)((u8 *)(temp_v0_10) + 0x14)) = 0x07000000;
        (*(s32 *)((u8 *)(temp_v0_10) + 0x18)) = 0xE6000000;
        (*(s32 *)((u8 *)(temp_v0_10) + 0x20)) = 0xF0000000;
        (*(u8 **)((u8 *)(temp_v0_10) + 0xC)) = NULL;
        (*(s32 *)((u8 *)(temp_v0_10) + 0x10)) = 0xF5000100;
        (*(u8 **)((u8 *)(temp_v0_10) + 0x1C)) = NULL;
        (*(s32 *)((u8 *)(temp_v0_10) + 0x24)) = 0x073FC000;
        (*(s32 *)((u8 *)(temp_v0_10) + 0x28)) = 0xE7000000;
        (*(s32 *)((u8 *)(temp_v0_10) + 0x2C)) = 0;
        temp_v0_10->words.w1 = (u32) &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 4))];
        D_803276D4 = temp_v0_10 + 6;
        gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 4))] + 0x200, 2, 1, 9, 9, 0x20, 0x20, 0x54, 0x74, 9, 9, 0, 0, temp_f20_2, temp_f20_2);
        temp_v0_11 = D_803276D4;
        temp_v0_11->words.w0 = 0xFD100000;
        (*(s32 *)((u8 *)(temp_v0_11) + 8)) = 0xE8000000;
        (*(s32 *)((u8 *)(temp_v0_11) + 0x14)) = 0x07000000;
        (*(s32 *)((u8 *)(temp_v0_11) + 0x18)) = 0xE6000000;
        (*(s32 *)((u8 *)(temp_v0_11) + 0x20)) = 0xF0000000;
        (*(u8 **)((u8 *)(temp_v0_11) + 0xC)) = NULL;
        (*(s32 *)((u8 *)(temp_v0_11) + 0x10)) = 0xF5000100;
        (*(u8 **)((u8 *)(temp_v0_11) + 0x1C)) = NULL;
        (*(s32 *)((u8 *)(temp_v0_11) + 0x24)) = 0x073FC000;
        (*(s32 *)((u8 *)(temp_v0_11) + 0x28)) = 0xE7000000;
        (*(s32 *)((u8 *)(temp_v0_11) + 0x2C)) = 0;
        temp_v0_11->words.w1 = (u32) &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x2C))];
        D_803276D4 = temp_v0_11 + 6;
        gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x2C))] + 0x200, 2, 1, 9, 9, 0x20, 0x20, 0x54, 0x83, 9, 9, 0, 0, temp_f20_2, temp_f20_2);
        temp_v0_12 = D_803276D4;
        temp_v0_12->words.w0 = 0xFD100000;
        (*(s32 *)((u8 *)(temp_v0_12) + 8)) = 0xE8000000;
        (*(s32 *)((u8 *)(temp_v0_12) + 0x14)) = 0x07000000;
        (*(s32 *)((u8 *)(temp_v0_12) + 0x18)) = 0xE6000000;
        (*(s32 *)((u8 *)(temp_v0_12) + 0x20)) = 0xF0000000;
        (*(u8 **)((u8 *)(temp_v0_12) + 0xC)) = NULL;
        (*(s32 *)((u8 *)(temp_v0_12) + 0x10)) = 0xF5000100;
        (*(u8 **)((u8 *)(temp_v0_12) + 0x1C)) = NULL;
        (*(s32 *)((u8 *)(temp_v0_12) + 0x24)) = 0x073FC000;
        (*(s32 *)((u8 *)(temp_v0_12) + 0x28)) = 0xE7000000;
        (*(s32 *)((u8 *)(temp_v0_12) + 0x2C)) = 0;
        temp_v0_12->words.w1 = (u32) &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x30))];
        D_803276D4 = temp_v0_12 + 6;
        gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x30))] + 0x200, 2, 1, 9, 9, 0x20, 0x20, 0x54, 0xA1, 9, 9, 0, 0, temp_f20_2, temp_f20_2);
        gfxSetTextRenderState((Unknown800AB128 **) &D_803276D4);
        textSetColor(0xC8, 0xC8, 0x14, 0xA0);
        tableSelectIndex(3);
        textSetPosition(0x76, 0x56);
        textDrawString((s32 *) &D_803276D4, &D_80073860);
        textSetPosition(0x76, 0x65);
        textDrawString((s32 *) &D_803276D4, &D_80073874);
        textSetPosition(0x76, 0x74);
        textDrawString((s32 *) &D_803276D4, &D_80073884);
        textSetPosition(0x76, 0x83);
        textDrawString((s32 *) &D_803276D4, &D_auto_80073894);
        textSetPosition(0x76, 0xA1);
        textDrawString((s32 *) &D_803276D4, &D_8007389C);
    }
    temp_v0_13 = D_803276D4;
    (*(s32 *)((u8 *)(temp_v0_13) + 8)) = 0xBA000E02;
    (*(u8 **)((u8 *)(temp_v0_13) + 0xC)) = (u8 *)0x8000;
    temp_v0_13->words.w0 = 0xFCFFFFFF;
    temp_v0_13->words.w1 = 0xFFFCF279;
    (*(s32 *)((u8 *)(temp_v0_13) + 0x10)) = 0xB900031D;
    (*(s32 *)((u8 *)(temp_v0_13) + 0x14)) = 0x504240;
    (*(s32 *)((u8 *)(temp_v0_13) + 0x18)) = 0xFD100000;
    (*(s32 *)((u8 *)(temp_v0_13) + 0x20)) = 0xE8000000;
    (*(s32 *)((u8 *)(temp_v0_13) + 0x2C)) = 0x07000000;
    (*(s32 *)((u8 *)(temp_v0_13) + 0x30)) = 0xE6000000;
    (*(s32 *)((u8 *)(temp_v0_13) + 0x38)) = 0xF0000000;
    (*(s32 *)((u8 *)(temp_v0_13) + 0x40)) = 0xE7000000;
    D_803276D4 = temp_v0_13 + 7;
    (*(s32 *)((u8 *)(temp_v0_13) + 0x24)) = 0;
    (*(s32 *)((u8 *)(temp_v0_13) + 0x28)) = 0xF5000100;
    (*(s32 *)((u8 *)(temp_v0_13) + 0x34)) = 0;
    (*(s32 *)((u8 *)(temp_v0_13) + 0x3C)) = 0x073FC000;
    (*(s32 *)((u8 *)(temp_v0_13) + 0x44)) = 0;
    D_803276D4 = temp_v0_13 + 8;
    (*(u8 **)((u8 *)(temp_v0_13) + 0x1C)) = &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x30))];
    D_803276D4 = temp_v0_13 + 9;
    gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x30))] + 0x200, 2, 1, 9, 9, 0x20, 0x20, D_auto_803275F8 + 0x24, 0xCE, 9, 9, 0, 0, D_auto_800738C4, D_auto_800738C4);
    return tableSelectMode((u32) sp44);
}

s32 settingsScreenRun(void) {
    Gfx *temp_v1;
    Gfx *temp_v1_3;
    s32 temp_s1;
    s32 temp_v1_2;
    s32 temp_v1_4;
    s32 var_s0;
    u32 temp_s0;

    temp_s0 = &D_auto_B04B4B00 - &D_auto_B04B39B0;
    cartDmaRead(&D_auto_B04B39B0, D_803DA800, temp_s0);
    arithDecompressBlock(temp_s0, D_803DA800, 0x25800U, D_803275F4);
    fontInitTable(1U);
    do {
        flag802E17D0Set();
        flag802E17D0WaitClear();
        temp_s1 = menuHandleSettingsInput();
        frameInitTarget();
        D_803276D4 = D_803276D0 + (D_803276D8 * 0x11000);
        settingsScreenDraw(D_803276D8);
        temp_v1 = D_803276D4;
        D_803276D4 = temp_v1 + 8;
        temp_v1->words.w0 = 0xB8000000;
        temp_v1->words.w1 = 0;
        frameCallList0(D_803276D0 + (D_803276D8 * 0x11000));
        temp_v1_2 = D_803276D8 + 1;
        D_803276D8 = temp_v1_2 & -(temp_v1_2 < 3);
        audioSlotsEnableAll();
        frameSubmitFramebuffer();
    } while (!(temp_s1 & 0xFF));
    var_s0 = 0;
    do {
        var_s0 += 1;
        frameInitTarget();
        D_803276D4 = D_803276D0 + (D_803276D8 * 0x11000);
        settingsScreenDraw(D_803276D8);
        temp_v1_3 = D_803276D4;
        D_803276D4 = temp_v1_3 + 8;
        temp_v1_3->words.w0 = 0xB8000000;
        temp_v1_3->words.w1 = 0;
        frameCallList0(D_803276D0 + (D_803276D8 * 0x11000));
        temp_v1_4 = D_803276D8 + 1;
        D_803276D8 = temp_v1_4 & -(temp_v1_4 < 3);
        audioSlotsEnableAll();
        frameSubmitFramebuffer();
    } while (var_s0 < 3);
    return (-((temp_s1 & 0xFF) == 2) & 6) | 2;
}
#else
INCLUDE_ASM("span_1000", settingsScreenDraw);
INCLUDE_ASM("span_1000", settingsScreenRun);
#endif
