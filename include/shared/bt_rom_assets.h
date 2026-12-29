#ifndef BT_ROM_ASSETS_H
#define BT_ROM_ASSETS_H
#include <ultra64.h>
/* Paired ROM ranges initialized together in the asset table. */
typedef struct RomAsset {
    const u8 *start, *end;
    const u8 *alternateStart, *alternateEnd;
} RomAsset;
extern RomAsset D_80125A68[];

/* These ranges end where another asset starts. */
extern u8 asset5End[];
extern u8 asset9End[];
extern u8 asset17End[];
extern u8 asset26End[];
extern u8 asset17AlternateEnd[];

extern u8 D_auto_B06F9C40[];
extern u8 D_auto_B06FEE7B[];
extern u8 D_auto_B06FEE80[];
extern u8 D_auto_B07017CF[];
extern u8 D_auto_B07017D0[];
extern u8 D_auto_B070510B[];
extern u8 D_auto_B0705110[];
extern u8 D_auto_B0709533[];
extern u8 D_auto_B0709538[];
extern u8 D_auto_B0709BFE[];
extern u8 D_auto_B0709C00[];
extern u8 D_auto_B070D997[];
extern u8 D_auto_B070D998[];
extern u8 D_auto_B0711DCF[];
extern u8 D_auto_B0711DD0[];
extern u8 D_auto_B0716B2E[];
extern u8 D_auto_B0716B30[];
extern u8 D_auto_B07175C6[];
extern u8 D_auto_B07175C8[];
extern u8 D_auto_B071B3DA[];
extern u8 D_auto_B071B3E0[];
extern u8 D_auto_B0722A4D[];
extern u8 D_auto_B0722A50[];
extern u8 D_auto_B0726272[];
extern u8 D_auto_B0726278[];
extern u8 D_auto_B0727F76[];
extern u8 D_auto_B0727F78[];
extern u8 D_auto_B072D02C[];
extern u8 D_auto_B072D030[];
extern u8 D_auto_B0730C8C[];
extern u8 D_auto_B0730C90[];
extern u8 D_auto_B0731460[];
extern u8 D_auto_B073789B[];
extern u8 D_auto_B07378A0[];
extern u8 D_auto_B07388F5[];
extern u8 D_auto_B0738900[];
extern u8 D_auto_B073B2ED[];
extern u8 D_auto_B073B2F0[];
extern u8 D_auto_B0742D4E[];
extern u8 D_auto_B0742D50[];
extern u8 D_auto_B07472BF[];
extern u8 D_auto_B07472C0[];
extern u8 D_auto_B074F0F3[];
extern u8 D_auto_B074F0F8[];
extern u8 D_auto_B0754EEE[];
extern u8 D_auto_B0754EF0[];
extern u8 D_auto_B0756FA0[];
extern u8 D_auto_B075EC8F[];
extern u8 D_auto_B075EC90[];
extern u8 D_auto_B0767ED4[];
extern u8 D_auto_B0767ED8[];
extern u8 D_auto_B076FE3E[];
extern u8 D_auto_B076FE40[];
extern u8 D_auto_B0771EA8[];
extern u8 D_auto_B077A36E[];
extern u8 D_auto_B077A370[];
extern u8 D_auto_B0783327[];
extern u8 D_auto_B0783328[];
extern u8 D_auto_B078A974[];
extern u8 D_auto_B078A978[];
extern u8 D_auto_B07909F2[];
extern u8 D_auto_B07909F8[];
extern u8 D_auto_B079731D[];
extern u8 D_auto_B0797320[];
extern u8 D_auto_B079EB33[];
extern u8 D_auto_B079EB38[];
extern u8 D_auto_B07A6187[];
extern u8 D_auto_B07A6188[];
extern u8 D_auto_B07A8868[];
extern u8 D_auto_B07ADEE6[];
extern u8 D_auto_B07ADEE8[];
extern u8 D_auto_B07B0F3F[];
extern u8 D_auto_B07B0F40[];
extern u8 D_auto_B07B4508[];
extern u8 D_auto_B07B69A0[];

extern u8 D_auto_B0308290[];
extern u8 D_auto_B030BFE0[];
extern u8 D_auto_B03102D0[];
extern u8 D_auto_B0312D90[];
extern u8 D_auto_B0316C60[];

extern StageImage D_auto_80141768[];
extern HudIcon D_auto_80141308[];

#endif
