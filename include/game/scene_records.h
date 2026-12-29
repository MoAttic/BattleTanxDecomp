#ifndef GAME_SCENE_RECORDS_H
#define GAME_SCENE_RECORDS_H

#include <ultra64.h>

struct ContactResult;
struct Scene;
struct ViewMatrix;
struct CombatUnit;

void matrixAppendCachedList1(struct ViewMatrix *matrix, u8 params);
void sceneQueueModelPartsMasked(struct Scene *scene, s32 model, void *view, s32 layer, s32 frame,
                   u8 mask, Gfx *source, s32 count, Gfx *override);
s32 sceneQuadVisibleMask(struct Scene *scene, f32 (*quad)[2]);
u8 sceneSphereVisibleMask(struct Scene *table, f32 x, f32 y, f32 radius);
void unitClampValues3E0And3E4(struct CombatUnit *t, f32 x, f32 y);
u8 spatialBodyCollidesAny(s32 id, struct ContactResult *results, s32 *count);

#endif
