#ifndef SHARED_BT_SPAN_1000_CODE_800E21E4_H
#define SHARED_BT_SPAN_1000_CODE_800E21E4_H
#include <ultra64.h>
#include "shared/bt_unit.h"
extern s32 unitSetMode128(CombatUnit *unit);


extern s32 unitSetMode16(CombatUnit *unit);


extern void selectionClear(int *p);



















/* What a unit does next: how fast it drives, how fast the hull turns and the turret turns, and its buttons. */
typedef struct DriveCommand {
    f32 drive;
    f32 turn;
    f32 turretTurn;
    u8 fireMain;
    u8 mainPressed;
    u8 fireSpecial;
    u8 specialPressed;
    u8 leaveRail;
    u8 holdHull; /* off a rail: the hull stays when the turret turns */
} DriveCommand;
#include "shared/bt_unit.h"
#endif
