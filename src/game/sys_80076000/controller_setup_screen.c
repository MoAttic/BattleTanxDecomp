#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800e9538.h"
#include "game/cart_boot.h"
#include "include_asm.h"

INCLUDE_DATA("span_1000", D_800D9074);

#include "shared/bt_menu_render.h"
#include "shared/bt_records.h"
#include "shared/bt_externs.h"
#include "game/score_display.h"

void menuDrawKindText(s32 kind) {
    char buffer[32];

    switch (kind) {
    case 0: formatString(buffer, D_80073DBC); break;
    case 1: formatString(buffer, D_80073DD0); break;
    case 2: formatString(buffer, D_80073DE4); break;
    case 3: formatString(buffer, D_80073E00); break;
    case 4: formatString(buffer, D_80073E20); break;
    case 5: formatString(buffer, D_80073E3C); break;
    case 6: formatString(buffer, D_80073E50); break;
    case 7: formatString(buffer, D_80073E68); break;
    case 8: formatString(buffer, D_80073E84); break;
    case 9: formatString(buffer, D_80073EA0); break;
    case 10:
    case 11:
    case 12:
    case 13:
        formatString(buffer, D_80073EBC);
        break;
    default:
        formatString(buffer, D_80073ED4);
        break;
    }
    textSetPosition(0x2E, 0x56);
    textDrawString((s32 *)&D_8037A174, buffer);
}

#ifdef NON_MATCHING
void hudDrawBonusTally(s32 tick, s32 kind, s32 points, s32 bonus, s32 level, s32 time, s32 mode) {
    s32 exact, offset, phase, count;
    s32 *message;

    if (tick == 0) {
        menuSetListBounds(points, bonus);
    }
    phase = rangeTableFind(tick, points, bonus, &exact, &offset);
    menuDrawTitledValue(level, points + bonus - 1, time, mode);
    if (phase < 2) {
        return;
    }
    if (phase <= 3) {
        if (exact) {
            soundPlayEffectSlot(0x26, 0);
        }
        menuDrawNumber(kind);
        if (phase == 3) {
            menuDrawLabel800D3CD4();
        }
        return;
    }
    if (phase == 5 || phase == 6) {
        textSetColor(255, 255, 255, 255);
        textSetPosition(46, 106);
        textDrawString((s32 *)&D_8037A174, &D_80073CA8);
    }
    menuDrawNumber(kind);
    menuDrawKindText(kind);
    if (phase == 6) {
        count = offset / 6;
        if (count > points) {
            count = points;
        } else if (offset && offset == count * 6) {
            soundPlayEffectSlot(1, 0);
        }
        hudSetupResultsRenderState(count);
    } else if (phase >= 7) {
        message = phase == 8 ? &D_80073CBC : (bonus ? &D_80073CC8 : &D_80073CDC);
        textSetColor(255, 255, 255, 255);
        textSetPosition(46, 106);
        textDrawString((s32 *)&D_8037A174, message);
        count = bonus;
        if (phase == 7) {
            count = offset / 40;
            if (count > bonus) {
                count = bonus;
            } else if (offset && offset == count * 40) {
                soundPlayEffectSlot(3, 0);
            }
        }
        hudSetupResultsRenderState(points + count);
    }
}
#else
INCLUDE_ASM("span_1000", hudDrawBonusTally);
#endif
INCLUDE_ASM("span_1000", func_800D4408);

#include "shared/bt_span_1000_code_80094704.h"

void controllerInitBindings(void) {
    typedef struct ControllerPreset {
        u32 words[17];
    } ControllerPreset;
    s32 player;
    ControllerPreset *presets;
    u8 *selected;

    player = 0;
    selected = D_803283B8;
    presets = (ControllerPreset *)D_803282A8;
    do {
        D_803282A0[player] = *selected = returnZero80096760();
        *presets = *(ControllerPreset *)controllerGetPreset(*selected);
        selected++;
        presets++;
    } while (++player < 4);
}
void screenLoadImage5(void) {
    u32 temp_s0;

    temp_s0 = &D_auto_B04B1300 - D_B04AD7E0;
    cartDmaRead(D_B04AD7E0, D_803DA800, temp_s0);
    arithDecompressBlock(temp_s0, D_803DA800, 0x25800U, D_803275F4);
    D_auto_80328290[3] = 0xA;
    D_auto_80328290[2] = 0xA;
    D_auto_80328290[1] = 0xA;
    D_auto_80328290[0] = 0xA;
}
#ifdef NON_MATCHING
s32 textDrawStringRightAligned(Gfx **, s32 *, s32, s32);

s32 controllerSetupScreenDraw(s32 unused) {
    s32 sp44;
    s32 sp4C;
    s32 sp54;
    u32 sp5C;
    s32 sp64;
    s32 sp6C;
    s32 sp74;
    s32 sp7C;
    s32 sp84;
    s32 sp8C;
    s32 spB4;
    s32 spBC;
    Gfx *temp_t0;
    Gfx *temp_t0_2;
    Gfx *temp_v0;
    Gfx *temp_v0_10;
    Gfx *temp_v0_11;
    Gfx *temp_v0_12;
    Gfx *temp_v0_2;
    Gfx *temp_v0_3;
    Gfx *temp_v0_4;
    Gfx *temp_v0_5;
    Gfx *temp_v0_6;
    Gfx *temp_v0_7;
    Gfx *temp_v0_8;
    Gfx *temp_v0_9;
    Gfx *temp_v1_2;
    Gfx *temp_v1_3;
    Gfx *temp_v1_4;
    Gfx *temp_v1_5;
    s32 *var_s0;
    f32 temp_f20;
    f32 temp_f20_2;
    s32 *temp_a0;
    s32 *temp_a0_2;
    s32 *temp_v1;
    s32 temp_a1;
    s32 temp_fp;
    s32 temp_s1;
    s32 temp_s3;
    s32 temp_s3_2;
    s32 temp_t6;
    s32 var_a0;
    s32 var_a1;
    s32 var_fp;
    s32 var_s1;
    s32 var_s1_2;
    s32 var_s2;
    s32 var_s2_2;
    s32 var_s7;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v1;
    u32 var_v1_2;
    u8 *var_s5;

    sp5C = 0xFCFFFFFF;
    temp_s3 = D_auto_803275F8 & ((s32) ~D_auto_803275F8 >> 0x1F);
    temp_v0 = D_803276D4;
    sp4C = *(s32 *)((u8 *)&D_auto_80135044 + (D_80126714 * 4));
    temp_v0->words.w0 = 0xE7000000;
    temp_v0->words.w1 = 0;
    (*(s32 *)((u8 *)(temp_v0) + 8)) = 0xBA001402;
    (*(u8 **)((u8 *)(temp_v0) + 0xC)) = NULL;
    D_803276D4 = temp_v0 + 5;
    (*(s32 *)((u8 *)(temp_v0) + 0x14)) = 0xFFFCF279;
    (*(s32 *)((u8 *)(temp_v0) + 0x18)) = 0xB900031D;
    (*(s32 *)((u8 *)(temp_v0) + 0x1C)) = 0x0F0A4000;
    (*(s32 *)((u8 *)(temp_v0) + 0x20)) = 0xBA001301;
    (*(s32 *)((u8 *)(temp_v0) + 0x24)) = 0;
    (*(s32 *)((u8 *)(temp_v0) + 0x10)) = 0xFCFFFFFF;
    D_803276D4 = temp_v0 + 8;
    (*(s32 *)((u8 *)(temp_v0) + 0x3C)) = 0xC00;
    (*(s32 *)((u8 *)(temp_v0) + 0x28)) = 0xBA001001;
    (*(s32 *)((u8 *)(temp_v0) + 0x2C)) = 0;
    (*(s32 *)((u8 *)(temp_v0) + 0x30)) = 0xBA000C02;
    (*(s32 *)((u8 *)(temp_v0) + 0x34)) = 0;
    (*(s32 *)((u8 *)(temp_v0) + 0x38)) = 0xBA000903;
    (*(s32 *)((u8 *)(temp_v0) + 0x40)) = 0xBA000E02;
    (*(s32 *)((u8 *)(temp_v0) + 0x44)) = 0x8000;
    D_803276D4 = temp_v0 + 9;
    gfxAppendFilledRect(&D_803276D4, temp_s3, 0x46, D_auto_803275F8 + 0x140, 0xAA, 0, 0, 0, 0xFF);
    temp_t0 = D_803276D4;
    sp54 = tableSelectMode(0U);
    D_803276D4 = temp_t0 + 1;
    temp_t0->words.w0 = 0xFCFFFFFF;
    temp_t0->words.w1 = 0xFFFCF279;
    D_803276D4 = temp_t0 + 2;
    (*(s32 *)((u8 *)(temp_t0) + 8)) = 0xBA000E02;
    (*(s32 *)((u8 *)(temp_t0) + 0xC)) = 0x8000;
    if (D_auto_80327674 != 0) {
        (*(s32 *)((u8 *)(temp_t0) + 0x10)) = 0xFD100000;
        (*(s32 *)((u8 *)(temp_t0) + 0x18)) = 0xE8000000;
        (*(s32 *)((u8 *)(temp_t0) + 0x24)) = 0x07000000;
        (*(s32 *)((u8 *)(temp_t0) + 0x28)) = 0xE6000000;
        (*(s32 *)((u8 *)(temp_t0) + 0x34)) = 0x073FC000;
        (*(s32 *)((u8 *)(temp_t0) + 0x30)) = 0xF0000000;
        D_803276D4 = temp_t0 + 8;
        (*(s32 *)((u8 *)(temp_t0) + 0x1C)) = 0;
        (*(s32 *)((u8 *)(temp_t0) + 0x20)) = 0xF5000100;
        (*(s32 *)((u8 *)(temp_t0) + 0x2C)) = 0;
        (*(s32 *)((u8 *)(temp_t0) + 0x38)) = 0xE7000000;
        (*(s32 *)((u8 *)(temp_t0) + 0x3C)) = 0;
        (*(u8 **)((u8 *)(temp_t0) + 0x14)) = &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x38))];
        gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x38))] + 0x200, 2, 1, 0x140, 0x46, 0x20, 0x20, 0, 0, 0x140, 0x46, 0, 0, D_80074044, D_80074044);
    }
    sp64 = 0xF5000100;
    temp_v0_2 = D_803276D4;
    temp_f20 = D_auto_80074048;
    sp6C = 0x073FC000;
    temp_v0_2->words.w0 = 0xB900031D;
    temp_v0_2->words.w1 = 0x504240;
    (*(s32 *)((u8 *)(temp_v0_2) + 8)) = 0xFD100000;
    (*(s32 *)((u8 *)(temp_v0_2) + 0x10)) = 0xE8000000;
    (*(u8 **)((u8 *)(temp_v0_2) + 0x14)) = NULL;
    (*(u8 **)((u8 *)(temp_v0_2) + 0x1C)) = (u8 *)0x07000000;
    (*(s32 *)((u8 *)(temp_v0_2) + 0x20)) = 0xE6000000;
    (*(s32 *)((u8 *)(temp_v0_2) + 0x24)) = 0;
    (*(s32 *)((u8 *)(temp_v0_2) + 0x28)) = 0xF0000000;
    (*(s32 *)((u8 *)(temp_v0_2) + 0x18)) = 0xF5000100;
    (*(u8 **)((u8 *)(temp_v0_2) + 0xC)) = &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x3C))];
    D_803276D4 = temp_v0_2 + 5;
    (*(s32 *)((u8 *)(temp_v0_2) + 0x34)) = 0;
    D_803276D4 = temp_v0_2 + 6;
    (*(s32 *)((u8 *)(temp_v0_2) + 0x2C)) = 0x073FC000;
    (*(s32 *)((u8 *)(temp_v0_2) + 0x30)) = 0xE7000000;
    D_803276D4 = temp_v0_2 + 7;
    gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x3C))] + 0x200, 2, 1, 0x140, 0xB7, 0x20, 0x20, D_auto_803275F8, 0x39, 0x140, 0xB7, 0, 0, temp_f20, temp_f20);
    tableSelectMode((u32) sp54);
    temp_v0_3 = D_803276D4;
    temp_v0_3->words.w0 = 0xFD100000;
    (*(s32 *)((u8 *)(temp_v0_3) + 8)) = 0xE8000000;
    (*(u8 **)((u8 *)(temp_v0_3) + 0xC)) = NULL;
    (*(u8 **)((u8 *)(temp_v0_3) + 0x14)) = (u8 *)0x07000000;
    (*(s32 *)((u8 *)(temp_v0_3) + 0x18)) = 0xE6000000;
    (*(u8 **)((u8 *)(temp_v0_3) + 0x1C)) = NULL;
    (*(s32 *)((u8 *)(temp_v0_3) + 0x20)) = 0xF0000000;
    (*(s32 *)((u8 *)(temp_v0_3) + 0x10)) = 0xF5000100;
    temp_v0_3->words.w1 = (u32) &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x5C))];
    D_803276D4 = temp_v0_3 + 4;
    (*(s32 *)((u8 *)(temp_v0_3) + 0x2C)) = 0;
    D_803276D4 = temp_v0_3 + 5;
    (*(s32 *)((u8 *)(temp_v0_3) + 0x24)) = 0x073FC000;
    (*(s32 *)((u8 *)(temp_v0_3) + 0x28)) = 0xE7000000;
    D_803276D4 = temp_v0_3 + 6;
    gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x5C))] + 0x200, 2, 1, 0x105, 0x1D, 0x20, 0x20, D_auto_803275F8 + 0x1D, 0x16, 0x105, 0x1D, 0, 0, temp_f20, temp_f20);
    temp_fp = sp4C + 0x1E;
    gfxAppendFilledRect(&D_803276D4, temp_s3 + temp_fp, 0x45, (D_80126714 * 0x41) + 4, 0x99, 0, 0, 0, 0x80);
    temp_v0_4 = D_803276D4;
    temp_v0_4->words.w0 = sp5C;
    temp_v0_4->words.w1 = 0xFFFCF279;
    (*(s32 *)((u8 *)(temp_v0_4) + 8)) = 0xBA000E02;
    (*(u8 **)((u8 *)(temp_v0_4) + 0xC)) = (u8 *)0x8000;
    (*(s32 *)((u8 *)(temp_v0_4) + 0x10)) = 0xFD100000;
    (*(s32 *)((u8 *)(temp_v0_4) + 0x18)) = 0xE8000000;
    (*(u8 **)((u8 *)(temp_v0_4) + 0x1C)) = NULL;
    (*(s32 *)((u8 *)(temp_v0_4) + 0x24)) = 0x07000000;
    (*(s32 *)((u8 *)(temp_v0_4) + 0x28)) = 0xE6000000;
    (*(s32 *)((u8 *)(temp_v0_4) + 0x2C)) = 0;
    (*(s32 *)((u8 *)(temp_v0_4) + 0x30)) = 0xF0000000;
    (*(s32 *)((u8 *)(temp_v0_4) + 0x20)) = 0xF5000100;
    (*(s32 *)((u8 *)(temp_v0_4) + 0x3C)) = 0;
    (*(u8 **)((u8 *)(temp_v0_4) + 0x14)) = &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x30))];
    (*(s32 *)((u8 *)(temp_v0_4) + 0x34)) = 0x073FC000;
    (*(s32 *)((u8 *)(temp_v0_4) + 0x38)) = 0xE7000000;
    D_803276D4 = temp_v0_4 + 8;
    gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x30))] + 0x200, 2, 1, 5, 0x83, 0x20, 0x20, D_auto_803275F8 + (sp4C + 0x5E), 0x57, 5, 0x83, 0, 0, temp_f20, temp_f20);
    temp_v0_5 = D_803276D4;
    temp_v0_5->words.w0 = 0xFD100000;
    (*(s32 *)((u8 *)(temp_v0_5) + 8)) = 0xE8000000;
    (*(u8 **)((u8 *)(temp_v0_5) + 0xC)) = NULL;
    (*(u8 **)((u8 *)(temp_v0_5) + 0x14)) = (u8 *)0x07000000;
    (*(s32 *)((u8 *)(temp_v0_5) + 0x18)) = 0xE6000000;
    (*(u8 **)((u8 *)(temp_v0_5) + 0x1C)) = NULL;
    (*(s32 *)((u8 *)(temp_v0_5) + 0x20)) = 0xF0000000;
    (*(s32 *)((u8 *)(temp_v0_5) + 0x10)) = 0xF5000100;
    (*(s32 *)((u8 *)(temp_v0_5) + 0x2C)) = 0;
    temp_v0_5->words.w1 = (u32) &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x2C))];
    (*(s32 *)((u8 *)(temp_v0_5) + 0x24)) = 0x073FC000;
    (*(s32 *)((u8 *)(temp_v0_5) + 0x28)) = 0xE7000000;
    D_803276D4 = temp_v0_5 + 6;
    gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x2C))] + 0x200, 2, 1, 5, 0x83, 0x20, 0x20, D_auto_803275F8 + temp_fp, 0x57, 5, 0x83, 0, 0, temp_f20, temp_f20);
    temp_v0_6 = D_803276D4;
    temp_v0_6->words.w0 = 0xFD100000;
    (*(s32 *)((u8 *)(temp_v0_6) + 8)) = 0xE8000000;
    (*(u8 **)((u8 *)(temp_v0_6) + 0xC)) = NULL;
    (*(u8 **)((u8 *)(temp_v0_6) + 0x14)) = (u8 *)0x07000000;
    (*(s32 *)((u8 *)(temp_v0_6) + 0x18)) = 0xE6000000;
    (*(u8 **)((u8 *)(temp_v0_6) + 0x1C)) = NULL;
    (*(s32 *)((u8 *)(temp_v0_6) + 0x20)) = 0xF0000000;
    (*(s32 *)((u8 *)(temp_v0_6) + 0x10)) = 0xF5000100;
    (*(s32 *)((u8 *)(temp_v0_6) + 0x2C)) = 0;
    temp_v0_6->words.w1 = (u32) &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x28))];
    (*(s32 *)((u8 *)(temp_v0_6) + 0x24)) = 0x073FC000;
    (*(s32 *)((u8 *)(temp_v0_6) + 0x28)) = 0xE7000000;
    D_803276D4 = temp_v0_6 + 6;
    gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x28))] + 0x200, 2, 1, 0x45, 5, 0x20, 0x20, D_auto_803275F8 + temp_fp, 0xDA, 0x45, 5, 0, 0, temp_f20, temp_f20);
    temp_v0_7 = D_803276D4;
    temp_v0_7->words.w0 = 0xFD100000;
    (*(s32 *)((u8 *)(temp_v0_7) + 8)) = 0xE8000000;
    (*(u8 **)((u8 *)(temp_v0_7) + 0xC)) = NULL;
    (*(s32 *)((u8 *)(temp_v0_7) + 0x10)) = 0xF5000100;
    (*(u8 **)((u8 *)(temp_v0_7) + 0x14)) = (u8 *)0x07000000;
    (*(s32 *)((u8 *)(temp_v0_7) + 0x18)) = 0xE6000000;
    (*(u8 **)((u8 *)(temp_v0_7) + 0x1C)) = NULL;
    (*(s32 *)((u8 *)(temp_v0_7) + 0x20)) = 0xF0000000;
    (*(s32 *)((u8 *)(temp_v0_7) + 0x24)) = 0x073FC000;
    (*(s32 *)((u8 *)(temp_v0_7) + 0x28)) = 0xE7000000;
    (*(s32 *)((u8 *)(temp_v0_7) + 0x2C)) = 0;
    temp_v0_7->words.w1 = (u32) &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x34))];
    D_803276D4 = temp_v0_7 + 6;
    gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x34))] + 0x200, 2, 1, 0x45, 0x12, 0x20, 0x20, D_auto_803275F8 + temp_fp, 0x45, 0x45, 0x12, 0, 0, temp_f20, temp_f20);
    sp44 = 0;
    if (D_80126714 > 0) {
        sp74 = 0xF5000100;
        sp7C = 0x073FC000;
        var_s5 = D_803283B8;
        var_fp = 0;
        var_s7 = 0;
        spB4 = 0;
        sp84 = sp4C + 4;
        spBC = 0x1E;
        do {
            temp_t0_2 = D_803276D4;
            D_803276D4 = temp_t0_2 + 2;
            temp_t0_2->words.w0 = 0xFCFFFFFF;
            temp_t0_2->words.w1 = 0xFFFCF279;
            (*(s32 *)((u8 *)(temp_t0_2) + 8)) = 0xBA000E02;
            (*(s32 *)((u8 *)(temp_t0_2) + 0xC)) = 0x8000;
            if (sp44 > 0) {
                temp_v1 = var_s7 + &D_80134FF0;
                (*(s32 *)((u8 *)(temp_t0_2) + 0x10)) = 0xFD100000;
                (*(s32 *)((u8 *)(temp_t0_2) + 0x18)) = 0xE8000000;
                (*(s32 *)((u8 *)(temp_t0_2) + 0x1C)) = 0;
                (*(s32 *)((u8 *)(temp_t0_2) + 0x2C)) = 0;
                (*(s32 *)((u8 *)(temp_t0_2) + 0x20)) = sp74;
                (*(s32 *)((u8 *)(temp_t0_2) + 0x24)) = 0x07000000;
                (*(s32 *)((u8 *)(temp_t0_2) + 0x28)) = 0xE6000000;
                (*(s32 *)((u8 *)(temp_t0_2) + 0x30)) = 0xF0000000;
                (*(s32 *)((u8 *)(temp_t0_2) + 0x3C)) = 0;
                (*(u8 **)((u8 *)(temp_t0_2) + 0x14)) = &D_803275F4[*((*temp_v1 * 4) + D_803275F4)];
                (*(s32 *)((u8 *)(temp_t0_2) + 0x34)) = sp7C;
                (*(s32 *)((u8 *)(temp_t0_2) + 0x38)) = 0xE7000000;
                D_803276D4 = temp_t0_2 + 8;
                gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[*((*temp_v1 * 4) + D_803275F4)] + 0x200, 2, 1, 0x41, 0x12, 0x20, 0x20, D_auto_803275F8 + spBC + sp84, 0x45, 0x41, 0x12, 0, 0, temp_f20, temp_f20);
                temp_v1_2 = D_803276D4;
                temp_a0 = var_s7 + &D_auto_80135000;
                temp_v1_2->words.w0 = 0xFD100000;
                (*(s32 *)((u8 *)(temp_v1_2) + 8)) = 0xE8000000;
                (*(u8 **)((u8 *)(temp_v1_2) + 0xC)) = NULL;
                (*(u8 **)((u8 *)(temp_v1_2) + 0x1C)) = NULL;
                (*(s32 *)((u8 *)(temp_v1_2) + 0x10)) = sp74;
                (*(u8 **)((u8 *)(temp_v1_2) + 0x14)) = (u8 *)0x07000000;
                (*(s32 *)((u8 *)(temp_v1_2) + 0x18)) = 0xE6000000;
                (*(s32 *)((u8 *)(temp_v1_2) + 0x20)) = 0xF0000000;
                (*(s32 *)((u8 *)(temp_v1_2) + 0x2C)) = 0;
                temp_v1_2->words.w1 = (u32) &D_803275F4[*((*temp_a0 * 4) + D_803275F4)];
                (*(s32 *)((u8 *)(temp_v1_2) + 0x24)) = sp7C;
                (*(s32 *)((u8 *)(temp_v1_2) + 0x28)) = 0xE7000000;
                D_803276D4 = temp_v1_2 + 6;
                gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[*((*temp_a0 * 4) + D_803275F4)] + 0x200, 2, 1, 5, 0x83, 0x20, 0x20, D_auto_803275F8 + (var_fp + 0x5E) + sp4C, 0x57, 5, 0x83, 0, 0, temp_f20, temp_f20);
                temp_v1_3 = D_803276D4;
                temp_a0_2 = var_s7 + &D_auto_80135010;
                temp_v1_3->words.w0 = 0xFD100000;
                (*(s32 *)((u8 *)(temp_v1_3) + 8)) = 0xE8000000;
                (*(u8 **)((u8 *)(temp_v1_3) + 0xC)) = NULL;
                (*(u8 **)((u8 *)(temp_v1_3) + 0x1C)) = NULL;
                (*(s32 *)((u8 *)(temp_v1_3) + 0x10)) = sp74;
                (*(u8 **)((u8 *)(temp_v1_3) + 0x14)) = (u8 *)0x07000000;
                (*(s32 *)((u8 *)(temp_v1_3) + 0x18)) = 0xE6000000;
                (*(s32 *)((u8 *)(temp_v1_3) + 0x20)) = 0xF0000000;
                (*(s32 *)((u8 *)(temp_v1_3) + 0x2C)) = 0;
                temp_v1_3->words.w1 = (u32) &D_803275F4[*((*temp_a0_2 * 4) + D_803275F4)];
                (*(s32 *)((u8 *)(temp_v1_3) + 0x24)) = sp7C;
                (*(s32 *)((u8 *)(temp_v1_3) + 0x28)) = 0xE7000000;
                D_803276D4 = temp_v1_3 + 6;
                gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[*((*temp_a0_2 * 4) + D_803275F4)] + 0x200, 2, 1, 0x41, 5, 0x20, 0x20, D_auto_803275F8 + spBC + sp84, 0xDA, 0x41, 5, 0, 0, temp_f20, temp_f20);
            }
            temp_v1_4 = D_803276D4;
            temp_v1_4->words.w0 = 0xFD100000;
            (*(s32 *)((u8 *)(temp_v1_4) + 8)) = 0xE8000000;
            (*(u8 **)((u8 *)(temp_v1_4) + 0xC)) = NULL;
            (*(u8 **)((u8 *)(temp_v1_4) + 0x1C)) = NULL;
            (*(s32 *)((u8 *)(temp_v1_4) + 0x10)) = sp74;
            (*(u8 **)((u8 *)(temp_v1_4) + 0x14)) = (u8 *)0x07000000;
            (*(s32 *)((u8 *)(temp_v1_4) + 0x18)) = 0xE6000000;
            (*(s32 *)((u8 *)(temp_v1_4) + 0x20)) = 0xF0000000;
            temp_v1_4->words.w1 = (u32) &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x60))];
            D_803276D4 = temp_v1_4 + 4;
            (*(s32 *)((u8 *)(temp_v1_4) + 0x2C)) = 0;
            D_803276D4 = temp_v1_4 + 5;
            (*(s32 *)((u8 *)(temp_v1_4) + 0x24)) = sp7C;
            (*(s32 *)((u8 *)(temp_v1_4) + 0x28)) = 0xE7000000;
            D_803276D4 = temp_v1_4 + 6;
            gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x60))] + 0x200, 2, 1, 0x3D, 0xD, 0x20, 0x20, var_fp + (sp4C + 0x22) + D_auto_803275F8, (D_auto_80328290[var_s7] * 0xC) + 0x56, 0x3D, 0xD, 0, 0, temp_f20, temp_f20);
            var_s2 = 0;
            var_s1 = 0x58;
            if (D_80135034[*var_s5] > 0) {
                do {
                    var_a0 = var_s2;
                    var_v1 = 0;
                    var_v0_2 = 0 & 0xFF;
loop_9:
                    if (((u32) *((var_v0_2 * 4) + (spB4 + D_803282A8)) > 0xFFFFFU) || (var_a0 -= 1, var_v0_2 = var_v1 & 0xFF, (var_a0 != -1))) {
                        var_v1 += 1;
                        var_v0_2 = var_v1 & 0xFF;
                        if ((u32) (var_v1 & 0xFF) < 0x11U) {
                            goto loop_9;
                        }
                    }
                    var_v1_2 = *((var_v0_2 * 4) + (spB4 + D_803282A8));
                    var_a1 = 1;
                    if (var_v1_2 == 0) {
                        var_a1 = 0;
                    } else {
loop_15:
                        var_v1_2 = var_v1_2 >> 1;
                        if (!(var_v1_2 & 1)) {
                            var_a1 += 1;
                            goto loop_15;
                        }
                    }
                    temp_v1_5 = D_803276D4;
                    temp_a1 = var_a1 & 0xFF;
                    D_803276D4 = temp_v1_5 + 1;
                    temp_v1_5->words.w0 = 0xFD100000;
                    (*(s32 *)((u8 *)(temp_v1_5) + 8)) = 0xE8000000;
                    (*(s32 *)((u8 *)(temp_v1_5) + 0xC)) = 0;
                    (*(s32 *)((u8 *)(temp_v1_5) + 0x1C)) = 0;
                    (*(s32 *)((u8 *)(temp_v1_5) + 0x10)) = sp74;
                    (*(s32 *)((u8 *)(temp_v1_5) + 0x14)) = 0x07000000;
                    (*(s32 *)((u8 *)(temp_v1_5) + 0x18)) = 0xE6000000;
                    (*(s32 *)((u8 *)(temp_v1_5) + 0x20)) = 0xF0000000;
                    D_803276D4 = temp_v1_5 + 6;
                    (*(s32 *)((u8 *)(temp_v1_5) + 0x2C)) = 0;
                    temp_v1_5->words.w1 = (u32) &D_803275F4[*((*(u8 *)((u8 *)&D_auto_80135020 + temp_a1) * 4) + D_803275F4)];
                    (*(s32 *)((u8 *)(temp_v1_5) + 0x24)) = sp7C;
                    (*(s32 *)((u8 *)(temp_v1_5) + 0x28)) = 0xE7000000;
                    gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[*((*(u8 *)((u8 *)&D_auto_80135020 + temp_a1) * 4) + D_803275F4)] + 0x200, 2, 1, 9, 9, 0x20, 0x20, var_fp + (sp4C + 0x55) + D_auto_803275F8, var_s1, 9, 9, 0, 0, temp_f20, temp_f20);
                    var_s2 += 1;
                    var_s1 += 0xC;
                } while (var_s2 < D_80135034[*var_s5]);
            }
            var_s1_2 = 0x58;
            gfxSetTextRenderState((Unknown800AB128 **) &D_803276D4);
            tableSelectIndex(1);
            textSetColor(0xFF, 0xFF, 0xFF, 0xFF);
            temp_s3_2 = sp4C + var_fp + 0x23;
            var_s2_2 = 0;
            if (D_80135034[*var_s5] > 0) {
                var_s0 = &D_80135058;
                do {
                    textSetPosition(temp_s3_2 + D_auto_803275F8, var_s1_2);
                    textDrawString((s32 *) &D_803276D4, (*var_s5 * 0x63) + var_s0);
                    var_s1_2 += 0xC;
                    var_s2_2 += 1;
                    var_s0 += 0xB;
                } while (var_s2_2 < D_80135034[*var_s5]);
            }
            temp_s1 = var_s1_2 + ((9 - var_s2_2) * 0xC);
            textSetPosition(temp_s3_2 + D_auto_803275F8, temp_s1);
            spB4 += 0x44;
            textDrawString((s32 *) &D_803276D4, (D_803282A0[sp44] * 9) + &D_801351E4);
            textSetPosition(temp_s3_2 + D_auto_803275F8, temp_s1 + 0xC);
            var_s5 += 1;
            textDrawString((s32 *) &D_803276D4, &D_80073F50);
            var_fp += 0x40;
            spBC += 0x40;
            var_s7 += 4;
            temp_t6 = sp44 + 1;
            sp44 = temp_t6;
        } while (temp_t6 < D_80126714);
    }
    var_v0 = D_80327614;
    if (var_v0 != 0) {
        sp54 = tableSelectMode(0U);
        gfxAppendFilledRect(&D_803276D4, 0x1E, 0x37, 0x104, 0xA5, 0, 0, 0, 0xC8);
        temp_v0_8 = D_803276D4;
        temp_f20_2 = D_auto_8007404C;
        sp8C = 0x073FC000;
        (*(s32 *)((u8 *)(temp_v0_8) + 8)) = 0xBA000E02;
        temp_v0_8->words.w0 = 0xFCFFFFFF;
        temp_v0_8->words.w1 = 0xFFFCF279;
        (*(u8 **)((u8 *)(temp_v0_8) + 0xC)) = (u8 *)0x8000;
        (*(s32 *)((u8 *)(temp_v0_8) + 0x10)) = 0xB900031D;
        (*(u8 **)((u8 *)(temp_v0_8) + 0x14)) = (u8 *)0x504240;
        (*(s32 *)((u8 *)(temp_v0_8) + 0x18)) = 0xFD100000;
        (*(s32 *)((u8 *)(temp_v0_8) + 0x20)) = 0xE8000000;
        (*(s32 *)((u8 *)(temp_v0_8) + 0x24)) = 0;
        (*(s32 *)((u8 *)(temp_v0_8) + 0x28)) = 0xF5000100;
        (*(s32 *)((u8 *)(temp_v0_8) + 0x2C)) = 0x07000000;
        (*(s32 *)((u8 *)(temp_v0_8) + 0x30)) = 0xE6000000;
        (*(s32 *)((u8 *)(temp_v0_8) + 0x34)) = 0;
        (*(s32 *)((u8 *)(temp_v0_8) + 0x38)) = 0xF0000000;
        (*(s32 *)((u8 *)(temp_v0_8) + 0x40)) = 0xE7000000;
        (*(s32 *)((u8 *)(temp_v0_8) + 0x44)) = 0;
        (*(s32 *)((u8 *)(temp_v0_8) + 0x3C)) = 0x073FC000;
        (*(u8 **)((u8 *)(temp_v0_8) + 0x1C)) = &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x18))];
        D_803276D4 = temp_v0_8 + 9;
        gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x18))] + 0x200, 2, 1, 9, 9, 0x20, 0x20, 0x44, 0x3C, 9, 9, 0, 0, temp_f20_2, temp_f20_2);
        temp_v0_9 = D_803276D4;
        temp_v0_9->words.w0 = 0xFD100000;
        (*(s32 *)((u8 *)(temp_v0_9) + 8)) = 0xE8000000;
        (*(u8 **)((u8 *)(temp_v0_9) + 0xC)) = NULL;
        (*(s32 *)((u8 *)(temp_v0_9) + 0x10)) = 0xF5000100;
        (*(u8 **)((u8 *)(temp_v0_9) + 0x14)) = (u8 *)0x07000000;
        (*(s32 *)((u8 *)(temp_v0_9) + 0x18)) = 0xE6000000;
        (*(u8 **)((u8 *)(temp_v0_9) + 0x1C)) = NULL;
        (*(s32 *)((u8 *)(temp_v0_9) + 0x20)) = 0xF0000000;
        (*(s32 *)((u8 *)(temp_v0_9) + 0x28)) = 0xE7000000;
        (*(s32 *)((u8 *)(temp_v0_9) + 0x2C)) = 0;
        (*(s32 *)((u8 *)(temp_v0_9) + 0x24)) = 0x073FC000;
        temp_v0_9->words.w1 = (u32) &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0xC))];
        D_803276D4 = temp_v0_9 + 6;
        gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0xC))] + 0x200, 2, 1, 9, 9, 0x20, 0x20, 0x51, 0x3C, 9, 9, 0, 0, temp_f20_2, temp_f20_2);
        temp_v0_10 = D_803276D4;
        temp_v0_10->words.w0 = 0xFD100000;
        (*(s32 *)((u8 *)(temp_v0_10) + 8)) = 0xE8000000;
        (*(u8 **)((u8 *)(temp_v0_10) + 0xC)) = NULL;
        (*(s32 *)((u8 *)(temp_v0_10) + 0x10)) = 0xF5000100;
        (*(u8 **)((u8 *)(temp_v0_10) + 0x14)) = (u8 *)0x07000000;
        (*(s32 *)((u8 *)(temp_v0_10) + 0x18)) = 0xE6000000;
        (*(u8 **)((u8 *)(temp_v0_10) + 0x1C)) = NULL;
        (*(s32 *)((u8 *)(temp_v0_10) + 0x20)) = 0xF0000000;
        (*(s32 *)((u8 *)(temp_v0_10) + 0x28)) = 0xE7000000;
        (*(s32 *)((u8 *)(temp_v0_10) + 0x2C)) = 0;
        (*(s32 *)((u8 *)(temp_v0_10) + 0x24)) = 0x073FC000;
        temp_v0_10->words.w1 = (u32) &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x10))];
        D_803276D4 = temp_v0_10 + 6;
        gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x10))] + 0x200, 2, 1, 9, 9, 0x20, 0x20, 0x44, 0x78, 9, 9, 0, 0, temp_f20_2, temp_f20_2);
        temp_v0_11 = D_803276D4;
        temp_v0_11->words.w0 = 0xFD100000;
        (*(s32 *)((u8 *)(temp_v0_11) + 8)) = 0xE8000000;
        (*(u8 **)((u8 *)(temp_v0_11) + 0xC)) = NULL;
        (*(s32 *)((u8 *)(temp_v0_11) + 0x10)) = 0xF5000100;
        (*(u8 **)((u8 *)(temp_v0_11) + 0x14)) = (u8 *)0x07000000;
        (*(s32 *)((u8 *)(temp_v0_11) + 0x18)) = 0xE6000000;
        (*(u8 **)((u8 *)(temp_v0_11) + 0x1C)) = NULL;
        (*(s32 *)((u8 *)(temp_v0_11) + 0x20)) = 0xF0000000;
        (*(s32 *)((u8 *)(temp_v0_11) + 0x28)) = 0xE7000000;
        (*(s32 *)((u8 *)(temp_v0_11) + 0x2C)) = 0;
        (*(s32 *)((u8 *)(temp_v0_11) + 0x24)) = 0x073FC000;
        temp_v0_11->words.w1 = (u32) &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x14))];
        D_803276D4 = temp_v0_11 + 6;
        gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x14))] + 0x200, 2, 1, 9, 9, 0x20, 0x20, 0x51, 0x78, 9, 9, 0, 0, temp_f20_2, temp_f20_2);
        temp_v0_12 = D_803276D4;
        temp_v0_12->words.w0 = 0xFD100000;
        (*(s32 *)((u8 *)(temp_v0_12) + 8)) = 0xE8000000;
        (*(u8 **)((u8 *)(temp_v0_12) + 0xC)) = NULL;
        (*(s32 *)((u8 *)(temp_v0_12) + 0x10)) = 0xF5000100;
        (*(u8 **)((u8 *)(temp_v0_12) + 0x14)) = (u8 *)0x07000000;
        (*(s32 *)((u8 *)(temp_v0_12) + 0x18)) = 0xE6000000;
        (*(u8 **)((u8 *)(temp_v0_12) + 0x1C)) = NULL;
        (*(s32 *)((u8 *)(temp_v0_12) + 0x20)) = 0xF0000000;
        (*(s32 *)((u8 *)(temp_v0_12) + 0x24)) = 0x073FC000;
        (*(s32 *)((u8 *)(temp_v0_12) + 0x28)) = 0xE7000000;
        (*(s32 *)((u8 *)(temp_v0_12) + 0x2C)) = 0;
        temp_v0_12->words.w1 = (u32) &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x30))];
        D_803276D4 = temp_v0_12 + 6;
        gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x30))] + 0x200, 2, 1, 9, 9, 0x20, 0x20, 0x51, 0xCD, 9, 9, 0, 0, temp_f20_2, temp_f20_2);
        gfxSetTextRenderState((Unknown800AB128 **) &D_803276D4);
        textSetColor(0xC8, 0xC8, 0x14, 0xA0);
        tableSelectIndex(3);
        textSetPosition(0x6B, 0x3C);
        textDrawString((s32 *) &D_803276D4, &D_80073F58);
        textSetPosition(0x6B, 0x78);
        textDrawString((s32 *) &D_803276D4, &D_80073F70);
        textSetColor(0xFF, 0x50, 0, 0xA0);
        textSetPosition(0x3B, 0x4B);
        textDrawString((s32 *) &D_803276D4, &D_80073F88);
        textSetPosition(0x48, 0x5A);
        textDrawString((s32 *) &D_803276D4, &D_80073FA4);
        textDrawStringRightAligned(&D_803276D4, &D_80073FBC, 0x64, 0x87);
        textSetPosition(0x6B, 0x87);
        textDrawString((s32 *) &D_803276D4, &D_80073FC4);
        textDrawStringRightAligned(&D_803276D4, &D_80073FDC, 0x64, 0x96);
        textSetPosition(0x6B, 0x96);
        textDrawString((s32 *) &D_803276D4, &D_80073FE8);
        textDrawStringRightAligned(&D_803276D4, &D_80073FFC, 0x64, 0xA5);
        textSetPosition(0x6B, 0xA5);
        textDrawString((s32 *) &D_803276D4, &D_80074008);
        textDrawStringRightAligned(&D_803276D4, &D_auto_80074018, 0x64, 0xB4);
        textSetPosition(0x6B, 0xB4);
        textDrawString((s32 *) &D_803276D4, &D_80074024);
        textSetColor(0xC8, 0xC8, 0x14, 0xA0);
        textSetPosition(0x6B, 0xCD);
        textDrawString((s32 *) &D_803276D4, &D_80074038);
        var_v0 = tableSelectMode((u32) sp54);
    }
    return var_v0;
}

s32 controllerSetupScreenRun(void) {
    Gfx *temp_v1;
    Gfx *temp_v1_3;
    s32 temp_s0_2;
    s32 temp_v1_2;
    s32 temp_v1_4;
    s32 var_s0;
    u32 temp_s0;

    temp_s0 = &D_auto_B04B1300 - D_B04AD7E0;
    cartDmaRead(D_B04AD7E0, D_803DA800, temp_s0);
    arithDecompressBlock(temp_s0, D_803DA800, 0x25800U, D_803275F4);
    D_auto_80328290[3] = 0xA;
    D_auto_80328290[2] = 0xA;
    D_auto_80328290[1] = 0xA;
    D_auto_80328290[0] = 0xA;
    do {
        flag802E17D0Set();
        flag802E17D0WaitClear();
        temp_s0_2 = controllerSetupHandleInput();
        frameInitTarget();
        D_803276D4 = D_803276D0 + (D_803276D8 * 0x11000);
        controllerSetupScreenDraw(D_803276D8);
        temp_v1 = D_803276D4;
        D_803276D4 = temp_v1 + 8;
        temp_v1->words.w0 = 0xB8000000;
        temp_v1->words.w1 = 0;
        frameCallList0(D_803276D0 + (D_803276D8 * 0x11000));
        temp_v1_2 = D_803276D8 + 1;
        D_803276D8 = temp_v1_2 & -(temp_v1_2 < 3);
        audioSlotsEnableAll();
        frameSubmitFramebuffer();
        var_s0 = 0;
    } while (!(temp_s0_2 & 0xFF));
    do {
        var_s0 += 1;
        frameInitTarget();
        D_803276D4 = D_803276D0 + (D_803276D8 * 0x11000);
        controllerSetupScreenDraw(D_803276D8);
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
    return 5;
}
#else
INCLUDE_ASM("span_1000", controllerSetupScreenDraw);
INCLUDE_ASM("span_1000", controllerSetupScreenRun);
#endif
#include "game/sys_80076000.h"
static inline u8 findSlot(s32 player, s32 n) {
    u8 i;
    for (i = 0; i < 17; i++) {
        if (D_803282A8[player][i] <= 0xFFFFF) {
            if (--n == -1) {
                break;
            }
        }
    }
    return i;
}
void menuAssignSlotValueSwap(s32 player, s32 n, u32 value) {
    s32 ok = 1;
    u8 slot = findSlot(player, n);
    s32 other = -1;
    u32 old = D_803282A8[player][slot];
    s32 i;
    for (i = 0; i < D_80135034[D_803283B8[player]]; i++) {
        if (D_803282A8[player][findSlot(player, i)] == value) {
            other = findSlot(player, i);
            break;
        }
    }
    if (other == -1) {
        for (i = 0; i < 17; i++) {
            if (D_803282A8[player][i] == value) {
                ok = 0;
                break;
            }
        }
    }
    if (ok) {
        D_803282A8[player][slot] = value;
        if (other >= 0) {
            D_803282A8[player][other] = old;
        }
        if (slot == 10) {
            D_803282A8[player][12] = value;
        }
        if (slot == 11) {
            D_803282A8[player][13] = value;
        }
    }
}

#ifdef NON_MATCHING
#include "span_1000/code_800abfd0.h"
#include "shared/bt_span_1000_code_80094704.h"

static void controllerApplyPreset(s32 player, s32 step) {
    u32 *preset;
    s32 i;

    if (player == 0) {
        D_8012579D = 1;
    }
    D_803282A0[player] = (D_803282A0[player] + step) % 4;
    D_803283B8[player] = D_803282A0[player];
    preset = controllerGetPreset(D_803283B8[player]);
    for (i = 0; i < 17; i++) {
        D_803282A8[player][i] = preset[i];
    }
}

s32 controllerSetupHandleInput(void) {
    s32 player, buttons, move;
    s32 *cursor;
    u32 pressed;
    u8 combined = 0;
    u8 ready = 1;

    if (D_80327614) {
        D_80327614 ^= menuRepeatUpdate(0, 0) & 0x80;
        return 0;
    }
    for (player = 0; player < D_80126714; player++) {
        cursor = &D_auto_80328290[player];
        if (*cursor < D_80135034[D_803283B8[player]]) {
            pressed = controllerReadRaw(player)->pressed & 0xE03F;
            if (pressed) {
                menuAssignSlotValueSwap(player, *cursor, pressed & (0U - pressed));
                if (player == 0) {
                    D_8012579D = 1;
                }
            }
        }
        buttons = menuRepeatUpdate(player, 1);
        combined |= buttons;
        if (*cursor >= 8) {
            D_80327614 ^= buttons & 0x80;
        }
        if (*cursor == 9) {
            if (buttons & 4) {
                controllerApplyPreset(player, 1);
            }
            if (buttons & 2) {
                controllerApplyPreset(player, 3);
            }
            if (buttons & 0x10) {
                controllerApplyPreset(player, 0);
            }
        }
        move = 0;
        if (buttons & 1) {
            move--;
            soundSlot26Volume4AAA();
        }
        if (buttons & 8) {
            move++;
            soundSlot26Volume4AAA();
        }
        *cursor += move;
        if (*cursor < 0) {
            *cursor = 0;
        }
        if (*cursor > 10) {
            *cursor = 10;
        }
        if (*cursor != 10) {
            ready = 0;
        }
        if (*cursor != 9) {
            D_803282A0[player] = D_803283B8[player];
        }
    }
    return ready && (combined & 0x30);
}
#else
INCLUDE_ASM("span_1000", controllerSetupHandleInput);
#endif

INCLUDE_ASM("span_1000", func_800D68C8);
#include "game/sys_80076000.h"


void menuSelectionReset(void) {
    D_803283C4 = 2;
    D_803283C0 = 2;
    D_80328400[0] = 0;
    D_80328404 = 1;
    D_801352A4 = 0;
}

#include "game/sys_80076000.h"
#include "game/cart_boot.h"




void menuSetupPlayerSlotsA(void)
{
    u32 size = D_B03D6940 - D_B03D16D0;
    s32 *option = D_80328400;
    s32 i;

    cartDmaRead((u32)D_B03D16D0, D_803DA800, size);
    arithDecompressBlock(size, D_803DA800, 0x25800, D_803275F4);
    D_803283E8 = -2;
    D_803283C4 = 0;
    for (i = 0; i < 4; i++) {
        D_803283F0[i] = 0;
        if (i < D_80134E58) {
            D_803283C8[i] = 0;
            D_803283C4++;
        } else if (option[i] < 4) {
            D_803283D8[i] = 1;
            D_801262C0[i] = 3;
            D_803283C4++;
        } else {
            option[i] = 4;
            D_803283D8[i] = 2;
            D_801262C0[i] = 4;
        }
    }
    D_803283C0 = menuCountDistinctSlots();
}

void menuSetupPlayerSlotsB(void) {
    u32 size = D_B03D6940 - D_B03D16D0;
    s32 i;

    cartDmaRead((u32)D_B03D16D0, (s32)D_803DA800, size);
    arithDecompressBlock(size, D_803DA800, 0x25800, D_803275F4);
    D_803283C4 = D_80134E58 < 2 ? 2 : D_80134E58;
    D_803283C0 = D_80134E58 < 2 ? 2 : D_80134E58;
    D_803283E8 = -2;
    for (i = 0; i < 4; i++) {
        D_803283F0[i] = 0;
        if (i < D_80134E58) {
            D_80328400[i] = i;
            D_803283D8[i] = 0;
            D_803283C8[i] = 0;
            D_801262C0[i] = 1;
        } else {
            D_80328400[i] = 4;
            D_803283D8[i] = 2;
            D_801262C0[i] = 4;
        }
    }
    if (D_80134E58 == 1) {
        D_803283C0 = 2;
        D_803283D8[1] = 1;
        D_80328400[1] = 1;
        D_801262C0[1] = 3;
    }
}
#ifdef NON_MATCHING

s32 menuDrawPlayerSelectFrame(s32 unused) {
    struct {
        s32 sp44;
        u8 reserved48[7];
        u8 sp4F;
        u8 reserved50[7];
        u8 sp57;
        u8 reserved58[4];
        s32 sp5C;
        u8 reserved60[4];
        s32 sp64;
        u8 reserved68[4];
        s32 sp6C;
        u8 reserved70[76];
        u32 spBC;
        u8 reservedC0[4];
        u32 spC4;
        u8 reservedC8[4];
        s32 spCC;
        u8 reservedD0[4];
        s32 spD4;
        u8 reservedD8[4];
        s32 spDC;
        u8 reservedE0[4];
        s32 * spE4;
        u8 reservedE8[4];
        s32 * spEC;
        u8 reservedF0[4];
        s32 * spF4;
        u8 reservedF8[4];
        s32 * spFC;
        u8 tail[32];
    } local;
    Gfx *temp_t0;
    Gfx *temp_t0_2;
    Gfx *temp_t0_3;
    Gfx *temp_t0_4;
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
    Gfx *temp_v0_3;
    Gfx *temp_v0_4;
    Gfx *temp_v0_5;
    Gfx *temp_v0_6;
    Gfx *temp_v0_9;
    Gfx *temp_v1;
    f32 temp_f20;
    f32 temp_f20_2;
    f32 temp_f20_3;
    s32 temp_a2;
    s32 temp_a3;
    s32 temp_v0_2;
    s32 temp_v0_7;
    s32 temp_v0_8;
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 var_a2;
    s32 var_a2_2;
    s32 var_a2_3;
    s32 var_a3;
    s32 var_fp;
    s32 var_fp_2;
    s32 var_s0;
    s32 var_s0_2;
    s32 var_s1;
    s32 var_s2;
    s32 var_s3;
    s32 var_s6;
    s32 var_s7;
    s8 *temp_a1;
    s8 *var_a1;
    u8 var_a0;
    u8 var_a0_2;
    u8 var_a1_2;
    u8 var_a1_3;
    u8 var_s4;
    u8 var_s5;

    gfxAppendFilledRect(&D_803276D4, 0, 0, 0x140, 0xF0, 0, 0, 0, 0xFF);
    temp_v0 = D_803276D4;
    temp_f20 = D_8007411C;
    var_fp = 0;
    D_803276D4 = temp_v0 + 8;
    (*(s32 *)((u8 *)(temp_v0) + 0x3C)) = 0xC00;
    (*(s32 *)((u8 *)(temp_v0) + 8)) = 0xBA001402;
    D_803276D4 = temp_v0 + 10;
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
    (*(u8 **)((u8 *)(temp_v0) + 0x5C)) = &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x28))];
    var_s0 = 0;
    do {
loop_2:
        temp_v0_2 = var_s0 << 6;
        var_s0 += 1;
        gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x28))] + 0x200, 2, 1, 0x40, 0x40, 0x20, 0x20, temp_v0_2, var_fp << 6, 0x40, 0x40, 0, 0, temp_f20, temp_f20);
        if (var_s0 < 6) {
            goto loop_2;
        }
        var_fp += 1;
        var_s0 = 0;
    } while (var_fp < 4);
    temp_v1 = D_803276D4;
    temp_f20_2 = D_auto_80074120;
    local.sp5C = 0xF5000100;
    local.sp64 = 0x073FC000;
    temp_v1->words.w0 = 0xFD100000;
    (*(s32 *)((u8 *)(temp_v1) + 8)) = 0xE8000000;
    (*(s32 *)((u8 *)(temp_v1) + 0xC)) = 0;
    (*(s32 *)((u8 *)(temp_v1) + 0x18)) = 0xE6000000;
    (*(u8 **)((u8 *)(temp_v1) + 0x1C)) = NULL;
    (*(s32 *)((u8 *)(temp_v1) + 0x10)) = 0xF5000100;
    (*(s32 *)((u8 *)(temp_v1) + 0x14)) = 0x07000000;
    (*(s32 *)((u8 *)(temp_v1) + 0x20)) = 0xF0000000;
    temp_v1->words.w1 = (u32) &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x20))];
    D_803276D4 = temp_v1 + 4;
    (*(s32 *)((u8 *)(temp_v1) + 0x28)) = 0xE7000000;
    (*(s32 *)((u8 *)(temp_v1) + 0x2C)) = 0;
    D_803276D4 = temp_v1 + 5;
    (*(s32 *)((u8 *)(temp_v1) + 0x24)) = 0x073FC000;
    D_803276D4 = temp_v1 + 6;
    gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x20))] + 0x200, 2, 1, 0x114, 8, 0x20, 0x20, 0x16, 0xE, 0x114, 8, 0, 0, temp_f20_2, temp_f20_2);
    temp_v0_3 = D_803276D4;
    temp_v0_3->words.w0 = 0xFD100000;
    (*(s32 *)((u8 *)(temp_v0_3) + 8)) = 0xE8000000;
    (*(s32 *)((u8 *)(temp_v0_3) + 0xC)) = 0;
    (*(s32 *)((u8 *)(temp_v0_3) + 0x18)) = 0xE6000000;
    (*(u8 **)((u8 *)(temp_v0_3) + 0x1C)) = NULL;
    (*(s32 *)((u8 *)(temp_v0_3) + 0x10)) = 0xF5000100;
    (*(s32 *)((u8 *)(temp_v0_3) + 0x14)) = 0x07000000;
    (*(s32 *)((u8 *)(temp_v0_3) + 0x20)) = 0xF0000000;
    (*(s32 *)((u8 *)(temp_v0_3) + 0x28)) = 0xE7000000;
    (*(s32 *)((u8 *)(temp_v0_3) + 0x2C)) = 0;
    temp_v0_3->words.w1 = (u32) &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x14))];
    (*(s32 *)((u8 *)(temp_v0_3) + 0x24)) = 0x073FC000;
    D_803276D4 = temp_v0_3 + 6;
    gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x14))] + 0x200, 2, 1, 0x114, 8, 0x20, 0x20, 0x16, 0x39, 0x114, 8, 0, 0, temp_f20_2, temp_f20_2);
    temp_v0_4 = D_803276D4;
    temp_v0_4->words.w0 = 0xFD100000;
    (*(s32 *)((u8 *)(temp_v0_4) + 8)) = 0xE8000000;
    (*(s32 *)((u8 *)(temp_v0_4) + 0xC)) = 0;
    (*(s32 *)((u8 *)(temp_v0_4) + 0x18)) = 0xE6000000;
    (*(u8 **)((u8 *)(temp_v0_4) + 0x1C)) = NULL;
    (*(s32 *)((u8 *)(temp_v0_4) + 0x10)) = 0xF5000100;
    (*(s32 *)((u8 *)(temp_v0_4) + 0x14)) = 0x07000000;
    (*(s32 *)((u8 *)(temp_v0_4) + 0x20)) = 0xF0000000;
    (*(s32 *)((u8 *)(temp_v0_4) + 0x28)) = 0xE7000000;
    (*(s32 *)((u8 *)(temp_v0_4) + 0x2C)) = 0;
    temp_v0_4->words.w1 = (u32) &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x14))];
    (*(s32 *)((u8 *)(temp_v0_4) + 0x24)) = 0x073FC000;
    D_803276D4 = temp_v0_4 + 6;
    gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x14))] + 0x200, 2, 1, 0x114, 8, 0x20, 0x20, 0x16, 0xD9, 0x114, 8, 0, 0, temp_f20_2, temp_f20_2);
    temp_v0_5 = D_803276D4;
    temp_v0_5->words.w0 = 0xFD100000;
    (*(s32 *)((u8 *)(temp_v0_5) + 8)) = 0xE8000000;
    (*(s32 *)((u8 *)(temp_v0_5) + 0xC)) = 0;
    (*(s32 *)((u8 *)(temp_v0_5) + 0x18)) = 0xE6000000;
    (*(u8 **)((u8 *)(temp_v0_5) + 0x1C)) = NULL;
    (*(s32 *)((u8 *)(temp_v0_5) + 0x10)) = 0xF5000100;
    (*(s32 *)((u8 *)(temp_v0_5) + 0x14)) = 0x07000000;
    (*(s32 *)((u8 *)(temp_v0_5) + 0x20)) = 0xF0000000;
    (*(s32 *)((u8 *)(temp_v0_5) + 0x28)) = 0xE7000000;
    (*(s32 *)((u8 *)(temp_v0_5) + 0x2C)) = 0;
    temp_v0_5->words.w1 = (u32) &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x18))];
    (*(s32 *)((u8 *)(temp_v0_5) + 0x24)) = 0x073FC000;
    D_803276D4 = temp_v0_5 + 6;
    gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x18))] + 0x200, 2, 1, 8, 0xC3, 0x20, 0x20, 0x16, 0x16, 8, 0xC3, 0, 0, temp_f20_2, temp_f20_2);
    temp_v0_6 = D_803276D4;
    local.sp6C = 0xFA000000;
    temp_v0_6->words.w0 = 0xFD100000;
    (*(s32 *)((u8 *)(temp_v0_6) + 8)) = 0xE8000000;
    (*(s32 *)((u8 *)(temp_v0_6) + 0xC)) = 0;
    (*(s32 *)((u8 *)(temp_v0_6) + 0x18)) = 0xE6000000;
    (*(u8 **)((u8 *)(temp_v0_6) + 0x1C)) = NULL;
    (*(s32 *)((u8 *)(temp_v0_6) + 0x10)) = 0xF5000100;
    (*(s32 *)((u8 *)(temp_v0_6) + 0x14)) = 0x07000000;
    (*(s32 *)((u8 *)(temp_v0_6) + 0x20)) = 0xF0000000;
    (*(s32 *)((u8 *)(temp_v0_6) + 0x28)) = 0xE7000000;
    (*(s32 *)((u8 *)(temp_v0_6) + 0x2C)) = 0;
    temp_v0_6->words.w1 = (u32) &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x1C))];
    (*(s32 *)((u8 *)(temp_v0_6) + 0x24)) = 0x073FC000;
    D_803276D4 = temp_v0_6 + 6;
    gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x1C))] + 0x200, 2, 1, 8, 0xC3, 0x20, 0x20, 0x122, 0x16, 8, 0xC3, 0, 0, temp_f20_2, temp_f20_2);
    temp_t0 = D_803276D4;
    temp_t0->words.w0 = 0xFC119623;
    temp_t0->words.w1 = 0xFF2FFFFF;
    D_803276D4 = temp_t0 + 2;
    temp_v1_2 = *D_80328400 * 4;
    local.sp6C = 0xFA000101;
    (*(s32 *)((u8 *)(temp_t0) + 8)) = 0xFA000101;
    (*(s32 *)((u8 *)(temp_t0) + 0x10)) = 0xFD100000;
    (*(s32 *)((u8 *)(temp_t0) + 0xC)) = (s32) ((*(u8 *)((u8 *)&D_auto_8013523B + temp_v1_2) << 0x18) | (*(u8 *)((u8 *)&D_auto_8013524F + temp_v1_2) << 0x10) | (*(u8 *)((u8 *)&D_auto_80135263 + temp_v1_2) << 8) | 0xFF);
    (*(s32 *)((u8 *)(temp_t0) + 0x18)) = 0xE8000000;
    (*(s32 *)((u8 *)(temp_t0) + 0x1C)) = 0;
    (*(s32 *)((u8 *)(temp_t0) + 0x28)) = 0xE6000000;
    (*(s32 *)((u8 *)(temp_t0) + 0x2C)) = 0;
    (*(s32 *)((u8 *)(temp_t0) + 0x20)) = 0xF5000100;
    (*(s32 *)((u8 *)(temp_t0) + 0x24)) = 0x07000000;
    (*(s32 *)((u8 *)(temp_t0) + 0x30)) = 0xF0000000;
    (*(s32 *)((u8 *)(temp_t0) + 0x38)) = 0xE7000000;
    (*(s32 *)((u8 *)(temp_t0) + 0x3C)) = 0;
    (*(u8 **)((u8 *)(temp_t0) + 0x14)) = &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 4))];
    (*(s32 *)((u8 *)(temp_t0) + 0x34)) = 0x073FC000;
    D_803276D4 = temp_t0 + 8;
    gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 4))] + 0x200, 2, 1, 0x71, 0x3F, 0x20, 0x20, 0x2F, 0x41, 0x71, 0x3F, 0, 0, temp_f20_2, temp_f20_2);
    temp_t0_2 = D_803276D4;
    temp_v1_3 = D_80328404 * 4;
    D_803276D4 = temp_t0_2 + 1;
    temp_t0_2->words.w0 = 0xFA000101;
    (*(s32 *)((u8 *)(temp_t0_2) + 8)) = 0xFD100000;
    temp_t0_2->words.w1 = (*(u8 *)((u8 *)&D_auto_8013523B + temp_v1_3) << 0x18) | (*(u8 *)((u8 *)&D_auto_8013524F + temp_v1_3) << 0x10) | (*(u8 *)((u8 *)&D_auto_80135263 + temp_v1_3) << 8) | 0xFF;
    (*(s32 *)((u8 *)(temp_t0_2) + 0x10)) = 0xE8000000;
    (*(s32 *)((u8 *)(temp_t0_2) + 0x14)) = 0;
    (*(s32 *)((u8 *)(temp_t0_2) + 0x20)) = 0xE6000000;
    (*(s32 *)((u8 *)(temp_t0_2) + 0x24)) = 0;
    (*(s32 *)((u8 *)(temp_t0_2) + 0x18)) = 0xF5000100;
    (*(s32 *)((u8 *)(temp_t0_2) + 0x1C)) = 0x07000000;
    (*(s32 *)((u8 *)(temp_t0_2) + 0x28)) = 0xF0000000;
    (*(s32 *)((u8 *)(temp_t0_2) + 0x30)) = 0xE7000000;
    (*(s32 *)((u8 *)(temp_t0_2) + 0x34)) = 0;
    (*(u8 **)((u8 *)(temp_t0_2) + 0xC)) = &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 8))];
    (*(s32 *)((u8 *)(temp_t0_2) + 0x2C)) = 0x073FC000;
    D_803276D4 = temp_t0_2 + 7;
    gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 8))] + 0x200, 2, 1, 0x71, 0x3F, 0x20, 0x20, 0xA0, 0x41, 0x71, 0x3F, 0, 0, temp_f20_2, temp_f20_2);
    temp_t0_3 = D_803276D4;
    local.spE4 = &D_auto_80135284;
    D_803276D4 = temp_t0_3 + 1;
    temp_v0_7 = D_auto_80328408 * 4;
    temp_t0_3->words.w0 = 0xFA000101;
    local.spEC = &D_auto_80135274;
    (*(s32 *)((u8 *)(temp_t0_3) + 8)) = 0xFD100000;
    temp_t0_3->words.w1 = (*(u8 *)((u8 *)&D_auto_8013523B + temp_v0_7) << 0x18) | (*(u8 *)((u8 *)&D_auto_8013524F + temp_v0_7) << 0x10) | (*(u8 *)((u8 *)&D_auto_80135263 + temp_v0_7) << 8) | 0xFF;
    (*(s32 *)((u8 *)(temp_t0_3) + 0x10)) = 0xE8000000;
    (*(s32 *)((u8 *)(temp_t0_3) + 0x14)) = 0;
    (*(s32 *)((u8 *)(temp_t0_3) + 0x20)) = 0xE6000000;
    (*(s32 *)((u8 *)(temp_t0_3) + 0x24)) = 0;
    (*(s32 *)((u8 *)(temp_t0_3) + 0x18)) = 0xF5000100;
    (*(s32 *)((u8 *)(temp_t0_3) + 0x1C)) = 0x07000000;
    (*(s32 *)((u8 *)(temp_t0_3) + 0x28)) = 0xF0000000;
    (*(s32 *)((u8 *)(temp_t0_3) + 0x30)) = 0xE7000000;
    (*(s32 *)((u8 *)(temp_t0_3) + 0x34)) = 0;
    (*(u8 **)((u8 *)(temp_t0_3) + 0xC)) = &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x10))];
    (*(s32 *)((u8 *)(temp_t0_3) + 0x2C)) = 0x073FC000;
    D_803276D4 = temp_t0_3 + 7;
    gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x10))] + 0x200, 2, 1, 0x71, 0x3F, 0x20, 0x20, 0x2F, 0x80, 0x71, 0x3F, 0, 0, temp_f20_2, temp_f20_2);
    temp_t0_4 = D_803276D4;
    local.spF4 = D_803283F0;
    D_803276D4 = temp_t0_4 + 1;
    temp_v0_8 = D_auto_8032840C * 4;
    temp_t0_4->words.w0 = 0xFA000101;
    local.spFC = &D_auto_80135294;
    (*(s32 *)((u8 *)(temp_t0_4) + 8)) = 0xFD100000;
    temp_t0_4->words.w1 = (*(u8 *)((u8 *)&D_auto_8013523B + temp_v0_8) << 0x18) | (*(u8 *)((u8 *)&D_auto_8013524F + temp_v0_8) << 0x10) | (*(u8 *)((u8 *)&D_auto_80135263 + temp_v0_8) << 8) | 0xFF;
    var_s7 = 0;
    (*(s32 *)((u8 *)(temp_t0_4) + 0x10)) = 0xE8000000;
    (*(s32 *)((u8 *)(temp_t0_4) + 0x14)) = 0;
    (*(s32 *)((u8 *)(temp_t0_4) + 0x18)) = 0xF5000100;
    (*(s32 *)((u8 *)(temp_t0_4) + 0x1C)) = 0x07000000;
    (*(s32 *)((u8 *)(temp_t0_4) + 0x20)) = 0xE6000000;
    (*(s32 *)((u8 *)(temp_t0_4) + 0x24)) = 0;
    (*(s32 *)((u8 *)(temp_t0_4) + 0x28)) = 0xF0000000;
    (*(s32 *)((u8 *)(temp_t0_4) + 0x2C)) = 0x073FC000;
    (*(s32 *)((u8 *)(temp_t0_4) + 0x30)) = 0xE7000000;
    (*(s32 *)((u8 *)(temp_t0_4) + 0x34)) = 0;
    (*(u8 **)((u8 *)(temp_t0_4) + 0xC)) = &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0xC))];
    var_fp_2 = 0;
    D_803276D4 = temp_t0_4 + 7;
    gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0xC))] + 0x200, 2, 1, 0x71, 0x3F, 0x20, 0x20, 0xA0, 0x80, 0x71, 0x3F, 0, 0, temp_f20_2, temp_f20_2);
    gfxSetTextRenderState((Unknown800AB128 **) &D_803276D4);
    tableSelectIndex(3);
    do {
        local.sp4F = 0xFF;
        var_s6 = 0;
        var_s5 = 0x96;
        var_s4 = 0xA;
        var_s3 = 0;
        var_s2 = 0xC8;
        var_s1 = 0xC8;
        var_s0_2 = 0xC8;
        local.sp57 = 0x50;
        if (var_fp_2 == 0) {
            if (D_803283E8 != -2) {
                goto block_14;
            }
            goto block_9;
        }
block_9:
        if (var_fp_2 < D_80134E58) {
            if (*(D_803283C8 + var_s7) == 0) {

            } else {
                goto block_14;
            }
        } else if ((*D_803283C8 != 0) || (var_fp_2 != D_803283E8)) {
block_14:
            local.sp4F = 0x64;
            var_s6 = 0x64;
            var_s5 = 0x64;
            var_s4 = 0x64;
            var_s3 = 0x64;
            var_s2 = 0x64;
            var_s1 = 0x64;
            var_s0_2 = 0x64;
            local.sp57 = 0x64;
        }
        textSetPosition(0, *local.spFC);
        textSetColor(var_s2, var_s1, var_s0_2, 0xFF);
        if (var_fp_2 < D_80134E58) {
            var_a2 = *(var_s7 + &D_auto_80135274);
            var_a3 = *(var_s7 + &D_auto_80135284);
            var_a1 = &D_800740AC;
        } else {
            var_a2 = *(var_s7 + &D_auto_80135274);
            var_a3 = *(var_s7 + &D_auto_80135284);
            var_a1 = &D_800740B4;
        }
        textDrawStringCentered(&D_803276D4, var_a1, var_a2, var_a3);
        textSetPosition(0, *local.spFC + 0x11);
        var_a0 = var_s5;
        if (*local.spF4 == 0) {
            var_a0 = local.sp4F;
            var_a2_2 = var_s6;
            var_a1_2 = local.sp57;
        } else {
            var_a1_2 = var_s4;
            var_a2_2 = var_s3;
        }
        textSetColor((s32) var_a0, (s32) var_a1_2, var_a2_2, 0xFF);
        textDrawStringCentered(&D_803276D4, *(s32 *)((u8 *)&D_auto_80135210 + (*(D_801262C0 + var_s7) * 4)), *local.spEC, *local.spE4);
        textSetPosition(0, *local.spFC + 0x1E);
        var_a0_2 = var_s5;
        if (*local.spF4 == 1) {
            var_a0_2 = local.sp4F;
            var_a2_3 = var_s6;
            var_a1_3 = local.sp57;
        } else {
            var_a1_3 = var_s4;
            var_a2_3 = var_s3;
        }
        var_fp_2 += 1;
        textSetColor((s32) var_a0_2, (s32) var_a1_3, var_a2_3, 0xFF);
        temp_a2 = *local.spEC;
        temp_a3 = *local.spE4;
        local.spE4 += 4;
        local.spEC += 4;
        local.spF4 = &local.spF4[1];
        temp_a1 = *(s32 *)((u8 *)&D_auto_80135224 + (*(D_80328400 + var_s7) * 4));
        var_s7 += 4;
        local.spFC += 4;
        textDrawStringCentered(&D_803276D4, temp_a1, temp_a2, temp_a3);
    } while (var_fp_2 < 4);
    temp_v0_9 = D_803276D4;
    local.spBC = 0xFCFFFFFF;
    local.spC4 = 0xFFFCF279;
    local.spCC = 0xBA000E02;
    local.spD4 = 0xB900031D;
    local.spDC = 0x504240;
    temp_f20_3 = D_auto_80074124;
    temp_v0_9->words.w0 = 0xFCFFFFFF;
    temp_v0_9->words.w1 = 0xFFFCF279;
    (*(s32 *)((u8 *)(temp_v0_9) + 8)) = 0xBA000E02;
    (*(s32 *)((u8 *)(temp_v0_9) + 0xC)) = 0x8000;
    (*(s32 *)((u8 *)(temp_v0_9) + 0x10)) = 0xB900031D;
    (*(s32 *)((u8 *)(temp_v0_9) + 0x14)) = 0x504240;
    (*(s32 *)((u8 *)(temp_v0_9) + 0x18)) = 0xFD100000;
    (*(s32 *)((u8 *)(temp_v0_9) + 0x20)) = 0xE8000000;
    (*(s32 *)((u8 *)(temp_v0_9) + 0x2C)) = 0x07000000;
    (*(s32 *)((u8 *)(temp_v0_9) + 0x30)) = 0xE6000000;
    (*(s32 *)((u8 *)(temp_v0_9) + 0x24)) = 0;
    (*(s32 *)((u8 *)(temp_v0_9) + 0x28)) = 0xF5000100;
    (*(s32 *)((u8 *)(temp_v0_9) + 0x34)) = 0;
    (*(s32 *)((u8 *)(temp_v0_9) + 0x38)) = 0xF0000000;
    (*(s32 *)((u8 *)(temp_v0_9) + 0x3C)) = 0x073FC000;
    (*(s32 *)((u8 *)(temp_v0_9) + 0x40)) = 0xE7000000;
    (*(s32 *)((u8 *)(temp_v0_9) + 0x44)) = 0;
    (*(u8 **)((u8 *)(temp_v0_9) + 0x1C)) = &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x24))];
    D_803276D4 = temp_v0_9 + 9;
    gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x24))] + 0x200, 2, 1, 0xD4, 0x1B, 0x20, 0x20, 0x36, 0x18, 0xD4, 0x1B, 0, 0, temp_f20_3, temp_f20_3);
    gfxSetTextRenderState((Unknown800AB128 **) &D_803276D4);
    textSetColor(0xC8, 0xC8, 0xC8, 0xFF);
    tableSelectIndex(3);
    textSetPosition(0x31, 0xCE);
    textDrawString((s32 *) &D_803276D4, &D_800740C0);
    local.sp44 = tableSelectMode(0U);
    if (D_80327614 != 0) {
        gfxAppendFilledRect(&D_803276D4, 0x3E, 0x4C, 0xC3, 0x69, 0, 0, 0, 0xC8);
        temp_v0_10 = D_803276D4;
        temp_v0_10->words.w0 = local.spBC;
        temp_v0_10->words.w1 = local.spC4;
        (*(s32 *)((u8 *)(temp_v0_10) + 8)) = local.spCC;
        (*(s32 *)((u8 *)(temp_v0_10) + 0xC)) = 0x8000;
        (*(s32 *)((u8 *)(temp_v0_10) + 0x10)) = local.spD4;
        (*(s32 *)((u8 *)(temp_v0_10) + 0x14)) = local.spDC;
        (*(s32 *)((u8 *)(temp_v0_10) + 0x18)) = 0xFD100000;
        (*(s32 *)((u8 *)(temp_v0_10) + 0x20)) = 0xE8000000;
        (*(s32 *)((u8 *)(temp_v0_10) + 0x2C)) = 0x07000000;
        (*(s32 *)((u8 *)(temp_v0_10) + 0x30)) = 0xE6000000;
        (*(s32 *)((u8 *)(temp_v0_10) + 0x24)) = 0;
        (*(s32 *)((u8 *)(temp_v0_10) + 0x28)) = 0xF5000100;
        (*(s32 *)((u8 *)(temp_v0_10) + 0x34)) = 0;
        (*(s32 *)((u8 *)(temp_v0_10) + 0x38)) = 0xF0000000;
        (*(s32 *)((u8 *)(temp_v0_10) + 0x3C)) = 0x073FC000;
        (*(s32 *)((u8 *)(temp_v0_10) + 0x40)) = 0xE7000000;
        (*(s32 *)((u8 *)(temp_v0_10) + 0x44)) = 0;
        (*(u8 **)((u8 *)(temp_v0_10) + 0x1C)) = &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x20))];
        D_803276D4 = temp_v0_10 + 9;
        gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x20))] + 0x200, 2, 1, 9, 9, 0x20, 0x20, 0x53, 0x52, 9, 9, 0, 0, temp_f20_3, temp_f20_3);
        temp_v0_11 = D_803276D4;
        temp_v0_11->words.w0 = 0xFD100000;
        (*(s32 *)((u8 *)(temp_v0_11) + 8)) = 0xE8000000;
        (*(s32 *)((u8 *)(temp_v0_11) + 0x14)) = 0x07000000;
        (*(s32 *)((u8 *)(temp_v0_11) + 0x18)) = 0xE6000000;
        (*(s32 *)((u8 *)(temp_v0_11) + 0xC)) = 0;
        (*(s32 *)((u8 *)(temp_v0_11) + 0x10)) = 0xF5000100;
        (*(u8 **)((u8 *)(temp_v0_11) + 0x1C)) = NULL;
        (*(s32 *)((u8 *)(temp_v0_11) + 0x20)) = 0xF0000000;
        (*(s32 *)((u8 *)(temp_v0_11) + 0x24)) = 0x073FC000;
        (*(s32 *)((u8 *)(temp_v0_11) + 0x28)) = 0xE7000000;
        (*(s32 *)((u8 *)(temp_v0_11) + 0x2C)) = 0;
        temp_v0_11->words.w1 = (u32) &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x28))];
        D_803276D4 = temp_v0_11 + 6;
        gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x28))] + 0x200, 2, 1, 9, 9, 0x20, 0x20, 0x60, 0x52, 9, 9, 0, 0, temp_f20_3, temp_f20_3);
        temp_v0_12 = D_803276D4;
        temp_v0_12->words.w0 = 0xFD100000;
        (*(s32 *)((u8 *)(temp_v0_12) + 8)) = 0xE8000000;
        (*(s32 *)((u8 *)(temp_v0_12) + 0x14)) = 0x07000000;
        (*(s32 *)((u8 *)(temp_v0_12) + 0x18)) = 0xE6000000;
        (*(s32 *)((u8 *)(temp_v0_12) + 0xC)) = 0;
        (*(s32 *)((u8 *)(temp_v0_12) + 0x10)) = 0xF5000100;
        (*(u8 **)((u8 *)(temp_v0_12) + 0x1C)) = NULL;
        (*(s32 *)((u8 *)(temp_v0_12) + 0x20)) = 0xF0000000;
        (*(s32 *)((u8 *)(temp_v0_12) + 0x24)) = 0x073FC000;
        (*(s32 *)((u8 *)(temp_v0_12) + 0x28)) = 0xE7000000;
        (*(s32 *)((u8 *)(temp_v0_12) + 0x2C)) = 0;
        temp_v0_12->words.w1 = (u32) &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x34))];
        D_803276D4 = temp_v0_12 + 6;
        gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x34))] + 0x200, 2, 1, 9, 9, 0x20, 0x20, 0x53, 0x61, 9, 9, 0, 0, temp_f20_3, temp_f20_3);
        temp_v0_13 = D_803276D4;
        temp_v0_13->words.w0 = 0xFD100000;
        (*(s32 *)((u8 *)(temp_v0_13) + 8)) = 0xE8000000;
        (*(s32 *)((u8 *)(temp_v0_13) + 0x14)) = 0x07000000;
        (*(s32 *)((u8 *)(temp_v0_13) + 0x18)) = 0xE6000000;
        (*(s32 *)((u8 *)(temp_v0_13) + 0xC)) = 0;
        (*(s32 *)((u8 *)(temp_v0_13) + 0x10)) = 0xF5000100;
        (*(u8 **)((u8 *)(temp_v0_13) + 0x1C)) = NULL;
        (*(s32 *)((u8 *)(temp_v0_13) + 0x20)) = 0xF0000000;
        (*(s32 *)((u8 *)(temp_v0_13) + 0x24)) = 0x073FC000;
        (*(s32 *)((u8 *)(temp_v0_13) + 0x28)) = 0xE7000000;
        (*(s32 *)((u8 *)(temp_v0_13) + 0x2C)) = 0;
        temp_v0_13->words.w1 = (u32) &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 8))];
        D_803276D4 = temp_v0_13 + 6;
        gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 8))] + 0x200, 2, 1, 9, 9, 0x20, 0x20, 0x60, 0x61, 9, 9, 0, 0, temp_f20_3, temp_f20_3);
        temp_v0_14 = D_803276D4;
        temp_v0_14->words.w0 = 0xFD100000;
        (*(s32 *)((u8 *)(temp_v0_14) + 8)) = 0xE8000000;
        (*(s32 *)((u8 *)(temp_v0_14) + 0x14)) = 0x07000000;
        (*(s32 *)((u8 *)(temp_v0_14) + 0x18)) = 0xE6000000;
        (*(s32 *)((u8 *)(temp_v0_14) + 0xC)) = 0;
        (*(s32 *)((u8 *)(temp_v0_14) + 0x10)) = 0xF5000100;
        (*(u8 **)((u8 *)(temp_v0_14) + 0x1C)) = NULL;
        (*(s32 *)((u8 *)(temp_v0_14) + 0x20)) = 0xF0000000;
        (*(s32 *)((u8 *)(temp_v0_14) + 0x24)) = 0x073FC000;
        (*(s32 *)((u8 *)(temp_v0_14) + 0x28)) = 0xE7000000;
        (*(s32 *)((u8 *)(temp_v0_14) + 0x2C)) = 0;
        temp_v0_14->words.w1 = (u32) &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x1C))];
        D_803276D4 = temp_v0_14 + 6;
        gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x1C))] + 0x200, 2, 1, 9, 9, 0x20, 0x20, 0x53, 0x70, 9, 9, 0, 0, temp_f20_3, temp_f20_3);
        temp_v0_15 = D_803276D4;
        temp_v0_15->words.w0 = 0xFD100000;
        (*(s32 *)((u8 *)(temp_v0_15) + 8)) = 0xE8000000;
        (*(s32 *)((u8 *)(temp_v0_15) + 0x14)) = 0x07000000;
        (*(s32 *)((u8 *)(temp_v0_15) + 0x18)) = 0xE6000000;
        (*(s32 *)((u8 *)(temp_v0_15) + 0xC)) = 0;
        (*(s32 *)((u8 *)(temp_v0_15) + 0x10)) = 0xF5000100;
        (*(u8 **)((u8 *)(temp_v0_15) + 0x1C)) = NULL;
        (*(s32 *)((u8 *)(temp_v0_15) + 0x20)) = 0xF0000000;
        (*(s32 *)((u8 *)(temp_v0_15) + 0x24)) = 0x073FC000;
        (*(s32 *)((u8 *)(temp_v0_15) + 0x28)) = 0xE7000000;
        (*(s32 *)((u8 *)(temp_v0_15) + 0x2C)) = 0;
        temp_v0_15->words.w1 = (u32) &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x24))];
        D_803276D4 = temp_v0_15 + 6;
        gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x24))] + 0x200, 2, 1, 9, 9, 0x20, 0x20, 0x60, 0x70, 9, 9, 0, 0, temp_f20_3, temp_f20_3);
        temp_v0_16 = D_803276D4;
        temp_v0_16->words.w0 = 0xFD100000;
        (*(s32 *)((u8 *)(temp_v0_16) + 8)) = 0xE8000000;
        (*(s32 *)((u8 *)(temp_v0_16) + 0x14)) = 0x07000000;
        (*(s32 *)((u8 *)(temp_v0_16) + 0x18)) = 0xE6000000;
        (*(s32 *)((u8 *)(temp_v0_16) + 0xC)) = 0;
        (*(s32 *)((u8 *)(temp_v0_16) + 0x10)) = 0xF5000100;
        (*(u8 **)((u8 *)(temp_v0_16) + 0x1C)) = NULL;
        (*(s32 *)((u8 *)(temp_v0_16) + 0x20)) = 0xF0000000;
        (*(s32 *)((u8 *)(temp_v0_16) + 0x24)) = 0x073FC000;
        (*(s32 *)((u8 *)(temp_v0_16) + 0x28)) = 0xE7000000;
        (*(s32 *)((u8 *)(temp_v0_16) + 0x2C)) = 0;
        temp_v0_16->words.w1 = (u32) &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 4))];
        D_803276D4 = temp_v0_16 + 6;
        gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 4))] + 0x200, 2, 1, 9, 9, 0x20, 0x20, 0x60, 0x7F, 9, 9, 0, 0, temp_f20_3, temp_f20_3);
        temp_v0_17 = D_803276D4;
        temp_v0_17->words.w0 = 0xFD100000;
        (*(s32 *)((u8 *)(temp_v0_17) + 8)) = 0xE8000000;
        (*(s32 *)((u8 *)(temp_v0_17) + 0x14)) = 0x07000000;
        (*(s32 *)((u8 *)(temp_v0_17) + 0x18)) = 0xE6000000;
        (*(s32 *)((u8 *)(temp_v0_17) + 0xC)) = 0;
        (*(s32 *)((u8 *)(temp_v0_17) + 0x10)) = 0xF5000100;
        (*(u8 **)((u8 *)(temp_v0_17) + 0x1C)) = NULL;
        (*(s32 *)((u8 *)(temp_v0_17) + 0x20)) = 0xF0000000;
        (*(s32 *)((u8 *)(temp_v0_17) + 0x24)) = 0x073FC000;
        (*(s32 *)((u8 *)(temp_v0_17) + 0x28)) = 0xE7000000;
        (*(s32 *)((u8 *)(temp_v0_17) + 0x2C)) = 0;
        temp_v0_17->words.w1 = (u32) &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x2C))];
        D_803276D4 = temp_v0_17 + 6;
        gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x2C))] + 0x200, 2, 1, 9, 9, 0x20, 0x20, 0x60, 0x8E, 9, 9, 0, 0, temp_f20_3, temp_f20_3);
        temp_v0_18 = D_803276D4;
        temp_v0_18->words.w0 = 0xFD100000;
        (*(s32 *)((u8 *)(temp_v0_18) + 8)) = 0xE8000000;
        (*(s32 *)((u8 *)(temp_v0_18) + 0x14)) = 0x07000000;
        (*(s32 *)((u8 *)(temp_v0_18) + 0x18)) = 0xE6000000;
        (*(s32 *)((u8 *)(temp_v0_18) + 0xC)) = 0;
        (*(s32 *)((u8 *)(temp_v0_18) + 0x10)) = 0xF5000100;
        (*(u8 **)((u8 *)(temp_v0_18) + 0x1C)) = NULL;
        (*(s32 *)((u8 *)(temp_v0_18) + 0x20)) = 0xF0000000;
        (*(s32 *)((u8 *)(temp_v0_18) + 0x24)) = 0x073FC000;
        (*(s32 *)((u8 *)(temp_v0_18) + 0x28)) = 0xE7000000;
        (*(s32 *)((u8 *)(temp_v0_18) + 0x2C)) = 0;
        temp_v0_18->words.w1 = (u32) &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x30))];
        D_803276D4 = temp_v0_18 + 6;
        gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x30))] + 0x200, 2, 1, 9, 9, 0x20, 0x20, 0x60, 0xA5, 9, 9, 0, 0, temp_f20_3, temp_f20_3);
        gfxSetTextRenderState((Unknown800AB128 **) &D_803276D4);
        textSetColor(0xC8, 0xC8, 0x14, 0xA0);
        tableSelectIndex(3);
        textSetPosition(0x73, 0x52);
        textDrawString((s32 *) &D_803276D4, &D_800740C8);
        textSetPosition(0x73, 0x61);
        textDrawString((s32 *) &D_803276D4, &D_auto_800740D4);
        textSetPosition(0x73, 0x70);
        textDrawString((s32 *) &D_803276D4, &D_800740E8);
        textSetPosition(0x73, 0x7F);
        textDrawString((s32 *) &D_803276D4, &D_800740F8);
        textSetPosition(0x73, 0x8E);
        textDrawString((s32 *) &D_803276D4, &D_auto_80074108);
        textSetPosition(0x73, 0xA5);
        textDrawString((s32 *) &D_803276D4, &D_80074110);
    }
    temp_v0_19 = D_803276D4;
    temp_v0_19->words.w0 = local.spBC;
    temp_v0_19->words.w1 = local.spC4;
    (*(s32 *)((u8 *)(temp_v0_19) + 8)) = local.spCC;
    (*(s32 *)((u8 *)(temp_v0_19) + 0xC)) = 0x8000;
    (*(s32 *)((u8 *)(temp_v0_19) + 0x10)) = local.spD4;
    (*(s32 *)((u8 *)(temp_v0_19) + 0x14)) = local.spDC;
    (*(s32 *)((u8 *)(temp_v0_19) + 0x18)) = 0xFD100000;
    (*(s32 *)((u8 *)(temp_v0_19) + 0x20)) = 0xE8000000;
    (*(s32 *)((u8 *)(temp_v0_19) + 0x2C)) = 0x07000000;
    (*(s32 *)((u8 *)(temp_v0_19) + 0x30)) = 0xE6000000;
    (*(s32 *)((u8 *)(temp_v0_19) + 0x24)) = 0;
    (*(s32 *)((u8 *)(temp_v0_19) + 0x28)) = 0xF5000100;
    (*(s32 *)((u8 *)(temp_v0_19) + 0x34)) = 0;
    (*(s32 *)((u8 *)(temp_v0_19) + 0x38)) = 0xF0000000;
    (*(s32 *)((u8 *)(temp_v0_19) + 0x3C)) = 0x073FC000;
    (*(s32 *)((u8 *)(temp_v0_19) + 0x40)) = 0xE7000000;
    (*(s32 *)((u8 *)(temp_v0_19) + 0x44)) = 0;
    (*(u8 **)((u8 *)(temp_v0_19) + 0x1C)) = &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x30))];
    D_803276D4 = temp_v0_19 + 9;
    gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x30))] + 0x200, 2, 1, 9, 9, 0x20, 0x20, 0x24, 0xCE, 9, 9, 0, 0, temp_f20_3, temp_f20_3);
    return tableSelectMode((u32) local.sp44);
}
#else
INCLUDE_ASM("span_1000", menuDrawPlayerSelectFrame);
#endif
#include "shared/bt_span_1000_code_8007a470.h"
static inline void drawMenuFrame(s32 (*draw)(s32))
{
    Gfx *dl;
    Gfx *cmd;
    s32 next;
    s32 mask;
    frameInitTarget();
    D_803276D4 = D_803276D0 + D_803276D8 * 0x2200;
    draw(D_803276D8);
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

s32 menuRunPlayerSelect(void) {
    u8 result = 0;
    s32 i;

    if (D_80134E58 == D_801352A4) {
        menuSetupPlayerSlotsA();
    } else {
        menuSetupPlayerSlotsB();
    }
    D_801352A4 = D_80134E58;
    while (!result) {
        flag802E17D0Set();
        flag802E17D0WaitClear();
        result = playerSelectHandleInput();
        drawMenuFrame(menuDrawPlayerSelectFrame);
    }
    for (i = 0; i < 3; i++) {
        drawMenuFrame(menuDrawPlayerSelectFrame);
    }
    if (result == 1) {
        if (D_80134E5C == 4) {
            return 8;
        }
        return 4;
    }
    return 2;
}
#ifdef NON_MATCHING
#include "span_1000/code_800abfd0.h"

s32 playerSelectHandleInput(void) {
    s32 buttons = menuRepeatUpdate(0, 0);
    s32 player, slot, step, previous, ready;

    D_80327614 ^= buttons & 0x80;
    if (D_80327614) {
        return 0;
    }
    for (player = 0; player < D_80134E58; player++) {
        if (player) {
            buttons = menuRepeatUpdate(player, 0);
        }
        if (buttons & 0x10) {
            D_803283C8[player] = !D_803283C8[player];
        }
        if (!player && (buttons & 0x20)) {
            return 2;
        }
        if (D_803283C8[player]) {
            continue;
        }
        slot = player;
        if (!player) {
            if (buttons & 0x100) D_803283E8--;
            if (buttons & 0x200) D_803283E8++;
            if (D_803283E8 < -2) D_803283E8 = 3;
            if (D_803283E8 == -1) D_803283E8 = D_80134E58;
            if (D_803283E8 < D_80134E58 || D_803283E8 == 4) D_803283E8 = -2;
            if (D_803283E8 != -2) slot = D_803283E8;
        }
        if (D_803283D8[slot] != 2) {
            if (buttons & 1) D_803283F0[slot]--;
            if (buttons & 8) D_803283F0[slot]++;
            D_803283F0[slot] &= 1;
        }
        step = ((buttons & 2) != 0) - ((buttons & 4) != 0);
        if (!step) continue;
        if (D_803283F0[slot]) {
            do {
                D_80328400[slot] = (D_80328400[slot] + step) & 3;
            } while (menuCountDistinctSlots() == 1);
        } else if (slot < D_80134E58) {
            D_801262C0[slot] += step;
            if (D_801262C0[slot] >= 3) D_801262C0[slot] = 0;
            if (D_801262C0[slot] < 0) D_801262C0[slot] = 2;
        } else if (D_803283D8[slot] == 2) {
            D_803283D8[slot] = 1;
            D_80328400[slot] = 0;
            D_801262C0[slot] = 3;
            D_803283C4++;
        } else if (D_803283C4 >= 3) {
            previous = D_80328400[slot];
            D_80328400[slot] = 4;
            if (menuCountDistinctSlots() < 2) {
                D_80328400[slot] = previous;
            } else {
                D_803283D8[slot] = 2;
                D_801262C0[slot] = 4;
                D_803283C4--;
            }
        }
    }
    ready = 0;
    for (player = 0; player < D_80134E58; player++) {
        ready += D_803283C8[player] != 0;
    }
    return ready == D_80134E58;
}
#else
INCLUDE_ASM("span_1000", playerSelectHandleInput);
#endif
#include "game/sys_80076000.h"



s32 menuCountDistinctSlots(void)
{
    s32 count = 0;
    s32 value;
    s32 i;

    for (value = 0; value < 4; value++) {
        for (i = 0; i < 4; i++) {
            if (D_80328400[i] == value) {
                count++;
                break;
            }
        }
    }
    return count;
}
