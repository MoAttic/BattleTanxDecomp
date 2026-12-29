#ifndef SHARED_BT_SPAN_1000_CODE_800E21E4_H
#define SHARED_BT_SPAN_1000_CODE_800E21E4_H
#include <ultra64.h>
#include "shared/bt_unit.h"
extern s32 unitSetMode128(CombatUnit *unit);


extern s32 unitSetMode16(CombatUnit *unit);


extern void selectionClear(int *p);



















typedef struct DriveCommand { s32 mode; f32 turn, drive; s8 buttons[5]; } DriveCommand;
#include "shared/bt_unit.h"
#endif
