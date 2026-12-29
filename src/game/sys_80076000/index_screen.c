#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "game/saved_settings.h"
#include "sdk/format_calls.h"
#include "game/cart_boot.h"
#include "include_asm.h"

void screenLoadImage9(void) {
    s32 var_v1;
    u32 temp_s0;

    temp_s0 = &D_auto_B03EA970 - &D_auto_B03DFD10;
    cartDmaRead(&D_auto_B03DFD10, D_803DA800, temp_s0);
    arithDecompressBlock(temp_s0, D_803DA800, 0x25800U, D_803275F4);
    fontInitTable(1U);
    if (D_80134E5C == 0) {
        D_80328410 = 0x1C;
        return;
    }
    var_v1 = 8;
    if (D_80134E58 >= 3) {
        var_v1 = 6;
    }
    D_80328410 = var_v1;
}
#ifdef NON_MATCHING
#include "game/results_display.h"

s32 indexScreenDraw(s32 unused) {
    s32 sp44;
    s32 sp54;
    s32 sp5C;
    Gfx *temp_t1;
    Gfx *temp_v0;
    Gfx *temp_v0_10;
    Gfx *temp_v0_11;
    Gfx *temp_v0_12;
    Gfx *temp_v0_13;
    Gfx *temp_v0_14;
    Gfx *temp_v0_15;
    Gfx *temp_v0_16;
    Gfx *temp_v0_3;
    Gfx *temp_v0_4;
    Gfx *temp_v0_5;
    Gfx *temp_v0_6;
    Gfx *temp_v0_7;
    Gfx *temp_v0_8;
    Gfx *temp_v0_9;
    Gfx *temp_v1;
    Gfx *temp_v1_4;
    Gfx *temp_v1_5;
    f32 temp_f20;
    f32 temp_f20_2;
    f32 temp_f20_3;
    f32 temp_f20_4;
    s32 *temp_v1_2;
    s32 *var_s1;
    s32 temp_s6;
    s32 temp_v0_2;
    s32 temp_v1_3;
    s32 var_s0;
    s32 var_s0_2;
    s32 var_s0_3;
    s32 var_s2;
    s32 var_s2_2;
    s32 var_s2_3;
    s8 *var_a1;
    u32 var_a0;

    temp_v0 = D_803276D4;
    temp_f20 = D_80074188;
    var_s2 = 0;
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
    (*(s32 *)((u8 *)(temp_v0) + 0x5C)) = -1;
    (*(s32 *)((u8 *)(temp_v0) + 0x58)) = 0xFA000101;
    (*(s32 *)((u8 *)(temp_v0) + 0x60)) = 0xFD100000;
    D_803276D4 = temp_v0 + 18;
    (*(s32 *)((u8 *)(temp_v0) + 0x68)) = 0xE8000000;
    (*(s32 *)((u8 *)(temp_v0) + 0x74)) = 0x07000000;
    (*(s32 *)((u8 *)(temp_v0) + 0x78)) = 0xE6000000;
    (*(s32 *)((u8 *)(temp_v0) + 0x6C)) = 0;
    (*(s32 *)((u8 *)(temp_v0) + 0x70)) = 0xF5000100;
    (*(s32 *)((u8 *)(temp_v0) + 0x7C)) = 0;
    (*(s32 *)((u8 *)(temp_v0) + 0x80)) = 0xF0000000;
    (*(s32 *)((u8 *)(temp_v0) + 0x84)) = 0x073FC000;
    (*(s32 *)((u8 *)(temp_v0) + 0x88)) = 0xE7000000;
    (*(s32 *)((u8 *)(temp_v0) + 0x8C)) = 0;
    (*(u8 **)((u8 *)(temp_v0) + 0x64)) = &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x30))];
    var_s0 = 0;
    do {
loop_2:
        temp_v0_2 = var_s0 << 6;
        var_s0 += 1;
        gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x30))] + 0x200, 2, 1, 0x40, 0x40, 0x20, 0x20, temp_v0_2, var_s2 << 6, 0x40, 0x40, 0, 0, temp_f20, temp_f20);
        if (var_s0 < 6) {
            goto loop_2;
        }
        var_s2 += 1;
        var_s0 = 0;
    } while (var_s2 < 4);
    temp_v1 = D_803276D4;
    temp_f20_2 = D_auto_8007418C;
    temp_v1->words.w0 = 0xFD100000;
    (*(s32 *)((u8 *)(temp_v1) + 0x14)) = 0x07000000;
    (*(s32 *)((u8 *)(temp_v1) + 0x18)) = 0xE6000000;
    (*(s32 *)((u8 *)(temp_v1) + 0x20)) = 0xF0000000;
    (*(s32 *)((u8 *)(temp_v1) + 8)) = 0xE8000000;
    (*(u8 **)((u8 *)(temp_v1) + 0xC)) = NULL;
    (*(s32 *)((u8 *)(temp_v1) + 0x10)) = 0xF5000100;
    (*(u8 **)((u8 *)(temp_v1) + 0x1C)) = NULL;
    (*(s32 *)((u8 *)(temp_v1) + 0x24)) = 0x073FC000;
    (*(s32 *)((u8 *)(temp_v1) + 0x28)) = 0xE7000000;
    (*(s32 *)((u8 *)(temp_v1) + 0x2C)) = 0;
    temp_v1->words.w1 = (u32) &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x10))];
    D_803276D4 = temp_v1 + 6;
    gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x10))] + 0x200, 2, 1, 0x114, 8, 0x20, 0x20, 0x16, 0xE, 0x114, 8, 0, 0, temp_f20_2, temp_f20_2);
    temp_v0_3 = D_803276D4;
    temp_v0_3->words.w0 = 0xFD100000;
    (*(s32 *)((u8 *)(temp_v0_3) + 0x14)) = 0x07000000;
    (*(s32 *)((u8 *)(temp_v0_3) + 0x18)) = 0xE6000000;
    (*(s32 *)((u8 *)(temp_v0_3) + 0x20)) = 0xF0000000;
    (*(s32 *)((u8 *)(temp_v0_3) + 8)) = 0xE8000000;
    (*(u8 **)((u8 *)(temp_v0_3) + 0xC)) = NULL;
    (*(s32 *)((u8 *)(temp_v0_3) + 0x10)) = 0xF5000100;
    (*(u8 **)((u8 *)(temp_v0_3) + 0x1C)) = NULL;
    (*(s32 *)((u8 *)(temp_v0_3) + 0x24)) = 0x073FC000;
    (*(s32 *)((u8 *)(temp_v0_3) + 0x28)) = 0xE7000000;
    (*(s32 *)((u8 *)(temp_v0_3) + 0x2C)) = 0;
    temp_v0_3->words.w1 = (u32) &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 4))];
    D_803276D4 = temp_v0_3 + 6;
    gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 4))] + 0x200, 2, 1, 0x114, 8, 0x20, 0x20, 0x16, 0x39, 0x114, 8, 0, 0, temp_f20_2, temp_f20_2);
    temp_v0_4 = D_803276D4;
    temp_v0_4->words.w0 = 0xFD100000;
    (*(s32 *)((u8 *)(temp_v0_4) + 0x14)) = 0x07000000;
    (*(s32 *)((u8 *)(temp_v0_4) + 0x18)) = 0xE6000000;
    (*(s32 *)((u8 *)(temp_v0_4) + 0x20)) = 0xF0000000;
    (*(s32 *)((u8 *)(temp_v0_4) + 8)) = 0xE8000000;
    (*(u8 **)((u8 *)(temp_v0_4) + 0xC)) = NULL;
    (*(s32 *)((u8 *)(temp_v0_4) + 0x10)) = 0xF5000100;
    (*(u8 **)((u8 *)(temp_v0_4) + 0x1C)) = NULL;
    (*(s32 *)((u8 *)(temp_v0_4) + 0x24)) = 0x073FC000;
    (*(s32 *)((u8 *)(temp_v0_4) + 0x28)) = 0xE7000000;
    (*(s32 *)((u8 *)(temp_v0_4) + 0x2C)) = 0;
    temp_v0_4->words.w1 = (u32) &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 4))];
    D_803276D4 = temp_v0_4 + 6;
    gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 4))] + 0x200, 2, 1, 0x114, 8, 0x20, 0x20, 0x16, 0xD9, 0x114, 8, 0, 0, temp_f20_2, temp_f20_2);
    temp_v0_5 = D_803276D4;
    temp_v0_5->words.w0 = 0xFD100000;
    (*(s32 *)((u8 *)(temp_v0_5) + 0x14)) = 0x07000000;
    (*(s32 *)((u8 *)(temp_v0_5) + 0x18)) = 0xE6000000;
    (*(s32 *)((u8 *)(temp_v0_5) + 0x20)) = 0xF0000000;
    (*(s32 *)((u8 *)(temp_v0_5) + 8)) = 0xE8000000;
    (*(u8 **)((u8 *)(temp_v0_5) + 0xC)) = NULL;
    (*(s32 *)((u8 *)(temp_v0_5) + 0x10)) = 0xF5000100;
    (*(u8 **)((u8 *)(temp_v0_5) + 0x1C)) = NULL;
    (*(s32 *)((u8 *)(temp_v0_5) + 0x24)) = 0x073FC000;
    (*(s32 *)((u8 *)(temp_v0_5) + 0x28)) = 0xE7000000;
    (*(s32 *)((u8 *)(temp_v0_5) + 0x2C)) = 0;
    temp_v0_5->words.w1 = (u32) &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 8))];
    D_803276D4 = temp_v0_5 + 6;
    gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 8))] + 0x200, 2, 1, 8, 0xC3, 0x20, 0x20, 0x16, 0x16, 8, 0xC3, 0, 0, temp_f20_2, temp_f20_2);
    temp_v0_6 = D_803276D4;
    temp_v0_6->words.w0 = 0xFD100000;
    (*(s32 *)((u8 *)(temp_v0_6) + 0x14)) = 0x07000000;
    (*(s32 *)((u8 *)(temp_v0_6) + 0x18)) = 0xE6000000;
    (*(s32 *)((u8 *)(temp_v0_6) + 0x20)) = 0xF0000000;
    (*(s32 *)((u8 *)(temp_v0_6) + 8)) = 0xE8000000;
    (*(u8 **)((u8 *)(temp_v0_6) + 0xC)) = NULL;
    (*(s32 *)((u8 *)(temp_v0_6) + 0x10)) = 0xF5000100;
    (*(u8 **)((u8 *)(temp_v0_6) + 0x1C)) = NULL;
    (*(s32 *)((u8 *)(temp_v0_6) + 0x24)) = 0x073FC000;
    (*(s32 *)((u8 *)(temp_v0_6) + 0x28)) = 0xE7000000;
    (*(s32 *)((u8 *)(temp_v0_6) + 0x2C)) = 0;
    temp_v0_6->words.w1 = (u32) &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0xC))];
    D_803276D4 = temp_v0_6 + 6;
    gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0xC))] + 0x200, 2, 1, 8, 0xC3, 0x20, 0x20, 0x122, 0x16, 8, 0xC3, 0, 0, temp_f20_2, temp_f20_2);
    temp_v0_7 = D_803276D4;
    temp_v0_7->words.w0 = 0xB900031D;
    temp_v0_7->words.w1 = 0x504240;
    (*(s32 *)((u8 *)(temp_v0_7) + 8)) = 0xFD100000;
    temp_v0_7[3].words.w1 = 0x07000000;
    (*(s32 *)((u8 *)(temp_v0_7) + 0x20)) = 0xE6000000;
    (*(s32 *)((u8 *)(temp_v0_7) + 0x28)) = 0xF0000000;
    (*(s32 *)((u8 *)(temp_v0_7) + 0x10)) = 0xE8000000;
    (*(s32 *)((u8 *)(temp_v0_7) + 0x14)) = 0;
    (*(s32 *)((u8 *)(temp_v0_7) + 0x18)) = 0xF5000100;
    (*(s32 *)((u8 *)(temp_v0_7) + 0x24)) = 0;
    (*(s32 *)((u8 *)(temp_v0_7) + 0x2C)) = 0x073FC000;
    (*(s32 *)((u8 *)(temp_v0_7) + 0x30)) = 0xE7000000;
    (*(s32 *)((u8 *)(temp_v0_7) + 0x34)) = 0;
    (*(u8 **)((u8 *)(temp_v0_7) + 0xC)) = &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x38))];
    D_803276D4 = temp_v0_7 + 7;
    gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x38))] + 0x200, 2, 1, 0xD1, 0x7F, 0x20, 0x20, 0x2A, 0x4E, 0xD1, 0x7F, 0, 0, temp_f20_2, temp_f20_2);
    temp_v0_8 = D_803276D4;
    temp_v0_8->words.w0 = 0xFD100000;
    (*(s32 *)((u8 *)(temp_v0_8) + 0x14)) = 0x07000000;
    (*(s32 *)((u8 *)(temp_v0_8) + 0x18)) = 0xE6000000;
    (*(s32 *)((u8 *)(temp_v0_8) + 0x20)) = 0xF0000000;
    (*(s32 *)((u8 *)(temp_v0_8) + 8)) = 0xE8000000;
    (*(u8 **)((u8 *)(temp_v0_8) + 0xC)) = NULL;
    (*(s32 *)((u8 *)(temp_v0_8) + 0x10)) = 0xF5000100;
    (*(u8 **)((u8 *)(temp_v0_8) + 0x1C)) = NULL;
    (*(s32 *)((u8 *)(temp_v0_8) + 0x24)) = 0x073FC000;
    (*(s32 *)((u8 *)(temp_v0_8) + 0x28)) = 0xE7000000;
    (*(s32 *)((u8 *)(temp_v0_8) + 0x2C)) = 0;
    temp_v0_8->words.w1 = (u32) &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x34))];
    D_803276D4 = temp_v0_8 + 6;
    gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x34))] + 0x200, 2, 1, 0x100, 0x19, 0x20, 0x20, 0x1F, 0x19, 0x100, 0x19, 0, 0, temp_f20_2, temp_f20_2);
    temp_t1 = D_803276D4;
    var_s1 = &D_auto_80135570;
    temp_t1->words.w0 = 0xFC119623;
    temp_t1->words.w1 = 0xFF2FFFFF;
    temp_s6 = (&D_auto_80135570)[D_8013566C];
    D_803276D4 = temp_t1 + 1;
    if (temp_s6 != -1) {
        (*(s32 *)((u8 *)(temp_t1) + 8)) = 0xFA000101;
        (*(s32 *)((u8 *)(temp_t1) + 0xC)) = -1;
        temp_v1_2 = (temp_s6 * 4) + &D_auto_8013555C;
        (*(s32 *)((u8 *)(temp_t1) + 0x10)) = 0xFD100000;
        (*(s32 *)((u8 *)(temp_t1) + 0x24)) = 0x07000000;
        (*(s32 *)((u8 *)(temp_t1) + 0x28)) = 0xE6000000;
        (*(s32 *)((u8 *)(temp_t1) + 0x30)) = 0xF0000000;
        (*(s32 *)((u8 *)(temp_t1) + 0x18)) = 0xE8000000;
        (*(s32 *)((u8 *)(temp_t1) + 0x1C)) = 0;
        (*(s32 *)((u8 *)(temp_t1) + 0x20)) = 0xF5000100;
        (*(s32 *)((u8 *)(temp_t1) + 0x2C)) = 0;
        (*(s32 *)((u8 *)(temp_t1) + 0x34)) = 0x073FC000;
        (*(s32 *)((u8 *)(temp_t1) + 0x38)) = 0xE7000000;
        (*(s32 *)((u8 *)(temp_t1) + 0x3C)) = 0;
        (*(u8 **)((u8 *)(temp_t1) + 0x14)) = &D_803275F4[*((*temp_v1_2 * 4) + D_803275F4)];
        D_803276D4 = temp_t1 + 8;
        gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[*((*temp_v1_2 * 4) + D_803275F4)] + 0x200, 2, 1, 0x40, 0x40, 0x20, 0x20, 0xDF, 0x95, 0x40, 0x40, 0, 0, temp_f20_2, temp_f20_2);
        temp_v0_9 = D_803276D4;
        temp_v0_9->words.w0 = 0xFD100000;
        var_s2_2 = 0;
        D_803276D4 = temp_v0_9 + 3;
        (*(s32 *)((u8 *)(temp_v0_9) + 0x14)) = 0x07000000;
        D_803276D4 = temp_v0_9 + 4;
        (*(s32 *)((u8 *)(temp_v0_9) + 0x18)) = 0xE6000000;
        D_803276D4 = temp_v0_9 + 5;
        (*(s32 *)((u8 *)(temp_v0_9) + 0x20)) = 0xF0000000;
        (*(s32 *)((u8 *)(temp_v0_9) + 8)) = 0xE8000000;
        (*(s32 *)((u8 *)(temp_v0_9) + 0xC)) = 0;
        (*(s32 *)((u8 *)(temp_v0_9) + 0x10)) = 0xF5000100;
        (*(s32 *)((u8 *)(temp_v0_9) + 0x1C)) = 0;
        (*(s32 *)((u8 *)(temp_v0_9) + 0x24)) = 0x073FC000;
        D_803276D4 = temp_v0_9 + 6;
        (*(s32 *)((u8 *)(temp_v0_9) + 0x28)) = 0xE7000000;
        (*(s32 *)((u8 *)(temp_v0_9) + 0x2C)) = 0;
        temp_v0_9->words.w1 = (u32) &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x2C))];
        if (D_80328410 > 0) {
            var_s0_2 = 0;
            do {
                if (*var_s1 == temp_s6) {
                    if (var_s2_2 != D_8013566C) {
                        var_a0 = 0x505050FF;
                    } else {
                        var_a0 = 0xC8C8C8FF;
                    }
                    D_803276D4++;
                    D_803276D4->words.w0 = 0xFA000101;
                    D_803276D4->words.w1 = var_a0;
                    gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x2C))] + 0x200, 2, 1, 6, 6, 0x20, 0x20, *(u8 *)((u8 *)&D_auto_801355E4 + var_s0_2) + 0xDF, *(u8 *)((u8 *)&D_auto_801355E5 + var_s0_2) + 0x95, 6, 6, 0, 0, temp_f20_2, temp_f20_2);
                }
                var_s0_2 += 2;
                var_s2_2 += 1;
                var_s1 += 4;
            } while (var_s2_2 < D_80328410);
        }
    }
    gfxSetTextRenderState((Gfx **) &D_803276D4);
    textSetColor(0xFF, 0xAA, 0, 0xFF);
    tableSelectIndex(3);
    textSetPosition(0xDF, 0x87);
    temp_v1_3 = *(s32 *)((u8 *)&D_auto_801355F4 + (D_8013566C * 4));
    switch (temp_v1_3) {
    case 0:
        var_a1 = &D_80074130;
block_26:
        textDrawStringCentered(&D_803276D4, var_a1, 0xDF, 0x11F);
        break;
    case 1:
        var_a1 = &D_80074138;
        goto block_26;
    case 2:
        var_a1 = &D_80074140;
        goto block_26;
    }
    tableSelectIndex(3);
    textSetPosition(0x22, 0x42);
    var_s2_3 = 0;
    textDrawString((s32 *) &D_803276D4, *(s32 *)((u8 *)&D_801354EC + (D_8013566C * 4)));
    temp_v0_10 = D_803276D4;
    (*(s32 *)((u8 *)(temp_v0_10) + 8)) = 0xBA000E02;
    temp_v0_10[1].words.w1 = 0x8000;
    temp_v0_10->words.w0 = 0xFCFFFFFF;
    temp_v0_10->words.w1 = 0xFFFCF279;
    (*(s32 *)((u8 *)(temp_v0_10) + 0x10)) = 0xFC119623;
    (*(s32 *)((u8 *)(temp_v0_10) + 0x14)) = 0xFF2FFFFF;
    (*(s32 *)((u8 *)(temp_v0_10) + 0x18)) = 0xFD100000;
    D_803276D4 = temp_v0_10 + 5;
    (*(s32 *)((u8 *)(temp_v0_10) + 0x20)) = 0xE8000000;
    D_803276D4 = temp_v0_10 + 6;
    (*(s32 *)((u8 *)(temp_v0_10) + 0x2C)) = 0x07000000;
    D_803276D4 = temp_v0_10 + 7;
    (*(s32 *)((u8 *)(temp_v0_10) + 0x30)) = 0xE6000000;
    D_803276D4 = temp_v0_10 + 8;
    (*(s32 *)((u8 *)(temp_v0_10) + 0x38)) = 0xF0000000;
    D_803276D4 = temp_v0_10 + 9;
    (*(s32 *)((u8 *)(temp_v0_10) + 0x24)) = 0;
    (*(s32 *)((u8 *)(temp_v0_10) + 0x28)) = 0xF5000100;
    (*(s32 *)((u8 *)(temp_v0_10) + 0x34)) = 0;
    (*(s32 *)((u8 *)(temp_v0_10) + 0x3C)) = 0x073FC000;
    (*(s32 *)((u8 *)(temp_v0_10) + 0x40)) = 0xE7000000;
    (*(s32 *)((u8 *)(temp_v0_10) + 0x44)) = 0;
    (*(u8 **)((u8 *)(temp_v0_10) + 0x1C)) = &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x28))];
    if (D_80328410 > 0) {
        temp_f20_3 = D_auto_80074190;
        var_s0_3 = 0;
        do {
            if (var_s2_3 == D_8013566C) {
                temp_v1_4 = D_803276D4;
                D_803276D4 = temp_v1_4 + 1;
                temp_v1_4->words.w0 = 0xFA000101;
                temp_v1_4->words.w1 = 0xC8C8C8FF;
            } else {
                temp_v1_5 = D_803276D4;
                D_803276D4 = temp_v1_5 + 1;
                temp_v1_5->words.w0 = 0xFA000101;
                temp_v1_5->words.w1 = 0x505050FF;
            }
            gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x28))] + 0x200, 2, 1, 8, 7, 0x20, 0x20, (s32) *(u8 *)((u8 *)&D_auto_801352CC + var_s0_3), (s32) *(u8 *)((u8 *)&D_auto_801352CD + var_s0_3), 8, 7, 0, 0, temp_f20_3, temp_f20_3);
            var_s2_3 += 1;
            var_s0_3 += 2;
        } while (var_s2_3 < D_80328410);
    }
    gfxSetTextRenderState((Gfx **) &D_803276D4);
    textSetColor(0xC8, 0xC8, 0xC8, 0xFF);
    tableSelectIndex(3);
    textSetPosition(0x31, 0xCE);
    textDrawString((s32 *) &D_803276D4, &D_80074148);
    sp44 = tableSelectMode(0U);
    if (D_80327614 != 0) {
        gfxAppendFilledRect(&D_803276D4, 0x3E, 0x4C, 0xC3, 0x55, 0, 0, 0, 0xC8);
        sp54 = 0xF5000100;
        temp_v0_11 = D_803276D4;
        temp_f20_4 = D_auto_80074194;
        sp5C = 0x073FC000;
        (*(s32 *)((u8 *)(temp_v0_11) + 8)) = 0xBA000E02;
        temp_v0_11->words.w0 = 0xFCFFFFFF;
        temp_v0_11->words.w1 = 0xFFFCF279;
        temp_v0_11[1].words.w1 = 0x8000;
        (*(s32 *)((u8 *)(temp_v0_11) + 0x10)) = 0xB900031D;
        (*(s32 *)((u8 *)(temp_v0_11) + 0x14)) = 0x504240;
        (*(s32 *)((u8 *)(temp_v0_11) + 0x18)) = 0xFD100000;
        (*(s32 *)((u8 *)(temp_v0_11) + 0x20)) = 0xE8000000;
        (*(s32 *)((u8 *)(temp_v0_11) + 0x24)) = 0;
        (*(s32 *)((u8 *)(temp_v0_11) + 0x2C)) = 0x07000000;
        (*(s32 *)((u8 *)(temp_v0_11) + 0x30)) = 0xE6000000;
        (*(s32 *)((u8 *)(temp_v0_11) + 0x34)) = 0;
        (*(s32 *)((u8 *)(temp_v0_11) + 0x38)) = 0xF0000000;
        (*(s32 *)((u8 *)(temp_v0_11) + 0x28)) = 0xF5000100;
        (*(u8 **)((u8 *)(temp_v0_11) + 0x1C)) = &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x1C))];
        D_803276D4 = temp_v0_11 + 6;
        (*(s32 *)((u8 *)(temp_v0_11) + 0x40)) = 0xE7000000;
        (*(s32 *)((u8 *)(temp_v0_11) + 0x44)) = 0;
        D_803276D4 = temp_v0_11 + 7;
        (*(s32 *)((u8 *)(temp_v0_11) + 0x3C)) = 0x073FC000;
        D_803276D4 = temp_v0_11 + 9;
        gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x1C))] + 0x200, 2, 1, 9, 9, 0x20, 0x20, 0x47, 0x56, 9, 9, 0, 0, temp_f20_4, temp_f20_4);
        temp_v0_12 = D_803276D4;
        temp_v0_12->words.w0 = 0xFD100000;
        (*(s32 *)((u8 *)(temp_v0_12) + 8)) = 0xE8000000;
        (*(u8 **)((u8 *)(temp_v0_12) + 0xC)) = NULL;
        (*(s32 *)((u8 *)(temp_v0_12) + 0x14)) = 0x07000000;
        (*(s32 *)((u8 *)(temp_v0_12) + 0x18)) = 0xE6000000;
        (*(u8 **)((u8 *)(temp_v0_12) + 0x1C)) = NULL;
        (*(s32 *)((u8 *)(temp_v0_12) + 0x20)) = 0xF0000000;
        (*(s32 *)((u8 *)(temp_v0_12) + 0x10)) = 0xF5000100;
        (*(s32 *)((u8 *)(temp_v0_12) + 0x28)) = 0xE7000000;
        (*(s32 *)((u8 *)(temp_v0_12) + 0x2C)) = 0;
        temp_v0_12->words.w1 = (u32) &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x24))];
        (*(s32 *)((u8 *)(temp_v0_12) + 0x24)) = 0x073FC000;
        D_803276D4 = temp_v0_12 + 6;
        gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x24))] + 0x200, 2, 1, 9, 9, 0x20, 0x20, 0x54, 0x56, 9, 9, 0, 0, temp_f20_4, temp_f20_4);
        temp_v0_13 = D_803276D4;
        temp_v0_13->words.w0 = 0xFD100000;
        (*(s32 *)((u8 *)(temp_v0_13) + 8)) = 0xE8000000;
        (*(u8 **)((u8 *)(temp_v0_13) + 0xC)) = NULL;
        (*(s32 *)((u8 *)(temp_v0_13) + 0x14)) = 0x07000000;
        (*(s32 *)((u8 *)(temp_v0_13) + 0x18)) = 0xE6000000;
        (*(u8 **)((u8 *)(temp_v0_13) + 0x1C)) = NULL;
        (*(s32 *)((u8 *)(temp_v0_13) + 0x20)) = 0xF0000000;
        (*(s32 *)((u8 *)(temp_v0_13) + 0x10)) = 0xF5000100;
        (*(s32 *)((u8 *)(temp_v0_13) + 0x28)) = 0xE7000000;
        (*(s32 *)((u8 *)(temp_v0_13) + 0x2C)) = 0;
        temp_v0_13->words.w1 = (u32) &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 4))];
        (*(s32 *)((u8 *)(temp_v0_13) + 0x24)) = 0x073FC000;
        D_803276D4 = temp_v0_13 + 6;
        gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 4))] + 0x200, 2, 1, 9, 9, 0x20, 0x20, 0x54, 0x65, 9, 9, 0, 0, temp_f20_4, temp_f20_4);
        temp_v0_14 = D_803276D4;
        temp_v0_14->words.w0 = 0xFD100000;
        (*(s32 *)((u8 *)(temp_v0_14) + 8)) = 0xE8000000;
        (*(u8 **)((u8 *)(temp_v0_14) + 0xC)) = NULL;
        (*(s32 *)((u8 *)(temp_v0_14) + 0x14)) = 0x07000000;
        (*(s32 *)((u8 *)(temp_v0_14) + 0x18)) = 0xE6000000;
        (*(u8 **)((u8 *)(temp_v0_14) + 0x1C)) = NULL;
        (*(s32 *)((u8 *)(temp_v0_14) + 0x20)) = 0xF0000000;
        (*(s32 *)((u8 *)(temp_v0_14) + 0x10)) = 0xF5000100;
        (*(s32 *)((u8 *)(temp_v0_14) + 0x28)) = 0xE7000000;
        (*(s32 *)((u8 *)(temp_v0_14) + 0x2C)) = 0;
        temp_v0_14->words.w1 = (u32) &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x2C))];
        (*(s32 *)((u8 *)(temp_v0_14) + 0x24)) = 0x073FC000;
        D_803276D4 = temp_v0_14 + 6;
        gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x2C))] + 0x200, 2, 1, 9, 9, 0x20, 0x20, 0x54, 0x74, 9, 9, 0, 0, temp_f20_4, temp_f20_4);
        temp_v0_15 = D_803276D4;
        temp_v0_15->words.w0 = 0xFD100000;
        (*(s32 *)((u8 *)(temp_v0_15) + 8)) = 0xE8000000;
        (*(u8 **)((u8 *)(temp_v0_15) + 0xC)) = NULL;
        (*(s32 *)((u8 *)(temp_v0_15) + 0x10)) = 0xF5000100;
        (*(s32 *)((u8 *)(temp_v0_15) + 0x14)) = 0x07000000;
        (*(s32 *)((u8 *)(temp_v0_15) + 0x18)) = 0xE6000000;
        (*(u8 **)((u8 *)(temp_v0_15) + 0x1C)) = NULL;
        (*(s32 *)((u8 *)(temp_v0_15) + 0x20)) = 0xF0000000;
        (*(s32 *)((u8 *)(temp_v0_15) + 0x24)) = 0x073FC000;
        (*(s32 *)((u8 *)(temp_v0_15) + 0x28)) = 0xE7000000;
        (*(s32 *)((u8 *)(temp_v0_15) + 0x2C)) = 0;
        temp_v0_15->words.w1 = (u32) &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x30))];
        D_803276D4 = temp_v0_15 + 6;
        gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x30))] + 0x200, 2, 1, 9, 9, 0x20, 0x20, 0x54, 0x92, 9, 9, 0, 0, temp_f20_4, temp_f20_4);
        gfxSetTextRenderState((Gfx **) &D_803276D4);
        textSetColor(0xC8, 0xC8, 0x14, 0xA0);
        tableSelectIndex(3);
        textSetPosition(0x67, 0x56);
        textDrawString((s32 *) &D_803276D4, &D_80074150);
        textSetPosition(0x67, 0x65);
        textDrawString((s32 *) &D_803276D4, &D_auto_80074164);
        textSetPosition(0x67, 0x74);
        textDrawString((s32 *) &D_803276D4, &D_auto_80074174);
        textSetPosition(0x67, 0x92);
        textDrawString((s32 *) &D_803276D4, &D_8007417C);
    }
    temp_v0_16 = D_803276D4;
    (*(s32 *)((u8 *)(temp_v0_16) + 8)) = 0xBA000E02;
    temp_v0_16[1].words.w1 = 0x8000;
    temp_v0_16->words.w0 = 0xFCFFFFFF;
    temp_v0_16->words.w1 = 0xFFFCF279;
    (*(s32 *)((u8 *)(temp_v0_16) + 0x10)) = 0xB900031D;
    (*(s32 *)((u8 *)(temp_v0_16) + 0x14)) = 0x504240;
    (*(s32 *)((u8 *)(temp_v0_16) + 0x18)) = 0xFD100000;
    (*(s32 *)((u8 *)(temp_v0_16) + 0x20)) = 0xE8000000;
    (*(s32 *)((u8 *)(temp_v0_16) + 0x2C)) = 0x07000000;
    (*(s32 *)((u8 *)(temp_v0_16) + 0x30)) = 0xE6000000;
    (*(s32 *)((u8 *)(temp_v0_16) + 0x38)) = 0xF0000000;
    (*(s32 *)((u8 *)(temp_v0_16) + 0x40)) = 0xE7000000;
    D_803276D4 = temp_v0_16 + 7;
    (*(s32 *)((u8 *)(temp_v0_16) + 0x24)) = 0;
    (*(s32 *)((u8 *)(temp_v0_16) + 0x28)) = 0xF5000100;
    (*(s32 *)((u8 *)(temp_v0_16) + 0x34)) = 0;
    (*(s32 *)((u8 *)(temp_v0_16) + 0x3C)) = 0x073FC000;
    (*(s32 *)((u8 *)(temp_v0_16) + 0x44)) = 0;
    D_803276D4 = temp_v0_16 + 8;
    (*(u8 **)((u8 *)(temp_v0_16) + 0x1C)) = &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x30))];
    D_803276D4 = temp_v0_16 + 9;
    gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x30))] + 0x200, 2, 1, 9, 9, 0x20, 0x20, 0x24, 0xCE, 9, 9, 0, 0, D_auto_80074198, D_auto_80074198);
    return tableSelectMode((u32) sp44);
}

s32 indexScreenRun(void) {
    Gfx *temp_v1;
    s32 *temp_a0;
    s32 *var_a1;
    s32 *var_t0;
    s32 temp_a3;
    s32 temp_s0_2;
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 temp_v1_4;
    s32 var_a2;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v1;
    s32 var_v1_2;
    u32 temp_s0;

    temp_s0 = &D_auto_B03EA970 - &D_auto_B03DFD10;
    cartDmaRead(&D_auto_B03DFD10, D_803DA800, temp_s0);
    arithDecompressBlock(temp_s0, D_803DA800, 0x25800U, D_803275F4);
    fontInitTable(1U);
    if (D_80134E5C == 0) {
        D_80328410 = 0x1C;
        var_v0_2 = 0 & 0xFF;
    } else {
        var_v1 = 8;
        if (D_80134E58 >= 3) {
            var_v1 = 6;
        }
        D_80328410 = var_v1;
        var_v0_2 = 0 & 0xFF;
    }
    var_v1_2 = 0 & 0xFF;
    if (var_v0_2 == 0) {
        do {
            flag802E17D0Set();
            flag802E17D0WaitClear();
            temp_s0_2 = menuHandleIndexInput();
            frameInitTarget();
            D_803276D4 = D_803276D0 + (D_803276D8 * 0x11000);
            indexScreenDraw(D_8007419C);
            temp_v1 = D_803276D4;
            D_803276D4 = temp_v1 + 8;
            temp_v1->words.w0 = 0xB8000000;
            temp_v1->words.w1 = 0;
            frameCallList0(D_803276D0 + (D_803276D8 * 0x11000));
            temp_v1_2 = D_803276D8 + 1;
            D_803276D8 = temp_v1_2 & -(temp_v1_2 < 3);
            audioSlotsEnableAll();
            frameSubmitFramebuffer();
            var_v1_2 = temp_s0_2 & 0xFF;
        } while (!(temp_s0_2 & 0xFF));
    }
    if (var_v1_2 == 1) {
        if (D_80134E5C == 0) {
            menuSelectionReset();
            var_v0 = 0xB;
            if (D_auto_80135767 != 0) {
                (*(s8 *)((u8 *)(D_80134E78) + 8)) = (s8) D_80135674;
                goto block_17;
            }

            return var_v0;
        }
        var_a2 = 0;
        if (D_803283C4 > 0) {
            var_t0 = D_80134020;
            var_a1 = D_80328400;
            do {
                temp_a3 = *var_a1;
                if (temp_a3 == 4) {
                    temp_v1_3 = var_a2 + 1;
                    temp_v1_4 = temp_v1_3 + (D_80328400[temp_v1_3] == 4);
                    temp_a0 = &D_80328400[temp_v1_4];
                    *var_a1 = *temp_a0;
                    *var_t0 = D_80134020[temp_v1_4];
                    *temp_a0 = temp_a3;
                }
                var_t0 += 1;
                var_a2 += 1;
                var_a1 += 1;
            } while (var_a2 < D_803283C4);
        }
block_17:
        return 0xB;
    }
    var_v0 = (-(D_80134E5C == 4) & 7) | 4;
    return var_v0;
}
#else
INCLUDE_ASM("span_1000", indexScreenDraw);
INCLUDE_ASM("span_1000", indexScreenRun);
#endif
#include <ultra64.h>
#include "game/sys_80076000.h"
#include "span_1000/code_800abfd0.h"
s32 menuHandleIndexInput(void)
{
    s32 buttons;
    s32 result;
    s32 delta;
    s32 index;
    buttons = menuRepeatUpdate(0, 0);
    D_80327614 ^= buttons & 0x80;
    if (D_80327614 != 0) {
        return 0;
    }
    result = 0;
    delta = 0;
    if (buttons & 2) {
        delta = -1;
        soundSlot26Volume6200();
    }
    if (buttons & 4) {
        delta++;
        soundSlot26Volume6200();
    }
    index = D_8013566C += delta;
    if (index < 0) {
        index = D_80328410 - 1;
    }
    D_8013566C = index;
    if (index >= D_80328410) {
        index = 0;
    }
    D_8013566C = index;
    if (buttons & 0x50) {
        result = 1;
        D_80135674 = D_801352B0[index];
    }
    if (buttons & 0x20) {
        result = 2;
    }
    return result;
}

INCLUDE_ASM("span_1000", func_800DAD5C);
#include "game/sys_80076000.h"
void textEntryReset(void) {
    s32 i;
    s32 fill = ' ';
    u8 *cursor;
    D_80328420 = 0;
    D_80328424 = 0;
    D_80328440 = -1;
    D_8032843C = 0;
    D_8032843A = 0;
    D_80328428 = 0;
    for (i = 9, cursor = &D_80328430[9]; i >= 0; i--, cursor--) {
        *cursor = fill;
    }
}

#include "game/cart_boot.h"




void screenLoadImage6(void)
{
    u32 size = D_B04AD7E0 - D_B04AC150;

    cartDmaRead((u32)D_B04AC150, D_803DA800, size);
    arithDecompressBlock(size, D_803DA800, 0x25800, D_803275F4);
    fontInitTable(1);
}

#ifdef NON_MATCHING

void screenDraw09Menu(s32 index) {
    s32 sp44;
    u32 sp4C;
    s32 sp54;
    s32 sp5C;
    s32 sp64;
    s32 sp6C;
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
    Gfx *temp_v0_2;
    Gfx *temp_v0_3;
    Gfx *temp_v0_4;
    Gfx *temp_v0_5;
    Gfx *temp_v0_6;
    Gfx *temp_v0_7;
    Gfx *temp_v0_8;
    Gfx *temp_v0_9;
    Gfx *temp_v1;
    f32 temp_f20;
    f32 temp_f20_2;
    s32 temp_s1;
    s32 var_a0;
    s32 var_a1;
    s32 var_a2;
    s32 var_fp;
    s32 var_fp_2;
    s32 var_s0;
    s32 var_s0_2;
    s32 var_s1;
    s32 var_s5;
    s32 var_s6;
    s32 var_s7;
    s32 var_v0;
    u32 temp_v1_2;
    u8 *var_s2;
    u8 *var_v1;
    u8 temp_a1;

    temp_v0 = D_803276D4;
    sp4C = 0xFCFFFFFF;
    temp_v0->words.w0 = 0xE7000000;
    temp_v0->words.w1 = 0;
    (*(s32 *)((u8 *)(temp_v0) + 8)) = 0xBA001402;
    (*(u8 **)((u8 *)(temp_v0) + 0xC)) = NULL;
    D_803276D4 = temp_v0 + 6;
    (*(s32 *)((u8 *)(temp_v0) + 0x14)) = 0xFFFCF279;
    (*(s32 *)((u8 *)(temp_v0) + 0x18)) = 0xB900031D;
    (*(s32 *)((u8 *)(temp_v0) + 0x1C)) = 0x0F0A4000;
    (*(s32 *)((u8 *)(temp_v0) + 0x20)) = 0xBA001301;
    (*(s32 *)((u8 *)(temp_v0) + 0x24)) = 0;
    (*(s32 *)((u8 *)(temp_v0) + 0x28)) = 0xBA001001;
    (*(s32 *)((u8 *)(temp_v0) + 0x2C)) = 0;
    (*(s32 *)((u8 *)(temp_v0) + 0x10)) = 0xFCFFFFFF;
    D_803276D4 = temp_v0 + 8;
    (*(s32 *)((u8 *)(temp_v0) + 0x3C)) = 0xC00;
    (*(s32 *)((u8 *)(temp_v0) + 0x30)) = 0xBA000C02;
    (*(s32 *)((u8 *)(temp_v0) + 0x34)) = 0;
    (*(s32 *)((u8 *)(temp_v0) + 0x38)) = 0xBA000903;
    (*(s32 *)((u8 *)(temp_v0) + 0x40)) = 0xBA000E02;
    (*(s32 *)((u8 *)(temp_v0) + 0x44)) = 0x8000;
    D_803276D4 = temp_v0 + 9;
    gfxAppendFilledRect(&D_803276D4, D_auto_803275F8, 0x46, 0x140, 0xF0, 0, 0, 0, 0xFF);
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
        temp_v0_2[2].words.w1 = 0x07000000;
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
        gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x38))] + 0x200, 2, 1, 0x140, 0x46, 0x20, 0x20, 0, 0, 0x140, 0x46, 0, 0, D_800742D0, D_800742D0);
    }
    sp54 = 0xF5000100;
    temp_v0_3 = D_803276D4;
    temp_f20 = D_auto_800742D4;
    sp5C = 0x073FC000;
    temp_v0_3->words.w0 = 0xB900031D;
    temp_v0_3->words.w1 = 0x504240;
    (*(s32 *)((u8 *)(temp_v0_3) + 8)) = 0xFD100000;
    (*(s32 *)((u8 *)(temp_v0_3) + 0x10)) = 0xE8000000;
    (*(u8 **)((u8 *)(temp_v0_3) + 0x14)) = NULL;
    (*(s32 *)((u8 *)(temp_v0_3) + 0x24)) = 0;
    (*(s32 *)((u8 *)(temp_v0_3) + 0x28)) = 0xF0000000;
    (*(s32 *)((u8 *)(temp_v0_3) + 0x18)) = 0xF5000100;
    temp_v0_3[3].words.w1 = 0x07000000;
    (*(s32 *)((u8 *)(temp_v0_3) + 0x20)) = 0xE6000000;
    (*(u8 **)((u8 *)(temp_v0_3) + 0xC)) = &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x40))];
    D_803276D4 = temp_v0_3 + 5;
    (*(s32 *)((u8 *)(temp_v0_3) + 0x34)) = 0;
    D_803276D4 = temp_v0_3 + 6;
    (*(s32 *)((u8 *)(temp_v0_3) + 0x2C)) = 0x073FC000;
    (*(s32 *)((u8 *)(temp_v0_3) + 0x30)) = 0xE7000000;
    D_803276D4 = temp_v0_3 + 7;
    gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x40))] + 0x200, 2, 1, 0x140, 0xB7, 0x20, 0x20, D_auto_803275F8, 0x39, 0x140, 0xB7, 0, 0, temp_f20, temp_f20);
    tableSelectMode((u32) sp44);
    temp_v0_4 = D_803276D4;
    temp_v0_4->words.w0 = 0xFD100000;
    (*(s32 *)((u8 *)(temp_v0_4) + 8)) = 0xE8000000;
    (*(u8 **)((u8 *)(temp_v0_4) + 0xC)) = NULL;
    (*(u8 **)((u8 *)(temp_v0_4) + 0x1C)) = NULL;
    (*(s32 *)((u8 *)(temp_v0_4) + 0x20)) = 0xF0000000;
    (*(s32 *)((u8 *)(temp_v0_4) + 0x10)) = 0xF5000100;
    temp_v0_4[2].words.w1 = 0x07000000;
    (*(s32 *)((u8 *)(temp_v0_4) + 0x18)) = 0xE6000000;
    temp_v0_4->words.w1 = (u32) &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x24))];
    D_803276D4 = temp_v0_4 + 4;
    (*(s32 *)((u8 *)(temp_v0_4) + 0x2C)) = 0;
    D_803276D4 = temp_v0_4 + 5;
    (*(s32 *)((u8 *)(temp_v0_4) + 0x24)) = 0x073FC000;
    (*(s32 *)((u8 *)(temp_v0_4) + 0x28)) = 0xE7000000;
    D_803276D4 = temp_v0_4 + 6;
    gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x24))] + 0x200, 2, 1, 0x9C, 0x1E, 0x20, 0x20, D_auto_803275F8 + 0x52, 0x16, 0x9C, 0x1E, 0, 0, temp_f20, temp_f20);
    gfxAppendFilledRect(&D_803276D4, D_auto_803275F8 + 0x20, 0x4B, 0x100, 0x5A, 0, 0, 0, 0x80);
    gfxAppendFilledRect(&D_803276D4, D_auto_803275F8 + 0x8C, 0xA5, 0x94, 0x29, 0, 0, 0, 0x80);
    temp_v0_5 = D_803276D4;
    temp_v0_5->words.w0 = sp4C;
    temp_v0_5[1].words.w1 = 0x8000;
    temp_v0_5->words.w1 = 0xFFFCF279;
    (*(s32 *)((u8 *)(temp_v0_5) + 8)) = 0xBA000E02;
    (*(s32 *)((u8 *)(temp_v0_5) + 0x10)) = 0xFD100000;
    (*(s32 *)((u8 *)(temp_v0_5) + 0x18)) = 0xE8000000;
    (*(u8 **)((u8 *)(temp_v0_5) + 0x1C)) = NULL;
    (*(s32 *)((u8 *)(temp_v0_5) + 0x2C)) = 0;
    (*(s32 *)((u8 *)(temp_v0_5) + 0x30)) = 0xF0000000;
    (*(s32 *)((u8 *)(temp_v0_5) + 0x20)) = 0xF5000100;
    (*(s32 *)((u8 *)(temp_v0_5) + 0x24)) = 0x07000000;
    (*(s32 *)((u8 *)(temp_v0_5) + 0x28)) = 0xE6000000;
    (*(s32 *)((u8 *)(temp_v0_5) + 0x3C)) = 0;
    (*(u8 **)((u8 *)(temp_v0_5) + 0x14)) = &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 4))];
    (*(s32 *)((u8 *)(temp_v0_5) + 0x34)) = 0x073FC000;
    (*(s32 *)((u8 *)(temp_v0_5) + 0x38)) = 0xE7000000;
    D_803276D4 = temp_v0_5 + 8;
    gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 4))] + 0x200, 2, 1, 5, 0x5A, 0x20, 0x20, D_auto_803275F8 + 0x20, 0x4B, 5, 0x5A, 0, 0, temp_f20, temp_f20);
    temp_v0_6 = D_803276D4;
    temp_v0_6->words.w0 = 0xFD100000;
    (*(s32 *)((u8 *)(temp_v0_6) + 8)) = 0xE8000000;
    (*(u8 **)((u8 *)(temp_v0_6) + 0xC)) = NULL;
    (*(u8 **)((u8 *)(temp_v0_6) + 0x1C)) = NULL;
    (*(s32 *)((u8 *)(temp_v0_6) + 0x20)) = 0xF0000000;
    (*(s32 *)((u8 *)(temp_v0_6) + 0x10)) = 0xF5000100;
    temp_v0_6[2].words.w1 = 0x07000000;
    (*(s32 *)((u8 *)(temp_v0_6) + 0x18)) = 0xE6000000;
    (*(s32 *)((u8 *)(temp_v0_6) + 0x2C)) = 0;
    temp_v0_6->words.w1 = (u32) &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 8))];
    (*(s32 *)((u8 *)(temp_v0_6) + 0x24)) = 0x073FC000;
    (*(s32 *)((u8 *)(temp_v0_6) + 0x28)) = 0xE7000000;
    D_803276D4 = temp_v0_6 + 6;
    gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 8))] + 0x200, 2, 1, 0xF6, 5, 0x20, 0x20, D_auto_803275F8 + 0x25, 0x4B, 0xF6, 5, 0, 0, temp_f20, temp_f20);
    temp_v0_7 = D_803276D4;
    temp_v0_7->words.w0 = 0xFD100000;
    (*(s32 *)((u8 *)(temp_v0_7) + 8)) = 0xE8000000;
    (*(u8 **)((u8 *)(temp_v0_7) + 0xC)) = NULL;
    (*(u8 **)((u8 *)(temp_v0_7) + 0x1C)) = NULL;
    (*(s32 *)((u8 *)(temp_v0_7) + 0x20)) = 0xF0000000;
    (*(s32 *)((u8 *)(temp_v0_7) + 0x10)) = 0xF5000100;
    temp_v0_7[2].words.w1 = 0x07000000;
    (*(s32 *)((u8 *)(temp_v0_7) + 0x18)) = 0xE6000000;
    (*(s32 *)((u8 *)(temp_v0_7) + 0x2C)) = 0;
    temp_v0_7->words.w1 = (u32) &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0xC))];
    (*(s32 *)((u8 *)(temp_v0_7) + 0x24)) = 0x073FC000;
    (*(s32 *)((u8 *)(temp_v0_7) + 0x28)) = 0xE7000000;
    D_803276D4 = temp_v0_7 + 6;
    gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0xC))] + 0x200, 2, 1, 5, 0x83, 0x20, 0x20, D_auto_803275F8 + 0x11B, 0x4B, 5, 0x83, 0, 0, temp_f20, temp_f20);
    temp_v0_8 = D_803276D4;
    temp_v0_8->words.w0 = 0xFD100000;
    (*(s32 *)((u8 *)(temp_v0_8) + 8)) = 0xE8000000;
    (*(u8 **)((u8 *)(temp_v0_8) + 0xC)) = NULL;
    (*(u8 **)((u8 *)(temp_v0_8) + 0x1C)) = NULL;
    (*(s32 *)((u8 *)(temp_v0_8) + 0x20)) = 0xF0000000;
    (*(s32 *)((u8 *)(temp_v0_8) + 0x10)) = 0xF5000100;
    temp_v0_8[2].words.w1 = 0x07000000;
    (*(s32 *)((u8 *)(temp_v0_8) + 0x18)) = 0xE6000000;
    (*(s32 *)((u8 *)(temp_v0_8) + 0x2C)) = 0;
    temp_v0_8->words.w1 = (u32) &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x10))];
    (*(s32 *)((u8 *)(temp_v0_8) + 0x24)) = 0x073FC000;
    (*(s32 *)((u8 *)(temp_v0_8) + 0x28)) = 0xE7000000;
    D_803276D4 = temp_v0_8 + 6;
    gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x10))] + 0x200, 2, 1, 0x8A, 5, 0x20, 0x20, D_auto_803275F8 + 0x91, 0xC9, 0x8A, 5, 0, 0, temp_f20, temp_f20);
    temp_v0_9 = D_803276D4;
    temp_v0_9->words.w0 = 0xFD100000;
    (*(s32 *)((u8 *)(temp_v0_9) + 8)) = 0xE8000000;
    (*(u8 **)((u8 *)(temp_v0_9) + 0xC)) = NULL;
    (*(u8 **)((u8 *)(temp_v0_9) + 0x1C)) = NULL;
    (*(s32 *)((u8 *)(temp_v0_9) + 0x20)) = 0xF0000000;
    (*(s32 *)((u8 *)(temp_v0_9) + 0x10)) = 0xF5000100;
    temp_v0_9[2].words.w1 = 0x07000000;
    (*(s32 *)((u8 *)(temp_v0_9) + 0x18)) = 0xE6000000;
    temp_v0_9->words.w1 = (u32) &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x14))];
    D_803276D4 = temp_v0_9 + 4;
    (*(s32 *)((u8 *)(temp_v0_9) + 0x2C)) = 0;
    D_803276D4 = temp_v0_9 + 5;
    (*(s32 *)((u8 *)(temp_v0_9) + 0x24)) = 0x073FC000;
    (*(s32 *)((u8 *)(temp_v0_9) + 0x28)) = 0xE7000000;
    D_803276D4 = temp_v0_9 + 6;
    gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x14))] + 0x200, 2, 1, 5, 0x29, 0x20, 0x20, D_auto_803275F8 + 0x8C, 0xA5, 5, 0x29, 0, 0, temp_f20, temp_f20);
    temp_v0_10 = D_803276D4;
    var_s6 = 0;
    temp_v0_10->words.w0 = 0xFD100000;
    var_fp = 0;
    (*(s32 *)((u8 *)(temp_v0_10) + 8)) = 0xE8000000;
    (*(u8 **)((u8 *)(temp_v0_10) + 0xC)) = NULL;
    (*(u8 **)((u8 *)(temp_v0_10) + 0x1C)) = NULL;
    (*(s32 *)((u8 *)(temp_v0_10) + 0x20)) = 0xF0000000;
    (*(s32 *)((u8 *)(temp_v0_10) + 0x10)) = 0xF5000100;
    temp_v0_10[2].words.w1 = 0x07000000;
    (*(s32 *)((u8 *)(temp_v0_10) + 0x18)) = 0xE6000000;
    (*(s32 *)((u8 *)(temp_v0_10) + 0x2C)) = 0;
    temp_v0_10->words.w1 = (u32) &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x18))];
    (*(s32 *)((u8 *)(temp_v0_10) + 0x24)) = 0x073FC000;
    (*(s32 *)((u8 *)(temp_v0_10) + 0x28)) = 0xE7000000;
    D_803276D4 = temp_v0_10 + 6;
    gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x18))] + 0x200, 2, 1, 0xF6, 5, 0x20, 0x20, D_auto_803275F8 + 0x25, 0xA0, 0xF6, 5, 0, 0, temp_f20, temp_f20);
    temp_v0_11 = D_803276D4;
    var_s5 = 0x50;
    temp_v0_11->words.w0 = 0xFD100000;
    var_s7 = 0x55;
    (*(s32 *)((u8 *)(temp_v0_11) + 8)) = 0xE8000000;
    (*(u8 **)((u8 *)(temp_v0_11) + 0xC)) = NULL;
    (*(s32 *)((u8 *)(temp_v0_11) + 0x10)) = 0xF5000100;
    temp_v0_11[2].words.w1 = 0x07000000;
    (*(s32 *)((u8 *)(temp_v0_11) + 0x18)) = 0xE6000000;
    (*(u8 **)((u8 *)(temp_v0_11) + 0x1C)) = NULL;
    (*(s32 *)((u8 *)(temp_v0_11) + 0x20)) = 0xF0000000;
    (*(s32 *)((u8 *)(temp_v0_11) + 0x24)) = 0x073FC000;
    (*(s32 *)((u8 *)(temp_v0_11) + 0x28)) = 0xE7000000;
    (*(s32 *)((u8 *)(temp_v0_11) + 0x2C)) = 0;
    temp_v0_11->words.w1 = (u32) &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x1C))];
    D_803276D4 = temp_v0_11 + 6;
    gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x1C))] + 0x200, 2, 1, 0xF6, 5, 0x20, 0x20, D_auto_803275F8 + 0x25, 0x8A, 0xF6, 5, 0, 0, temp_f20, temp_f20);
    gfxSetTextRenderState((Gfx **) &D_803276D4);
    tableSelectIndex(2);
    textSetScale(temp_f20, temp_f20);
    textSetColor(0xC8, 0xC8, 0xC8, 0xFF);
    var_v1 = D_80135680;
    do {
        var_s1 = 0;
        var_s2 = var_v1;
        var_s0 = 0x2F;
loop_4:
        if (D_80328424 == var_fp) {
            var_v0 = var_s0 + var_s6;
            if (D_80328420 == var_s1) {
                D_803276D4->words.w0 = 0xFA000101;
                D_803276D4->words.w1 = 0xFFAA00FF;
                D_803276D4++;
                gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x20))], 3, 1, 0x18, 0x18, 0x20, 0x20, (var_s0 + var_s6 + D_auto_803275F8) - 5, var_s5, 0x15, 0x15, 0, 0, temp_f20, temp_f20);
                goto block_7;
            }
        } else {
block_7:
            var_v0 = var_s0 + var_s6;
        }
        var_s0 += 0x15;
        var_s1 += 1;
        textSetPosition(var_v0 + D_auto_803275F8, var_s7);
        temp_a1 = *var_s2;
        var_s2 += 1;
        textDrawGlyph(&D_803276D4, temp_a1);
        if (var_s1 < 0xB) {
            goto loop_4;
        }
        var_s6 = 0xB;
        var_v1 = D_8013568C;
        var_s5 += 0x15;
        var_fp += 1;
        var_s7 += 0x15;
    } while (var_fp < 2);
    var_fp_2 = 0;
    temp_v1_2 = 0xF6 - (D_80328428 * 0x15);
    temp_s1 = (s32) (temp_v1_2 + (temp_v1_2 >> 0x1F)) >> 1;
    if (D_80328428 > 0) {
        var_s0_2 = 0x28;
        do {
            textSetPosition(temp_s1 + var_s0_2 + D_auto_803275F8, 0x92);
            var_s0_2 += 0x15;
            textDrawGlyph(&D_803276D4, D_80328430[var_fp_2]);
            var_fp_2 += 1;
        } while (var_fp_2 < D_80328428);
    }
    tableSelectIndex(3);
    if ((D_80328424 == 2) && (D_80328420 == 0)) {
        textSetColor(0xFF, 0x96, 0, 0xFF);
    }
    textSetPosition(D_auto_803275F8 + 0xA9, 0x7D);
    textDrawString((s32 *) &D_803276D4, &D_80074268);
    var_a0 = 0xC8;
    if (D_80328424 == 2) {
        var_a1 = 0xC8;
        if (D_80328420 == 1) {
            var_a0 = 0xFF;
            var_a1 = 0x96;
            var_a2 = 0;
        } else {
            goto block_20;
        }
    } else {
        var_a1 = 0xC8;
block_20:
        var_a2 = 0xC8;
    }
    textSetColor(var_a0, var_a1, var_a2, 0xFF);
    textSetPosition(D_auto_803275F8 + 0xE6, 0x7D);
    textDrawString((s32 *) &D_803276D4, &D_80074270);
    textSetColor(0xC8, 0xC8, 0xC8, 0xFF);
    if (D_80328440 != -1) {
        textSetPosition(D_auto_803275F8 + 0x96, 0xA9);
        textDrawString((s32 *) &D_803276D4, *(s32 *)((u8 *)&D_auto_80135724 + (D_80328440 * 4)));
    }
    textSetColor(0xC8, 0xC8, 0xC8, 0xFF);
    tableSelectIndex(3);
    textSetPosition(D_auto_803275F8 + 0xFB, 0xD1);
    textDrawString((s32 *) &D_803276D4, &D_80074278);
    sp44 = tableSelectMode(0U);
    if (D_80327614 != 0) {
        gfxAppendFilledRect(&D_803276D4, 0x3E, 0x4C, 0xC3, 0x67, 0, 0, 0, 0xC8);
        sp64 = 0xF5000100;
        temp_v0_12 = D_803276D4;
        temp_f20_2 = D_auto_800742D8;
        sp6C = 0x073FC000;
        (*(s32 *)((u8 *)(temp_v0_12) + 8)) = 0xBA000E02;
        temp_v0_12->words.w0 = 0xFCFFFFFF;
        temp_v0_12->words.w1 = 0xFFFCF279;
        temp_v0_12[1].words.w1 = 0x8000;
        (*(s32 *)((u8 *)(temp_v0_12) + 0x10)) = 0xB900031D;
        temp_v0_12[2].words.w1 = 0x504240;
        (*(s32 *)((u8 *)(temp_v0_12) + 0x18)) = 0xFD100000;
        (*(s32 *)((u8 *)(temp_v0_12) + 0x20)) = 0xE8000000;
        (*(s32 *)((u8 *)(temp_v0_12) + 0x24)) = 0;
        (*(s32 *)((u8 *)(temp_v0_12) + 0x30)) = 0xE6000000;
        (*(s32 *)((u8 *)(temp_v0_12) + 0x34)) = 0;
        (*(s32 *)((u8 *)(temp_v0_12) + 0x38)) = 0xF0000000;
        (*(s32 *)((u8 *)(temp_v0_12) + 0x28)) = 0xF5000100;
        (*(s32 *)((u8 *)(temp_v0_12) + 0x2C)) = 0x07000000;
        (*(u8 **)((u8 *)(temp_v0_12) + 0x1C)) = &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x34))];
        D_803276D4 = temp_v0_12 + 6;
        (*(s32 *)((u8 *)(temp_v0_12) + 0x40)) = 0xE7000000;
        (*(s32 *)((u8 *)(temp_v0_12) + 0x44)) = 0;
        D_803276D4 = temp_v0_12 + 7;
        (*(s32 *)((u8 *)(temp_v0_12) + 0x3C)) = 0x073FC000;
        D_803276D4 = temp_v0_12 + 9;
        gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x34))] + 0x200, 2, 1, 9, 9, 0x20, 0x20, 0x47, 0x56, 9, 9, 0, 0, temp_f20_2, temp_f20_2);
        temp_v0_13 = D_803276D4;
        temp_v0_13->words.w0 = 0xFD100000;
        (*(s32 *)((u8 *)(temp_v0_13) + 8)) = 0xE8000000;
        (*(u8 **)((u8 *)(temp_v0_13) + 0xC)) = NULL;
        (*(s32 *)((u8 *)(temp_v0_13) + 0x18)) = 0xE6000000;
        (*(u8 **)((u8 *)(temp_v0_13) + 0x1C)) = NULL;
        (*(s32 *)((u8 *)(temp_v0_13) + 0x20)) = 0xF0000000;
        (*(s32 *)((u8 *)(temp_v0_13) + 0x10)) = 0xF5000100;
        temp_v0_13[2].words.w1 = 0x07000000;
        temp_v0_13->words.w1 = (u32) &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 8))];
        D_803276D4 = temp_v0_13 + 4;
        (*(s32 *)((u8 *)(temp_v0_13) + 0x28)) = 0xE7000000;
        (*(s32 *)((u8 *)(temp_v0_13) + 0x2C)) = 0;
        D_803276D4 = temp_v0_13 + 5;
        (*(s32 *)((u8 *)(temp_v0_13) + 0x24)) = 0x073FC000;
        D_803276D4 = temp_v0_13 + 6;
        gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 8))] + 0x200, 2, 1, 9, 9, 0x20, 0x20, 0x54, 0x56, 9, 9, 0, 0, temp_f20_2, temp_f20_2);
        temp_v0_14 = D_803276D4;
        temp_v0_14->words.w0 = 0xFD100000;
        (*(s32 *)((u8 *)(temp_v0_14) + 8)) = 0xE8000000;
        (*(u8 **)((u8 *)(temp_v0_14) + 0xC)) = NULL;
        (*(s32 *)((u8 *)(temp_v0_14) + 0x18)) = 0xE6000000;
        (*(u8 **)((u8 *)(temp_v0_14) + 0x1C)) = NULL;
        (*(s32 *)((u8 *)(temp_v0_14) + 0x20)) = 0xF0000000;
        (*(s32 *)((u8 *)(temp_v0_14) + 0x10)) = 0xF5000100;
        temp_v0_14[2].words.w1 = 0x07000000;
        temp_v0_14->words.w1 = (u32) &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x1C))];
        D_803276D4 = temp_v0_14 + 4;
        (*(s32 *)((u8 *)(temp_v0_14) + 0x28)) = 0xE7000000;
        (*(s32 *)((u8 *)(temp_v0_14) + 0x2C)) = 0;
        D_803276D4 = temp_v0_14 + 5;
        (*(s32 *)((u8 *)(temp_v0_14) + 0x24)) = 0x073FC000;
        D_803276D4 = temp_v0_14 + 6;
        gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x1C))] + 0x200, 2, 1, 9, 9, 0x20, 0x20, 0x47, 0x65, 9, 9, 0, 0, temp_f20_2, temp_f20_2);
        temp_v0_15 = D_803276D4;
        temp_v0_15->words.w0 = 0xFD100000;
        (*(s32 *)((u8 *)(temp_v0_15) + 8)) = 0xE8000000;
        (*(u8 **)((u8 *)(temp_v0_15) + 0xC)) = NULL;
        (*(s32 *)((u8 *)(temp_v0_15) + 0x18)) = 0xE6000000;
        (*(u8 **)((u8 *)(temp_v0_15) + 0x1C)) = NULL;
        (*(s32 *)((u8 *)(temp_v0_15) + 0x20)) = 0xF0000000;
        (*(s32 *)((u8 *)(temp_v0_15) + 0x10)) = 0xF5000100;
        temp_v0_15[2].words.w1 = 0x07000000;
        temp_v0_15->words.w1 = (u32) &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x24))];
        D_803276D4 = temp_v0_15 + 4;
        (*(s32 *)((u8 *)(temp_v0_15) + 0x28)) = 0xE7000000;
        (*(s32 *)((u8 *)(temp_v0_15) + 0x2C)) = 0;
        D_803276D4 = temp_v0_15 + 5;
        (*(s32 *)((u8 *)(temp_v0_15) + 0x24)) = 0x073FC000;
        D_803276D4 = temp_v0_15 + 6;
        gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x24))] + 0x200, 2, 1, 9, 9, 0x20, 0x20, 0x54, 0x65, 9, 9, 0, 0, temp_f20_2, temp_f20_2);
        temp_v0_16 = D_803276D4;
        temp_v0_16->words.w0 = 0xFD100000;
        (*(s32 *)((u8 *)(temp_v0_16) + 8)) = 0xE8000000;
        (*(u8 **)((u8 *)(temp_v0_16) + 0xC)) = NULL;
        (*(s32 *)((u8 *)(temp_v0_16) + 0x18)) = 0xE6000000;
        (*(u8 **)((u8 *)(temp_v0_16) + 0x1C)) = NULL;
        (*(s32 *)((u8 *)(temp_v0_16) + 0x20)) = 0xF0000000;
        (*(s32 *)((u8 *)(temp_v0_16) + 0x10)) = 0xF5000100;
        temp_v0_16[2].words.w1 = 0x07000000;
        temp_v0_16->words.w1 = (u32) &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 4))];
        D_803276D4 = temp_v0_16 + 4;
        (*(s32 *)((u8 *)(temp_v0_16) + 0x28)) = 0xE7000000;
        (*(s32 *)((u8 *)(temp_v0_16) + 0x2C)) = 0;
        D_803276D4 = temp_v0_16 + 5;
        (*(s32 *)((u8 *)(temp_v0_16) + 0x24)) = 0x073FC000;
        D_803276D4 = temp_v0_16 + 6;
        gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 4))] + 0x200, 2, 1, 9, 9, 0x20, 0x20, 0x54, 0x74, 9, 9, 0, 0, temp_f20_2, temp_f20_2);
        temp_v0_17 = D_803276D4;
        temp_v0_17->words.w0 = 0xFD100000;
        (*(s32 *)((u8 *)(temp_v0_17) + 8)) = 0xE8000000;
        (*(u8 **)((u8 *)(temp_v0_17) + 0xC)) = NULL;
        (*(s32 *)((u8 *)(temp_v0_17) + 0x18)) = 0xE6000000;
        (*(u8 **)((u8 *)(temp_v0_17) + 0x1C)) = NULL;
        (*(s32 *)((u8 *)(temp_v0_17) + 0x20)) = 0xF0000000;
        (*(s32 *)((u8 *)(temp_v0_17) + 0x10)) = 0xF5000100;
        temp_v0_17[2].words.w1 = 0x07000000;
        temp_v0_17->words.w1 = (u32) &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x2C))];
        D_803276D4 = temp_v0_17 + 4;
        (*(s32 *)((u8 *)(temp_v0_17) + 0x28)) = 0xE7000000;
        (*(s32 *)((u8 *)(temp_v0_17) + 0x2C)) = 0;
        D_803276D4 = temp_v0_17 + 5;
        (*(s32 *)((u8 *)(temp_v0_17) + 0x24)) = 0x073FC000;
        D_803276D4 = temp_v0_17 + 6;
        gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x2C))] + 0x200, 2, 1, 9, 9, 0x20, 0x20, 0x54, 0x83, 9, 9, 0, 0, temp_f20_2, temp_f20_2);
        temp_v0_18 = D_803276D4;
        temp_v0_18->words.w0 = 0xFD100000;
        (*(s32 *)((u8 *)(temp_v0_18) + 8)) = 0xE8000000;
        (*(u8 **)((u8 *)(temp_v0_18) + 0xC)) = NULL;
        (*(s32 *)((u8 *)(temp_v0_18) + 0x10)) = 0xF5000100;
        temp_v0_18[2].words.w1 = 0x07000000;
        (*(s32 *)((u8 *)(temp_v0_18) + 0x18)) = 0xE6000000;
        (*(u8 **)((u8 *)(temp_v0_18) + 0x1C)) = NULL;
        (*(s32 *)((u8 *)(temp_v0_18) + 0x20)) = 0xF0000000;
        (*(s32 *)((u8 *)(temp_v0_18) + 0x24)) = 0x073FC000;
        (*(s32 *)((u8 *)(temp_v0_18) + 0x28)) = 0xE7000000;
        (*(s32 *)((u8 *)(temp_v0_18) + 0x2C)) = 0;
        temp_v0_18->words.w1 = (u32) &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x30))];
        D_803276D4 = temp_v0_18 + 6;
        gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x30))] + 0x200, 2, 1, 9, 9, 0x20, 0x20, 0x54, 0xA1, 9, 9, 0, 0, temp_f20_2, temp_f20_2);
        gfxSetTextRenderState((Gfx **) &D_803276D4);
        textSetColor(0xC8, 0xC8, 0x14, 0xA0);
        tableSelectIndex(3);
        textSetPosition(0x67, 0x56);
        textDrawString((s32 *) &D_803276D4, &D_80074280);
        textSetPosition(0x67, 0x65);
        textDrawString((s32 *) &D_803276D4, &D_80074294);
        textSetPosition(0x67, 0x74);
        textDrawString((s32 *) &D_803276D4, &D_800742AC);
        textSetPosition(0x67, 0x83);
        textDrawString((s32 *) &D_803276D4, &D_auto_800742BC);
        textSetPosition(0x67, 0xA1);
        textDrawString((s32 *) &D_803276D4, &D_800742C4);
    }
    temp_v0_19 = D_803276D4;
    (*(s32 *)((u8 *)(temp_v0_19) + 8)) = 0xBA000E02;
    temp_v0_19[1].words.w1 = 0x8000;
    temp_v0_19->words.w0 = 0xFCFFFFFF;
    temp_v0_19->words.w1 = 0xFFFCF279;
    (*(s32 *)((u8 *)(temp_v0_19) + 0x10)) = 0xB900031D;
    temp_v0_19[2].words.w1 = 0x504240;
    (*(s32 *)((u8 *)(temp_v0_19) + 0x18)) = 0xFD100000;
    (*(s32 *)((u8 *)(temp_v0_19) + 0x20)) = 0xE8000000;
    (*(s32 *)((u8 *)(temp_v0_19) + 0x2C)) = 0x07000000;
    (*(s32 *)((u8 *)(temp_v0_19) + 0x30)) = 0xE6000000;
    (*(s32 *)((u8 *)(temp_v0_19) + 0x38)) = 0xF0000000;
    (*(s32 *)((u8 *)(temp_v0_19) + 0x40)) = 0xE7000000;
    D_803276D4 = temp_v0_19 + 7;
    (*(s32 *)((u8 *)(temp_v0_19) + 0x24)) = 0;
    (*(s32 *)((u8 *)(temp_v0_19) + 0x28)) = 0xF5000100;
    (*(s32 *)((u8 *)(temp_v0_19) + 0x34)) = 0;
    (*(s32 *)((u8 *)(temp_v0_19) + 0x3C)) = 0x073FC000;
    (*(s32 *)((u8 *)(temp_v0_19) + 0x44)) = 0;
    D_803276D4 = temp_v0_19 + 8;
    (*(u8 **)((u8 *)(temp_v0_19) + 0x1C)) = &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x30))];
    D_803276D4 = temp_v0_19 + 9;
    gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x30))] + 0x200, 2, 1, 9, 9, 0x20, 0x20, D_auto_803275F8 + 0xEE, 0xD1, 9, 9, 0, 0, D_auto_800742DC, D_auto_800742DC);
    tableSelectMode((u32) sp44);
}
#else
INCLUDE_ASM("span_1000", screenDraw09Menu);
#endif
#include "game/sys_80076000.h"
#include "shared/bt_menu_render.h"
static inline s32 loadRomSpan(u8 *start, u8 *end, u8 *dst) {
    s32 size = end - start;

    cartDmaRead(start, dst, size);
    return size;
}
s32 screenRunLoop(void) {
    s32 size;
    u8 done;

    size = loadRomSpan(D_B04AC150, D_B04AD7E0, D_803DA800);
    arithDecompressBlock(size, D_803DA800, 0x25800, D_803275F4);
    fontInitTable(1);
    do {
        Gfx *cmd;

        flag802E17D0Set();
        flag802E17D0WaitClear();
        done = menuHandleCodeEntryInput();
        frameInitTarget();
        D_803276D4 = D_803276D0 + D_803276D8 * 0x2200;
        screenDraw09Menu(D_803276D8);
        cmd = D_803276D4++;
        gSPEndDisplayList(cmd);
        frameCallList0(D_803276D0 + D_803276D8 * 0x2200);
        D_803276D8 = (D_803276D8 + 1 < 3) ? D_803276D8 + 1 : 0;
        audioSlotsEnableAll();
        frameSubmitFramebuffer();
    } while (!done);
    return 2;
}

/**
 * Take the entered password: restore the progress it holds, or switch on the secret whose code it is.
 */
void passwordApplyProgress(void) {
    s32 level, stage, score, lives, mode, i, j;

    if (passwordDecodeFields(D_80328430, &level, &stage, &score, &lives, &mode)) {
        D_8032843A = 1;
        D_80328440 = 14;
        ((SavedSettings *)D_80134E78)->level = level;
        ((SavedSettings *)D_80134E78)->score = score;
        ((SavedSettings *)D_80134E78)->difficulty = mode;
        ((SavedSettings *)D_80134E78)->stage = stage;
        ((SavedSettings *)D_80134E78)->lives = lives;
        D_auto_80135774 = 1;
        return;
    }
    for (i = 0; i < 14; i++) {
        for (j = 0; j < 10; j++) {
            if (D_80135698[i][j] != D_80328430[j]) {
                break;
            }
            if (j == 9) {
                D_8032843A = 1;
                switch (i) {
                case 0:
                    D_80135760 = 1;
                    break;
                case 1:
                    D_auto_80135765 = 1;
                    break;
                case 2:
                    D_80135763 = 1;
                    break;
                case 3:
                    D_80135760 = 1;
                    D_80135763 = 1;
                    D_auto_80135767 = 1;
                    D_auto_80135761 = 1;
                    break;
                case 4:
                    D_auto_8013576A = 1;
                    break;
                case 5:
                    D_auto_8013576B = 1;
                    break;
                case 6:
                    D_auto_8012579A = 1;
                    D_80135773 = 1;
                    break;
                case 7:
                    D_80135770 = 1;
                    break;
                case 8:
                    D_auto_80135771 = 1;
                    break;
                case 9:
                    D_auto_80135772 = 1;
                    break;
                case 10:
                    D_auto_8012579A = 1;
                    break;
                case 11:
                    D_auto_80135775 = 1;
                    break;
                case 12:
                    D_auto_80135776 = 1;
                    break;
                default:
                    D_8032843A = 0;
                    break;
                }
                D_80328440 = i + 1;
                return;
            }
        }
    }
    D_80328440 = 0;
}
#include "game/sys_80076000.h"
#include "span_1000/code_800abfd0.h"
s32 menuHandleCodeEntryInput(void) {
    s32 count = 0;
    s32 buttons;
    s32 delta;
    s32 toggle;
    s32 input;
    s32 i;
    u8 *p;
    input = menuRepeatUpdate(0, 0);
    toggle = D_80327614 ^ (input & 0x80);
    D_80327614 = toggle;
    buttons = input;
    if (toggle != 0) {
        return 0;
    }
    switch (D_80328424) {
    case 1:
        count = 10;
        break;
    case 2:
        count = 2;
        break;
    case 0:
        count = 11;
        break;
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
    D_80328424 += delta;
    if (D_80328424 < 0) {
        D_80328424 = 2;
    }
    if (D_80328424 >= 3) {
        D_80328424 = 0;
    }
    delta = 0;
    if (buttons & 2) {
        delta = -1;
        soundSlot26Volume6200();
    }
    if (buttons & 4) {
        delta++;
        soundSlot26Volume6200();
    }
    D_80328420 += delta;
    if (D_80328420 < 0) {
        D_80328420 = count - 1;
    }
    if (D_80328420 >= count) {
        D_80328420 = 0;
    }
    if (buttons & 0x50) {
        soundPlaySlot26();
        switch (D_80328424) {
        case 2:
            if (D_80328420 == 0) {
                if (D_80328428 > 0) {
                    D_8032842F[D_80328428] = ' ';
                    D_80328428--;
                }
                D_80328440 = -1;
            } else {
                passwordApplyProgress();
            }
            break;
        case 1:
            if (D_8032843A != 0) {
                i = 9;
                p = &D_80328439;
                D_8032843A = 0;
                D_80328428 = 0;
                do {
                    *p = ' ';
                    i--;
                    p--;
                } while (i >= 0);
            }
            if (D_80328428 < 10) {
                D_80328430[D_80328428++] = D_8013568C[D_80328420];
            }
            break;
        case 0:
            if (D_8032843A != 0) {
                i = 9;
                p = &D_80328439;
                D_8032843A = 0;
                D_80328428 = 0;
                do {
                    *p = ' ';
                    i--;
                    p--;
                } while (i >= 0);
            }
            if (D_80328428 < 10) {
                D_80328430[D_80328428++] = D_80135680[D_80328420];
            }
            break;
        }
    }
    return buttons & 0x20;
}

#include "game/sys_80076000.h"


void passwordEncode(u32 arg0, u8 *arg1) {
    u32 key = arg0 ^ 0xEFF8DF2B;
    u32 check;

    arg1[0] = D_80135778[key >> 28];
    arg1[1] = D_80135778[(key >> 24) & 0xF];
    arg1[2] = D_80135778[(key >> 20) & 0xF];
    arg1[3] = D_80135778[(key >> 16) & 0xF];
    arg1[4] = D_80135778[(key >> 12) & 0xF];
    arg1[5] = D_80135778[(key >> 8) & 0xF];
    arg1[6] = D_80135778[(key >> 4) & 0xF];
    check = (((key * 0x19660D) + 0x5F) & 0xFF) ^ 0xB2;
    arg1[7] = D_80135778[key & 0xF];
    arg1[8] = D_80135778[check >> 4];
    arg1[9] = D_80135778[check & 0xF];
    arg1[10] = 0;
}

s32 passwordDecode(u8 *password, s32 *outValue) {
    s32 value = 0, check = 0;
    s32 i, digit, found;

    if (!password) {
        return -1;
    }
    found = audioStringLength(password);
    if ((u32)found >= 10U) {
        for (i = 0; i < 10; i++) {
            found = 0;
            for (digit = 0; digit < 16; digit++) {
                if (password[i] == D_80135778[digit]) {
                    if (i < 8) {
                        value += (u32)digit << ((7 - i) * 4);
                    } else {
                        check += digit << ((9 - i) * 4);
                    }
                    found = 1;
                }
            }
            if (!found) {
                return -1;
            }
        }
        check ^= 0xB2;
        if (check == ((value * 0x19660DU + 0x5F) & 0xFF)) {
            *outValue = value ^ 0xEFF8DF2B;
            return 0;
        }
    }
    return -1;
}
#include "shared/bt_span_1000_code_800d1ad0.h"
#include "game/sys_80076000.h"


u32 bitsToggleStride(u32 arg0, s32 arg1, s32 arg2) {
    u32 var_a0;
    u32 var_a1;

    var_a0 = arg0;
    if ((var_a0 >> arg1) & 1) {
        var_a1 = arg1 + arg2;
        if (var_a1 < 0x20U) {
            do {
                var_a0 ^= 1 << var_a1;
                var_a1 += arg2;
            } while (var_a1 < 0x20U);
        }
    }
    return var_a0;
}

u32 bitsXorStrideTable(u32 value)
{
    u32 bit;
    s32 i;
    s32 start;
    s32 stride;
    for (i = 0; i < 16; i++) {
        start = D_8013578C[i].start;
        stride = D_8013578C[i].stride;
        if ((value >> start) & 1) {
            for (bit = start + stride; bit < 32; bit += stride) {
                value ^= 1 << bit;
            }
        }
    }
    return value;
}

u32 bitsXorStrideTableInverse(u32 value)
{
    u32 one = 1;
    s32 offset;
    u32 bit;
    s32 stride;
    u32 result;
    for (offset = 15; offset >= 0; offset--) {
        result = value;
        bit = D_8013578C[offset].start;
        stride = D_8013578C[offset].stride;
        if ((result >> bit) & 1) {
            for (bit += stride; bit < 32; bit += stride) {
                result ^= one << bit;
            }
        }
        value = result;
    }
    return value;
}

#ifdef NON_MATCHING
void passwordFormatForLevel(s32 level, s32 score, s32 time, s32 mode, s32 flags, char *out) {
    u32 packed;

    if (level == -1) {
        formatString(out, time > 1750000 ? D_80074314 : D_80074320);
        return;
    }
    if (time > 32767000) {
        time = 32767000;
    }
    if (score >= 64) {
        score = 63;
    }
    packed = ((u32)mode << 28) + ((u32)flags << 26) + ((u32)(time / 1000) << 11)
           + ((u32)score << 5) + level;
    passwordEncode(bitsXorStrideTable(packed), (u8 *)out);
}
#else
INCLUDE_ASM("span_1000", passwordFormatForLevel);
#endif
#include "shared/bt_span_1000_code_800d1ad0.h"
#include "game/sys_80076000.h"
#include "sdk/format_calls.h"

static inline s32 decodePassword(unsigned char *password, u32 *outValue)
{
    s32 value = 0;
    s32 check = 0;
    s32 i;
    s32 digit;
    s32 found;

    if (password == 0) {
        return -1;
    }
    if ((u32)audioStringLength(password) < 10) {
        return -1;
    }
    for (i = 0; i < 10; i++) {
        found = 0;
        for (digit = 0; digit < 16; digit++) {
            if ((u8)password[i] == D_80135778[digit]) {
                if (i < 8) {
                    value += digit << ((7 - i) * 4);
                    found = 1;
                } else {
                    check += digit << ((9 - i) * 4);
                    found = 1;
                }
            }
        }
        if (!found) {
            return -1;
        }
    }
    check ^= 0xB2;
    if (check != ((value * 0x19660D + 0x5F) & 0xFF)) {
        return -1;
    }
    *outValue = value ^ 0xEFF8DF2B;
    return 0;
}
static inline u32 unpropagateBitStrideTable(u32 value)
{
    u32 one = 1;
    s32 offset;
    u32 bit;
    s32 stride;
    u32 result;

    for (offset = 15; offset >= 0; offset--) {
        result = value;
        bit = D_8013578C[offset].start;
        stride = D_8013578C[offset].stride;
        if ((result >> bit) & 1) {
            for (bit += stride; bit < 32; bit += stride) {
                result ^= one << bit;
            }
        }
        value = result;
    }
    return value;
}
s32 passwordDecodeFields(unsigned char *code, s32 *level, s32 *stage, s32 *score, s32 *lives, s32 *mode) {
    u32 value;
    s32 n;

    if (decodePassword(code, &value) < 0) {
        goto fail;
    }
    value = unpropagateBitStrideTable(value);
    n = value & 0x1F;
    *level = n;
    if (n >= 18) {
        goto fail;
    }
    if (n < 2) {
        goto fail;
    }
    *stage = (value >> 5) & 0x3F;
    *score = ((value >> 11) & 0x7FFF) * 1000;
    *mode = (value >> 26) & 3;
    *lives = value >> 28;
    if (*mode == 3) {
        goto fail;
    }
    if (*lives >= 10) {
        goto fail;
    }
    if (*lives < 0) {
        goto fail;
    }
    return 1;
fail:
    return 0;
}

INCLUDE_DATA("span_1000", D_800DD798);
