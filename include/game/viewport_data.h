#ifndef GAME_VIEWPORT_DATA_H
#define GAME_VIEWPORT_DATA_H

#include <ultra64.h>
#include "game/data_records.h"

/* What the setup of a player needs: the order it fills for each unit, and the calls that start its camera. */

struct AttachedCamera;
struct EffectHeader;
struct Vec3f;

extern SpawnOrder D_801260F8;
extern s32 D_auto_010001E0;
extern u8 D_auto_80135772;

s16 offsetForKind(u16 kind, s32 index);
void queryObjectInit(struct AttachedCamera *camera, struct Vec3f *offset, struct EffectHeader *anchor, s32 mode);
s32 viewObjectIsSelectable(PlayerRecord *player, Scene *scene);

#endif
