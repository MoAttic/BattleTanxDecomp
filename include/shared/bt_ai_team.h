#ifndef BT_AI_TEAM_H
#define BT_AI_TEAM_H
#include <ultra64.h>
#include "shared/bt_unit.h"
#include "shared/bt_player.h"
typedef struct AiGroup {
    s16 entityIds[3];
    u16 entityCount;
    s16 unitIds[15];
    u16 unitCount;
} AiGroup;
typedef struct AiTeam { AiGroup own, allies; u8 active; } AiTeam;
typedef struct AiScoreContext {
    u16 unitId;
    u16 playerId;
    CombatUnit *unit;
    PlayerRecord *player;
    void *target;
    s32 memberPlay, slotPlay;
} AiScoreContext;
extern void aiBuildUnitPairings(u16 teamCount, AiTeam *teams);
extern AiTeam D_8033A980[];
/* The per-unit AI state: its team, player and unit, the unit's selection and callback queue. */
typedef struct AiUnitContext {
    AiTeam *team;
    PlayerRecord *player;
    CombatUnit *unit;
    TargetSelection *selection; /* the picked target, then the secondary one */
    u32 *queue;
    s32 mode;
    s16 unitId;
    s16 playerId;
    u8 teamId;
    f32 params[4];
    s32 intParams[4];
    s32 paramCount;
    s32 intParamCount;
} AiUnitContext;
extern struct AiPlay *D_auto_80135CF8[];
#endif
