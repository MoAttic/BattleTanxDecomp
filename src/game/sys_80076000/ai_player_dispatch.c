#include "game/unit_actions.h"
#include "game/navigation_calls.h"
#include "include_asm.h"

#include <ultra64.h>
#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_80091a60.h"
#include "shared/bt_unit.h"
#include "shared/bt_player.h"
#include "shared/bt_records.h"
#include "shared/bt_externs.h"

void playerRefreshUnitQueues(u16 slot)
{
    s16 *members = playerGetRecord(slot);
    AiUnitContext query;
    CombatUnit *unit;
    s16 id;
    u16 i;

    for (i = 0; i < 5; i++) {
        id = members[i];
        unit = unitGetRecord(id);
        if (unit->visible == 0) {
            continue;
        }
        if (unitIsState1(unit)) {
            continue;
        }
        if (unit->carriedBoxes == 0) {
            if (unit->routines.count != 0 && unit->routines.slots[0].kind == 16) {
                aiScoreContextInit(&query, id);
                aiQueueRunUntil(&query, 0);
            }
        } else if (unit->routines.count != 0 && unit->routines.slots[0].kind != 16) {
            aiScoreContextInit(&query, id);
            aiQueueRunUntil(&query, 0);
            callbackStackPush(query.queue, 16);
        }
    }
}
#include "game/mapped_calls.h"
#include "shared/bt_ai_team.h"

void aiDispatchUnitsForTeam(s32 index) {
    AiTeam *team = &D_8033A980[(u16)index];
    CombatUnit *unit;
    s16 id;
    u16 i;

    if (team->active) {
        for (i = 0; i < team->own.unitCount; i++) {
            id = team->own.unitIds[i];
            unit = unitGetRecord(id);
            if (unit->visible && unit->mode == 2) {
                aiRunOpWithTargetMode2((s32)team, unit, index, id);
            }
        }
    }
}
#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_8007a470.h"


void aiFlagPlayer(s32 arg0) {
    D_8033AAC8[arg0 & 0xFFFF] = 1;
}

void aiFlagAllPlayers(void) {
    u16 i;
    for (i = 0; i < playerGetCount(); i++) {
        D_8033AAC8[i] = 1;
    }
}

#include "game/mapped_data.h"

#include "game/world_data.h"

void aiTickAllPlayers(void) {
    AiUnitContext context;
    PlayerRecord *player;
    CombatUnit *unit;
    AiTeam *team;
    u16 i, j;
    s16 id;

    if (D_auto_80135896 <= 0) {
        u16 k;
        for (k = 0; k < playerGetCount(); k++) {
            D_8033AAC8[k] = 1;
        }
        D_auto_80135896 = 100;
    } else {
        D_auto_80135896--;
    }
    for (i = 0; i < playerGetCount(); i++) {
        player = playerGetRecord(i);
        for (j = 0; j < 5; j++) {
            id = player->unitIds[j];
            unit = unitGetRecord(id);
            if (!unit->visible || unitIsState1(unit)) {
                continue;
            }
            if (!unit->carriedBoxes) {
                if (unit->routines.count && unit->routines.slots[0].kind == 16) {
                    aiScoreContextInit(&context, id);
                    aiQueueRunUntil(&context, 0);
                }
            } else if (unit->routines.count && unit->routines.slots[0].kind != 16) {
                aiScoreContextInit(&context, id);
                aiQueueRunUntil(&context, 0);
                callbackStackPush(context.queue, 16);
            }
        }
        if (D_8033AAC8[i]) {
            D_8033AAC8[i] = 0;
            aiRunOpForPlayer(i);
        }
    }
    for (i = 0; i < D_auto_80135894; i++) {
        CombatUnit *member;
        s16 memberId;
        u16 slot;
        team = &D_8033A980[i];
        if (team->active) {
            for (slot = 0; slot < team->own.unitCount; slot++) {
                memberId = team->own.unitIds[slot];
                member = unitGetRecord(memberId);
                if (member->visible && member->mode == 2) {
                    aiRunOpWithTargetMode2((s32)team, member, i, memberId);
                }
            }
        }
    }
}
void fieldsClearFive(AiTeam *fields)
{
    fields->allies.entityCount = 0;
    fields->allies.unitCount = 0;
    fields->own.entityCount = 0;
    fields->own.unitCount = 0;
    fields->active = 0;
}

void aiListsAppendPlayerUnits(AiTeam *lists, s16 id)
{
    s16 linkedId;
    s16 *linkedIds;
    s32 i;
    s32 index;

    linkedIds = playerGetRecord(id & 0xFFFF);
    lists->own.entityIds[lists->own.entityCount] = id;
    lists->own.entityCount++;
    for (i = 0; (u32)(i & 0xFFFF) < 5U; i++) {
        index = i & 0xFFFF;
        linkedId = linkedIds[index];
        unitGetRecord(linkedId);
        lists->own.unitIds[lists->own.unitCount] = linkedId;
        lists->own.unitCount++;
    }
}
#include "shared/bt_span_1000_code_8008b1f0.h"

s32 value802DF34AGet(void);

/**
 * Add a player and its five units to a group.
 * @param group the group
 * @param id the player number
 */
static inline void groupAddPlayer(AiGroup *group, u16 id) {
    PlayerRecord *player = playerGetRecord(id);
    u16 i;
    s16 unit;

    group->entityIds[group->entityCount] = id;
    group->entityCount++;
    for (i = 0; i < 5; i++) {
        unit = player->unitIds[i];
        unitGetRecord(unit);
        group->unitIds[group->unitCount] = unit;
        group->unitCount++;
    }
}

/**
 * Take all players and units out of a team.
 * @param team the team
 */
static inline void teamClear(AiTeam *team) {
    team->allies.entityCount = 0;
    team->allies.unitCount = 0;
    team->own.entityCount = 0;
    team->own.unitCount = 0;
    team->active = 0;
}

/**
 * Rebuild the lists of the players and units of each team and of its opponents.
 */
void aiResetTeamTables(void) {
    s32 active[4];
    AiTeam *team, *other;
    u16 i, j, k, count, id, cleared, shown, known;

    for (shown = 0; shown < 4; shown++) {
        D_8033AAC8[shown] = 0;
    }
    D_auto_80135894 = 4;
    for (cleared = 0; cleared < 4; cleared++) {
        active[cleared] = 0;
        teamClear(&D_8033A980[cleared]);
    }
    count = value802DF34AGet();
    for (id = 0; id < count; id++) {
        u8 number = playerGetRecord(id)->team;

        active[number] = 1;
        D_8033A980[number].active = 1;
        groupAddPlayer(&D_8033A980[number].own, id);
    }
    for (i = 0; i < D_auto_80135894; i++) {
        team = &D_8033A980[i];
        if (team->active) {
            for (j = 0; j < D_auto_80135894; j++) {
                if (i != j) {
                    other = &D_8033A980[j];
                    if (other->active) {
                        for (k = 0; k < other->own.entityCount; k++) {
                            groupAddPlayer(&team->allies, other->own.entityIds[k]);
                        }
                    }
                }
            }
        }
    }
    for (known = 0; known < playerGetCount(); known++) {
        D_8033AAC8[known] = 1;
    }
    D_80135890 = aiSpawnEffectKind0B(D_auto_80135894, D_8033A980);
}
#include "shared/bt_span_1000_code_800e3bc0.h"
#include "shared/bt_rom_assets.h"
/* noopStub800E5198 -- does nothing: the return and its empty delay slot. */

void noopStub800E5198(void) {
}

s32 levelHasAlternateStart(s32 index, s32 unused, s32 players, s32 mode)
{
    return D_80125A68[index].alternateStart != 0;
}

#include "shared/bt_span_1000_code_800e3bc0.h"
#include "game/sys_80076000.h"
#include "shared/bt_player.h"
#include "shared/bt_unit.h"
#include "span_1000/code_8007eba0.h"

void noopStub800E51B8(void) {
}

void cameraAnchorFollowSelected(void)
{
    PlayerRecord *player = playerGetRecord(0);
    void *own;
    s32 fallback;
    CombatUnit *unit;

    fallback = 0;
    unit = unitGetRecord(player->selectedUnit);
    if (unit == 0) {
        own = 0;
    } else {
        own = unit->effect;
    }
    if (D_8013589D < 20) {
        CombatUnit *selected = unitGetRecord(D_8013589D);
        D_8013589E = selected->mode;
        if (selected->visible != 0 && D_8013589F != 0) {
            player->camera.anchor = selected->effect;
        } else {
            fallback = 1;
        }
    } else {
        fallback = 1;
        D_8013589E = 0;
    }
    if (fallback && ((D_8013589F != 0) & (own != 0)) && player->camera.anchor != own) {
        player->camera.anchor = own;
    }
}

INCLUDE_DATA("span_1000", D_800E529C);
