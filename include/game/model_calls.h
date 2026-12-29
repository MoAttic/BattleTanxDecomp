#ifndef GAME_MODEL_CALLS_H
#define GAME_MODEL_CALLS_H

#include <ultra64.h>

struct Scene;
struct Vec3f;

/* code_8007e140 */
s32 gameUpdateByScreenState(void);
void frameDrawSceneLayers(void);
void frameResetScratchBuffers(void);
int scratchPoolReset(void);
void levelSetupForMode(s32 arg0, s32 *arg1);
void sceneQueueBillboardParts(struct Scene *scene, s32 model, struct Vec3f *position, f32 scaleX, f32 scaleY, u16 angle, Gfx *source, s32 count,
                              s32 layer, u8 mask);
s32 pointInsideRadius(s32 base, s32 index, f32 x, f32 z);

#endif
