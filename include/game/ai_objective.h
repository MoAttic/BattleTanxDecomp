#ifndef GAME_AI_OBJECTIVE_H
#define GAME_AI_OBJECTIVE_H

#include <ultra64.h>

struct ResetState;

s32 aiSetObjective(struct ResetState *context);
s32 aiSetRailSpeed(struct ResetState *context);
s32 aiOpCopyFlag(struct ResetState *context);
s32 aiOpCopyFlagInverted(struct ResetState *context);
s32 aiOpSetTimerRange(struct ResetState *context);
s32 aiOpSpawnModeEffect(struct ResetState *context, s32 action);
s32 aiOpUnitCall99D90(struct ResetState *arg0);
s32 aiOpSetMode8(struct ResetState *arg0);
s32 aiOpSetMode3(struct ResetState *arg0);
s32 aiOpSetMode2(struct ResetState *arg0);
s32 aiOpSetSelectionFlag(struct ResetState *context);
s32 aiOpClearSelectionFlag(struct ResetState *context);
s32 aiOpClearUnitChildValue18(struct ResetState *arg0);
s32 aiOpRunUnitRoutine4494(struct ResetState *arg0);
s32 aiOpSetDeadline(struct ResetState *context);
s32 aiClearDeadline(struct ResetState *context);
s32 aiSetThresholdBelowHealth(struct ResetState *context);
s32 aiSetThresholdHalfHealth(struct ResetState *context);

#endif
