#include "include_asm.h"

#include <ultra64.h>
#include "game/sys_80076000.h"
const char *levelGetName(u32 level) {
    switch (level) {
        case 0:
            return "Cinematic";
        case 1:
            return "Bronx";
        case 2:
            return "Tunnel";
        case 3:
            return "TimesSquare";
        case 4:
            return "NyBridge";
        case 5:
            return "NyBonus";
        case 6:
            return "Highway";
        case 7:
            return "Lakeshore";
        case 8:
            return "StateSt";
        case 9:
            return "ChBonus";
        case 10:
            return "Desert";
        case 11:
            return "Area51";
        case 12:
            return "FremontSt";
        case 13:
            return "LvBonus";
        case 14:
            return "SfBridge";
        case 15:
            return "Wharf";
        case 16:
            return "QZone";
        case 17:
            return "SfBonus";
        case 18:
            return "MPWharf";
        case 19:
            return "MPMissile";
        case 20:
            return "Spare1";
        case 21:
            return "Spare2";
        case 22:
            return "Spare3";
        case 23:
            return "Spare4";
        case 24:
            return "Test1";
        case 25:
            return "Test2";
        case 26:
            return "Test3";
        case 27:
            return "Test4";
    }
    return 0;
}

INCLUDE_DATA("span_1000", D_800716D8);
#include "shared/bt_rom_assets.h"

void levelAssetRangesInit(void) {
    D_80125A68[0].start = D_auto_B0738900;
    D_80125A68[1].start = D_auto_B073B2F0;
    D_80125A68[2].start = D_auto_B0742D50;
    D_80125A68[3].start = D_auto_B07472C0;
    D_80125A68[4].start = D_auto_B074F0F8;
    D_80125A68[5].start = D_auto_B0754EF0;
    D_80125A68[6].start = D_auto_B0756FA0;
    D_80125A68[7].start = D_auto_B075EC90;
    D_80125A68[8].start = D_auto_B0767ED8;
    D_80125A68[9].start = D_auto_B076FE40;
    D_80125A68[10].start = D_auto_B0771EA8;
    D_80125A68[11].start = D_auto_B077A370;
    D_80125A68[12].start = D_auto_B0783328;
    D_80125A68[13].start = D_auto_B078A978;
    D_80125A68[14].start = D_auto_B07909F8;
    D_80125A68[15].start = D_auto_B0797320;
    D_80125A68[16].start = D_auto_B079EB38;
    D_80125A68[17].start = D_auto_B07A6188;
    D_80125A68[24].start = D_auto_B07A8868;
    D_80125A68[25].start = D_auto_B07ADEE8;
    D_80125A68[26].start = D_auto_B07B0F40;
    D_80125A68[27].start = D_auto_B07B4508;
    D_80125A68[0].end = D_auto_B073B2ED;
    D_80125A68[1].end = D_auto_B0742D4E;
    D_80125A68[2].end = D_auto_B07472BF;
    D_80125A68[3].end = D_auto_B074F0F3;
    D_80125A68[4].end = D_auto_B0754EEE;
    D_80125A68[5].end = asset5End;
    D_80125A68[6].end = D_auto_B075EC8F;
    D_80125A68[7].end = D_auto_B0767ED4;
    D_80125A68[8].end = D_auto_B076FE3E;
    D_80125A68[9].end = asset9End;
    D_80125A68[10].end = D_auto_B077A36E;
    D_80125A68[11].end = D_auto_B0783327;
    D_80125A68[12].end = D_auto_B078A974;
    D_80125A68[13].end = D_auto_B07909F2;
    D_80125A68[14].end = D_auto_B079731D;
    D_80125A68[15].end = D_auto_B079EB33;
    D_80125A68[16].end = D_auto_B07A6187;
    D_80125A68[17].end = asset17End;
    D_80125A68[24].end = D_auto_B07ADEE6;
    D_80125A68[25].end = D_auto_B07B0F3F;
    D_80125A68[26].end = asset26End;
    D_80125A68[27].end = D_auto_B07B69A0;
    D_80125A68[1].alternateStart = D_auto_B06F9C40;
    D_80125A68[2].alternateStart = D_auto_B06FEE80;
    D_80125A68[3].alternateStart = D_auto_B07017D0;
    D_80125A68[4].alternateStart = D_auto_B0705110;
    D_80125A68[5].alternateStart = D_auto_B0709538;
    D_80125A68[6].alternateStart = D_auto_B0709C00;
    D_80125A68[7].alternateStart = D_auto_B070D998;
    D_80125A68[8].alternateStart = D_auto_B0711DD0;
    D_80125A68[9].alternateStart = D_auto_B0716B30;
    D_80125A68[10].alternateStart = D_auto_B07175C8;
    D_80125A68[11].alternateStart = D_auto_B071B3E0;
    D_80125A68[12].alternateStart = D_auto_B0722A50;
    D_80125A68[13].alternateStart = D_auto_B0726278;
    D_80125A68[14].alternateStart = D_auto_B0727F78;
    D_80125A68[15].alternateStart = D_auto_B072D030;
    D_80125A68[16].alternateStart = D_auto_B0731460;
    D_80125A68[17].alternateStart = D_auto_B0730C90;
    D_80125A68[24].alternateStart = D_auto_B07378A0;
    D_80125A68[1].alternateEnd = D_auto_B06FEE7B;
    D_80125A68[2].alternateEnd = D_auto_B07017CF;
    D_80125A68[3].alternateEnd = D_auto_B070510B;
    D_80125A68[4].alternateEnd = D_auto_B0709533;
    D_80125A68[5].alternateEnd = D_auto_B0709BFE;
    D_80125A68[6].alternateEnd = D_auto_B070D997;
    D_80125A68[7].alternateEnd = D_auto_B0711DCF;
    D_80125A68[8].alternateEnd = D_auto_B0716B2E;
    D_80125A68[9].alternateEnd = D_auto_B07175C6;
    D_80125A68[10].alternateEnd = D_auto_B071B3DA;
    D_80125A68[11].alternateEnd = D_auto_B0722A4D;
    D_80125A68[12].alternateEnd = D_auto_B0726272;
    D_80125A68[13].alternateEnd = D_auto_B0727F76;
    D_80125A68[14].alternateEnd = D_auto_B072D02C;
    D_80125A68[15].alternateEnd = D_auto_B0730C8C;
    D_80125A68[16].alternateEnd = D_auto_B073789B;
    D_80125A68[17].alternateEnd = asset17AlternateEnd;
    D_80125A68[24].alternateEnd = D_auto_B07388F5;
}

#include "span_1000/code_8007a470.h"
#include "game/sys_80076000.h"
s16 viewDistanceLimit(void)
{
    return D_80125A30[gameGetCurrentState()->id];
}

INCLUDE_ASM("span_1000", func_80086B1C);

void busyLoopCount(s32 unused, s32 count) {
    s32 i;

    for (i = 0; i < count; i++) {
    }
}
