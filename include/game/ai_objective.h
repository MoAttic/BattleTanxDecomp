#ifndef GAME_AI_OBJECTIVE_H
#define GAME_AI_OBJECTIVE_H

#include <ultra64.h>

struct AiUnitContext;

s32 aiSetObjective(struct AiUnitContext *context);
s32 aiSetRailSpeed(struct AiUnitContext *context);
s32 aiOpCopyFlag(struct AiUnitContext *context);
s32 aiOpCopyFlagInverted(struct AiUnitContext *context);
s32 aiOpSetTimerRange(struct AiUnitContext *context);
void aiOpSpawnModeEffect(struct AiUnitContext *context, s32 action);
s32 aiOpUnitCall99D90(struct AiUnitContext *arg0);
s32 aiOpSetMode8(struct AiUnitContext *arg0);
s32 aiOpSetMode3(struct AiUnitContext *arg0);
s32 aiOpSetMode2(struct AiUnitContext *arg0);
s32 aiOpSetSelectionFlag(struct AiUnitContext *context);
s32 aiOpClearSelectionFlag(struct AiUnitContext *context);
s32 aiOpClearUnitChildValue18(struct AiUnitContext *arg0);
s32 aiOpRunUnitRoutine4494(struct AiUnitContext *arg0);
s32 aiOpSetDeadline(struct AiUnitContext *context);
s32 aiClearDeadline(struct AiUnitContext *context);
s32 aiSetThresholdBelowHealth(struct AiUnitContext *context);
s32 aiSetThresholdHalfHealth(struct AiUnitContext *context);

#endif
