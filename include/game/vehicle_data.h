#ifndef GAME_VEHICLE_DATA_H
#define GAME_VEHICLE_DATA_H

#include <ultra64.h>

struct NavigationMesh;
#include "shared/bt_unit.h"

/* The tuning of the three kinds of units, in the order small, middle and large. */
extern f32 D_80125EF0[3]; /* turn rate */
extern f32 D_auto_80125EFC[3]; /* spawnTuning */
extern f32 D_auto_80125F08[3]; /* drag */
extern f32 D_80125F18[3]; /* thrust */
extern f32 D_auto_80125F24[3]; /* mass */
extern s32 D_80125FA0;
extern struct NavigationMesh *D_80135834;
extern s32 D_801B4AA8;
extern s32 D_auto_801B4AD4;
extern f32 D_80125F94[];
extern f32 D_802D8150;
extern f32 D_802D8154;

struct DriveCommand;
struct CombatUnit;
void unitUpdateDriveControl(struct CombatUnit *unit, struct DriveCommand *input, s32 mode);
void unitUpdateDriveAuto(struct CombatUnit *unit, struct DriveCommand *input);
u16 unitHeadingFromMotionVector(struct CombatUnit *unit, Kinematics *motion);
void unitHandleContactWithEffect(struct CombatUnit *unit, void *object, s32 kind, f32 *point);

#endif
