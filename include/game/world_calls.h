#ifndef GAME_WORLD_CALLS_H
#define GAME_WORLD_CALLS_H

#include <ultra64.h>

/* code_800bc448 */
s32 soundPlayAtVolumeA(s32 arg0, s16 arg1);

/* code_800bff68 */
s32 soundPlayAtVolumeB(s32 arg0, s16 arg1);

/* code_800c3730 */
s32 soundStartWithVolumeC3EA4(s32 arg0, s16 arg1);
void loadingScreenDrawFrame(Gfx **arg0);

/* code_800dd970 */
void forwardCallEC644(void);

/* code_800ddc60 */
void bufferClearBB8(void);
struct PathWork;
struct PolygonPoint;
struct CombatUnit;
void meshPathSearchExpand(struct PathWork *work, s32 unused1, struct PolygonPoint *from, s32 unused3, struct CombatUnit *unit, u8 *weights);

/* code_800df214 */
u16 meshPathSearchRun(u8 *path, f32 *from, f32 *to, struct CombatUnit *unit);
void meshSelectCell(u16 arg0);
void meshSetField20(s32 arg0);

#endif
