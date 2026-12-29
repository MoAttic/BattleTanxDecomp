#ifndef GAME_SCREEN_DATA_H
#define GAME_SCREEN_DATA_H

#include <ultra64.h>

typedef void (*ScreenCallback)();
typedef void (*ScreenDrawCallback)(f32);
extern ScreenDrawCallback D_auto_80327620[21];
extern ScreenCallback D_auto_80327678[];
extern s32 D_auto_80327610;
extern u8 *D_80327600;
extern u8 *D_auto_803275FC;
extern u8 *D_auto_80327608;
extern u8 *D_auto_8032760C;

#endif
