#ifndef GAME_SCREENSHOT_DATA_H
#define GAME_SCREENSHOT_DATA_H

#include <ultra64.h>
#include "game/data_records.h"

/* What a player brings from one stage to the next. */
typedef struct StageResult {
    s32 score;
    s32 won;
    s16 reserves;
} StageResult;

/* The stage that runs, as the rest of the game sees it: word 1 is how many people play it, word 2 how many players it has, word 3 its record. */
extern s32 D_auto_801B4AB0[4];

extern s32 D_auto_80125784;
extern s32 D_auto_801B4AD0;
extern s8 D_auto_801B4AE8;
extern u32 D_auto_801257A4;
extern u32 D_auto_801257AC;
extern u32 D_auto_801B4ACC;
extern StageRecord D_auto_80142DE8[17];
extern GameSettings D_auto_80145208[4];

void debugHandleScreenshot(StageRecord *state, StageResult *results);
void gameRunScoreRampStage(StageRecord *state, StageResult *results);
s32 gameStageRequestInit(s32, s32, s32, s16, s32, u32 (*)[0x11]);

#endif
