#ifndef GAME_SCENE_VISIBILITY_H
#define GAME_SCENE_VISIBILITY_H

#include <ultra64.h>
#include "shared/bt_gfx.h"
#include "shared/bt_span_1000_code_800824e4.h"

/* What is drawn for each view of the screen, and the models that stay loaded for it. */

struct Vec3f;

void sceneSweepVisibleBounds(Scene *scene);
void sceneMarkPlayerModelRefs(void);
void sceneMarkModelRef(s32 index);
void objectComputeBoundingCorners(Scene *scene, SceneObject *object, s32 record);
s32 sceneQuadVisibleMask(Scene *scene, f32 (*quad)[2]);
void sceneQueueQuadForVisibleViews(s32 scene, s32 model, s32 matrix, s32 layer, s32 frame, void *corners, s32 height);
void sceneQueuePointForVisibleViews(Scene *scene, SceneModelPart *part, ViewMatrix *matrix, struct Vec3f *point, s32 frame);

#endif
