#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "game/saved_settings.h"
#include "sdk/format_calls.h"
#include "game/rom_span.h"
#include "include_asm.h"
#include "game/results_display.h"
#include <ultra64.h>
#include "span_1000/code_800abfd0.h"

/* What the screen says to a code, by its answer. */
char *codeMessages[] = {
    "Invalid Code",
    "UNLIMITED AMMO",
    "ALL WEAPONS",
    "INVULNERABLE",
    "TOD CHEAT",
    "INVISIBLE",
    "HURL MODE",
    "STORM RAVENS",
    "RUN STORY",
    "TRIPPY",
    "UNLIMITED LIVES",
    "CAMPAIGN GANGS",
    "FROGS",
    "TOADS",
    "VALID LEVEL CODE",
};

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

void screenDraw09Menu(s32 index) {
    s32 mode;
    s32 row, column;
    s32 shift;
    s32 left;
    u8 *letters;
    s32 x, y, textY;

    gDPPipeSync(D_803276D4++);
    gDPSetCycleType(D_803276D4++, G_CYC_1CYCLE);
    gDPSetCombine(D_803276D4++, 0xFFFFFF, 0xFFFCF279);
    gDPSetRenderMode(D_803276D4++, 0x0F0A4000, 0);
    gDPSetTexturePersp(D_803276D4++, G_TP_NONE);
    gDPSetTextureLOD(D_803276D4++, G_TL_TILE);
    gDPSetTextureFilter(D_803276D4++, G_TF_POINT);
    gDPSetTextureConvert(D_803276D4++, G_TC_FILT);
    gDPSetTextureLUT(D_803276D4++, G_TT_RGBA16);
    gfxAppendFilledRect(&D_803276D4, D_auto_803275F8, 70, 320, 240, 0, 0, 0, 255);
    gDPSetCombine(D_803276D4++, 0xFFFFFF, 0xFFFCF279);
    gDPSetTextureLUT(D_803276D4++, G_TT_RGBA16);
    mode = tableSelectMode(0);
    if (D_auto_80327674) {
        SCREEN_DRAW_PICTURE(14, 0, 0, 320, 70)
    }
    gDPSetRenderMode(D_803276D4++, 0x504240, 0);
    SCREEN_DRAW_PICTURE(16, D_auto_803275F8, 57, 320, 183)
    tableSelectMode(mode);
    SCREEN_DRAW_PICTURE(9, D_auto_803275F8 + 82, 22, 156, 30)
    gfxAppendFilledRect(&D_803276D4, D_auto_803275F8 + 32, 75, 256, 90, 0, 0, 0, 128);
    gfxAppendFilledRect(&D_803276D4, D_auto_803275F8 + 140, 165, 148, 41, 0, 0, 0, 128);
    gDPSetCombine(D_803276D4++, 0xFFFFFF, 0xFFFCF279);
    gDPSetTextureLUT(D_803276D4++, G_TT_RGBA16);
    SCREEN_DRAW_PICTURE(1, D_auto_803275F8 + 32, 75, 5, 90)
    SCREEN_DRAW_PICTURE(2, D_auto_803275F8 + 37, 75, 246, 5)
    SCREEN_DRAW_PICTURE(3, D_auto_803275F8 + 283, 75, 5, 131)
    SCREEN_DRAW_PICTURE(4, D_auto_803275F8 + 145, 201, 138, 5)
    SCREEN_DRAW_PICTURE(5, D_auto_803275F8 + 140, 165, 5, 41)
    SCREEN_DRAW_PICTURE(6, D_auto_803275F8 + 37, 160, 246, 5)
    SCREEN_DRAW_PICTURE(7, D_auto_803275F8 + 37, 138, 246, 5)
    gfxSetTextRenderState((Gfx **)&D_803276D4);
    tableSelectIndex(2);
    textSetScale(1.0f, 1.0f);
    textSetColor(200, 200, 200, 255);
    shift = 0;
    letters = D_80135680;
    for (row = 0; row < 2; row++) {
        for (column = 0; column < 11; column++) {
            x = column * 21 + 47;
            y = row * 21 + 85;
            if (D_80328424 == row && D_80328420 == column) {
                gDPSetPrimColor(D_803276D4++, 1, 1, 255, 170, 0, 255);
                gfxDrawTextureTileScaled(&D_803276D4, (u8 *)SCREEN_PICTURE(8), 3, 1, 24, 24, 32, 32, x + shift + D_auto_803275F8 - 5,
                                         y - 5, 21, 21, 0, 0, 1.0f, 1.0f);
            }
            textSetPosition(x + shift + D_auto_803275F8, y);
            textDrawGlyph(&D_803276D4, letters[column]);
        }
        shift = 11;
        letters = D_8013568C;
    }
    left = (246 - D_80328428 * 21) / 2;
    for (row = 0; row < D_80328428; row++) {
        x = row * 21 + 40;
        textSetPosition(left + x + D_auto_803275F8, 146);
        textDrawGlyph(&D_803276D4, D_80328430[row]);
    }
    tableSelectIndex(3);
    if (D_80328424 == 2 && D_80328420 == 0) {
        textSetColor(255, 150, 0, 255);
    }
    textSetPosition(D_auto_803275F8 + 169, 125);
    textDrawString((s32 *)&D_803276D4, "Erase");
    if (D_80328424 == 2 && D_80328420 == 1) {
        textSetColor(255, 150, 0, 255);
    } else {
        textSetColor(200, 200, 200, 255);
    }
    textSetPosition(D_auto_803275F8 + 230, 125);
    textDrawString((s32 *)&D_803276D4, "Enter");
    textSetColor(200, 200, 200, 255);
    if (D_80328440 != -1) {
        textSetPosition(D_auto_803275F8 + 150, 169);
        textDrawString((s32 *)&D_803276D4, codeMessages[D_80328440]);
    }
    textSetColor(200, 200, 200, 255);
    tableSelectIndex(3);
    textSetPosition(D_auto_803275F8 + 251, 209);
    textDrawString((s32 *)&D_803276D4, "HELP");
    mode = tableSelectMode(0);
    if (D_80327614) {
        gfxAppendFilledRect(&D_803276D4, 62, 76, 195, 103, 0, 0, 0, 200);
        gDPSetCombine(D_803276D4++, 0xFFFFFF, 0xFFFCF279);
        gDPSetTextureLUT(D_803276D4++, G_TT_RGBA16);
        gDPSetRenderMode(D_803276D4++, 0x504240, 0);
        SCREEN_DRAW_PICTURE(13, 71, 86, 9, 9)
        SCREEN_DRAW_PICTURE(2, 84, 86, 9, 9)
        SCREEN_DRAW_PICTURE(7, 71, 101, 9, 9)
        SCREEN_DRAW_PICTURE(9, 84, 101, 9, 9)
        SCREEN_DRAW_PICTURE(1, 84, 116, 9, 9)
        SCREEN_DRAW_PICTURE(11, 84, 131, 9, 9)
        SCREEN_DRAW_PICTURE(12, 84, 161, 9, 9)
        gfxSetTextRenderState((Gfx **)&D_803276D4);
        textSetColor(200, 200, 20, 160);
        tableSelectIndex(3);
        textSetPosition(103, 86);
        textDrawString((s32 *)&D_803276D4, "HIGHLIGHT UP-DOWN");
        textSetPosition(103, 101);
        textDrawString((s32 *)&D_803276D4, "HIGHLIGHT LEFT-RIGHT");
        textSetPosition(103, 116);
        textDrawString((s32 *)&D_803276D4, "PREVIOUS SCREEN");
        textSetPosition(103, 131);
        textDrawString((s32 *)&D_803276D4, "SELECT");
        textSetPosition(103, 161);
        textDrawString((s32 *)&D_803276D4, "EXIT HELP");
    }
    gDPSetCombine(D_803276D4++, 0xFFFFFF, 0xFFFCF279);
    gDPSetTextureLUT(D_803276D4++, G_TT_RGBA16);
    gDPSetRenderMode(D_803276D4++, 0x504240, 0);
    SCREEN_DRAW_PICTURE(12, D_auto_803275F8 + 238, 209, 9, 9)
    tableSelectMode(mode);
}
#include "game/sys_80076000.h"
#include "shared/bt_menu_render.h"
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


inline void passwordEncode(u32 arg0, u8 *arg1) {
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

inline u32 bitsXorStrideTable(u32 value)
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
        if (time > 1750000) {
            formatString(out, D_80074314);
        } else {
            formatString(out, D_80074320);
        }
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
