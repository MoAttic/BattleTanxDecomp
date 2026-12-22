#include "game/frame_state.h"
#include "game/frame_state.h"
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800e9538.h"
#include "shared/bt_externs.h"
#include "include_asm.h"

#include "shared/bt_span_1000_code_800f45c8.h"
#include "span_1000/code_800f45c8.h"

/* randomFillState -- shifts seventeen fresh bits from bitstreamReadBit into D_8035CD24. */



void randomFillState(void) {
    int i;
    for (i = 0; i <= 16; i++) {
        D_8035CD24 = D_8035CD24 * 2 + bitstreamReadBit();
    }
}

/* compressInitModel -- the adaptive model's initial state, as LZARI's StartModel sets it up.
 *
 * Every symbol starts with frequency one, so the cumulative table counts down from 314 to 0; the
 * position table is the running sum of 10000 / (i + 200) over the 4096-entry window. */

     /* char_to_sym */
 /* sym_to_char */
 /* sym_freq */
 /* sym_cum */
      /* position_cum */

void compressInitModel(void) {
    int ch, sym, i;

    D_8035DC00[314] = 0;
    for (sym = 314; sym >= 1; sym--) {
        ch = sym - 1;
        D_8035CD30[ch] = sym;
        D_8035D220[sym] = ch;
        D_8035D710[sym] = 1;
        D_8035DC00[sym - 1] = D_8035DC00[sym] + D_8035D710[sym];
    }
    D_8035D710[0] = 0;
    D_8035E0F0[4096] = 0;
    for (i = 4096; i >= 1; i--)
        D_8035E0F0[i - 1] = D_8035E0F0[i] + 10000 / (i + 200);
}

#include <ultra64.h>
#include "span_1000/code_800f45c8.h"
#include "game/frame_state.h"

void arithRescaleFrequencies(s32 arg0) {
    int i, c, ch_i, ch_sym;
    int sym = arg0;

    if ((unsigned)D_8035DC00[0] >= 0x7FFF) {
        c = 0;
        for (i = 314; i > 0; i--) {
            D_8035DC00[i] = c;
            c += (D_8035D710[i] = ((unsigned)D_8035D710[i] + 1) >> 1);
        }
        D_8035DC00[0] = c;
    }
    for (i = sym; D_8035D710[i] == D_8035D710[i - 1]; i--) {
    }
    if (i < sym) {
        ch_i = D_8035D220[i];
        ch_sym = D_8035D220[sym];
        D_8035D220[i] = ch_sym;
        D_8035D220[sym] = ch_i;
        D_8035CD30[ch_i] = sym;
        D_8035CD30[ch_sym] = i;
    }
    D_8035D710[i]++;
    while (--i >= 0) {
        D_8035DC00[i]++;
    }
}
#include "game/mapped_data.h"
void arithRescaleFrequencies(s32 symbol);
int tableSearch8035DC00(u32 value);
int tableSearch8035E0F0(u32 value);

/* Decode a symbol from the half open arithmetic coding interval. */
s32 arithDecodeSymbol(void) {
    u32 range = D_auto_8035CD20 - D_auto_8035CD1C;
    u32 scaled = ((D_8035CD24 - D_auto_8035CD1C + 1) * D_8035DC00[0] - 1) / range;
    s32 symbol = tableSearch8035DC00(scaled);
    s32 value;

    D_auto_8035CD20 = D_auto_8035CD1C + range * D_8035DC00[symbol - 1] / D_8035DC00[0];
    D_auto_8035CD1C += range * D_8035DC00[symbol] / D_8035DC00[0];
    for (;;) {
        if (D_auto_8035CD1C >= 0x10000) {
            D_auto_8035CD1C -= 0x10000;
            D_8035CD24 -= 0x10000;
            D_auto_8035CD20 -= 0x10000;
        } else if (D_auto_8035CD1C >= 0x8000 && D_auto_8035CD20 <= 0x18000) {
            D_auto_8035CD1C -= 0x8000;
            D_auto_8035CD20 -= 0x8000;
            D_8035CD24 -= 0x8000;
        } else if (D_auto_8035CD20 > 0x10000) {
            break;
        }
        D_auto_8035CD1C <<= 1;
        D_auto_8035CD20 <<= 1;
        D_8035CD24 = D_8035CD24 * 2 + bitstreamReadBit();
    }
    value = D_8035D220[symbol];
    arithRescaleFrequencies(symbol);
    return value;
}

/* Decode a position from the half open arithmetic coding interval. */
s32 arithDecodePosition(void) {
    u32 range = D_auto_8035CD20 - D_auto_8035CD1C;
    u32 scaled = ((D_8035CD24 - D_auto_8035CD1C + 1) * D_8035E0F0[0] - 1) / range;
    s32 position = tableSearch8035E0F0(scaled);

    D_auto_8035CD20 = D_auto_8035CD1C + range * D_8035E0F0[position] / D_8035E0F0[0];
    D_auto_8035CD1C += range * D_8035E0F0[position + 1] / D_8035E0F0[0];
    for (;;) {
        if (D_auto_8035CD1C >= 0x10000) {
            D_auto_8035CD1C -= 0x10000;
            D_8035CD24 -= 0x10000;
            D_auto_8035CD20 -= 0x10000;
        } else if (D_auto_8035CD1C >= 0x8000 && D_auto_8035CD20 <= 0x18000) {
            D_auto_8035CD1C -= 0x8000;
            D_auto_8035CD20 -= 0x8000;
            D_8035CD24 -= 0x8000;
        } else if (D_auto_8035CD20 > 0x10000) {
            break;
        }
        D_auto_8035CD1C <<= 1;
        D_auto_8035CD20 <<= 1;
        D_8035CD24 = D_8035CD24 * 2 + bitstreamReadBit();
    }
    return position;
}

int tableSearch8035DC00(u32 value) {
    s32 mid;
    s32 low;
    s32 high;

    low = 1;
    high = 0x13A;
    do {
        mid = (s32) (low + high) / 2;
        if (value < (u32) D_8035DC00[mid]) {
            low = mid + 1;
        } else {
            high = mid;
        }
    } while (low < high);
    return low;
}

int tableSearch8035E0F0(u32 value) {
    s32 mid;
    s32 low;
    s32 high;

    low = 1;
    high = 0x1000;
    do {
        mid = (s32) (low + high) / 2;
        if (value < (u32) D_8035E0F0[mid]) {
            low = mid + 1;
        } else {
            high = mid;
        }
    } while (low < high);
    return low - 1;
}
#include "shared/bt_span_1000_code_800f45c8.h"

int bitstreamReadBit(void) {
    u32 temp_v0;

    temp_v0 = (u32) D_80362108 >> 1;
    D_80362108 = temp_v0;
    if (temp_v0 == 0) {
        D_80362104 = *D_803620FC++;
        D_80362108 = 0x80;
    }
    return (D_80362104 & D_80362108) != 0;
}
INCLUDE_ASM("span_1000", func_800F5954);
#include "game/cart_boot.h"
#include "shared/bt_rom_assets.h"
#include "span_1000/code_8007a470.h"


void gameLoadStageAssets(void) {
    S *settings = gameGetCurrentState();
    u8 *start, *end;
    u32 size;
    s32 index;
    s32 icon;

    D_auto_8037FD78 = 0;
    D_auto_8037A170 = 128;
    D_auto_8037A160 = settings->unk4;
    demoCameraInit();
    if (gameStateModeIs3To6()) {
        D_auto_8037A168 = D_auto_801427C8[settings->unk8];
        D_auto_8037A16C = D_auto_80142894[settings->unk8];
    }
    size = D_B0319B30 - D_auto_B0316C60;
    if (size > 0x3000) {
        return;
    }
    cartDmaRead((s32)D_auto_B0316C60, (s32)&D_auto_8037FD80, size);
    if (D_80134E58 > 0) {
        if (D_80134E58 < 3) {
            end = D_auto_B030BFE0;
            start = D_auto_B0308290;
            size = end - start;
        } else if (D_80134E58 < 5) {
            end = D_auto_B0312D90;
            start = D_auto_B03102D0;
            size = end - start;
        } else {
            goto loadLevel;
        }
        if (size > 0x5000) {
            return;
        }
        cartDmaRead((s32)start, (s32)D_auto_8037AD78, size);
    }
loadLevel:
    index = D_801416F8[D_auto_8037A160];
    D_auto_8037A164 = -1;
    if (index != -1) {
        D_auto_8037A164 = index;
        size = D_auto_80141768[index].end - D_auto_80141768[index].start;
        if (size > 0x5000) {
            return;
        }
        if (size != 0) {
            cartDmaRead((s32)D_auto_80141768[index].start, (s32)&D_auto_80382D80, size);
        }
    }
    icon = D_auto_80141560[D_auto_8037A160];
    if (icon != 0) {
        size = D_auto_80141308[icon].end - D_auto_80141308[icon].start;
        if (size > 0xC00) {
            return;
        }
        if (size != 0) {
            cartDmaRead((s32)D_auto_80141308[icon].start, (s32)D_auto_8037A178, size);
        }
    }
}

#ifdef NON_MATCHING
s32 frameCallList1(s32 *);
s32 frameCallList2(s32 *);
s32 loadingScreenDrawFrame(Gfx **);
s32 hudDrawRotatingOverlay(s32);
void hudDrawForPlayers1(s32);
void hudDrawForPlayers2(s32);
void hudDrawForPlayers3(s32);
void hudDrawForPlayers4(s32);
s32 creditsDrawScroll(Gfx **);
#include "game/display_state.h"

s32 hudDrawAll(void) {
    Gfx *temp_t7;
    Gfx *temp_v0;
    Gfx *temp_v0_2;
    Gfx *temp_v1_5;
    s32 *var_a0;
    s32 temp_a3;
    s32 temp_s0;
    s32 temp_s1;
    s32 temp_v0_3;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 temp_v1_4;
    s32 var_a1;
    s32 var_v0;
    u32 temp_v0_5;
    u32 var_a2;
    u8 temp_v0_4;

    D_auto_8037A170 = 0xFF;
    D_auto_8037A140 = gameModeGet();
    D_8037A174 = (D_auto_801416F4 << 0xF) + &D_auto_80362120;
    frameCallList2(&D_auto_01000138);
    frameCallList1(&D_auto_01000138);
    temp_v0 = D_8037A174;
    D_8037A174 = temp_v0 + 8;
    D_8037A174 = temp_v0 + 0x10;
    D_8037A174 = temp_v0 + 0x18;
    D_8037A174 = temp_v0 + 0x20;
    D_8037A174 = temp_v0 + 0x28;
    D_8037A174 = temp_v0 + 0x30;
    D_8037A174 = temp_v0 + 0x38;
    D_8037A174 = temp_v0 + 0x40;
    (*(s32 *)((u8 *)(temp_v0) + 0x3C)) = 0xC00;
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
    (*(s32 *)((u8 *)(temp_v0) + 0x38)) = 0xBA000903;
    D_8037A174 = temp_v0 + 0x48;
    (*(s32 *)((u8 *)(temp_v0) + 0x40)) = 0xBA000E02;
    (*(s32 *)((u8 *)(temp_v0) + 0x44)) = 0x8000;
    hudDrawSplitScreenDividers();
    if ((u32) (D_8012578C - 9) < 2U) {
        if (D_auto_801B4AD4 == 0) {
            gfxSetTextRenderState((Unknown800AB128 **) &D_8037A174);
            tableSelectIndex(2);
            textSetColor(0xFA, 0x1E, 0x1E, 0xFF);
            textSetPosition(0, 0x64);
            textDrawStringCentered(&D_8037A174, &D_80075000, 0, 0x140);
            tableSelectIndex(4);
            textSetColor(0xFF, 0xFF, 0xFF, 0xFF);
            textSetPosition(0x64, 0x8C);
            textDrawString((s32 *) &D_8037A174, &D_80075018);
            temp_v0_2 = D_8037A174;
            temp_v0_2->words.w0 = 0xFCFFFFFF;
            temp_v0_2->words.w1 = 0xFFFCF279;
            (*(s32 *)((u8 *)(temp_v0_2) + 8)) = 0xBA000E02;
            (*(s32 *)((u8 *)(temp_v0_2) + 0xC)) = 0x8000;
            (*(s32 *)((u8 *)(temp_v0_2) + 0x10)) = 0xFD100000;
            (*(s32 *)((u8 *)(temp_v0_2) + 0x18)) = 0xE8000000;
            (*(s32 *)((u8 *)(temp_v0_2) + 0x24)) = 0x07000000;
            (*(s32 *)((u8 *)(temp_v0_2) + 0x28)) = 0xE6000000;
            (*(s32 *)((u8 *)(temp_v0_2) + 0x30)) = 0xF0000000;
            (*(s32 *)((u8 *)(temp_v0_2) + 0x1C)) = 0;
            (*(s32 *)((u8 *)(temp_v0_2) + 0x20)) = 0xF5000100;
            (*(s32 *)((u8 *)(temp_v0_2) + 0x2C)) = 0;
            (*(s32 *)((u8 *)(temp_v0_2) + 0x34)) = 0x073FC000;
            (*(s32 *)((u8 *)(temp_v0_2) + 0x38)) = 0xE7000000;
            (*(s32 *)((u8 *)(temp_v0_2) + 0x3C)) = 0;
            (*(void **)((u8 *)(temp_v0_2) + 0x14)) = (void *) (D_auto_8037FD88 + (&D_auto_8037FD88 - 8));
            D_8037A174 = temp_v0_2 + 8;
            D_8037A174 = temp_v0_2 + 0x10;
            D_8037A174 = temp_v0_2 + 0x18;
            D_8037A174 = temp_v0_2 + 0x20;
            D_8037A174 = temp_v0_2 + 0x28;
            D_8037A174 = temp_v0_2 + 0x30;
            D_8037A174 = temp_v0_2 + 0x38;
            D_8037A174 = temp_v0_2 + 0x40;
            gfxDrawTextureTileScaled(&D_8037A174, D_auto_8037FD88 + (&D_auto_8037FD88 + 0x1F8), 2, 1, 9, 9, 0x20, 0x20, 0x8E, 0x8C, 9, 9, 0, 0, D_80075030, D_80075030);
        }
        goto block_63;
    }
    if ((D_8012578C == 8) || (D_80135770 != 0) || (D_auto_8013576F != 0)) {
        temp_v1 = D_80327B4C;
        if (temp_v1 == 0xF) {
            introScreenOverlayDraw(&D_8037A174);
        }
        if (temp_v1 == 0x10) {
            legalScreenOverlayDraw(&D_8037A174);
        }
        temp_v1_2 = D_80327B4C;
        if (temp_v1_2 == 0x11) {
            warningScreenOverlayDraw(&D_8037A174);
        }
        if (temp_v1_2 == 0x12) {
            creditsScreenOverlayDraw(&D_8037A174);
        }
        temp_v1_3 = D_80327B4C;
        if (temp_v1_3 == 0x13) {
            loadingScreenDrawFrame(&D_8037A174);
        }
        if (temp_v1_3 == 2) {
            creditsDrawScroll(&D_8037A174);
        }
        goto block_63;
    }
    if (D_8012578C == 2) {
        hudDrawPauseOverlay();
        goto block_63;
    }
    if ((D_8012578C == 3) && ((u32) D_auto_801B4AD0 < 0x11U)) {
        if (gameGetCurrentState()->unk0 == 7U) {
            D_8012578C = 4;
        } else {
            gfxSetTextRenderState((Unknown800AB128 **) &D_8037A174);
            tableSelectIndex(4);
            textSetColor(0xFF, 0xFF, 0xFF, ~D_auto_801B4AD4 & 0xFF);
            textSetPosition(0x23, 0x20);
            temp_v0_3 = D_auto_801B4AD0 * 8;
            textDrawLinesLeft(&D_8037A174, *(&D_auto_80142690 + temp_v0_3), *(&D_auto_8014268C + temp_v0_3), 0xE, 0);
        }
    }
    temp_v1_4 = D_8012578C;
    if (temp_v1_4 == 4) {
        if (D_auto_801B4AE8 != 0) {
            soundPlayEffectSlot(0xC, 0);
            D_auto_801B4AE8 = 0;
        }
        if (D_auto_801B4AD4 == (D_auto_801B4AC0 * 3)) {
            soundPlayEffectSlot(0x14, 0);
        }
        temp_s0 = D_auto_801B4AD4 - (D_auto_801B4AC0 * 4);
        temp_s1 = (s32) D_auto_801B4AD4 / (s32) D_auto_801B4AC0;
        var_a1 = 0;
        if (temp_s0 >= 0) {
            var_a1 = temp_s0 * 0x10;
        }
        temp_t7 = D_8037A174;
        D_8037A174 = temp_t7 + 8;
        temp_t7->words.w1 = 0x40;
        D_8037A174 = temp_t7 + 0x10;
        (*(s32 *)((u8 *)(temp_t7) + 0xC)) = 0x30;
        temp_t7->words.w0 = 0xBA000602;
        (*(s32 *)((u8 *)(temp_t7) + 8)) = 0xBA000402;
        if (D_auto_8037A164 != -1) {
            (*(s32 *)((u8 *)(temp_t7) + 0x30)) = 0xBA001301;
            (*(s32 *)((u8 *)(temp_t7) + 0x4C)) = 0xC00;
            (*(s32 *)((u8 *)(temp_t7) + 0x50)) = 0xBA000E02;
            temp_a3 = D_auto_8037A164 * 0x10;
            (*(s32 *)((u8 *)(temp_t7) + 0x10)) = 0xE7000000;
            (*(s32 *)((u8 *)(temp_t7) + 0x14)) = 0;
            (*(s32 *)((u8 *)(temp_t7) + 0x18)) = 0xBA001402;
            (*(s32 *)((u8 *)(temp_t7) + 0x1C)) = 0;
            (*(s32 *)((u8 *)(temp_t7) + 0x20)) = 0xB900031D;
            (*(s32 *)((u8 *)(temp_t7) + 0x24)) = 0x504240;
            (*(s32 *)((u8 *)(temp_t7) + 0x28)) = 0xFCFFFFFF;
            (*(s32 *)((u8 *)(temp_t7) + 0x2C)) = 0xFFFCF279;
            (*(s32 *)((u8 *)(temp_t7) + 0x34)) = 0;
            (*(s32 *)((u8 *)(temp_t7) + 0x38)) = 0xBA001001;
            (*(s32 *)((u8 *)(temp_t7) + 0x3C)) = 0;
            (*(s32 *)((u8 *)(temp_t7) + 0x40)) = 0xBA000C02;
            (*(s32 *)((u8 *)(temp_t7) + 0x44)) = 0;
            (*(s32 *)((u8 *)(temp_t7) + 0x48)) = 0xBA000903;
            (*(s32 *)((u8 *)(temp_t7) + 0x54)) = 0x8000;
            D_8037A174 = temp_t7 + 0x18;
            D_8037A174 = temp_t7 + 0x20;
            D_8037A174 = temp_t7 + 0x28;
            D_8037A174 = temp_t7 + 0x30;
            D_8037A174 = temp_t7 + 0x38;
            D_8037A174 = temp_t7 + 0x40;
            D_8037A174 = temp_t7 + 0x48;
            D_8037A174 = temp_t7 + 0x50;
            D_8037A174 = temp_t7 + 0x58;
            D_8037A174 = temp_t7 + 0x60;
            (*(s32 *)((u8 *)(temp_t7) + 0x58)) = 0xFD100000;
            D_8037A174 = temp_t7 + 0x68;
            (*(s32 *)((u8 *)(temp_t7) + 0x60)) = 0xE8000000;
            (*(s32 **)((u8 *)(temp_t7) + 0x5C)) = &D_auto_80382D80;
            (*(s32 *)((u8 *)(temp_t7) + 0x64)) = 0;
            (*(s32 *)((u8 *)(temp_t7) + 0x6C)) = 0x07000000;
            (*(s32 *)((u8 *)(temp_t7) + 0x70)) = 0xE6000000;
            (*(s32 *)((u8 *)(temp_t7) + 0x68)) = 0xF5000100;
            (*(s32 *)((u8 *)(temp_t7) + 0x74)) = 0;
            (*(s32 *)((u8 *)(temp_t7) + 0x78)) = 0xF0000000;
            (*(s32 *)((u8 *)(temp_t7) + 0x7C)) = 0x073FC000;
            (*(s32 *)((u8 *)(temp_t7) + 0x80)) = 0xE7000000;
            (*(s32 *)((u8 *)(temp_t7) + 0x84)) = 0;
            D_8037A174 = temp_t7 + 0x70;
            D_8037A174 = temp_t7 + 0x78;
            D_8037A174 = temp_t7 + 0x80;
            D_8037A174 = temp_t7 + 0x88;
            gfxDrawTextureTileScaled(&D_8037A174, &D_auto_80382D80 + 0x200, 2, 1, *(&D_auto_80141770 + temp_a3), *(&D_auto_80141774 + temp_a3), 0x20, 0x20, (s32) (0x140 - *(&D_auto_80141770 + temp_a3)) / 2, 0x26 - var_a1, *(&D_auto_80141770 + temp_a3), *(&D_auto_80141774 + temp_a3), 0, 0, D_auto_80075034, D_auto_80075034);
        }
        if ((u32) temp_s1 < 3U) {
            if (D_auto_80362110 != temp_s1) {
                soundPlayEffectSlot(1, 0);
            }
            hudDrawRotatingOverlay(temp_s1);
            D_801428D8 += 1;
            if (gameStateModeIs3To6() != 0) {
                gfxSetTextRenderState((Unknown800AB128 **) &D_8037A174);
                tableSelectIndex(4);
                textSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                textSetPosition(0, 0x78);
                textDrawStringCentered(&D_8037A174, D_auto_8037A168, 0, 0x140);
            }
        }
        D_auto_80362110 = temp_s1;
        D_auto_801428DC += 1;
        D_auto_801428E0 += 1;
    }
    if ((temp_v1_4 == 1) && (temp_v0_4 = D_auto_8037FD78 + 1, (((u8) D_auto_8037FD78 < 3U) != 0)) && (D_auto_8037FD78 = temp_v0_4, ((temp_v0_4 & 0xFF) == 3)) && (D_80134E58 > 0)) {
        if (D_80134E58 < 3) {
            var_a0 = &D_auto_B030BFE0;
            var_a2 = (u8 *)&D_auto_B03102D0 - (u8 *)&D_auto_B030BFE0;
            goto block_48;
        }
        if (D_80134E58 < 5) {
            var_a0 = &D_auto_B0312D90;
            var_a2 = (u8 *)&D_auto_B0316C60 - (u8 *)&D_auto_B0312D90;
block_48:
            var_v0 = var_a2 < 0x5001U;
            if (var_v0 != 0) {
                cartDmaRead(var_a0, &D_auto_80382D80, var_a2);
                goto block_50;
            }
        } else {
            goto block_50;
        }
    } else {
block_50:
        if ((((D_8012578C == 1) | (D_8012578C == 5)) != 0) || ((u32) (D_8012578C - 6) < 2U)) {
            switch (D_auto_8037A140) {
            case 1:
                hudDrawForPlayers1(D_8012578C);
                break;
            case 2:
                hudDrawForPlayers2(D_8012578C);
                break;
            case 3:
                hudDrawForPlayers3(D_8012578C);
                break;
            case 4:
                hudDrawForPlayers4(D_8012578C);
                break;
            }
        }
block_63:
        temp_v1_5 = D_8037A174;
        D_8037A174 = temp_v1_5 + 8;
        temp_v1_5->words.w0 = 0xB8000000;
        temp_v1_5->words.w1 = 0;
        frameCallList2((D_auto_801416F4 << 0xF) + &D_auto_80362120);
        temp_v0_5 = D_auto_801416F4 + 1;
        D_auto_801416F4 = temp_v0_5;
        var_v0 = temp_v0_5 < 3U;
        if (var_v0 == 0) {
            D_auto_801416F4 = 0;
        }
    }
    return var_v0;
}

#include "shared/bt_menu_render.h"

void hudDrawSplitScreenDividers(void) {
    s32 players = D_auto_8037A140;

    if (players < 2 || players > 4) {
        return;
    }
    if (D_8012578C == 4) {
        gfxDrawRectPrimColor(0, 119, 320, 2, 0, 0, 0, 255);
        if (players == 3) {
            gfxDrawRectPrimColor(159, 120, 2, 120, 0, 0, 0, 255);
        } else if (players == 4) {
            gfxDrawRectPrimColor(159, 0, 2, 240, 0, 0, 0, 255);
        }
    } else {
        gfxAppendFilledRect(&D_8037A174, 0, 119, 320, 2, 0, 0, 0, 255);
        if (players == 3) {
            gfxAppendFilledRect(&D_8037A174, 159, 120, 2, 120, 0, 0, 0, 255);
        } else if (players == 4) {
            gfxAppendFilledRect(&D_8037A174, 159, 0, 2, 240, 0, 0, 0, 255);
        }
    }
}

#include "game/hud_data.h"

void hudDrawForPlayers1(s32 unused) {
    struct {
        s32 sp40;
        u8 reserved44[8];
        s32 sp4C;
        u8 reserved50[4];
        void * sp54;
        u8 reserved58[4];
        s32 sp5C;
        u8 reserved60[4];
        s32 sp64;
        u8 reserved68[4];
        u32 sp6C;
        u8 reserved70[4];
        u32 sp74;
    } local;
    s32 otherModeHigh;
    s32 otherModeLow;
    s32 renderMode;
    Gfx *temp_t1;
    Gfx *temp_t4;
    Gfx *temp_v0_4;
    Gfx *temp_v1;
    Gfx *temp_v1_2;
    Gfx *temp_v1_5;
    Gfx *var_v0_2;
    Gfx *var_v1;
    PlayerRecord *temp_s3;
    PlayerRecord *temp_s3_3;
    PlayerRecord *temp_v0;
    s16 temp_s0_5;
    s16 var_v0;
    s32 *temp_a0_2;
    s32 *temp_s0_6;
    s32 *temp_v1_4;
    s32 temp_a0;
    s32 temp_a0_3;
    s32 temp_fp;
    s32 temp_s0;
    s32 temp_s0_2;
    s32 temp_s0_3;
    s32 temp_s0_4;
    s32 temp_s1;
    s32 temp_s1_2;
    s32 temp_s1_3;
    s32 temp_s2;
    s32 temp_s2_2;
    s32 temp_s3_2;
    s32 temp_s4;
    s32 temp_s4_2;
    s32 temp_s5;
    s32 temp_s5_2;
    s32 temp_s6;
    s32 temp_s7;
    s32 temp_v0_3;
    s32 temp_v1_3;
    s32 var_a0;
    s32 var_a0_2;
    s32 var_s0_2;
    s32 var_s1;
    s32 var_t0;
    u16 temp_v0_5;
    u16 temp_v0_6;
    void *temp_v0_2;
    void *var_s0;

    temp_v0 = playerGetRecord(0U);
    D_auto_8037A130 = temp_v0;
    temp_v0_2 = unitGetRecord(temp_v0->selectedUnit);
    var_a0 = 0;
    D_auto_8037A120 = temp_v0_2;
    local.sp54 = temp_v0_2;
    if (temp_v0_2 != NULL) {
        var_a0 = D_auto_8037A130->state == 1;
    }
    D_auto_8037A150[0] = var_a0;
    if ((D_8012578C == 6) && (gameGetCurrentState()->unk0 == 7U) && (temp_v0->state == 2)) {
        temp_s0 = 0x5A - D_auto_801B4AD4;
        menuDrawLevelCounter(temp_s0, (((*(s32 *)((u8 *)(gameGetCurrentState()) + 0x208)) - 5) / 3) + 1);
        goto block_15;
    }
    temp_s0_2 = D_8012578C;
    if (temp_s0_2 == 7) {
        if (gameStateModeIs3To6() != 0) {
            temp_s3 = playerGetRecord(0U);
            temp_fp = temp_s3->counter;
            temp_s7 = 0x7D0 - D_auto_801B4AD4;
            local.sp5C = D_auto_801B4AAC;
            temp_s0_3 = timeBonusCompute(&local.sp40);
            temp_s4 = temp_s3->kills;
            temp_s5 = temp_s3->value030;
            temp_s1 = temp_s3->value210 - temp_s0_3;
            temp_s6 = (s16) temp_s3->value03C + 1;
            temp_s2 = temp_s3->state == 2;
            var_t0 = -1;
            if (gameGetCurrentState()->unk4 != 0x10) {
                var_t0 = *(s32 *)((u8 *)&D_auto_80142DEC + ((gameGetCurrentState()->unk8 + 1) * 0x220));
            }
            hudDrawLevelResults(temp_s7, temp_s1, temp_fp, local.sp5C, local.sp40, temp_s0_3, temp_s6, temp_s4, temp_s5, temp_s2, var_t0, temp_s3->id);
            return;
        }
        if (gameGetCurrentState()->unk0 == temp_s0_2) {
            if (playerGetRecord(0U)->state != 2) {
                temp_s2_2 = 0x7D0 - D_auto_801B4AD4;
                temp_s5_2 = D_auto_801B4AE4;
                temp_s1_2 = D_auto_801B4AD8 + 1;
                temp_s0_4 = (((*(s32 *)((u8 *)(gameGetCurrentState()) + 0x208)) - 5) / 3) + 1;
                temp_s4_2 = *(s32 *)((u8 *)&D_auto_80142DEC + ((gameGetCurrentState()->unk8 + 1) * 0x220));
                temp_s3_2 = *(s32 *)((u8 *)&D_auto_80142DF4 + ((gameGetCurrentState()->unk8 + 1) * 0x220));
                hudDrawBonusTally(temp_s2_2, temp_s0_4, temp_s1_2, temp_s5_2, temp_s4_2, playerGetRecord(0U)->value210, temp_s3_2);
            }
        } else {
            resultsDrawStats();
        }
    } else {
block_15:
        temp_v0_3 = temp_v0->state;
        if (((temp_v0_3 == 0) | (temp_v0_3 == 2)) != 0) {
            if (gameGetCurrentState()->unk0 != 7U) {
                temp_t4 = D_8037A174;
                (*(s32 *)((u8 *)(temp_t4) + 0x20)) = 0xBA001301;
                (*(void **)((u8 *)(temp_t4) + 0x3C)) = (void *)0xC00;
                temp_t4->words.w0 = 0xE7000000;
                temp_t4->words.w1 = 0;
                (*(s32 *)((u8 *)(temp_t4) + 8)) = 0xBA001402;
                (*(s32 *)((u8 *)(temp_t4) + 0xC)) = 0;
                (*(s32 *)((u8 *)(temp_t4) + 0x10)) = 0xB900031D;
                (*(s32 *)((u8 *)(temp_t4) + 0x14)) = 0x504240;
                (*(s32 *)((u8 *)(temp_t4) + 0x18)) = 0xFCFFFFFF;
                (*(s32 *)((u8 *)(temp_t4) + 0x1C)) = 0xFFFCF279;
                (*(s32 *)((u8 *)(temp_t4) + 0x24)) = 0;
                (*(s32 *)((u8 *)(temp_t4) + 0x28)) = 0xBA001001;
                (*(s32 *)((u8 *)(temp_t4) + 0x2C)) = 0;
                (*(s32 *)((u8 *)(temp_t4) + 0x30)) = 0xBA000C02;
                (*(s32 *)((u8 *)(temp_t4) + 0x34)) = 0;
                (*(s32 *)((u8 *)(temp_t4) + 0x38)) = 0xBA000903;
                (*(s32 *)((u8 *)(temp_t4) + 0x40)) = 0xBA000E02;
                (*(s32 *)((u8 *)(temp_t4) + 0x44)) = 0x8000;
                D_8037A174 = temp_t4 + 9;
                if (temp_v0->state == 0) {
                    (*(s32 *)((u8 *)(temp_t4) + 0x48)) = 0xFD100000;
                    (*(s32 *)((u8 *)(temp_t4) + 0x50)) = 0xE8000000;
                    (*(s32 *)((u8 *)(temp_t4) + 0x5C)) = 0x07000000;
                    (*(s32 *)((u8 *)(temp_t4) + 0x60)) = 0xE6000000;
                    (*(s32 *)((u8 *)(temp_t4) + 0x68)) = 0xF0000000;
                    (*(s32 *)((u8 *)(temp_t4) + 0x58)) = 0xF5000100;
                    (*(s32 *)((u8 *)(temp_t4) + 0x54)) = 0;
                    (*(s32 *)((u8 *)(temp_t4) + 0x64)) = 0;
                    (*(s32 *)((u8 *)(temp_t4) + 0x6C)) = 0x073FC000;
                    (*(s32 *)((u8 *)(temp_t4) + 0x70)) = 0xE7000000;
                    (*(s32 *)((u8 *)(temp_t4) + 0x74)) = 0;
                    (*(void **)((u8 *)(temp_t4) + 0x4C)) = (void *) (D_auto_80382D9C + (&D_auto_80382D9C - 0x1C));
                    D_8037A174 = temp_t4 + 15;
                    gfxDrawTextureTileScaled(&D_8037A174, D_auto_80382D9C + (&D_auto_80382D9C + 0x1E4), 2, 1, 0x64, 0x26, 0x20, 0x20, 0x6E, 0x56, 0x64, 0x26, 0, 0, D_80075038, D_80075038);
                    return;
                }
                (*(s32 *)((u8 *)(temp_t4) + 0x48)) = 0xFD100000;
                (*(s32 *)((u8 *)(temp_t4) + 0x50)) = 0xE8000000;
                (*(s32 *)((u8 *)(temp_t4) + 0x5C)) = 0x07000000;
                (*(s32 *)((u8 *)(temp_t4) + 0x60)) = 0xE6000000;
                (*(s32 *)((u8 *)(temp_t4) + 0x68)) = 0xF0000000;
                (*(s32 *)((u8 *)(temp_t4) + 0x58)) = 0xF5000100;
                (*(s32 *)((u8 *)(temp_t4) + 0x54)) = 0;
                (*(s32 *)((u8 *)(temp_t4) + 0x64)) = 0;
                (*(s32 *)((u8 *)(temp_t4) + 0x6C)) = 0x073FC000;
                (*(s32 *)((u8 *)(temp_t4) + 0x70)) = 0xE7000000;
                (*(s32 *)((u8 *)(temp_t4) + 0x74)) = 0;
                (*(void **)((u8 *)(temp_t4) + 0x4C)) = (void *) (D_auto_80382DA0 + (&D_auto_80382DA0 - 0x20));
                D_8037A174 = temp_t4 + 15;
                gfxDrawTextureTileScaled(&D_8037A174, D_auto_80382DA0 + (&D_auto_80382DA0 + 0x1E0), 2, 1, 0x86, 0x26, 0x20, 0x20, 0x5D, 0x56, 0x86, 0x26, 0, 0, D_auto_8007503C, D_auto_8007503C);
                if (gameStateModeIs3To6() != 0) {
                    gfxSetTextRenderState((Unknown800AB128 **) &D_8037A174);
                    tableSelectIndex(4);
                    textSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                    textSetPosition(0, 0x96);
                    textDrawStringCentered(&D_8037A174, D_auto_8037A16C, 0, 0x140);
                }
            }
        } else {
            temp_a0 = temp_v0->messageColor;
            if (temp_a0 != 0) {
                hudDrawCornerMessage(temp_a0, 0U, 0, (s32) temp_v0);
                if (temp_v0->messageExpireTick < D_801B4AA8) {
                    temp_v0->messageColor = 0;
                }
            }
            hudDrawPlayerMarkers(1);
            if ((gameGetCurrentState()->unk0 != 0U) && (gameGetCurrentState()->unk0 != 9U) && (gameGetCurrentState()->unk0 != 7U)) {
                temp_v0_4 = D_8037A174;
                (*(s32 *)((u8 *)(temp_v0_4) + 8)) = 0xBA000E02;
                (*(s32 *)((u8 *)(temp_v0_4) + 0xC)) = 0x8000;
                (*(s32 *)((u8 *)(temp_v0_4) + 0x14)) = 0x504240;
                temp_v0_4->words.w0 = 0xFC119623;
                temp_v0_4->words.w1 = 0xFF2FFFFF;
                (*(s32 *)((u8 *)(temp_v0_4) + 0x10)) = 0xB900031D;
                (*(s32 *)((u8 *)(temp_v0_4) + 0x18)) = 0xFA000101;
                (*(s32 *)((u8 *)(temp_v0_4) + 0x1C)) = (s32) (D_auto_8037A170 | ~0xFF);
                (*(s32 *)((u8 *)(temp_v0_4) + 0x20)) = 0xFD500000;
                D_8037A174 = temp_v0_4 + 6;
                (*(s32 *)((u8 *)(temp_v0_4) + 0x28)) = 0xF5500000;
                D_8037A174 = temp_v0_4 + 8;
                (*(s32 *)((u8 *)(temp_v0_4) + 0x38)) = 0xF3000000;
                D_8037A174 = temp_v0_4 + 10;
                (*(s32 *)((u8 *)(temp_v0_4) + 0x4C)) = 0x200;
                (*(s32 *)((u8 *)(temp_v0_4) + 0x2C)) = 0x07000200;
                (*(s32 *)((u8 *)(temp_v0_4) + 0x30)) = 0xE6000000;
                (*(s32 *)((u8 *)(temp_v0_4) + 0x34)) = 0;
                (*(s32 *)((u8 *)(temp_v0_4) + 0x3C)) = 0x073FF200;
                (*(s32 *)((u8 *)(temp_v0_4) + 0x40)) = 0xE7000000;
                (*(s32 *)((u8 *)(temp_v0_4) + 0x44)) = 0;
                (*(s32 *)((u8 *)(temp_v0_4) + 0x48)) = 0xF5400800;
                (*(void **)((u8 *)(temp_v0_4) + 0x24)) = (void *) (D_8037ADCC + (&D_8037ADCC - 0x34));
                D_8037A174 = temp_v0_4 + 11;
                (*(s32 *)((u8 *)(temp_v0_4) + 0x50)) = 0xF2000000;
                (*(s32 *)((u8 *)(temp_v0_4) + 0x54)) = 0xFC0FC;
                (*(s32 *)((u8 *)(temp_v0_4) + 0x58)) = 0xFD100000;
                D_8037A174 = temp_v0_4 + 13;
                (*(s32 *)((u8 *)(temp_v0_4) + 0x60)) = 0xE8000000;
                D_8037A174 = temp_v0_4 + 14;
                (*(s32 *)((u8 *)(temp_v0_4) + 0x6C)) = 0x07000000;
                D_8037A174 = temp_v0_4 + 16;
                (*(s32 *)((u8 *)(temp_v0_4) + 0x78)) = 0xF0000000;
                D_8037A174 = temp_v0_4 + 19;
                (*(s32 *)((u8 *)(temp_v0_4) + 0x90)) = 0xB4000000;
                D_8037A174 = temp_v0_4 + 20;
                (*(s32 *)((u8 *)(temp_v0_4) + 0x64)) = 0;
                (*(s32 *)((u8 *)(temp_v0_4) + 0x68)) = 0xF5000100;
                (*(s32 *)((u8 *)(temp_v0_4) + 0x70)) = 0xE6000000;
                (*(s32 *)((u8 *)(temp_v0_4) + 0x74)) = 0;
                (*(s32 *)((u8 *)(temp_v0_4) + 0x7C)) = 0x0703C000;
                (*(s32 *)((u8 *)(temp_v0_4) + 0x80)) = 0xE7000000;
                (*(s32 *)((u8 *)(temp_v0_4) + 0x84)) = 0;
                (*(s32 *)((u8 *)(temp_v0_4) + 0x88)) = 0xE4138084;
                (*(s32 *)((u8 *)(temp_v0_4) + 0x8C)) = 0x70040;
                (*(s32 *)((u8 *)(temp_v0_4) + 0x94)) = 0;
                (*(s32 *)((u8 *)(temp_v0_4) + 0x98)) = 0xB3000000;
                (*(s32 *)((u8 *)(temp_v0_4) + 0x9C)) = 0x04000400;
                (*(void **)((u8 *)(temp_v0_4) + 0x5C)) = (void *) (D_8037ADCC + (&D_8037ADCC - 0x54));
                tableSelectIndex(0);
                gfxSetTextRenderState((Unknown800AB128 **) &D_8037A174);
                textSetColor(0xAA, 0xAA, 0xAA, 0xFF);
                textSetPosition(0x30, 0x15);
                temp_s0_5 = (s16) temp_v0->roundKills;
                if (gameStateModeIs3To6() != 0) {
                    var_v0 = temp_s0_5;
                } else {
                    var_v0 = temp_v0->count + temp_s0_5;
                }
                textDrawNumberReversed(&D_8037A174, var_v0);
            } else {
                tableSelectIndex(0);
                gfxSetTextRenderState((Unknown800AB128 **) &D_8037A174);
                textSetColor(0xAA, 0xAA, 0xAA, 0xFF);
            }
            textSetPosition(0x9C, 0x1A);
            textDrawNumber(&D_8037A174);
            var_s1 = 0;
            if (local.sp54 != NULL) {
                var_s0 = (*(void **)((u8 *)(local.sp54) + 0x98));
                temp_v1 = D_8037A174;
                D_8037A174 = temp_v1 + 2;
                (*(s32 *)((u8 *)(temp_v1) + 0xC)) = 0x8000;
                D_8037A174 = temp_v1 + 4;
                temp_v1->words.w0 = 0xFC119623;
                temp_v1->words.w1 = 0xFF2FFFFF;
                (*(s32 *)((u8 *)(temp_v1) + 8)) = 0xBA000E02;
                (*(s32 *)((u8 *)(temp_v1) + 0x10)) = 0xB900031D;
                (*(s32 *)((u8 *)(temp_v1) + 0x14)) = 0x504240;
                (*(s32 *)((u8 *)(temp_v1) + 0x18)) = 0xFA000101;
                (*(s32 *)((u8 *)(temp_v1) + 0x1C)) = (s32) (D_auto_8037A170 | ~0xFF);
                if (var_s0 != NULL) {
                    do {
                        temp_s3_3 = playerGetRecord((u16) (*(u8 *)((u8 *)(var_s0) + 0xD)));
                        if (gameStateModeIs3To6() == 0) {
                            var_v1 = D_8037A174;
                            temp_a0_2 = ((temp_s3_3->soundClass + 0xD) * 4) + D_auto_8037AD78;
                            var_v1->words.w0 = 0xFD500000;
                            (*(s32 *)((u8 *)(var_v1) + 8)) = 0xF5500000;
                            (*(s32 *)((u8 *)(var_v1) + 0x2C)) = 0x200;
                            (*(s32 *)((u8 *)(var_v1) + 0x30)) = 0xF2000000;
                            (*(s32 *)((u8 *)(var_v1) + 0x18)) = 0xF3000000;
                            (*(s32 *)((u8 *)(var_v1) + 0xC)) = 0x07000200;
                            (*(s32 *)((u8 *)(var_v1) + 0x10)) = 0xE6000000;
                            (*(s32 *)((u8 *)(var_v1) + 0x14)) = 0;
                            (*(s32 *)((u8 *)(var_v1) + 0x1C)) = 0x070FF400;
                            (*(s32 *)((u8 *)(var_v1) + 0x20)) = 0xE7000000;
                            (*(s32 *)((u8 *)(var_v1) + 0x24)) = 0;
                            (*(s32 *)((u8 *)(var_v1) + 0x28)) = 0xF5400400;
                            (*(s32 *)((u8 *)(var_v1) + 0x34)) = 0x7C07C;
                            (*(s32 *)((u8 *)(var_v1) + 0x38)) = 0xFD100000;
                            var_v1->words.w1 = (u32) (*temp_a0_2 + &D_auto_8037AD98);
                            D_8037A174 = var_v1 + 10;
                            (*(s32 *)((u8 *)(var_v1) + 0x40)) = 0xE8000000;
                            (*(s32 *)((u8 *)(var_v1) + 0x44)) = 0;
                            (*(s32 *)((u8 *)(var_v1) + 0x48)) = 0xF5000100;
                            (*(void **)((u8 *)(var_v1) + 0x3C)) = (void *) (*temp_a0_2 + D_auto_8037AD78);
                            (*(s32 *)((u8 *)(var_v1) + 0x4C)) = 0x07000000;
                            D_8037A174 = var_v1 + 12;
                            (*(s32 *)((u8 *)(var_v1) + 0x58)) = 0xF0000000;
                            var_v0_2 = var_v1 + 13;
                            (*(s32 *)((u8 *)(var_v1) + 0x50)) = 0xE6000000;
                            (*(s32 *)((u8 *)(var_v1) + 0x54)) = 0;
                            (*(s32 *)((u8 *)(var_v1) + 0x5C)) = 0x0703C000;
                        } else {
                            if (gameGetCurrentState()->unk4 == 0x10) {
                                if (temp_s3_3->type != 0) {
                                    var_v1 = D_8037A174;
                                    var_v1->words.w0 = 0xFD500000;
                                    (*(s32 *)((u8 *)(var_v1) + 8)) = 0xF5500000;
                                    (*(s32 *)((u8 *)(var_v1) + 0x2C)) = 0x200;
                                    (*(s32 *)((u8 *)(var_v1) + 0x30)) = 0xF2000000;
                                    (*(s32 *)((u8 *)(var_v1) + 0x18)) = 0xF3000000;
                                    (*(s32 *)((u8 *)(var_v1) + 0xC)) = 0x07000200;
                                    (*(s32 *)((u8 *)(var_v1) + 0x10)) = 0xE6000000;
                                    (*(s32 *)((u8 *)(var_v1) + 0x14)) = 0;
                                    (*(s32 *)((u8 *)(var_v1) + 0x1C)) = 0x070FF400;
                                    (*(s32 *)((u8 *)(var_v1) + 0x20)) = 0xE7000000;
                                    (*(s32 *)((u8 *)(var_v1) + 0x24)) = 0;
                                    (*(s32 *)((u8 *)(var_v1) + 0x28)) = 0xF5400400;
                                    (*(s32 *)((u8 *)(var_v1) + 0x34)) = 0x7C07C;
                                    (*(s32 *)((u8 *)(var_v1) + 0x38)) = 0xFD100000;
                                    var_v1->words.w1 = (u32) (D_auto_8037ADA0 + &D_auto_8037AD98);
                                    var_a0_2 = D_auto_8037ADA0;
                                } else {
                                    goto block_42;
                                }
                            } else {
block_42:
                                var_v1 = D_8037A174;
                                var_v1->words.w0 = 0xFD500000;
                                (*(s32 *)((u8 *)(var_v1) + 8)) = 0xF5500000;
                                (*(s32 *)((u8 *)(var_v1) + 0x2C)) = 0x200;
                                (*(s32 *)((u8 *)(var_v1) + 0x30)) = 0xF2000000;
                                (*(s32 *)((u8 *)(var_v1) + 0x18)) = 0xF3000000;
                                (*(s32 *)((u8 *)(var_v1) + 0xC)) = 0x07000200;
                                (*(s32 *)((u8 *)(var_v1) + 0x10)) = 0xE6000000;
                                (*(s32 *)((u8 *)(var_v1) + 0x14)) = 0;
                                (*(s32 *)((u8 *)(var_v1) + 0x1C)) = 0x070FF400;
                                (*(s32 *)((u8 *)(var_v1) + 0x20)) = 0xE7000000;
                                (*(s32 *)((u8 *)(var_v1) + 0x24)) = 0;
                                (*(s32 *)((u8 *)(var_v1) + 0x28)) = 0xF5400400;
                                (*(s32 *)((u8 *)(var_v1) + 0x34)) = 0x7C07C;
                                (*(s32 *)((u8 *)(var_v1) + 0x38)) = 0xFD100000;
                                var_v1->words.w1 = (u32) (D_auto_8037AD84 + &D_auto_8037AD98);
                                var_a0_2 = D_auto_8037AD84;
                            }
                            D_8037A174 = var_v1 + 10;
                            (*(s32 *)((u8 *)(var_v1) + 0x40)) = 0xE8000000;
                            (*(s32 *)((u8 *)(var_v1) + 0x4C)) = 0x07000000;
                            (*(s32 *)((u8 *)(var_v1) + 0x44)) = 0;
                            (*(s32 *)((u8 *)(var_v1) + 0x48)) = 0xF5000100;
                            (*(void **)((u8 *)(var_v1) + 0x3C)) = (void *) (var_a0_2 + D_auto_8037AD78);
                            D_8037A174 = var_v1 + 12;
                            (*(s32 *)((u8 *)(var_v1) + 0x58)) = 0xF0000000;
                            var_v0_2 = var_v1 + 13;
                            (*(s32 *)((u8 *)(var_v1) + 0x50)) = 0xE6000000;
                            (*(s32 *)((u8 *)(var_v1) + 0x54)) = 0;
                            (*(s32 *)((u8 *)(var_v1) + 0x5C)) = 0x0703C000;
                        }
                        D_8037A174 = var_v0_2;
                        (*(s32 *)((u8 *)(var_v1) + 0x60)) = 0xE7000000;
                        (*(s32 *)((u8 *)(var_v1) + 0x64)) = 0;
                        temp_v1_2 = D_8037A174;
                        temp_v1_2->words.w0 = ((((0x125 - var_s1) * 4) & 0xFFF) << 0xC) | 0xE4000370;
                        temp_v1_2->words.w1 = ((((0x105 - var_s1) * 4) & 0xFFF) << 0xC) | 0x2F0;
                        (*(s32 *)((u8 *)(temp_v1_2) + 8)) = 0xB4000000;
                        (*(s32 *)((u8 *)(temp_v1_2) + 0xC)) = 0;
                        (*(s32 *)((u8 *)(temp_v1_2) + 0x10)) = 0xB3000000;
                        (*(s32 *)((u8 *)(temp_v1_2) + 0x14)) = 0x04000400;
                        var_s0 = (*(void **)((u8 *)(var_s0) + 0x2C));
                        D_8037A174 = temp_v1_2 + 3;
                        var_s1 += 0xA;
                    } while (var_s0 != NULL);
                }
                temp_s1_3 = (*(s32 *)((u8 *)(local.sp54) + 0x474));
                temp_v0_5 = (*(u16 *)((u8 *)(((temp_s1_3 * 2) + local.sp54)) + 0x480));
                var_s0_2 = 0x10;
                local.sp64 = temp_v0_5 << 0x10;
                local.sp4C = (s32) (s16) temp_v0_5;
                if (temp_s1_3 != 0) {
                    var_s0_2 = 0x29;
                }
                gfxAppendFilledRect(&D_8037A174, 0xF4, 0x10, 0x30, var_s0_2, 0x32, 0x32, 0x32, 0xD2);
                local.sp6C = 0xFC119623;
                local.sp74 = 0xFF2FFFFF;
                otherModeHigh = 0xBA000E02;
                otherModeLow = 0xB900031D;
                temp_t1 = D_8037A174;
                renderMode = 0x504240;
                temp_t1->words.w0 = 0xFC119623;
                temp_t1->words.w1 = 0xFF2FFFFF;
                (*(s32 *)((u8 *)(temp_t1) + 8)) = 0xBA000E02;
                (*(s32 *)((u8 *)(temp_t1) + 0xC)) = 0x8000;
                (*(s32 *)((u8 *)(temp_t1) + 0x10)) = 0xB900031D;
                (*(s32 *)((u8 *)(temp_t1) + 0x1C)) = (s32) (D_auto_8037A170 | ~0xFF);
                D_8037A174 = temp_t1 + 6;
                (*(s32 *)((u8 *)(temp_t1) + 0x18)) = 0xFA000101;
                D_8037A174 = temp_t1 + 7;
                (*(s32 *)((u8 *)(temp_t1) + 0x14)) = 0x504240;
                (*(s32 *)((u8 *)(temp_t1) + 0x20)) = 0xFD500000;
                (*(s32 *)((u8 *)(temp_t1) + 0x28)) = 0xF5500000;
                (*(s32 *)((u8 *)(temp_t1) + 0x2C)) = 0x07000200;
                (*(s32 *)((u8 *)(temp_t1) + 0x30)) = 0xE6000000;
                (*(s32 *)((u8 *)(temp_t1) + 0x34)) = 0;
                D_8037A174 = temp_t1 + 9;
                (*(s32 *)((u8 *)(temp_t1) + 0x38)) = 0xF3000000;
                (*(s32 *)((u8 *)(temp_t1) + 0x4C)) = 0x200;
                D_8037A174 = temp_t1 + 10;
                (*(s32 *)((u8 *)(temp_t1) + 0x3C)) = 0x073FF200;
                (*(s32 *)((u8 *)(temp_t1) + 0x40)) = 0xE7000000;
                (*(s32 *)((u8 *)(temp_t1) + 0x44)) = 0;
                (*(s32 *)((u8 *)(temp_t1) + 0x48)) = 0xF5400800;
                (*(void **)((u8 *)(temp_t1) + 0x24)) = (void *) (D_auto_8037AD88 + &D_auto_8037AD98);
                D_8037A174 = temp_t1 + 11;
                (*(s32 *)((u8 *)(temp_t1) + 0x50)) = 0xF2000000;
                (*(s32 *)((u8 *)(temp_t1) + 0x54)) = 0xFC0FC;
                (*(s32 *)((u8 *)(temp_t1) + 0x58)) = 0xFD100000;
                D_8037A174 = temp_t1 + 13;
                (*(s32 *)((u8 *)(temp_t1) + 0x60)) = 0xE8000000;
                D_8037A174 = temp_t1 + 15;
                (*(s32 *)((u8 *)(temp_t1) + 0x6C)) = 0x07000000;
                D_8037A174 = temp_t1 + 18;
                (*(s32 *)((u8 *)(temp_t1) + 0x88)) = (s32) (((var_s0_2 + 0x10) * 4) | 0xE4490000);
                (*(s32 *)((u8 *)(temp_t1) + 0x78)) = 0xF0000000;
                (*(s32 *)((u8 *)(temp_t1) + 0x64)) = 0;
                (*(s32 *)((u8 *)(temp_t1) + 0x68)) = 0xF5000100;
                (*(s32 *)((u8 *)(temp_t1) + 0x70)) = 0xE6000000;
                (*(s32 *)((u8 *)(temp_t1) + 0x74)) = 0;
                (*(s32 *)((u8 *)(temp_t1) + 0x7C)) = 0x0703C000;
                (*(s32 *)((u8 *)(temp_t1) + 0x80)) = 0xE7000000;
                (*(s32 *)((u8 *)(temp_t1) + 0x84)) = 0;
                (*(s32 *)((u8 *)(temp_t1) + 0x8C)) = 0x3D0040;
                D_8037A174 = temp_t1 + 19;
                (*(s32 *)((u8 *)(temp_t1) + 0x90)) = 0xB4000000;
                temp_s0_6 = &D_auto_8037AD88 - 0x10;
                (*(s32 *)((u8 *)(temp_t1) + 0x94)) = 0;
                D_8037A174 = temp_t1 + 20;
                (*(s32 *)((u8 *)(temp_t1) + 0x98)) = 0xB3000000;
                (*(s32 *)((u8 *)(temp_t1) + 0x9C)) = 0x04000400;
                (*(void **)((u8 *)(temp_t1) + 0x5C)) = (void *) (D_auto_8037AD88 + temp_s0_6);
                if (temp_s1_3 != 0) {
                    (*(s32 *)((u8 *)(temp_t1) + 0xA0)) = 0xFA000101;
                    (*(s32 *)((u8 *)(temp_t1) + 0xA8)) = 0xFD500000;
                    temp_v1_3 = (-((*(u8 *)((u8 *)(local.sp54) + 0x409)) != 0) & 0xFF) | 0x40;
                    (*(s32 *)((u8 *)(temp_t1) + 0xA4)) = (s32) ((temp_v1_3 << 0x18) | (temp_v1_3 << 0x10) | (temp_v1_3 << 8) | D_auto_8037A170);
                    temp_v1_4 = (temp_s1_3 * 4) + &D_auto_8014165C;
                    (*(s32 *)((u8 *)(temp_t1) + 0xB0)) = 0xF5500000;
                    (*(s32 *)((u8 *)(temp_t1) + 0xC0)) = 0xF3000000;
                    (*(s32 *)((u8 *)(temp_t1) + 0xD4)) = 0x200;
                    (*(s32 *)((u8 *)(temp_t1) + 0xD8)) = 0xF2000000;
                    (*(s32 *)((u8 *)(temp_t1) + 0xE0)) = 0xFD100000;
                    (*(s32 *)((u8 *)(temp_t1) + 0xB4)) = 0x07000200;
                    (*(s32 *)((u8 *)(temp_t1) + 0xB8)) = 0xE6000000;
                    (*(s32 *)((u8 *)(temp_t1) + 0xBC)) = 0;
                    (*(s32 *)((u8 *)(temp_t1) + 0xC4)) = 0x070FF400;
                    (*(s32 *)((u8 *)(temp_t1) + 0xC8)) = 0xE7000000;
                    (*(s32 *)((u8 *)(temp_t1) + 0xCC)) = 0;
                    (*(s32 *)((u8 *)(temp_t1) + 0xD0)) = 0xF5400400;
                    (*(s32 *)((u8 *)(temp_t1) + 0xDC)) = 0x7C07C;
                    (*(void **)((u8 *)(temp_t1) + 0xAC)) = (void *) (temp_s0_6[*temp_v1_4] + &D_auto_8037AD98);
                    D_8037A174 = temp_t1 + 30;
                    (*(void **)((u8 *)(temp_t1) + 0xE4)) = (void *) (temp_s0_6[*temp_v1_4] + temp_s0_6);
                    (*(s32 *)((u8 *)(temp_t1) + 0xE8)) = 0xE8000000;
                    D_8037A174 = temp_t1 + 32;
                    (*(s32 *)((u8 *)(temp_t1) + 0xF4)) = 0x07000000;
                    D_8037A174 = temp_t1 + 35;
                    (*(s32 *)((u8 *)(temp_t1) + 0x100)) = 0xF0000000;
                    D_8037A174 = temp_t1 + 36;
                    (*(s32 *)((u8 *)(temp_t1) + 0x118)) = 0xB4000000;
                    (*(s32 *)((u8 *)(temp_t1) + 0xEC)) = 0;
                    (*(s32 *)((u8 *)(temp_t1) + 0xF0)) = 0xF5000100;
                    (*(s32 *)((u8 *)(temp_t1) + 0xF8)) = 0xE6000000;
                    (*(s32 *)((u8 *)(temp_t1) + 0xFC)) = 0;
                    (*(s32 *)((u8 *)(temp_t1) + 0x104)) = 0x0703C000;
                    (*(s32 *)((u8 *)(temp_t1) + 0x108)) = 0xE7000000;
                    (*(s32 *)((u8 *)(temp_t1) + 0x10C)) = 0;
                    (*(s32 *)((u8 *)(temp_t1) + 0x110)) = 0xE442C0D4;
                    (*(s32 *)((u8 *)(temp_t1) + 0x114)) = 0x3DC084;
                    (*(s32 *)((u8 *)(temp_t1) + 0x11C)) = 0;
                    D_8037A174 = temp_t1 + 37;
                    (*(s32 *)((u8 *)(temp_t1) + 0x120)) = 0xB3000000;
                    (*(s32 *)((u8 *)(temp_t1) + 0x124)) = 0x04000400;
                    gfxSetTextRenderState((Unknown800AB128 **) &D_8037A174);
                    textSetPosition(0x117, 0x28);
                    textDrawNumberReversed(&D_8037A174, local.sp4C);
                }
                temp_v1_5 = D_8037A174;
                temp_v1_5->words.w0 = local.sp6C;
                temp_a0_3 = (-((*(u8 *)((u8 *)(local.sp54) + 0x408)) != 0) & 0xFF) | 0x40;
                temp_v1_5->words.w1 = local.sp74;
                (*(s32 *)((u8 *)(temp_v1_5) + 8)) = otherModeHigh;
                (*(s32 *)((u8 *)(temp_v1_5) + 0xC)) = 0x8000;
                (*(s32 *)((u8 *)(temp_v1_5) + 0x10)) = otherModeLow;
                (*(s32 *)((u8 *)(temp_v1_5) + 0x14)) = renderMode;
                (*(s32 *)((u8 *)(temp_v1_5) + 0x18)) = 0xFA000101;
                (*(s32 *)((u8 *)(temp_v1_5) + 0x1C)) = (s32) ((temp_a0_3 << 0x18) | (temp_a0_3 << 0x10) | (temp_a0_3 << 8) | D_auto_8037A170);
                (*(s32 *)((u8 *)(temp_v1_5) + 0x20)) = 0xFD500000;
                D_8037A174 = temp_v1_5 + 7;
                (*(s32 *)((u8 *)(temp_v1_5) + 0x28)) = 0xF5500000;
                (*(s32 *)((u8 *)(temp_v1_5) + 0x2C)) = 0x07000200;
                (*(s32 *)((u8 *)(temp_v1_5) + 0x30)) = 0xE6000000;
                D_8037A174 = temp_v1_5 + 9;
                (*(s32 *)((u8 *)(temp_v1_5) + 0x38)) = 0xF3000000;
                (*(s32 *)((u8 *)(temp_v1_5) + 0x34)) = 0;
                (*(s32 *)((u8 *)(temp_v1_5) + 0x3C)) = 0x070FF400;
                (*(s32 *)((u8 *)(temp_v1_5) + 0x40)) = 0xE7000000;
                (*(s32 *)((u8 *)(temp_v1_5) + 0x44)) = 0;
                D_8037A174 = temp_v1_5 + 10;
                (*(s32 *)((u8 *)(temp_v1_5) + 0x48)) = 0xF5400400;
                (*(void **)((u8 *)(temp_v1_5) + 0x24)) = (void *) (D_auto_8037ADC0 + &D_auto_8037AD98);
                (*(s32 *)((u8 *)(temp_v1_5) + 0x4C)) = 0x200;
                (*(s32 *)((u8 *)(temp_v1_5) + 0x50)) = 0xF2000000;
                (*(s32 *)((u8 *)(temp_v1_5) + 0x54)) = 0x7C07C;
                (*(s32 *)((u8 *)(temp_v1_5) + 0x58)) = 0xFD100000;
                D_8037A174 = temp_v1_5 + 13;
                (*(s32 *)((u8 *)(temp_v1_5) + 0x60)) = 0xE8000000;
                D_8037A174 = temp_v1_5 + 15;
                (*(s32 *)((u8 *)(temp_v1_5) + 0x6C)) = 0x07000000;
                D_8037A174 = temp_v1_5 + 18;
                (*(s32 *)((u8 *)(temp_v1_5) + 0x78)) = 0xF0000000;
                (*(s32 *)((u8 *)(temp_v1_5) + 0x64)) = 0;
                (*(s32 *)((u8 *)(temp_v1_5) + 0x68)) = 0xF5000100;
                (*(s32 *)((u8 *)(temp_v1_5) + 0x70)) = 0xE6000000;
                (*(s32 *)((u8 *)(temp_v1_5) + 0x74)) = 0;
                (*(s32 *)((u8 *)(temp_v1_5) + 0x7C)) = 0x0703C000;
                (*(s32 *)((u8 *)(temp_v1_5) + 0x80)) = 0xE7000000;
                (*(s32 *)((u8 *)(temp_v1_5) + 0x84)) = 0;
                (*(s32 *)((u8 *)(temp_v1_5) + 0x88)) = 0xE4430070;
                D_8037A174 = temp_v1_5 + 19;
                (*(s32 *)((u8 *)(temp_v1_5) + 0x90)) = 0xB4000000;
                (*(s32 *)((u8 *)(temp_v1_5) + 0x8C)) = 0x3DC050;
                (*(s32 *)((u8 *)(temp_v1_5) + 0x94)) = 0;
                D_8037A174 = temp_v1_5 + 20;
                (*(s32 *)((u8 *)(temp_v1_5) + 0x98)) = 0xB3000000;
                (*(s32 *)((u8 *)(temp_v1_5) + 0x9C)) = 0x04000400;
                (*(void **)((u8 *)(temp_v1_5) + 0x5C)) = (void *) (D_auto_8037ADC0 + temp_s0_6);
                gfxSetTextRenderState((Unknown800AB128 **) &D_8037A174);
                textSetPosition(0x11A, 0x14);
                temp_v0_6 = (*(u16 *)((u8 *)((((*(s32 *)((u8 *)(local.sp54) + 0x468)) * 2) + local.sp54)) + 0x480));
                textDrawNumberReversed(&D_8037A174, (s16) temp_v0_6);
                hudDrawBarsPlayers12(0x7B, 0x10, (*(s32 *)((u8 *)(local.sp54) + 0x1C)), (*(s32 *)((u8 *)(local.sp54) + 0x20)));
            }
            hudDrawPlayerStatsPanel(0);
        }
    }
}


void hudDrawForPlayers2(s32 unused) {
    s32 width, x;
    u16 sp46;
    u16 sp4E;
    u16 sp56;
    u16 sp5E;
    u16 sp66;
    u16 sp6E;
    u8 sp77;
    Gfx *temp_a1_3;
    Gfx *temp_a2;
    Gfx *temp_t5;
    Gfx *temp_t5_2;
    Gfx *temp_v0_6;
    Gfx *temp_v0_7;
    Gfx *temp_v0_8;
    Gfx *temp_v1;
    Gfx *temp_v1_2;
    Gfx *temp_v1_3;
    Gfx *temp_v1_4;
    Gfx *temp_v1_5;
    Gfx *temp_v1_6;
    Gfx *temp_v1_7;
    Gfx *temp_v1_8;
    s32 var_a2;
    s32 var_a3;
    PlayerRecord *temp_v0;
    PlayerRecord *temp_v0_3;
    PlayerRecord *temp_v0_5;
    f32 temp_f20;
    s16 temp_a0;
    s16 temp_s0;
    s16 temp_s0_2;
    s16 var_v0;
    s16 var_v0_2;
    s32 *temp_a0_3;
    s32 *temp_a0_5;
    s32 *temp_a1;
    s32 *temp_a1_2;
    s32 temp_a0_2;
    s32 temp_a0_4;
    s32 temp_a0_6;
    s32 temp_a0_7;
    s32 temp_a0_8;
    s32 temp_s0_3;
    s32 temp_s0_4;
    s32 temp_v1_10;
    s32 temp_v1_9;
    s32 var_s1;
    s32 var_s1_2;
    s32 var_s2;
    s32 var_v1;
    s32 var_v1_2;
    u16 temp_s1;
    u16 temp_v0_10;
    u16 temp_v0_9;
    u16 var_t0;
    void *temp_v0_2;
    void *temp_v0_4;
    void *var_a1;
    void *var_a1_2;
    void *var_s0;
    void *var_s0_2;

    temp_v0 = playerGetRecord(0U);
    temp_a0 = temp_v0->selectedUnit;
    sp66 = 0;
    sp6E = 0;
    D_auto_8037A130 = temp_v0;
    temp_v0_2 = unitGetRecord(temp_a0);
    D_auto_8037A120 = temp_v0_2;
    var_v1 = 0;
    if (temp_v0_2 != NULL) {
        var_v1 = D_auto_8037A130->state == 1;
    }
    (*(s32 *)((u8 *)(&D_auto_8037A150) + 0)) = var_v1;
    temp_v0_3 = playerGetRecord(1U);
    D_auto_8037A134 = temp_v0_3;
    temp_v0_4 = unitGetRecord(temp_v0_3->selectedUnit);
    D_auto_8037A124 = temp_v0_4;
    var_v1_2 = 0;
    if (temp_v0_4 != NULL) {
        var_v1_2 = D_auto_8037A134->state == 1;
    }
    sp77 = 0;
    D_auto_8037A154 = var_v1_2;
    if (((*(s32 *)((u8 *)(&D_auto_8037A150) + 0)) != 0) || (var_v1_2 != 0)) {
        sp77 = 1;
    }
    sp56 = 0;
    sp46 = 0;
    sp5E = 0;
    sp4E = 0;
    if (D_8012578C == 7) {
        hudDrawStatusTwoPlayers();
        return;
    }
    var_s2 = 0;
    temp_f20 = D_80075040;
    do {
        temp_s1 = var_s2 & 0xFFFF;
        if ((playerGetRecord(temp_s1)->state == 0) || (playerGetRecord(temp_s1)->state == 2)) {
            temp_v1 = D_8037A174;
            D_8037A174 = temp_v1 + 8;
            (*(s32 *)((u8 *)(temp_v1) + 0x3C)) = 0xC00;
            D_8037A174 = temp_v1 + 9;
            temp_v1->words.w0 = 0xE7000000;
            temp_v1->words.w1 = 0;
            (*(s32 *)((u8 *)(temp_v1) + 8)) = 0xBA001402;
            (*(s32 *)((u8 *)(temp_v1) + 0xC)) = 0;
            (*(s32 *)((u8 *)(temp_v1) + 0x10)) = 0xB900031D;
            (*(s32 *)((u8 *)(temp_v1) + 0x14)) = 0x504240;
            (*(s32 *)((u8 *)(temp_v1) + 0x18)) = 0xFCFFFFFF;
            (*(s32 *)((u8 *)(temp_v1) + 0x1C)) = 0xFFFCF279;
            (*(s32 *)((u8 *)(temp_v1) + 0x20)) = 0xBA001301;
            (*(s32 *)((u8 *)(temp_v1) + 0x24)) = 0;
            (*(s32 *)((u8 *)(temp_v1) + 0x28)) = 0xBA001001;
            (*(s32 *)((u8 *)(temp_v1) + 0x2C)) = 0;
            (*(s32 *)((u8 *)(temp_v1) + 0x30)) = 0xBA000C02;
            (*(s32 *)((u8 *)(temp_v1) + 0x34)) = 0;
            (*(s32 *)((u8 *)(temp_v1) + 0x38)) = 0xBA000903;
            (*(s32 *)((u8 *)(temp_v1) + 0x40)) = 0xBA000E02;
            (*(s32 *)((u8 *)(temp_v1) + 0x44)) = 0x8000;
            if (playerGetRecord(temp_s1)->state == 0) {
                temp_v1_2 = D_8037A174;
                temp_v1_2->words.w0 = 0xFD100000;
                (*(s32 *)((u8 *)(temp_v1_2) + 8)) = 0xE8000000;
                (*(s32 *)((u8 *)(temp_v1_2) + 0x14)) = 0x07000000;
                (*(s32 *)((u8 *)(temp_v1_2) + 0x18)) = 0xE6000000;
                (*(s32 *)((u8 *)(temp_v1_2) + 0x20)) = 0xF0000000;
                (*(s32 *)((u8 *)(temp_v1_2) + 0x24)) = 0x073FC000;
                (*(void **)((u8 *)(temp_v1_2) + 0xC)) = NULL;
                (*(s32 *)((u8 *)(temp_v1_2) + 0x10)) = 0xF5000100;
                (*(s32 *)((u8 *)(temp_v1_2) + 0x1C)) = 0;
                (*(s32 *)((u8 *)(temp_v1_2) + 0x28)) = 0xE7000000;
                (*(s32 *)((u8 *)(temp_v1_2) + 0x2C)) = 0;
                temp_v1_2->words.w1 = (u32) ((*(s32 *)((u8 *)(&D_auto_80382D9C) + 0)) + (&D_auto_80382D9C - 0x1C));
                width = 100;
                x = ((u16 *)&D_auto_80141618)[temp_s1 - 2];
                var_t0 = ((u16 *)&D_auto_80141618)[temp_s1];
                D_8037A174 = temp_v1_2 + 6;
                var_a1 = (*(s32 *)((u8 *)(&D_auto_80382D9C) + 0)) + &D_auto_80382F80;
            } else {
                temp_v1_3 = D_8037A174;
                temp_v1_3->words.w0 = 0xFD100000;
                (*(s32 *)((u8 *)(temp_v1_3) + 8)) = 0xE8000000;
                (*(s32 *)((u8 *)(temp_v1_3) + 0x14)) = 0x07000000;
                (*(s32 *)((u8 *)(temp_v1_3) + 0x18)) = 0xE6000000;
                (*(s32 *)((u8 *)(temp_v1_3) + 0x20)) = 0xF0000000;
                (*(s32 *)((u8 *)(temp_v1_3) + 0x24)) = 0x073FC000;
                (*(void **)((u8 *)(temp_v1_3) + 0xC)) = NULL;
                (*(s32 *)((u8 *)(temp_v1_3) + 0x10)) = 0xF5000100;
                (*(s32 *)((u8 *)(temp_v1_3) + 0x1C)) = 0;
                (*(s32 *)((u8 *)(temp_v1_3) + 0x28)) = 0xE7000000;
                (*(s32 *)((u8 *)(temp_v1_3) + 0x2C)) = 0;
                temp_v1_3->words.w1 = (u32) ((*(s32 *)((u8 *)(&D_auto_80382D9C) + 4)) + ((&D_auto_80382D9C + 4) - 0x20));
                width = 134;
                x = ((u16 *)&D_auto_80141610)[temp_s1 - 2];
                var_t0 = ((u16 *)&D_auto_80141610)[temp_s1];
                D_8037A174 = temp_v1_3 + 6;
                var_a1 = (*(s32 *)((u8 *)(&D_auto_80382D9C) + 4)) + &D_auto_80382F80;
            }
            gfxDrawTextureTileScaled(&D_8037A174, var_a1, 2, 1, width, 38, 32, 32, x, var_t0, width, 38, 0, 0, temp_f20, temp_f20);
            var_s2 += 1;
        } else {
            temp_v0_5 = playerGetRecord(temp_s1);
            temp_a0_2 = temp_v0_5->messageColor;
            if (temp_a0_2 != 0) {
                hudDrawCornerMessage(temp_a0_2, (u32) temp_s1, 1, (s32) temp_v0_5);
                if (temp_v0_5->messageExpireTick < D_801B4AA8) {
                    temp_v0_5->messageColor = 0;
                }
            }
            var_s2 += 1;
        }
    } while ((u32) (var_s2 & 0xFFFF) < 2U);
    if (sp77 != 0) {
        var_a3 = 0xFF2FFFFF;
        var_a2 = 0x504240;
        temp_v1_4 = D_8037A174;
        var_a1_2 = (void *)0xFA000101;
        (*(s32 *)((u8 *)(temp_v1_4) + 8)) = 0xBA000E02;
        (*(void **)((u8 *)(temp_v1_4) + 0xC)) = (void *)0x8000;
        temp_v1_4->words.w0 = 0xFC119623;
        temp_v1_4->words.w1 = 0xFF2FFFFF;
        (*(s32 *)((u8 *)(temp_v1_4) + 0x10)) = 0xB900031D;
        (*(s32 *)((u8 *)(temp_v1_4) + 0x14)) = 0x504240;
        (*(s32 *)((u8 *)(temp_v1_4) + 0x18)) = 0xFA000101;
        (*(s32 *)((u8 *)(temp_v1_4) + 0x1C)) = (s32) (D_auto_8037A170 | ~0xFF);
        D_8037A174 = temp_v1_4 + 4;
        if ((*(s32 *)((u8 *)(&D_auto_8037A150) + 0)) != 0) {
            var_s0 = (*(void **)((u8 *)(D_auto_8037A120) + 0x98));
            var_s1 = 0;
            if (var_s0 != NULL) {
                do {
                    var_a2 = 0x07000200;
                    var_a3 = 0x070FF400;
                    temp_v1_5 = D_8037A174;
                    temp_a0_3 = ((playerGetRecord((u16) (*(u8 *)((u8 *)(var_s0) + 0xD)))->soundClass + 0xD) * 4) + D_auto_8037AD78;
                    temp_v1_5->words.w0 = 0xFD500000;
                    (*(s32 *)((u8 *)(temp_v1_5) + 8)) = 0xF5500000;
                    (*(s32 *)((u8 *)(temp_v1_5) + 0x18)) = 0xF3000000;
                    (*(s32 *)((u8 *)(temp_v1_5) + 0x2C)) = 0x200;
                    (*(s32 *)((u8 *)(temp_v1_5) + 0x30)) = 0xF2000000;
                    (*(s32 *)((u8 *)(temp_v1_5) + 0x38)) = 0xFD100000;
                    (*(void **)((u8 *)(temp_v1_5) + 0xC)) = (void *)0x07000200;
                    (*(s32 *)((u8 *)(temp_v1_5) + 0x10)) = 0xE6000000;
                    (*(s32 *)((u8 *)(temp_v1_5) + 0x14)) = 0;
                    (*(s32 *)((u8 *)(temp_v1_5) + 0x1C)) = 0x070FF400;
                    (*(s32 *)((u8 *)(temp_v1_5) + 0x20)) = 0xE7000000;
                    (*(s32 *)((u8 *)(temp_v1_5) + 0x24)) = 0;
                    (*(s32 *)((u8 *)(temp_v1_5) + 0x28)) = 0xF5400400;
                    (*(s32 *)((u8 *)(temp_v1_5) + 0x34)) = 0x7C07C;
                    var_a1_2 = *temp_a0_3 + (D_auto_8037AD78 + 0x20);
                    temp_v1_5->words.w1 = (u32) var_a1_2;
                    D_8037A174 = temp_v1_5 + 10;
                    (*(s32 *)((u8 *)(temp_v1_5) + 0x40)) = 0xE8000000;
                    (*(s32 *)((u8 *)(temp_v1_5) + 0x44)) = 0;
                    (*(s32 *)((u8 *)(temp_v1_5) + 0x48)) = 0xF5000100;
                    (*(void **)((u8 *)(temp_v1_5) + 0x3C)) = (void *) (*temp_a0_3 + D_auto_8037AD78);
                    (*(s32 *)((u8 *)(temp_v1_5) + 0x4C)) = 0x07000000;
                    temp_a0_4 = var_s1 & 0xFF;
                    (*(s32 *)((u8 *)(temp_v1_5) + 0x58)) = 0xF0000000;
                    (*(s32 *)((u8 *)(temp_v1_5) + 0x68)) = (s32) (((((0x139 - temp_a0_4) * 4) & 0xFFF) << 0xC) | 0xE40000C4);
                    (*(s32 *)((u8 *)(temp_v1_5) + 0x6C)) = (s32) (((((0x119 - temp_a0_4) * 4) & 0xFFF) << 0xC) | 0x44);
                    (*(s32 *)((u8 *)(temp_v1_5) + 0x70)) = 0xB4000000;
                    (*(s32 *)((u8 *)(temp_v1_5) + 0x50)) = 0xE6000000;
                    (*(s32 *)((u8 *)(temp_v1_5) + 0x54)) = 0;
                    (*(s32 *)((u8 *)(temp_v1_5) + 0x5C)) = 0x0703C000;
                    (*(s32 *)((u8 *)(temp_v1_5) + 0x60)) = 0xE7000000;
                    (*(s32 *)((u8 *)(temp_v1_5) + 0x64)) = 0;
                    (*(s32 *)((u8 *)(temp_v1_5) + 0x74)) = 0;
                    (*(s32 *)((u8 *)(temp_v1_5) + 0x78)) = 0xB3000000;
                    (*(s32 *)((u8 *)(temp_v1_5) + 0x7C)) = 0x04000400;
                    var_s0 = (*(void **)((u8 *)(var_s0) + 0x2C));
                    D_8037A174 = temp_v1_5 + 16;
                    var_s1 += 0xA;
                } while (var_s0 != NULL);
            }
        }
        if (D_auto_8037A154 != 0) {
            var_s0_2 = (*(void **)((u8 *)(D_auto_8037A124) + 0x98));
            var_s1_2 = 0;
            if (var_s0_2 != NULL) {
                do {
                    var_a2 = 0x07000200;
                    var_a3 = 0x070FF400;
                    temp_v1_6 = D_8037A174;
                    temp_a0_5 = ((playerGetRecord((u16) (*(u8 *)((u8 *)(var_s0_2) + 0xD)))->soundClass + 0xD) * 4) + D_auto_8037AD78;
                    temp_v1_6->words.w0 = 0xFD500000;
                    (*(s32 *)((u8 *)(temp_v1_6) + 8)) = 0xF5500000;
                    (*(s32 *)((u8 *)(temp_v1_6) + 0x18)) = 0xF3000000;
                    (*(s32 *)((u8 *)(temp_v1_6) + 0x2C)) = 0x200;
                    (*(s32 *)((u8 *)(temp_v1_6) + 0x30)) = 0xF2000000;
                    (*(s32 *)((u8 *)(temp_v1_6) + 0x38)) = 0xFD100000;
                    (*(void **)((u8 *)(temp_v1_6) + 0xC)) = (void *)0x07000200;
                    (*(s32 *)((u8 *)(temp_v1_6) + 0x10)) = 0xE6000000;
                    (*(s32 *)((u8 *)(temp_v1_6) + 0x14)) = 0;
                    (*(s32 *)((u8 *)(temp_v1_6) + 0x1C)) = 0x070FF400;
                    (*(s32 *)((u8 *)(temp_v1_6) + 0x20)) = 0xE7000000;
                    (*(s32 *)((u8 *)(temp_v1_6) + 0x24)) = 0;
                    (*(s32 *)((u8 *)(temp_v1_6) + 0x28)) = 0xF5400400;
                    (*(s32 *)((u8 *)(temp_v1_6) + 0x34)) = 0x7C07C;
                    var_a1_2 = *temp_a0_5 + (D_auto_8037AD78 + 0x20);
                    temp_v1_6->words.w1 = (u32) var_a1_2;
                    D_8037A174 = temp_v1_6 + 10;
                    (*(s32 *)((u8 *)(temp_v1_6) + 0x40)) = 0xE8000000;
                    (*(s32 *)((u8 *)(temp_v1_6) + 0x44)) = 0;
                    (*(s32 *)((u8 *)(temp_v1_6) + 0x48)) = 0xF5000100;
                    (*(void **)((u8 *)(temp_v1_6) + 0x3C)) = (void *) (*temp_a0_5 + D_auto_8037AD78);
                    (*(s32 *)((u8 *)(temp_v1_6) + 0x4C)) = 0x07000000;
                    temp_a0_6 = var_s1_2 & 0xFF;
                    (*(s32 *)((u8 *)(temp_v1_6) + 0x58)) = 0xF0000000;
                    (*(s32 *)((u8 *)(temp_v1_6) + 0x68)) = (s32) (((((0x139 - temp_a0_6) * 4) & 0xFFF) << 0xC) | 0xE400027C);
                    (*(s32 *)((u8 *)(temp_v1_6) + 0x6C)) = (s32) (((((0x119 - temp_a0_6) * 4) & 0xFFF) << 0xC) | 0x1FC);
                    (*(s32 *)((u8 *)(temp_v1_6) + 0x70)) = 0xB4000000;
                    (*(s32 *)((u8 *)(temp_v1_6) + 0x50)) = 0xE6000000;
                    (*(s32 *)((u8 *)(temp_v1_6) + 0x54)) = 0;
                    (*(s32 *)((u8 *)(temp_v1_6) + 0x5C)) = 0x0703C000;
                    (*(s32 *)((u8 *)(temp_v1_6) + 0x60)) = 0xE7000000;
                    (*(s32 *)((u8 *)(temp_v1_6) + 0x64)) = 0;
                    (*(s32 *)((u8 *)(temp_v1_6) + 0x74)) = 0;
                    (*(s32 *)((u8 *)(temp_v1_6) + 0x78)) = 0xB3000000;
                    (*(s32 *)((u8 *)(temp_v1_6) + 0x7C)) = 0x04000400;
                    var_s0_2 = (*(void **)((u8 *)(var_s0_2) + 0x2C));
                    D_8037A174 = temp_v1_6 + 16;
                    var_s1_2 += 0xA;
                } while (var_s0_2 != NULL);
            }
        }
        hudDrawPlayerMarkers(2, var_a1_2, var_a2, var_a3);
        if ((gameGetCurrentState()->unk0 != 0U) && (gameGetCurrentState()->unk0 != 9U) && (gameGetCurrentState()->unk0 != 7U)) {
            if (sp77 != 0) {
                temp_t5 = D_8037A174;
                (*(s32 *)((u8 *)(temp_t5) + 8)) = 0xBA000E02;
                (*(void **)((u8 *)(temp_t5) + 0xC)) = (void *)0x8000;
                (*(s32 *)((u8 *)(temp_t5) + 0x10)) = 0xB900031D;
                temp_t5->words.w0 = 0xFC119623;
                temp_t5->words.w1 = 0xFF2FFFFF;
                (*(s32 *)((u8 *)(temp_t5) + 0x14)) = 0x504240;
                (*(s32 *)((u8 *)(temp_t5) + 0x18)) = 0xFD500000;
                D_8037A174 = temp_t5 + 5;
                (*(s32 *)((u8 *)(temp_t5) + 0x20)) = 0xF5500000;
                D_8037A174 = temp_t5 + 7;
                (*(s32 *)((u8 *)(temp_t5) + 0x30)) = 0xF3000000;
                D_8037A174 = temp_t5 + 9;
                (*(s32 *)((u8 *)(temp_t5) + 0x44)) = 0x200;
                D_8037A174 = temp_t5 + 10;
                (*(s32 *)((u8 *)(temp_t5) + 0x48)) = 0xF2000000;
                D_8037A174 = temp_t5 + 11;
                (*(s32 *)((u8 *)(temp_t5) + 0x24)) = 0x07000200;
                (*(s32 *)((u8 *)(temp_t5) + 0x28)) = 0xE6000000;
                (*(s32 *)((u8 *)(temp_t5) + 0x2C)) = 0;
                (*(s32 *)((u8 *)(temp_t5) + 0x34)) = 0x073FF200;
                (*(s32 *)((u8 *)(temp_t5) + 0x38)) = 0xE7000000;
                (*(s32 *)((u8 *)(temp_t5) + 0x3C)) = 0;
                (*(s32 *)((u8 *)(temp_t5) + 0x40)) = 0xF5400800;
                (*(s32 *)((u8 *)(temp_t5) + 0x4C)) = 0xFC0FC;
                (*(void **)((u8 *)(temp_t5) + 0x1C)) = (void *) (D_8037ADCC + (&D_8037ADCC - 0x34));
                (*(s32 *)((u8 *)(temp_t5) + 0x50)) = 0xFD100000;
                (*(s32 *)((u8 *)(temp_t5) + 0x78)) = 0xE7000000;
                D_8037A174 = temp_t5 + 12;
                (*(s32 *)((u8 *)(temp_t5) + 0x58)) = 0xE8000000;
                D_8037A174 = temp_t5 + 13;
                (*(s32 *)((u8 *)(temp_t5) + 0x64)) = 0x07000000;
                D_8037A174 = temp_t5 + 15;
                (*(s32 *)((u8 *)(temp_t5) + 0x70)) = 0xF0000000;
                D_8037A174 = temp_t5 + 16;
                (*(s32 *)((u8 *)(temp_t5) + 0x5C)) = 0;
                (*(s32 *)((u8 *)(temp_t5) + 0x60)) = 0xF5000100;
                (*(s32 *)((u8 *)(temp_t5) + 0x68)) = 0xE6000000;
                (*(s32 *)((u8 *)(temp_t5) + 0x6C)) = 0;
                (*(s32 *)((u8 *)(temp_t5) + 0x74)) = 0x0703C000;
                (*(s32 *)((u8 *)(temp_t5) + 0x7C)) = 0;
                D_8037A174 = temp_t5 + 17;
                (*(s32 *)((u8 *)(temp_t5) + 0x80)) = 0xFA000101;
                (*(void **)((u8 *)(temp_t5) + 0x54)) = (void *) (D_8037ADCC + (&D_8037ADCC - 0x54));
                (*(s32 *)((u8 *)(temp_t5) + 0x84)) = (s32) ((D_auto_8037A130->value1BC << 0x18) | (D_auto_8037A130->value1BD << 0x10) | (D_auto_8037A130->value1BE << 8) | D_auto_8037A170);
                if ((*(s32 *)((u8 *)(&D_auto_8037A150) + 0)) != 0) {
                    D_8037A174 = temp_t5 + 19;
                    (*(s32 *)((u8 *)(temp_t5) + 0x90)) = 0xB4000000;
                    D_8037A174 = temp_t5 + 20;
                    (*(s32 *)((u8 *)(temp_t5) + 0x88)) = 0xE44A4088;
                    (*(s32 *)((u8 *)(temp_t5) + 0x8C)) = 0x3DC044;
                    (*(s32 *)((u8 *)(temp_t5) + 0x94)) = 0;
                    (*(s32 *)((u8 *)(temp_t5) + 0x98)) = 0xB3000000;
                    (*(s32 *)((u8 *)(temp_t5) + 0x9C)) = 0x04000400;
                }
                temp_a2 = D_8037A174;
                D_8037A174 = temp_a2 + 1;
                temp_a2->words.w0 = 0xFA000101;
                temp_a2->words.w1 = (D_auto_8037A134->value1BC << 0x18) | (D_auto_8037A134->value1BD << 0x10) | (D_auto_8037A134->value1BE << 8) | D_auto_8037A170;
                if (D_auto_8037A154 != 0) {
                    D_8037A174 = temp_a2 + 3;
                    (*(s32 *)((u8 *)(temp_a2) + 0x10)) = 0xB4000000;
                    D_8037A174 = temp_a2 + 4;
                    (*(s32 *)((u8 *)(temp_a2) + 8)) = 0xE44A4240;
                    (*(s32 *)((u8 *)(temp_a2) + 0xC)) = 0x3DC1FC;
                    (*(s32 *)((u8 *)(temp_a2) + 0x14)) = 0;
                    (*(s32 *)((u8 *)(temp_a2) + 0x18)) = 0xB3000000;
                    (*(s32 *)((u8 *)(temp_a2) + 0x1C)) = 0x04000400;
                }
            }
            gfxSetTextRenderState((Unknown800AB128 **) &D_8037A174);
            tableSelectIndex(0);
            textSetColor(0xAA, 0xAA, 0xAA, 0xFF);
            if ((*(s32 *)((u8 *)(&D_auto_8037A150) + 0)) != 0) {
                textSetPosition(0x10B, 0x16);
                temp_s0 = (s16) D_auto_8037A130->roundKills;
                if (gameStateModeIs3To6() != 0) {
                    var_v0 = temp_s0;
                } else {
                    var_v0 = D_auto_8037A130->count + temp_s0;
                }
                textDrawNumberReversed(&D_8037A174, var_v0);
            }
            if (D_auto_8037A154 != 0) {
                textSetPosition(0x10B, 0x84);
                temp_s0_2 = (s16) D_auto_8037A134->roundKills;
                if (gameStateModeIs3To6() != 0) {
                    var_v0_2 = temp_s0_2;
                } else {
                    var_v0_2 = D_auto_8037A134->count + temp_s0_2;
                }
                textDrawNumberReversed(&D_8037A174, var_v0_2);
            }
        }
        temp_v0_6 = D_8037A174;
        temp_v0_6->words.w0 = 0xFD500000;
        (*(s32 *)((u8 *)(temp_v0_6) + 8)) = 0xF5500000;
        (*(void **)((u8 *)(temp_v0_6) + 0xC)) = (void *)0x07000200;
        (*(s32 *)((u8 *)(temp_v0_6) + 0x18)) = 0xF3000000;
        (*(s32 *)((u8 *)(temp_v0_6) + 0x2C)) = 0x200;
        (*(s32 *)((u8 *)(temp_v0_6) + 0x30)) = 0xF2000000;
        (*(s32 *)((u8 *)(temp_v0_6) + 0x38)) = 0xFD100000;
        (*(s32 *)((u8 *)(temp_v0_6) + 0x10)) = 0xE6000000;
        (*(s32 *)((u8 *)(temp_v0_6) + 0x14)) = 0;
        (*(s32 *)((u8 *)(temp_v0_6) + 0x1C)) = 0x073FF200;
        (*(s32 *)((u8 *)(temp_v0_6) + 0x20)) = 0xE7000000;
        (*(s32 *)((u8 *)(temp_v0_6) + 0x24)) = 0;
        (*(s32 *)((u8 *)(temp_v0_6) + 0x28)) = 0xF5400800;
        (*(s32 *)((u8 *)(temp_v0_6) + 0x34)) = 0xFC0FC;
        temp_v0_6->words.w1 = (u32) (D_auto_8037AD88 + (&D_auto_8037AD88 + 0x10));
        D_8037A174 = temp_v0_6 + 10;
        (*(s32 *)((u8 *)(temp_v0_6) + 0x40)) = 0xE8000000;
        (*(s32 *)((u8 *)(temp_v0_6) + 0x4C)) = 0x07000000;
        (*(s32 *)((u8 *)(temp_v0_6) + 0x44)) = 0;
        (*(s32 *)((u8 *)(temp_v0_6) + 0x48)) = 0xF5000100;
        (*(void **)((u8 *)(temp_v0_6) + 0x3C)) = (void *) (D_auto_8037AD88 + (&D_auto_8037AD88 - 0x10));
        D_8037A174 = temp_v0_6 + 11;
        (*(s32 *)((u8 *)(temp_v0_6) + 0x50)) = 0xE6000000;
        (*(s32 *)((u8 *)(temp_v0_6) + 0x54)) = 0;
        (*(s32 *)((u8 *)(temp_v0_6) + 0x58)) = 0xF0000000;
        (*(s32 *)((u8 *)(temp_v0_6) + 0x5C)) = 0x0703C000;
        (*(s32 *)((u8 *)(temp_v0_6) + 0x60)) = 0xE7000000;
        (*(s32 *)((u8 *)(temp_v0_6) + 0x64)) = 0;
        D_8037A174 = temp_v0_6 + 13;
        if ((*(s32 *)((u8 *)(&D_auto_8037A150) + 0)) != 0) {
            sp46 = (*(u16 *)((u8 *)(D_auto_8037A120) + 0x476));
            sp66 = 0x10;
            sp56 = (*(u16 *)((u8 *)(((sp46 * 2) + D_auto_8037A120)) + 0x480));
            if (sp46 != 0) {
                sp66 = 0x29;
            }
            temp_s0_3 = 0x74 - sp66;
            gfxAppendFilledRect(&D_8037A174, 0xF9, temp_s0_3, 0x30, (s32) sp66, 0x32, 0x32, 0x32, 0xD2);
            temp_v0_7 = D_8037A174;
            D_8037A174 = temp_v0_7 + 2;
            (*(s32 *)((u8 *)(temp_v0_7) + 0xC)) = 0x8000;
            D_8037A174 = temp_v0_7 + 6;
            (*(s32 *)((u8 *)(temp_v0_7) + 0x28)) = 0xB4000000;
            D_8037A174 = temp_v0_7 + 7;
            temp_v0_7->words.w0 = 0xFC119623;
            temp_v0_7->words.w1 = 0xFF2FFFFF;
            (*(s32 *)((u8 *)(temp_v0_7) + 8)) = 0xBA000E02;
            (*(s32 *)((u8 *)(temp_v0_7) + 0x10)) = 0xB900031D;
            (*(s32 *)((u8 *)(temp_v0_7) + 0x14)) = 0x504240;
            (*(s32 *)((u8 *)(temp_v0_7) + 0x18)) = 0xFA000101;
            (*(s32 *)((u8 *)(temp_v0_7) + 0x1C)) = (s32) (D_auto_8037A170 | ~0xFF);
            (*(s32 *)((u8 *)(temp_v0_7) + 0x20)) = 0xE44A41D0;
            (*(s32 *)((u8 *)(temp_v0_7) + 0x24)) = (s32) (((temp_s0_3 * 4) & 0xFFF) | 0x3E4000);
            (*(s32 *)((u8 *)(temp_v0_7) + 0x2C)) = 0;
            (*(s32 *)((u8 *)(temp_v0_7) + 0x30)) = 0xB3000000;
            (*(s32 *)((u8 *)(temp_v0_7) + 0x34)) = 0x04000400;
        }
        if (D_auto_8037A154 != 0) {
            sp4E = (*(u16 *)((u8 *)(D_auto_8037A124) + 0x476));
            sp6E = 0x10;
            sp5E = (*(u16 *)((u8 *)(((sp4E * 2) + D_auto_8037A124)) + 0x480));
            if (sp4E != 0) {
                sp6E = 0x29;
            }
            temp_s0_4 = 0xE0 - sp6E;
            gfxAppendFilledRect(&D_8037A174, 0xF9, temp_s0_4, 0x30, (s32) sp6E, 0x32, 0x32, 0x32, 0xD2);
            temp_v0_8 = D_8037A174;
            D_8037A174 = temp_v0_8 + 2;
            (*(s32 *)((u8 *)(temp_v0_8) + 0xC)) = 0x8000;
            D_8037A174 = temp_v0_8 + 6;
            (*(s32 *)((u8 *)(temp_v0_8) + 0x28)) = 0xB4000000;
            D_8037A174 = temp_v0_8 + 7;
            temp_v0_8->words.w0 = 0xFC119623;
            temp_v0_8->words.w1 = 0xFF2FFFFF;
            (*(s32 *)((u8 *)(temp_v0_8) + 8)) = 0xBA000E02;
            (*(s32 *)((u8 *)(temp_v0_8) + 0x10)) = 0xB900031D;
            (*(s32 *)((u8 *)(temp_v0_8) + 0x14)) = 0x504240;
            (*(s32 *)((u8 *)(temp_v0_8) + 0x18)) = 0xFA000101;
            (*(s32 *)((u8 *)(temp_v0_8) + 0x1C)) = (s32) (D_auto_8037A170 | ~0xFF);
            (*(s32 *)((u8 *)(temp_v0_8) + 0x20)) = 0xE44A4380;
            (*(s32 *)((u8 *)(temp_v0_8) + 0x24)) = (s32) (((temp_s0_4 * 4) & 0xFFF) | 0x3E4000);
            (*(s32 *)((u8 *)(temp_v0_8) + 0x2C)) = 0;
            (*(s32 *)((u8 *)(temp_v0_8) + 0x30)) = 0xB3000000;
            (*(s32 *)((u8 *)(temp_v0_8) + 0x34)) = 0x04000400;
        }
        tableSelectIndex(0);
        if (((*(s32 *)((u8 *)(&D_auto_8037A150) + 0)) != 0) & (sp46 != 0)) {
            temp_v1_7 = D_8037A174;
            temp_v1_7->words.w0 = 0xFA000101;
            (*(s32 *)((u8 *)(temp_v1_7) + 8)) = 0xFD500000;
            temp_a0_7 = (-((*(u8 *)((u8 *)(D_auto_8037A120) + 0x409)) != 0) | 0x40) & 0xFF;
            temp_v1_7->words.w1 = (temp_a0_7 << 0x18) | (temp_a0_7 << 0x10) | (temp_a0_7 << 8) | D_auto_8037A170;
            temp_a1 = (sp46 * 4) + &D_auto_8014165C;
            (*(s32 *)((u8 *)(temp_v1_7) + 0x10)) = 0xF5500000;
            (*(s32 *)((u8 *)(temp_v1_7) + 0x24)) = 0x070FF400;
            (*(s32 *)((u8 *)(temp_v1_7) + 0x20)) = 0xF3000000;
            (*(s32 *)((u8 *)(temp_v1_7) + 0x34)) = 0x200;
            (*(s32 *)((u8 *)(temp_v1_7) + 0x38)) = 0xF2000000;
            (*(s32 *)((u8 *)(temp_v1_7) + 0x14)) = 0x07000200;
            (*(s32 *)((u8 *)(temp_v1_7) + 0x40)) = 0xFD100000;
            (*(s32 *)((u8 *)(temp_v1_7) + 0x18)) = 0xE6000000;
            (*(s32 *)((u8 *)(temp_v1_7) + 0x1C)) = 0;
            (*(s32 *)((u8 *)(temp_v1_7) + 0x28)) = 0xE7000000;
            (*(s32 *)((u8 *)(temp_v1_7) + 0x2C)) = 0;
            (*(s32 *)((u8 *)(temp_v1_7) + 0x30)) = 0xF5400400;
            (*(s32 *)((u8 *)(temp_v1_7) + 0x3C)) = 0x7C07C;
            (*(void **)((u8 *)(temp_v1_7) + 0xC)) = (void *) (((s32 *)D_auto_8037AD78)[*temp_a1] + (D_auto_8037AD78 + 0x20));
            D_8037A174 = temp_v1_7 + 9;
            (*(void **)((u8 *)(temp_v1_7) + 0x44)) = (void *) (*((*temp_a1 * 4) + D_auto_8037AD78) + D_auto_8037AD78);
            D_8037A174 = temp_v1_7 + 10;
            (*(s32 *)((u8 *)(temp_v1_7) + 0x48)) = 0xE8000000;
            D_8037A174 = temp_v1_7 + 11;
            (*(s32 *)((u8 *)(temp_v1_7) + 0x54)) = 0x07000000;
            D_8037A174 = temp_v1_7 + 13;
            (*(s32 *)((u8 *)(temp_v1_7) + 0x60)) = 0xF0000000;
            D_8037A174 = temp_v1_7 + 16;
            (*(s32 *)((u8 *)(temp_v1_7) + 0x78)) = 0xB4000000;
            D_8037A174 = temp_v1_7 + 17;
            (*(s32 *)((u8 *)(temp_v1_7) + 0x4C)) = 0;
            (*(s32 *)((u8 *)(temp_v1_7) + 0x50)) = 0xF5000100;
            (*(s32 *)((u8 *)(temp_v1_7) + 0x58)) = 0xE6000000;
            (*(s32 *)((u8 *)(temp_v1_7) + 0x5C)) = 0;
            (*(s32 *)((u8 *)(temp_v1_7) + 0x64)) = 0x0703C000;
            (*(s32 *)((u8 *)(temp_v1_7) + 0x68)) = 0xE7000000;
            (*(s32 *)((u8 *)(temp_v1_7) + 0x6C)) = 0;
            (*(s32 *)((u8 *)(temp_v1_7) + 0x70)) = 0xE44401C0;
            (*(s32 *)((u8 *)(temp_v1_7) + 0x74)) = 0x3F0170;
            (*(s32 *)((u8 *)(temp_v1_7) + 0x7C)) = 0;
            (*(s32 *)((u8 *)(temp_v1_7) + 0x80)) = 0xB3000000;
            (*(s32 *)((u8 *)(temp_v1_7) + 0x84)) = 0x04000400;
            gfxSetTextRenderState((Unknown800AB128 **) &D_8037A174);
            textSetPosition(0x11C, 0x63);
            textDrawNumberReversed(&D_8037A174, sp56);
        }
        if (((*(s32 *)((u8 *)(&D_auto_8037A150) + 4)) != 0) & (sp4E != 0)) {
            temp_v1_8 = D_8037A174;
            temp_v1_8->words.w1 = 0x8000;
            temp_v1_8->words.w0 = 0xBA000E02;
            (*(s32 *)((u8 *)(temp_v1_8) + 8)) = 0xFA000101;
            (*(s32 *)((u8 *)(temp_v1_8) + 0x10)) = 0xFD500000;
            temp_a0_8 = (-((*(u8 *)((u8 *)(D_auto_8037A124) + 0x409)) != 0) | 0x40) & 0xFF;
            (*(void **)((u8 *)(temp_v1_8) + 0xC)) = (void *) ((temp_a0_8 << 0x18) | (temp_a0_8 << 0x10) | (temp_a0_8 << 8) | D_auto_8037A170);
            temp_a1_2 = (sp4E * 4) + &D_auto_8014165C;
            D_8037A174 = temp_v1_8 + 9;
            (*(s32 *)((u8 *)(temp_v1_8) + 0x18)) = 0xF5500000;
            (*(s32 *)((u8 *)(temp_v1_8) + 0x1C)) = 0x07000200;
            (*(s32 *)((u8 *)(temp_v1_8) + 0x28)) = 0xF3000000;
            (*(s32 *)((u8 *)(temp_v1_8) + 0x3C)) = 0x200;
            (*(s32 *)((u8 *)(temp_v1_8) + 0x40)) = 0xF2000000;
            (*(s32 *)((u8 *)(temp_v1_8) + 0x20)) = 0xE6000000;
            (*(s32 *)((u8 *)(temp_v1_8) + 0x24)) = 0;
            (*(s32 *)((u8 *)(temp_v1_8) + 0x2C)) = 0x070FF400;
            (*(s32 *)((u8 *)(temp_v1_8) + 0x30)) = 0xE7000000;
            (*(s32 *)((u8 *)(temp_v1_8) + 0x34)) = 0;
            (*(s32 *)((u8 *)(temp_v1_8) + 0x38)) = 0xF5400400;
            (*(s32 *)((u8 *)(temp_v1_8) + 0x44)) = 0x7C07C;
            (*(void **)((u8 *)(temp_v1_8) + 0x14)) = (void *) (((s32 *)D_auto_8037AD78)[*temp_a1_2] + (D_auto_8037AD78 + 0x20));
            D_8037A174 = temp_v1_8 + 10;
            (*(s32 *)((u8 *)(temp_v1_8) + 0x48)) = 0xFD100000;
            D_8037A174 = temp_v1_8 + 18;
            (*(s32 *)((u8 *)(temp_v1_8) + 0x50)) = 0xE8000000;
            (*(s32 *)((u8 *)(temp_v1_8) + 0x5C)) = 0x07000000;
            (*(s32 *)((u8 *)(temp_v1_8) + 0x68)) = 0xF0000000;
            (*(s32 *)((u8 *)(temp_v1_8) + 0x80)) = 0xB4000000;
            (*(s32 *)((u8 *)(temp_v1_8) + 0x54)) = 0;
            (*(s32 *)((u8 *)(temp_v1_8) + 0x58)) = 0xF5000100;
            (*(s32 *)((u8 *)(temp_v1_8) + 0x60)) = 0xE6000000;
            (*(s32 *)((u8 *)(temp_v1_8) + 0x64)) = 0;
            (*(s32 *)((u8 *)(temp_v1_8) + 0x6C)) = 0x0703C000;
            (*(s32 *)((u8 *)(temp_v1_8) + 0x70)) = 0xE7000000;
            (*(s32 *)((u8 *)(temp_v1_8) + 0x74)) = 0;
            (*(s32 *)((u8 *)(temp_v1_8) + 0x78)) = 0xE4440370;
            (*(s32 *)((u8 *)(temp_v1_8) + 0x7C)) = 0x3F0320;
            (*(s32 *)((u8 *)(temp_v1_8) + 0x84)) = 0;
            (*(s32 *)((u8 *)(temp_v1_8) + 0x88)) = 0xB3000000;
            (*(s32 *)((u8 *)(temp_v1_8) + 0x8C)) = 0x04000400;
            (*(void **)((u8 *)(temp_v1_8) + 0x4C)) = (void *) (*((*temp_a1_2 * 4) + D_auto_8037AD78) + D_auto_8037AD78);
            gfxSetTextRenderState((Unknown800AB128 **) &D_8037A174);
            textSetPosition(0x11C, 0xCF);
            textDrawNumberReversed(&D_8037A174, sp5E);
        }
        temp_t5_2 = D_8037A174;
        (*(s32 *)((u8 *)(temp_t5_2) + 8)) = 0xBA000E02;
        (*(void **)((u8 *)(temp_t5_2) + 0xC)) = (void *)0x8000;
        temp_t5_2->words.w1 = 0xFF2FFFFF;
        temp_t5_2->words.w0 = 0xFC119623;
        (*(s32 *)((u8 *)(temp_t5_2) + 0x10)) = 0xB900031D;
        (*(s32 *)((u8 *)(temp_t5_2) + 0x14)) = 0x504240;
        (*(s32 *)((u8 *)(temp_t5_2) + 0x18)) = 0xFD500000;
        D_8037A174 = temp_t5_2 + 5;
        (*(s32 *)((u8 *)(temp_t5_2) + 0x20)) = 0xF5500000;
        D_8037A174 = temp_t5_2 + 7;
        (*(s32 *)((u8 *)(temp_t5_2) + 0x30)) = 0xF3000000;
        D_8037A174 = temp_t5_2 + 9;
        (*(s32 *)((u8 *)(temp_t5_2) + 0x44)) = 0x200;
        D_8037A174 = temp_t5_2 + 10;
        (*(s32 *)((u8 *)(temp_t5_2) + 0x48)) = 0xF2000000;
        D_8037A174 = temp_t5_2 + 11;
        (*(s32 *)((u8 *)(temp_t5_2) + 0x24)) = 0x07000200;
        (*(s32 *)((u8 *)(temp_t5_2) + 0x28)) = 0xE6000000;
        (*(s32 *)((u8 *)(temp_t5_2) + 0x2C)) = 0;
        (*(s32 *)((u8 *)(temp_t5_2) + 0x34)) = 0x070FF400;
        (*(s32 *)((u8 *)(temp_t5_2) + 0x38)) = 0xE7000000;
        (*(s32 *)((u8 *)(temp_t5_2) + 0x3C)) = 0;
        (*(s32 *)((u8 *)(temp_t5_2) + 0x40)) = 0xF5400400;
        (*(s32 *)((u8 *)(temp_t5_2) + 0x4C)) = 0x7C07C;
        (*(void **)((u8 *)(temp_t5_2) + 0x1C)) = (void *) (D_auto_8037ADC0 + (&D_auto_8037ADC0 - 0x28));
        (*(s32 *)((u8 *)(temp_t5_2) + 0x50)) = 0xFD100000;
        (*(s32 *)((u8 *)(temp_t5_2) + 0x58)) = 0xE8000000;
        (*(s32 *)((u8 *)(temp_t5_2) + 0x64)) = 0x07000000;
        (*(s32 *)((u8 *)(temp_t5_2) + 0x5C)) = 0;
        (*(s32 *)((u8 *)(temp_t5_2) + 0x60)) = 0xF5000100;
        (*(s32 *)((u8 *)(temp_t5_2) + 0x68)) = 0xE6000000;
        (*(s32 *)((u8 *)(temp_t5_2) + 0x6C)) = 0;
        (*(s32 *)((u8 *)(temp_t5_2) + 0x70)) = 0xF0000000;
        (*(s32 *)((u8 *)(temp_t5_2) + 0x74)) = 0x0703C000;
        (*(s32 *)((u8 *)(temp_t5_2) + 0x78)) = 0xE7000000;
        (*(s32 *)((u8 *)(temp_t5_2) + 0x7C)) = 0;
        (*(void **)((u8 *)(temp_t5_2) + 0x54)) = (void *) (D_auto_8037ADC0 + (&D_auto_8037ADC0 - 0x48));
        D_8037A174 = temp_t5_2 + 16;
        if ((*(s32 *)((u8 *)(&D_auto_8037A150) + 0)) != 0) {
            (*(s32 *)((u8 *)(temp_t5_2) + 0x80)) = 0xFA000101;
            D_8037A174 = temp_t5_2 + 18;
            (*(s32 *)((u8 *)(temp_t5_2) + 0x94)) = 0;
            (*(s32 *)((u8 *)(temp_t5_2) + 0x9C)) = 0x04000400;
            (*(s32 *)((u8 *)(temp_t5_2) + 0x88)) = (s32) ((((0x80 - sp66) * 4) & 0xFFF) | 0xE4440000);
            (*(s32 *)((u8 *)(temp_t5_2) + 0x8C)) = (s32) ((((0x78 - sp66) * 4) & 0xFFF) | 0x3EC000);
            D_8037A174 = temp_t5_2 + 19;
            (*(s32 *)((u8 *)(temp_t5_2) + 0x90)) = 0xB4000000;
            D_8037A174 = temp_t5_2 + 20;
            temp_v1_9 = (-((*(u8 *)((u8 *)(D_auto_8037A120) + 0x408)) != 0) | 0x40) & 0xFF;
            (*(s32 *)((u8 *)(temp_t5_2) + 0x98)) = 0xB3000000;
            (*(s32 *)((u8 *)(temp_t5_2) + 0x84)) = (s32) ((temp_v1_9 << 0x18) | (temp_v1_9 << 0x10) | (temp_v1_9 << 8) | D_auto_8037A170);
        }
        if ((*(s32 *)((u8 *)(&D_auto_8037A150) + 4)) != 0) {
            temp_a1_3 = D_8037A174;
            temp_a1_3->words.w0 = 0xFA000101;
            D_8037A174 = temp_a1_3 + 2;
            (*(s32 *)((u8 *)(temp_a1_3) + 0x14)) = 0;
            (*(s32 *)((u8 *)(temp_a1_3) + 0x1C)) = 0x04000400;
            (*(s32 *)((u8 *)(temp_a1_3) + 8)) = (s32) ((((0xEC - sp6E) * 4) & 0xFFF) | 0xE4440000);
            (*(s32 *)((u8 *)(temp_a1_3) + 0xC)) = (s32) ((((0xE4 - sp6E) * 4) & 0xFFF) | 0x3EC000);
            D_8037A174 = temp_a1_3 + 3;
            (*(s32 *)((u8 *)(temp_a1_3) + 0x10)) = 0xB4000000;
            D_8037A174 = temp_a1_3 + 4;
            temp_v1_10 = (-((*(u8 *)((u8 *)(D_auto_8037A124) + 0x408)) != 0) | 0x40) & 0xFF;
            (*(s32 *)((u8 *)(temp_a1_3) + 0x18)) = 0xB3000000;
            temp_a1_3->words.w1 = (temp_v1_10 << 0x18) | (temp_v1_10 << 0x10) | (temp_v1_10 << 8) | D_auto_8037A170;
        }
        gfxSetTextRenderState((Unknown800AB128 **) &D_8037A174);
        if ((*(s32 *)((u8 *)(&D_auto_8037A150) + 0)) != 0) {
            textSetPosition(0x11E, 0x78 - sp66);
            temp_v0_9 = (*(u16 *)((u8 *)((((*(s32 *)((u8 *)(D_auto_8037A120) + 0x468)) * 2) + D_auto_8037A120)) + 0x480));
            textDrawNumberReversed(&D_8037A174, (s16) temp_v0_9);
        }
        if ((*(s32 *)((u8 *)(&D_auto_8037A150) + 4)) != 0) {
            textSetPosition(0x11E, 0xE4 - sp6E);
            temp_v0_10 = (*(u16 *)((u8 *)((((*(s32 *)((u8 *)(D_auto_8037A124) + 0x468)) * 2) + D_auto_8037A124)) + 0x480));
            textDrawNumberReversed(&D_8037A174, (s16) temp_v0_10);
        }
        if ((*(s32 *)((u8 *)(&D_auto_8037A150) + 0)) != 0) {
            hudDrawBarsPlayers12(0x7B, 0x10, (*(s32 *)((u8 *)(D_auto_8037A120) + 0x1C)), (*(s32 *)((u8 *)(D_auto_8037A120) + 0x20)));
        }
        if ((*(s32 *)((u8 *)(&D_auto_8037A150) + 4)) != 0) {
            hudDrawBarsPlayers12(0x7B, 0x7E, (*(s32 *)((u8 *)(D_auto_8037A124) + 0x1C)), (*(s32 *)((u8 *)(D_auto_8037A124) + 0x20)));
        }
        hudDrawPlayerStatsPanel(1);
    }
}


void hudDrawForPlayers3(s32 unused) {
    s32 width, x;
    u16 sp46;
    u16 sp4E;
    u16 sp56;
    u16 sp5E;
    u16 sp66;
    u16 sp6E;
    u16 sp76;
    u16 sp7E;
    u16 sp86;
    Gfx *temp_a0_5;
    Gfx *temp_a1_4;
    Gfx *temp_a1_5;
    Gfx *temp_a2;
    Gfx *temp_a2_2;
    Gfx *temp_t5;
    Gfx *temp_t5_2;
    Gfx *temp_v0_10;
    Gfx *temp_v0_11;
    Gfx *temp_v0_8;
    Gfx *temp_v0_9;
    Gfx *temp_v1;
    Gfx *temp_v1_10;
    Gfx *temp_v1_11;
    Gfx *temp_v1_2;
    Gfx *temp_v1_3;
    Gfx *temp_v1_4;
    Gfx *temp_v1_5;
    Gfx *temp_v1_8;
    Gfx *temp_v1_9;
    PlayerRecord *temp_v0;
    PlayerRecord *temp_v0_3;
    PlayerRecord *temp_v0_5;
    PlayerRecord *temp_v0_7;
    f32 temp_f20;
    s16 temp_a0;
    s16 temp_s0;
    s16 temp_s0_2;
    s16 temp_s0_3;
    s16 var_v0;
    s16 var_v0_2;
    s16 var_v0_3;
    s32 *temp_a0_3;
    s32 *temp_a0_6;
    s32 *temp_a1;
    s32 *temp_a1_2;
    s32 *temp_a1_3;
    s32 *temp_v1_6;
    s32 temp_a0_10;
    s32 temp_a0_2;
    s32 temp_a0_4;
    s32 temp_a0_7;
    s32 temp_a0_8;
    s32 temp_a0_9;
    s32 temp_s0_4;
    s32 temp_s0_5;
    s32 temp_s0_6;
    s32 temp_v1_12;
    s32 temp_v1_13;
    s32 temp_v1_14;
    s32 temp_v1_7;
    s32 var_a0;
    s32 var_a1;
    s32 var_a1_2;
    s32 var_s1;
    s32 var_s1_2;
    s32 var_s1_3;
    s32 var_s2;
    u16 temp_s1;
    u16 temp_v0_12;
    u16 temp_v0_13;
    u16 temp_v0_14;
    u16 var_t0;
    void *temp_v0_2;
    void *temp_v0_4;
    void *temp_v0_6;
    void *var_a1_3;
    void *var_s0;
    void *var_s0_2;
    void *var_s0_3;

    sp5E = 0;
    temp_v0 = playerGetRecord(0U);
    temp_a0 = temp_v0->selectedUnit;
    sp66 = 0;
    sp6E = 0;
    D_auto_8037A130 = temp_v0;
    temp_v0_2 = unitGetRecord(temp_a0);
    D_auto_8037A120 = temp_v0_2;
    var_a1 = 0;
    if (D_auto_8037A130->state == 1) {
        var_a1 = temp_v0_2 != NULL;
    }
    (*(s32 *)((u8 *)(&D_auto_8037A150) + 0)) = var_a1;
    temp_v0_3 = playerGetRecord(1U);
    D_auto_8037A134 = temp_v0_3;
    temp_v0_4 = unitGetRecord(temp_v0_3->selectedUnit);
    D_auto_8037A124 = temp_v0_4;
    var_a1_2 = 0;
    if (D_auto_8037A134->state == 1) {
        var_a1_2 = temp_v0_4 != NULL;
    }
    D_auto_8037A154 = var_a1_2;
    temp_v0_5 = playerGetRecord(2U);
    D_auto_8037A138 = temp_v0_5;
    temp_v0_6 = unitGetRecord(temp_v0_5->selectedUnit);
    D_auto_8037A128 = temp_v0_6;
    var_a0 = 0;
    if (D_auto_8037A138->state == 1) {
        var_a0 = temp_v0_6 != NULL;
    }
    sp76 = 0;
    sp46 = 0;
    sp7E = 0;
    sp4E = 0;
    sp86 = 0;
    sp56 = 0;
    D_auto_8037A158 = var_a0;
    var_s2 = 0;
    if (D_8012578C == 7) {
        hudDrawStatusThreePlayers();
        return;
    }
    temp_f20 = D_80075044;
    do {
        temp_s1 = var_s2 & 0xFFFF;
        if ((playerGetRecord(temp_s1)->state == 0) || (playerGetRecord(temp_s1)->state == 2)) {
            temp_v1 = D_8037A174;
            D_8037A174 = temp_v1 + 8;
            (*(s32 *)((u8 *)(temp_v1) + 0x3C)) = 0xC00;
            D_8037A174 = temp_v1 + 9;
            temp_v1->words.w0 = 0xE7000000;
            temp_v1->words.w1 = 0;
            (*(s32 *)((u8 *)(temp_v1) + 8)) = 0xBA001402;
            (*(s32 *)((u8 *)(temp_v1) + 0xC)) = 0;
            (*(s32 *)((u8 *)(temp_v1) + 0x10)) = 0xB900031D;
            (*(s32 *)((u8 *)(temp_v1) + 0x14)) = 0x504240;
            (*(s32 *)((u8 *)(temp_v1) + 0x18)) = 0xFCFFFFFF;
            (*(s32 *)((u8 *)(temp_v1) + 0x1C)) = 0xFFFCF279;
            (*(s32 *)((u8 *)(temp_v1) + 0x20)) = 0xBA001301;
            (*(s32 *)((u8 *)(temp_v1) + 0x24)) = 0;
            (*(s32 *)((u8 *)(temp_v1) + 0x28)) = 0xBA001001;
            (*(s32 *)((u8 *)(temp_v1) + 0x2C)) = 0;
            (*(s32 *)((u8 *)(temp_v1) + 0x30)) = 0xBA000C02;
            (*(s32 *)((u8 *)(temp_v1) + 0x34)) = 0;
            (*(s32 *)((u8 *)(temp_v1) + 0x38)) = 0xBA000903;
            (*(s32 *)((u8 *)(temp_v1) + 0x40)) = 0xBA000E02;
            (*(s32 *)((u8 *)(temp_v1) + 0x44)) = 0x8000;
            if (playerGetRecord(temp_s1)->state == 0) {
                temp_v1_2 = D_8037A174;
                temp_v1_2->words.w0 = 0xFD100000;
                (*(s32 *)((u8 *)(temp_v1_2) + 8)) = 0xE8000000;
                (*(s32 *)((u8 *)(temp_v1_2) + 0x14)) = 0x07000000;
                (*(s32 *)((u8 *)(temp_v1_2) + 0x18)) = 0xE6000000;
                (*(s32 *)((u8 *)(temp_v1_2) + 0x20)) = 0xF0000000;
                (*(s32 *)((u8 *)(temp_v1_2) + 0x24)) = 0x073FC000;
                (*(void **)((u8 *)(temp_v1_2) + 0xC)) = NULL;
                (*(s32 *)((u8 *)(temp_v1_2) + 0x10)) = 0xF5000100;
                (*(s32 *)((u8 *)(temp_v1_2) + 0x1C)) = 0;
                (*(s32 *)((u8 *)(temp_v1_2) + 0x28)) = 0xE7000000;
                (*(s32 *)((u8 *)(temp_v1_2) + 0x2C)) = 0;
                temp_v1_2->words.w1 = (u32) ((*(s32 *)((u8 *)(&D_auto_80382D9C) + 0)) + (&D_auto_80382D9C - 0x1C));
                width = 68;
                x = ((u16 *)&D_auto_80141634)[temp_s1 - 4];
                var_t0 = ((u16 *)&D_auto_80141634)[temp_s1];
                D_8037A174 = temp_v1_2 + 6;
                var_a1_3 = (*(s32 *)((u8 *)(&D_auto_80382D9C) + 0)) + &D_auto_80382F80;
            } else {
                temp_v1_3 = D_8037A174;
                temp_v1_3->words.w0 = 0xFD100000;
                (*(s32 *)((u8 *)(temp_v1_3) + 8)) = 0xE8000000;
                (*(s32 *)((u8 *)(temp_v1_3) + 0x14)) = 0x07000000;
                (*(s32 *)((u8 *)(temp_v1_3) + 0x18)) = 0xE6000000;
                (*(s32 *)((u8 *)(temp_v1_3) + 0x20)) = 0xF0000000;
                (*(s32 *)((u8 *)(temp_v1_3) + 0x24)) = 0x073FC000;
                (*(void **)((u8 *)(temp_v1_3) + 0xC)) = NULL;
                (*(s32 *)((u8 *)(temp_v1_3) + 0x10)) = 0xF5000100;
                (*(s32 *)((u8 *)(temp_v1_3) + 0x1C)) = 0;
                (*(s32 *)((u8 *)(temp_v1_3) + 0x28)) = 0xE7000000;
                (*(s32 *)((u8 *)(temp_v1_3) + 0x2C)) = 0;
                temp_v1_3->words.w1 = (u32) ((*(s32 *)((u8 *)(&D_auto_80382D9C) + 0x14)) + ((&D_auto_80382D9C + 0x14) - 0x30));
                width = 90;
                x = ((u16 *)&D_auto_80141624)[temp_s1 - 4];
                var_t0 = ((u16 *)&D_auto_80141624)[temp_s1];
                D_8037A174 = temp_v1_3 + 6;
                var_a1_3 = (*(s32 *)((u8 *)(&D_auto_80382D9C) + 0x14)) + &D_auto_80382F80;
            }
            gfxDrawTextureTileScaled(&D_8037A174, var_a1_3, 2, 1, width, 25, 32, 32, x, var_t0, width, 25, 0, 0, temp_f20, temp_f20);
            var_s2 += 1;
        } else {
            temp_v0_7 = playerGetRecord(temp_s1);
            temp_a0_2 = temp_v0_7->messageColor;
            if (temp_a0_2 != 0) {
                hudDrawCornerMessage(temp_a0_2, (u32) temp_s1, 2, (s32) temp_v0_7);
                if (temp_v0_7->messageExpireTick < D_801B4AA8) {
                    temp_v0_7->messageColor = 0;
                }
            }
            var_s2 += 1;
        }
    } while ((u32) (var_s2 & 0xFFFF) < 3U);
    hudDrawPlayerMarkers(3);
    temp_v1_4 = D_8037A174;
    (*(s32 *)((u8 *)(temp_v1_4) + 8)) = 0xBA000E02;
    (*(void **)((u8 *)(temp_v1_4) + 0xC)) = (void *)0x8000;
    temp_v1_4->words.w0 = 0xFC119623;
    temp_v1_4->words.w1 = 0xFF2FFFFF;
    (*(s32 *)((u8 *)(temp_v1_4) + 0x10)) = 0xB900031D;
    (*(s32 *)((u8 *)(temp_v1_4) + 0x14)) = 0x504240;
    (*(s32 *)((u8 *)(temp_v1_4) + 0x18)) = 0xFA000101;
    (*(s32 *)((u8 *)(temp_v1_4) + 0x1C)) = (s32) (D_auto_8037A170 | ~0xFF);
    D_8037A174 = temp_v1_4 + 4;
    if ((*(s32 *)((u8 *)(&D_auto_8037A150) + 0)) != 0) {
        var_s0 = (*(void **)((u8 *)(D_auto_8037A120) + 0x98));
        var_s1 = 0;
        if (var_s0 != NULL) {
            do {
                temp_v1_5 = D_8037A174;
                temp_a0_3 = ((playerGetRecord((u16) (*(u8 *)((u8 *)(var_s0) + 0xD)))->soundClass + 9) * 4) + D_auto_8037AD78;
                temp_v1_5->words.w0 = 0xFD500000;
                (*(s32 *)((u8 *)(temp_v1_5) + 8)) = 0xF5500000;
                (*(s32 *)((u8 *)(temp_v1_5) + 0x18)) = 0xF3000000;
                (*(s32 *)((u8 *)(temp_v1_5) + 0x2C)) = 0x200;
                (*(s32 *)((u8 *)(temp_v1_5) + 0x30)) = 0xF2000000;
                (*(s32 *)((u8 *)(temp_v1_5) + 0x38)) = 0xFD100000;
                (*(void **)((u8 *)(temp_v1_5) + 0xC)) = (void *)0x07000200;
                (*(s32 *)((u8 *)(temp_v1_5) + 0x10)) = 0xE6000000;
                (*(s32 *)((u8 *)(temp_v1_5) + 0x14)) = 0;
                (*(s32 *)((u8 *)(temp_v1_5) + 0x1C)) = 0x070FF400;
                (*(s32 *)((u8 *)(temp_v1_5) + 0x20)) = 0xE7000000;
                (*(s32 *)((u8 *)(temp_v1_5) + 0x24)) = 0;
                (*(s32 *)((u8 *)(temp_v1_5) + 0x28)) = 0xF5400400;
                (*(s32 *)((u8 *)(temp_v1_5) + 0x34)) = 0x7C07C;
                temp_v1_5->words.w1 = (u32) (*temp_a0_3 + (D_auto_8037AD78 + 0x20));
                D_8037A174 = temp_v1_5 + 10;
                (*(s32 *)((u8 *)(temp_v1_5) + 0x40)) = 0xE8000000;
                (*(s32 *)((u8 *)(temp_v1_5) + 0x44)) = 0;
                (*(s32 *)((u8 *)(temp_v1_5) + 0x48)) = 0xF5000100;
                (*(void **)((u8 *)(temp_v1_5) + 0x3C)) = (void *) (*temp_a0_3 + D_auto_8037AD78);
                (*(s32 *)((u8 *)(temp_v1_5) + 0x4C)) = 0x07000000;
                temp_a0_4 = var_s1 & 0xFF;
                (*(s32 *)((u8 *)(temp_v1_5) + 0x58)) = 0xF0000000;
                (*(s32 *)((u8 *)(temp_v1_5) + 0x68)) = (s32) (((((0x139 - temp_a0_4) * 4) & 0xFFF) << 0xC) | 0xE40000C4);
                (*(s32 *)((u8 *)(temp_v1_5) + 0x6C)) = (s32) (((((0x119 - temp_a0_4) * 4) & 0xFFF) << 0xC) | 0x44);
                (*(s32 *)((u8 *)(temp_v1_5) + 0x70)) = 0xB4000000;
                (*(s32 *)((u8 *)(temp_v1_5) + 0x50)) = 0xE6000000;
                (*(s32 *)((u8 *)(temp_v1_5) + 0x54)) = 0;
                (*(s32 *)((u8 *)(temp_v1_5) + 0x5C)) = 0x0703C000;
                (*(s32 *)((u8 *)(temp_v1_5) + 0x60)) = 0xE7000000;
                (*(s32 *)((u8 *)(temp_v1_5) + 0x64)) = 0;
                (*(s32 *)((u8 *)(temp_v1_5) + 0x74)) = 0;
                (*(s32 *)((u8 *)(temp_v1_5) + 0x78)) = 0xB3000000;
                (*(s32 *)((u8 *)(temp_v1_5) + 0x7C)) = 0x04000400;
                var_s0 = (*(void **)((u8 *)(var_s0) + 0x2C));
                D_8037A174 = temp_v1_5 + 16;
                var_s1 += 5;
            } while (var_s0 != NULL);
        }
    }
    if (D_auto_8037A154 != 0) {
        var_s0_2 = (*(void **)((u8 *)(D_auto_8037A124) + 0x98));
        var_s1_2 = 0;
        if (var_s0_2 != NULL) {
            do {
                temp_a0_5 = D_8037A174;
                temp_v1_6 = ((playerGetRecord((u16) (*(u8 *)((u8 *)(var_s0_2) + 0xD)))->soundClass + 9) * 4) + D_auto_8037AD78;
                temp_a0_5->words.w0 = 0xFD500000;
                (*(s32 *)((u8 *)(temp_a0_5) + 8)) = 0xF5500000;
                (*(s32 *)((u8 *)(temp_a0_5) + 0x18)) = 0xF3000000;
                (*(s32 *)((u8 *)(temp_a0_5) + 0x2C)) = 0x200;
                (*(s32 *)((u8 *)(temp_a0_5) + 0x30)) = 0xF2000000;
                (*(s32 *)((u8 *)(temp_a0_5) + 0x38)) = 0xFD100000;
                (*(void **)((u8 *)(temp_a0_5) + 0xC)) = (void *)0x07000200;
                (*(s32 *)((u8 *)(temp_a0_5) + 0x10)) = 0xE6000000;
                (*(s32 *)((u8 *)(temp_a0_5) + 0x14)) = 0;
                (*(s32 *)((u8 *)(temp_a0_5) + 0x1C)) = 0x070FF400;
                (*(s32 *)((u8 *)(temp_a0_5) + 0x20)) = 0xE7000000;
                (*(s32 *)((u8 *)(temp_a0_5) + 0x24)) = 0;
                (*(s32 *)((u8 *)(temp_a0_5) + 0x28)) = 0xF5400400;
                (*(s32 *)((u8 *)(temp_a0_5) + 0x34)) = 0x7C07C;
                temp_a0_5->words.w1 = (u32) (*temp_v1_6 + (D_auto_8037AD78 + 0x20));
                D_8037A174 = temp_a0_5 + 10;
                (*(s32 *)((u8 *)(temp_a0_5) + 0x40)) = 0xE8000000;
                (*(s32 *)((u8 *)(temp_a0_5) + 0x44)) = 0;
                (*(s32 *)((u8 *)(temp_a0_5) + 0x48)) = 0xF5000100;
                (*(void **)((u8 *)(temp_a0_5) + 0x3C)) = (void *) (*temp_v1_6 + D_auto_8037AD78);
                (*(s32 *)((u8 *)(temp_a0_5) + 0x4C)) = 0x07000000;
                temp_v1_7 = var_s1_2 & 0xFF;
                (*(s32 *)((u8 *)(temp_a0_5) + 0x58)) = 0xF0000000;
                (*(s32 *)((u8 *)(temp_a0_5) + 0x68)) = (s32) (((temp_v1_7 + 0x36) << 0xE) | 0xE400027C);
                (*(s32 *)((u8 *)(temp_a0_5) + 0x70)) = 0xB4000000;
                (*(s32 *)((u8 *)(temp_a0_5) + 0x50)) = 0xE6000000;
                (*(s32 *)((u8 *)(temp_a0_5) + 0x54)) = 0;
                (*(s32 *)((u8 *)(temp_a0_5) + 0x5C)) = 0x0703C000;
                (*(s32 *)((u8 *)(temp_a0_5) + 0x60)) = 0xE7000000;
                (*(s32 *)((u8 *)(temp_a0_5) + 0x64)) = 0;
                (*(s32 *)((u8 *)(temp_a0_5) + 0x6C)) = (s32) (((temp_v1_7 + 0x16) << 0xE) | 0x1FC);
                (*(s32 *)((u8 *)(temp_a0_5) + 0x74)) = 0;
                (*(s32 *)((u8 *)(temp_a0_5) + 0x78)) = 0xB3000000;
                (*(s32 *)((u8 *)(temp_a0_5) + 0x7C)) = 0x04000400;
                var_s0_2 = (*(void **)((u8 *)(var_s0_2) + 0x2C));
                D_8037A174 = temp_a0_5 + 16;
                var_s1_2 += 5;
            } while (var_s0_2 != NULL);
        }
    }
    if (D_auto_8037A158 != 0) {
        var_s0_3 = (*(void **)((u8 *)(D_auto_8037A128) + 0x98));
        var_s1_3 = 0;
        if (var_s0_3 != NULL) {
            do {
                temp_v1_8 = D_8037A174;
                temp_a0_6 = ((playerGetRecord((u16) (*(u8 *)((u8 *)(var_s0_3) + 0xD)))->soundClass + 9) * 4) + D_auto_8037AD78;
                temp_v1_8->words.w0 = 0xFD500000;
                (*(s32 *)((u8 *)(temp_v1_8) + 8)) = 0xF5500000;
                (*(s32 *)((u8 *)(temp_v1_8) + 0x18)) = 0xF3000000;
                (*(s32 *)((u8 *)(temp_v1_8) + 0x2C)) = 0x200;
                (*(s32 *)((u8 *)(temp_v1_8) + 0x30)) = 0xF2000000;
                (*(s32 *)((u8 *)(temp_v1_8) + 0x38)) = 0xFD100000;
                (*(void **)((u8 *)(temp_v1_8) + 0xC)) = (void *)0x07000200;
                (*(s32 *)((u8 *)(temp_v1_8) + 0x10)) = 0xE6000000;
                (*(s32 *)((u8 *)(temp_v1_8) + 0x14)) = 0;
                (*(s32 *)((u8 *)(temp_v1_8) + 0x1C)) = 0x070FF400;
                (*(s32 *)((u8 *)(temp_v1_8) + 0x20)) = 0xE7000000;
                (*(s32 *)((u8 *)(temp_v1_8) + 0x24)) = 0;
                (*(s32 *)((u8 *)(temp_v1_8) + 0x28)) = 0xF5400400;
                (*(s32 *)((u8 *)(temp_v1_8) + 0x34)) = 0x7C07C;
                temp_v1_8->words.w1 = (u32) (*temp_a0_6 + (D_auto_8037AD78 + 0x20));
                D_8037A174 = temp_v1_8 + 10;
                (*(s32 *)((u8 *)(temp_v1_8) + 0x40)) = 0xE8000000;
                (*(s32 *)((u8 *)(temp_v1_8) + 0x44)) = 0;
                (*(s32 *)((u8 *)(temp_v1_8) + 0x48)) = 0xF5000100;
                (*(void **)((u8 *)(temp_v1_8) + 0x3C)) = (void *) (*temp_a0_6 + D_auto_8037AD78);
                (*(s32 *)((u8 *)(temp_v1_8) + 0x4C)) = 0x07000000;
                temp_a0_7 = var_s1_3 & 0xFF;
                (*(s32 *)((u8 *)(temp_v1_8) + 0x58)) = 0xF0000000;
                (*(s32 *)((u8 *)(temp_v1_8) + 0x68)) = (s32) (((((0x139 - temp_a0_7) * 4) & 0xFFF) << 0xC) | 0xE400027C);
                (*(s32 *)((u8 *)(temp_v1_8) + 0x6C)) = (s32) (((((0x119 - temp_a0_7) * 4) & 0xFFF) << 0xC) | 0x1FC);
                (*(s32 *)((u8 *)(temp_v1_8) + 0x70)) = 0xB4000000;
                (*(s32 *)((u8 *)(temp_v1_8) + 0x50)) = 0xE6000000;
                (*(s32 *)((u8 *)(temp_v1_8) + 0x54)) = 0;
                (*(s32 *)((u8 *)(temp_v1_8) + 0x5C)) = 0x0703C000;
                (*(s32 *)((u8 *)(temp_v1_8) + 0x60)) = 0xE7000000;
                (*(s32 *)((u8 *)(temp_v1_8) + 0x64)) = 0;
                (*(s32 *)((u8 *)(temp_v1_8) + 0x74)) = 0;
                (*(s32 *)((u8 *)(temp_v1_8) + 0x78)) = 0xB3000000;
                (*(s32 *)((u8 *)(temp_v1_8) + 0x7C)) = 0x04000400;
                var_s0_3 = (*(void **)((u8 *)(var_s0_3) + 0x2C));
                D_8037A174 = temp_v1_8 + 16;
                var_s1_3 += 5;
            } while (var_s0_3 != NULL);
        }
    }
    if ((gameGetCurrentState()->unk0 != 0U) && (gameGetCurrentState()->unk0 != 9U)) {
        if (gameGetCurrentState()->unk0 != 7U) {
            temp_t5 = D_8037A174;
            (*(s32 *)((u8 *)(temp_t5) + 8)) = 0xBA000E02;
            (*(void **)((u8 *)(temp_t5) + 0xC)) = (void *)0x8000;
            (*(s32 *)((u8 *)(temp_t5) + 0x10)) = 0xB900031D;
            temp_t5->words.w0 = 0xFC119623;
            temp_t5->words.w1 = 0xFF2FFFFF;
            (*(s32 *)((u8 *)(temp_t5) + 0x14)) = 0x504240;
            (*(s32 *)((u8 *)(temp_t5) + 0x18)) = 0xFD500000;
            D_8037A174 = temp_t5 + 5;
            (*(s32 *)((u8 *)(temp_t5) + 0x20)) = 0xF5500000;
            D_8037A174 = temp_t5 + 7;
            (*(s32 *)((u8 *)(temp_t5) + 0x30)) = 0xF3000000;
            D_8037A174 = temp_t5 + 9;
            (*(s32 *)((u8 *)(temp_t5) + 0x44)) = 0x200;
            D_8037A174 = temp_t5 + 10;
            (*(s32 *)((u8 *)(temp_t5) + 0x48)) = 0xF2000000;
            D_8037A174 = temp_t5 + 11;
            (*(s32 *)((u8 *)(temp_t5) + 0x24)) = 0x07000200;
            (*(s32 *)((u8 *)(temp_t5) + 0x28)) = 0xE6000000;
            (*(s32 *)((u8 *)(temp_t5) + 0x2C)) = 0;
            (*(s32 *)((u8 *)(temp_t5) + 0x34)) = 0x070FF400;
            (*(s32 *)((u8 *)(temp_t5) + 0x38)) = 0xE7000000;
            (*(s32 *)((u8 *)(temp_t5) + 0x3C)) = 0;
            (*(s32 *)((u8 *)(temp_t5) + 0x40)) = 0xF5400400;
            (*(s32 *)((u8 *)(temp_t5) + 0x4C)) = 0x7C07C;
            (*(void **)((u8 *)(temp_t5) + 0x1C)) = (void *) (D_auto_8037ADC0 + (&D_auto_8037ADC0 - 0x28));
            (*(s32 *)((u8 *)(temp_t5) + 0x50)) = 0xFD100000;
            (*(s32 *)((u8 *)(temp_t5) + 0x78)) = 0xE7000000;
            D_8037A174 = temp_t5 + 12;
            (*(s32 *)((u8 *)(temp_t5) + 0x58)) = 0xE8000000;
            D_8037A174 = temp_t5 + 13;
            (*(s32 *)((u8 *)(temp_t5) + 0x64)) = 0x07000000;
            D_8037A174 = temp_t5 + 15;
            (*(s32 *)((u8 *)(temp_t5) + 0x70)) = 0xF0000000;
            D_8037A174 = temp_t5 + 16;
            (*(s32 *)((u8 *)(temp_t5) + 0x5C)) = 0;
            (*(s32 *)((u8 *)(temp_t5) + 0x60)) = 0xF5000100;
            (*(s32 *)((u8 *)(temp_t5) + 0x68)) = 0xE6000000;
            (*(s32 *)((u8 *)(temp_t5) + 0x6C)) = 0;
            (*(s32 *)((u8 *)(temp_t5) + 0x74)) = 0x0703C000;
            (*(s32 *)((u8 *)(temp_t5) + 0x7C)) = 0;
            D_8037A174 = temp_t5 + 17;
            (*(s32 *)((u8 *)(temp_t5) + 0x80)) = 0xFA000101;
            (*(void **)((u8 *)(temp_t5) + 0x54)) = (void *) (D_auto_8037ADC0 + (&D_auto_8037ADC0 - 0x48));
            (*(s32 *)((u8 *)(temp_t5) + 0x84)) = (s32) ((D_auto_8037A130->value1BC << 0x18) | (D_auto_8037A130->value1BD << 0x10) | (D_auto_8037A130->value1BE << 8) | D_auto_8037A170);
            if ((*(s32 *)((u8 *)(&D_auto_8037A150) + 0)) != 0) {
                D_8037A174 = temp_t5 + 19;
                (*(s32 *)((u8 *)(temp_t5) + 0x90)) = 0xB4000000;
                D_8037A174 = temp_t5 + 20;
                (*(s32 *)((u8 *)(temp_t5) + 0x88)) = 0xE45080C4;
                (*(s32 *)((u8 *)(temp_t5) + 0x8C)) = 0x488044;
                (*(s32 *)((u8 *)(temp_t5) + 0x94)) = 0;
                (*(s32 *)((u8 *)(temp_t5) + 0x98)) = 0xB3000000;
                (*(s32 *)((u8 *)(temp_t5) + 0x9C)) = 0x04000400;
            }
            temp_a2 = D_8037A174;
            D_8037A174 = temp_a2 + 1;
            temp_a2->words.w0 = 0xFA000101;
            temp_a2->words.w1 = (D_auto_8037A134->value1BC << 0x18) | (D_auto_8037A134->value1BD << 0x10) | (D_auto_8037A134->value1BE << 8) | D_auto_8037A170;
            if (D_auto_8037A154 != 0) {
                D_8037A174 = temp_a2 + 3;
                (*(s32 *)((u8 *)(temp_a2) + 0x10)) = 0xB4000000;
                D_8037A174 = temp_a2 + 4;
                (*(s32 *)((u8 *)(temp_a2) + 8)) = 0xE40D827C;
                (*(s32 *)((u8 *)(temp_a2) + 0xC)) = 0x581FC;
                (*(s32 *)((u8 *)(temp_a2) + 0x14)) = 0;
                (*(s32 *)((u8 *)(temp_a2) + 0x18)) = 0xB3000000;
                (*(s32 *)((u8 *)(temp_a2) + 0x1C)) = 0x04000400;
            }
            temp_a2_2 = D_8037A174;
            D_8037A174 = temp_a2_2 + 1;
            temp_a2_2->words.w0 = 0xFA000101;
            temp_a2_2->words.w1 = (D_auto_8037A138->value1BC << 0x18) | (D_auto_8037A138->value1BD << 0x10) | (D_auto_8037A138->value1BE << 8) | D_auto_8037A170;
            if (D_auto_8037A158 != 0) {
                D_8037A174 = temp_a2_2 + 3;
                (*(s32 *)((u8 *)(temp_a2_2) + 0x10)) = 0xB4000000;
                D_8037A174 = temp_a2_2 + 4;
                (*(s32 *)((u8 *)(temp_a2_2) + 8)) = 0xE450827C;
                (*(s32 *)((u8 *)(temp_a2_2) + 0xC)) = 0x4881FC;
                (*(s32 *)((u8 *)(temp_a2_2) + 0x14)) = 0;
                (*(s32 *)((u8 *)(temp_a2_2) + 0x18)) = 0xB3000000;
                (*(s32 *)((u8 *)(temp_a2_2) + 0x1C)) = 0x04000400;
            }
            gfxSetTextRenderState((Unknown800AB128 **) &D_8037A174);
            tableSelectIndex(1);
            textSetColor(0xAA, 0xAA, 0xAA, 0xFF);
            if ((*(s32 *)((u8 *)(&D_auto_8037A150) + 0)) != 0) {
                textSetPosition(0x118, 0x10);
                temp_s0 = (s16) D_auto_8037A130->roundKills;
                if (gameStateModeIs3To6() != 0) {
                    var_v0 = temp_s0;
                } else {
                    var_v0 = D_auto_8037A130->count + temp_s0;
                }
                textDrawNumberReversed(&D_8037A174, var_v0);
            }
            if (D_auto_8037A154 != 0) {
                textSetPosition(0x20, 0x7E);
                temp_s0_2 = (s16) D_auto_8037A134->roundKills;
                if (gameStateModeIs3To6() != 0) {
                    var_v0_2 = temp_s0_2;
                } else {
                    var_v0_2 = D_auto_8037A134->count + temp_s0_2;
                }
                textDrawNumberReversed(&D_8037A174, var_v0_2);
            }
            if (D_auto_8037A158 != 0) {
                textSetPosition(0x118, 0x7E);
                temp_s0_3 = (s16) D_auto_8037A138->roundKills;
                if (gameStateModeIs3To6() != 0) {
                    var_v0_3 = temp_s0_3;
                } else {
                    var_v0_3 = D_auto_8037A138->count + temp_s0_3;
                }
                textDrawNumberReversed(&D_8037A174, var_v0_3);
            }
        }
    }
    temp_v0_8 = D_8037A174;
    temp_v0_8->words.w0 = 0xFD500000;
    (*(s32 *)((u8 *)(temp_v0_8) + 8)) = 0xF5500000;
    (*(void **)((u8 *)(temp_v0_8) + 0xC)) = (void *)0x07000200;
    (*(s32 *)((u8 *)(temp_v0_8) + 0x18)) = 0xF3000000;
    (*(s32 *)((u8 *)(temp_v0_8) + 0x2C)) = 0x200;
    (*(s32 *)((u8 *)(temp_v0_8) + 0x30)) = 0xF2000000;
    (*(s32 *)((u8 *)(temp_v0_8) + 0x38)) = 0xFD100000;
    (*(s32 *)((u8 *)(temp_v0_8) + 0x10)) = 0xE6000000;
    (*(s32 *)((u8 *)(temp_v0_8) + 0x14)) = 0;
    (*(s32 *)((u8 *)(temp_v0_8) + 0x1C)) = 0x071FF200;
    (*(s32 *)((u8 *)(temp_v0_8) + 0x20)) = 0xE7000000;
    (*(s32 *)((u8 *)(temp_v0_8) + 0x24)) = 0;
    (*(s32 *)((u8 *)(temp_v0_8) + 0x28)) = 0xF5400800;
    (*(s32 *)((u8 *)(temp_v0_8) + 0x34)) = 0xFC07C;
    temp_v0_8->words.w1 = (u32) (D_auto_8037ADBC + (&D_auto_8037ADBC - 0x24));
    D_8037A174 = temp_v0_8 + 10;
    (*(s32 *)((u8 *)(temp_v0_8) + 0x40)) = 0xE8000000;
    (*(s32 *)((u8 *)(temp_v0_8) + 0x4C)) = 0x07000000;
    (*(s32 *)((u8 *)(temp_v0_8) + 0x44)) = 0;
    (*(s32 *)((u8 *)(temp_v0_8) + 0x48)) = 0xF5000100;
    (*(void **)((u8 *)(temp_v0_8) + 0x3C)) = (void *) (D_auto_8037ADBC + (&D_auto_8037ADBC - 0x44));
    D_8037A174 = temp_v0_8 + 11;
    (*(s32 *)((u8 *)(temp_v0_8) + 0x50)) = 0xE6000000;
    (*(s32 *)((u8 *)(temp_v0_8) + 0x54)) = 0;
    (*(s32 *)((u8 *)(temp_v0_8) + 0x58)) = 0xF0000000;
    (*(s32 *)((u8 *)(temp_v0_8) + 0x5C)) = 0x0703C000;
    (*(s32 *)((u8 *)(temp_v0_8) + 0x60)) = 0xE7000000;
    (*(s32 *)((u8 *)(temp_v0_8) + 0x64)) = 0;
    D_8037A174 = temp_v0_8 + 13;
    if ((*(s32 *)((u8 *)(&D_auto_8037A150) + 0)) != 0) {
        sp46 = (*(u16 *)((u8 *)(D_auto_8037A120) + 0x476));
        sp5E = 0xD;
        sp76 = (*(u16 *)((u8 *)(((sp46 * 2) + D_auto_8037A120)) + 0x480));
        if (sp46 != 0) {
            sp5E = 0x20;
        }
        temp_s0_4 = 0x74 - sp5E;
        gfxAppendFilledRect(&D_8037A174, 0x106, temp_s0_4, 0x23, (s32) sp5E, 0x32, 0x32, 0x32, 0xD2);
        temp_v0_9 = D_8037A174;
        D_8037A174 = temp_v0_9 + 2;
        (*(s32 *)((u8 *)(temp_v0_9) + 0xC)) = 0x8000;
        D_8037A174 = temp_v0_9 + 6;
        (*(s32 *)((u8 *)(temp_v0_9) + 0x28)) = 0xB4000000;
        D_8037A174 = temp_v0_9 + 7;
        temp_v0_9->words.w0 = 0xFC119623;
        temp_v0_9->words.w1 = 0xFF2FFFFF;
        (*(s32 *)((u8 *)(temp_v0_9) + 8)) = 0xBA000E02;
        (*(s32 *)((u8 *)(temp_v0_9) + 0x10)) = 0xB900031D;
        (*(s32 *)((u8 *)(temp_v0_9) + 0x14)) = 0x504240;
        (*(s32 *)((u8 *)(temp_v0_9) + 0x18)) = 0xFA000101;
        (*(s32 *)((u8 *)(temp_v0_9) + 0x1C)) = (s32) (D_auto_8037A170 | ~0xFF);
        (*(s32 *)((u8 *)(temp_v0_9) + 0x20)) = 0xE44A41D0;
        (*(s32 *)((u8 *)(temp_v0_9) + 0x24)) = (s32) (((temp_s0_4 * 4) & 0xFFF) | 0x418000);
        (*(s32 *)((u8 *)(temp_v0_9) + 0x2C)) = 0;
        (*(s32 *)((u8 *)(temp_v0_9) + 0x30)) = 0xB3000000;
        (*(s32 *)((u8 *)(temp_v0_9) + 0x34)) = 0x04000400;
    }
    if (D_auto_8037A154 != 0) {
        sp4E = (*(u16 *)((u8 *)(D_auto_8037A124) + 0x476));
        sp66 = 0xD;
        sp7E = (*(u16 *)((u8 *)(((sp4E * 2) + D_auto_8037A124)) + 0x480));
        if (sp4E != 0) {
            sp66 = 0x20;
        }
        temp_s0_5 = 0xE0 - sp66;
        gfxAppendFilledRect(&D_8037A174, 0x16, temp_s0_5, 0x23, (s32) sp66, 0x32, 0x32, 0x32, 0xD2);
        temp_v0_10 = D_8037A174;
        D_8037A174 = temp_v0_10 + 2;
        (*(s32 *)((u8 *)(temp_v0_10) + 0xC)) = 0x8000;
        D_8037A174 = temp_v0_10 + 6;
        (*(s32 *)((u8 *)(temp_v0_10) + 0x28)) = 0xB4000000;
        D_8037A174 = temp_v0_10 + 7;
        temp_v0_10->words.w0 = 0xFC119623;
        temp_v0_10->words.w1 = 0xFF2FFFFF;
        (*(s32 *)((u8 *)(temp_v0_10) + 8)) = 0xBA000E02;
        (*(s32 *)((u8 *)(temp_v0_10) + 0x10)) = 0xB900031D;
        (*(s32 *)((u8 *)(temp_v0_10) + 0x14)) = 0x504240;
        (*(s32 *)((u8 *)(temp_v0_10) + 0x18)) = 0xFA000101;
        (*(s32 *)((u8 *)(temp_v0_10) + 0x1C)) = (s32) (D_auto_8037A170 | ~0xFF);
        (*(s32 *)((u8 *)(temp_v0_10) + 0x20)) = 0xE40E4380;
        (*(s32 *)((u8 *)(temp_v0_10) + 0x24)) = (s32) (((temp_s0_5 * 4) & 0xFFF) | 0x58000);
        (*(s32 *)((u8 *)(temp_v0_10) + 0x2C)) = 0;
        (*(s32 *)((u8 *)(temp_v0_10) + 0x30)) = 0xB3000000;
        (*(s32 *)((u8 *)(temp_v0_10) + 0x34)) = 0x04000400;
    }
    if (D_auto_8037A158 != 0) {
        sp56 = (*(u16 *)((u8 *)(D_auto_8037A128) + 0x476));
        sp6E = 0xD;
        sp86 = (*(u16 *)((u8 *)(((sp56 * 2) + D_auto_8037A128)) + 0x480));
        if (sp56 != 0) {
            sp6E = 0x20;
        }
        temp_s0_6 = 0xE0 - sp6E;
        gfxAppendFilledRect(&D_8037A174, 0x106, temp_s0_6, 0x23, (s32) sp6E, 0x32, 0x32, 0x32, 0xD2);
        temp_v0_11 = D_8037A174;
        D_8037A174 = temp_v0_11 + 2;
        (*(s32 *)((u8 *)(temp_v0_11) + 0xC)) = 0x8000;
        D_8037A174 = temp_v0_11 + 6;
        (*(s32 *)((u8 *)(temp_v0_11) + 0x28)) = 0xB4000000;
        D_8037A174 = temp_v0_11 + 7;
        temp_v0_11->words.w0 = 0xFC119623;
        temp_v0_11->words.w1 = 0xFF2FFFFF;
        (*(s32 *)((u8 *)(temp_v0_11) + 8)) = 0xBA000E02;
        (*(s32 *)((u8 *)(temp_v0_11) + 0x10)) = 0xB900031D;
        (*(s32 *)((u8 *)(temp_v0_11) + 0x14)) = 0x504240;
        (*(s32 *)((u8 *)(temp_v0_11) + 0x18)) = 0xFA000101;
        (*(s32 *)((u8 *)(temp_v0_11) + 0x1C)) = (s32) (D_auto_8037A170 | ~0xFF);
        (*(s32 *)((u8 *)(temp_v0_11) + 0x20)) = 0xE44A4380;
        (*(s32 *)((u8 *)(temp_v0_11) + 0x24)) = (s32) (((temp_s0_6 * 4) & 0xFFF) | 0x418000);
        (*(s32 *)((u8 *)(temp_v0_11) + 0x2C)) = 0;
        (*(s32 *)((u8 *)(temp_v0_11) + 0x30)) = 0xB3000000;
        (*(s32 *)((u8 *)(temp_v0_11) + 0x34)) = 0x04000400;
    }
    tableSelectIndex(1);
    if (((*(s32 *)((u8 *)(&D_auto_8037A150) + 0)) != 0) & (sp46 != 0)) {
        temp_v1_9 = D_8037A174;
        temp_v1_9->words.w0 = 0xFA000101;
        (*(s32 *)((u8 *)(temp_v1_9) + 8)) = 0xFD500000;
        temp_a0_8 = (-((*(u8 *)((u8 *)(D_auto_8037A120) + 0x409)) != 0) | 0x40) & 0xFF;
        temp_v1_9->words.w1 = (temp_a0_8 << 0x18) | (temp_a0_8 << 0x10) | (temp_a0_8 << 8) | D_auto_8037A170;
        temp_a1 = (sp46 * 4) + &D_auto_801416A0;
        (*(s32 *)((u8 *)(temp_v1_9) + 0x10)) = 0xF5500000;
        (*(s32 *)((u8 *)(temp_v1_9) + 0x24)) = 0x070FF400;
        (*(s32 *)((u8 *)(temp_v1_9) + 0x20)) = 0xF3000000;
        (*(s32 *)((u8 *)(temp_v1_9) + 0x34)) = 0x200;
        (*(s32 *)((u8 *)(temp_v1_9) + 0x38)) = 0xF2000000;
        (*(s32 *)((u8 *)(temp_v1_9) + 0x14)) = 0x07000200;
        (*(s32 *)((u8 *)(temp_v1_9) + 0x40)) = 0xFD100000;
        (*(s32 *)((u8 *)(temp_v1_9) + 0x18)) = 0xE6000000;
        (*(s32 *)((u8 *)(temp_v1_9) + 0x1C)) = 0;
        (*(s32 *)((u8 *)(temp_v1_9) + 0x28)) = 0xE7000000;
        (*(s32 *)((u8 *)(temp_v1_9) + 0x2C)) = 0;
        (*(s32 *)((u8 *)(temp_v1_9) + 0x30)) = 0xF5400400;
        (*(s32 *)((u8 *)(temp_v1_9) + 0x3C)) = 0x7C07C;
        (*(void **)((u8 *)(temp_v1_9) + 0xC)) = (void *) (((s32 *)D_auto_8037AD78)[*temp_a1] + (D_auto_8037AD78 + 0x20));
        D_8037A174 = temp_v1_9 + 9;
        (*(void **)((u8 *)(temp_v1_9) + 0x44)) = (void *) (*((*temp_a1 * 4) + D_auto_8037AD78) + D_auto_8037AD78);
        D_8037A174 = temp_v1_9 + 10;
        (*(s32 *)((u8 *)(temp_v1_9) + 0x48)) = 0xE8000000;
        D_8037A174 = temp_v1_9 + 11;
        (*(s32 *)((u8 *)(temp_v1_9) + 0x54)) = 0x07000000;
        D_8037A174 = temp_v1_9 + 13;
        (*(s32 *)((u8 *)(temp_v1_9) + 0x60)) = 0xF0000000;
        D_8037A174 = temp_v1_9 + 16;
        (*(s32 *)((u8 *)(temp_v1_9) + 0x78)) = 0xB4000000;
        D_8037A174 = temp_v1_9 + 17;
        (*(s32 *)((u8 *)(temp_v1_9) + 0x4C)) = 0;
        (*(s32 *)((u8 *)(temp_v1_9) + 0x50)) = 0xF5000100;
        (*(s32 *)((u8 *)(temp_v1_9) + 0x58)) = 0xE6000000;
        (*(s32 *)((u8 *)(temp_v1_9) + 0x5C)) = 0;
        (*(s32 *)((u8 *)(temp_v1_9) + 0x64)) = 0x0703C000;
        (*(s32 *)((u8 *)(temp_v1_9) + 0x68)) = 0xE7000000;
        (*(s32 *)((u8 *)(temp_v1_9) + 0x6C)) = 0;
        (*(s32 *)((u8 *)(temp_v1_9) + 0x70)) = 0xE44581C0;
        (*(s32 *)((u8 *)(temp_v1_9) + 0x74)) = 0x42418C;
        (*(s32 *)((u8 *)(temp_v1_9) + 0x7C)) = 0;
        (*(s32 *)((u8 *)(temp_v1_9) + 0x80)) = 0xB3000000;
        (*(s32 *)((u8 *)(temp_v1_9) + 0x84)) = 0x04000400;
        gfxSetTextRenderState((Unknown800AB128 **) &D_8037A174);
        textSetPosition(0x120, 0x64);
        textDrawNumberReversed(&D_8037A174, sp76);
    }
    if (((*(s32 *)((u8 *)(&D_auto_8037A150) + 4)) != 0) & (sp4E != 0)) {
        temp_v1_10 = D_8037A174;
        temp_v1_10->words.w1 = 0x8000;
        temp_v1_10->words.w0 = 0xBA000E02;
        (*(s32 *)((u8 *)(temp_v1_10) + 8)) = 0xFA000101;
        (*(s32 *)((u8 *)(temp_v1_10) + 0x10)) = 0xFD500000;
        temp_a0_9 = (-((*(u8 *)((u8 *)(D_auto_8037A124) + 0x409)) != 0) | 0x40) & 0xFF;
        (*(void **)((u8 *)(temp_v1_10) + 0xC)) = (void *) ((temp_a0_9 << 0x18) | (temp_a0_9 << 0x10) | (temp_a0_9 << 8) | D_auto_8037A170);
        temp_a1_2 = (sp4E * 4) + &D_auto_801416A0;
        D_8037A174 = temp_v1_10 + 9;
        (*(s32 *)((u8 *)(temp_v1_10) + 0x18)) = 0xF5500000;
        (*(s32 *)((u8 *)(temp_v1_10) + 0x1C)) = 0x07000200;
        (*(s32 *)((u8 *)(temp_v1_10) + 0x28)) = 0xF3000000;
        (*(s32 *)((u8 *)(temp_v1_10) + 0x3C)) = 0x200;
        (*(s32 *)((u8 *)(temp_v1_10) + 0x40)) = 0xF2000000;
        (*(s32 *)((u8 *)(temp_v1_10) + 0x20)) = 0xE6000000;
        (*(s32 *)((u8 *)(temp_v1_10) + 0x24)) = 0;
        (*(s32 *)((u8 *)(temp_v1_10) + 0x2C)) = 0x070FF400;
        (*(s32 *)((u8 *)(temp_v1_10) + 0x30)) = 0xE7000000;
        (*(s32 *)((u8 *)(temp_v1_10) + 0x34)) = 0;
        (*(s32 *)((u8 *)(temp_v1_10) + 0x38)) = 0xF5400400;
        (*(s32 *)((u8 *)(temp_v1_10) + 0x44)) = 0x7C07C;
        (*(void **)((u8 *)(temp_v1_10) + 0x14)) = (void *) (((s32 *)D_auto_8037AD78)[*temp_a1_2] + (D_auto_8037AD78 + 0x20));
        D_8037A174 = temp_v1_10 + 10;
        (*(s32 *)((u8 *)(temp_v1_10) + 0x48)) = 0xFD100000;
        D_8037A174 = temp_v1_10 + 18;
        (*(s32 *)((u8 *)(temp_v1_10) + 0x50)) = 0xE8000000;
        (*(s32 *)((u8 *)(temp_v1_10) + 0x5C)) = 0x07000000;
        (*(s32 *)((u8 *)(temp_v1_10) + 0x68)) = 0xF0000000;
        (*(s32 *)((u8 *)(temp_v1_10) + 0x80)) = 0xB4000000;
        (*(s32 *)((u8 *)(temp_v1_10) + 0x54)) = 0;
        (*(s32 *)((u8 *)(temp_v1_10) + 0x58)) = 0xF5000100;
        (*(s32 *)((u8 *)(temp_v1_10) + 0x60)) = 0xE6000000;
        (*(s32 *)((u8 *)(temp_v1_10) + 0x64)) = 0;
        (*(s32 *)((u8 *)(temp_v1_10) + 0x6C)) = 0x0703C000;
        (*(s32 *)((u8 *)(temp_v1_10) + 0x70)) = 0xE7000000;
        (*(s32 *)((u8 *)(temp_v1_10) + 0x74)) = 0;
        (*(s32 *)((u8 *)(temp_v1_10) + 0x78)) = 0xE4098370;
        (*(s32 *)((u8 *)(temp_v1_10) + 0x7C)) = 0x6433C;
        (*(s32 *)((u8 *)(temp_v1_10) + 0x84)) = 0;
        (*(s32 *)((u8 *)(temp_v1_10) + 0x88)) = 0xB3000000;
        (*(s32 *)((u8 *)(temp_v1_10) + 0x8C)) = 0x04000400;
        (*(void **)((u8 *)(temp_v1_10) + 0x4C)) = (void *) (*((*temp_a1_2 * 4) + D_auto_8037AD78) + D_auto_8037AD78);
        gfxSetTextRenderState((Unknown800AB128 **) &D_8037A174);
        textSetPosition(0x30, 0xD0);
        textDrawNumberReversed(&D_8037A174, sp7E);
    }
    if (((*(s32 *)((u8 *)(&D_auto_8037A150) + 8)) != 0) & (sp56 != 0)) {
        temp_v1_11 = D_8037A174;
        temp_v1_11->words.w1 = 0x8000;
        temp_v1_11->words.w0 = 0xBA000E02;
        (*(s32 *)((u8 *)(temp_v1_11) + 8)) = 0xFA000101;
        (*(s32 *)((u8 *)(temp_v1_11) + 0x10)) = 0xFD500000;
        temp_a0_10 = (-((*(u8 *)((u8 *)(D_auto_8037A128) + 0x409)) != 0) | 0x40) & 0xFF;
        (*(void **)((u8 *)(temp_v1_11) + 0xC)) = (void *) ((temp_a0_10 << 0x18) | (temp_a0_10 << 0x10) | (temp_a0_10 << 8) | D_auto_8037A170);
        temp_a1_3 = (sp56 * 4) + &D_auto_801416A0;
        D_8037A174 = temp_v1_11 + 9;
        (*(s32 *)((u8 *)(temp_v1_11) + 0x18)) = 0xF5500000;
        (*(s32 *)((u8 *)(temp_v1_11) + 0x1C)) = 0x07000200;
        (*(s32 *)((u8 *)(temp_v1_11) + 0x28)) = 0xF3000000;
        (*(s32 *)((u8 *)(temp_v1_11) + 0x3C)) = 0x200;
        (*(s32 *)((u8 *)(temp_v1_11) + 0x40)) = 0xF2000000;
        (*(s32 *)((u8 *)(temp_v1_11) + 0x20)) = 0xE6000000;
        (*(s32 *)((u8 *)(temp_v1_11) + 0x24)) = 0;
        (*(s32 *)((u8 *)(temp_v1_11) + 0x2C)) = 0x070FF400;
        (*(s32 *)((u8 *)(temp_v1_11) + 0x30)) = 0xE7000000;
        (*(s32 *)((u8 *)(temp_v1_11) + 0x34)) = 0;
        (*(s32 *)((u8 *)(temp_v1_11) + 0x38)) = 0xF5400400;
        (*(s32 *)((u8 *)(temp_v1_11) + 0x44)) = 0x7C07C;
        (*(void **)((u8 *)(temp_v1_11) + 0x14)) = (void *) (((s32 *)D_auto_8037AD78)[*temp_a1_3] + (D_auto_8037AD78 + 0x20));
        D_8037A174 = temp_v1_11 + 10;
        (*(s32 *)((u8 *)(temp_v1_11) + 0x48)) = 0xFD100000;
        D_8037A174 = temp_v1_11 + 18;
        (*(s32 *)((u8 *)(temp_v1_11) + 0x50)) = 0xE8000000;
        (*(s32 *)((u8 *)(temp_v1_11) + 0x5C)) = 0x07000000;
        (*(s32 *)((u8 *)(temp_v1_11) + 0x68)) = 0xF0000000;
        (*(s32 *)((u8 *)(temp_v1_11) + 0x80)) = 0xB4000000;
        (*(s32 *)((u8 *)(temp_v1_11) + 0x54)) = 0;
        (*(s32 *)((u8 *)(temp_v1_11) + 0x58)) = 0xF5000100;
        (*(s32 *)((u8 *)(temp_v1_11) + 0x60)) = 0xE6000000;
        (*(s32 *)((u8 *)(temp_v1_11) + 0x64)) = 0;
        (*(s32 *)((u8 *)(temp_v1_11) + 0x6C)) = 0x0703C000;
        (*(s32 *)((u8 *)(temp_v1_11) + 0x70)) = 0xE7000000;
        (*(s32 *)((u8 *)(temp_v1_11) + 0x74)) = 0;
        (*(s32 *)((u8 *)(temp_v1_11) + 0x78)) = 0xE4458370;
        (*(s32 *)((u8 *)(temp_v1_11) + 0x7C)) = 0x42433C;
        (*(s32 *)((u8 *)(temp_v1_11) + 0x84)) = 0;
        (*(s32 *)((u8 *)(temp_v1_11) + 0x88)) = 0xB3000000;
        (*(s32 *)((u8 *)(temp_v1_11) + 0x8C)) = 0x04000400;
        (*(void **)((u8 *)(temp_v1_11) + 0x4C)) = (void *) (*((*temp_a1_3 * 4) + D_auto_8037AD78) + D_auto_8037AD78);
        gfxSetTextRenderState((Unknown800AB128 **) &D_8037A174);
        textSetPosition(0x120, 0xD0);
        textDrawNumberReversed(&D_8037A174, sp86);
    }
    temp_t5_2 = D_8037A174;
    (*(s32 *)((u8 *)(temp_t5_2) + 8)) = 0xBA000E02;
    (*(void **)((u8 *)(temp_t5_2) + 0xC)) = (void *)0x8000;
    temp_t5_2->words.w1 = 0xFF2FFFFF;
    temp_t5_2->words.w0 = 0xFC119623;
    (*(s32 *)((u8 *)(temp_t5_2) + 0x10)) = 0xB900031D;
    (*(s32 *)((u8 *)(temp_t5_2) + 0x14)) = 0x504240;
    (*(s32 *)((u8 *)(temp_t5_2) + 0x18)) = 0xFD500000;
    D_8037A174 = temp_t5_2 + 5;
    (*(s32 *)((u8 *)(temp_t5_2) + 0x20)) = 0xF5500000;
    D_8037A174 = temp_t5_2 + 7;
    (*(s32 *)((u8 *)(temp_t5_2) + 0x30)) = 0xF3000000;
    D_8037A174 = temp_t5_2 + 9;
    (*(s32 *)((u8 *)(temp_t5_2) + 0x44)) = 0x200;
    D_8037A174 = temp_t5_2 + 10;
    (*(s32 *)((u8 *)(temp_t5_2) + 0x48)) = 0xF2000000;
    D_8037A174 = temp_t5_2 + 11;
    (*(s32 *)((u8 *)(temp_t5_2) + 0x24)) = 0x07000200;
    (*(s32 *)((u8 *)(temp_t5_2) + 0x28)) = 0xE6000000;
    (*(s32 *)((u8 *)(temp_t5_2) + 0x2C)) = 0;
    (*(s32 *)((u8 *)(temp_t5_2) + 0x34)) = 0x070FF400;
    (*(s32 *)((u8 *)(temp_t5_2) + 0x38)) = 0xE7000000;
    (*(s32 *)((u8 *)(temp_t5_2) + 0x3C)) = 0;
    (*(s32 *)((u8 *)(temp_t5_2) + 0x40)) = 0xF5400400;
    (*(s32 *)((u8 *)(temp_t5_2) + 0x4C)) = 0x7C07C;
    (*(void **)((u8 *)(temp_t5_2) + 0x1C)) = (void *) (D_auto_8037ADB4 + (&D_auto_8037ADB4 - 0x1C));
    (*(s32 *)((u8 *)(temp_t5_2) + 0x50)) = 0xFD100000;
    (*(s32 *)((u8 *)(temp_t5_2) + 0x58)) = 0xE8000000;
    (*(s32 *)((u8 *)(temp_t5_2) + 0x64)) = 0x07000000;
    (*(s32 *)((u8 *)(temp_t5_2) + 0x5C)) = 0;
    (*(s32 *)((u8 *)(temp_t5_2) + 0x60)) = 0xF5000100;
    (*(s32 *)((u8 *)(temp_t5_2) + 0x68)) = 0xE6000000;
    (*(s32 *)((u8 *)(temp_t5_2) + 0x6C)) = 0;
    (*(s32 *)((u8 *)(temp_t5_2) + 0x70)) = 0xF0000000;
    (*(s32 *)((u8 *)(temp_t5_2) + 0x74)) = 0x0703C000;
    (*(s32 *)((u8 *)(temp_t5_2) + 0x78)) = 0xE7000000;
    (*(s32 *)((u8 *)(temp_t5_2) + 0x7C)) = 0;
    (*(void **)((u8 *)(temp_t5_2) + 0x54)) = (void *) (D_auto_8037ADB4 + (&D_auto_8037ADB4 - 0x3C));
    D_8037A174 = temp_t5_2 + 16;
    if ((*(s32 *)((u8 *)(&D_auto_8037A150) + 0)) != 0) {
        (*(s32 *)((u8 *)(temp_t5_2) + 0x80)) = 0xFA000101;
        D_8037A174 = temp_t5_2 + 18;
        (*(s32 *)((u8 *)(temp_t5_2) + 0x94)) = 0;
        (*(s32 *)((u8 *)(temp_t5_2) + 0x9C)) = 0x04000400;
        (*(s32 *)((u8 *)(temp_t5_2) + 0x88)) = (s32) ((((0x81 - sp5E) * 4) & 0xFFF) | 0xE4478000);
        (*(s32 *)((u8 *)(temp_t5_2) + 0x8C)) = (s32) ((((0x79 - sp5E) * 4) & 0xFFF) | 0x424000);
        D_8037A174 = temp_t5_2 + 19;
        (*(s32 *)((u8 *)(temp_t5_2) + 0x90)) = 0xB4000000;
        D_8037A174 = temp_t5_2 + 20;
        temp_v1_12 = (-((*(u8 *)((u8 *)(D_auto_8037A120) + 0x408)) != 0) | 0x40) & 0xFF;
        (*(s32 *)((u8 *)(temp_t5_2) + 0x98)) = 0xB3000000;
        (*(s32 *)((u8 *)(temp_t5_2) + 0x84)) = (s32) ((temp_v1_12 << 0x18) | (temp_v1_12 << 0x10) | (temp_v1_12 << 8) | D_auto_8037A170);
    }
    if ((*(s32 *)((u8 *)(&D_auto_8037A150) + 4)) != 0) {
        temp_a1_4 = D_8037A174;
        temp_a1_4->words.w0 = 0xFA000101;
        D_8037A174 = temp_a1_4 + 2;
        (*(s32 *)((u8 *)(temp_a1_4) + 0x14)) = 0;
        (*(s32 *)((u8 *)(temp_a1_4) + 0x1C)) = 0x04000400;
        (*(s32 *)((u8 *)(temp_a1_4) + 8)) = (s32) ((((0xED - sp66) * 4) & 0xFFF) | 0xE40B8000);
        (*(s32 *)((u8 *)(temp_a1_4) + 0xC)) = (s32) ((((0xE5 - sp66) * 4) & 0xFFF) | 0x64000);
        D_8037A174 = temp_a1_4 + 3;
        (*(s32 *)((u8 *)(temp_a1_4) + 0x10)) = 0xB4000000;
        D_8037A174 = temp_a1_4 + 4;
        temp_v1_13 = (-((*(u8 *)((u8 *)(D_auto_8037A124) + 0x408)) != 0) | 0x40) & 0xFF;
        (*(s32 *)((u8 *)(temp_a1_4) + 0x18)) = 0xB3000000;
        temp_a1_4->words.w1 = (temp_v1_13 << 0x18) | (temp_v1_13 << 0x10) | (temp_v1_13 << 8) | D_auto_8037A170;
    }
    if ((*(s32 *)((u8 *)(&D_auto_8037A150) + 8)) != 0) {
        temp_a1_5 = D_8037A174;
        temp_a1_5->words.w0 = 0xFA000101;
        D_8037A174 = temp_a1_5 + 2;
        (*(s32 *)((u8 *)(temp_a1_5) + 0x14)) = 0;
        (*(s32 *)((u8 *)(temp_a1_5) + 0x1C)) = 0x04000400;
        (*(s32 *)((u8 *)(temp_a1_5) + 8)) = (s32) ((((0xED - sp6E) * 4) & 0xFFF) | 0xE4478000);
        (*(s32 *)((u8 *)(temp_a1_5) + 0xC)) = (s32) ((((0xE5 - sp6E) * 4) & 0xFFF) | 0x424000);
        D_8037A174 = temp_a1_5 + 3;
        (*(s32 *)((u8 *)(temp_a1_5) + 0x10)) = 0xB4000000;
        D_8037A174 = temp_a1_5 + 4;
        temp_v1_14 = (-((*(u8 *)((u8 *)(D_auto_8037A128) + 0x408)) != 0) | 0x40) & 0xFF;
        (*(s32 *)((u8 *)(temp_a1_5) + 0x18)) = 0xB3000000;
        temp_a1_5->words.w1 = (temp_v1_14 << 0x18) | (temp_v1_14 << 0x10) | (temp_v1_14 << 8) | D_auto_8037A170;
    }
    gfxSetTextRenderState((Unknown800AB128 **) &D_8037A174);
    tableSelectIndex(1);
    if ((*(s32 *)((u8 *)(&D_auto_8037A150) + 0)) != 0) {
        textSetPosition(0x121, 0x77 - sp5E);
        temp_v0_12 = (*(u16 *)((u8 *)((((*(s32 *)((u8 *)(D_auto_8037A120) + 0x468)) * 2) + D_auto_8037A120)) + 0x480));
        textDrawNumberReversed(&D_8037A174, (s16) temp_v0_12);
    }
    if ((*(s32 *)((u8 *)(&D_auto_8037A150) + 4)) != 0) {
        textSetPosition(0x31, 0xE3 - sp66);
        temp_v0_13 = (*(u16 *)((u8 *)((((*(s32 *)((u8 *)(D_auto_8037A124) + 0x468)) * 2) + D_auto_8037A124)) + 0x480));
        textDrawNumberReversed(&D_8037A174, (s16) temp_v0_13);
    }
    if ((*(s32 *)((u8 *)(&D_auto_8037A150) + 8)) != 0) {
        textSetPosition(0x121, 0xE3 - sp6E);
        temp_v0_14 = (*(u16 *)((u8 *)((((*(s32 *)((u8 *)(D_auto_8037A128) + 0x468)) * 2) + D_auto_8037A128)) + 0x480));
        textDrawNumberReversed(&D_8037A174, (s16) temp_v0_14);
    }
    if ((*(s32 *)((u8 *)(&D_auto_8037A150) + 0)) != 0) {
        hudDrawBarsPlayers34(0x86, 0x10, (*(s32 *)((u8 *)(D_auto_8037A120) + 0x1C)), (*(s32 *)((u8 *)(D_auto_8037A120) + 0x20)));
    }
    if ((*(s32 *)((u8 *)(&D_auto_8037A150) + 4)) != 0) {
        hudDrawBarsPlayers34(0x42, 0x7E, (*(s32 *)((u8 *)(D_auto_8037A124) + 0x1C)), (*(s32 *)((u8 *)(D_auto_8037A124) + 0x20)));
    }
    if ((*(s32 *)((u8 *)(&D_auto_8037A150) + 8)) != 0) {
        hudDrawBarsPlayers34(0xCB, 0x7D, (*(s32 *)((u8 *)(D_auto_8037A128) + 0x1C)), (*(s32 *)((u8 *)(D_auto_8037A128) + 0x20)));
    }
    hudDrawPlayerStatsPanel(2);
}


void hudDrawForPlayers4(s32 unused) {
    s32 width, x;
    u16 sp46;
    u16 sp4E;
    u16 sp56;
    u16 sp5E;
    u16 sp66;
    u16 sp6E;
    u16 sp76;
    u16 sp7E;
    u16 sp86;
    u16 sp8E;
    u16 sp96;
    u16 sp9E;
    Gfx *temp_a0_4;
    Gfx *temp_a0_7;
    Gfx *temp_a1_5;
    Gfx *temp_a1_6;
    Gfx *temp_a1_7;
    Gfx *temp_a2;
    Gfx *temp_a2_2;
    Gfx *temp_a2_3;
    Gfx *temp_t5;
    Gfx *temp_t5_2;
    Gfx *temp_v0_10;
    Gfx *temp_v0_11;
    Gfx *temp_v0_12;
    Gfx *temp_v0_13;
    Gfx *temp_v0_14;
    Gfx *temp_v1;
    Gfx *temp_v1_10;
    Gfx *temp_v1_11;
    Gfx *temp_v1_12;
    Gfx *temp_v1_13;
    Gfx *temp_v1_14;
    Gfx *temp_v1_2;
    Gfx *temp_v1_3;
    Gfx *temp_v1_4;
    Gfx *temp_v1_7;
    PlayerRecord *temp_v0;
    PlayerRecord *temp_v0_3;
    PlayerRecord *temp_v0_5;
    PlayerRecord *temp_v0_7;
    PlayerRecord *temp_v0_9;
    f32 temp_f20;
    s16 temp_a0;
    s16 temp_a0_2;
    s16 temp_s0;
    s16 temp_s0_2;
    s16 temp_s0_3;
    s16 temp_s0_4;
    s16 var_v0;
    s16 var_v0_2;
    s16 var_v0_3;
    s16 var_v0_4;
    s32 *temp_a0_5;
    s32 *temp_a0_8;
    s32 *temp_a1;
    s32 *temp_a1_2;
    s32 *temp_a1_3;
    s32 *temp_a1_4;
    s32 *temp_v1_5;
    s32 *temp_v1_8;
    s32 temp_a0_10;
    s32 temp_a0_11;
    s32 temp_a0_12;
    s32 temp_a0_13;
    s32 temp_a0_3;
    s32 temp_a0_6;
    s32 temp_a0_9;
    s32 temp_s0_5;
    s32 temp_s0_6;
    s32 temp_s0_7;
    s32 temp_s0_8;
    s32 temp_v1_15;
    s32 temp_v1_16;
    s32 temp_v1_17;
    s32 temp_v1_18;
    s32 temp_v1_6;
    s32 temp_v1_9;
    s32 var_a0;
    s32 var_a1;
    s32 var_a1_2;
    s32 var_a1_3;
    s32 var_s1;
    s32 var_s1_2;
    s32 var_s1_3;
    s32 var_s1_4;
    s32 var_s2;
    u16 temp_s1;
    u16 temp_v0_15;
    u16 temp_v0_16;
    u16 temp_v0_17;
    u16 temp_v0_18;
    u16 var_t0;
    void *temp_v0_2;
    void *temp_v0_4;
    void *temp_v0_6;
    void *temp_v0_8;
    void *var_a1_4;
    void *var_s0;
    void *var_s0_2;
    void *var_s0_3;
    void *var_s0_4;

    sp66 = 0;
    sp6E = 0;
    temp_v0 = playerGetRecord(0U);
    temp_a0 = temp_v0->selectedUnit;
    sp76 = 0;
    sp7E = 0;
    D_auto_8037A130 = temp_v0;
    temp_v0_2 = unitGetRecord(temp_a0);
    D_auto_8037A120 = temp_v0_2;
    var_a1 = 0;
    if (D_auto_8037A130->state == 1) {
        var_a1 = temp_v0_2 != NULL;
    }
    (*(s32 *)((u8 *)(&D_auto_8037A150) + 0)) = var_a1;
    temp_v0_3 = playerGetRecord(1U);
    D_auto_8037A134 = temp_v0_3;
    temp_v0_4 = unitGetRecord(temp_v0_3->selectedUnit);
    D_auto_8037A124 = temp_v0_4;
    var_a1_2 = 0;
    if (D_auto_8037A134->state == 1) {
        var_a1_2 = temp_v0_4 != NULL;
    }
    D_auto_8037A154 = var_a1_2;
    temp_v0_5 = playerGetRecord(2U);
    D_auto_8037A138 = temp_v0_5;
    temp_v0_6 = unitGetRecord(temp_v0_5->selectedUnit);
    D_auto_8037A128 = temp_v0_6;
    var_a1_3 = 0;
    if (D_auto_8037A138->state == 1) {
        var_a1_3 = temp_v0_6 != NULL;
    }
    sp86 = 0;
    sp46 = 0;
    sp8E = 0;
    sp4E = 0;
    D_auto_8037A158 = var_a1_3;
    temp_v0_7 = playerGetRecord(3U);
    temp_a0_2 = temp_v0_7->selectedUnit;
    sp96 = 0;
    sp56 = 0;
    D_auto_8037A13C = temp_v0_7;
    temp_v0_8 = unitGetRecord(temp_a0_2);
    sp9E = 0;
    sp5E = 0;
    D_auto_8037A12C = temp_v0_8;
    var_a0 = 0;
    if (D_auto_8037A13C->state == 1) {
        var_a0 = temp_v0_8 != NULL;
    }
    D_auto_8037A15C = var_a0;
    var_s2 = 0;
    if (D_8012578C == 7) {
        hudDrawStatusFourPlayers();
        return;
    }
    temp_f20 = D_80075048;
    do {
        temp_s1 = var_s2 & 0xFFFF;
        if ((playerGetRecord(temp_s1)->state == 0) || (playerGetRecord(temp_s1)->state == 2)) {
            temp_v1 = D_8037A174;
            D_8037A174 = temp_v1 + 8;
            (*(s32 *)((u8 *)(temp_v1) + 0x3C)) = 0xC00;
            D_8037A174 = temp_v1 + 9;
            temp_v1->words.w0 = 0xE7000000;
            temp_v1->words.w1 = 0;
            (*(s32 *)((u8 *)(temp_v1) + 8)) = 0xBA001402;
            (*(s32 *)((u8 *)(temp_v1) + 0xC)) = 0;
            (*(s32 *)((u8 *)(temp_v1) + 0x10)) = 0xB900031D;
            (*(s32 *)((u8 *)(temp_v1) + 0x14)) = 0x504240;
            (*(s32 *)((u8 *)(temp_v1) + 0x18)) = 0xFCFFFFFF;
            (*(s32 *)((u8 *)(temp_v1) + 0x1C)) = 0xFFFCF279;
            (*(s32 *)((u8 *)(temp_v1) + 0x20)) = 0xBA001301;
            (*(s32 *)((u8 *)(temp_v1) + 0x24)) = 0;
            (*(s32 *)((u8 *)(temp_v1) + 0x28)) = 0xBA001001;
            (*(s32 *)((u8 *)(temp_v1) + 0x2C)) = 0;
            (*(s32 *)((u8 *)(temp_v1) + 0x30)) = 0xBA000C02;
            (*(s32 *)((u8 *)(temp_v1) + 0x34)) = 0;
            (*(s32 *)((u8 *)(temp_v1) + 0x38)) = 0xBA000903;
            (*(s32 *)((u8 *)(temp_v1) + 0x40)) = 0xBA000E02;
            (*(s32 *)((u8 *)(temp_v1) + 0x44)) = 0x8000;
            if (playerGetRecord(temp_s1)->state == 0) {
                temp_v1_2 = D_8037A174;
                temp_v1_2->words.w0 = 0xFD100000;
                (*(s32 *)((u8 *)(temp_v1_2) + 8)) = 0xE8000000;
                (*(s32 *)((u8 *)(temp_v1_2) + 0x14)) = 0x07000000;
                (*(s32 *)((u8 *)(temp_v1_2) + 0x18)) = 0xE6000000;
                (*(s32 *)((u8 *)(temp_v1_2) + 0x20)) = 0xF0000000;
                (*(s32 *)((u8 *)(temp_v1_2) + 0x24)) = 0x073FC000;
                (*(void **)((u8 *)(temp_v1_2) + 0xC)) = NULL;
                (*(s32 *)((u8 *)(temp_v1_2) + 0x10)) = 0xF5000100;
                (*(s32 *)((u8 *)(temp_v1_2) + 0x1C)) = 0;
                (*(s32 *)((u8 *)(temp_v1_2) + 0x28)) = 0xE7000000;
                (*(s32 *)((u8 *)(temp_v1_2) + 0x2C)) = 0;
                temp_v1_2->words.w1 = (u32) ((*(s32 *)((u8 *)(&D_auto_80382D9C) + 0)) + (&D_auto_80382D9C - 0x1C));
                width = 68;
                x = ((u16 *)&D_auto_80141654)[temp_s1 - 4];
                var_t0 = ((u16 *)&D_auto_80141654)[temp_s1];
                D_8037A174 = temp_v1_2 + 6;
                var_a1_4 = (*(s32 *)((u8 *)(&D_auto_80382D9C) + 0)) + &D_auto_80382F80;
            } else {
                temp_v1_3 = D_8037A174;
                temp_v1_3->words.w0 = 0xFD100000;
                (*(s32 *)((u8 *)(temp_v1_3) + 8)) = 0xE8000000;
                (*(s32 *)((u8 *)(temp_v1_3) + 0x14)) = 0x07000000;
                (*(s32 *)((u8 *)(temp_v1_3) + 0x18)) = 0xE6000000;
                (*(s32 *)((u8 *)(temp_v1_3) + 0x20)) = 0xF0000000;
                (*(void **)((u8 *)(temp_v1_3) + 0xC)) = NULL;
                (*(s32 *)((u8 *)(temp_v1_3) + 0x10)) = 0xF5000100;
                (*(s32 *)((u8 *)(temp_v1_3) + 0x1C)) = 0;
                (*(s32 *)((u8 *)(temp_v1_3) + 0x24)) = 0x073FC000;
                (*(s32 *)((u8 *)(temp_v1_3) + 0x28)) = 0xE7000000;
                (*(s32 *)((u8 *)(temp_v1_3) + 0x2C)) = 0;
                temp_v1_3->words.w1 = (u32) ((*(s32 *)((u8 *)(&D_auto_80382D9C) + 0x14)) + ((&D_auto_80382D9C + 0x14) - 0x30));
                width = 90;
                x = ((u16 *)&D_auto_80141644)[temp_s1 - 4];
                var_t0 = ((u16 *)&D_auto_80141644)[temp_s1];
                D_8037A174 = temp_v1_3 + 6;
                var_a1_4 = (*(s32 *)((u8 *)(&D_auto_80382D9C) + 0x14)) + &D_auto_80382F80;
            }
            gfxDrawTextureTileScaled(&D_8037A174, var_a1_4, 2, 1, width, 25, 32, 32, x, var_t0, width, 25, 0, 0, temp_f20, temp_f20);
            var_s2 += 1;
        } else {
            temp_v0_9 = playerGetRecord(temp_s1);
            temp_a0_3 = temp_v0_9->messageColor;
            if (temp_a0_3 != 0) {
                hudDrawCornerMessage(temp_a0_3, (u32) temp_s1, 3, (s32) temp_v0_9);
                if (temp_v0_9->messageExpireTick < D_801B4AA8) {
                    temp_v0_9->messageColor = 0;
                }
            }
            var_s2 += 1;
        }
    } while ((var_s2 & 0xFFFF) < 4);
    hudDrawPlayerMarkers(4);
    temp_v1_4 = D_8037A174;
    (*(s32 *)((u8 *)(temp_v1_4) + 8)) = 0xBA000E02;
    (*(void **)((u8 *)(temp_v1_4) + 0xC)) = (void *)0x8000;
    temp_v1_4->words.w0 = 0xFC119623;
    temp_v1_4->words.w1 = 0xFF2FFFFF;
    (*(s32 *)((u8 *)(temp_v1_4) + 0x10)) = 0xB900031D;
    (*(s32 *)((u8 *)(temp_v1_4) + 0x14)) = 0x504240;
    (*(s32 *)((u8 *)(temp_v1_4) + 0x18)) = 0xFA000101;
    (*(s32 *)((u8 *)(temp_v1_4) + 0x1C)) = (s32) (D_auto_8037A170 | ~0xFF);
    D_8037A174 = temp_v1_4 + 4;
    if ((*(s32 *)((u8 *)(&D_auto_8037A150) + 0)) != 0) {
        var_s0 = (*(void **)((u8 *)(D_auto_8037A120) + 0x98));
        var_s1 = 0;
        if (var_s0 != NULL) {
            do {
                temp_a0_4 = D_8037A174;
                temp_v1_5 = ((playerGetRecord((u16) (*(u8 *)((u8 *)(var_s0) + 0xD)))->soundClass + 9) * 4) + D_auto_8037AD78;
                temp_a0_4->words.w0 = 0xFD500000;
                (*(s32 *)((u8 *)(temp_a0_4) + 8)) = 0xF5500000;
                (*(s32 *)((u8 *)(temp_a0_4) + 0x18)) = 0xF3000000;
                (*(s32 *)((u8 *)(temp_a0_4) + 0x2C)) = 0x200;
                (*(s32 *)((u8 *)(temp_a0_4) + 0x30)) = 0xF2000000;
                (*(s32 *)((u8 *)(temp_a0_4) + 0x38)) = 0xFD100000;
                (*(void **)((u8 *)(temp_a0_4) + 0xC)) = (void *)0x07000200;
                (*(s32 *)((u8 *)(temp_a0_4) + 0x10)) = 0xE6000000;
                (*(s32 *)((u8 *)(temp_a0_4) + 0x14)) = 0;
                (*(s32 *)((u8 *)(temp_a0_4) + 0x1C)) = 0x070FF400;
                (*(s32 *)((u8 *)(temp_a0_4) + 0x20)) = 0xE7000000;
                (*(s32 *)((u8 *)(temp_a0_4) + 0x24)) = 0;
                (*(s32 *)((u8 *)(temp_a0_4) + 0x28)) = 0xF5400400;
                (*(s32 *)((u8 *)(temp_a0_4) + 0x34)) = 0x7C07C;
                temp_a0_4->words.w1 = (u32) (*temp_v1_5 + (D_auto_8037AD78 + 0x20));
                D_8037A174 = temp_a0_4 + 10;
                (*(s32 *)((u8 *)(temp_a0_4) + 0x40)) = 0xE8000000;
                (*(s32 *)((u8 *)(temp_a0_4) + 0x44)) = 0;
                (*(s32 *)((u8 *)(temp_a0_4) + 0x48)) = 0xF5000100;
                (*(void **)((u8 *)(temp_a0_4) + 0x3C)) = (void *) (*temp_v1_5 + D_auto_8037AD78);
                (*(s32 *)((u8 *)(temp_a0_4) + 0x4C)) = 0x07000000;
                temp_v1_6 = var_s1 & 0xFF;
                (*(s32 *)((u8 *)(temp_a0_4) + 0x58)) = 0xF0000000;
                (*(s32 *)((u8 *)(temp_a0_4) + 0x68)) = (s32) (((temp_v1_6 + 0x36) << 0xE) | 0xE40000C4);
                (*(s32 *)((u8 *)(temp_a0_4) + 0x70)) = 0xB4000000;
                (*(s32 *)((u8 *)(temp_a0_4) + 0x50)) = 0xE6000000;
                (*(s32 *)((u8 *)(temp_a0_4) + 0x54)) = 0;
                (*(s32 *)((u8 *)(temp_a0_4) + 0x5C)) = 0x0703C000;
                (*(s32 *)((u8 *)(temp_a0_4) + 0x60)) = 0xE7000000;
                (*(s32 *)((u8 *)(temp_a0_4) + 0x64)) = 0;
                (*(s32 *)((u8 *)(temp_a0_4) + 0x6C)) = (s32) (((temp_v1_6 + 0x16) << 0xE) | 0x44);
                (*(s32 *)((u8 *)(temp_a0_4) + 0x74)) = 0;
                (*(s32 *)((u8 *)(temp_a0_4) + 0x78)) = 0xB3000000;
                (*(s32 *)((u8 *)(temp_a0_4) + 0x7C)) = 0x04000400;
                var_s0 = (*(void **)((u8 *)(var_s0) + 0x2C));
                D_8037A174 = temp_a0_4 + 16;
                var_s1 += 5;
            } while (var_s0 != NULL);
        }
    }
    if (D_auto_8037A154 != 0) {
        var_s0_2 = (*(void **)((u8 *)(D_auto_8037A124) + 0x98));
        var_s1_2 = 0;
        if (var_s0_2 != NULL) {
            do {
                temp_v1_7 = D_8037A174;
                temp_a0_5 = ((playerGetRecord((u16) (*(u8 *)((u8 *)(var_s0_2) + 0xD)))->soundClass + 9) * 4) + D_auto_8037AD78;
                temp_v1_7->words.w0 = 0xFD500000;
                (*(s32 *)((u8 *)(temp_v1_7) + 8)) = 0xF5500000;
                (*(s32 *)((u8 *)(temp_v1_7) + 0x18)) = 0xF3000000;
                (*(s32 *)((u8 *)(temp_v1_7) + 0x2C)) = 0x200;
                (*(s32 *)((u8 *)(temp_v1_7) + 0x30)) = 0xF2000000;
                (*(s32 *)((u8 *)(temp_v1_7) + 0x38)) = 0xFD100000;
                (*(void **)((u8 *)(temp_v1_7) + 0xC)) = (void *)0x07000200;
                (*(s32 *)((u8 *)(temp_v1_7) + 0x10)) = 0xE6000000;
                (*(s32 *)((u8 *)(temp_v1_7) + 0x14)) = 0;
                (*(s32 *)((u8 *)(temp_v1_7) + 0x1C)) = 0x070FF400;
                (*(s32 *)((u8 *)(temp_v1_7) + 0x20)) = 0xE7000000;
                (*(s32 *)((u8 *)(temp_v1_7) + 0x24)) = 0;
                (*(s32 *)((u8 *)(temp_v1_7) + 0x28)) = 0xF5400400;
                (*(s32 *)((u8 *)(temp_v1_7) + 0x34)) = 0x7C07C;
                temp_v1_7->words.w1 = (u32) (*temp_a0_5 + (D_auto_8037AD78 + 0x20));
                D_8037A174 = temp_v1_7 + 10;
                (*(s32 *)((u8 *)(temp_v1_7) + 0x40)) = 0xE8000000;
                (*(s32 *)((u8 *)(temp_v1_7) + 0x44)) = 0;
                (*(s32 *)((u8 *)(temp_v1_7) + 0x48)) = 0xF5000100;
                (*(void **)((u8 *)(temp_v1_7) + 0x3C)) = (void *) (*temp_a0_5 + D_auto_8037AD78);
                (*(s32 *)((u8 *)(temp_v1_7) + 0x4C)) = 0x07000000;
                temp_a0_6 = var_s1_2 & 0xFF;
                (*(s32 *)((u8 *)(temp_v1_7) + 0x58)) = 0xF0000000;
                (*(s32 *)((u8 *)(temp_v1_7) + 0x68)) = (s32) (((((0x139 - temp_a0_6) * 4) & 0xFFF) << 0xC) | 0xE40000C4);
                (*(s32 *)((u8 *)(temp_v1_7) + 0x6C)) = (s32) (((((0x119 - temp_a0_6) * 4) & 0xFFF) << 0xC) | 0x44);
                (*(s32 *)((u8 *)(temp_v1_7) + 0x70)) = 0xB4000000;
                (*(s32 *)((u8 *)(temp_v1_7) + 0x50)) = 0xE6000000;
                (*(s32 *)((u8 *)(temp_v1_7) + 0x54)) = 0;
                (*(s32 *)((u8 *)(temp_v1_7) + 0x5C)) = 0x0703C000;
                (*(s32 *)((u8 *)(temp_v1_7) + 0x60)) = 0xE7000000;
                (*(s32 *)((u8 *)(temp_v1_7) + 0x64)) = 0;
                (*(s32 *)((u8 *)(temp_v1_7) + 0x74)) = 0;
                (*(s32 *)((u8 *)(temp_v1_7) + 0x78)) = 0xB3000000;
                (*(s32 *)((u8 *)(temp_v1_7) + 0x7C)) = 0x04000400;
                var_s0_2 = (*(void **)((u8 *)(var_s0_2) + 0x2C));
                D_8037A174 = temp_v1_7 + 16;
                var_s1_2 += 5;
            } while (var_s0_2 != NULL);
        }
    }
    if (D_auto_8037A158 != 0) {
        var_s0_3 = (*(void **)((u8 *)(D_auto_8037A128) + 0x98));
        var_s1_3 = 0;
        if (var_s0_3 != NULL) {
            do {
                temp_a0_7 = D_8037A174;
                temp_v1_8 = ((playerGetRecord((u16) (*(u8 *)((u8 *)(var_s0_3) + 0xD)))->soundClass + 9) * 4) + D_auto_8037AD78;
                temp_a0_7->words.w0 = 0xFD500000;
                (*(s32 *)((u8 *)(temp_a0_7) + 8)) = 0xF5500000;
                (*(s32 *)((u8 *)(temp_a0_7) + 0x18)) = 0xF3000000;
                (*(s32 *)((u8 *)(temp_a0_7) + 0x2C)) = 0x200;
                (*(s32 *)((u8 *)(temp_a0_7) + 0x30)) = 0xF2000000;
                (*(s32 *)((u8 *)(temp_a0_7) + 0x38)) = 0xFD100000;
                (*(void **)((u8 *)(temp_a0_7) + 0xC)) = (void *)0x07000200;
                (*(s32 *)((u8 *)(temp_a0_7) + 0x10)) = 0xE6000000;
                (*(s32 *)((u8 *)(temp_a0_7) + 0x14)) = 0;
                (*(s32 *)((u8 *)(temp_a0_7) + 0x1C)) = 0x070FF400;
                (*(s32 *)((u8 *)(temp_a0_7) + 0x20)) = 0xE7000000;
                (*(s32 *)((u8 *)(temp_a0_7) + 0x24)) = 0;
                (*(s32 *)((u8 *)(temp_a0_7) + 0x28)) = 0xF5400400;
                (*(s32 *)((u8 *)(temp_a0_7) + 0x34)) = 0x7C07C;
                temp_a0_7->words.w1 = (u32) (*temp_v1_8 + (D_auto_8037AD78 + 0x20));
                D_8037A174 = temp_a0_7 + 10;
                (*(s32 *)((u8 *)(temp_a0_7) + 0x40)) = 0xE8000000;
                (*(s32 *)((u8 *)(temp_a0_7) + 0x44)) = 0;
                (*(s32 *)((u8 *)(temp_a0_7) + 0x48)) = 0xF5000100;
                (*(void **)((u8 *)(temp_a0_7) + 0x3C)) = (void *) (*temp_v1_8 + D_auto_8037AD78);
                (*(s32 *)((u8 *)(temp_a0_7) + 0x4C)) = 0x07000000;
                temp_v1_9 = var_s1_3 & 0xFF;
                (*(s32 *)((u8 *)(temp_a0_7) + 0x58)) = 0xF0000000;
                (*(s32 *)((u8 *)(temp_a0_7) + 0x68)) = (s32) (((temp_v1_9 + 0x36) << 0xE) | 0xE400027C);
                (*(s32 *)((u8 *)(temp_a0_7) + 0x70)) = 0xB4000000;
                (*(s32 *)((u8 *)(temp_a0_7) + 0x50)) = 0xE6000000;
                (*(s32 *)((u8 *)(temp_a0_7) + 0x54)) = 0;
                (*(s32 *)((u8 *)(temp_a0_7) + 0x5C)) = 0x0703C000;
                (*(s32 *)((u8 *)(temp_a0_7) + 0x60)) = 0xE7000000;
                (*(s32 *)((u8 *)(temp_a0_7) + 0x64)) = 0;
                (*(s32 *)((u8 *)(temp_a0_7) + 0x6C)) = (s32) (((temp_v1_9 + 0x16) << 0xE) | 0x1FC);
                (*(s32 *)((u8 *)(temp_a0_7) + 0x74)) = 0;
                (*(s32 *)((u8 *)(temp_a0_7) + 0x78)) = 0xB3000000;
                (*(s32 *)((u8 *)(temp_a0_7) + 0x7C)) = 0x04000400;
                var_s0_3 = (*(void **)((u8 *)(var_s0_3) + 0x2C));
                D_8037A174 = temp_a0_7 + 16;
                var_s1_3 += 5;
            } while (var_s0_3 != NULL);
        }
    }
    if (D_auto_8037A15C != 0) {
        var_s0_4 = (*(void **)((u8 *)(D_auto_8037A12C) + 0x98));
        var_s1_4 = 0;
        if (var_s0_4 != NULL) {
            do {
                temp_v1_10 = D_8037A174;
                temp_a0_8 = ((playerGetRecord((u16) (*(u8 *)((u8 *)(var_s0_4) + 0xD)))->soundClass + 9) * 4) + D_auto_8037AD78;
                temp_v1_10->words.w0 = 0xFD500000;
                (*(s32 *)((u8 *)(temp_v1_10) + 8)) = 0xF5500000;
                (*(s32 *)((u8 *)(temp_v1_10) + 0x18)) = 0xF3000000;
                (*(s32 *)((u8 *)(temp_v1_10) + 0x2C)) = 0x200;
                (*(s32 *)((u8 *)(temp_v1_10) + 0x30)) = 0xF2000000;
                (*(s32 *)((u8 *)(temp_v1_10) + 0x38)) = 0xFD100000;
                (*(void **)((u8 *)(temp_v1_10) + 0xC)) = (void *)0x07000200;
                (*(s32 *)((u8 *)(temp_v1_10) + 0x10)) = 0xE6000000;
                (*(s32 *)((u8 *)(temp_v1_10) + 0x14)) = 0;
                (*(s32 *)((u8 *)(temp_v1_10) + 0x1C)) = 0x070FF400;
                (*(s32 *)((u8 *)(temp_v1_10) + 0x20)) = 0xE7000000;
                (*(s32 *)((u8 *)(temp_v1_10) + 0x24)) = 0;
                (*(s32 *)((u8 *)(temp_v1_10) + 0x28)) = 0xF5400400;
                (*(s32 *)((u8 *)(temp_v1_10) + 0x34)) = 0x7C07C;
                temp_v1_10->words.w1 = (u32) (*temp_a0_8 + (D_auto_8037AD78 + 0x20));
                D_8037A174 = temp_v1_10 + 10;
                (*(s32 *)((u8 *)(temp_v1_10) + 0x40)) = 0xE8000000;
                (*(s32 *)((u8 *)(temp_v1_10) + 0x44)) = 0;
                (*(s32 *)((u8 *)(temp_v1_10) + 0x48)) = 0xF5000100;
                (*(void **)((u8 *)(temp_v1_10) + 0x3C)) = (void *) (*temp_a0_8 + D_auto_8037AD78);
                (*(s32 *)((u8 *)(temp_v1_10) + 0x4C)) = 0x07000000;
                temp_a0_9 = var_s1_4 & 0xFF;
                (*(s32 *)((u8 *)(temp_v1_10) + 0x58)) = 0xF0000000;
                (*(s32 *)((u8 *)(temp_v1_10) + 0x68)) = (s32) (((((0x139 - temp_a0_9) * 4) & 0xFFF) << 0xC) | 0xE400027C);
                (*(s32 *)((u8 *)(temp_v1_10) + 0x6C)) = (s32) (((((0x119 - temp_a0_9) * 4) & 0xFFF) << 0xC) | 0x1FC);
                (*(s32 *)((u8 *)(temp_v1_10) + 0x70)) = 0xB4000000;
                (*(s32 *)((u8 *)(temp_v1_10) + 0x50)) = 0xE6000000;
                (*(s32 *)((u8 *)(temp_v1_10) + 0x54)) = 0;
                (*(s32 *)((u8 *)(temp_v1_10) + 0x5C)) = 0x0703C000;
                (*(s32 *)((u8 *)(temp_v1_10) + 0x60)) = 0xE7000000;
                (*(s32 *)((u8 *)(temp_v1_10) + 0x64)) = 0;
                (*(s32 *)((u8 *)(temp_v1_10) + 0x74)) = 0;
                (*(s32 *)((u8 *)(temp_v1_10) + 0x78)) = 0xB3000000;
                (*(s32 *)((u8 *)(temp_v1_10) + 0x7C)) = 0x04000400;
                var_s0_4 = (*(void **)((u8 *)(var_s0_4) + 0x2C));
                D_8037A174 = temp_v1_10 + 16;
                var_s1_4 += 5;
            } while (var_s0_4 != NULL);
        }
    }
    if ((gameGetCurrentState()->unk0 != 0U) && (gameGetCurrentState()->unk0 != 9U)) {
        if (gameGetCurrentState()->unk0 != 7U) {
            temp_t5 = D_8037A174;
            (*(s32 *)((u8 *)(temp_t5) + 8)) = 0xBA000E02;
            (*(void **)((u8 *)(temp_t5) + 0xC)) = (void *)0x8000;
            (*(s32 *)((u8 *)(temp_t5) + 0x10)) = 0xB900031D;
            temp_t5->words.w0 = 0xFC119623;
            temp_t5->words.w1 = 0xFF2FFFFF;
            (*(s32 *)((u8 *)(temp_t5) + 0x14)) = 0x504240;
            (*(s32 *)((u8 *)(temp_t5) + 0x18)) = 0xFD500000;
            D_8037A174 = temp_t5 + 5;
            (*(s32 *)((u8 *)(temp_t5) + 0x20)) = 0xF5500000;
            D_8037A174 = temp_t5 + 7;
            (*(s32 *)((u8 *)(temp_t5) + 0x30)) = 0xF3000000;
            D_8037A174 = temp_t5 + 9;
            (*(s32 *)((u8 *)(temp_t5) + 0x44)) = 0x200;
            D_8037A174 = temp_t5 + 10;
            (*(s32 *)((u8 *)(temp_t5) + 0x48)) = 0xF2000000;
            D_8037A174 = temp_t5 + 11;
            (*(s32 *)((u8 *)(temp_t5) + 0x24)) = 0x07000200;
            (*(s32 *)((u8 *)(temp_t5) + 0x28)) = 0xE6000000;
            (*(s32 *)((u8 *)(temp_t5) + 0x2C)) = 0;
            (*(s32 *)((u8 *)(temp_t5) + 0x34)) = 0x070FF400;
            (*(s32 *)((u8 *)(temp_t5) + 0x38)) = 0xE7000000;
            (*(s32 *)((u8 *)(temp_t5) + 0x3C)) = 0;
            (*(s32 *)((u8 *)(temp_t5) + 0x40)) = 0xF5400400;
            (*(s32 *)((u8 *)(temp_t5) + 0x4C)) = 0x7C07C;
            (*(void **)((u8 *)(temp_t5) + 0x1C)) = (void *) (D_auto_8037ADC0 + (&D_auto_8037ADC0 - 0x28));
            (*(s32 *)((u8 *)(temp_t5) + 0x50)) = 0xFD100000;
            (*(s32 *)((u8 *)(temp_t5) + 0x78)) = 0xE7000000;
            D_8037A174 = temp_t5 + 12;
            (*(s32 *)((u8 *)(temp_t5) + 0x58)) = 0xE8000000;
            D_8037A174 = temp_t5 + 13;
            (*(s32 *)((u8 *)(temp_t5) + 0x64)) = 0x07000000;
            D_8037A174 = temp_t5 + 15;
            (*(s32 *)((u8 *)(temp_t5) + 0x70)) = 0xF0000000;
            D_8037A174 = temp_t5 + 16;
            (*(s32 *)((u8 *)(temp_t5) + 0x5C)) = 0;
            (*(s32 *)((u8 *)(temp_t5) + 0x60)) = 0xF5000100;
            (*(s32 *)((u8 *)(temp_t5) + 0x68)) = 0xE6000000;
            (*(s32 *)((u8 *)(temp_t5) + 0x6C)) = 0;
            (*(s32 *)((u8 *)(temp_t5) + 0x74)) = 0x0703C000;
            (*(s32 *)((u8 *)(temp_t5) + 0x7C)) = 0;
            D_8037A174 = temp_t5 + 17;
            (*(s32 *)((u8 *)(temp_t5) + 0x80)) = 0xFA000101;
            (*(void **)((u8 *)(temp_t5) + 0x54)) = (void *) (D_auto_8037ADC0 + (&D_auto_8037ADC0 - 0x48));
            (*(s32 *)((u8 *)(temp_t5) + 0x84)) = (s32) ((D_auto_8037A130->value1BC << 0x18) | (D_auto_8037A130->value1BD << 0x10) | (D_auto_8037A130->value1BE << 8) | D_auto_8037A170);
            if ((*(s32 *)((u8 *)(&D_auto_8037A150) + 0)) != 0) {
                D_8037A174 = temp_t5 + 19;
                (*(s32 *)((u8 *)(temp_t5) + 0x90)) = 0xB4000000;
                D_8037A174 = temp_t5 + 20;
                (*(s32 *)((u8 *)(temp_t5) + 0x88)) = 0xE40D80C4;
                (*(s32 *)((u8 *)(temp_t5) + 0x8C)) = 0x58044;
                (*(s32 *)((u8 *)(temp_t5) + 0x94)) = 0;
                (*(s32 *)((u8 *)(temp_t5) + 0x98)) = 0xB3000000;
                (*(s32 *)((u8 *)(temp_t5) + 0x9C)) = 0x04000400;
            }
            temp_a2 = D_8037A174;
            D_8037A174 = temp_a2 + 1;
            temp_a2->words.w0 = 0xFA000101;
            temp_a2->words.w1 = (D_auto_8037A134->value1BC << 0x18) | (D_auto_8037A134->value1BD << 0x10) | (D_auto_8037A134->value1BE << 8) | D_auto_8037A170;
            if (D_auto_8037A154 != 0) {
                D_8037A174 = temp_a2 + 3;
                (*(s32 *)((u8 *)(temp_a2) + 0x10)) = 0xB4000000;
                D_8037A174 = temp_a2 + 4;
                (*(s32 *)((u8 *)(temp_a2) + 8)) = 0xE45080C4;
                (*(s32 *)((u8 *)(temp_a2) + 0xC)) = 0x488044;
                (*(s32 *)((u8 *)(temp_a2) + 0x14)) = 0;
                (*(s32 *)((u8 *)(temp_a2) + 0x18)) = 0xB3000000;
                (*(s32 *)((u8 *)(temp_a2) + 0x1C)) = 0x04000400;
            }
            temp_a2_2 = D_8037A174;
            D_8037A174 = temp_a2_2 + 1;
            temp_a2_2->words.w0 = 0xFA000101;
            temp_a2_2->words.w1 = (D_auto_8037A138->value1BC << 0x18) | (D_auto_8037A138->value1BD << 0x10) | (D_auto_8037A138->value1BE << 8) | D_auto_8037A170;
            if (D_auto_8037A158 != 0) {
                D_8037A174 = temp_a2_2 + 3;
                (*(s32 *)((u8 *)(temp_a2_2) + 0x10)) = 0xB4000000;
                D_8037A174 = temp_a2_2 + 4;
                (*(s32 *)((u8 *)(temp_a2_2) + 8)) = 0xE40D827C;
                (*(s32 *)((u8 *)(temp_a2_2) + 0xC)) = 0x581FC;
                (*(s32 *)((u8 *)(temp_a2_2) + 0x14)) = 0;
                (*(s32 *)((u8 *)(temp_a2_2) + 0x18)) = 0xB3000000;
                (*(s32 *)((u8 *)(temp_a2_2) + 0x1C)) = 0x04000400;
            }
            temp_a2_3 = D_8037A174;
            D_8037A174 = temp_a2_3 + 1;
            temp_a2_3->words.w0 = 0xFA000101;
            temp_a2_3->words.w1 = (D_auto_8037A13C->value1BC << 0x18) | (D_auto_8037A13C->value1BD << 0x10) | (D_auto_8037A13C->value1BE << 8) | D_auto_8037A170;
            if (D_auto_8037A15C != 0) {
                D_8037A174 = temp_a2_3 + 3;
                (*(s32 *)((u8 *)(temp_a2_3) + 0x10)) = 0xB4000000;
                D_8037A174 = temp_a2_3 + 4;
                (*(s32 *)((u8 *)(temp_a2_3) + 8)) = 0xE450827C;
                (*(s32 *)((u8 *)(temp_a2_3) + 0xC)) = 0x4881FC;
                (*(s32 *)((u8 *)(temp_a2_3) + 0x14)) = 0;
                (*(s32 *)((u8 *)(temp_a2_3) + 0x18)) = 0xB3000000;
                (*(s32 *)((u8 *)(temp_a2_3) + 0x1C)) = 0x04000400;
            }
            gfxSetTextRenderState((Unknown800AB128 **) &D_8037A174);
            tableSelectIndex(1);
            textSetColor(0xAA, 0xAA, 0xAA, 0xFF);
            if ((*(s32 *)((u8 *)(&D_auto_8037A150) + 0)) != 0) {
                textSetPosition(0x20, 0x10);
                temp_s0 = (s16) D_auto_8037A130->roundKills;
                if (gameStateModeIs3To6() != 0) {
                    var_v0 = temp_s0;
                } else {
                    var_v0 = D_auto_8037A130->count + temp_s0;
                }
                textDrawNumberReversed(&D_8037A174, var_v0);
            }
            if (D_auto_8037A154 != 0) {
                textSetPosition(0x118, 0x10);
                temp_s0_2 = (s16) D_auto_8037A134->roundKills;
                if (gameStateModeIs3To6() != 0) {
                    var_v0_2 = temp_s0_2;
                } else {
                    var_v0_2 = D_auto_8037A134->count + temp_s0_2;
                }
                textDrawNumberReversed(&D_8037A174, var_v0_2);
            }
            if (D_auto_8037A158 != 0) {
                textSetPosition(0x20, 0x7E);
                temp_s0_3 = (s16) D_auto_8037A138->roundKills;
                if (gameStateModeIs3To6() != 0) {
                    var_v0_3 = temp_s0_3;
                } else {
                    var_v0_3 = D_auto_8037A138->count + temp_s0_3;
                }
                textDrawNumberReversed(&D_8037A174, var_v0_3);
            }
            if (D_auto_8037A15C != 0) {
                textSetPosition(0x118, 0x7E);
                temp_s0_4 = (s16) D_auto_8037A13C->roundKills;
                if (gameStateModeIs3To6() != 0) {
                    var_v0_4 = temp_s0_4;
                } else {
                    var_v0_4 = D_auto_8037A13C->count + temp_s0_4;
                }
                textDrawNumberReversed(&D_8037A174, var_v0_4);
            }
        }
    }
    temp_v0_10 = D_8037A174;
    temp_v0_10->words.w0 = 0xFD500000;
    (*(s32 *)((u8 *)(temp_v0_10) + 8)) = 0xF5500000;
    (*(void **)((u8 *)(temp_v0_10) + 0xC)) = (void *)0x07000200;
    (*(s32 *)((u8 *)(temp_v0_10) + 0x18)) = 0xF3000000;
    (*(s32 *)((u8 *)(temp_v0_10) + 0x2C)) = 0x200;
    (*(s32 *)((u8 *)(temp_v0_10) + 0x30)) = 0xF2000000;
    (*(s32 *)((u8 *)(temp_v0_10) + 0x38)) = 0xFD100000;
    (*(s32 *)((u8 *)(temp_v0_10) + 0x10)) = 0xE6000000;
    (*(s32 *)((u8 *)(temp_v0_10) + 0x14)) = 0;
    (*(s32 *)((u8 *)(temp_v0_10) + 0x1C)) = 0x071FF200;
    (*(s32 *)((u8 *)(temp_v0_10) + 0x20)) = 0xE7000000;
    (*(s32 *)((u8 *)(temp_v0_10) + 0x24)) = 0;
    (*(s32 *)((u8 *)(temp_v0_10) + 0x28)) = 0xF5400800;
    (*(s32 *)((u8 *)(temp_v0_10) + 0x34)) = 0xFC07C;
    temp_v0_10->words.w1 = (u32) (D_auto_8037ADBC + (&D_auto_8037ADBC - 0x24));
    D_8037A174 = temp_v0_10 + 10;
    (*(s32 *)((u8 *)(temp_v0_10) + 0x40)) = 0xE8000000;
    (*(s32 *)((u8 *)(temp_v0_10) + 0x4C)) = 0x07000000;
    (*(s32 *)((u8 *)(temp_v0_10) + 0x44)) = 0;
    (*(s32 *)((u8 *)(temp_v0_10) + 0x48)) = 0xF5000100;
    (*(void **)((u8 *)(temp_v0_10) + 0x3C)) = (void *) (D_auto_8037ADBC + (&D_auto_8037ADBC - 0x44));
    D_8037A174 = temp_v0_10 + 11;
    (*(s32 *)((u8 *)(temp_v0_10) + 0x50)) = 0xE6000000;
    (*(s32 *)((u8 *)(temp_v0_10) + 0x54)) = 0;
    (*(s32 *)((u8 *)(temp_v0_10) + 0x58)) = 0xF0000000;
    (*(s32 *)((u8 *)(temp_v0_10) + 0x5C)) = 0x0703C000;
    (*(s32 *)((u8 *)(temp_v0_10) + 0x60)) = 0xE7000000;
    (*(s32 *)((u8 *)(temp_v0_10) + 0x64)) = 0;
    D_8037A174 = temp_v0_10 + 13;
    if ((*(s32 *)((u8 *)(&D_auto_8037A150) + 0)) != 0) {
        sp46 = (*(u16 *)((u8 *)(D_auto_8037A120) + 0x476));
        sp66 = 0xD;
        sp86 = (*(u16 *)((u8 *)(((sp46 * 2) + D_auto_8037A120)) + 0x480));
        if (sp46 != 0) {
            sp66 = 0x20;
        }
        temp_s0_5 = 0x74 - sp66;
        gfxAppendFilledRect(&D_8037A174, 0x16, temp_s0_5, 0x23, (s32) sp66, 0x32, 0x32, 0x32, 0xD2);
        temp_v0_11 = D_8037A174;
        D_8037A174 = temp_v0_11 + 2;
        (*(s32 *)((u8 *)(temp_v0_11) + 0xC)) = 0x8000;
        D_8037A174 = temp_v0_11 + 6;
        (*(s32 *)((u8 *)(temp_v0_11) + 0x28)) = 0xB4000000;
        D_8037A174 = temp_v0_11 + 7;
        temp_v0_11->words.w0 = 0xFC119623;
        temp_v0_11->words.w1 = 0xFF2FFFFF;
        (*(s32 *)((u8 *)(temp_v0_11) + 8)) = 0xBA000E02;
        (*(s32 *)((u8 *)(temp_v0_11) + 0x10)) = 0xB900031D;
        (*(s32 *)((u8 *)(temp_v0_11) + 0x14)) = 0x504240;
        (*(s32 *)((u8 *)(temp_v0_11) + 0x18)) = 0xFA000101;
        (*(s32 *)((u8 *)(temp_v0_11) + 0x1C)) = (s32) (D_auto_8037A170 | ~0xFF);
        (*(s32 *)((u8 *)(temp_v0_11) + 0x20)) = 0xE40E41D0;
        (*(s32 *)((u8 *)(temp_v0_11) + 0x24)) = (s32) (((temp_s0_5 * 4) & 0xFFF) | 0x58000);
        (*(s32 *)((u8 *)(temp_v0_11) + 0x2C)) = 0;
        (*(s32 *)((u8 *)(temp_v0_11) + 0x30)) = 0xB3000000;
        (*(s32 *)((u8 *)(temp_v0_11) + 0x34)) = 0x04000400;
    }
    if (D_auto_8037A154 != 0) {
        sp4E = (*(u16 *)((u8 *)(D_auto_8037A124) + 0x476));
        sp6E = 0xD;
        sp8E = (*(u16 *)((u8 *)(((sp4E * 2) + D_auto_8037A124)) + 0x480));
        if (sp4E != 0) {
            sp6E = 0x20;
        }
        temp_s0_6 = 0x74 - sp6E;
        gfxAppendFilledRect(&D_8037A174, 0x106, temp_s0_6, 0x23, (s32) sp6E, 0x32, 0x32, 0x32, 0xD2);
        temp_v0_12 = D_8037A174;
        D_8037A174 = temp_v0_12 + 2;
        (*(s32 *)((u8 *)(temp_v0_12) + 0xC)) = 0x8000;
        D_8037A174 = temp_v0_12 + 6;
        (*(s32 *)((u8 *)(temp_v0_12) + 0x28)) = 0xB4000000;
        D_8037A174 = temp_v0_12 + 7;
        temp_v0_12->words.w0 = 0xFC119623;
        temp_v0_12->words.w1 = 0xFF2FFFFF;
        (*(s32 *)((u8 *)(temp_v0_12) + 8)) = 0xBA000E02;
        (*(s32 *)((u8 *)(temp_v0_12) + 0x10)) = 0xB900031D;
        (*(s32 *)((u8 *)(temp_v0_12) + 0x14)) = 0x504240;
        (*(s32 *)((u8 *)(temp_v0_12) + 0x18)) = 0xFA000101;
        (*(s32 *)((u8 *)(temp_v0_12) + 0x1C)) = (s32) (D_auto_8037A170 | ~0xFF);
        (*(s32 *)((u8 *)(temp_v0_12) + 0x20)) = 0xE44A41D0;
        (*(s32 *)((u8 *)(temp_v0_12) + 0x24)) = (s32) (((temp_s0_6 * 4) & 0xFFF) | 0x418000);
        (*(s32 *)((u8 *)(temp_v0_12) + 0x2C)) = 0;
        (*(s32 *)((u8 *)(temp_v0_12) + 0x30)) = 0xB3000000;
        (*(s32 *)((u8 *)(temp_v0_12) + 0x34)) = 0x04000400;
    }
    if (D_auto_8037A158 != 0) {
        sp56 = (*(u16 *)((u8 *)(D_auto_8037A128) + 0x476));
        sp76 = 0xD;
        sp96 = (*(u16 *)((u8 *)(((sp56 * 2) + D_auto_8037A128)) + 0x480));
        if (sp56 != 0) {
            sp76 = 0x20;
        }
        temp_s0_7 = 0xE0 - sp76;
        gfxAppendFilledRect(&D_8037A174, 0x16, temp_s0_7, 0x23, (s32) sp76, 0x32, 0x32, 0x32, 0xD2);
        temp_v0_13 = D_8037A174;
        D_8037A174 = temp_v0_13 + 2;
        (*(s32 *)((u8 *)(temp_v0_13) + 0xC)) = 0x8000;
        D_8037A174 = temp_v0_13 + 6;
        (*(s32 *)((u8 *)(temp_v0_13) + 0x28)) = 0xB4000000;
        D_8037A174 = temp_v0_13 + 7;
        temp_v0_13->words.w0 = 0xFC119623;
        temp_v0_13->words.w1 = 0xFF2FFFFF;
        (*(s32 *)((u8 *)(temp_v0_13) + 8)) = 0xBA000E02;
        (*(s32 *)((u8 *)(temp_v0_13) + 0x10)) = 0xB900031D;
        (*(s32 *)((u8 *)(temp_v0_13) + 0x14)) = 0x504240;
        (*(s32 *)((u8 *)(temp_v0_13) + 0x18)) = 0xFA000101;
        (*(s32 *)((u8 *)(temp_v0_13) + 0x1C)) = (s32) (D_auto_8037A170 | ~0xFF);
        (*(s32 *)((u8 *)(temp_v0_13) + 0x20)) = 0xE40E4380;
        (*(s32 *)((u8 *)(temp_v0_13) + 0x24)) = (s32) (((temp_s0_7 * 4) & 0xFFF) | 0x58000);
        (*(s32 *)((u8 *)(temp_v0_13) + 0x2C)) = 0;
        (*(s32 *)((u8 *)(temp_v0_13) + 0x30)) = 0xB3000000;
        (*(s32 *)((u8 *)(temp_v0_13) + 0x34)) = 0x04000400;
    }
    if (D_auto_8037A15C != 0) {
        sp5E = (*(u16 *)((u8 *)(D_auto_8037A12C) + 0x476));
        sp7E = 0xD;
        sp9E = (*(u16 *)((u8 *)(((sp5E * 2) + D_auto_8037A12C)) + 0x480));
        if (sp5E != 0) {
            sp7E = 0x20;
        }
        temp_s0_8 = 0xE0 - sp7E;
        gfxAppendFilledRect(&D_8037A174, 0x106, temp_s0_8, 0x23, (s32) sp7E, 0x32, 0x32, 0x32, 0xD2);
        temp_v0_14 = D_8037A174;
        D_8037A174 = temp_v0_14 + 2;
        (*(s32 *)((u8 *)(temp_v0_14) + 0xC)) = 0x8000;
        D_8037A174 = temp_v0_14 + 6;
        (*(s32 *)((u8 *)(temp_v0_14) + 0x28)) = 0xB4000000;
        D_8037A174 = temp_v0_14 + 7;
        temp_v0_14->words.w0 = 0xFC119623;
        temp_v0_14->words.w1 = 0xFF2FFFFF;
        (*(s32 *)((u8 *)(temp_v0_14) + 8)) = 0xBA000E02;
        (*(s32 *)((u8 *)(temp_v0_14) + 0x10)) = 0xB900031D;
        (*(s32 *)((u8 *)(temp_v0_14) + 0x14)) = 0x504240;
        (*(s32 *)((u8 *)(temp_v0_14) + 0x18)) = 0xFA000101;
        (*(s32 *)((u8 *)(temp_v0_14) + 0x1C)) = (s32) (D_auto_8037A170 | ~0xFF);
        (*(s32 *)((u8 *)(temp_v0_14) + 0x20)) = 0xE44A4380;
        (*(s32 *)((u8 *)(temp_v0_14) + 0x24)) = (s32) (((temp_s0_8 * 4) & 0xFFF) | 0x418000);
        (*(s32 *)((u8 *)(temp_v0_14) + 0x2C)) = 0;
        (*(s32 *)((u8 *)(temp_v0_14) + 0x30)) = 0xB3000000;
        (*(s32 *)((u8 *)(temp_v0_14) + 0x34)) = 0x04000400;
    }
    tableSelectIndex(1);
    if (((*(s32 *)((u8 *)(&D_auto_8037A150) + 0)) != 0) & (sp46 != 0)) {
        temp_v1_11 = D_8037A174;
        temp_v1_11->words.w0 = 0xFA000101;
        (*(s32 *)((u8 *)(temp_v1_11) + 8)) = 0xFD500000;
        temp_a0_10 = (-((*(u8 *)((u8 *)(D_auto_8037A120) + 0x409)) != 0) | 0x40) & 0xFF;
        temp_v1_11->words.w1 = (temp_a0_10 << 0x18) | (temp_a0_10 << 0x10) | (temp_a0_10 << 8) | D_auto_8037A170;
        temp_a1 = (sp46 * 4) + &D_auto_801416A0;
        (*(s32 *)((u8 *)(temp_v1_11) + 0x10)) = 0xF5500000;
        (*(s32 *)((u8 *)(temp_v1_11) + 0x24)) = 0x070FF400;
        (*(s32 *)((u8 *)(temp_v1_11) + 0x20)) = 0xF3000000;
        (*(s32 *)((u8 *)(temp_v1_11) + 0x34)) = 0x200;
        (*(s32 *)((u8 *)(temp_v1_11) + 0x38)) = 0xF2000000;
        (*(s32 *)((u8 *)(temp_v1_11) + 0x14)) = 0x07000200;
        (*(s32 *)((u8 *)(temp_v1_11) + 0x40)) = 0xFD100000;
        (*(s32 *)((u8 *)(temp_v1_11) + 0x18)) = 0xE6000000;
        (*(s32 *)((u8 *)(temp_v1_11) + 0x1C)) = 0;
        (*(s32 *)((u8 *)(temp_v1_11) + 0x28)) = 0xE7000000;
        (*(s32 *)((u8 *)(temp_v1_11) + 0x2C)) = 0;
        (*(s32 *)((u8 *)(temp_v1_11) + 0x30)) = 0xF5400400;
        (*(s32 *)((u8 *)(temp_v1_11) + 0x3C)) = 0x7C07C;
        (*(void **)((u8 *)(temp_v1_11) + 0xC)) = (void *) (((s32 *)D_auto_8037AD78)[*temp_a1] + (D_auto_8037AD78 + 0x20));
        D_8037A174 = temp_v1_11 + 9;
        (*(void **)((u8 *)(temp_v1_11) + 0x44)) = (void *) (*((*temp_a1 * 4) + D_auto_8037AD78) + D_auto_8037AD78);
        D_8037A174 = temp_v1_11 + 10;
        (*(s32 *)((u8 *)(temp_v1_11) + 0x48)) = 0xE8000000;
        D_8037A174 = temp_v1_11 + 11;
        (*(s32 *)((u8 *)(temp_v1_11) + 0x54)) = 0x07000000;
        D_8037A174 = temp_v1_11 + 13;
        (*(s32 *)((u8 *)(temp_v1_11) + 0x60)) = 0xF0000000;
        D_8037A174 = temp_v1_11 + 16;
        (*(s32 *)((u8 *)(temp_v1_11) + 0x78)) = 0xB4000000;
        D_8037A174 = temp_v1_11 + 17;
        (*(s32 *)((u8 *)(temp_v1_11) + 0x4C)) = 0;
        (*(s32 *)((u8 *)(temp_v1_11) + 0x50)) = 0xF5000100;
        (*(s32 *)((u8 *)(temp_v1_11) + 0x58)) = 0xE6000000;
        (*(s32 *)((u8 *)(temp_v1_11) + 0x5C)) = 0;
        (*(s32 *)((u8 *)(temp_v1_11) + 0x64)) = 0x0703C000;
        (*(s32 *)((u8 *)(temp_v1_11) + 0x68)) = 0xE7000000;
        (*(s32 *)((u8 *)(temp_v1_11) + 0x6C)) = 0;
        (*(s32 *)((u8 *)(temp_v1_11) + 0x70)) = 0xE40981C0;
        (*(s32 *)((u8 *)(temp_v1_11) + 0x74)) = 0x6418C;
        (*(s32 *)((u8 *)(temp_v1_11) + 0x7C)) = 0;
        (*(s32 *)((u8 *)(temp_v1_11) + 0x80)) = 0xB3000000;
        (*(s32 *)((u8 *)(temp_v1_11) + 0x84)) = 0x04000400;
        gfxSetTextRenderState((Unknown800AB128 **) &D_8037A174);
        textSetPosition(0x30, 0x64);
        textDrawNumberReversed(&D_8037A174, sp86);
    }
    if (((*(s32 *)((u8 *)(&D_auto_8037A150) + 4)) != 0) & (sp4E != 0)) {
        temp_v1_12 = D_8037A174;
        temp_v1_12->words.w1 = 0x8000;
        temp_v1_12->words.w0 = 0xBA000E02;
        (*(s32 *)((u8 *)(temp_v1_12) + 8)) = 0xFA000101;
        (*(s32 *)((u8 *)(temp_v1_12) + 0x10)) = 0xFD500000;
        temp_a0_11 = (-((*(u8 *)((u8 *)(D_auto_8037A124) + 0x409)) != 0) | 0x40) & 0xFF;
        (*(void **)((u8 *)(temp_v1_12) + 0xC)) = (void *) ((temp_a0_11 << 0x18) | (temp_a0_11 << 0x10) | (temp_a0_11 << 8) | D_auto_8037A170);
        temp_a1_2 = (sp4E * 4) + &D_auto_801416A0;
        D_8037A174 = temp_v1_12 + 9;
        (*(s32 *)((u8 *)(temp_v1_12) + 0x18)) = 0xF5500000;
        (*(s32 *)((u8 *)(temp_v1_12) + 0x1C)) = 0x07000200;
        (*(s32 *)((u8 *)(temp_v1_12) + 0x28)) = 0xF3000000;
        (*(s32 *)((u8 *)(temp_v1_12) + 0x3C)) = 0x200;
        (*(s32 *)((u8 *)(temp_v1_12) + 0x40)) = 0xF2000000;
        (*(s32 *)((u8 *)(temp_v1_12) + 0x20)) = 0xE6000000;
        (*(s32 *)((u8 *)(temp_v1_12) + 0x24)) = 0;
        (*(s32 *)((u8 *)(temp_v1_12) + 0x2C)) = 0x070FF400;
        (*(s32 *)((u8 *)(temp_v1_12) + 0x30)) = 0xE7000000;
        (*(s32 *)((u8 *)(temp_v1_12) + 0x34)) = 0;
        (*(s32 *)((u8 *)(temp_v1_12) + 0x38)) = 0xF5400400;
        (*(s32 *)((u8 *)(temp_v1_12) + 0x44)) = 0x7C07C;
        (*(void **)((u8 *)(temp_v1_12) + 0x14)) = (void *) (((s32 *)D_auto_8037AD78)[*temp_a1_2] + (D_auto_8037AD78 + 0x20));
        D_8037A174 = temp_v1_12 + 10;
        (*(s32 *)((u8 *)(temp_v1_12) + 0x48)) = 0xFD100000;
        D_8037A174 = temp_v1_12 + 18;
        (*(s32 *)((u8 *)(temp_v1_12) + 0x50)) = 0xE8000000;
        (*(s32 *)((u8 *)(temp_v1_12) + 0x5C)) = 0x07000000;
        (*(s32 *)((u8 *)(temp_v1_12) + 0x68)) = 0xF0000000;
        (*(s32 *)((u8 *)(temp_v1_12) + 0x80)) = 0xB4000000;
        (*(s32 *)((u8 *)(temp_v1_12) + 0x54)) = 0;
        (*(s32 *)((u8 *)(temp_v1_12) + 0x58)) = 0xF5000100;
        (*(s32 *)((u8 *)(temp_v1_12) + 0x60)) = 0xE6000000;
        (*(s32 *)((u8 *)(temp_v1_12) + 0x64)) = 0;
        (*(s32 *)((u8 *)(temp_v1_12) + 0x6C)) = 0x0703C000;
        (*(s32 *)((u8 *)(temp_v1_12) + 0x70)) = 0xE7000000;
        (*(s32 *)((u8 *)(temp_v1_12) + 0x74)) = 0;
        (*(s32 *)((u8 *)(temp_v1_12) + 0x78)) = 0xE44581C0;
        (*(s32 *)((u8 *)(temp_v1_12) + 0x7C)) = 0x42418C;
        (*(s32 *)((u8 *)(temp_v1_12) + 0x84)) = 0;
        (*(s32 *)((u8 *)(temp_v1_12) + 0x88)) = 0xB3000000;
        (*(s32 *)((u8 *)(temp_v1_12) + 0x8C)) = 0x04000400;
        (*(void **)((u8 *)(temp_v1_12) + 0x4C)) = (void *) (*((*temp_a1_2 * 4) + D_auto_8037AD78) + D_auto_8037AD78);
        gfxSetTextRenderState((Unknown800AB128 **) &D_8037A174);
        textSetPosition(0x120, 0x64);
        textDrawNumberReversed(&D_8037A174, sp8E);
    }
    if (((*(s32 *)((u8 *)(&D_auto_8037A150) + 8)) != 0) & (sp56 != 0)) {
        temp_v1_13 = D_8037A174;
        temp_v1_13->words.w1 = 0x8000;
        temp_v1_13->words.w0 = 0xBA000E02;
        (*(s32 *)((u8 *)(temp_v1_13) + 8)) = 0xFA000101;
        (*(s32 *)((u8 *)(temp_v1_13) + 0x10)) = 0xFD500000;
        temp_a0_12 = (-((*(u8 *)((u8 *)(D_auto_8037A128) + 0x409)) != 0) | 0x40) & 0xFF;
        (*(void **)((u8 *)(temp_v1_13) + 0xC)) = (void *) ((temp_a0_12 << 0x18) | (temp_a0_12 << 0x10) | (temp_a0_12 << 8) | D_auto_8037A170);
        temp_a1_3 = (sp56 * 4) + &D_auto_801416A0;
        D_8037A174 = temp_v1_13 + 9;
        (*(s32 *)((u8 *)(temp_v1_13) + 0x18)) = 0xF5500000;
        (*(s32 *)((u8 *)(temp_v1_13) + 0x1C)) = 0x07000200;
        (*(s32 *)((u8 *)(temp_v1_13) + 0x28)) = 0xF3000000;
        (*(s32 *)((u8 *)(temp_v1_13) + 0x3C)) = 0x200;
        (*(s32 *)((u8 *)(temp_v1_13) + 0x40)) = 0xF2000000;
        (*(s32 *)((u8 *)(temp_v1_13) + 0x20)) = 0xE6000000;
        (*(s32 *)((u8 *)(temp_v1_13) + 0x24)) = 0;
        (*(s32 *)((u8 *)(temp_v1_13) + 0x2C)) = 0x070FF400;
        (*(s32 *)((u8 *)(temp_v1_13) + 0x30)) = 0xE7000000;
        (*(s32 *)((u8 *)(temp_v1_13) + 0x34)) = 0;
        (*(s32 *)((u8 *)(temp_v1_13) + 0x38)) = 0xF5400400;
        (*(s32 *)((u8 *)(temp_v1_13) + 0x44)) = 0x7C07C;
        (*(void **)((u8 *)(temp_v1_13) + 0x14)) = (void *) (((s32 *)D_auto_8037AD78)[*temp_a1_3] + (D_auto_8037AD78 + 0x20));
        D_8037A174 = temp_v1_13 + 10;
        (*(s32 *)((u8 *)(temp_v1_13) + 0x48)) = 0xFD100000;
        D_8037A174 = temp_v1_13 + 18;
        (*(s32 *)((u8 *)(temp_v1_13) + 0x50)) = 0xE8000000;
        (*(s32 *)((u8 *)(temp_v1_13) + 0x5C)) = 0x07000000;
        (*(s32 *)((u8 *)(temp_v1_13) + 0x68)) = 0xF0000000;
        (*(s32 *)((u8 *)(temp_v1_13) + 0x80)) = 0xB4000000;
        (*(s32 *)((u8 *)(temp_v1_13) + 0x54)) = 0;
        (*(s32 *)((u8 *)(temp_v1_13) + 0x58)) = 0xF5000100;
        (*(s32 *)((u8 *)(temp_v1_13) + 0x60)) = 0xE6000000;
        (*(s32 *)((u8 *)(temp_v1_13) + 0x64)) = 0;
        (*(s32 *)((u8 *)(temp_v1_13) + 0x6C)) = 0x0703C000;
        (*(s32 *)((u8 *)(temp_v1_13) + 0x70)) = 0xE7000000;
        (*(s32 *)((u8 *)(temp_v1_13) + 0x74)) = 0;
        (*(s32 *)((u8 *)(temp_v1_13) + 0x78)) = 0xE4098370;
        (*(s32 *)((u8 *)(temp_v1_13) + 0x7C)) = 0x6433C;
        (*(s32 *)((u8 *)(temp_v1_13) + 0x84)) = 0;
        (*(s32 *)((u8 *)(temp_v1_13) + 0x88)) = 0xB3000000;
        (*(s32 *)((u8 *)(temp_v1_13) + 0x8C)) = 0x04000400;
        (*(void **)((u8 *)(temp_v1_13) + 0x4C)) = (void *) (*((*temp_a1_3 * 4) + D_auto_8037AD78) + D_auto_8037AD78);
        gfxSetTextRenderState((Unknown800AB128 **) &D_8037A174);
        textSetPosition(0x30, 0xD0);
        textDrawNumberReversed(&D_8037A174, sp96);
    }
    if (((*(s32 *)((u8 *)(&D_auto_8037A150) + 0xC)) != 0) & (sp5E != 0)) {
        temp_v1_14 = D_8037A174;
        temp_v1_14->words.w1 = 0x8000;
        temp_v1_14->words.w0 = 0xBA000E02;
        (*(s32 *)((u8 *)(temp_v1_14) + 8)) = 0xFA000101;
        (*(s32 *)((u8 *)(temp_v1_14) + 0x10)) = 0xFD500000;
        temp_a0_13 = (-((*(u8 *)((u8 *)(D_auto_8037A12C) + 0x409)) != 0) | 0x40) & 0xFF;
        (*(void **)((u8 *)(temp_v1_14) + 0xC)) = (void *) ((temp_a0_13 << 0x18) | (temp_a0_13 << 0x10) | (temp_a0_13 << 8) | D_auto_8037A170);
        temp_a1_4 = (sp5E * 4) + &D_auto_801416A0;
        D_8037A174 = temp_v1_14 + 9;
        (*(s32 *)((u8 *)(temp_v1_14) + 0x18)) = 0xF5500000;
        (*(s32 *)((u8 *)(temp_v1_14) + 0x2C)) = 0x070FF400;
        (*(s32 *)((u8 *)(temp_v1_14) + 0x28)) = 0xF3000000;
        (*(s32 *)((u8 *)(temp_v1_14) + 0x3C)) = 0x200;
        (*(s32 *)((u8 *)(temp_v1_14) + 0x1C)) = 0x07000200;
        (*(s32 *)((u8 *)(temp_v1_14) + 0x40)) = 0xF2000000;
        (*(s32 *)((u8 *)(temp_v1_14) + 0x20)) = 0xE6000000;
        (*(s32 *)((u8 *)(temp_v1_14) + 0x24)) = 0;
        (*(s32 *)((u8 *)(temp_v1_14) + 0x30)) = 0xE7000000;
        (*(s32 *)((u8 *)(temp_v1_14) + 0x34)) = 0;
        (*(s32 *)((u8 *)(temp_v1_14) + 0x38)) = 0xF5400400;
        (*(s32 *)((u8 *)(temp_v1_14) + 0x44)) = 0x7C07C;
        (*(void **)((u8 *)(temp_v1_14) + 0x14)) = (void *) (((s32 *)D_auto_8037AD78)[*temp_a1_4] + (D_auto_8037AD78 + 0x20));
        D_8037A174 = temp_v1_14 + 10;
        (*(s32 *)((u8 *)(temp_v1_14) + 0x48)) = 0xFD100000;
        D_8037A174 = temp_v1_14 + 19;
        (*(s32 *)((u8 *)(temp_v1_14) + 0x50)) = 0xE8000000;
        (*(s32 *)((u8 *)(temp_v1_14) + 0x5C)) = 0x07000000;
        (*(s32 *)((u8 *)(temp_v1_14) + 0x68)) = 0xF0000000;
        (*(s32 *)((u8 *)(temp_v1_14) + 0x80)) = 0xB4000000;
        (*(s32 *)((u8 *)(temp_v1_14) + 0x88)) = 0xB3000000;
        (*(s32 *)((u8 *)(temp_v1_14) + 0x54)) = 0;
        (*(s32 *)((u8 *)(temp_v1_14) + 0x58)) = 0xF5000100;
        (*(s32 *)((u8 *)(temp_v1_14) + 0x60)) = 0xE6000000;
        (*(s32 *)((u8 *)(temp_v1_14) + 0x64)) = 0;
        (*(s32 *)((u8 *)(temp_v1_14) + 0x6C)) = 0x0703C000;
        (*(s32 *)((u8 *)(temp_v1_14) + 0x70)) = 0xE7000000;
        (*(s32 *)((u8 *)(temp_v1_14) + 0x74)) = 0;
        (*(s32 *)((u8 *)(temp_v1_14) + 0x78)) = 0xE4458370;
        (*(s32 *)((u8 *)(temp_v1_14) + 0x7C)) = 0x42433C;
        (*(s32 *)((u8 *)(temp_v1_14) + 0x84)) = 0;
        (*(s32 *)((u8 *)(temp_v1_14) + 0x8C)) = 0x04000400;
        (*(s32 *)((u8 *)(temp_v1_14) + 0x90)) = 0xFA000101;
        (*(s32 *)((u8 *)(temp_v1_14) + 0x94)) = (s32) (D_auto_8037A170 | ~0xFF);
        (*(void **)((u8 *)(temp_v1_14) + 0x4C)) = (void *) (*((*temp_a1_4 * 4) + D_auto_8037AD78) + D_auto_8037AD78);
        gfxSetTextRenderState((Unknown800AB128 **) &D_8037A174);
        textSetPosition(0x120, 0xD0);
        textDrawNumberReversed(&D_8037A174, sp9E);
    }
    temp_t5_2 = D_8037A174;
    (*(s32 *)((u8 *)(temp_t5_2) + 8)) = 0xBA000E02;
    (*(void **)((u8 *)(temp_t5_2) + 0xC)) = (void *)0x8000;
    temp_t5_2->words.w1 = 0xFF2FFFFF;
    temp_t5_2->words.w0 = 0xFC119623;
    (*(s32 *)((u8 *)(temp_t5_2) + 0x10)) = 0xB900031D;
    (*(s32 *)((u8 *)(temp_t5_2) + 0x14)) = 0x504240;
    (*(s32 *)((u8 *)(temp_t5_2) + 0x18)) = 0xFD500000;
    D_8037A174 = temp_t5_2 + 5;
    (*(s32 *)((u8 *)(temp_t5_2) + 0x20)) = 0xF5500000;
    D_8037A174 = temp_t5_2 + 7;
    (*(s32 *)((u8 *)(temp_t5_2) + 0x30)) = 0xF3000000;
    D_8037A174 = temp_t5_2 + 9;
    (*(s32 *)((u8 *)(temp_t5_2) + 0x44)) = 0x200;
    D_8037A174 = temp_t5_2 + 10;
    (*(s32 *)((u8 *)(temp_t5_2) + 0x48)) = 0xF2000000;
    D_8037A174 = temp_t5_2 + 11;
    (*(s32 *)((u8 *)(temp_t5_2) + 0x24)) = 0x07000200;
    (*(s32 *)((u8 *)(temp_t5_2) + 0x28)) = 0xE6000000;
    (*(s32 *)((u8 *)(temp_t5_2) + 0x2C)) = 0;
    (*(s32 *)((u8 *)(temp_t5_2) + 0x34)) = 0x070FF400;
    (*(s32 *)((u8 *)(temp_t5_2) + 0x38)) = 0xE7000000;
    (*(s32 *)((u8 *)(temp_t5_2) + 0x3C)) = 0;
    (*(s32 *)((u8 *)(temp_t5_2) + 0x40)) = 0xF5400400;
    (*(s32 *)((u8 *)(temp_t5_2) + 0x4C)) = 0x7C07C;
    (*(void **)((u8 *)(temp_t5_2) + 0x1C)) = (void *) (D_auto_8037ADB4 + (&D_auto_8037ADB4 - 0x1C));
    (*(s32 *)((u8 *)(temp_t5_2) + 0x50)) = 0xFD100000;
    (*(s32 *)((u8 *)(temp_t5_2) + 0x58)) = 0xE8000000;
    (*(s32 *)((u8 *)(temp_t5_2) + 0x64)) = 0x07000000;
    (*(s32 *)((u8 *)(temp_t5_2) + 0x5C)) = 0;
    (*(s32 *)((u8 *)(temp_t5_2) + 0x60)) = 0xF5000100;
    (*(s32 *)((u8 *)(temp_t5_2) + 0x68)) = 0xE6000000;
    (*(s32 *)((u8 *)(temp_t5_2) + 0x6C)) = 0;
    (*(s32 *)((u8 *)(temp_t5_2) + 0x70)) = 0xF0000000;
    (*(s32 *)((u8 *)(temp_t5_2) + 0x74)) = 0x0703C000;
    (*(s32 *)((u8 *)(temp_t5_2) + 0x78)) = 0xE7000000;
    (*(s32 *)((u8 *)(temp_t5_2) + 0x7C)) = 0;
    (*(void **)((u8 *)(temp_t5_2) + 0x54)) = (void *) (D_auto_8037ADB4 + (&D_auto_8037ADB4 - 0x3C));
    D_8037A174 = temp_t5_2 + 16;
    if ((*(s32 *)((u8 *)(&D_auto_8037A150) + 0)) != 0) {
        (*(s32 *)((u8 *)(temp_t5_2) + 0x80)) = 0xFA000101;
        D_8037A174 = temp_t5_2 + 18;
        (*(s32 *)((u8 *)(temp_t5_2) + 0x94)) = 0;
        (*(s32 *)((u8 *)(temp_t5_2) + 0x9C)) = 0x04000400;
        (*(s32 *)((u8 *)(temp_t5_2) + 0x88)) = (s32) ((((0x81 - sp66) * 4) & 0xFFF) | 0xE40B8000);
        (*(s32 *)((u8 *)(temp_t5_2) + 0x8C)) = (s32) ((((0x79 - sp66) * 4) & 0xFFF) | 0x64000);
        D_8037A174 = temp_t5_2 + 19;
        (*(s32 *)((u8 *)(temp_t5_2) + 0x90)) = 0xB4000000;
        D_8037A174 = temp_t5_2 + 20;
        temp_v1_15 = (-((*(u8 *)((u8 *)(D_auto_8037A120) + 0x408)) != 0) | 0x40) & 0xFF;
        (*(s32 *)((u8 *)(temp_t5_2) + 0x98)) = 0xB3000000;
        (*(s32 *)((u8 *)(temp_t5_2) + 0x84)) = (s32) ((temp_v1_15 << 0x18) | (temp_v1_15 << 0x10) | (temp_v1_15 << 8) | D_auto_8037A170);
    }
    if ((*(s32 *)((u8 *)(&D_auto_8037A150) + 4)) != 0) {
        temp_a1_5 = D_8037A174;
        temp_a1_5->words.w0 = 0xFA000101;
        D_8037A174 = temp_a1_5 + 2;
        (*(s32 *)((u8 *)(temp_a1_5) + 0x14)) = 0;
        (*(s32 *)((u8 *)(temp_a1_5) + 0x1C)) = 0x04000400;
        (*(s32 *)((u8 *)(temp_a1_5) + 8)) = (s32) ((((0x81 - sp6E) * 4) & 0xFFF) | 0xE4478000);
        (*(s32 *)((u8 *)(temp_a1_5) + 0xC)) = (s32) ((((0x79 - sp6E) * 4) & 0xFFF) | 0x424000);
        D_8037A174 = temp_a1_5 + 3;
        (*(s32 *)((u8 *)(temp_a1_5) + 0x10)) = 0xB4000000;
        D_8037A174 = temp_a1_5 + 4;
        temp_v1_16 = (-((*(u8 *)((u8 *)(D_auto_8037A124) + 0x408)) != 0) | 0x40) & 0xFF;
        (*(s32 *)((u8 *)(temp_a1_5) + 0x18)) = 0xB3000000;
        temp_a1_5->words.w1 = (temp_v1_16 << 0x18) | (temp_v1_16 << 0x10) | (temp_v1_16 << 8) | D_auto_8037A170;
    }
    if ((*(s32 *)((u8 *)(&D_auto_8037A150) + 8)) != 0) {
        temp_a1_6 = D_8037A174;
        temp_a1_6->words.w0 = 0xFA000101;
        D_8037A174 = temp_a1_6 + 2;
        (*(s32 *)((u8 *)(temp_a1_6) + 0x14)) = 0;
        (*(s32 *)((u8 *)(temp_a1_6) + 0x1C)) = 0x04000400;
        (*(s32 *)((u8 *)(temp_a1_6) + 8)) = (s32) ((((0xED - sp76) * 4) & 0xFFF) | 0xE40B8000);
        (*(s32 *)((u8 *)(temp_a1_6) + 0xC)) = (s32) ((((0xE5 - sp76) * 4) & 0xFFF) | 0x64000);
        D_8037A174 = temp_a1_6 + 3;
        (*(s32 *)((u8 *)(temp_a1_6) + 0x10)) = 0xB4000000;
        D_8037A174 = temp_a1_6 + 4;
        temp_v1_17 = (-((*(u8 *)((u8 *)(D_auto_8037A128) + 0x408)) != 0) | 0x40) & 0xFF;
        (*(s32 *)((u8 *)(temp_a1_6) + 0x18)) = 0xB3000000;
        temp_a1_6->words.w1 = (temp_v1_17 << 0x18) | (temp_v1_17 << 0x10) | (temp_v1_17 << 8) | D_auto_8037A170;
    }
    if ((*(s32 *)((u8 *)(&D_auto_8037A150) + 0xC)) != 0) {
        temp_a1_7 = D_8037A174;
        temp_a1_7->words.w0 = 0xFA000101;
        D_8037A174 = temp_a1_7 + 2;
        (*(s32 *)((u8 *)(temp_a1_7) + 0x14)) = 0;
        (*(s32 *)((u8 *)(temp_a1_7) + 0x1C)) = 0x04000400;
        (*(s32 *)((u8 *)(temp_a1_7) + 8)) = (s32) ((((0xED - sp7E) * 4) & 0xFFF) | 0xE4478000);
        (*(s32 *)((u8 *)(temp_a1_7) + 0xC)) = (s32) ((((0xE5 - sp7E) * 4) & 0xFFF) | 0x424000);
        D_8037A174 = temp_a1_7 + 3;
        (*(s32 *)((u8 *)(temp_a1_7) + 0x10)) = 0xB4000000;
        D_8037A174 = temp_a1_7 + 4;
        temp_v1_18 = (-((*(u8 *)((u8 *)(D_auto_8037A12C) + 0x408)) != 0) | 0x40) & 0xFF;
        (*(s32 *)((u8 *)(temp_a1_7) + 0x18)) = 0xB3000000;
        temp_a1_7->words.w1 = (temp_v1_18 << 0x18) | (temp_v1_18 << 0x10) | (temp_v1_18 << 8) | D_auto_8037A170;
    }
    gfxSetTextRenderState((Unknown800AB128 **) &D_8037A174);
    tableSelectIndex(1);
    if ((*(s32 *)((u8 *)(&D_auto_8037A150) + 0)) != 0) {
        textSetPosition(0x30, 0x77 - sp66);
        temp_v0_15 = (*(u16 *)((u8 *)((((*(s32 *)((u8 *)(D_auto_8037A120) + 0x468)) * 2) + D_auto_8037A120)) + 0x480));
        textDrawNumberReversed(&D_8037A174, (s16) temp_v0_15);
    }
    if ((*(s32 *)((u8 *)(&D_auto_8037A150) + 4)) != 0) {
        textSetPosition(0x120, 0x77 - sp6E);
        temp_v0_16 = (*(u16 *)((u8 *)((((*(s32 *)((u8 *)(D_auto_8037A124) + 0x468)) * 2) + D_auto_8037A124)) + 0x480));
        textDrawNumberReversed(&D_8037A174, (s16) temp_v0_16);
    }
    if ((*(s32 *)((u8 *)(&D_auto_8037A150) + 8)) != 0) {
        textSetPosition(0x30, 0xE3 - sp76);
        temp_v0_17 = (*(u16 *)((u8 *)((((*(s32 *)((u8 *)(D_auto_8037A128) + 0x468)) * 2) + D_auto_8037A128)) + 0x480));
        textDrawNumberReversed(&D_8037A174, (s16) temp_v0_17);
    }
    if ((*(s32 *)((u8 *)(&D_auto_8037A150) + 0xC)) != 0) {
        textSetPosition(0x120, 0xE3 - sp7E);
        temp_v0_18 = (*(u16 *)((u8 *)((((*(s32 *)((u8 *)(D_auto_8037A12C) + 0x468)) * 2) + D_auto_8037A12C)) + 0x480));
        textDrawNumberReversed(&D_8037A174, (s16) temp_v0_18);
    }
    if ((*(s32 *)((u8 *)(&D_auto_8037A150) + 0)) != 0) {
        hudDrawBarsPlayers34(0x42, 0xE, (*(s32 *)((u8 *)(D_auto_8037A120) + 0x1C)), (*(s32 *)((u8 *)(D_auto_8037A120) + 0x20)));
    }
    if ((*(s32 *)((u8 *)(&D_auto_8037A150) + 4)) != 0) {
        hudDrawBarsPlayers34(0xCB, 0xE, (*(s32 *)((u8 *)(D_auto_8037A124) + 0x1C)), (*(s32 *)((u8 *)(D_auto_8037A124) + 0x20)));
    }
    if ((*(s32 *)((u8 *)(&D_auto_8037A150) + 8)) != 0) {
        hudDrawBarsPlayers34(0x42, 0x7D, (*(s32 *)((u8 *)(D_auto_8037A128) + 0x1C)), (*(s32 *)((u8 *)(D_auto_8037A128) + 0x20)));
    }
    if ((*(s32 *)((u8 *)(&D_auto_8037A150) + 0xC)) != 0) {
        hudDrawBarsPlayers34(0xCB, 0x7D, (*(s32 *)((u8 *)(D_auto_8037A12C) + 0x1C)), (*(s32 *)((u8 *)(D_auto_8037A12C) + 0x20)));
    }
    hudDrawPlayerStatsPanel(1 | 2);
}

void hudDrawBarsPlayers12(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 temp_a0_3;
    s32 temp_f0;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 var_t3;
    s32 var_t3_2;
    s32 var_t8;
    Gfx *temp_a0;
    Gfx *temp_a0_2;
    Gfx *temp_a0_4;
    Gfx *temp_v0;

    var_t8 = arg0;
    temp_v0 = D_8037A174;
    temp_v0[0].words.w0 = 0xFD500000;
    temp_v0[1].words.w1 = 0x07000200;
    temp_v0[1].words.w0 = 0xF5500000;
    temp_v0[3].words.w1 = 0x070FF400;
    temp_v0[3].words.w0 = 0xF3000000;
    temp_v0[5].words.w1 = 0x200;
    temp_v0[6].words.w0 = 0xF2000000;
    temp_v0[2].words.w0 = 0xE6000000;
    temp_v0[2].words.w1 = 0;
    temp_v0[4].words.w0 = 0xE7000000;
    temp_v0[4].words.w1 = 0;
    temp_v0[5].words.w0 = 0xF5400400;
    temp_v0[6].words.w1 = 0x7C07C;
    temp_v0[7].words.w0 = 0xFA000101;
    temp_v0[7].words.w1 = (s32) (D_auto_8037A170 | 0xC8320000);
    temp_v0[8].words.w0 = 0xFD100000;
    temp_v0[0].words.w1 = (u32) (D_auto_8037AD98 + (u8 *)&D_auto_8037AD98);
    D_8037A174 = temp_v0 + 10;
    temp_v0[9].words.w0 = 0xE8000000;
    temp_v0[8].words.w1 = (u32) (D_auto_8037AD98 + ((u8 *)&D_auto_8037AD98 - 0x20));
    temp_v0[9].words.w1 = 0;
    D_8037A174 = temp_v0 + 11;
    temp_v0[10].words.w1 = 0x07000000;
    D_8037A174 = temp_v0 + 13;
    temp_v0[12].words.w0 = 0xF0000000;
    D_8037A174 = temp_v0 + 16;
    temp_v0[15].words.w1 = 0x8000;
    temp_v0[10].words.w0 = 0xF5000100;
    temp_v0[11].words.w0 = 0xE6000000;
    temp_v0[11].words.w1 = 0;
    temp_v0[12].words.w1 = 0x0703C000;
    temp_v0[13].words.w0 = 0xE7000000;
    temp_v0[13].words.w1 = 0;
    temp_v0[14].words.w0 = 0xFC119623;
    temp_v0[14].words.w1 = 0xFF2FFFFF;
    temp_v0[15].words.w0 = 0xBA000E02;
    D_8037A174 = temp_v0 + 17;
    temp_v0[16].words.w0 = 0xB900031D;
    temp_v0[16].words.w1 = 0x0F0A4000;
    temp_f0 = (s32) (((f32) arg2 / (f32) arg3) * D_8007504C);
    var_t3 = 0;
    if (temp_f0 > 0) {
        do {
            temp_a0 = D_8037A174;
            temp_v1 = var_t8 * 4;
            var_t8 += 5;
            var_t3 += 1;
            D_8037A174 = temp_a0 + 1;
            temp_a0[0].words.w0 = (s32) ((((var_t8 * 4) & 0xFFFU) << 0xC) | ((((arg1 + 8) * 4) & 0xFFF) | 0xE4000000));
            D_8037A174 = temp_a0 + 3;
            temp_a0[0].words.w1 = (s32) (((temp_v1 & 0xFFFU) << 0xC) | ((arg1 * 4) & 0xFFF));
            temp_a0[1].words.w0 = 0xB4000000;
            temp_a0[1].words.w1 = 0;
            temp_a0[2].words.w0 = 0xB3000000;
            temp_a0[2].words.w1 = 0x04000400;
        } while (var_t3 < temp_f0);
    }
    temp_a0_2 = D_8037A174;
    D_8037A174 = temp_a0_2 + 1;
    temp_a0_2[0].words.w0 = 0xFA000101;
    temp_a0_2[0].words.w1 = (s32) (D_auto_8037A170 | 0x20202000);
    temp_a0_3 = 0x10 - temp_f0;
    var_t3_2 = 0;
    if (temp_a0_3 > 0) {
        do {
            temp_a0_4 = D_8037A174;
            temp_v1_2 = var_t8 * 4;
            var_t8 += 5;
            var_t3_2 += 1;
            D_8037A174 = temp_a0_4 + 1;
            temp_a0_4[0].words.w0 = (s32) ((((var_t8 * 4) & 0xFFFU) << 0xC) | ((((arg1 + 8) * 4) & 0xFFF) | 0xE4000000));
            D_8037A174 = temp_a0_4 + 3;
            temp_a0_4[0].words.w1 = (s32) (((temp_v1_2 & 0xFFFU) << 0xC) | ((arg1 * 4) & 0xFFF));
            temp_a0_4[1].words.w0 = 0xB4000000;
            temp_a0_4[1].words.w1 = 0;
            temp_a0_4[2].words.w0 = 0xB3000000;
            temp_a0_4[2].words.w1 = 0x04000400;
        } while (var_t3_2 < temp_a0_3);
    }
}

void hudDrawBarsPlayers34(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 temp_a0_3;
    s32 temp_f0;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 var_t3;
    s32 var_t3_2;
    s32 var_t8;
    Gfx *temp_a0;
    Gfx *temp_a0_2;
    Gfx *temp_a0_4;
    Gfx *temp_v0;

    var_t8 = arg0;
    temp_v0 = D_8037A174;
    temp_v0[0].words.w0 = 0xFD500000;
    temp_v0[1].words.w1 = 0x07000200;
    temp_v0[1].words.w0 = 0xF5500000;
    temp_v0[3].words.w1 = 0x070FF400;
    temp_v0[3].words.w0 = 0xF3000000;
    temp_v0[5].words.w1 = 0x200;
    temp_v0[6].words.w0 = 0xF2000000;
    temp_v0[8].words.w0 = 0xFD100000;
    temp_v0[2].words.w0 = 0xE6000000;
    temp_v0[2].words.w1 = 0;
    temp_v0[4].words.w0 = 0xE7000000;
    temp_v0[4].words.w1 = 0;
    temp_v0[5].words.w0 = 0xF5400400;
    temp_v0[6].words.w1 = 0x7C07C;
    temp_v0[7].words.w0 = 0xFA000101;
    temp_v0[7].words.w1 = (s32) (D_auto_8037A170 | 0xC8320000);
    temp_v0[0].words.w1 = (u32) (D_auto_8037AD8C + ((u8 *)&D_auto_8037AD8C + 0xC));
    D_8037A174 = temp_v0 + 10;
    temp_v0[9].words.w0 = 0xE8000000;
    temp_v0[8].words.w1 = (u32) (D_auto_8037AD8C + ((u8 *)&D_auto_8037AD8C - 0x14));
    temp_v0[9].words.w1 = 0;
    D_8037A174 = temp_v0 + 11;
    temp_v0[10].words.w1 = 0x07000000;
    D_8037A174 = temp_v0 + 13;
    temp_v0[12].words.w0 = 0xF0000000;
    D_8037A174 = temp_v0 + 16;
    temp_v0[15].words.w1 = 0x8000;
    temp_v0[10].words.w0 = 0xF5000100;
    temp_v0[11].words.w0 = 0xE6000000;
    temp_v0[11].words.w1 = 0;
    temp_v0[12].words.w1 = 0x0703C000;
    temp_v0[13].words.w0 = 0xE7000000;
    temp_v0[13].words.w1 = 0;
    temp_v0[14].words.w0 = 0xFC119623;
    temp_v0[14].words.w1 = 0xFF2FFFFF;
    temp_v0[15].words.w0 = 0xBA000E02;
    D_8037A174 = temp_v0 + 17;
    temp_v0[16].words.w0 = 0xB900031D;
    temp_v0[16].words.w1 = 0x0F0A4000;
    temp_f0 = (s32) (((f32) arg2 / (f32) arg3) * D_80075050);
    var_t3 = 0;
    if (temp_f0 > 0) {
        do {
            temp_a0 = D_8037A174;
            temp_v1 = var_t8 * 4;
            var_t8 += 5;
            var_t3 += 1;
            D_8037A174 = temp_a0 + 1;
            temp_a0[0].words.w0 = (s32) ((((var_t8 * 4) & 0xFFFU) << 0xC) | ((((arg1 + 5) * 4) & 0xFFF) | 0xE4000000));
            D_8037A174 = temp_a0 + 3;
            temp_a0[0].words.w1 = (s32) (((temp_v1 & 0xFFFU) << 0xC) | ((arg1 * 4) & 0xFFF));
            temp_a0[1].words.w0 = 0xB4000000;
            temp_a0[1].words.w1 = 0;
            temp_a0[2].words.w0 = 0xB3000000;
            temp_a0[2].words.w1 = 0x04000400;
        } while (var_t3 < temp_f0);
    }
    temp_a0_2 = D_8037A174;
    D_8037A174 = temp_a0_2 + 1;
    temp_a0_2[0].words.w0 = 0xFA000101;
    temp_a0_2[0].words.w1 = (s32) (D_auto_8037A170 | 0x20202000);
    temp_a0_3 = 0xA - temp_f0;
    var_t3_2 = 0;
    if (temp_a0_3 > 0) {
        do {
            temp_a0_4 = D_8037A174;
            temp_v1_2 = var_t8 * 4;
            var_t8 += 5;
            var_t3_2 += 1;
            D_8037A174 = temp_a0_4 + 1;
            temp_a0_4[0].words.w0 = (s32) ((((var_t8 * 4) & 0xFFFU) << 0xC) | ((((arg1 + 5) * 4) & 0xFFF) | 0xE4000000));
            D_8037A174 = temp_a0_4 + 3;
            temp_a0_4[0].words.w1 = (s32) (((temp_v1_2 & 0xFFFU) << 0xC) | ((arg1 * 4) & 0xFFF));
            temp_a0_4[1].words.w0 = 0xB4000000;
            temp_a0_4[1].words.w1 = 0;
            temp_a0_4[2].words.w0 = 0xB3000000;
            temp_a0_4[2].words.w1 = 0x04000400;
        } while (var_t3_2 < temp_a0_3);
    }
}

#include "span_1000/code_800abfd0.h"

void hudDrawPauseOverlay(void) {
    s32 sp44;
    s32 sp4C;
    s32 sp54;
    s32 var_a0;
    s32 var_a0_2;
    s32 var_a0_3;
    s32 var_a1;
    s32 var_a1_2;
    s32 var_a1_3;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 temp_v1;
    s32 var_s0;
    Gfx *temp_v0;
    Gfx *temp_v0_2;

    sp44 = 0xBA001402;
    sp4C = 0xB900031D;
    temp_v0 = D_8037A174;
    sp54 = 0x504240;
    temp_v0[0].words.w0 = 0xE7000000;
    temp_v0[0].words.w1 = 0;
    temp_v0[1].words.w1 = 0;
    temp_v0[1].words.w0 = 0xBA001402;
    temp_v0[2].words.w0 = 0xB900031D;
    D_8037A174 = temp_v0 + 6;
    temp_v0[3].words.w0 = 0xFCFFFFFF;
    temp_v0[3].words.w1 = 0xFFFCF279;
    temp_v0[4].words.w0 = 0xBA001301;
    temp_v0[4].words.w1 = 0;
    temp_v0[2].words.w1 = 0x504240;
    temp_v0[5].words.w0 = 0xBA001001;
    D_8037A174 = temp_v0 + 8;
    temp_v0[5].words.w1 = 0;
    temp_v0[6].words.w0 = 0xBA000C02;
    temp_v0[6].words.w1 = 0;
    temp_v0[7].words.w0 = 0xBA000903;
    temp_v0[7].words.w1 = 0xC00;
    temp_v0[8].words.w0 = 0xBA000E02;
    temp_v0[8].words.w1 = 0;
    D_8037A174 = temp_v0 + 9;
    gfxAppendFilledRect(&D_8037A174, 0x5D, 0x52, 0x86, 0x4C, 0, 0, 0, 0xAF);
    temp_v0_2 = D_8037A174;
    temp_v0_2[0].words.w0 = 0xE7000000;
    temp_v0_2[0].words.w1 = 0;
    temp_v0_2[1].words.w0 = 0xBA001402;
    temp_v0_2[1].words.w1 = 0;
    temp_v0_2[2].words.w0 = 0xB900031D;
    temp_v0_2[2].words.w1 = 0x504240;
    temp_v0_2[8].words.w1 = 0x8000;
    temp_v0_2[3].words.w0 = 0xFCFFFFFF;
    temp_v0_2[3].words.w1 = 0xFFFCF279;
    temp_v0_2[4].words.w0 = 0xBA001301;
    temp_v0_2[4].words.w1 = 0;
    temp_v0_2[5].words.w0 = 0xBA001001;
    temp_v0_2[5].words.w1 = 0;
    temp_v0_2[6].words.w0 = 0xBA000C02;
    temp_v0_2[6].words.w1 = 0;
    temp_v0_2[7].words.w0 = 0xBA000903;
    temp_v0_2[7].words.w1 = 0xC00;
    temp_v0_2[8].words.w0 = 0xBA000E02;
    temp_v0_2[9].words.w0 = 0xFD100000;
    D_8037A174 = temp_v0_2 + 11;
    temp_v0_2[9].words.w1 = (u32) (D_auto_8037FD8C + ((u8 *)&D_auto_8037FD8C - 0xC));
    temp_v0_2[10].words.w0 = 0xE8000000;
    temp_v0_2[11].words.w1 = 0x07000000;
    temp_v0_2[12].words.w0 = 0xE6000000;
    temp_v0_2[10].words.w1 = 0;
    temp_v0_2[11].words.w0 = 0xF5000100;
    temp_v0_2[12].words.w1 = 0;
    temp_v0_2[13].words.w0 = 0xF0000000;
    temp_v0_2[13].words.w1 = 0x073FC000;
    temp_v0_2[14].words.w0 = 0xE7000000;
    temp_v0_2[14].words.w1 = 0;
    D_8037A174 = temp_v0_2 + 15;
    gfxDrawTextureTileScaled(&D_8037A174, D_auto_8037FD8C + ((u8 *)&D_auto_8037FD8C + 0x1F4), 2, 1, 0x86, 0x4C, 0x20, 0x20, 0x5D, 0x52, 0x86, 0x4C, 0, 0, D_80075074, D_80075074);
    gfxSetTextRenderState(&D_8037A174);
    tableSelectIndex(2);
    var_a0 = 0x50;
    if (D_801416EC == 1) {
        var_a0 = 0xE6;
        var_a1 = 0xAA;
    } else {
        var_a1 = 0;
    }
    textSetColor(var_a0, var_a1, 0, 0xFF);
    textSetPosition(0x63, 0x72);
    textDrawStringCentered(&D_8037A174, &D_80075054, 0x5D, 0xE3);
    var_a0_2 = 0x50;
    if (D_801416EC == 2) {
        var_a0_2 = 0xE6;
        var_a1_2 = 0xAA;
    } else {
        var_a1_2 = 0;
    }
    textSetColor(var_a0_2, var_a1_2, 0, 0xFF);
    textSetPosition(0x63, 0x8A);
    textDrawStringCentered(&D_8037A174, &D_auto_8007505C, 0x5D, 0xE3);
    var_a0_3 = 0x50;
    if (D_801416EC == 0) {
        var_a0_3 = 0xE6;
        var_a1_3 = 0xAA;
    } else {
        var_a1_3 = 0;
    }
    textSetColor(var_a0_3, var_a1_3, 0, 0xFF);
    textSetPosition(0x63, 0x5A);
    textDrawStringCentered(&D_8037A174, &D_80075068, 0x5D, 0xE3);
    temp_v0_3 = menuRepeatUpdate(0, 0);
    if (temp_v0_3 & 0x10) {
        switch (D_801416EC) {
        case 1:
            D_auto_80125799 = 1;
            D_auto_80125798 = 1;
            if (D_80134E64 == 0) {
                counter803C4D70Increment();
            }
            break;
        case 2:
            D_801B4AE0 = 2;
            D_auto_80125798 = 1;
            break;
        }
        var_s0 = 0;
        temp_v0_4 = playerGetCount();
        if (temp_v0_4 > 0) {
loop_17:
            (*(s8 *)((u8 *)(playerGetRecord(var_s0 & 0xFFFF)) + 0x14)) = 0;
            var_s0 += 1;
            if ((var_s0 & 0xFFFF) < temp_v0_4) {
                goto loop_17;
            }
        }
    } else {
        temp_v1 = D_801416EC + (((temp_v0_3 & 8) != 0) - (temp_v0_3 & 1));
        D_801416EC = temp_v1;
        if (temp_v1 >= 3) {
            D_801416EC = 0;
        }
        if (D_801416EC < 0) {
            D_801416EC = 2;
        }
    }
}

#include "shared/bt_unit.h"
#include "shared/bt_player.h"
#include "shared/bt_span_1000_code_8007a470.h"

void hudDrawPlayerMarkers(s32 views) {
    s32 i, j, k, players, x, y;
    PlayerRecord *player;
    CombatUnit *unit;
    EffectContact *contact;
    f32 point[3], screen[3];
    u8 *texture = (u8 *)&D_auto_8037FD80 + D_auto_8037FD90;

    gDPLoadTextureTile(D_8037A174++, texture, G_IM_FMT_IA, G_IM_SIZ_16b, 5, 5,
                       0, 0, 5, 5, 0, G_TX_CLAMP, G_TX_CLAMP, 0, 0, 0, 0);
    gDPSetRenderMode(D_8037A174++, 0x504240, 0);
    gDPSetCombine(D_8037A174++, 0x119623, 0xFF2FFFFF);
    gDPSetTextureLUT(D_8037A174++, G_TT_NONE);
    gameModeGet();
    players = playerGetCount();
    for (i = 0; i < views; i++) {
        if (!D_auto_8037A150[i]) {
            continue;
        }
        player = playerGetRecord(i);
        contact = (EffectContact *)player->value0EC;
        if (contact->header.kind || !(contact->unit->flags & 0x80)) {
            continue;
        }
        gSPDisplayList(D_8037A174++, player->value0F4);
        if (gameStateModeIs3To6()) {
            gDPSetPrimColor(D_8037A174++, 1, 1, D_auto_8014160F[0], D_auto_8014160F[1], D_auto_8014160F[2], 255);
        }
        for (j = 0; j < players; j++) {
            if (i == j) {
                continue;
            }
            player = playerGetRecord(j);
            if (!gameStateModeIs3To6()) {
                gDPSetPrimColor(D_8037A174++, 1, 1, player->value1BC, player->value1BD, player->value1BE, 255);
            }
            for (k = 0; k < 5; k++) {
                unit = unitGetRecord(player->unitIds[k]);
                if (unit->visible && !unit->value0C) {
                    point[0] = unit->position[0];
                    point[1] = D_80075078;
                    point[2] = unit->position[2];
                    if (!playerProjectPointToScreen(point, screen, i)) {
                        x = (s32)screen[0] * 4;
                        y = (s32)screen[1] * 4;
                        gSPTextureRectangle(D_8037A174++, x, y, x + 20, y + 20,
                                            G_TX_RENDERTILE, 0, 0, 1024, 1024);
                    }
                }
            }
        }
    }
    gSPDisplayList(D_8037A174++, D_auto_01000138);
}

s32 gfxDrawTextureTileScaledAlt(Gfx **, void *, s32 *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32);

void hudDrawPlayerStatsPanel(s32 arg0) {
    struct {
        f32 sp40[2];
        f32 sp48;
        u8 reserved4C[4];
        s32 * sp50;
        void * sp54;
        void * sp58;
        void * sp5C;
        u8 reserved60[4];
        s32 sp64;
        u8 reserved68[4];
        s32 sp6C;
        u8 reserved70[4];
        s32 sp74;
        u8 tail[32];
    } local;
    Gfx *temp_a1;
    Gfx *temp_a1_2;
    Gfx *temp_v0_2;
    Gfx *temp_v0_3;
    Gfx *temp_v0_6;
    Gfx *temp_v1_2;
    Gfx *temp_v1_5;
    Gfx *temp_v1_6;
    s32 *var_s3;
    s32 *var_s4;
    s32 *var_s4_2;
    PlayerRecord *temp_s6;
    PlayerRecord *temp_s6_2;
    f32 *temp_v1_3;
    f32 *temp_v1_4;
    f32 temp_f22;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f4_3;
    f32 temp_f4_4;
    f32 var_f2;
    f32 var_f2_2;
    f64 temp_f20;
    f64 temp_f2;
    f64 temp_f2_2;
    f64 temp_f2_3;
    f64 temp_f2_4;
    s16 *temp_s0;
    s32 temp_a0;
    s32 temp_a0_3;
    s32 temp_s0_2;
    s32 temp_s2;
    s32 temp_s2_2;
    s32 temp_v0_4;
    s32 temp_v1;
    s32 var_fp;
    s32 var_s5;
    s32 var_s7;
    s32 var_s7_2;
    s32 var_t0;
    s32 var_t0_2;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v0_3;
    s32 var_v1;
    u32 temp_a0_2;
    u32 temp_v0;
    void *temp_v0_5;
    void *temp_v0_7;
    void *temp_v0_8;

    local.sp54 = &D_auto_801415D0 + 0xC;
    local.sp50 = &D_auto_801415D0;
    local.sp74 = 1;
    local.sp58 = &D_auto_801415D0 + 0x18;
    local.sp5C = &D_auto_801415D0 + 0x24;
    temp_s2 = D_auto_80141560[D_auto_8037A160];
    switch (arg0) {
    case 0:
        local.sp6C = 0x19;
        var_fp = 0xDB - *(s32 *)((u8 *)&D_auto_80141314 + (temp_s2 * 0x28));
        break;
    case 1:
        var_v1 = *(s32 *)((u8 *)&D_auto_80141314 + (temp_s2 * 0x28));
        local.sp6C = 0x19;
block_6:
        var_fp = (s32) (0xF0 - var_v1) / 2;
        break;
    default:
        temp_a0 = temp_s2 * 0x28;
        temp_v0 = 0x140 - *(s32 *)((u8 *)&D_auto_80141310 + temp_a0);
        var_v1 = *(s32 *)((u8 *)&D_auto_80141314 + temp_a0);
        local.sp6C = (s32) (temp_v0 + (temp_v0 >> 0x1F)) >> 1;
        goto block_6;
    }
    if (temp_s2 != 0) {
        temp_v0_2 = D_8037A174;
        D_8037A174 = temp_v0_2 + 8;
        (*(s32 *)((u8 *)(temp_v0_2) + 0x3C)) = 0xC00;
        D_8037A174 = temp_v0_2 + 9;
        (*(s32 *)((u8 *)(temp_v0_2) + 0x44)) = 0x8000;
        D_8037A174 = temp_v0_2 + 10;
        (*(s32 *)((u8 *)(temp_v0_2) + 0x4C)) = -0x42;
        D_8037A174 = temp_v0_2 + 11;
        (*(s32 *)((u8 *)(temp_v0_2) + 0x1C)) = 0xFF2FFFFF;
        (*(s32 *)((u8 *)(temp_v0_2) + 0x50)) = 0xFD100000;
        temp_v0_2->words.w0 = 0xE7000000;
        temp_v0_2->words.w1 = 0;
        (*(s32 *)((u8 *)(temp_v0_2) + 8)) = 0xBA001402;
        (*(s32 *)((u8 *)(temp_v0_2) + 0xC)) = 0;
        (*(s32 *)((u8 *)(temp_v0_2) + 0x10)) = 0xB900031D;
        (*(s32 *)((u8 *)(temp_v0_2) + 0x14)) = 0x504240;
        (*(s32 *)((u8 *)(temp_v0_2) + 0x18)) = 0xFC119623;
        (*(s32 *)((u8 *)(temp_v0_2) + 0x20)) = 0xBA001301;
        (*(s32 *)((u8 *)(temp_v0_2) + 0x24)) = 0;
        (*(s32 *)((u8 *)(temp_v0_2) + 0x28)) = 0xBA001001;
        (*(s32 *)((u8 *)(temp_v0_2) + 0x2C)) = 0;
        (*(s32 *)((u8 *)(temp_v0_2) + 0x30)) = 0xBA000C02;
        (*(s32 *)((u8 *)(temp_v0_2) + 0x34)) = 0;
        (*(s32 *)((u8 *)(temp_v0_2) + 0x38)) = 0xBA000903;
        (*(s32 *)((u8 *)(temp_v0_2) + 0x40)) = 0xBA000E02;
        (*(s32 *)((u8 *)(temp_v0_2) + 0x48)) = 0xFA000101;
        (*(s32 **)((u8 *)(temp_v0_2) + 0x54)) = D_auto_8037A178;
        (*(s32 *)((u8 *)(temp_v0_2) + 0x58)) = 0xE8000000;
        (*(s32 *)((u8 *)(temp_v0_2) + 0x64)) = 0x07000000;
        (*(s32 *)((u8 *)(temp_v0_2) + 0x68)) = 0xE6000000;
        (*(s32 *)((u8 *)(temp_v0_2) + 0x70)) = 0xF0000000;
        temp_v1 = temp_s2 * 0x28;
        (*(s32 *)((u8 *)(temp_v0_2) + 0x5C)) = 0;
        (*(s32 *)((u8 *)(temp_v0_2) + 0x60)) = 0xF5000100;
        (*(s32 *)((u8 *)(temp_v0_2) + 0x6C)) = 0;
        (*(s32 *)((u8 *)(temp_v0_2) + 0x74)) = 0x0703C000;
        (*(s32 *)((u8 *)(temp_v0_2) + 0x78)) = 0xE7000000;
        (*(s32 *)((u8 *)(temp_v0_2) + 0x7C)) = 0;
        D_8037A174 = temp_v0_2 + 16;
        gfxDrawTextureTileScaledAlt(&D_8037A174, D_auto_8037A178 + 0x20, D_auto_8037A178, *(s32 *)((u8 *)&D_auto_80141310 + temp_v1), *(s32 *)((u8 *)&D_auto_80141314 + temp_v1), 0x20, 0x20, local.sp6C, var_fp, *(s32 *)((u8 *)&D_auto_80141310 + temp_v1), *(s32 *)((u8 *)&D_auto_80141314 + temp_v1), 0, 0, D_8007507C, D_8007507C);
    } else {
        temp_v0_3 = D_8037A174;
        temp_v0_3->words.w0 = 0xE7000000;
        temp_v0_3->words.w1 = 0;
        (*(s32 *)((u8 *)(temp_v0_3) + 8)) = 0xBA001402;
        (*(s32 *)((u8 *)(temp_v0_3) + 0xC)) = 0;
        (*(s32 *)((u8 *)(temp_v0_3) + 0x10)) = 0xB900031D;
        (*(s32 *)((u8 *)(temp_v0_3) + 0x14)) = 0x504240;
        (*(s32 *)((u8 *)(temp_v0_3) + 0x18)) = 0xFCFFFFFF;
        (*(s32 *)((u8 *)(temp_v0_3) + 0x1C)) = 0xFFFCF279;
        (*(s32 *)((u8 *)(temp_v0_3) + 0x20)) = 0xBA001301;
        (*(s32 *)((u8 *)(temp_v0_3) + 0x24)) = 0;
        (*(s32 *)((u8 *)(temp_v0_3) + 0x28)) = 0xBA001001;
        (*(s32 *)((u8 *)(temp_v0_3) + 0x2C)) = 0;
        (*(s32 *)((u8 *)(temp_v0_3) + 0x30)) = 0xBA000C02;
        (*(s32 *)((u8 *)(temp_v0_3) + 0x34)) = 0;
        (*(s32 *)((u8 *)(temp_v0_3) + 0x38)) = 0xBA000903;
        (*(s32 *)((u8 *)(temp_v0_3) + 0x3C)) = 0xC00;
        (*(s32 *)((u8 *)(temp_v0_3) + 0x40)) = 0xBA000E02;
        (*(s32 *)((u8 *)(temp_v0_3) + 0x44)) = 0;
        D_8037A174 = temp_v0_3 + 9;
        gfxAppendFilledRect(&D_8037A174, local.sp6C, var_fp, D_auto_80141310, D_auto_80141314, 0x20, 0x20, 0x20, 0x80);
    }
    local.sp64 = playerGetCount();
    if ((temp_s2 != 0) && ((temp_v1_2 = D_8037A174, D_8037A174 = temp_v1_2 + 1, temp_v1_2->words.w0 = 0xB900031D, temp_v1_2->words.w1 = 0x0F0A4000, D_8037A174 = temp_v1_2 + 2, (*(s32 *)((u8 *)(temp_v1_2) + 8)) = 0xFCFFFFFF, (*(s32 *)((u8 *)(temp_v1_2) + 0xC)) = 0xFFFCF279, temp_a0_2 = gameGetCurrentState()->unk0, (((temp_a0_2 == 0) | (temp_a0_2 == 3)) != 0)) || (((temp_a0_2 == 6) | (temp_a0_2 == 4)) != 0))) {
        var_s7 = 0;
        if (local.sp64 > 0) {
            do {
                temp_s6 = playerGetRecord(var_s7 & 0xFFFF);
                if (D_80134E5C == 0) {
                    var_s4 = &D_auto_80141600;
                    if (temp_s6->isAi != 0) {
                        var_s4 = &D_auto_80141600 + 3;
                    }
                } else {
                    temp_v1_3 = &(&local.sp40[0])[temp_s6->soundClass];
                    var_s4 = (*(s32 **)((u8 *)(temp_v1_3) + 0x10));
                    (*(s32 **)((u8 *)(temp_v1_3) + 0x10)) = (s32 *) (var_s4 + 3);
                }
                temp_a0_3 = temp_s6->pointId;
                if ((temp_a0_3 != 0) && ((var_v0 = var_s7 & 0xFFFF, (effectListCount((struct L *)temp_a0_3) == 0)) || (var_v0 = var_s7 & 0xFFFF, ((((u32) D_801B4AA0 >> 3) & 3) != 0)))) {
                    temp_v0_4 = (D_801260A0[var_v0] * 2) + (temp_s2 * 0x28);
                    gfxAppendFilledRect(&D_8037A174, local.sp6C + *(u8 *)((u8 *)&D_auto_80141328 + temp_v0_4), var_fp + *(u8 *)((u8 *)&D_auto_80141329 + temp_v0_4), 4, 4, (s32) (*(u8 *)((u8 *)(var_s4) + 0)), (s32) (*(u8 *)((u8 *)(var_s4) + 1)), (s32) (*(u8 *)((u8 *)(var_s4) + 2)), 0xFF);
                }
                var_s7 += 1;
            } while ((var_s7 & 0xFFFF) < local.sp64);
        }
    }
    local.sp54 = &D_auto_801415D0 + 0xC;
    local.sp50 = &D_auto_801415D0;
    local.sp58 = &D_auto_801415D0 + 0x18;
    local.sp5C = &D_auto_801415D0 + 0x24;
    if (gameStateModeIs3To6() != 0) {
        temp_v0_5 = unitGetRecord(playerGetRecord(0U)->selectedUnit);
        if (temp_v0_5 == NULL) {
            local.sp74 = 0;
        } else {
            local.sp74 = (*(u16 *)((u8 *)(temp_v0_5) + 0x14)) & 0x80;
        }
    }
    temp_v0_6 = D_8037A174;
    D_8037A174 = temp_v0_6 + 1;
    temp_v0_6->words.w0 = 0xFD700000;
    temp_v0_6->words.w1 = (u32) &D_auto_80141148;
    D_8037A174 = temp_v0_6 + 2;
    (*(s32 *)((u8 *)(temp_v0_6) + 8)) = 0xF5700000;
    D_8037A174 = temp_v0_6 + 3;
    (*(s32 *)((u8 *)(temp_v0_6) + 0x10)) = 0xE6000000;
    D_8037A174 = temp_v0_6 + 4;
    (*(s32 *)((u8 *)(temp_v0_6) + 0x18)) = 0xF3000000;
    D_8037A174 = temp_v0_6 + 5;
    (*(s32 *)((u8 *)(temp_v0_6) + 0x20)) = 0xE7000000;
    D_8037A174 = temp_v0_6 + 6;
    (*(s32 *)((u8 *)(temp_v0_6) + 0x2C)) = 0x200;
    D_8037A174 = temp_v0_6 + 7;
    (*(s32 *)((u8 *)(temp_v0_6) + 0xC)) = 0x07000200;
    (*(s32 *)((u8 *)(temp_v0_6) + 0x14)) = 0;
    (*(s32 *)((u8 *)(temp_v0_6) + 0x1C)) = 0x070DF800;
    (*(s32 *)((u8 *)(temp_v0_6) + 0x24)) = 0;
    (*(s32 *)((u8 *)(temp_v0_6) + 0x28)) = 0xF5680200;
    (*(s32 *)((u8 *)(temp_v0_6) + 0x30)) = 0xF2000000;
    (*(s32 *)((u8 *)(temp_v0_6) + 0x34)) = 0x1C0DC;
    (*(s32 *)((u8 *)(temp_v0_6) + 0x38)) = 0xB900031D;
    (*(s32 *)((u8 *)(temp_v0_6) + 0x3C)) = 0x504240;
    (*(s32 *)((u8 *)(temp_v0_6) + 0x40)) = 0xFC119623;
    (*(s32 *)((u8 *)(temp_v0_6) + 0x44)) = 0xFF2FFFFF;
    (*(s32 *)((u8 *)(temp_v0_6) + 0x48)) = 0xBA000E02;
    (*(s32 *)((u8 *)(temp_v0_6) + 0x4C)) = 0;
    D_8037A174 = temp_v0_6 + 10;
    var_s7_2 = 0;
    if (local.sp64 > 0) {
        temp_s2_2 = temp_s2 * 0x28;
        temp_f20 = D_auto_80075080;
        temp_f22 = D_auto_80075088;
        do {
            temp_s6_2 = playerGetRecord(var_s7_2 & 0xFFFF);
            if (D_80134E5C == 0) {
                var_s4_2 = &D_auto_80141600;
                var_s5 = 0;
                if (temp_s6_2->isAi != 0) {
                    var_s4_2 = &D_auto_80141600 + 3;
                    goto block_38;
                }
                goto block_64;
            }
            temp_v1_4 = &(&local.sp40[0])[temp_s6_2->soundClass];
            var_s4_2 = (*(s32 **)((u8 *)(temp_v1_4) + 0x10));
            (*(s32 **)((u8 *)(temp_v1_4) + 0x10)) = (s32 *) (var_s4_2 + 3);
block_38:
            var_s5 = 0;
            if (temp_s6_2->isAi != 0) {
                var_v0_2 = 0 & 0xFFFF;
                do {
                    temp_v0_7 = unitGetRecord(temp_s6_2->unitIds[var_v0_2]);
                    if (((*(u8 *)((u8 *)(temp_v0_7) + 0)) != 0) && ((*(u8 *)((u8 *)(temp_v0_7) + 1)) != 0)) {
                        if ((*(s32 *)((u8 *)(temp_v0_7) + 0x98)) != 0) {
                            if (!(D_801B4AA0 & 3)) {
                                temp_v1_5 = D_8037A174;
                                temp_v1_5->words.w0 = 0xB900031D;
                                temp_v1_5->words.w1 = 0x504240;
                                (*(s32 *)((u8 *)(temp_v1_5) + 8)) = 0xFC119623;
                                (*(s32 *)((u8 *)(temp_v1_5) + 0xC)) = 0xFF2FFFFF;
                                (*(s32 *)((u8 *)(temp_v1_5) + 0x10)) = 0xBA000E02;
                                (*(s32 *)((u8 *)(temp_v1_5) + 0x14)) = 0;
                                temp_f4 = *(f32 *)((u8 *)&D_auto_80141320 + temp_s2_2);
                                D_8037A174 = temp_v1_5 + 3;
                                if (temp_f4 < 0.0f) {
                                    local.sp40[0] = (f32) ((s32) *(s32 *)((u8 *)&D_auto_80141310 + temp_s2_2) / 2) * ((*(f32 *)((u8 *)(temp_v0_7) + 0x2C)) / temp_f4);
                                    local.sp48 = (f32) ((s32) *(s32 *)((u8 *)&D_auto_80141314 + temp_s2_2) / 2) * ((*(f32 *)((u8 *)(temp_v0_7) + 0x24)) / *(f32 *)((u8 *)&D_auto_80141324 + temp_s2_2));
                                    temp_f2 = (f64) (*(f32 *)((u8 *)(temp_v0_7) + 0x34)) * D_80075090;
                                    if (temp_f20 <= temp_f2) {
                                        var_t0 = (s32) (temp_f2 - temp_f20) | (s32) &D_auto_80005000;
                                    } else {
                                        var_t0 = 0x5000 + (s32)temp_f2;
                                    }
                                } else {
                                    local.sp40[0] = (f32) ((s32) *(s32 *)((u8 *)&D_auto_80141310 + temp_s2_2) / 2) * ((*(f32 *)((u8 *)(temp_v0_7) + 0x24)) / temp_f4);
                                    local.sp48 = (f32) ((s32) *(s32 *)((u8 *)&D_auto_80141314 + temp_s2_2) / 2) * ((*(f32 *)((u8 *)(temp_v0_7) + 0x2C)) / *(f32 *)((u8 *)&D_auto_80141324 + temp_s2_2));
                                    temp_f2_2 = (f64) (*(f32 *)((u8 *)(temp_v0_7) + 0x34)) * D_auto_80075098;
                                    if (temp_f20 <= temp_f2_2) {
                                        var_t0 = (s32) (temp_f2_2 - temp_f20) | (s32) &D_auto_7FFF9000;
                                    } else {
                                        var_t0 = (s32) temp_f2_2 - 0x7000;
                                    }
                                }
                                temp_a1 = D_8037A174;
                                D_8037A174 = temp_a1 + 1;
                                temp_a1->words.w0 = 0xFA000101;
                                temp_a1->words.w1 = ((*(u8 *)((u8 *)(var_s4_2) + 0)) << 0x18) | ((*(u8 *)((u8 *)(var_s4_2) + 1)) << 0x10) | ((*(u8 *)((u8 *)(var_s4_2) + 2)) << 8) | 0xFF;
                                (*(s32 *)((u8 *)(temp_a1) + 8)) = (s32) ((((((s32) ((f32) (local.sp6C + *(s32 *)((u8 *)&D_auto_80141318 + temp_s2_2)) + local.sp40[0]) + 4) * 4) & 0xFFF) << 0xC) | (((((s32) (((f32) (var_fp + *(s32 *)((u8 *)&D_auto_8014131C + temp_s2_2)) + local.sp48) - temp_f22) + 7) * 4) & 0xFFF) | 0xE4000000));
                                D_8037A174 = temp_a1 + 4;
                                (*(s32 *)((u8 *)(temp_a1) + 0x10)) = 0xB4000000;
                                (*(s32 *)((u8 *)(temp_a1) + 0x14)) = (s32) ((((u32) (var_t0 & 0xFFFF) >> 0xD) * 0xE0) & 0xFFFF);
                                (*(s32 *)((u8 *)(temp_a1) + 0x18)) = 0xB3000000;
                                (*(s32 *)((u8 *)(temp_a1) + 0x1C)) = 0x04000400;
                                (*(s32 *)((u8 *)(temp_a1) + 0xC)) = (s32) ((((((s32) ((f32) (local.sp6C + *(s32 *)((u8 *)&D_auto_80141318 + temp_s2_2)) + local.sp40[0]) - 3) * 4) & 0xFFF) << 0xC) | (((s32) (((f32) (var_fp + *(s32 *)((u8 *)&D_auto_8014131C + temp_s2_2)) + local.sp48) - temp_f22) * 4) & 0xFFF));
                            } else {
                                goto block_57;
                            }
                        } else {
block_57:
                            if (((*(s32 *)((u8 *)(temp_v0_7) + 0x98)) == 0) & (local.sp74 != 0)) {
                                temp_f4_2 = *(f32 *)((u8 *)&D_auto_80141320 + temp_s2_2);
                                if (temp_f4_2 < 0.0f) {
                                    local.sp40[0] = (f32) ((s32) *(s32 *)((u8 *)&D_auto_80141310 + temp_s2_2) / 2) * ((*(f32 *)((u8 *)(temp_v0_7) + 0x2C)) / temp_f4_2);
                                    var_f2 = (*(f32 *)((u8 *)(temp_v0_7) + 0x24));
                                } else {
                                    local.sp40[0] = (f32) ((s32) *(s32 *)((u8 *)&D_auto_80141310 + temp_s2_2) / 2) * ((*(f32 *)((u8 *)(temp_v0_7) + 0x24)) / temp_f4_2);
                                    var_f2 = (*(f32 *)((u8 *)(temp_v0_7) + 0x2C));
                                }
                                local.sp48 = (f32) ((s32) *(s32 *)((u8 *)&D_auto_80141314 + temp_s2_2) / 2) * (var_f2 / *(f32 *)((u8 *)&D_auto_80141324 + temp_s2_2));
                                gfxAppendFilledRect(&D_8037A174, (s32) ((f32) (local.sp6C + *(s32 *)((u8 *)&D_auto_80141318 + temp_s2_2)) + local.sp40[0]) - 1, (s32) (((f32) (var_fp + *(s32 *)((u8 *)&D_auto_8014131C + temp_s2_2)) + local.sp48) - D_auto_800750A0), 2, 2, (s32) (*(u8 *)((u8 *)(var_s4_2) + 0)), (s32) (*(u8 *)((u8 *)(var_s4_2) + 1)), (s32) (*(u8 *)((u8 *)(var_s4_2) + 2)), 0xFF);
                            }
                        }
                    }
                    var_s5 += 1;
                    var_v0_2 = var_s5 & 0xFFFF;
                } while ((u32) (var_s5 & 0xFFFF) < 5U);
            } else {
block_64:
                var_v0_3 = 0 & 0xFFFF;
                do {
                    temp_s0 = &temp_s6_2->unitIds[var_v0_3];
                    temp_v0_8 = unitGetRecord(*temp_s0);
                    if (((*(u8 *)((u8 *)(temp_v0_8) + 0)) != 0) && ((*(u8 *)((u8 *)(temp_v0_8) + 1)) != 0) && (((*(s32 *)((u8 *)(temp_v0_8) + 0x98)) == 0) || !(D_801B4AA0 & 3))) {
                        var_s3 = var_s4_2;
                        if (*temp_s0 == temp_s6_2->selectedUnit) {
                            if (((*(s32 *)((u8 *)(temp_v0_8) + 0xC)) <= 0) || (gameModeGet() == 1) || ((*(s32 *)((u8 *)(temp_v0_8) + 8)) != 0) || ((*(s32 *)((u8 *)(temp_v0_8) + 0x98)) != 0) || (D_80134E68 != 0)) {
                                if ((*(s32 *)((u8 *)(temp_v0_8) + 0x10)) != 0) {
                                    if (!(D_801B4AA0 & 0x1F)) {
                                        goto block_78;
                                    }
                                } else {
block_78:
                                    temp_v1_6 = D_8037A174;
                                    temp_v1_6->words.w0 = 0xB900031D;
                                    temp_v1_6->words.w1 = 0x504240;
                                    (*(s32 *)((u8 *)(temp_v1_6) + 8)) = 0xFC119623;
                                    (*(s32 *)((u8 *)(temp_v1_6) + 0xC)) = 0xFF2FFFFF;
                                    (*(s32 *)((u8 *)(temp_v1_6) + 0x10)) = 0xBA000E02;
                                    (*(s32 *)((u8 *)(temp_v1_6) + 0x14)) = 0;
                                    temp_f4_3 = *(f32 *)((u8 *)&D_auto_80141320 + temp_s2_2);
                                    D_8037A174 = temp_v1_6 + 3;
                                    if (temp_f4_3 < 0.0f) {
                                        local.sp40[0] = (f32) ((s32) *(s32 *)((u8 *)&D_auto_80141310 + temp_s2_2) / 2) * ((*(f32 *)((u8 *)(temp_v0_8) + 0x2C)) / temp_f4_3);
                                        local.sp48 = (f32) ((s32) *(s32 *)((u8 *)&D_auto_80141314 + temp_s2_2) / 2) * ((*(f32 *)((u8 *)(temp_v0_8) + 0x24)) / *(f32 *)((u8 *)&D_auto_80141324 + temp_s2_2));
                                        temp_f2_3 = (f64) (*(f32 *)((u8 *)(temp_v0_8) + 0x34)) * D_800750A8;
                                        if (temp_f20 <= temp_f2_3) {
                                            var_t0_2 = (s32) (temp_f2_3 - temp_f20) | (s32) &D_auto_80005000;
                                        } else {
                                            var_t0_2 = 0x5000 + (s32)temp_f2_3;
                                        }
                                    } else {
                                        local.sp40[0] = (f32) ((s32) *(s32 *)((u8 *)&D_auto_80141310 + temp_s2_2) / 2) * ((*(f32 *)((u8 *)(temp_v0_8) + 0x24)) / temp_f4_3);
                                        local.sp48 = (f32) ((s32) *(s32 *)((u8 *)&D_auto_80141314 + temp_s2_2) / 2) * ((*(f32 *)((u8 *)(temp_v0_8) + 0x2C)) / *(f32 *)((u8 *)&D_auto_80141324 + temp_s2_2));
                                        temp_f2_4 = (f64) (*(f32 *)((u8 *)(temp_v0_8) + 0x34)) * D_auto_800750B0;
                                        if (temp_f20 <= temp_f2_4) {
                                            var_t0_2 = (s32) (temp_f2_4 - temp_f20) | (s32) &D_auto_7FFF9000;
                                        } else {
                                            var_t0_2 = (s32) temp_f2_4 - 0x7000;
                                        }
                                    }
                                    temp_a1_2 = D_8037A174;
                                    D_8037A174 = temp_a1_2 + 1;
                                    temp_a1_2->words.w0 = 0xFA000101;
                                    temp_a1_2->words.w1 = ((*(u8 *)((u8 *)(var_s4_2) + 0)) << 0x18) | ((*(u8 *)((u8 *)(var_s4_2) + 1)) << 0x10) | ((*(u8 *)((u8 *)(var_s4_2) + 2)) << 8) | 0xFF;
                                    (*(s32 *)((u8 *)(temp_a1_2) + 8)) = (s32) ((((((s32) ((f32) (local.sp6C + *(s32 *)((u8 *)&D_auto_80141318 + temp_s2_2)) + local.sp40[0]) + 4) * 4) & 0xFFF) << 0xC) | (((((s32) (((f32) (var_fp + *(s32 *)((u8 *)&D_auto_8014131C + temp_s2_2)) + local.sp48) - temp_f22) + 7) * 4) & 0xFFF) | 0xE4000000));
                                    D_8037A174 = temp_a1_2 + 4;
                                    (*(s32 *)((u8 *)(temp_a1_2) + 0x10)) = 0xB4000000;
                                    (*(s32 *)((u8 *)(temp_a1_2) + 0x14)) = (s32) ((((u32) (var_t0_2 & 0xFFFF) >> 0xD) * 0xE0) & 0xFFFF);
                                    (*(s32 *)((u8 *)(temp_a1_2) + 0x18)) = 0xB3000000;
                                    (*(s32 *)((u8 *)(temp_a1_2) + 0x1C)) = 0x04000400;
                                    (*(s32 *)((u8 *)(temp_a1_2) + 0xC)) = (s32) ((((((s32) ((f32) (local.sp6C + *(s32 *)((u8 *)&D_auto_80141318 + temp_s2_2)) + local.sp40[0]) - 3) * 4) & 0xFFF) << 0xC) | (((s32) (((f32) (var_fp + *(s32 *)((u8 *)&D_auto_8014131C + temp_s2_2)) + local.sp48) - temp_f22) * 4) & 0xFFF));
                                }
                            }
                        } else {
                            temp_s0_2 = D_801B4AA8 - (*(s32 *)((u8 *)(temp_v0_8) + 0x4B8));
                            if ((gameStateModeIs3To6() != 0) && (temp_s0_2 < 0x1E)) {
                                if (!(temp_s0_2 & 2)) {
                                    var_s3 = &D_auto_80141606;
                                    goto block_94;
                                }
                            } else {
block_94:
                                temp_f4_4 = *(f32 *)((u8 *)&D_auto_80141320 + temp_s2_2);
                                if (temp_f4_4 < 0.0f) {
                                    local.sp40[0] = (f32) ((s32) *(s32 *)((u8 *)&D_auto_80141310 + temp_s2_2) / 2) * ((*(f32 *)((u8 *)(temp_v0_8) + 0x2C)) / temp_f4_4);
                                    var_f2_2 = (*(f32 *)((u8 *)(temp_v0_8) + 0x24));
                                } else {
                                    local.sp40[0] = (f32) ((s32) *(s32 *)((u8 *)&D_auto_80141310 + temp_s2_2) / 2) * ((*(f32 *)((u8 *)(temp_v0_8) + 0x24)) / temp_f4_4);
                                    var_f2_2 = (*(f32 *)((u8 *)(temp_v0_8) + 0x2C));
                                }
                                local.sp48 = (f32) ((s32) *(s32 *)((u8 *)&D_auto_80141314 + temp_s2_2) / 2) * (var_f2_2 / *(f32 *)((u8 *)&D_auto_80141324 + temp_s2_2));
                                gfxAppendFilledRect(&D_8037A174, (s32) ((f32) (local.sp6C + *(s32 *)((u8 *)&D_auto_80141318 + temp_s2_2)) + local.sp40[0]) - 1, (s32) (((f32) (var_fp + *(s32 *)((u8 *)&D_auto_8014131C + temp_s2_2)) + local.sp48) - D_auto_800750B8), 2, 2, (s32) (*(u8 *)((u8 *)(var_s3) + 0)), (s32) (*(u8 *)((u8 *)(var_s3) + 1)), (s32) (*(u8 *)((u8 *)(var_s3) + 2)), 0xFF);
                            }
                        }
                    }
                    var_s5 += 1;
                    var_v0_3 = var_s5 & 0xFFFF;
                } while ((u32) (var_s5 & 0xFFFF) < 5U);
            }
            var_s7_2 += 1;
        } while ((var_s7_2 & 0xFFFF) < local.sp64);
    }
}

void hudDrawCornerMessage(s32 arg0, u32 arg1, s32 arg2, s32 arg3) {
    s32 var_s3;
    s32 var_s4;
    s32 temp_s0;
    s32 var_a1;
    s32 var_s1;

    var_s3 = 0xF;
    var_s4 = 0x131;
    var_s1 = 0x78;
    switch (arg2) {
    case 1:
        var_s1 = 0xB4;
        if (arg1 == 0) {
            var_s1 = 0x3C;
        }
        break;
    case 2:
        switch (arg1) {
        case 0:
            var_s1 = 0x3C;
            break;
        default:
            if (arg1 == arg2) {
                var_s1 = 0xAA;
block_22:
                var_s3 = 0xA0;
            }
            break;
        case 1:
            var_s1 = 0xAA;
            var_s4 = 0xA0;
            break;
        }
        break;
    case 3:
        var_s1 = 0xAA;
        if (arg1 < 2U) {
            var_s1 = 0x3C;
        }
        if (((arg1 == 0) | (arg1 == 2)) != 0) {
            var_s4 = 0xA0;
        } else {
            goto block_22;
        }
        break;
    }
    gfxSetTextRenderState(&D_8037A174);
    tableSelectIndex(4);
    textSetPosition(0, var_s1);
    textSetColor(0xFF, 0xFF, 0xFF, 0xB4);
    if (arg0 == 0x27) {
        textDrawStringCentered(&D_8037A174, arg3 + 0x220, var_s3, var_s4);
        textSetPosition(0, var_s1 + 0xA);
        var_a1 = arg3 + 0x240;
    } else {
        temp_s0 = arg0 * 4;
        textDrawStringCentered(&D_8037A174, *(&D_auto_80126154 + temp_s0), var_s3, var_s4);
        textSetPosition(0, var_s1 + 0xA);
        var_a1 = *(&D_auto_801261EC + temp_s0);
    }
    textDrawStringCentered(&D_8037A174, var_a1, var_s3, var_s4);
}

void hudDrawStatusPanelTitled(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 sp44;
    s32 var_f20;
    s32 temp_s5;
    s32 temp_s6;
    s32 var_v0;
    s32 var_v0_2;
    Gfx *temp_t0;
    Gfx *temp_v0;
    Gfx *temp_v0_2;
    Gfx *temp_v0_3;
    Gfx *temp_v0_4;
    Gfx *temp_v0_5;
    Gfx *temp_v0_6;

    if (arg3 != 0) {
        var_v0 = 0x96;
    } else {
        var_v0 = 0x5F;
    }
    gfxAppendFilledRect(&D_8037A174, arg0, arg1, 0x108, var_v0, 0, 0, 0, 0x80);
    gfxSetTextRenderState(&D_8037A174);
    tableSelectIndex(2);
    textSetPosition(0, arg1 + 5);
    if (arg2 != 0) {
        textDrawStringCentered(&D_8037A174, &D_800750BC, 0, 0x140);
    }
    tableSelectIndex(4);
    temp_t0 = D_8037A174;
    D_8037A174 = temp_t0 + 2;
    temp_t0[0].words.w0 = 0xFCFFFFFF;
    temp_t0[0].words.w1 = 0xFFFCF279;
    temp_t0[1].words.w0 = 0xBA000E02;
    temp_t0[1].words.w1 = 0x8000;
    if (arg3 != 0) {
        temp_t0[2].words.w0 = 0xFD100000;
        var_f20 = D_800750CC;
        temp_t0[3].words.w0 = 0xE8000000;
        temp_t0[4].words.w1 = 0x07000000;
        temp_t0[5].words.w0 = 0xE6000000;
        temp_t0[6].words.w0 = 0xF0000000;
        temp_t0[7].words.w0 = 0xE7000000;
        temp_t0[3].words.w1 = 0;
        temp_t0[4].words.w0 = 0xF5000100;
        temp_t0[5].words.w1 = 0;
        temp_t0[6].words.w1 = 0x073FC000;
        temp_t0[7].words.w1 = 0;
        temp_t0[2].words.w1 = (u32) (D_auto_80382D98 + (u8 *)&D_auto_80382D80);
        D_8037A174 = temp_t0 + 8;
        gfxDrawTextureTileScaled(&D_8037A174, D_auto_80382D98 + (u8 *)&D_auto_80382F80, 2, 1, 0x108, 4, 0x20, 0x20, arg0, arg1, 0x108, 4, 0, 0, var_f20, var_f20);
        temp_v0 = D_8037A174;
        temp_v0[0].words.w0 = 0xFD100000;
        temp_v0[1].words.w0 = 0xE8000000;
        temp_v0[2].words.w1 = 0x07000000;
        temp_v0[3].words.w0 = 0xE6000000;
        temp_v0[4].words.w0 = 0xF0000000;
        temp_v0[5].words.w0 = 0xE7000000;
        temp_v0[1].words.w1 = 0;
        temp_v0[2].words.w0 = 0xF5000100;
        temp_v0[3].words.w1 = 0;
        temp_v0[4].words.w1 = 0x073FC000;
        temp_v0[5].words.w1 = 0;
        temp_v0[0].words.w1 = (u32) (D_auto_80382D88 + (u8 *)&D_auto_80382D80);
        temp_s6 = arg1 + 4;
        D_8037A174 = temp_v0 + 6;
        gfxDrawTextureTileScaled(&D_8037A174, D_auto_80382D88 + (u8 *)&D_auto_80382F80, 2, 1, 4, 0x96, 0x20, 0x20, arg0, temp_s6, 4, 0x96, 0, 0, var_f20, var_f20);
        temp_v0_2 = D_8037A174;
        temp_v0_2[0].words.w0 = 0xFD100000;
        temp_v0_2[1].words.w0 = 0xE8000000;
        temp_v0_2[2].words.w1 = 0x07000000;
        temp_v0_2[3].words.w0 = 0xE6000000;
        temp_v0_2[4].words.w0 = 0xF0000000;
        temp_v0_2[5].words.w0 = 0xE7000000;
        temp_v0_2[1].words.w1 = 0;
        temp_v0_2[2].words.w0 = 0xF5000100;
        temp_v0_2[3].words.w1 = 0;
        temp_v0_2[4].words.w1 = 0x073FC000;
        temp_v0_2[5].words.w1 = 0;
        temp_v0_2[0].words.w1 = (u32) (D_auto_80382D90 + (u8 *)&D_auto_80382D80);
        D_8037A174 = temp_v0_2 + 6;
        gfxDrawTextureTileScaled(&D_8037A174, D_auto_80382D90 + (u8 *)&D_auto_80382F80, 2, 1, 4, 0x96, 0x20, 0x20, arg0 + 0x104, temp_s6, 4, 0x96, 0, 0, var_f20, var_f20);
        temp_v0_3 = D_8037A174;
        temp_v0_3[0].words.w0 = 0xFD100000;
        temp_v0_3[1].words.w0 = 0xE8000000;
        temp_v0_3[2].words.w1 = 0x07000000;
        temp_v0_3[3].words.w0 = 0xE6000000;
        temp_v0_3[4].words.w0 = 0xF0000000;
        temp_v0_3[5].words.w0 = 0xE7000000;
        temp_v0_3[1].words.w1 = 0;
        temp_v0_3[2].words.w0 = 0xF5000100;
        temp_v0_3[3].words.w1 = 0;
        temp_v0_3[4].words.w1 = 0x073FC000;
        temp_v0_3[5].words.w1 = 0;
        temp_v0_3[0].words.w1 = (u32) (D_auto_80382D98 + (u8 *)&D_auto_80382D80);
        D_8037A174 = temp_v0_3 + 6;
        var_v0_2 = arg1 + 0x96;
    } else {
        sp44 = 0x073FC000;
        temp_t0[2].words.w0 = 0xFD100000;
        temp_t0[3].words.w0 = 0xE8000000;
        temp_t0[4].words.w1 = 0x07000000;
        temp_t0[5].words.w0 = 0xE6000000;
        temp_t0[3].words.w1 = 0;
        temp_t0[4].words.w0 = 0xF5000100;
        temp_t0[5].words.w1 = 0;
        temp_t0[6].words.w0 = 0xF0000000;
        var_f20 = D_auto_800750D0;
        temp_t0[7].words.w1 = 0;
        temp_t0[6].words.w1 = 0x073FC000;
        temp_t0[7].words.w0 = 0xE7000000;
        temp_t0[2].words.w1 = (u32) (D_auto_80382D98 + (u8 *)&D_auto_80382D80);
        D_8037A174 = temp_t0 + 8;
        gfxDrawTextureTileScaled(&D_8037A174, D_auto_80382D98 + (u8 *)&D_auto_80382F80, 2, 1, 0x108, 4, 0x20, 0x20, arg0, arg1, 0x108, 4, 0, 0, var_f20, var_f20);
        temp_v0_4 = D_8037A174;
        temp_v0_4[0].words.w0 = 0xFD100000;
        temp_v0_4[1].words.w0 = 0xE8000000;
        temp_v0_4[2].words.w1 = 0x07000000;
        temp_v0_4[3].words.w0 = 0xE6000000;
        temp_v0_4[1].words.w1 = 0;
        temp_v0_4[2].words.w0 = 0xF5000100;
        temp_v0_4[3].words.w1 = 0;
        temp_v0_4[4].words.w0 = 0xF0000000;
        temp_v0_4[5].words.w1 = 0;
        temp_v0_4[4].words.w1 = 0x073FC000;
        temp_v0_4[5].words.w0 = 0xE7000000;
        temp_v0_4[0].words.w1 = (u32) (D_auto_80382D8C + (u8 *)&D_auto_80382D80);
        temp_s5 = arg1 + 4;
        D_8037A174 = temp_v0_4 + 6;
        gfxDrawTextureTileScaled(&D_8037A174, D_auto_80382D8C + (u8 *)&D_auto_80382F80, 2, 1, 4, 0x57, 0x20, 0x20, arg0, temp_s5, 4, 0x57, 0, 0, var_f20, var_f20);
        temp_v0_5 = D_8037A174;
        temp_v0_5[0].words.w0 = 0xFD100000;
        temp_v0_5[1].words.w0 = 0xE8000000;
        temp_v0_5[2].words.w1 = 0x07000000;
        temp_v0_5[3].words.w0 = 0xE6000000;
        temp_v0_5[1].words.w1 = 0;
        temp_v0_5[2].words.w0 = 0xF5000100;
        temp_v0_5[3].words.w1 = 0;
        temp_v0_5[4].words.w0 = 0xF0000000;
        temp_v0_5[5].words.w1 = 0;
        temp_v0_5[4].words.w1 = 0x073FC000;
        temp_v0_5[5].words.w0 = 0xE7000000;
        temp_v0_5[0].words.w1 = (u32) (D_auto_80382D94 + (u8 *)&D_auto_80382D80);
        D_8037A174 = temp_v0_5 + 6;
        gfxDrawTextureTileScaled(&D_8037A174, D_auto_80382D94 + (u8 *)&D_auto_80382F80, 2, 1, 4, 0x57, 0x20, 0x20, arg0 + 0x104, temp_s5, 4, 0x57, 0, 0, var_f20, var_f20);
        temp_v0_6 = D_8037A174;
        temp_v0_6[0].words.w0 = 0xFD100000;
        temp_v0_6[1].words.w0 = 0xE8000000;
        temp_v0_6[2].words.w1 = 0x07000000;
        temp_v0_6[3].words.w0 = 0xE6000000;
        temp_v0_6[1].words.w1 = 0;
        temp_v0_6[2].words.w0 = 0xF5000100;
        temp_v0_6[3].words.w1 = 0;
        temp_v0_6[4].words.w0 = 0xF0000000;
        temp_v0_6[4].words.w1 = 0x073FC000;
        temp_v0_6[5].words.w0 = 0xE7000000;
        temp_v0_6[5].words.w1 = 0;
        temp_v0_6[0].words.w1 = (u32) (D_auto_80382D98 + (u8 *)&D_auto_80382D80);
        D_8037A174 = temp_v0_6 + 6;
        var_v0_2 = arg1 + 0x5B;
    }
    gfxDrawTextureTileScaled(&D_8037A174, D_auto_80382D98 + (u8 *)&D_auto_80382F80, 2, 1, 0x108, 4, 0x20, 0x20, arg0, var_v0_2, 0x108, 4, 0, 0, var_f20, var_f20);
}

void hudDrawStatusPanelSmall(s32 arg0, s32 arg1) {
    f32 temp_f20;
    s32 temp_fp;
    Gfx *temp_v0;
    Gfx *temp_v0_2;
    Gfx *temp_v0_3;
    Gfx *temp_v0_4;

    gfxAppendFilledRect(&D_8037A174, arg0, arg1, 0x86, 0x64, 0, 0, 0, 0x80);
    gfxSetTextRenderState(&D_8037A174);
    tableSelectIndex(4);
    textSetPosition(0, arg1 + 5);
    textDrawStringCentered(&D_8037A174, &D_800750BC, arg0, arg0 + 0x86);
    temp_v0 = D_8037A174;
    temp_f20 = D_800750D4;
    temp_v0[1].words.w0 = 0xBA000E02;
    temp_v0[0].words.w0 = 0xFCFFFFFF;
    temp_v0[0].words.w1 = 0xFFFCF279;
    temp_v0[1].words.w1 = 0x8000;
    temp_v0[2].words.w0 = 0xFD100000;
    temp_v0[3].words.w0 = 0xE8000000;
    temp_v0[4].words.w1 = 0x07000000;
    temp_v0[5].words.w0 = 0xE6000000;
    temp_v0[6].words.w0 = 0xF0000000;
    temp_v0[7].words.w0 = 0xE7000000;
    temp_v0[3].words.w1 = 0;
    temp_v0[4].words.w0 = 0xF5000100;
    temp_v0[5].words.w1 = 0;
    temp_v0[6].words.w1 = 0x073FC000;
    temp_v0[7].words.w1 = 0;
    temp_v0[2].words.w1 = (u32) ((*(s32 *)((u8 *)(&D_auto_80382DAC) + 0)) + (u8 *)&D_auto_80382D80);
    D_8037A174 = temp_v0 + 8;
    gfxDrawTextureTileScaled(&D_8037A174, (*(s32 *)((u8 *)(&D_auto_80382DAC) + 0)) + (u8 *)&D_auto_80382F80, 2, 1, 0x86, 4, 0x20, 0x20, arg0, arg1, 0x86, 4, 0, 0, temp_f20, temp_f20);
    temp_v0_2 = D_8037A174;
    temp_v0_2[0].words.w0 = 0xFD100000;
    temp_v0_2[1].words.w0 = 0xE8000000;
    temp_v0_2[2].words.w1 = 0x07000000;
    temp_v0_2[3].words.w0 = 0xE6000000;
    temp_v0_2[4].words.w0 = 0xF0000000;
    temp_v0_2[5].words.w0 = 0xE7000000;
    temp_v0_2[1].words.w1 = 0;
    temp_v0_2[2].words.w0 = 0xF5000100;
    temp_v0_2[3].words.w1 = 0;
    temp_v0_2[4].words.w1 = 0x073FC000;
    temp_v0_2[5].words.w1 = 0;
    temp_v0_2[0].words.w1 = (u32) (D_auto_80382DA4 + (u8 *)&D_auto_80382D80);
    temp_fp = arg1 + 4;
    D_8037A174 = temp_v0_2 + 6;
    gfxDrawTextureTileScaled(&D_8037A174, D_auto_80382DA4 + (u8 *)&D_auto_80382F80, 2, 1, 4, 0x5C, 0x20, 0x20, arg0, temp_fp, 4, 0x5C, 0, 0, temp_f20, temp_f20);
    temp_v0_3 = D_8037A174;
    temp_v0_3[0].words.w0 = 0xFD100000;
    temp_v0_3[1].words.w0 = 0xE8000000;
    temp_v0_3[2].words.w1 = 0x07000000;
    temp_v0_3[3].words.w0 = 0xE6000000;
    temp_v0_3[4].words.w0 = 0xF0000000;
    temp_v0_3[5].words.w0 = 0xE7000000;
    temp_v0_3[1].words.w1 = 0;
    temp_v0_3[2].words.w0 = 0xF5000100;
    temp_v0_3[3].words.w1 = 0;
    temp_v0_3[4].words.w1 = 0x073FC000;
    temp_v0_3[5].words.w1 = 0;
    temp_v0_3[0].words.w1 = (u32) ((*(s32 *)((u8 *)(&D_auto_80382DAC) - 4)) + (u8 *)&D_auto_80382D80);
    D_8037A174 = temp_v0_3 + 6;
    gfxDrawTextureTileScaled(&D_8037A174, (*(s32 *)((u8 *)(&D_auto_80382DAC) - 4)) + (u8 *)&D_auto_80382F80, 2, 1, 4, 0x5C, 0x20, 0x20, arg0 + 0x82, temp_fp, 4, 0x5C, 0, 0, temp_f20, temp_f20);
    temp_v0_4 = D_8037A174;
    temp_v0_4[0].words.w0 = 0xFD100000;
    temp_v0_4[1].words.w0 = 0xE8000000;
    temp_v0_4[2].words.w1 = 0x07000000;
    temp_v0_4[3].words.w0 = 0xE6000000;
    temp_v0_4[4].words.w0 = 0xF0000000;
    temp_v0_4[5].words.w0 = 0xE7000000;
    temp_v0_4[1].words.w1 = 0;
    temp_v0_4[2].words.w0 = 0xF5000100;
    temp_v0_4[3].words.w1 = 0;
    temp_v0_4[4].words.w1 = 0x073FC000;
    temp_v0_4[5].words.w1 = 0;
    temp_v0_4[0].words.w1 = (u32) ((*(s32 *)((u8 *)(&D_auto_80382DAC) - 0xC)) + (u8 *)&D_auto_80382D80);
    D_8037A174 = temp_v0_4 + 6;
    gfxDrawTextureTileScaled(&D_8037A174, (*(s32 *)((u8 *)(&D_auto_80382DAC) - 0xC)) + (u8 *)&D_auto_80382F80, 2, 1, 0x86, 4, 0x20, 0x20, arg0, arg1 + 0x60, 0x86, 4, 0, 0, temp_f20, temp_f20);
}
#else
INCLUDE_ASM("span_1000", hudDrawAll);
INCLUDE_ASM("span_1000", hudDrawSplitScreenDividers);
INCLUDE_ASM("span_1000", hudDrawForPlayers1);
INCLUDE_ASM("span_1000", hudDrawForPlayers2);
INCLUDE_ASM("span_1000", hudDrawForPlayers3);
INCLUDE_ASM("span_1000", hudDrawForPlayers4);
INCLUDE_ASM("span_1000", hudDrawBarsPlayers12);
INCLUDE_ASM("span_1000", hudDrawBarsPlayers34);
INCLUDE_ASM("span_1000", hudDrawPauseOverlay);
INCLUDE_ASM("span_1000", hudDrawPlayerMarkers);
INCLUDE_ASM("span_1000", hudDrawPlayerStatsPanel);
INCLUDE_ASM("span_1000", hudDrawCornerMessage);
INCLUDE_ASM("span_1000", hudDrawStatusPanelTitled);
INCLUDE_ASM("span_1000", hudDrawStatusPanelSmall);
#endif

void resultsDrawStats(void) {
    PlayerRecord *player;

    textSetColor(0xFF, 0, 0, 0xFF);
    hudDrawStatusPanelTitled(0x1C, 0x2D, 1, 0);
    player = playerGetRecord(0);
    gfxSetTextRenderState((Unknown800AB128 **)&D_8037A174);
    textSetColor(0xFF, 0xFF, 0xFF, 0xFF);
    tableSelectIndex(4);
    textSetPosition(0x28, 0x43);
    textDrawString((s32 *)&D_8037A174, &D_800750D8);
    textSetPosition(0xB4, 0x43);
    textDrawNumberReversed(&D_8037A174, player->counter);
    textSetPosition(0x28, 0x4F);
    textDrawString((s32 *)&D_8037A174, &D_800750E0);
    textSetPosition(0xB4, 0x4F);
    textDrawNumberReversed(&D_8037A174, player->value030);
    textSetPosition(0x28, 0x5B);
    textDrawString((s32 *)&D_8037A174, &D_800750EC);
    textSetPosition(0xB4, 0x5B);
    textDrawNumberReversed(&D_8037A174, player->value02C);
    textSetPosition(0x28, 0x67);
    textDrawString((s32 *)&D_8037A174, &D_800750FC);
    textSetPosition(0xBE, 0x67);
    textDrawTimeReversed((s32)&D_8037A174, D_auto_801B4AAC / 30);
    textSetPosition(0x28, 0x73);
    textDrawString((s32 *)&D_8037A174, &D_80075104);
    textSetPosition(0xB4, 0x73);
    textDrawNumberReversed(&D_8037A174, player->value210);
    hudDrawStatusPanelDetails();
}

#ifdef NON_MATCHING
s32 callbackWordValueGet(s32);

void hudDrawStatusPanelDetails(void) {
    s32 *var_a1_2;
    s32 var_a0;
    s32 x;
    f32 scale;
    f32 temp_f20;
    f32 temp_f20_2;
    f32 temp_f20_3;
    f32 temp_f20_4;
    s32 temp_s1;
    u32 temp_v1;
    void *temp_a1;
    void *temp_s1_2;
    void *temp_s1_3;
    void *temp_s5;
    void *temp_v0;
    void *temp_v0_2;
    void *temp_v0_3;
    void *temp_v0_4;
    void *temp_v0_5;
    void *temp_v0_6;
    void *temp_v0_7;
    void *temp_v0_8;
    void *temp_v1_2;
    void *var_a1;

    temp_s1 = playerGetRecord(0);
    temp_v1 = gameGetCurrentState()->unk0;
    switch (temp_v1) {
    case 0:
    case 1:
    case 2:
    case 9:
        textSetPosition(0x72, 0x7E);
        textDrawString(&D_8037A174, &D_8007510C);
        textSetPosition(0xBC, 0x7E);
        textDrawString(&D_8037A174, &D_80075114);
        temp_v0 = D_8037A174;
        temp_s5 = (u8 *)&D_auto_8037FD88 - 8;
        temp_f20 = D_auto_80075158;
        (*(s32 *)((u8 *)(temp_v0) + 8)) = 0xBA000E02;
        (*(s32 *)((u8 *)(temp_v0) + 0)) = 0xFCFFFFFF;
        (*(void **)((u8 *)(temp_v0) + 4)) = (void *)0xFFFCF279;
        (*(s32 *)((u8 *)(temp_v0) + 0xC)) = 0x8000;
        (*(s32 *)((u8 *)(temp_v0) + 0x10)) = 0xFD100000;
        (*(s32 *)((u8 *)(temp_v0) + 0x18)) = 0xE8000000;
        (*(s32 *)((u8 *)(temp_v0) + 0x24)) = 0x07000000;
        (*(s32 *)((u8 *)(temp_v0) + 0x1C)) = 0;
        (*(s32 *)((u8 *)(temp_v0) + 0x20)) = 0xF5000100;
        (*(s32 *)((u8 *)(temp_v0) + 0x28)) = 0xE6000000;
        (*(s32 *)((u8 *)(temp_v0) + 0x2C)) = 0;
        (*(s32 *)((u8 *)(temp_v0) + 0x30)) = 0xF0000000;
        (*(s32 *)((u8 *)(temp_v0) + 0x34)) = 0x073FC000;
        (*(s32 *)((u8 *)(temp_v0) + 0x38)) = 0xE7000000;
        (*(s32 *)((u8 *)(temp_v0) + 0x3C)) = 0;
        (*(void **)((u8 *)(temp_v0) + 0x14)) = (void *) ((*(s32 *)((u8 *)(&D_auto_8037FD88) + 0)) + temp_s5);
        D_8037A174 = temp_v0 + 0x40;
        temp_s1_2 = (u8 *)&D_auto_8037FF80;
        gfxDrawTextureTileScaled(&D_8037A174, (*(s32 *)((u8 *)(&D_auto_8037FD88) + 0)) + temp_s1_2, 2, 1, 9, 9, 0x20, 0x20, 0x66, 0x7E, 9, 9, 0, 0, temp_f20, temp_f20);
        temp_v0_2 = D_8037A174;
        (*(s32 *)((u8 *)(temp_v0_2) + 0)) = 0xFD100000;
        (*(s32 *)((u8 *)(temp_v0_2) + 8)) = 0xE8000000;
        (*(void **)((u8 *)(temp_v0_2) + 0x14)) = (void *)0x07000000;
        (*(s32 *)((u8 *)(temp_v0_2) + 0xC)) = 0;
        (*(s32 *)((u8 *)(temp_v0_2) + 0x10)) = 0xF5000100;
        (*(s32 *)((u8 *)(temp_v0_2) + 0x18)) = 0xE6000000;
        (*(s32 *)((u8 *)(temp_v0_2) + 0x1C)) = 0;
        (*(s32 *)((u8 *)(temp_v0_2) + 0x20)) = 0xF0000000;
        (*(s32 *)((u8 *)(temp_v0_2) + 0x24)) = 0x073FC000;
        (*(s32 *)((u8 *)(temp_v0_2) + 0x28)) = 0xE7000000;
        (*(s32 *)((u8 *)(temp_v0_2) + 0x2C)) = 0;
        (*(void **)((u8 *)(temp_v0_2) + 4)) = (void *) (D_auto_8037FD84 + temp_s5);
        D_8037A174 = temp_v0_2 + 0x30;
        var_a1 = D_auto_8037FD84 + temp_s1_2;
        gfxDrawTextureTileScaled(&D_8037A174, var_a1, 2, 1, 9, 9, 32, 32, 176, 126, 9, 9, 0, 0, temp_f20, temp_f20);
        break;
    case 3:
    case 4:
    case 5:
    case 6:
        gfxSetTextRenderState(&D_8037A174);
        tableSelectIndex(4);
        textSetColor(0xFF, 0xFF, 0xFF, 0xFF);
        if (callbackWordValueGet(temp_s1) == 2) {
            if ((*(s32 *)((u8 *)(gameGetCurrentState()) + 4)) != 0x10) {
                textSetPosition(0x8D, 0x9C);
                textDrawString(&D_8037A174, &D_8007511C);
                textSetPosition(0x3A, 0x9C);
                var_a1_2 = &D_80075068;
            } else {
                textSetPosition(0x3A, 0x9C);
                var_a1_2 = &D_80075068;
            }
            goto block_11;
        }
        if (callbackWordValueGet(temp_s1) == 0) {
            textSetPosition(0x72, 0x9C);
            textDrawString(&D_8037A174, &D_8007510C);
            textSetPosition(0xBC, 0x9C);
            var_a1_2 = &D_80075114;
block_11:
            textDrawString(&D_8037A174, var_a1_2);
        }
        temp_v0_3 = D_8037A174;
        (*(s32 *)((u8 *)(temp_v0_3) + 8)) = 0xBA000E02;
        (*(s32 *)((u8 *)(temp_v0_3) + 0)) = 0xFCFFFFFF;
        (*(void **)((u8 *)(temp_v0_3) + 4)) = (void *)0xFFFCF279;
        (*(s32 *)((u8 *)(temp_v0_3) + 0xC)) = 0x8000;
        (*(s32 *)((u8 *)(temp_v0_3) + 0x10)) = 0xFD100000;
        D_8037A174 = temp_v0_3 + 0x20;
        (*(s32 *)((u8 *)(temp_v0_3) + 0x18)) = 0xE8000000;
        D_8037A174 = temp_v0_3 + 0x28;
        (*(s32 *)((u8 *)(temp_v0_3) + 0x24)) = 0x07000000;
        D_8037A174 = temp_v0_3 + 0x30;
        (*(s32 *)((u8 *)(temp_v0_3) + 0x28)) = 0xE6000000;
        D_8037A174 = temp_v0_3 + 0x38;
        (*(s32 *)((u8 *)(temp_v0_3) + 0x30)) = 0xF0000000;
        (*(s32 *)((u8 *)(temp_v0_3) + 0x1C)) = 0;
        (*(s32 *)((u8 *)(temp_v0_3) + 0x20)) = 0xF5000100;
        (*(s32 *)((u8 *)(temp_v0_3) + 0x2C)) = 0;
        (*(s32 *)((u8 *)(temp_v0_3) + 0x34)) = 0x073FC000;
        D_8037A174 = temp_v0_3 + 0x40;
        (*(s32 *)((u8 *)(temp_v0_3) + 0x38)) = 0xE7000000;
        (*(s32 *)((u8 *)(temp_v0_3) + 0x3C)) = 0;
        temp_a1 = (*(s32 *)((u8 *)(&D_auto_8037FD88) + 0)) + &D_auto_8037FD80;
        (*(void **)((u8 *)(temp_v0_3) + 0x14)) = temp_a1;
        if (callbackWordValueGet(temp_s1) == 2) {
            if ((*(s32 *)((u8 *)(gameGetCurrentState()) + 4)) == 0x10) {
                x = 46;
                scale = D_auto_8007515C;
                var_a1 = (*(s32 *)((u8 *)(&D_auto_8037FD88) + 0)) + (u8 *)&D_auto_8037FF80;
            } else {
                x = 129;
                scale = temp_f20_2 = D_auto_80075160;
                gfxDrawTextureTileScaled(&D_8037A174, (*(s32 *)((u8 *)(&D_auto_8037FD88) + 0)) + &D_auto_8037FF80, 2, 1, 9, 9, 0x20, 0x20, 0x2E, 0x9C, 9, 9, 0, 0, temp_f20_2, temp_f20_2);
                temp_v0_4 = D_8037A174;
                (*(s32 *)((u8 *)(temp_v0_4) + 0)) = 0xFD100000;
                (*(s32 *)((u8 *)(temp_v0_4) + 8)) = 0xE8000000;
                (*(void **)((u8 *)(temp_v0_4) + 0x14)) = (void *)0x07000000;
                (*(s32 *)((u8 *)(temp_v0_4) + 0x18)) = 0xE6000000;
                (*(s32 *)((u8 *)(temp_v0_4) + 0x20)) = 0xF0000000;
                (*(s32 *)((u8 *)(temp_v0_4) + 0xC)) = 0;
                (*(s32 *)((u8 *)(temp_v0_4) + 0x10)) = 0xF5000100;
                (*(s32 *)((u8 *)(temp_v0_4) + 0x1C)) = 0;
                (*(s32 *)((u8 *)(temp_v0_4) + 0x24)) = 0x073FC000;
                (*(s32 *)((u8 *)(temp_v0_4) + 0x28)) = 0xE7000000;
                (*(s32 *)((u8 *)(temp_v0_4) + 0x2C)) = 0;
                (*(void **)((u8 *)(temp_v0_4) + 4)) = (void *) ((*(s32 *)((u8 *)(&D_auto_8037FD88) + -4)) + &D_auto_8037FD80);
                D_8037A174 = temp_v0_4 + 0x30;
                var_a1 = (*(s32 *)((u8 *)(&D_auto_8037FD88) + -4)) + &D_auto_8037FF80;
            }
            gfxDrawTextureTileScaled(&D_8037A174, var_a1, 2, 1, 9, 9, 32, 32, x, 156, 9, 9, 0, 0, scale, scale);
            break;
        }
        if (callbackWordValueGet(temp_s1) == 0) {
            temp_f20_3 = D_auto_80075164;
            gfxDrawTextureTileScaled(&D_8037A174, (*(s32 *)((u8 *)(&D_auto_8037FD88) + 0)) + &D_auto_8037FF80, 2, 1, 9, 9, 0x20, 0x20, 0x66, 0x9C, 9, 9, 0, 0, temp_f20_3, temp_f20_3);
            temp_v0_5 = D_8037A174;
            (*(s32 *)((u8 *)(temp_v0_5) + 0)) = 0xFD100000;
            (*(s32 *)((u8 *)(temp_v0_5) + 8)) = 0xE8000000;
            (*(void **)((u8 *)(temp_v0_5) + 0x14)) = (void *)0x07000000;
            (*(s32 *)((u8 *)(temp_v0_5) + 0x18)) = 0xE6000000;
            (*(s32 *)((u8 *)(temp_v0_5) + 0x20)) = 0xF0000000;
            (*(s32 *)((u8 *)(temp_v0_5) + 0xC)) = 0;
            (*(s32 *)((u8 *)(temp_v0_5) + 0x10)) = 0xF5000100;
            (*(s32 *)((u8 *)(temp_v0_5) + 0x1C)) = 0;
            (*(s32 *)((u8 *)(temp_v0_5) + 0x24)) = 0x073FC000;
            (*(s32 *)((u8 *)(temp_v0_5) + 0x28)) = 0xE7000000;
            (*(s32 *)((u8 *)(temp_v0_5) + 0x2C)) = 0;
            (*(void **)((u8 *)(temp_v0_5) + 4)) = (void *) (D_auto_8037FD84 + &D_auto_8037FD80);
            D_8037A174 = temp_v0_5 + 0x30;
            var_a1 = D_auto_8037FD84 + &D_auto_8037FF80;
            gfxDrawTextureTileScaled(&D_8037A174, var_a1, 2, 1, 9, 9, 32, 32, 176, 156, 9, 9, 0, 0, temp_f20_3, temp_f20_3);
            break;
        }
        break;
    case 7:
        gfxSetTextRenderState(&D_8037A174);
        tableSelectIndex(4);
        textSetColor(0xFF, 0xFF, 0xFF, 0xFF);
        if (callbackWordValueGet(temp_s1) == 0) {
            textSetPosition(0x8D, 0x9C);
            textDrawString(&D_8037A174, &D_8007511C);
            var_a0 = 0x3A;
            goto block_22;
        }
        if (callbackWordValueGet(temp_s1) == 2) {
            var_a0 = 0xBC;
block_22:
            textSetPosition(var_a0, 0x9C);
            textDrawString(&D_8037A174, &D_80075068);
        }
        temp_v1_2 = D_8037A174;
        D_8037A174 = temp_v1_2 + 0x10;
        (*(s32 *)((u8 *)(temp_v1_2) + 0)) = 0xFCFFFFFF;
        (*(s32 *)((u8 *)(temp_v1_2) + 4)) = 0xFFFCF279;
        (*(s32 *)((u8 *)(temp_v1_2) + 8)) = 0xBA000E02;
        (*(s32 *)((u8 *)(temp_v1_2) + 0xC)) = 0x8000;
        if (callbackWordValueGet(temp_s1) == 0) {
            temp_v0_6 = D_8037A174;
            temp_f20_4 = D_auto_80075168;
            (*(s32 *)((u8 *)(temp_v0_6) + 0)) = 0xFD100000;
            (*(s32 *)((u8 *)(temp_v0_6) + 8)) = 0xE8000000;
            (*(void **)((u8 *)(temp_v0_6) + 0x14)) = (void *)0x07000000;
            (*(s32 *)((u8 *)(temp_v0_6) + 0xC)) = 0;
            (*(s32 *)((u8 *)(temp_v0_6) + 0x10)) = 0xF5000100;
            (*(s32 *)((u8 *)(temp_v0_6) + 0x18)) = 0xE6000000;
            (*(s32 *)((u8 *)(temp_v0_6) + 0x1C)) = 0;
            (*(s32 *)((u8 *)(temp_v0_6) + 0x20)) = 0xF0000000;
            (*(s32 *)((u8 *)(temp_v0_6) + 0x24)) = 0x073FC000;
            (*(s32 *)((u8 *)(temp_v0_6) + 0x28)) = 0xE7000000;
            (*(s32 *)((u8 *)(temp_v0_6) + 0x2C)) = 0;
            (*(void **)((u8 *)(temp_v0_6) + 4)) = (void *) ((*(s32 *)((u8 *)(&D_auto_8037FD88) + 0)) + &D_auto_8037FD80);
            D_8037A174 = temp_v0_6 + 0x30;
            temp_s1_3 = (u8 *)&D_auto_8037FF80;
            gfxDrawTextureTileScaled(&D_8037A174, (*(s32 *)((u8 *)(&D_auto_8037FD88) + 0)) + temp_s1_3, 2, 1, 9, 9, 0x20, 0x20, 0x2E, 0x9C, 9, 9, 0, 0, temp_f20_4, temp_f20_4);
            temp_v0_7 = D_8037A174;
            (*(s32 *)((u8 *)(temp_v0_7) + 0)) = 0xFD100000;
            (*(s32 *)((u8 *)(temp_v0_7) + 8)) = 0xE8000000;
            (*(void **)((u8 *)(temp_v0_7) + 0x14)) = (void *)0x07000000;
            (*(s32 *)((u8 *)(temp_v0_7) + 0xC)) = 0;
            (*(s32 *)((u8 *)(temp_v0_7) + 0x10)) = 0xF5000100;
            (*(s32 *)((u8 *)(temp_v0_7) + 0x18)) = 0xE6000000;
            (*(s32 *)((u8 *)(temp_v0_7) + 0x1C)) = 0;
            (*(s32 *)((u8 *)(temp_v0_7) + 0x20)) = 0xF0000000;
            (*(s32 *)((u8 *)(temp_v0_7) + 0x24)) = 0x073FC000;
            (*(s32 *)((u8 *)(temp_v0_7) + 0x28)) = 0xE7000000;
            (*(s32 *)((u8 *)(temp_v0_7) + 0x2C)) = 0;
            (*(void **)((u8 *)(temp_v0_7) + 4)) = (void *) (D_auto_8037FD84 + &D_auto_8037FD80);
            D_8037A174 = temp_v0_7 + 0x30;
            var_a1 = D_auto_8037FD84 + temp_s1_3;
            gfxDrawTextureTileScaled(&D_8037A174, var_a1, 2, 1, 9, 9, 32, 32, 129, 156, 9, 9, 0, 0, temp_f20_4, temp_f20_4);
            break;
        }
        if (callbackWordValueGet(temp_s1) == 2) {
            temp_v0_8 = D_8037A174;
            (*(s32 *)((u8 *)(temp_v0_8) + 0)) = 0xFD100000;
            (*(s32 *)((u8 *)(temp_v0_8) + 8)) = 0xE8000000;
            (*(void **)((u8 *)(temp_v0_8) + 0x14)) = (void *)0x07000000;
            (*(s32 *)((u8 *)(temp_v0_8) + 0x18)) = 0xE6000000;
            (*(s32 *)((u8 *)(temp_v0_8) + 0x20)) = 0xF0000000;
            (*(s32 *)((u8 *)(temp_v0_8) + 0x28)) = 0xE7000000;
            (*(s32 *)((u8 *)(temp_v0_8) + 0xC)) = 0;
            (*(s32 *)((u8 *)(temp_v0_8) + 0x10)) = 0xF5000100;
            (*(s32 *)((u8 *)(temp_v0_8) + 0x1C)) = 0;
            (*(s32 *)((u8 *)(temp_v0_8) + 0x24)) = 0x073FC000;
            (*(s32 *)((u8 *)(temp_v0_8) + 0x2C)) = 0;
            (*(void **)((u8 *)(temp_v0_8) + 4)) = (void *) ((*(s32 *)((u8 *)(&D_auto_8037FD88) + 0)) + ((u8 *)&D_auto_8037FD88 - 8));
            D_8037A174 = temp_v0_8 + 0x30;
            var_a1 = (*(s32 *)((u8 *)(&D_auto_8037FD88) + 0)) + (u8 *)&D_auto_8037FF80;
            gfxDrawTextureTileScaled(&D_8037A174, var_a1, 2, 1, 9, 9, 32, 32, 102, 156, 9, 9, 0, 0, D_auto_8007516C, D_auto_8007516C);
            break;
        }
        break;
    }
}

void hudDrawStatusTwoPlayers(void) {
    s32 sp44;
    f32 temp_f20;
    s32 temp_s0;
    s32 temp_s0_2;
    s32 temp_s0_3;
    s32 temp_s0_4;
    s32 temp_s0_5;
    s32 temp_s1;
    s32 temp_s1_2;
    s32 var_s0;
    s32 var_s5;
    u8 temp_a0;
    u8 temp_a1;
    u8 temp_a2;
    PlayerRecord *temp_s2;
    void *temp_v0;
    void *temp_v0_2;
    Gfx *temp_v1;
    Gfx *temp_v1_2;

    temp_v0 = playerGetRecord(0);
    temp_a0 = (*(u8 *)((u8 *)(temp_v0) + 0x1BC));
    temp_a1 = (*(u8 *)((u8 *)(temp_v0) + 0x1BD));
    temp_a2 = (*(u8 *)((u8 *)(temp_v0) + 0x1BE));
    var_s5 = 0;
    sp44 = 0xF5000100;
    textSetColor(temp_a0, temp_a1, temp_a2, 0xFF);
    hudDrawStatusPanelTitled(0x1C, 0x14, 1, 0);
    temp_v0_2 = playerGetRecord(1);
    temp_f20 = D_80075170;
    textSetColor((*(u8 *)((u8 *)(temp_v0_2) + 0x1BC)), (*(u8 *)((u8 *)(temp_v0_2) + 0x1BD)), (*(u8 *)((u8 *)(temp_v0_2) + 0x1BE)), 0xFF);
    hudDrawStatusPanelTitled(0x1C, 0x80, 1, 0);
    var_s0 = 0 & 0xFFFF;
    do {
        temp_s2 = playerGetRecord(var_s0);
        gfxSetTextRenderState(&D_8037A174);
        textSetColor(0xFFU, 0xFFU, 0xFFU, 0xFF);
        tableSelectIndex(4);
        temp_s1 = var_s0 * 0x6C;
        temp_s0 = temp_s1 + 0x32;
        textSetPosition(0x28, temp_s0);
        textDrawString(&D_8037A174, &D_800750D8);
        textSetPosition(0xC8, temp_s0);
        textDrawNumberReversed(&D_8037A174, temp_s2->counter);
        temp_s0_2 = temp_s1 + 0x3C;
        textSetPosition(0x28, temp_s0_2);
        textDrawString(&D_8037A174, &D_800750E0);
        textSetPosition(0xC8, temp_s0_2);
        textDrawNumberReversed(&D_8037A174, temp_s2->value030);
        temp_s0_3 = temp_s1 + 0x46;
        textSetPosition(0x28, temp_s0_3);
        textDrawString(&D_8037A174, &D_800750EC);
        textSetPosition(0xC8, temp_s0_3);
        textDrawNumberReversed(&D_8037A174, temp_s2->value02C);
        temp_s0_4 = temp_s1 + 0x50;
        textSetPosition(0x28, temp_s0_4);
        textDrawString(&D_8037A174, &D_800750FC);
        textSetPosition(0xD2, temp_s0_4);
        textDrawTimeReversed((s32)&D_8037A174, D_auto_801B4AAC / 30);
        temp_s0_5 = temp_s1 + 0x60;
        textSetPosition(0x72, temp_s0_5);
        textDrawString(&D_8037A174, &D_8007510C);
        textSetPosition(0xBC, temp_s0_5);
        textDrawString(&D_8037A174, &D_80075114);
        temp_v1 = D_8037A174;
        temp_v1[1].words.w0 = 0xBA000E02;
        temp_v1[0].words.w0 = 0xFCFFFFFF;
        temp_v1[0].words.w1 = 0xFFFCF279;
        temp_v1[1].words.w1 = 0x8000;
        temp_v1[2].words.w0 = 0xFD100000;
        temp_v1[3].words.w0 = 0xE8000000;
        temp_v1[3].words.w1 = 0;
        temp_s1_2 = temp_s1 + 0x5F;
        temp_v1[5].words.w1 = 0;
        temp_v1[6].words.w1 = 0x073FC000;
        temp_v1[7].words.w1 = 0;
        temp_v1[4].words.w0 = sp44;
        temp_v1[4].words.w1 = 0x07000000;
        temp_v1[5].words.w0 = 0xE6000000;
        temp_v1[6].words.w0 = 0xF0000000;
        temp_v1[7].words.w0 = 0xE7000000;
        temp_v1[2].words.w1 = (u32) ((*(s32 *)((u8 *)(&D_auto_8037FD88) + 0)) + (u8 *)&D_auto_8037FD80);
        D_8037A174 = temp_v1 + 8;
        gfxDrawTextureTileScaled(&D_8037A174, (*(s32 *)((u8 *)(&D_auto_8037FD88) + 0)) + (u8 *)&D_auto_8037FF80, 2, 1, 9, 9, 0x20, 0x20, 0x66, temp_s1_2, 9, 9, 0, 0, temp_f20, temp_f20);
        temp_v1_2 = D_8037A174;
        temp_v1_2[0].words.w0 = 0xFD100000;
        var_s5 += 1;
        temp_v1_2[1].words.w0 = 0xE8000000;
        temp_v1_2[1].words.w1 = 0;
        temp_v1_2[3].words.w1 = 0;
        temp_v1_2[4].words.w1 = 0x073FC000;
        temp_v1_2[5].words.w1 = 0;
        temp_v1_2[2].words.w0 = sp44;
        temp_v1_2[2].words.w1 = 0x07000000;
        temp_v1_2[3].words.w0 = 0xE6000000;
        temp_v1_2[4].words.w0 = 0xF0000000;
        temp_v1_2[5].words.w0 = 0xE7000000;
        temp_v1_2[0].words.w1 = (u32) ((*(s32 *)((u8 *)(&D_auto_8037FD88) - 4)) + (u8 *)&D_auto_8037FD80);
        D_8037A174 = temp_v1_2 + 6;
        gfxDrawTextureTileScaled(&D_8037A174, (*(s32 *)((u8 *)(&D_auto_8037FD88) - 4)) + (u8 *)&D_auto_8037FF80, 2, 1, 9, 9, 0x20, 0x20, 0xB0, temp_s1_2, 9, 9, 0, 0, temp_f20, temp_f20);
        var_s0 = var_s5 & 0xFFFF;
    } while ((u32) (var_s5 & 0xFFFF) < 2U);
}

void hudDrawStatusThreePlayers(void) {
    s32 sp44;
    s32 sp4C;
    s32 sp54;
    s32 sp5C;
    f32 temp_f20;
    s32 *temp_s0_2;
    s32 *temp_s1;
    s32 temp_a0;
    s32 temp_a1;
    s32 temp_s0;
    s32 var_a0;
    s32 var_s5;
    PlayerRecord *temp_s2;
    PlayerRecord *temp_s2_2;
    void *temp_s7;
    void *temp_v0;
    void *temp_v0_2;
    void *temp_v0_3;
    Gfx *temp_v0_4;
    Gfx *temp_v0_5;
    Gfx *temp_v1;
    Gfx *temp_v1_2;

    temp_v0 = playerGetRecord(0);
    textSetColor((*(u8 *)((u8 *)(temp_v0) + 0x1BC)), (*(u8 *)((u8 *)(temp_v0) + 0x1BD)), (*(u8 *)((u8 *)(temp_v0) + 0x1BE)), 0xFF);
    hudDrawStatusPanelTitled(0x1C, 0x14, 1, 0);
    temp_v0_2 = playerGetRecord(1);
    textSetColor((*(u8 *)((u8 *)(temp_v0_2) + 0x1BC)), (*(u8 *)((u8 *)(temp_v0_2) + 0x1BD)), (*(u8 *)((u8 *)(temp_v0_2) + 0x1BE)), 0xFF);
    hudDrawStatusPanelSmall(0x17, 0x7B);
    temp_v0_3 = playerGetRecord(2);
    textSetColor((*(u8 *)((u8 *)(temp_v0_3) + 0x1BC)), (*(u8 *)((u8 *)(temp_v0_3) + 0x1BD)), (*(u8 *)((u8 *)(temp_v0_3) + 0x1BE)), 0xFF);
    hudDrawStatusPanelSmall(0xA3, 0x7B);
    textSetColor(0xFFU, 0xFFU, 0xFFU, 0xFF);
    tableSelectIndex(4);
    temp_s2 = playerGetRecord(0);
    gfxSetTextRenderState(&D_8037A174);
    textSetColor(0xFFU, 0xFFU, 0xFFU, 0xFF);
    tableSelectIndex(4);
    textSetPosition(0x28, 0x32);
    textDrawString(&D_8037A174, &D_800750D8);
    textSetPosition(0xC8, 0x32);
    textDrawNumberReversed(&D_8037A174, temp_s2->counter);
    textSetPosition(0x28, 0x3C);
    textDrawString(&D_8037A174, &D_800750E0);
    textSetPosition(0xC8, 0x3C);
    textDrawNumberReversed(&D_8037A174, temp_s2->value030);
    textSetPosition(0x28, 0x46);
    textDrawString(&D_8037A174, &D_800750EC);
    textSetPosition(0xC8, 0x46);
    textDrawNumberReversed(&D_8037A174, temp_s2->value02C);
    textSetPosition(0x28, 0x50);
    textDrawString(&D_8037A174, &D_800750FC);
    textSetPosition(0xD2, 0x50);
    sp44 = 0xF5000100;
    sp4C = 0x073FC000;
    textDrawTimeReversed((s32)&D_8037A174, D_auto_801B4AAC / 30);
    textSetPosition(0x72, 0x60);
    textDrawString(&D_8037A174, &D_8007510C);
    textSetPosition(0xBC, 0x60);
    textDrawString(&D_8037A174, &D_80075114);
    temp_v0_4 = D_8037A174;
    temp_f20 = D_80075174;
    temp_v0_4[1].words.w0 = 0xBA000E02;
    temp_v0_4[0].words.w0 = 0xFCFFFFFF;
    temp_v0_4[0].words.w1 = 0xFFFCF279;
    temp_v0_4[1].words.w1 = 0x8000;
    temp_v0_4[2].words.w0 = 0xFD100000;
    temp_v0_4[3].words.w0 = 0xE8000000;
    temp_v0_4[3].words.w1 = 0;
    temp_v0_4[4].words.w1 = 0x07000000;
    temp_v0_4[5].words.w0 = 0xE6000000;
    temp_v0_4[5].words.w1 = 0;
    temp_v0_4[6].words.w0 = 0xF0000000;
    temp_v0_4[4].words.w0 = 0xF5000100;
    temp_v0_4[7].words.w0 = 0xE7000000;
    temp_v0_4[7].words.w1 = 0;
    temp_v0_4[6].words.w1 = 0x073FC000;
    temp_v0_4[2].words.w1 = (u32) ((*(s32 *)((u8 *)(&D_auto_8037FD88) + 0)) + (u8 *)&D_auto_8037FD80);
    D_8037A174 = temp_v0_4 + 8;
    temp_s7 = &D_auto_8037FD88 + 0x1F8;
    gfxDrawTextureTileScaled(&D_8037A174, (*(s32 *)((u8 *)(&D_auto_8037FD88) + 0)) + temp_s7, 2, 1, 9, 9, 0x20, 0x20, 0x66, 0x5F, 9, 9, 0, 0, temp_f20, temp_f20);
    temp_v0_5 = D_8037A174;
    temp_v0_5[0].words.w0 = 0xFD100000;
    temp_v0_5[1].words.w0 = 0xE8000000;
    temp_v0_5[1].words.w1 = 0;
    temp_v0_5[2].words.w0 = 0xF5000100;
    temp_v0_5[2].words.w1 = 0x07000000;
    temp_v0_5[3].words.w0 = 0xE6000000;
    temp_v0_5[3].words.w1 = 0;
    temp_v0_5[4].words.w0 = 0xF0000000;
    temp_v0_5[4].words.w1 = 0x073FC000;
    temp_v0_5[5].words.w0 = 0xE7000000;
    temp_v0_5[5].words.w1 = 0;
    temp_v0_5[0].words.w1 = (u32) (D_auto_8037FD84 + (u8 *)&D_auto_8037FD80);
    D_8037A174 = temp_v0_5 + 6;
    gfxDrawTextureTileScaled(&D_8037A174, D_auto_8037FD84 + temp_s7, 2, 1, 9, 9, 0x20, 0x20, 0xB0, 0x5F, 9, 9, 0, 0, temp_f20, temp_f20);
    var_s5 = 2;
    if ((D_auto_8037A140 + 1) > 2) {
        sp54 = 0xF5000100;
        sp5C = 0x073FC000;
        var_a0 = 1;
        do {
            temp_s2_2 = playerGetRecord(var_a0 & 0xFF);
            gfxSetTextRenderState(&D_8037A174);
            temp_s0 = (var_s5 & 0xFFFF) * 4;
            temp_s1 = temp_s0 + (u8 *)&D_801428E4;
            temp_a0 = *temp_s1;
            temp_s0_2 = temp_s0 + (u8 *)&D_auto_801428F4;
            temp_a1 = *temp_s0_2;
            var_s5 += 1;
            textSetPosition(temp_a0, temp_a1);
            textDrawString(&D_8037A174, &D_800750D8);
            textSetPosition(*temp_s1 + 0x64, *temp_s0_2);
            textDrawNumberReversed(&D_8037A174, temp_s2_2->counter);
            textSetPosition(*temp_s1, *temp_s0_2 + 0xA);
            textDrawString(&D_8037A174, &D_800750E0);
            textSetPosition(*temp_s1 + 0x64, *temp_s0_2 + 0xA);
            textDrawNumberReversed(&D_8037A174, temp_s2_2->value030);
            textSetPosition(*temp_s1, *temp_s0_2 + 0x14);
            textDrawString(&D_8037A174, &D_800750EC);
            textSetPosition(*temp_s1 + 0x64, *temp_s0_2 + 0x14);
            textDrawNumberReversed(&D_8037A174, temp_s2_2->value02C);
            textSetPosition(*temp_s1, *temp_s0_2 + 0x1E);
            textDrawString(&D_8037A174, &D_800750FC);
            textSetPosition(*temp_s1 + 0x6E, *temp_s0_2 + 0x1E);
            textDrawTimeReversed((s32)&D_8037A174, D_auto_801B4AAC / 30);
            textSetPosition(*temp_s1 + 0xF, *temp_s0_2 + 0x32);
            textDrawString(&D_8037A174, &D_8007510C);
            textSetPosition(*temp_s1 + 0x55, *temp_s0_2 + 0x32);
            textDrawString(&D_8037A174, &D_80075114);
            temp_v1 = D_8037A174;
            temp_v1[1].words.w0 = 0xBA000E02;
            temp_v1[0].words.w0 = 0xFCFFFFFF;
            temp_v1[0].words.w1 = 0xFFFCF279;
            temp_v1[1].words.w1 = 0x8000;
            temp_v1[2].words.w0 = 0xFD100000;
            temp_v1[3].words.w0 = 0xE8000000;
            temp_v1[3].words.w1 = 0;
            temp_v1[5].words.w1 = 0;
            temp_v1[4].words.w0 = sp54;
            temp_v1[4].words.w1 = 0x07000000;
            temp_v1[5].words.w0 = 0xE6000000;
            temp_v1[6].words.w0 = 0xF0000000;
            temp_v1[7].words.w1 = 0;
            temp_v1[6].words.w1 = sp5C;
            temp_v1[7].words.w0 = 0xE7000000;
            temp_v1[2].words.w1 = (u32) ((*(s32 *)((u8 *)(&D_auto_8037FD88) + 0)) + (u8 *)&D_auto_8037FD80);
            D_8037A174 = temp_v1 + 8;
            gfxDrawTextureTileScaled(&D_8037A174, (*(s32 *)((u8 *)(&D_auto_8037FD88) + 0)) + temp_s7, 2, 1, 9, 9, 0x20, 0x20, *temp_s1, *temp_s0_2 + 0x32, 9, 9, 0, 0, temp_f20, temp_f20);
            temp_v1_2 = D_8037A174;
            temp_v1_2[0].words.w0 = 0xFD100000;
            temp_v1_2[1].words.w0 = 0xE8000000;
            temp_v1_2[1].words.w1 = 0;
            temp_v1_2[3].words.w1 = 0;
            temp_v1_2[2].words.w0 = sp54;
            temp_v1_2[2].words.w1 = 0x07000000;
            temp_v1_2[3].words.w0 = 0xE6000000;
            temp_v1_2[4].words.w0 = 0xF0000000;
            temp_v1_2[5].words.w1 = 0;
            temp_v1_2[4].words.w1 = sp5C;
            temp_v1_2[5].words.w0 = 0xE7000000;
            temp_v1_2[0].words.w1 = (u32) ((*(s32 *)((u8 *)(&D_auto_8037FD88) - 4)) + (u8 *)&D_auto_8037FD80);
            D_8037A174 = temp_v1_2 + 6;
            gfxDrawTextureTileScaled(&D_8037A174, (*(s32 *)((u8 *)(&D_auto_8037FD88) - 4)) + temp_s7, 2, 1, 9, 9, 0x20, 0x20, *temp_s1 + 0x46, *temp_s0_2 + 0x32, 9, 9, 0, 0, temp_f20, temp_f20);
            var_a0 = var_s5 - 1;
        } while ((var_s5 & 0xFFFF) < (D_auto_8037A140 + 1));
    }
}

void hudDrawStatusFourPlayers(void) {
    s32 sp44;
    f32 temp_f20;
    s32 *temp_s0_2;
    s32 *temp_s1;
    s32 temp_s0;
    s32 var_s0;
    s32 var_s5;
    PlayerRecord *temp_s2;
    void *temp_v0;
    void *temp_v0_2;
    void *temp_v0_3;
    void *temp_v0_4;
    Gfx *temp_v1;
    Gfx *temp_v1_2;

    temp_v0 = playerGetRecord(0);
    textSetColor((*(u8 *)((u8 *)(temp_v0) + 0x1BC)), (*(u8 *)((u8 *)(temp_v0) + 0x1BD)), (*(u8 *)((u8 *)(temp_v0) + 0x1BE)), 0xFF);
    hudDrawStatusPanelSmall(0x17, 0xF);
    temp_v0_2 = playerGetRecord(1);
    textSetColor((*(u8 *)((u8 *)(temp_v0_2) + 0x1BC)), (*(u8 *)((u8 *)(temp_v0_2) + 0x1BD)), (*(u8 *)((u8 *)(temp_v0_2) + 0x1BE)), 0xFF);
    hudDrawStatusPanelSmall(0xA3, 0xF);
    temp_v0_3 = playerGetRecord(2);
    textSetColor((*(u8 *)((u8 *)(temp_v0_3) + 0x1BC)), (*(u8 *)((u8 *)(temp_v0_3) + 0x1BD)), (*(u8 *)((u8 *)(temp_v0_3) + 0x1BE)), 0xFF);
    hudDrawStatusPanelSmall(0x17, 0x7B);
    temp_v0_4 = playerGetRecord(3);
    textSetColor((*(u8 *)((u8 *)(temp_v0_4) + 0x1BC)), (*(u8 *)((u8 *)(temp_v0_4) + 0x1BD)), (*(u8 *)((u8 *)(temp_v0_4) + 0x1BE)), 0xFF);
    hudDrawStatusPanelSmall(0xA3, 0x7B);
    textSetColor(0xFFU, 0xFFU, 0xFFU, 0xFF);
    tableSelectIndex(4);
    var_s5 = 0;
    if (D_auto_8037A140 > 0) {
        temp_f20 = D_80075178;
        sp44 = 0xF5000100;
        var_s0 = 0 & 0xFFFF;
        do {
            temp_s2 = playerGetRecord(var_s0);
            gfxSetTextRenderState(&D_8037A174);
            temp_s0 = var_s0 * 4;
            temp_s1 = temp_s0 + (u8 *)&D_801428E4;
            temp_s0_2 = temp_s0 + (u8 *)&D_auto_801428F4;
            var_s5 += 1;
            textSetPosition(*temp_s1, *temp_s0_2);
            textDrawString(&D_8037A174, &D_800750D8);
            textSetPosition(*temp_s1 + 0x64, *temp_s0_2);
            textDrawNumberReversed(&D_8037A174, temp_s2->counter);
            textSetPosition(*temp_s1, *temp_s0_2 + 0xA);
            textDrawString(&D_8037A174, &D_800750E0);
            textSetPosition(*temp_s1 + 0x64, *temp_s0_2 + 0xA);
            textDrawNumberReversed(&D_8037A174, temp_s2->value030);
            textSetPosition(*temp_s1, *temp_s0_2 + 0x14);
            textDrawString(&D_8037A174, &D_800750EC);
            textSetPosition(*temp_s1 + 0x64, *temp_s0_2 + 0x14);
            textDrawNumberReversed(&D_8037A174, temp_s2->value02C);
            textSetPosition(*temp_s1, *temp_s0_2 + 0x1E);
            textDrawString(&D_8037A174, &D_800750FC);
            textSetPosition(*temp_s1 + 0x6E, *temp_s0_2 + 0x1E);
            textDrawTimeReversed((s32)&D_8037A174, D_auto_801B4AAC / 30);
            textSetPosition(*temp_s1 + 0xD, *temp_s0_2 + 0x32);
            textDrawString(&D_8037A174, &D_8007510C);
            textSetPosition(*temp_s1 + 0x53, *temp_s0_2 + 0x32);
            textDrawString(&D_8037A174, &D_80075114);
            temp_v1 = D_8037A174;
            temp_v1[1].words.w0 = 0xBA000E02;
            temp_v1[0].words.w0 = 0xFCFFFFFF;
            temp_v1[0].words.w1 = 0xFFFCF279;
            temp_v1[1].words.w1 = 0x8000;
            temp_v1[2].words.w0 = 0xFD100000;
            temp_v1[3].words.w0 = 0xE8000000;
            temp_v1[3].words.w1 = 0;
            temp_v1[5].words.w1 = 0;
            temp_v1[6].words.w1 = 0x073FC000;
            temp_v1[7].words.w1 = 0;
            temp_v1[4].words.w0 = sp44;
            temp_v1[4].words.w1 = 0x07000000;
            temp_v1[5].words.w0 = 0xE6000000;
            temp_v1[6].words.w0 = 0xF0000000;
            temp_v1[7].words.w0 = 0xE7000000;
            temp_v1[2].words.w1 = (u32) ((*(s32 *)((u8 *)(&D_auto_8037FD88) + 0)) + (u8 *)&D_auto_8037FD80);
            D_8037A174 = temp_v1 + 8;
            gfxDrawTextureTileScaled(&D_8037A174, (*(s32 *)((u8 *)(&D_auto_8037FD88) + 0)) + (u8 *)&D_auto_8037FF80, 2, 1, 9, 9, 0x20, 0x20, *temp_s1, *temp_s0_2 + 0x32, 9, 9, 0, 0, temp_f20, temp_f20);
            temp_v1_2 = D_8037A174;
            temp_v1_2[0].words.w0 = 0xFD100000;
            temp_v1_2[1].words.w0 = 0xE8000000;
            temp_v1_2[1].words.w1 = 0;
            temp_v1_2[3].words.w1 = 0;
            temp_v1_2[4].words.w1 = 0x073FC000;
            temp_v1_2[5].words.w1 = 0;
            temp_v1_2[2].words.w0 = sp44;
            temp_v1_2[2].words.w1 = 0x07000000;
            temp_v1_2[3].words.w0 = 0xE6000000;
            temp_v1_2[4].words.w0 = 0xF0000000;
            temp_v1_2[5].words.w0 = 0xE7000000;
            temp_v1_2[0].words.w1 = (u32) ((*(s32 *)((u8 *)(&D_auto_8037FD88) - 4)) + (u8 *)&D_auto_8037FD80);
            D_8037A174 = temp_v1_2 + 6;
            gfxDrawTextureTileScaled(&D_8037A174, (*(s32 *)((u8 *)(&D_auto_8037FD88) - 4)) + (u8 *)&D_auto_8037FF80, 2, 1, 9, 9, 0x20, 0x20, *temp_s1 + 0x46, *temp_s0_2 + 0x32, 9, 9, 0, 0, temp_f20, temp_f20);
            var_s0 = var_s5 & 0xFFFF;
        } while ((var_s5 & 0xFFFF) < D_auto_8037A140);
    }
}
#else
INCLUDE_ASM("span_1000", hudDrawStatusPanelDetails);
INCLUDE_ASM("span_1000", hudDrawStatusTwoPlayers);
INCLUDE_ASM("span_1000", hudDrawStatusThreePlayers);
INCLUDE_ASM("span_1000", hudDrawStatusFourPlayers);
#endif
