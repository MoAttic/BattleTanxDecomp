#ifndef GAME_SCENE_RECORDS_H
#define GAME_SCENE_RECORDS_H

#include <ultra64.h>

struct ContactResult;
struct Scene;
struct Unknown8007E694Part1;
struct Unknown8008488CPart1;
struct CombatUnit;

void matrixAppendCachedList1(struct Unknown8007E694Part1 *matrix, u8 params);
void sceneQueueModelPartsMasked(struct Scene *scene, s32 model, void *view, s32 layer, s32 frame,
                   u8 mask, Gfx *source, s32 count, Gfx *override);
s32 sceneQuadVisibleMask(struct Scene *scene, f32 (*quad)[2]);
u8 sceneSphereVisibleMask(struct Unknown8008488CPart1 *table, f32 x, f32 y, f32 radius);
void unitClampValues3E0And3E4(struct CombatUnit *t, f32 x, f32 y);
u8 spatialBodyCollidesAny(s32 id, struct ContactResult *results, s32 *count);

#endif
