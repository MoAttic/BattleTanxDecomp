#ifndef GAME_COLLISION_TABLES_H
#define GAME_COLLISION_TABLES_H

#include <ultra64.h>

extern f32 D_8007273C;
extern f64 D_80072298;
extern f64 D_800722B8;
extern f64 D_800722F8;
extern f64 D_80072780;
extern s32 D_80072238;
extern s32 D_80072498;
extern s32 D_80125EC0;
extern s32 D_auto_800722D0;
extern s32 D_auto_800722D4;
extern s32 D_auto_80072358;
extern s32 D_auto_8007235C;
extern s32 D_auto_801256F0;
extern s32 D_auto_80125ED4;
extern u8 D_auto_80125EC3;

s32 cameraSetEyeOffsetBlended(void *, s32 *);
s32 effectSpawnKind02(f32 *, f32 *, f32 *, s32, s32, s32, s32, s32, s32, s32);
s32 effectSpawnRay(f32 *, f32 *, f32, s32, s32, s32, s32, s32, s32, s32);
s32 entityResetValueF0SetAnchor(void *, s32);
void effectSpawnProfile42Muzzle(void *, s32);
s32 effectSpawnKind0E(f32 *origin, u16 heading, u8 player, s32 owner);
s32 effectSpawnKind0F(f32 *, s32, u8, s32);
s32 effectSpawnKind1E(f32 *, f32 *, f32 *, u8, s32, s32);

#endif
