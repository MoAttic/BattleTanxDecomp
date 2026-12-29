#ifndef GAME_VEHICLE_DATA_H
#define GAME_VEHICLE_DATA_H

#include <ultra64.h>
#include "shared/bt_unit.h"

extern f64 D_80072150;
extern f64 D_80072190;
extern f32 D_80125EF0;
extern f32 D_80125F18;
extern s32 D_80125FA0;
extern s32 D_80135834;
extern s32 D_801B4AA8;
extern f32 D_auto_80125EF4;
extern f32 D_auto_80125EF8;
extern f32 D_auto_80125EFC;
extern f32 D_auto_80125F00;
extern f32 D_auto_80125F04;
extern f32 D_auto_80125F08;
extern f32 D_auto_80125F0C;
extern f32 D_auto_80125F10;
extern f32 D_auto_80125F1C;
extern f32 D_auto_80125F20;
extern f32 D_auto_80125F24;
extern f32 D_auto_80125F28;
extern f32 D_auto_80125F2C;
extern f64 D_800728B0;
extern f64 D_80072908;
extern f32 D_80072DD0;
extern s32 D_auto_801B4AD4;
extern f32 D_80072AD0;
extern f32 D_800755B0;
extern f32 D_80125F94[];
extern f32 D_802D8150;
extern f32 D_802D8154;

s32 unitUpdateDriveControl(void *unit, f32 *input, u8 mode);
s32 unitUpdateDriveAuto(void *unit, f32 *input);
struct CombatUnit;
u16 unitHeadingFromMotionVector(struct CombatUnit *unit, Kinematics *motion);
void unitHandleContactWithEffect(struct CombatUnit *unit, void *object, s32 kind, f32 *point);

#endif
