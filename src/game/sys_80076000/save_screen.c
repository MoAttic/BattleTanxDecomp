#include "game/saved_settings.h"
#include "game/unit_actions.h"
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "game/cart_boot.h"
#include "include_asm.h"

INCLUDE_DATA("span_1000", D_800D0D28);

#include <ultra64.h>
#include "game/sys_80076000.h"
#include "shared/bt_menu_render.h"
#include "shared/bt_span_1000_code_8007963c.h"
#include "span_1000/code_800abfd0.h"
/** Look for a Controller Pak and read its notes and its free space. D_80328160 tells how it went, 0 for well. */
static inline void probePak(void) {
    D_8032815C = controllerFirstConnectedIndex();
    if (D_8032815C) {
        D_80328160 = controllerPakProbe(D_8032815C);
        if (D_80328160 == 2 || D_80328160 == 0) {
            D_80328160 = pakGetFileStateLocked(D_8032815C, D_80327F50, &D_80328168);
            if (D_80328160) {
                return;
            }
            D_80328160 = controllerPakFreeBytes(D_8032815C, &D_80328164);
        }
    } else {
        D_80328160 = 0;
    }
    if (!D_80328160) {
        D_80328160 = D_80126710;
    }
}

inline void screenLoadImage8(void) {
    u32 temp_s0;

    temp_s0 = &D_auto_B04B3280 - &D_auto_B04B1300;
    cartDmaRead(&D_auto_B04B1300, D_803DA800, temp_s0);
    arithDecompressBlock(temp_s0, D_803DA800, 0x25800U, D_803275F4);
    fontInitTable(1U);
    D_80328150 = 0;
    D_80328158 = 0;
    D_80328159 = 0;
    D_auto_8032815A = 0;
    D_auto_80328154 = 0;
    D_auto_80328170 = 0;
}
void saveScreenDrawEntries(u8);

void saveScreenDraw(void) {
    s32 left;
    s32 mode;
    u8 name[16];

    gDPPipeSync(D_803276D4++);
    gDPSetCycleType(D_803276D4++, G_CYC_1CYCLE);
    gDPSetCombine(D_803276D4++, 0xFFFFFF, 0xFFFCF279);
    gDPSetRenderMode(D_803276D4++, 0x0F0A4000, 0);
    gDPSetTexturePersp(D_803276D4++, G_TP_NONE);
    gDPSetTextureLOD(D_803276D4++, G_TL_TILE);
    gDPSetTextureFilter(D_803276D4++, G_TF_POINT);
    gDPSetTextureConvert(D_803276D4++, G_TC_FILT);
    gDPSetTextureLUT(D_803276D4++, G_TT_RGBA16);
    left = D_auto_803275F8;
    gfxAppendFilledRect(&D_803276D4, left < 0 ? 0 : left, 70, left + 320, 170, 0, 0, 0, 255);
    gDPSetCombine(D_803276D4++, 0xFFFFFF, 0xFFFCF279);
    gDPSetTextureLUT(D_803276D4++, G_TT_RGBA16);
    mode = tableSelectMode(0);
    if (D_auto_80327674) {
        SCREEN_DRAW_PICTURE(14, 0, 0, 320, 70)
    }
    gDPSetRenderMode(D_803276D4++, 0x504240, 0);
    tableSelectMode(mode);
    SCREEN_DRAW_PICTURE(3, D_auto_803275F8 + 53, 22, 213, 29)
    gfxSetTextRenderState((Gfx **)&D_803276D4);
    textSetColor(255, 80, 0, 255);
    tableSelectIndex(3);
    textSetScale(1.0f, 1.0f);
    textSetPosition(0, 85);
    switch (D_auto_80328170) {
    case 8:
        textDrawStringCentered(&D_803276D4, "Controller Pak Connection Error", D_auto_803275F8, D_auto_803275F8 + 320);
        textSetPosition(100, 130);
        textDrawStringCentered(&D_803276D4, "B: Cancel     A: Check connection", 0, 320);
        break;
    case 9:
        textDrawStringCentered(&D_803276D4, "Corrupt Controller Pak detected", D_auto_803275F8, D_auto_803275F8 + 320);
        textSetPosition(0, 125);
        textDrawStringCentered(&D_803276D4, "A: Attempt Repair (data may be lost)", D_auto_803275F8, D_auto_803275F8 + 320);
        textSetPosition(100, 140);
        textDrawStringCentered(&D_803276D4, "B: Continue without saving", 0, 320);
        break;
    case 10:
        textDrawStringCentered(&D_803276D4, "Controller Pak has been swapped", D_auto_803275F8, D_auto_803275F8 + 320);
        textSetPosition(0, 105);
        textDrawStringCentered(&D_803276D4, "Use this Controller Pak?", D_auto_803275F8, D_auto_803275F8 + 320);
        textSetPosition(100, 130);
        textDrawStringCentered(&D_803276D4, "B: Cancel     A: OK", 0, 320);
        saveScreenDrawEntries(0);
        break;
    case 11:
        textDrawStringCentered(&D_803276D4, "Save Game Error", D_auto_803275F8, D_auto_803275F8 + 320);
        textSetPosition(100, 130);
        textDrawStringCentered(&D_803276D4, "B: Cancel     A: Retry", 0, 320);
        break;
    case 7:
        textDrawStringCentered(&D_803276D4, "Save Game", D_auto_803275F8, D_auto_803275F8 + 320);
        textSetPosition(100, 130);
        textDrawStringCentered(&D_803276D4, "B: Cancel     A: Save", 0, 320);
        saveScreenDrawEntries(0);
        break;
    case 6:
        textDrawStringCentered(&D_803276D4, "Create BattleTanx Note", D_auto_803275F8, D_auto_803275F8 + 320);
        textSetPosition(100, 130);
        textDrawStringCentered(&D_803276D4, "B: Cancel     A: Create", 0, 320);
        saveScreenDrawEntries(0);
        break;
    case 2:
        textDrawStringCentered(&D_803276D4, "No Controller Pak found", D_auto_803275F8, D_auto_803275F8 + 320);
        textSetPosition(0, 100);
        textDrawStringCentered(&D_803276D4, "Insert Controller Pak now", D_auto_803275F8, D_auto_803275F8 + 320);
        textSetPosition(100, 130);
        textDrawStringCentered(&D_803276D4, "B: Cancel     A: Check for Controller Pak", 0, 320);
        break;
    case 3:
        textDrawStringCentered(&D_803276D4, "No Controller Pak found", D_auto_803275F8, D_auto_803275F8 + 320);
        textSetPosition(0, 100);
        textDrawStringCentered(&D_803276D4, "You will not be able to save", D_auto_803275F8, D_auto_803275F8 + 320);
        textSetPosition(100, 130);
        textDrawStringCentered(&D_803276D4, "B: Cancel     A: Check for Controller Pak", 0, 320);
        break;
    case 4:
    case 5:
        textDrawStringCentered(&D_803276D4, "Are you sure you want to delete", D_auto_803275F8 + 24, D_auto_803275F8 + 296);
        textSetPosition(D_auto_803275F8 + 24, 100);
        entryNameDecode(name, D_80327F5E + D_80328150 * 32);
        textDrawStringCentered(&D_803276D4, (char *)name, D_auto_803275F8 + 24, D_auto_803275F8 + 296);
        textSetPosition(D_auto_803275F8 + 24, 120);
        textDrawStringCentered(&D_803276D4, "B: Cancel     A: Delete", D_auto_803275F8 + 24, D_auto_803275F8 + 296);
        saveScreenDrawEntries(1);
        break;
    case 0:
        textDrawStringCentered(&D_803276D4, "Select which Game Note to delete", D_auto_803275F8 + 24, D_auto_803275F8 + 296);
        textSetPosition(D_auto_803275F8 + 24, 120);
        textDrawStringCentered(&D_803276D4, "B: Exit     A: Delete", D_auto_803275F8 + 24, D_auto_803275F8 + 296);
        saveScreenDrawEntries(1);
        break;
    case 1:
        textDrawStringCentered(&D_803276D4, "No space for BattleTanx Game Note", D_auto_803275F8 + 24, D_auto_803275F8 + 296);
        textSetPosition(D_auto_803275F8 + 24, 100);
        textDrawStringCentered(&D_803276D4, "Select which Game Note to delete", D_auto_803275F8 + 24, D_auto_803275F8 + 296);
        textSetPosition(D_auto_803275F8 + 24, 120);
        textDrawStringCentered(&D_803276D4, "B: Exit     A: Delete", D_auto_803275F8 + 24, D_auto_803275F8 + 296);
        saveScreenDrawEntries(1);
        break;
    }
}

void saveScreenDraw(void);
s32 savePakProbe(void);
s32 saveFindSlotByName(void);
s32 saveScreenHandleInput(void);

u16 saveScreenRun(void) {
    u8 action = 0;
    u16 next = 10;
    u16 back = 10;

    screenLoadImage8();
    switch (D_80134E75) {
    case 0:
        back = 0;
        savePakProbe();
        if (!D_8032815C) {
            return 0;
        }
        if (D_80328160) {
        switch (D_80328160) {
        case 4:
            D_auto_80328170 = 8;
            break;
        case 10:
            D_auto_80328170 = 9;
            break;
        case 11:
            D_auto_80328170 = 8;
            break;
        case 1:
            D_auto_80328170 = 2;
            break;
        case 2:
            D_auto_80328170 = 0;
            next = 0;
            break;
        }
        } else {
            D_auto_80328170 = 0;
            next = 0;
        }
        break;
    case 1:
        back = 2;
        savePakProbe();
        if (!D_8032815C) {
            D_auto_80328170 = 3;
            break;
        }
        if (D_80328160) {
        switch (D_80328160) {
        case 2:
            D_auto_80328170 = 10;
            break;
        case 4:
            D_auto_80328170 = 8;
            break;
        case 10:
            D_auto_80328170 = 9;
            break;
        case 11:
            D_auto_80328170 = 8;
            break;
        case 1:
            D_auto_80328170 = 2;
            break;
        }
        } else {
            D_8032816C = saveFindSlotByName();
            if (D_8032816C != -1) {
                return 2;
            }
            if (D_80328164 > 256 && D_80328168 < 16) {
                saveSettingsInitDefaults();
                D_auto_80328170 = 6;
            } else {
                D_auto_80328170 = 1;
            }
        }
        break;
    case 2:
        back = 2;
        if (!D_8032815C) {
            D_auto_80328170 = 2;
            break;
        }
        if (D_80328160) {
        switch (D_80328160) {
        case -69:
            D_auto_80328170 = 11;
            break;
        case 2:
            D_auto_80328170 = 10;
            break;
        case 4:
            D_auto_80328170 = 8;
            break;
        case 10:
            D_auto_80328170 = 9;
            break;
        case 11:
            D_auto_80328170 = 8;
            break;
        case 1:
            D_auto_80328170 = 2;
            break;
        }
        } else {
            D_8032816C = saveFindSlotByName();
            if (D_8032816C != -1) {
                return saveSettingsApplyLoaded() == 0 ? 11 : 10;
            }
            if (D_80328164 > 256 && D_80328168 < 16) {
                saveSettingsInitDefaults();
                D_auto_80328170 = 6;
            } else {
                D_auto_80328170 = 1;
            }
        }
        break;
    case 3:
        back = 3;
        if (!D_8032815C) {
            D_auto_80328170 = 2;
            break;
        }
        if (D_80328160) {
        switch (D_80328160) {
        case -69:
            D_auto_80328170 = 11;
            break;
        case 2:
            D_auto_80328170 = 10;
            break;
        case 4:
            D_auto_80328170 = 8;
            break;
        case 10:
            D_auto_80328170 = 9;
            break;
        case 11:
            D_auto_80328170 = 8;
            break;
        case 1:
            D_auto_80328170 = 2;
            break;
        }
        } else {
            D_8032816C = saveFindSlotByName();
            if (D_8032816C != -1) {
                D_auto_80328170 = 7;
            } else if (D_80328164 > 256 && D_80328168 < 16) {
                D_auto_80328170 = 6;
            } else {
                D_auto_80328170 = 1;
            }
        }
        break;
    }
    while (!action) {
        flag802E17D0Set();
        flag802E17D0WaitClear();
        action = saveScreenHandleInput();
        frameInitTarget();
        D_803276D4 = D_803276D0 + D_803276D8 * 0x2200;
        saveScreenDraw();
        gSPEndDisplayList(D_803276D4++);
        frameCallList0(D_803276D0 + D_803276D8 * 0x2200);
        D_803276D8 = D_803276D8 + 1 < 3 ? D_803276D8 + 1 : 0;
        audioSlotsEnableAll();
        frameSubmitFramebuffer();
    }
    switch (action) {
    case 5:
        return 10;
    case 3:
        return 11;
    case 4:
        return back;
    case 2:
    default:
        return next;
    }
}
#include "game/sys_80076000.h"
inline s32 savePakProbe(void) {
    probePak();
    return D_80328160;
}

#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "shared/bt_span_1000_code_8007a470.h"

#include "game/sys_80076000.h"
s32 saveFindSlotByName(void) {
    s32 i;
    s32 j;
    u8 *name;

    for (i = 0; i < 15; i++) {
        name = &D_80327F5E[i * 32];
        for (j = 0; j < 16; j++) {
            if (*name++ != D_80126718[j]) {
                break;
            }
        }
        if (j == 16) {
            return i;
        }
    }
    return -1;
}
s32 controllerPakFindFile(s32, s32 *);
s32 controllerStatusLocked(s32);

s32 saveScreenHandleInput(void) {
    s32 result = 0;
    s32 buttons = menuRepeatUpdate(0, 0);

    if (buttons & 0xFF) {
        D_auto_80134E70 = 1;
    }
    switch (D_auto_80328170) {
    case 8:
        if (buttons & 0x20) {
            result = 4;
        } else if (buttons & 0x10) {
            probePak();
            result = 5;
        }
        break;
    case 9:
        if (buttons & 0x20) {
            D_80134E74 = 0;
            result = 4;
        } else if (buttons & 0x10) {
            controllerStatusLocked(D_8032815C);
            probePak();
            result = 5;
        }
        break;
    case 10:
        menuMoveCursorClamped(buttons & 0xFF);
        if (buttons & 0x20) {
            result = 4;
            D_80134E74 = 0;
        } else if (buttons & 0x10) {
            probePak();
            D_80126710 = 0;
            result = 5;
        }
        break;
    case 11:
        if (buttons & 0x20) {
            result = 4;
        } else if (buttons & 0x10) {
            probePak();
            result = 5;
        }
        break;
    case 0:
        menuMoveCursorClamped(buttons & 0xFF);
        if (buttons & 0x20) {
            result = 4;
        } else if (buttons & 0x10) {
            if (D_80327F50[D_80328150].size && D_80327F50[D_80328150].name[0]) {
                D_auto_80328170 = 4;
            }
        }
        break;
    case 4:
        if (buttons & 0x20) {
            D_auto_80328170 = 0;
        } else if (buttons & 0x10) {
            D_80328160 = controllerPakFileOpA(D_8032815C, &D_80327F50[D_80328150]);
            if (D_80328160) {
                result = 5;
            } else {
                D_auto_80328170 = 0;
                probePak();
            }
        }
        break;
    case 1:
        menuMoveCursorClamped(buttons & 0xFF);
        if (buttons & 0x20) {
            D_80134E74 = 0;
            result = 4;
        } else if (buttons & 0x10) {
            if (D_80327F50[D_80328150].size && D_80327F50[D_80328150].name[0]) {
                D_auto_80328170 = 5;
            }
        }
        break;
    case 5:
        if (buttons & 0x20) {
            D_auto_80328170 = 1;
        } else if (buttons & 0x10) {
            D_80328160 = controllerPakFileOpA(D_8032815C, &D_80327F50[D_80328150]);
            if (D_80328160) {
                result = 5;
            } else {
                probePak();
                result = 5;
            }
        }
        break;
    case 6:
        menuMoveCursorClamped(buttons & 0xFF);
        if (buttons & 0x20) {
            D_80134E74 = 0;
            result = 4;
        } else if (buttons & 0x10) {
            D_80328160 = controllerPakFindFile(D_8032815C, &D_8032816C);
            if (!D_80328160) {
                D_80328160 = controllerPakWritePageVerified(D_8032815C, D_8032816C, &D_auto_80328180);
            }
            if (!D_80328160) {
                result = 2;
                probePak();
            }
            if (D_80328160) {
                D_80134E74 = 0;
                result = 5;
            }
        }
        break;
    case 3:
        if (buttons & 0x10) {
            controllerSystemRescan();
            probePak();
            if (D_8032815C) {
                D_80134E74 = 1;
                result = 5;
            }
        } else if (buttons & 0x20) {
            D_80134E74 = 0;
            result = 4;
        }
        break;
    case 7:
        if (buttons & 0x10) {
            result = 5;
            controllerPakFindSaveEntry();
            if (!D_80328160) {
                result = 3;
            }
        }
        if (buttons & 0x20) {
            result = 3;
        }
        break;
    case 2:
        if (buttons & 0x10) {
            controllerSystemRescan();
            probePak();
            if (D_8032815C) {
                D_80134E74 = 1;
                result = 5;
            }
        } else if (buttons & 0x20) {
            result = 4;
            D_80134E74 = 0;
        }
        break;
    }
    return result;
}

void saveScreenDrawEntries(u8 highlight) {
    s32 i;
    u8 name[16];

    if (!D_8032815C || (D_80328160 != 0 && D_80328160 >= 3)) {
        return;
    }
    if (!(D_auto_80134E70++ & 63)) {
        probePak();
    }
    /* The list does not move on here, so the next command replaces the sync. */
    gDPPipeSync(D_803276D4);
    gDPSetCombine(D_803276D4++, 0xFFFFFF, 0xFFFCF279);
    gDPSetTextureLUT(D_803276D4++, G_TT_RGBA16);
    gDPSetRenderMode(D_803276D4++, 0x504240, 0);
    SCREEN_DRAW_PICTURE(4, D_auto_803275F8 + 26, 151, 267, 71)
    if (D_80328158) {
        SCREEN_DRAW_PICTURE(2, D_auto_803275F8 + 26, 153, 13, 13)
        D_80328158--;
    }
    if (D_80328159) {
        SCREEN_DRAW_PICTURE(1, D_auto_803275F8 + 26, 193, 14, 12)
        D_80328159--;
    }
    gfxSetTextRenderState((Gfx **)&D_803276D4);
    tableSelectIndex(1);
    textSetPosition(D_auto_803275F8 + 259, 141);
    textDrawString((s32 *)&D_803276D4, "Used:");
    textSetPosition(D_auto_803275F8 + 240, 210);
    textDrawString((s32 *)&D_803276D4, "Free:");
    textSetPosition(D_auto_803275F8 + 281, 210);
    textDrawNumberReversed(&D_803276D4, D_80328164 / 256);
    for (i = 0; i < 5; i++) {
        if (i + D_80328150 < 16) {
            textSetPosition(D_auto_803275F8 + 43, i * 10 + 155);
            if (highlight && i == 0) {
                textSetColor(200, 200, 200, 255);
            } else {
                textSetColor(255, 80, 0, 255);
            }
            if (!D_80327F50[i + D_80328150].name[0]) {
                textDrawString((s32 *)&D_803276D4, "Empty");
            } else {
                entryNameDecode(name, D_80327F50[i + D_80328150].name);
                textDrawString((s32 *)&D_803276D4, name);
                textDrawString((s32 *)&D_803276D4, ".");
                entryNameDecode(name, D_80327F50[i + D_80328150].extension);
                textDrawString((s32 *)&D_803276D4, name);
            }
            textSetPosition(D_auto_803275F8 + 276, i * 10 + 155);
            textDrawNumberReversed(&D_803276D4, D_80327F50[i + D_80328150].size >> 8);
        }
    }
}

void saveSettingsInitDefaults(void) {
    SavedSettings *settings = D_80134E78;
    SavedSettings *next, *third;
    SavedSettings *dest;

    settings->level = 1;
    next = D_80134E78;
    settings->version = 0x42A;
    settings->versionCopy = 0x42A;
    next->difficulty = 0;
    third = D_80134E78;
    next->score = 0;
    next->stage = 0;
    third->controllerPreset = 0;
    dest = D_80134E78;
    third->lives = 9;
    dest->preset = *(SavedPreset *)controllerGetPreset(0);
}

s32 controllerPakFindSaveEntry(void) {
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;

    temp_v0 = controllerFirstConnectedIndex();
    D_8032815C = temp_v0;
    if (temp_v0 != 0) {
        temp_v0_2 = controllerPakProbe(temp_v0);
        D_80328160 = temp_v0_2;
        if (((temp_v0_2 == 2) | (temp_v0_2 == 0)) != 0) {
            temp_v0_3 = pakGetFileStateLocked(D_8032815C, &D_80327F50, &D_80328168);
            D_80328160 = temp_v0_3;
            if (temp_v0_3 == 0) {
                D_80328160 = controllerPakFreeBytes(D_8032815C, &D_80328164);
                goto block_5;
            }
        } else {
            goto block_5;
        }
    } else {
        D_80328160 = 0;
block_5:
        if (D_80328160 == 0) {
            D_80328160 = D_80126710;
        }
    }
    if ((D_8032815C > 0) && (D_80328160 == 0)) {
        s32 i;
        s32 j;
        s32 found;
        u8 *p;
        for (i = 0; i < 15; i++) {
            p = D_80327F5E + i * 32;
            for (j = 0; j < 16; j++) {
                if (*p++ != D_80126718[j]) {
                    break;
                }
            }
            if (j == 16) {
                found = i;
                goto done;
            }
        }
        found = -1;
done:
        D_8032816C = found;
        if (found != -1) {
            D_80328160 = controllerPakWritePageVerified(D_8032815C, found, &D_auto_80328180);
            if (!D_80328160) {
                return 0;
            }
        }
    }
    return -1;
}

s32 gameStageRequestInit(s8 arg0, s32 arg1, s32 arg2, s16 arg3, u8 arg4, SavedPreset *arg5) {
    ((SavedSettings *)D_80134E78)->level = arg0;
    ((SavedSettings *)D_80134E78)->score = arg1;
    ((SavedSettings *)D_80134E78)->lives = arg2;
    ((SavedSettings *)D_80134E78)->stage = arg3;
    ((SavedSettings *)D_80134E78)->difficulty = D_80134E64;
    ((SavedSettings *)D_80134E78)->effectsVolume = D_80125790;
    ((SavedSettings *)D_80134E78)->musicVolume = D_80125794;
    ((SavedSettings *)D_80134E78)->powerups = D_80134E65;
    ((SavedSettings *)D_80134E78)->powerupRegen = D_80134E66;
    ((SavedSettings *)D_80134E78)->baseDefense = D_80134E67;
    ((SavedSettings *)D_80134E78)->unlimitedAmmo = D_80134E69;
    ((SavedSettings *)D_80134E78)->controllerPreset = arg4;
    ((SavedSettings *)D_80134E78)->preset = *arg5++;
    if (controllerPakFindSaveEntry()) {
        cartWaitCommandDone();
    }
    return 0;
}

#include "game/sys_80076000.h"


void cartWaitCommandDone(void) {
    cartWaitReady();
    screenCallbackTablesInit();
    D_80134E75 = 3;
    do {

    } while (saveScreenRun() == 10);
    cartWaitReady();
}

s32 controllerPakFindSaveEntryAlt(void) {
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 var_a3;

    temp_v0 = controllerFirstConnectedIndex();
    D_8032815C = temp_v0;
    if (temp_v0 != 0) {
        temp_v0_2 = controllerPakProbe(temp_v0);
        D_80328160 = temp_v0_2;
        if (((temp_v0_2 == 2) | (temp_v0_2 == 0)) != 0) {
            temp_v0_3 = pakGetFileStateLocked(D_8032815C, &D_80327F50, &D_80328168);
            D_80328160 = temp_v0_3;
            if (temp_v0_3 == 0) {
                D_80328160 = controllerPakFreeBytes(D_8032815C, &D_80328164);
                goto block_5;
            }
        } else {
            goto block_5;
        }
    } else {
        D_80328160 = 0;
block_5:
        if (D_80328160 == 0) {
            D_80328160 = D_80126710;
        }
    }
    var_a3 = D_80328160;
    if ((D_8032815C > 0) & (var_a3 == 0)) {
        s32 i;
        s32 j;
        s32 found;
        u8 *p;
        for (i = 0; i < 15; i++) {
            p = D_80327F5E + i * 32;
            for (j = 0; j < 16; j++) {
                if (*p++ != D_80126718[j]) {
                    break;
                }
            }
            if (j == 16) {
                found = i;
                goto done;
            }
        }
        found = -1;
done:
        D_8032816C = found;
        if (found != -1) {
            var_a3 = saveSettingsApplyLoaded();
        }
    }
    return var_a3;
}

s32 saveSettingsApplyLoaded(void) {
    s32 temp_v0;
    s32 result = -1;

    temp_v0 = controllerPakReadPageChecked(D_8032815C, D_8032816C, &D_auto_80328180);
    D_80328160 = temp_v0;
    if (temp_v0 == 0) {
        SavedSettings *settings = D_80134E78;

        D_80134E64 = settings->difficulty;
        D_80125790 = settings->effectsVolume;
        D_80125794 = settings->musicVolume;
        D_80134E65 = settings->powerups;
        D_80134E66 = settings->powerupRegen;
        D_80134E67 = settings->baseDefense;
        D_80134E69 = settings->unlimitedAmmo;
        D_80134E5C = 0;
        D_80134E58 = 1;
        result = 0;
    }
    return result;
}

#include "game/sys_80076000.h"
s32 savePakProbeHasController(void) {
    probePak();
    return D_8032815C > 0;
}

#include "game/sys_80076000.h"


void menuMoveCursorClamped(s32 arg0) {
    s32 temp_v0;
    s32 temp_v1;
    s32 var_a0;
    s32 var_v1;

    var_v1 = 0;
    if (arg0 & 1) {
        var_v1 = -1;
        D_80328158 = 8;
    }
    if (arg0 & 8) {
        var_v1 += 1;
        D_80328159 = 8;
    }
    temp_v0 = D_80328150 + var_v1;
    temp_v1 = temp_v0 & ((s32) ~temp_v0 >> 0x1F);
    D_80328150 = temp_v1;
    var_a0 = 0xF;
    if (temp_v1 < 0xF) {
        var_a0 = temp_v1;
    }
    D_80328150 = var_a0;
}
