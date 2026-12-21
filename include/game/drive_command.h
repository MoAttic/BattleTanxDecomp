#ifndef GAME_DRIVE_COMMAND_H
#define GAME_DRIVE_COMMAND_H

#include "shared/bt_span_1000_code_800e21e4.h"

void driveCommandClear(s32 unused, DriveCommand *command);
void unitComputeDriveSteering(CombatUnit *unit, DriveCommand *out, void *target);

#endif
