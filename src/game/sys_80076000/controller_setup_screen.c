#include "game/saved_settings.h"
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "game/cart_boot.h"
#include "include_asm.h"
#include <ultra64.h>
#include "game/score_display.h"
#include "shared/bt_menu_render.h"
#include "shared/bt_records.h"
#include "shared/bt_externs.h"
#include "shared/bt_menu_render.h"
#include "shared/bt_menu_render.h"
#include "shared/bt_gfx.h"

/**
 * Draw the frame of the results screen, and the password for the next level.
 * @param showCode whether to show the password
 * @param level the level for it
 * @param tanks the tanks for it
 * @param score the score for it
 * @param mode the mode for it
 */
static inline void menuDrawResultsHeader(s32 showCode, s32 level, s32 tanks, s32 score, s32 mode) {
    char value[16];
    char line[32];

    textSetColor(250, 30, 30, 255);
    hudDrawStatusPanelTitled(28, 23, 1, 1);
    hudDrawStatusPanelDetails();
    value803B75ACSet(8);
    textSetColor(255, 0, 0, 255);
    gfxSetTextRenderState(&D_8037A174);
    textSetColor(255, 255, 255, 255);
    tableSelectIndex(4);
    if (showCode) {
        passwordFormatForLevel(level, tanks, score, mode, D_80134E64, value);
        formatString(line, "Code: %s", value);
        textSetPosition(0, 190);
        textDrawStringCentered(&D_8037A174, line, 0, 320);
    }
}

/**
 * Draw the label of the score.
 */
inline void menuDrawLabel800D153C(void) {
    textSetColor(0xFFU, 0xFFU, 0xFFU, 0xFFU);
    textSetPosition(0x2E, 0x3A);
    textDrawString(&D_8037A174, "SCORE:");
}


/**
 * Draw the label of the kills.
 */
inline void menuDrawLabel800D158C(void) {
    textSetColor(0xFFU, 0xFFU, 0xFFU, 0xFFU);
    textSetPosition(0x2E, 0x46);
    textDrawString(&D_8037A174, "KILLS:");
}


/**
 * Draw the label of the par time.
 */
inline void menuDrawLabel800D15DC(void) {
    textSetColor(0xFFU, 0xFFU, 0xFFU, 0xFFU);
    textSetPosition(0x2E, 0x52);
    textDrawString(&D_8037A174, "PAR TIME:");
}


/**
 * Draw the line above the tanks the player starts with.
 */
inline void menuDrawLabel800D162C(void) {
    textSetColor(0xFFU, 0xFFU, 0xFFU, 0xFFU);
    textSetPosition(0x2E, 0x6A);
    textDrawString(&D_8037A174, "YOUR STARTING ARMY:");
}


/**
 * Draw the line above the tanks the player has.
 */
inline void menuDrawLabel800D167C(void) {
    textSetColor(0xFFU, 0xFFU, 0xFFU, 0xFFU);
    textSetPosition(0x2E, 0x6A);
    textDrawString(&D_8037A174, "YOUR ARMY:");
}


/**
 * Draw the line above the bonus tanks.
 */
inline void menuDrawLabel800D16CC(void) {
    textSetColor(0xFFU, 0xFFU, 0xFFU, 0xFFU);
    textSetPosition(0x2E, 0x6A);
    textDrawString(&D_8037A174, "BONUS TANKS WON:");
}


/**
 * Say that there are no bonus tanks.
 */
inline void menuDrawLabel800D171C(void) {
    textSetColor(0xFFU, 0xFFU, 0xFFU, 0xFFU);
    textSetPosition(0x2E, 0x6A);
    textDrawString(&D_8037A174, "NO BONUS TANKS");
}

/**
 * Draw the number of tanks.
 * @param value the number
 */
inline void menuDrawValueWhite6A(s32 value) {
    textSetColor(0xFF, 0xFF, 0xFF, 0xFF);
    textSetPosition(0x10C, 0x6A);
    textDrawNumberDigits(&D_8037A174, value);
}

/**
 * Draw the line above the lost tanks.
 */
inline void menuDrawLabel800D17D4(void) {
    textSetColor(0xFFU, 0xFFU, 0xFFU, 0xFFU);
    textSetPosition(0x2E, 0x6A);
    textDrawString(&D_8037A174, "TANKS LOST:");
}


/**
 * Say that no tank was lost.
 */
inline void menuDrawLabel800D1824(void) {
    textSetColor(0xFFU, 0xFFU, 0xFFU, 0xFFU);
    textSetPosition(0x2E, 0x6A);
    textDrawString(&D_8037A174, "NO TANKS LOST");
}


/**
 * Draw the label of the time the player took.
 */
inline void menuDrawLabel800D1874(void) {
    textSetColor(0xFFU, 0xFFU, 0xFFU, 0xFFU);
    textSetPosition(0x2E, 0x5E);
    textDrawString(&D_8037A174, "YOUR TIME:");
}

/**
 * Draw a line of text in green.
 * @param arg0 the row
 * @param arg1 the text
 */
inline void menuDrawRowLabel(s32 arg0, void *arg1) {
    textSetColor(0, 0xFF, 0, 0xFF);
    textSetPosition(0x2E, (arg0 * 0xC) + 0x3A);
    textDrawString(&D_8037A174, arg1);
}

/**
 * Draw the score.
 * @param value the score
 */
inline void menuDrawValueYellow3A(s32 value) {
    textSetColor(0xFF, 0xFF, 0, 0xFF);
    textSetPosition(0x10C, 0x3A);
    textDrawNumberDigits(&D_8037A174, value);
}



/**
 * Draw the kills.
 * @param value the kills
 */
inline void menuDrawValueWhite46(s32 value) {
    textSetColor(0xFF, 0xFF, 0xFF, 0xFF);
    textSetPosition(0x10C, 0x46);
    textDrawNumberDigits(&D_8037A174, value);
}

/**
 * Draw the par time as minutes and seconds.
 * @param ticks the time
 */
inline void menuDrawTimeLineA(s32 ticks) {
    char secondsText[8];
    char text[0x10];
    s32 seconds;
    s32 minutes;
    seconds = ticks / 30;
    minutes = seconds / 60;
    formatString(secondsText, "%d", seconds % 60 + 100);
    formatString(text, "%2d:%s", minutes, secondsText + 1);
    textSetColor(0xFF, 0xFF, 0xFF, 0xFF);
    textSetPosition(0xEC, 0x52);
    textDrawDigitAware(&D_8037A174, text);
}

/**
 * Draw the time the player took as minutes and seconds.
 * @param ticks the time
 */
inline void menuDrawTimeLineB(s32 ticks) {
    char secondsText[8];
    char text[0x10];
    s32 seconds;
    s32 minutes;
    seconds = ticks / 30;
    minutes = seconds / 60;
    formatString(secondsText, "%d", seconds % 60 + 100);
    formatString(text, "%2d:%s", minutes, secondsText + 1);
    textSetColor(0xFF, 0xFF, 0xFF, 0xFF);
    textSetPosition(0xEC, 0x5E);
    textDrawDigitAware(&D_8037A174, text);
}


/* The marks of the results screen: their picture, with its 16 colors in the 0x20 bytes in front of it. */
#define HUD_PICTURE ((u32)D_8037ADCC - 0x34 + D_8037ADCC[0])

/**
 * Draw a row of marks on the results screen, three in a line.
 * @param count how many |
 */
void hudSetupResultsRenderState(s32 count) {
    s32 i;

    if (count != 0) {
        gDPSetCombineMode(D_8037A174++, G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM);
        gDPSetTextureLUT(D_8037A174++, G_TT_RGBA16);
        gDPSetRenderMode(D_8037A174++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
        gDPSetPrimColor(D_8037A174++, 1, 1, 255, 255, 255, 255);
        gDPLoadTextureBlock_4b(D_8037A174++, HUD_PICTURE, G_IM_FMT_CI, 64, 32, 0, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_WRAP,
                               G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        gDPLoadTLUT_pal16(D_8037A174++, 0, HUD_PICTURE - 0x20);
        for (i = 0; i < count; i++) {
            s32 column = i % 3;
            s32 row = i / 3;
            s32 along = column * 75;
            s32 left = row * 3 + 46;
            s32 y = row * 2 + 120;
            s32 x = along + left;

            gSPTextureRectangle(D_8037A174++, x << 2, y << 2, (x + 50) << 2, (y + 17) << 2, 0, 0, 0, 0x400, 0x400);
        }
    }
}

void soundPlayForKind(u32 kind) {
    switch (kind) {
    case 0:
        soundPlayEffectSlot(0x26, 0);
        break;
    case 1:
        soundPlayEffectSlot(0x1C, 0);
        break;
    case 2:
        soundPlayEffectSlot(1, 0);
        break;
    case 3:
        soundPlayEffectSlot(3, 0);
        break;
    case 4:
        soundPlayEffectSlot(0xD, 0);
        break;
    }
}

static inline s32 rowSection(s32 row, s32 first, s32 header, s32 base, s32 *isFirst, s32 *offset, s32 section) {
    *isFirst = row == first;
    *offset = row - header - base;
    return section;
}
s32 rowSectionForIndex(s32 row, s32 count1, s32 count2, s32 count3, s32 count4, s32 *isFirst, s32 *offset) {
    s32 base6;
    s32 base7;
    s32 base8;
    s32 base9;
    s32 end5;
    s32 end6;
    s32 end7;
    s32 end8;
    s32 size;
    if (row < 10) {
        return rowSection(row, 0, 0, 0, isFirst, offset, 0);
    }
    if (row < 40) {
        return rowSection(row, 10, 10, 0, isFirst, offset, 1);
    }
    if (row < 70) {
        return rowSection(row, 40, 40, 0, isFirst, offset, 2);
    }
    if (row < 100) {
        return rowSection(row, 70, 70, 0, isFirst, offset, 3);
    }
    if (row < 130) {
        return rowSection(row, 100, 100, 0, isFirst, offset, 4);
    }
    base6 = count3 / 200 * 2;
    end5 = base6 + 145;
    if (row < end5) {
        return rowSection(row, 130, 130, 0, isFirst, offset, 5);
    }
    size = count1 * 6 + 145;
    base7 = base6 + size;
    end6 = base7 + 15;
    if (row < end6) {
        return rowSection(row, end5, 145, base6, isFirst, offset, 6);
    }
    size = count2 * 40 + 15;
    base8 = base7 + size;
    end7 = base8 + 30;
    if (row < end7) {
        return rowSection(row, end6, 15, base7, isFirst, offset, 7);
    }
    size = count4 * 40 + 30;
    base9 = base8 + size;
    end8 = base9 + 30;
    if (row < end8) {
        return rowSection(row, end7, 30, base8, isFirst, offset, 8);
    }
    return rowSection(row, end8, 30, base9, isFirst, offset, 9);
}


/**
 * Draw the results of a level, one part after the other: the score, the kills, both times, the time bonus and the
 * tanks.
 * @param tick how long it runs
 * @param score the score
 * @param kills the kills
 * @param time the time the player took
 * @param parTime the par time
 * @param timeBonus the points for the time left
 * @param startTanks the tanks the player starts with
 * @param bonusTanks the bonus tanks
 * @param lostTanks the lost tanks
 * @param showCode whether to show the password
 * @param level the level for it
 * @param mode the mode for it
 */
void hudDrawLevelResults(s32 tick, s32 score, s32 kills, s32 time, s32 parTime, s32 timeBonus, s32 startTanks, s32 bonusTanks,
                         s32 lostTanks, s32 showCode, s32 level, s32 mode) {
    s32 exact;
    s32 offset;
    s32 section;
    s32 count;

    section = rowSectionForIndex(tick, startTanks, bonusTanks, timeBonus, lostTanks, &exact, &offset);
    menuDrawResultsHeader(showCode, level, startTanks + bonusTanks - 1, score + timeBonus, mode);
    switch (section) {
    case 0:
        break;
    case 1:
        if (exact) {
            soundPlayEffectSlot(38, 0);
        }
        menuDrawLabel800D153C();
        if (offset >= 16) {
            menuDrawValueYellow3A(score);
        }
        break;
    case 2:
        if (exact) {
            soundPlayEffectSlot(38, 0);
        }
        menuDrawValueYellow3A(score);
        menuDrawLabel800D153C();
        menuDrawLabel800D158C();
        if (offset >= 16) {
            menuDrawValueWhite46(kills);
        }
        break;
    case 3:
        if (exact) {
            soundPlayEffectSlot(38, 0);
        }
        menuDrawValueYellow3A(score);
        menuDrawLabel800D153C();
        menuDrawValueWhite46(kills);
        menuDrawLabel800D158C();
        menuDrawLabel800D15DC();
        if (offset >= 16) {
            menuDrawTimeLineA(parTime);
        }
        break;
    case 4:
        if (exact) {
            soundPlayEffectSlot(38, 0);
        }
        menuDrawValueYellow3A(score);
        menuDrawLabel800D153C();
        menuDrawValueWhite46(kills);
        menuDrawLabel800D158C();
        menuDrawTimeLineA(parTime);
        menuDrawLabel800D15DC();
        menuDrawLabel800D1874();
        if (offset >= 16) {
            menuDrawTimeLineB(time);
        }
        break;
    case 5: {
        char text[32];
        s32 shown;

        shown = score + offset / 2 * 200;
        if (shown > score + timeBonus) {
            shown = score + timeBonus;
        } else if (offset && !(offset & 1)) {
            soundPlayEffectSlot(28, 0);
        }
        menuDrawValueYellow3A(shown);
        menuDrawLabel800D153C();
        menuDrawValueWhite46(kills);
        menuDrawLabel800D158C();
        menuDrawTimeLineA(parTime);
        menuDrawLabel800D15DC();
        menuDrawTimeLineB(time);
        menuDrawLabel800D1874();
        formatString(text, "TIME BONUS: %d", timeBonus - (shown - score));
        menuDrawRowLabel(5, text);
        break;
    }
    case 6:
        menuDrawValueYellow3A(score + timeBonus);
        menuDrawLabel800D153C();
        menuDrawValueWhite46(kills);
        menuDrawLabel800D158C();
        menuDrawTimeLineA(parTime);
        menuDrawLabel800D15DC();
        menuDrawTimeLineB(time);
        menuDrawLabel800D1874();
        menuDrawLabel800D162C();
        menuDrawValueWhite6A(startTanks);
        count = offset / 6;
        if (count > startTanks) {
            count = startTanks;
        } else if (offset && offset == count * 6) {
            soundPlayEffectSlot(1, 0);
        }
        hudSetupResultsRenderState(count);
        break;
    case 7:
        menuDrawValueYellow3A(score + timeBonus);
        menuDrawLabel800D153C();
        menuDrawValueWhite46(kills);
        menuDrawLabel800D158C();
        menuDrawTimeLineA(parTime);
        menuDrawLabel800D15DC();
        menuDrawTimeLineB(time);
        menuDrawLabel800D1874();
        if (bonusTanks) {
            menuDrawLabel800D16CC();
            menuDrawValueWhite6A(bonusTanks);
        } else {
            menuDrawLabel800D171C();
        }
        count = offset / 40;
        if (count > bonusTanks) {
            count = bonusTanks;
        } else if (offset && offset == count * 40) {
            soundPlayEffectSlot(3, 0);
        }
        hudSetupResultsRenderState(startTanks + count);
        break;
    case 8:
        menuDrawValueYellow3A(score + timeBonus);
        menuDrawLabel800D153C();
        menuDrawValueWhite46(kills);
        menuDrawLabel800D158C();
        menuDrawTimeLineA(parTime);
        menuDrawLabel800D15DC();
        menuDrawTimeLineB(time);
        menuDrawLabel800D1874();
        if (lostTanks) {
            menuDrawLabel800D17D4();
            menuDrawValueWhite6A(lostTanks);
        } else {
            menuDrawLabel800D1824();
        }
        count = offset / 40;
        if (count > lostTanks) {
            count = lostTanks;
        } else if (offset && offset == count * 40) {
            soundPlayEffectSlot(13, 0);
        }
        hudSetupResultsRenderState(startTanks + bonusTanks - count);
        break;
    case 9:
        menuDrawValueYellow3A(score + timeBonus);
        menuDrawLabel800D153C();
        menuDrawValueWhite46(kills);
        menuDrawLabel800D158C();
        menuDrawTimeLineA(parTime);
        menuDrawLabel800D15DC();
        menuDrawTimeLineB(time);
        menuDrawLabel800D1874();
        menuDrawLabel800D167C();
        count = startTanks + bonusTanks;
        count -= lostTanks;
        menuDrawValueWhite6A(count);
        hudSetupResultsRenderState(count);
        break;
    }
}

void menuDrawLevelCounter(s32 level, s32 value)
{
    char buffer[64];

    textSetColor(0xFA, 0x1E, 0x1E, 0xFF);
    gfxSetTextRenderState(&D_8037A174);
    tableSelectIndex(2);
    formatString(buffer, "WAVE %d DESTROYED", value);
    textSetPosition(0x49, 0x50);
    textDrawStringCentered(&D_8037A174, buffer, 0, 0x140);
    textSetColor(0xFF, 0xFF, 0xFF, 0xFF);
    if (level >= 0x2E) {
        textSetPosition(0x2E, 0x6E);
        textDrawStringCentered(&D_8037A174, "KEEP GOING", 0, 0x140);
    }
}

/**
 * Set the ticks at which the parts of the bonus tally begin.
 * @param arg0 the tanks the player started with
 * @param arg1 the bonus tanks
 */
inline void menuSetListBounds(s32 arg0, s32 arg1) {
    s32 temp_v1;

    temp_v1 = D_80134FD4 + (arg0 * 6) + 0xF;
    D_80134FD8 = temp_v1;
    D_80134FDC = temp_v1 + (arg1 * 0x28) + 0x1E;
}

/**
 * Find the part of the tally that runs.
 * @param value the tick
 * @param arg1 not read
 * @param arg2 not read
 * @param exact receives whether the part begins at this tick
 * @param offset receives how far into it the tick is
 * @return the number of the part, 8 past the last one
 */
inline s32 rangeTableFind(s32 value, s32 arg1, s32 arg2, s32 *exact, s32 *offset) {
    s32 i;
    for (i = 0; i < 8; i++) {
        if (value < D_80134FC0[i]) {
            *exact = value == D_80134FC0[i - 1];
            *offset = value - D_80134FC0[i - 1];
            return i;
        }
    }
    return 8;
}

/**
 * Draw the title of the tally and the password for the next level.
 * @param arg0 the level
 * @param arg1 the tanks the player keeps
 * @param arg2 the time
 * @param arg3 the mode
 */
inline void menuDrawTitledValue(s32 arg0, s32 arg1, s32 arg2, s32 arg3)
{
    char title[32];
    char value[16];
    char line[32];

    textSetColor(0xFA, 0x1E, 0x1E, 0xFF);
    hudDrawStatusPanelTitled(0x1C, 0x17, 0, 1);
    hudDrawStatusPanelDetails();
    textSetColor(0xFF, 0, 0, 0xFF);
    gfxSetTextRenderState(&D_8037A174);
    tableSelectIndex(2);
    formatString(title, "ROUND OVER");
    textSetPosition(0x49, 0x1E);
    textDrawStringCentered(&D_8037A174, title, 0, 0x140);
    textSetColor(0xFF, 0xFF, 0xFF, 0xFF);
    tableSelectIndex(4);
    passwordFormatForLevel(arg0, arg1, arg2, arg3, D_80134E64, value);
    formatString(line, "Code: %s", value);
    textSetPosition(0, 0xBE);
    textDrawStringCentered(&D_8037A174, line, 0, 0x140);
}
/**
 * Draw the wave the player got killed in.
 * @param value the wave
 */
inline void menuDrawNumber(s32 value)
{
    char text[32];
    formatString(text, "KILLED IN WAVE %d", value);
    textSetPosition(0, 0x3E);
    textDrawStringCentered(&D_8037A174, text, 0, 0x140);
}


/**
 * Draw the heading of the rank.
 */
inline void menuDrawLabel800D3CD4(void) {
    textSetPosition(0x2E, 0x56);
    textDrawString(&D_8037A174, "YOUR RANK:");
}

INCLUDE_DATA("span_1000", D_800D9074);

#include "shared/bt_menu_render.h"
#include "shared/bt_records.h"
#include "shared/bt_externs.h"
#include "game/score_display.h"

void menuDrawKindText(s32 kind) {
    char buffer[32];

    switch (kind) {
    case 0: formatString(buffer, "YOUR RANK: WEASEL"); break;
    case 1: formatString(buffer, "YOUR RANK: NEWBIE"); break;
    case 2: formatString(buffer, "YOUR RANK: ARMORED AMATEUR"); break;
    case 3: formatString(buffer, "YOUR RANK: CAPTAIN COMPETENT"); break;
    case 4: formatString(buffer, "YOUR RANK: BATTLE ASSASSIN"); break;
    case 5: formatString(buffer, "YOUR RANK: CRUSHER"); break;
    case 6: formatString(buffer, "YOUR RANK: DEVASTATOR"); break;
    case 7: formatString(buffer, "YOUR RANK: WIZARD OF WAR"); break;
    case 8: formatString(buffer, "YOUR RANK: NATURAL DISASTER"); break;
    case 9: formatString(buffer, "YOUR RANK: ARMORED ADMIRAL"); break;
    case 10:
    case 11:
    case 12:
    case 13:
        formatString(buffer, "YOUR RANK: BATTLELORD");
        break;
    default:
        formatString(buffer, "YOU ARE TOO GOOD TO BE RANKED");
        break;
    }
    textSetPosition(0x2E, 0x56);
    textDrawString((s32 *)&D_8037A174, buffer);
}

/**
 * Draw the line above the row of tanks.
 * @param text the line
 */
static inline void menuDrawArmyLabel(void *text) {
    textSetColor(255, 255, 255, 255);
    textSetPosition(46, 106);
    textDrawString(&D_8037A174, text);
}

/**
 * Draw the tally after a game over: the wave, the rank of the player, the tanks they started with and the bonus
 * tanks, one after the other.
 * @param tick how long it runs
 * @param kind the wave
 * @param points the tanks they started with
 * @param bonus the bonus tanks
 * @param level the level for the password
 * @param time the time for it
 * @param mode the mode for it
 */
void hudDrawBonusTally(s32 tick, s32 kind, s32 points, s32 bonus, s32 level, s32 time, s32 mode) {
    s32 exact;
    s32 offset;
    s32 phase;
    s32 count;

    if (tick == 0) {
        menuSetListBounds(points, bonus);
    }
    phase = rangeTableFind(tick, points, bonus, &exact, &offset);
    menuDrawTitledValue(level, points + bonus - 1, time, mode);
    switch (phase) {
    case 1:
        break;
    case 2:
        if (exact) {
            soundPlayEffectSlot(38, 0);
        }
        menuDrawNumber(kind);
        break;
    case 3:
        if (exact) {
            soundPlayEffectSlot(38, 0);
        }
        menuDrawNumber(kind);
        menuDrawLabel800D3CD4();
        break;
    case 5:
        menuDrawArmyLabel("YOUR STARTING ARMY:");
    case 4:
        menuDrawNumber(kind);
        menuDrawKindText(kind);
        break;
    case 6:
        menuDrawArmyLabel("YOUR STARTING ARMY:");
        menuDrawNumber(kind);
        menuDrawKindText(kind);
        count = offset / 6;
        if (count > points) {
            count = points;
        } else if (offset && offset == count * 6) {
            soundPlayEffectSlot(1, 0);
        }
        hudSetupResultsRenderState(count);
        break;
    case 7:
        menuDrawNumber(kind);
        menuDrawKindText(kind);
        if (bonus) {
            menuDrawArmyLabel("BONUS TANKS WON:");
        } else {
            menuDrawArmyLabel("NO BONUS TANKS");
        }
        count = offset / 40;
        if (count > bonus) {
            count = bonus;
        } else if (offset && offset == count * 40) {
            soundPlayEffectSlot(3, 0);
        }
        hudSetupResultsRenderState(points + count);
        break;
    case 8:
        menuDrawNumber(kind);
        menuDrawKindText(kind);
        menuDrawArmyLabel("YOUR ARMY:");
        hudSetupResultsRenderState(points + bonus);
        break;
    }
}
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
s32 textDrawStringRightAligned(Gfx **, s32 *, s32, s32);

#ifdef NON_MATCHING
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
    s32 *var_s0;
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
    gDPPipeSync(D_803276D4++);
    gDPSetCycleType(D_803276D4++, NULL);
    gDPSetCombine(D_803276D4++, 0xFFFFFF, 0xFFFCF279);
    gDPSetRenderMode(D_803276D4++, 0x0F0A4000, 0);
    gDPSetTexturePersp(D_803276D4++, G_TP_NONE);
    gDPSetTextureLOD(D_803276D4++, G_TL_TILE);
    gDPSetTextureFilter(D_803276D4++, G_TF_POINT);
    gDPSetTextureConvert(D_803276D4++, G_TC_FILT);
    gDPSetTextureLUT(D_803276D4++, G_TT_RGBA16);
    sp4C = *(s32 *)((u8 *)&D_auto_80135044 + (D_80126714 * 4));
    gfxAppendFilledRect(&D_803276D4, temp_s3, 0x46, D_auto_803275F8 + 0x140, 0xAA, 0, 0, 0, 0xFF);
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
        (*(u8 **)((u8 *)(temp_t0) + 0x14)) = SCREEN_PICTURE(14);
        gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(14) + 0x200), 2, 1, 0x140, 0x46, 0x20, 0x20, 0, 0, 0x140, 0x46, 0, 0, 1.0f, 1.0f);
    }
    sp64 = 0xF5000100;
    gDPSetRenderMode(D_803276D4++, 0x504240, 0);
    gDPLoadTLUT_pal256(D_803276D4++, SCREEN_PICTURE(15));
    sp6C = 0x073FC000;
    gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(15) + 0x200), 2, 1, 0x140, 0xB7, 0x20, 0x20, D_auto_803275F8, 0x39, 0x140, 0xB7, 0, 0, 1.0f, 1.0f);
    tableSelectMode((u32) sp54);
    gDPLoadTLUT_pal256(D_803276D4++, (u32) SCREEN_PICTURE(23));
    gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(23) + 0x200), 2, 1, 0x105, 0x1D, 0x20, 0x20, D_auto_803275F8 + 0x1D, 0x16, 0x105, 0x1D, 0, 0, 1.0f, 1.0f);
    temp_fp = sp4C + 0x1E;
    gfxAppendFilledRect(&D_803276D4, temp_s3 + temp_fp, 0x45, (D_80126714 * 0x41) + 4, 0x99, 0, 0, 0, 0x80);
    UNKNOWN(sp5C, 0xFFFCF279);
    gDPSetTextureLUT(D_803276D4++, G_TT_RGBA16);
    gDPLoadTLUT_pal256(D_803276D4++, SCREEN_PICTURE(12));
    gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(12) + 0x200), 2, 1, 5, 0x83, 0x20, 0x20, D_auto_803275F8 + (sp4C + 0x5E), 0x57, 5, 0x83, 0, 0, 1.0f, 1.0f);
    gDPLoadTLUT_pal256(D_803276D4++, (u32) SCREEN_PICTURE(11));
    gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(11) + 0x200), 2, 1, 5, 0x83, 0x20, 0x20, D_auto_803275F8 + temp_fp, 0x57, 5, 0x83, 0, 0, 1.0f, 1.0f);
    gDPLoadTLUT_pal256(D_803276D4++, (u32) SCREEN_PICTURE(10));
    gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(10) + 0x200), 2, 1, 0x45, 5, 0x20, 0x20, D_auto_803275F8 + temp_fp, 0xDA, 0x45, 5, 0, 0, 1.0f, 1.0f);
    gDPLoadTLUT_pal256(D_803276D4++, (u32) SCREEN_PICTURE(13));
    gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(13) + 0x200), 2, 1, 0x45, 0x12, 0x20, 0x20, D_auto_803275F8 + temp_fp, 0x45, 0x45, 0x12, 0, 0, 1.0f, 1.0f);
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
    gDPSetCombine(D_803276D4++, 0xFFFFFF, 0xFFFCF279);
    gDPSetTextureLUT(D_803276D4++, G_TT_RGBA16);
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
                gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[*((*temp_v1 * 4) + D_803275F4)] + 0x200, 2, 1, 0x41, 0x12, 0x20, 0x20, D_auto_803275F8 + spBC + sp84, 0x45, 0x41, 0x12, 0, 0, 1.0f, 1.0f);
    UNKNOWN(0xFD100000, (u32) &D_803275F4[*((*temp_a0 * 4) + D_803275F4)]);
    gDPTileSync(D_803276D4++);
    UNKNOWN(sp74, 0x07000000);
    gDPLoadSync(D_803276D4++);
    UNKNOWN(0xF0000000, sp7C);
    gDPPipeSync(D_803276D4++);
                temp_a0 = var_s7 + &D_auto_80135000;
                gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[*((*temp_a0 * 4) + D_803275F4)] + 0x200, 2, 1, 5, 0x83, 0x20, 0x20, D_auto_803275F8 + (var_fp + 0x5E) + sp4C, 0x57, 5, 0x83, 0, 0, 1.0f, 1.0f);
    UNKNOWN(0xFD100000, (u32) &D_803275F4[*((*temp_a0_2 * 4) + D_803275F4)]);
    gDPTileSync(D_803276D4++);
    UNKNOWN(sp74, 0x07000000);
    gDPLoadSync(D_803276D4++);
    UNKNOWN(0xF0000000, sp7C);
    gDPPipeSync(D_803276D4++);
                temp_a0_2 = var_s7 + &D_auto_80135010;
                gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[*((*temp_a0_2 * 4) + D_803275F4)] + 0x200, 2, 1, 0x41, 5, 0x20, 0x20, D_auto_803275F8 + spBC + sp84, 0xDA, 0x41, 5, 0, 0, 1.0f, 1.0f);
            }
    UNKNOWN(0xFD100000, (u32) SCREEN_PICTURE(24));
    gDPTileSync(D_803276D4++);
    UNKNOWN(sp74, 0x07000000);
    gDPLoadSync(D_803276D4++);
    UNKNOWN(0xF0000000, sp7C);
    gDPPipeSync(D_803276D4++);
            gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(24) + 0x200), 2, 1, 0x3D, 0xD, 0x20, 0x20, var_fp + (sp4C + 0x22) + D_auto_803275F8, (D_auto_80328290[var_s7] * 0xC) + 0x56, 0x3D, 0xD, 0, 0, 1.0f, 1.0f);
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
    UNKNOWN(0xFD100000, (u32) &D_803275F4[*((*(u8 *)((u8 *)&D_auto_80135020 + temp_a1) * 4) + D_803275F4)]);
    gDPTileSync(D_803276D4++);
    UNKNOWN(sp74, 0x07000000);
    gDPLoadSync(D_803276D4++);
    UNKNOWN(0xF0000000, sp7C);
    gDPPipeSync(D_803276D4++);
                    temp_a1 = var_a1 & 0xFF;
                    gfxDrawTextureTileScaled(&D_803276D4, &D_803275F4[*((*(u8 *)((u8 *)&D_auto_80135020 + temp_a1) * 4) + D_803275F4)] + 0x200, 2, 1, 9, 9, 0x20, 0x20, var_fp + (sp4C + 0x55) + D_auto_803275F8, var_s1, 9, 9, 0, 0, 1.0f, 1.0f);
                    var_s2 += 1;
                    var_s1 += 0xC;
                } while (var_s2 < D_80135034[*var_s5]);
            }
            var_s1_2 = 0x58;
            gfxSetTextRenderState((Gfx **) &D_803276D4);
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
    gDPSetCombine(D_803276D4++, 0xFFFFFF, 0xFFFCF279);
    gDPSetTextureLUT(D_803276D4++, G_TT_RGBA16);
    gDPSetRenderMode(D_803276D4++, 0x504240, 0);
    gDPLoadTLUT_pal256(D_803276D4++, SCREEN_PICTURE(6));
        sp8C = 0x073FC000;
        gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(6) + 0x200), 2, 1, 9, 9, 0x20, 0x20, 0x44, 0x3C, 9, 9, 0, 0, 1.0f, 1.0f);
    gDPLoadTLUT_pal256(D_803276D4++, (u32) SCREEN_PICTURE(3));
        gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(3) + 0x200), 2, 1, 9, 9, 0x20, 0x20, 0x51, 0x3C, 9, 9, 0, 0, 1.0f, 1.0f);
    gDPLoadTLUT_pal256(D_803276D4++, (u32) SCREEN_PICTURE(4));
        gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(4) + 0x200), 2, 1, 9, 9, 0x20, 0x20, 0x44, 0x78, 9, 9, 0, 0, 1.0f, 1.0f);
    gDPLoadTLUT_pal256(D_803276D4++, (u32) SCREEN_PICTURE(5));
        gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(5) + 0x200), 2, 1, 9, 9, 0x20, 0x20, 0x51, 0x78, 9, 9, 0, 0, 1.0f, 1.0f);
    gDPLoadTLUT_pal256(D_803276D4++, (u32) SCREEN_PICTURE(12));
        gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(12) + 0x200), 2, 1, 9, 9, 0x20, 0x20, 0x51, 0xCD, 9, 9, 0, 0, 1.0f, 1.0f);
        gfxSetTextRenderState((Gfx **) &D_803276D4);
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
#else
INCLUDE_ASM("span_1000", controllerSetupScreenDraw);
#endif

/**
 * Read a part of the cartridge into memory.
 * @param start where it begins
 * @param end where it ends
 * @param dst where it goes
 * @return its size
 */
static inline s32 loadRomSpan(u8 *start, u8 *end, u8 *dst) {
    s32 size = end - start;

    cartDmaRead(start, dst, size);
    return size;
}

/**
 * Run the controller setup until it is left, then draw three more frames.
 * @return TODO
 */
s32 controllerSetupScreenRun(void) {
    s32 size;
    u8 done;
    s32 i;

    size = loadRomSpan((u8 *)D_B04AD7E0, (u8 *)&D_auto_B04B1300, D_803DA800);
    arithDecompressBlock(size, D_803DA800, 0x25800, D_803275F4);
    D_auto_80328290[3] = 10;
    D_auto_80328290[2] = 10;
    D_auto_80328290[1] = 10;
    D_auto_80328290[0] = 10;
    do {
        flag802E17D0Set();
        flag802E17D0WaitClear();
        done = controllerSetupHandleInput();
        frameInitTarget();
        D_803276D4 = D_803276D0 + D_803276D8 * 0x2200;
        controllerSetupScreenDraw(D_803276D8);
        gSPEndDisplayList(D_803276D4++);
        frameCallList0(D_803276D0 + D_803276D8 * 0x2200);
        D_803276D8 = (D_803276D8 + 1 < 3) ? D_803276D8 + 1 : 0;
        audioSlotsEnableAll();
        frameSubmitFramebuffer();
    } while (!done);
    for (i = 0; i < 3; i++) {
        frameInitTarget();
        D_803276D4 = D_803276D0 + D_803276D8 * 0x2200;
        controllerSetupScreenDraw(D_803276D8);
        gSPEndDisplayList(D_803276D4++);
        frameCallList0(D_803276D0 + D_803276D8 * 0x2200);
        D_803276D8 = (D_803276D8 + 1 < 3) ? D_803276D8 + 1 : 0;
        audioSlotsEnableAll();
        frameSubmitFramebuffer();
    }
    return 5;
}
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

#include "span_1000/code_800abfd0.h"
#include "shared/bt_span_1000_code_80094704.h"

/**
 * Give a player the next of the four saved control presets.
 * @param player which player
 * @param step how many presets to go on
 */
static inline void controllerApplyPreset(s32 player, s32 step) {
    if (player == 0) {
        D_8012579D = 1;
    }
    D_803282A0[player] = (D_803282A0[player] + step) % 4;
    D_803283B8[player] = D_803282A0[player];
    {
        SavedPreset *preset = (SavedPreset *)D_803282A8 + player;

        *preset = *(SavedPreset *)controllerGetPreset(D_803283B8[player]);
    }
}

/**
 * Give a player the control preset it had picked back.
 * @param player which player
 */
static inline void controllerRestorePreset(s32 player) {
    if (player == 0) {
        D_8012579D = 1;
    }
    D_803283B8[player] = D_803282A0[player];
    {
        SavedPreset *preset = (SavedPreset *)D_803282A8 + player;

        *preset = *(SavedPreset *)controllerGetPreset(D_803283B8[player]);
    }
}

/**
 * The number of the lowest bit that is set, counted from 1.
 * @param bits the bits, not 0
 * @return the number
 */
static inline u8 lowestBit(u32 bits) {
    u8 number = 1;

    while (!(bits & 1)) {
        bits >>= 1;
        number++;
    }
    return number;
}

/**
 * Read the pads on the controller setup screen: set buttons, pick or restore a preset and move the cursor.
 * @return TODO
 */
s32 controllerSetupHandleInput(void) {
    s32 player, buttons, move;
    u8 combined;
    u8 ready;

    if (D_80327614) {
        D_80327614 ^= menuRepeatUpdate(0, 0) & 0x80;
        return 0;
    }
    combined = 0;
    ready = 1;
    for (player = 0; player < D_80126714; player++) {
        if (D_auto_80328290[player] < D_80135034[D_803283B8[player]]) {
            buttons = controllerReadRaw(player)->pressed & 0xE03F;
            if (buttons) {
                menuAssignSlotValueSwap(player, D_auto_80328290[player], 1 << (lowestBit(buttons) - 1));
                if (player == 0) {
                    D_8012579D = 1;
                }
            }
        }
        buttons = menuRepeatUpdate(player, 1);
        combined |= buttons;
        if (D_auto_80328290[player] >= 8) {
            D_80327614 ^= buttons & 0x80;
        }
        if ((buttons & 4) && D_auto_80328290[player] == 9) {
            controllerApplyPreset(player, 1);
        }
        if ((buttons & 2) && D_auto_80328290[player] == 9) {
            controllerApplyPreset(player, 3);
        }
        if ((buttons & 0x10) && D_auto_80328290[player] == 9) {
            controllerRestorePreset(player);
        }
        move = 0;
        if (buttons & 1) {
            soundSlot26Volume4AAA();
            move = -1;
        }
        if (buttons & 8) {
            soundSlot26Volume4AAA();
            move++;
        }
        D_auto_80328290[player] += move;
        if (D_auto_80328290[player] < 0) {
            D_auto_80328290[player] = 0;
        }
        if (D_auto_80328290[player] > 10) {
            D_auto_80328290[player] = 10;
        }
        ready = D_auto_80328290[player] == 10 ? ready : 0;
        if (D_auto_80328290[player] != 9) {
            D_803282A0[player] = D_803283B8[player];
        }
    }
    return ready && (combined & 0x30);
}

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
    s32 sp44;
    u8 sp4F;
    u8 sp57;
    s32 sp5C;
    s32 sp64;
    s32 sp6C;
    u32 spBC;
    u32 spC4;
    s32 spCC;
    s32 spD4;
    s32 spDC;
    s32 *spE4;
    s32 *spEC;
    s32 *spF4;
    s32 *spFC;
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
    gDPPipeSync(D_803276D4++);
    gDPSetCycleType(D_803276D4++, G_CYC_1CYCLE);
    gDPSetCombine(D_803276D4++, 0xFFFFFF, 0xFFFCF279);
    gDPSetRenderMode(D_803276D4++, 0x0F0A4000, 0);
    gDPSetTexturePersp(D_803276D4++, G_TP_NONE);
    gDPSetTextureLOD(D_803276D4++, G_TL_TILE);
    gDPSetTextureFilter(D_803276D4++, G_TF_POINT);
    gDPSetTextureConvert(D_803276D4++, G_TC_FILT);
    gDPSetTextureLUT(D_803276D4++, G_TT_RGBA16);
    gDPSetCombine(D_803276D4++, 0xFFFFFF, 0xFFFCF279);
    gDPSetTextureLUT(D_803276D4++, G_TT_RGBA16);
    gDPLoadTLUT_pal256(D_803276D4++, SCREEN_PICTURE(10));
    var_fp = 0;
    var_s0 = 0;
    do {
loop_2:
        temp_v0_2 = var_s0 << 6;
        var_s0 += 1;
        gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(10) + 0x200), 2, 1, 0x40, 0x40, 0x20, 0x20, temp_v0_2, var_fp << 6, 0x40, 0x40, 0, 0, 1.0f, 1.0f);
        if (var_s0 < 6) {
            goto loop_2;
        }
        var_fp += 1;
        var_s0 = 0;
    } while (var_fp < 4);
    gDPLoadTLUT_pal256(D_803276D4++, (u32) SCREEN_PICTURE(8));
    sp5C = 0xF5000100;
    sp64 = 0x073FC000;
    gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(8) + 0x200), 2, 1, 0x114, 8, 0x20, 0x20, 0x16, 0xE, 0x114, 8, 0, 0, 1.0f, 1.0f);
    gDPLoadTLUT_pal256(D_803276D4++, (u32) SCREEN_PICTURE(5));
    gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(5) + 0x200), 2, 1, 0x114, 8, 0x20, 0x20, 0x16, 0x39, 0x114, 8, 0, 0, 1.0f, 1.0f);
    gDPLoadTLUT_pal256(D_803276D4++, (u32) SCREEN_PICTURE(5));
    gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(5) + 0x200), 2, 1, 0x114, 8, 0x20, 0x20, 0x16, 0xD9, 0x114, 8, 0, 0, 1.0f, 1.0f);
    gDPLoadTLUT_pal256(D_803276D4++, (u32) SCREEN_PICTURE(6));
    gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(6) + 0x200), 2, 1, 8, 0xC3, 0x20, 0x20, 0x16, 0x16, 8, 0xC3, 0, 0, 1.0f, 1.0f);
    gDPLoadTLUT_pal256(D_803276D4++, (u32) SCREEN_PICTURE(7));
    sp6C = 0xFA000000;
    gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(7) + 0x200), 2, 1, 8, 0xC3, 0x20, 0x20, 0x122, 0x16, 8, 0xC3, 0, 0, 1.0f, 1.0f);
    gDPSetCombine(D_803276D4++, 0x119623, 0xFF2FFFFF);
    UNKNOWN(0xFA000101, (s32) ((*(u8 *)((u8 *)&D_auto_8013523B + temp_v1_2) << 0x18) | (*(u8 *)((u8 *)&D_auto_8013524F + temp_v1_2) << 0x10) | (*(u8 *)((u8 *)&D_auto_80135263 + temp_v1_2) << 8) | 0xFF));
    gDPLoadTLUT_pal256(D_803276D4++, SCREEN_PICTURE(1));
    temp_v1_2 = *D_80328400 * 4;
    sp6C = 0xFA000101;
    gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(1) + 0x200), 2, 1, 0x71, 0x3F, 0x20, 0x20, 0x2F, 0x41, 0x71, 0x3F, 0, 0, 1.0f, 1.0f);
    UNKNOWN(0xFA000101, (*(u8 *)((u8 *)&D_auto_8013523B + temp_v1_3) << 0x18) | (*(u8 *)((u8 *)&D_auto_8013524F + temp_v1_3) << 0x10) | (*(u8 *)((u8 *)&D_auto_80135263 + temp_v1_3) << 8) | 0xFF);
    gDPLoadTLUT_pal256(D_803276D4++, SCREEN_PICTURE(2));
    temp_v1_3 = D_80328404 * 4;
    gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(2) + 0x200), 2, 1, 0x71, 0x3F, 0x20, 0x20, 0xA0, 0x41, 0x71, 0x3F, 0, 0, 1.0f, 1.0f);
    UNKNOWN(0xFA000101, (*(u8 *)((u8 *)&D_auto_8013523B + temp_v0_7) << 0x18) | (*(u8 *)((u8 *)&D_auto_8013524F + temp_v0_7) << 0x10) | (*(u8 *)((u8 *)&D_auto_80135263 + temp_v0_7) << 8) | 0xFF);
    gDPLoadTLUT_pal256(D_803276D4++, SCREEN_PICTURE(4));
    spE4 = &D_auto_80135284;
    temp_v0_7 = D_auto_80328408 * 4;
    spEC = &D_auto_80135274;
    gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(4) + 0x200), 2, 1, 0x71, 0x3F, 0x20, 0x20, 0x2F, 0x80, 0x71, 0x3F, 0, 0, 1.0f, 1.0f);
    UNKNOWN(0xFA000101, (*(u8 *)((u8 *)&D_auto_8013523B + temp_v0_8) << 0x18) | (*(u8 *)((u8 *)&D_auto_8013524F + temp_v0_8) << 0x10) | (*(u8 *)((u8 *)&D_auto_80135263 + temp_v0_8) << 8) | 0xFF);
    gDPLoadTLUT_pal256(D_803276D4++, SCREEN_PICTURE(3));
    spF4 = D_803283F0;
    temp_v0_8 = D_auto_8032840C * 4;
    spFC = &D_auto_80135294;
    var_s7 = 0;
    var_fp_2 = 0;
    gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(3) + 0x200), 2, 1, 0x71, 0x3F, 0x20, 0x20, 0xA0, 0x80, 0x71, 0x3F, 0, 0, 1.0f, 1.0f);
    gfxSetTextRenderState((Gfx **) &D_803276D4);
    tableSelectIndex(3);
    do {
        sp4F = 0xFF;
        var_s6 = 0;
        var_s5 = 0x96;
        var_s4 = 0xA;
        var_s3 = 0;
        var_s2 = 0xC8;
        var_s1 = 0xC8;
        var_s0_2 = 0xC8;
        sp57 = 0x50;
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
            sp4F = 0x64;
            var_s6 = 0x64;
            var_s5 = 0x64;
            var_s4 = 0x64;
            var_s3 = 0x64;
            var_s2 = 0x64;
            var_s1 = 0x64;
            var_s0_2 = 0x64;
            sp57 = 0x64;
        }
        textSetPosition(0, *spFC);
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
        textSetPosition(0, *spFC + 0x11);
        var_a0 = var_s5;
        if (*spF4 == 0) {
            var_a0 = sp4F;
            var_a2_2 = var_s6;
            var_a1_2 = sp57;
        } else {
            var_a1_2 = var_s4;
            var_a2_2 = var_s3;
        }
        textSetColor((s32) var_a0, (s32) var_a1_2, var_a2_2, 0xFF);
        textDrawStringCentered(&D_803276D4, *(s32 *)((u8 *)&D_auto_80135210 + (*(D_801262C0 + var_s7) * 4)), *spEC, *spE4);
        textSetPosition(0, *spFC + 0x1E);
        var_a0_2 = var_s5;
        if (*spF4 == 1) {
            var_a0_2 = sp4F;
            var_a2_3 = var_s6;
            var_a1_3 = sp57;
        } else {
            var_a1_3 = var_s4;
            var_a2_3 = var_s3;
        }
        var_fp_2 += 1;
        textSetColor((s32) var_a0_2, (s32) var_a1_3, var_a2_3, 0xFF);
        temp_a2 = *spEC;
        temp_a3 = *spE4;
        spE4 += 4;
        spEC += 4;
        spF4 = &spF4[1];
        temp_a1 = *(s32 *)((u8 *)&D_auto_80135224 + (*(D_80328400 + var_s7) * 4));
        var_s7 += 4;
        spFC += 4;
        textDrawStringCentered(&D_803276D4, temp_a1, temp_a2, temp_a3);
    } while (var_fp_2 < 4);
    gDPSetCombine(D_803276D4++, 0xFFFFFF, 0xFFFCF279);
    gDPSetTextureLUT(D_803276D4++, G_TT_RGBA16);
    gDPSetRenderMode(D_803276D4++, 0x504240, 0);
    gDPLoadTLUT_pal256(D_803276D4++, SCREEN_PICTURE(9));
    spBC = 0xFCFFFFFF;
    spC4 = 0xFFFCF279;
    spCC = 0xBA000E02;
    spD4 = 0xB900031D;
    spDC = 0x504240;
    gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(9) + 0x200), 2, 1, 0xD4, 0x1B, 0x20, 0x20, 0x36, 0x18, 0xD4, 0x1B, 0, 0, 1.0f, 1.0f);
    gfxSetTextRenderState((Gfx **) &D_803276D4);
    textSetColor(0xC8, 0xC8, 0xC8, 0xFF);
    tableSelectIndex(3);
    textSetPosition(0x31, 0xCE);
    textDrawString((s32 *) &D_803276D4, &D_800740C0);
    sp44 = tableSelectMode(0U);
    if (D_80327614 != 0) {
        gfxAppendFilledRect(&D_803276D4, 0x3E, 0x4C, 0xC3, 0x69, 0, 0, 0, 0xC8);
    UNKNOWN(spBC, spC4);
    UNKNOWN(spCC, 0x8000);
    UNKNOWN(spD4, spDC);
    gDPLoadTLUT_pal256(D_803276D4++, SCREEN_PICTURE(8));
        gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(8) + 0x200), 2, 1, 9, 9, 0x20, 0x20, 0x53, 0x52, 9, 9, 0, 0, 1.0f, 1.0f);
    gDPLoadTLUT_pal256(D_803276D4++, (u32) SCREEN_PICTURE(10));
        gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(10) + 0x200), 2, 1, 9, 9, 0x20, 0x20, 0x60, 0x52, 9, 9, 0, 0, 1.0f, 1.0f);
    gDPLoadTLUT_pal256(D_803276D4++, (u32) SCREEN_PICTURE(13));
        gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(13) + 0x200), 2, 1, 9, 9, 0x20, 0x20, 0x53, 0x61, 9, 9, 0, 0, 1.0f, 1.0f);
    gDPLoadTLUT_pal256(D_803276D4++, (u32) SCREEN_PICTURE(2));
        gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(2) + 0x200), 2, 1, 9, 9, 0x20, 0x20, 0x60, 0x61, 9, 9, 0, 0, 1.0f, 1.0f);
    gDPLoadTLUT_pal256(D_803276D4++, (u32) SCREEN_PICTURE(7));
        gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(7) + 0x200), 2, 1, 9, 9, 0x20, 0x20, 0x53, 0x70, 9, 9, 0, 0, 1.0f, 1.0f);
    gDPLoadTLUT_pal256(D_803276D4++, (u32) SCREEN_PICTURE(9));
        gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(9) + 0x200), 2, 1, 9, 9, 0x20, 0x20, 0x60, 0x70, 9, 9, 0, 0, 1.0f, 1.0f);
    gDPLoadTLUT_pal256(D_803276D4++, (u32) SCREEN_PICTURE(1));
        gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(1) + 0x200), 2, 1, 9, 9, 0x20, 0x20, 0x60, 0x7F, 9, 9, 0, 0, 1.0f, 1.0f);
    gDPLoadTLUT_pal256(D_803276D4++, (u32) SCREEN_PICTURE(11));
        gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(11) + 0x200), 2, 1, 9, 9, 0x20, 0x20, 0x60, 0x8E, 9, 9, 0, 0, 1.0f, 1.0f);
    gDPLoadTLUT_pal256(D_803276D4++, (u32) SCREEN_PICTURE(12));
        gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(12) + 0x200), 2, 1, 9, 9, 0x20, 0x20, 0x60, 0xA5, 9, 9, 0, 0, 1.0f, 1.0f);
        gfxSetTextRenderState((Gfx **) &D_803276D4);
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
    UNKNOWN(spBC, spC4);
    UNKNOWN(spCC, 0x8000);
    UNKNOWN(spD4, spDC);
    gDPLoadTLUT_pal256(D_803276D4++, SCREEN_PICTURE(12));
    gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(12) + 0x200), 2, 1, 9, 9, 0x20, 0x20, 0x24, 0xCE, 9, 9, 0, 0, 1.0f, 1.0f);
    return tableSelectMode((u32) sp44);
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
#include "span_1000/code_800abfd0.h"

/**
 * Read the pads on the player select screen: teams, tank kinds, computer players and ready marks.
 * @return TODO
 */
s32 playerSelectHandleInput(void) {
    s32 buttons = menuRepeatUpdate(0, 0);
    s32 player, slot, value;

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
        if (!player) {
            if (buttons & 0x100) {
                D_803283E8--;
            }
            if (buttons & 0x200) {
                D_803283E8++;
            }
            if (D_803283E8 < -2) {
                D_803283E8 = 3;
            }
            if (D_803283E8 == -1) {
                D_803283E8 = D_80134E58;
            }
            if (D_803283E8 < D_80134E58 || D_803283E8 == 4) {
                D_803283E8 = -2;
            }
        }
        slot = player;
        if (D_803283E8 != -2 && !player) {
            slot = D_803283E8;
        }
        if (D_803283D8[slot] != 2) {
            if (buttons & 1) {
                D_803283F0[slot]--;
            }
            if (buttons & 8) {
                D_803283F0[slot]++;
            }
            D_803283F0[slot] &= 1;
        }
        value = 0;
        if (buttons & 2) {
            value = 1;
        }
        value -= (buttons & 4) > 0;
        if (value) {
            if (!D_803283F0[slot]) {
                if (slot < D_80134E58) {
                    D_801262C0[slot] += value;
                    if (D_801262C0[slot] >= 3) {
                        D_801262C0[slot] = 0;
                    }
                    if (D_801262C0[slot] < 0) {
                        D_801262C0[slot] = 2;
                    }
                } else if (D_803283D8[slot] == 2) {
                    D_803283D8[slot] = 1;
                    D_80328400[slot] = 0;
                    D_801262C0[slot] = 3;
                    D_803283C4++;
                } else if (D_803283C4 >= 3) {
                    value = D_80328400[slot];
                    D_80328400[slot] = 4;
                    if (menuCountDistinctSlots() >= 2) {
                        D_803283D8[slot] = 2;
                        D_801262C0[slot] = 4;
                        D_803283C4--;
                    } else {
                        D_80328400[slot] = value;
                    }
                }
            } else {
                do {
                    D_80328400[slot] = (D_80328400[slot] + value) & 3;
                } while (menuCountDistinctSlots() == 1);
            }
        }
    }
    value = 0;
    for (player = 0; player < D_80134E58; player++) {
        value += D_803283C8[player] != 0;
    }
    return value == D_80134E58;
}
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
