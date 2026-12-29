#include "game/navigation_calls.h"
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "include_asm.h"
#include "shared/bt_unit.h"
#include "shared/bt_ai_team.h"
#include "shared/bt_span_1000_code_800e0b00.h"
#include "game/sys_80076000.h"
#include "span_1000/code_8008f4ec.h"
#include "game/ai_commands.h"

f32 aiScoreMemberKindC(AiScoreContext *context)
{
    CombatUnit *member;
    f32 score;

    if (context->memberPlay == context->slotPlay) {
        return 1.0f;
    }
    member = context->unit;
    switch (member->kind) {
    case 2:
        score = 0.8f;
        if (member->flags & 4) {
            score = 0.1f;
        }
        return score;
    case 0:
        return 0.9f;
    case 1:
    default:
        return 0.5f;
    }
}

f32 aiScoreObjectiveProximity(AiScoreContext *context) {
    f32 point[2];
    f32 distance;
    f32 score;
    CombatUnit *member;

    if (context->memberPlay == context->slotPlay) {
        return 1.0f;
    }
    if (aiFindNearestPlayerUnit(context->player->objectiveId, point, 1) != NULL) {
        distance = unitDistanceToPoint(context->unit, point);
        if (distance < 1000.0f) {
            return (distance / 2000.0f) + 0.5f;
        }
        member = context->unit;
        switch (member->kind) {
        case 2:
            score = 0.2f;
            if (member->flags & 4) {
                return 0.1f;
            }
            return score;
        case 0:
            return 0.3f;
        case 1:
            return 0.4f;
        }
    }
    return 0.0f;
}

f32 aiScoreSamePlayState2(AiScoreContext *context) {
    if (context->memberPlay == context->slotPlay && unitIsState2(context->unit)) {
        return 1.0f;
    }
    return 0.0f;
}
f32 aiScoreSamePlayConstant(AiScoreContext *context) {
    f32 score = 1.0f;

    if (context->memberPlay != context->slotPlay) {
        score = 0.0f;
    }
    return score;
}

f32 aiScoreNearOrigin(AiScoreContext *context) {
    f32 pos[2];
    f32 t;
    f32 r;
    s32 k;

    if (unitIsState1(context->unit) != 0) {
        return 0.0f;
    }
    k = context->unit->selection.mode;
    pos[1] = context->unit->position[0];
    r = 0.0f;
    pos[0] = context->unit->position[2];
    if ((u32)(k - 8) < 2U) {
        r = 0.5f;
    }
    t = 0.5f - (vectorLengthApprox(pos) / 16000.0f);
    if (t > 0.0f) {
        r += t;
    }
    return r;
}

#include "game/ai_commands.h"
#include "game/data_records.h"

typedef struct AiCandidate {
    u16 id;
    CombatUnit *unit;
    s32 action;
} AiCandidate;

void aiQueueRunUntil(AiUnitContext *, u32);
void callbackStackPush(CallbackStack *, s32);

/**
 * What a unit is doing.
 * @param unit the unit
 * @return the routine it runs, 0 when it runs none
 */
static inline s32 routineRunning(CombatUnit *unit) {
    return unit->routines.count ? unit->routines.slots[0].kind : 0;
}

/**
 * Set up the AI context of a unit.
 * @param context the context to fill
 * @param id the unit number
 */
static inline void memberContextInit(AiUnitContext *context, u16 id) {
    context->mode = 2;
    context->unitId = (u8)id;
    context->unit = unitGetRecord((s16)id);
    context->playerId = context->unit->player;
    context->player = playerGetRecord(context->unit->player);
    context->teamId = context->player->team;
    context->team = &D_8033A980[context->teamId];
    context->selection = &context->unit->selection;
    context->queue = &context->unit->routines.count;
    context->paramCount = 0;
    context->intParamCount = 0;
}

/**
 * Score what each unit of a computer player can do, and give it the best.
 * @param context the AI context
 */
void aiScorePlayerOptions(struct AiUnitContext *context) {
    AiScoreContext score;
    AiCandidate candidates[5];
    AiUnitContext member;
    AiCandidate *best, *candidate;
    CombatUnit *unit;
    AiPlay *play;
    f32 highest, value;
    u16 i, n, remaining;
    s16 id;

    score.player = context->player;
    if (!score.player->active) {
        return;
    }
    remaining = 0;
    score.playerId = context->playerId;
    score.target = &D_8033A980[score.player->team];
    for (n = 0; n < 5; n++) {
        id = score.player->unitIds[n];
        unit = unitGetRecord(id);
        if (unit->visible && unit->role != 0x42 && unit->selection.mode != 8) {
            candidates[n].id = id;
            candidates[n].unit = unit;
            if (unit->routines.count == 0) {
                candidates[n].action = 0;
            } else {
                candidates[n].action = unit->routines.slots[0].kind;
            }
            remaining++;
        } else {
            candidates[n].id = 0xFF;
            candidates[n].unit = NULL;
            candidates[n].action = 0;
        }
    }
    play = D_auto_80135CF8[score.player->playIndex];
    score.slotPlay = play->action;
    while (remaining) {
        highest = 0.0f;
        best = NULL;
        for (i = 0; i < 5; i++) {
            candidate = &candidates[i];
            if (candidate->unit == NULL) {
                continue;
            }
            score.unitId = candidate->id;
            score.unit = candidate->unit;
            score.memberPlay = routineRunning(score.unit);
            if (play->evaluate == NULL) {
                best = candidate;
                break;
            }
            if (score.unit->role == 0x42) {
                continue;
            }
            value = play->evaluate(&score);
            if (highest < value) {
                highest = value;
                best = candidate;
                if (highest >= 1.0f) {
                    break;
                }
            }
        }
        if (best) {
            if (best->action != play->action) {
                memberContextInit(&member, best->id);
                aiQueueRunUntil(&member, 0);
                callbackStackPush((CallbackStack *)member.queue, play->action);
            }
            remaining--;
            best->id = 0xFF;
            best->unit = NULL;
        }
        if (play[1].action) {
            play++;
            score.slotPlay = play->action;
        }
    }
}
INCLUDE_ASM("span_1000", func_800EA1AC);
