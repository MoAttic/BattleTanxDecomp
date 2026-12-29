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

typedef struct Record800E90E8A {
    u8 reserved00[0x8];
    void *value08;
} Record800E90E8A;

typedef struct Record800E90E8B {
    u8 reserved00[0x1C];
    s32 value1C;
    s32 value20;
    u8 reserved24[0x338];
    u16 value35C;
} Record800E90E8B;

typedef struct Record800E90E8C {
    u8 reserved00[0x20];
    s32 value20;
    u8 reserved24[0x338];
    u16 value35C;
} Record800E90E8C;

f32 aiScoreProgress(void *arg0) {
    Record800E90E8A *context = arg0;
    f32 score;
    s32 start;
    s32 limit;
    s32 amount;
    s32 current;
    Record800E90E8B *record;
    Record800E90E8C *updated;

    record = context->value08;
    start = record->value35C;
    current = record->value1C;
    limit = record->value20;
    amount = current - start;
    if (limit < current) {
        record->value1C = limit;
    }
    if (amount <= 0) {
        score = 0.0f;
    } else {
        updated = context->value08;
        score = (f32) amount / (f32) (updated->value20 - updated->value35C);
    }
    return score;
}

typedef struct Record800E9148A {
    u8 reserved00[0x8];
    void *value08;
} Record800E9148A;

typedef struct Record800E9148B {
    u8 reserved00[0x1C];
    s32 value1C;
    s32 value20;
    u8 reserved24[0x338];
    u16 value35C;
} Record800E9148B;

typedef struct Record800E9148C {
    u8 reserved00[0x20];
    s32 value20;
    u8 reserved24[0x338];
    u16 value35C;
} Record800E9148C;

f32 aiScoreProgressInverse(void *arg0) {
    Record800E9148A *arg0Record = arg0;
    f32 var_f2;
    s32 start;
    s32 temp_a2;
    s32 temp_a3;
    s32 temp_v0;
    Record800E9148B *temp_a1;
    Record800E9148C *temp_v0_2;

    temp_a1 = arg0Record->value08;
    start = temp_a1->value35C;
    temp_v0 = temp_a1->value1C;
    temp_a2 = temp_a1->value20;
    temp_a3 = temp_v0 - start;
    if (temp_a2 < temp_v0) {
        temp_a1->value1C = temp_a2;
    }
    if (temp_a3 > 0) {
        temp_v0_2 = arg0Record->value08;
        var_f2 = (f32) temp_a3 / (f32) (temp_v0_2->value20 - temp_v0_2->value35C);
    } else {
        var_f2 = 0.0f;
    }
    return D_80074840 - var_f2;
}

typedef struct Record800E91ACA {
    u8 reserved00[0x8];
    void *value08;
} Record800E91ACA;

typedef struct Record800E91ACB {
    u8 reserved00[0xB4];
    s32 valueB4;
    u8 reservedB8[0xC];
    s32 valueC4;
} Record800E91ACB;

f32 aiScoreSecondaryIsState1(void *arg0) {
    Record800E91ACA *arg0Record = arg0;
    Record800E91ACB *temp_a0;

    temp_a0 = arg0Record->value08;
    if ((temp_a0->valueB4 == 1) && (unitIsState1(temp_a0->valueC4) != 0)) {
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
    ScoreLink *link = unit->carriedBoxes;
    f32 score = 0.0f;

    while (link) {
        score += D_80074850;
        link = link->next;
    }
    return score;
}
f32 aiScoreLinkCountB(AiUnitContext *context) {
    ScoreLink *link = context->unit->carriedBoxes;
    f32 score = 0.0f;

    while (link) {
        score += D_80074854;
        link = link->next;
    }
    return score;
}
f32 aiScoreLinkCountInverted(AiUnitContext *context) {
    ScoreLink *link = context->unit->carriedBoxes;
    f32 score = 0.0f;

    while (link) {
        score += D_80074858;
        link = link->next;
    }
    return D_auto_8007485C - score;
}
