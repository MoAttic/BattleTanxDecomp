#include "game/unit_actions.h"
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "span_1000/code_800e9538.h"
#include "game/ai_commands.h"
#include "include_asm.h"
#include "game/mapped_data.h"

#include "game/sys_80076000.h"
#include "shared/bt_unit.h"
#include "shared/bt_player.h"
#include "game/ai_commands.h"
#include "span_1000/code_800e9538.h"



s32 entityProbeUnitPointSign(void *entity, s16 unitId)
{
    CombatUnit *unit = unitGetRecord(unitId);
    f32 point[2];
    s32 result;

    point[1] = unit->position[0];
    point[0] = unit->position[2];
    unitComputeHeadingErrors(entity, point, 0, &result, 0);
    return (u32)result >> 31;
}

f32 aiScoreHasLinkedPlayer(struct AiUnitContext *context) {
    PlayerRecord *owner = context->player;
    return owner->linkedId != 0xFF ? 1.0f : 0.0f;
}

INCLUDE_RODATA("span_1000", D_80074820);
INCLUDE_RODATA("span_1000", D_80074828);
INCLUDE_RODATA("span_1000", D_8007482C);
INCLUDE_RODATA("span_1000", D_80074830);
INCLUDE_RODATA("span_1000", D_80074834);
INCLUDE_RODATA("span_1000", D_80074838);
INCLUDE_RODATA("span_1000", D_8007483C);
INCLUDE_RODATA("span_1000", D_80074840);
INCLUDE_RODATA("span_1000", D_80074844);
INCLUDE_RODATA("span_1000", D_80074848);
INCLUDE_DATA("span_1000", D_8007484C);
INCLUDE_RODATA("span_1000", D_80074850);
INCLUDE_RODATA("span_1000", D_80074854);
INCLUDE_RODATA("span_1000", D_80074858);
#include <ultra64.h>
#include "game/mapped_data.h"

f32 aiScoreNoLinkedPlayer(AiUnitContext *context) {
    s16 id = context->player->linkedId;
    f32 score = D_80074820;

    if (id == 255) {
        score = 0.0f;
    }
    return D_auto_80074824 - score;
}
f32 aiScoreLinkedAlly(struct AiUnitContext *context) {
    PlayerRecord *player = context->player;
    s32 team;
    f32 score;
    CombatUnit *linked;
    s16 id = player->linkedId;

    if (id != 0xFF) {
        linked = unitGetRecord(id);
        team = playerGetRecord(linked->player)->team;
        score = D_80074828;
        if (team == context->teamId) {
            return score;
        }
    }
    return 0.0f;
}
f32 aiScoreLinkedOpponent(struct AiUnitContext *context) {
    PlayerRecord *player = context->player;
    s32 team;
    f32 score;
    CombatUnit *linked;
    s16 id = player->linkedId;

    if (id != 0xFF) {
        linked = unitGetRecord(id);
        team = playerGetRecord(linked->player)->team;
        score = D_8007482C;
        if (team != context->teamId) {
            return score;
        }
    }
    return 0.0f;
}
f32 aiScoreLinkedHeading(struct AiUnitContext *context) {
    PlayerRecord *player = context->player;
    CombatUnit *linked;
    f32 point[2];
    s32 delta;

    if (player->linkedId != 0xFF) {
        CombatUnit *unit = context->unit;
        f32 score;

        linked = unitGetRecord(player->linkedId);
        point[1] = linked->position[0];
        point[0] = linked->position[2];
        unitComputeHeadingErrors(unit, point, NULL, &delta, 0);
        score = D_80074830;
        if (delta < 0) {
            return score;
        }
    }
    return 0.0f;
}
f32 aiScoreLinkedUnitAhead(struct AiUnitContext *context) {
    PlayerRecord *player = context->player;
    CombatUnit *linked;
    f32 point[2];
    s32 delta;

    if (player->linkedId == 0xFF) {
        return 0.0f;
    } else {
        CombatUnit *unit = context->unit;
        f32 score;

        linked = unitGetRecord(player->linkedId);
        point[1] = linked->position[0];
        point[0] = linked->position[2];
        unitComputeHeadingErrors(unit, point, NULL, &delta, 0);
        score = 0.0f;
        if (delta >= 0) {
            score = D_80074834;
        }
        return score;
    }
}
#include "game/sys_80076000.h"

f32 aiScoreInvertEval1000(struct AiUnitContext *context) {
    return D_80074838 - aiEvaluateScore(context, 4096);
}
f32 aiScoreInvertEval1001(struct AiUnitContext *context) {
    return D_8007483C - aiEvaluateScore(context, 4097);
}

f32 aiScoreProgress(void *arg0) {
    AiScoreContext *context = arg0;
    f32 score;
    s32 start;
    s32 limit;
    s32 amount;
    s32 current;
    CombatUnit *record;
    CombatUnit *updated;

    record = context->player;
    start = record->threshold;
    current = record->health;
    limit = record->maxHealth;
    amount = current - start;
    if (limit < current) {
        record->health = limit;
    }
    if (amount <= 0) {
        score = 0.0f;
    } else {
        updated = context->player;
        score = (f32) amount / (f32) (updated->maxHealth - updated->threshold);
    }
    return score;
}

f32 aiScoreProgressInverse(void *arg0) {
    AiScoreContext *arg0Record = arg0;
    f32 var_f2;
    s32 start;
    s32 temp_a2;
    s32 temp_a3;
    s32 temp_v0;
    CombatUnit *temp_a1;
    CombatUnit *temp_v0_2;

    temp_a1 = arg0Record->player;
    start = temp_a1->threshold;
    temp_v0 = temp_a1->health;
    temp_a2 = temp_a1->maxHealth;
    temp_a3 = temp_v0 - start;
    if (temp_a2 < temp_v0) {
        temp_a1->health = temp_a2;
    }
    if (temp_a3 > 0) {
        temp_v0_2 = arg0Record->player;
        var_f2 = (f32) temp_a3 / (f32) (temp_v0_2->maxHealth - temp_v0_2->threshold);
    } else {
        var_f2 = 0.0f;
    }
    return D_80074840 - var_f2;
}

f32 aiScoreSecondaryIsState1(void *arg0) {
    AiScoreContext *arg0Record = arg0;
    CombatUnit *temp_a0;

    temp_a0 = arg0Record->player;
    if ((temp_a0->secondary.mode == 1) && (unitIsState1(temp_a0->secondary.unit) != 0)) {
        return D_80074844;
    }
    return 0.0f;
}

#include "game/sys_80076000.h"
#include "shared/bt_unit.h"
#include "span_1000/code_800e9538.h"
f32 aiScoreSecondaryIsState1Inverse(struct AiUnitContext *context)
{
    f32 weight;
    CombatUnit *unit = context->unit;
    if (unit->secondary.mode == 1 && unitIsState1(unit->secondary.unit)) {
        weight = D_80074848;
    } else {
        weight = 0.0f;
    }
    return D_8007484C - weight;
}

f32 aiScoreLinkCountA(CombatUnit *unit) {
    EffectKind15 *link = unit->carriedBoxes;
    f32 score = 0.0f;

    while (link) {
        score += D_80074850;
        link = link->next;
    }
    return score;
}
f32 aiScoreLinkCountB(AiUnitContext *context) {
    EffectKind15 *link = context->unit->carriedBoxes;
    f32 score = 0.0f;

    while (link) {
        score += D_80074854;
        link = link->next;
    }
    return score;
}
f32 aiScoreLinkCountInverted(AiUnitContext *context) {
    EffectKind15 *link = context->unit->carriedBoxes;
    f32 score = 0.0f;

    while (link) {
        score += D_80074858;
        link = link->next;
    }
    return D_auto_8007485C - score;
}
