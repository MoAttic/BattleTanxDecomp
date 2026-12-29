#ifndef GAME_HUD_DATA_H
#define GAME_HUD_DATA_H

#include <ultra64.h>

extern PlayerRecord *D_auto_8037A130;
extern PlayerRecord *D_auto_8037A134;
extern PlayerRecord *D_auto_8037A138;
extern PlayerRecord *D_auto_8037A13C;
extern f32 D_80075038;
extern f32 D_80075040;
extern f32 D_80075044;
extern f32 D_80075048;
extern f32 D_8007507C;
extern f32 D_auto_8007503C;
extern f32 D_auto_8007515C, D_auto_8007516C;
extern f64 D_80075090;
extern f64 D_800750A8;
extern s32 D_8007511C;
extern s32 D_801B4AA8;
extern s32 D_auto_7FFF9000;
extern s32 D_auto_80005000;
extern s32 D_auto_80141148;
extern s32 D_auto_80141310;
extern s32 D_auto_80141314;
extern s32 D_auto_80141318;
extern s32 D_auto_8014131C;
extern s32 D_auto_80141320;
extern s32 D_auto_80141324;
extern s32 D_auto_80141328;
extern s32 D_auto_80141329;
extern s32 D_auto_801415D0;
extern s32 D_auto_80141600;
extern s32 D_auto_80141606;
extern s32 D_auto_80141610;
extern s32 D_auto_80141618;
extern s32 D_auto_80141624;
extern s32 D_auto_80141634;
extern s32 D_auto_80141644;
extern s32 D_auto_80141654;
extern s32 D_auto_8014165C;
extern s32 D_auto_801416A0;
extern s32 D_auto_80142DEC;
extern s32 D_auto_80142DF4;
extern s32 D_auto_8037A154;
extern s32 D_auto_8037A158;
extern s32 D_auto_8037A15C;
extern s32 D_auto_8037AD84;
extern s32 D_auto_8037AD88;
extern s32 D_auto_8037ADA0;
extern s32 D_auto_8037ADB4;
extern s32 D_auto_8037ADBC;
extern s32 D_auto_8037ADC0;
extern s32 D_auto_80382D9C;
extern s32 D_auto_80382DA0;
extern void *D_auto_8037A120;
extern void *D_auto_8037A124;
extern void *D_auto_8037A128;
extern void *D_auto_8037A12C;

s32 timeBonusCompute(s32 *);
s32 textDrawNumber(Gfx **);
void hudDrawLevelResults(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void menuDrawLevelCounter(s32, s32);
void hudDrawBonusTally(s32, s32, s32, s32, s32, s32, s32);
void hudDrawPlayerStatsPanel(s32);

#endif
