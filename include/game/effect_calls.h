#ifndef GAME_EFFECT_CALLS_H
#define GAME_EFFECT_CALLS_H

#include <ultra64.h>

struct PlayerRecord;
struct PlayerSetup;

/* code_800a3070 */
void playerIndexTablesInit(void);

/* code_800a30a8 */
void playerInitCameraView(struct PlayerRecord *player, struct PlayerSetup *setup);
s32 playerUpdateCameraControl(struct PlayerRecord *player);

#endif
