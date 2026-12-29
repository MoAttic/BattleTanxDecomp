#ifndef GAME_RENDER_CALLS_H
#define GAME_RENDER_CALLS_H

#include <ultra64.h>

/* code_800ec3f0 */
s32 gameModeTableGet(void);
s32 value80137900Doubled(void);
s32 scoreSplitGet(s32 arg0);
s32 demoEventValueForKind(s32 kind);
void timerReset8033B628(void);

/* code_800f3ae0 */
s32 angleFromRadiansShifted(f32 radians);

/* code_800f45c8 */
void hudDrawRotatingOverlay(s32 arg0);

/* code_8010527c */
void creditsDrawScroll(void **gfxp);

/* code_80105d90 */
void textDrawStringRightAligned(void *arg0, u8 *arg1, s32 arg2, s32 arg3);

/* code_8010cb60 */
s32 effectSpawnKind1C(void *arg0, s32 arg1, f32 arg2, f32 arg3, u16 arg4, u8 arg5);

/* code_8010d850 */
void playerDecayVelocityScale(void);
void counter803C4D70Clear(void);

#endif
