#ifndef GAME_EFFECT_CALLS_H
#define GAME_EFFECT_CALLS_H

#include <ultra64.h>

struct PlayerRecord;

/* code_800a3070 */
void playerIndexTablesInit(void);

/* code_800a30a8 */
void playerInitCameraView(void *arg0, void *arg1);
s32 playerUpdateCameraControl(struct PlayerRecord *player);

#endif
