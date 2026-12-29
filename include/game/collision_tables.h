#ifndef GAME_COLLISION_TABLES_H
#define GAME_COLLISION_TABLES_H

#include <ultra64.h>
#include "shared/bt_player.h"

extern f32 D_8007273C;
extern f64 D_80072780;
extern s32 D_80072498;
extern u8 D_80125EC0[];
extern Vec3f D_auto_801256F0;
extern u8 D_auto_80125ED4[];

void cameraSetEyeOffsetBlended(AttachedCamera *camera, Vec3f *offset);
s32 effectSpawnKind02(Vec3f *, PointZX *, PointZX *, u16, u8, s32, s32, s32, void *, s32);
s32 effectSpawnRay(Vec3f *, PointZX *, f32, u16, u8, s32, s32, s32, void *, s32);
void entityResetValueF0SetAnchor(PlayerRecord *, void *);
void effectSpawnProfile42Muzzle(void *, s32);
s32 effectSpawnKind0E(Vec3f *origin, u16 heading, u8 player, void *owner);
s32 effectSpawnKind0F(Vec3f *, u16, u8, void *);
s32 effectSpawnKind1E(PointZX *, PointZX *, PointZX *, u8, u16, u8);

#endif
