#ifndef GAME_NAVIGATION_CALLS_H
#define GAME_NAVIGATION_CALLS_H

#include <ultra64.h>

/* code_800e0b00 */
u16 meshCornerNeighbor(u16 index);

/* code_800e1a20 */
struct CombatUnit;
s32 unitLineOfFireBlocked(struct CombatUnit *unit, f32 *target);
f32 floatGetConstant4E4(void);
void unitResolveEncounter(s16 firstId, s16 secondId, f32 distance);

/* code_800e2acc */
struct CombatUnit;
struct DriveCommand;
void aiComputeUnitInput(struct CombatUnit *unit, struct DriveCommand *command);

/* code_800e3c34 */
void unitInitAiState(s16 id, s32 engaged, u8 role);

/* code_800e4820 */
void aiResetTeamTables(void);
s32 levelHasAlternateStart(s32 index, s32 unused, s32 players, s32 mode);

/* code_800e9da4 */
struct AiUnitContext;
s32 aiChooseAction(struct AiUnitContext *context);
void aiRunOpForPlayer(u16 arg0);

/* code_800eabb0 */
int gameModeIsActive(void);

/* mesh_edges */
void meshDisableKind(u8 kind);

#endif
