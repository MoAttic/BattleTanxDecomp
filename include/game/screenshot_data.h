#ifndef GAME_SCREENSHOT_DATA_H
#define GAME_SCREENSHOT_DATA_H

#include <ultra64.h>

extern f32 D_8007116C;
extern s32 D_80071104[12];
extern s32 D_80071150;
extern s32 D_auto_80125784;
extern s32 D_auto_801B4AD0;
extern s8 D_auto_801B4AE8;
extern u32 D_auto_801257A4;
extern u32 D_auto_801257AC;
extern u32 D_auto_801B4ACC;
extern u8 D_auto_8012579B;
extern u8 D_auto_80142DE8[];

s32 gameStageRequestInit(s32, s32, s32, s16, s32, u32 (*)[0x11]);

#endif
