#ifndef GAME_SCENE_CALLS_H
#define GAME_SCENE_CALLS_H

#include <ultra64.h>

/* code_80083394 */
s32 pointInsideBounds(f32 arg0, f32 arg1);

/* code_80088590 */
s32 levelLoadAndInit(s32 arg0, u8 *arg1, s32 arg2, u8 *arg3, u32 arg4, void *arg5, u32 arg6, s32 arg7);

/* code_8008ade0 */
void effectUpdateAllLists(s32 mode);
void effectNotifyAllLists(void);
void effectTablesInit(void);
void effectWalkLists(void);
void effectSpawnKind01(f32 x, f32 z, s16 angle);

#endif
