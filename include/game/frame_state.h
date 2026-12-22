#ifndef GAME_FRAME_STATE_H
#define GAME_FRAME_STATE_H

#include <ultra64.h>

extern u32 D_8035DBF8;
extern u8 *D_803620FC;
extern s32 D_80362104;
extern u32 D_80362108;

/**
 * Load the asset set of the current stage.
 *
 * @behavior Reset the stage state from the current settings, start the demo camera and read the stage asset blocks
 * from the cartridge when they fit the load buffer.
 */
void gameLoadStageAssets(void);

#endif
