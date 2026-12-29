#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "game/cart_boot.h"
#include "game/saved_settings.h"
#include "shared/bt_span_1000_code_800f29f0.h"
#include "include_asm.h"
#include "game/menu_graphics.h"
#include <ultra64.h>
#include "span_1000/code_800abfd0.h"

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
    temp_f20 = 1.0f;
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
    temp_f20_2 = 1.0f;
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
            temp_t0_2[3].words.w1 = 0x07000000;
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
            gfxSetTextRenderState((Gfx **) &D_803276D4);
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
    temp_f20_3 = 1.0f;
    temp_v0_14->words.w0 = 0xFCFFFFFF;
    temp_v0_14->words.w1 = 0xFFFCF279;
    (*(s32 *)((u8 *)(temp_v0_14) + 8)) = 0xBA000E02;
    temp_v0_14[1].words.w1 = 0x8000;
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
    gfxSetTextRenderState((Gfx **) &D_803276D4);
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
        temp_v0_15[1].words.w1 = 0x8000;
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
        gfxSetTextRenderState((Gfx **) &D_803276D4);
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
    temp_v0_24[1].words.w1 = 0x8000;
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

static inline s32 menuWrap(s32 value, s32 count) {
    if (value < 0) {
        value = count - 1;
    }
    return value < count ? value : 0;
}

/**
 * Read the pads on the tank choice screen: pick a tank for each player and computer player and mark it ready.
 * @return TODO
 */
u8 menuSelectionHandleInput(void) {
    s32 buttons = menuRepeatUpdate(0, 0);
    s32 player;
    s32 target;
    s32 step;
    s32 choice;

    D_80327614 ^= buttons & 0x80;
    if (D_80327614) {
        return 0;
    }
    for (player = 0; player < D_80134E58; player++) {
        if (player) {
            buttons = menuRepeatUpdate(player, 0);
        }
        step = 0;
        if (!D_80327F20[player]) {
            if (!player) {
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
            }
            target = player;
            if (D_80327F3C != -2 && !player) {
                target = D_80327F3C;
            }
            if (buttons & 1) {
                D_80327F10[target] = -D_80327F10[target];
            }
            if (buttons & 8) {
                D_80327F10[target] = -D_80327F10[target];
            }
            step -= (buttons & 2) > 0;
            step += (buttons & 4) > 0;
            D_80134010[target] += step;
            if (!D_80135773 && D_80134010[target] == 1) {
                D_80134010[target] = step + 1;
            }
            D_80134010[target] = menuWrap(D_80134010[target], 10);
            loadMenuAssetOnce(D_80134010[target]);
        }
        if (buttons & 0x10) {
            D_80327F20[player] ^= 1;
        }
        if (!player && (buttons & 0x20)) {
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
