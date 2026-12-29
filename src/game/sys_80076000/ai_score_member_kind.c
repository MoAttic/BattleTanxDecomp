#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "shared/bt_span_1000_code_800e0b00.h"
#include "include_asm.h"

#include "shared/bt_ai_team.h"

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

INCLUDE_RODATA("span_1000", D_80074928);
INCLUDE_RODATA("span_1000", D_80074948);
INCLUDE_RODATA("span_1000", D_8007494C);
f32 aiScoreObjectiveProximity(AiScoreContext *context) {
    f32 point[2];
    f32 distance;
    f32 score;
    CombatUnit *member;

    if (context->memberPlay == context->slotPlay) {
        return D_80074928;
    }
    if (aiFindNearestPlayerUnit(context->player->objectiveId, point, 1) != NULL) {
        distance = unitDistanceToPoint(context->unit, point);
        if (distance < D_auto_8007492C) {
            return (distance / D_auto_80074930) + D_auto_80074934;
        }
        member = context->unit;
        switch (member->kind) {
        case 2:
            score = D_auto_80074938;
            if (member->flags & 4) {
                return D_auto_8007493C;
            }
            return score;
        case 0:
            return D_auto_80074940;
        case 1:
            return D_auto_80074944;
        }
    }
    return 0.0f;
}
#include "span_1000/code_8008f4ec.h"
#include "game/ai_commands.h"

f32 aiScoreSamePlayState2(AiScoreContext *context) {
    if (context->memberPlay == context->slotPlay && unitIsState2(context->unit)) {
        return D_80074948;
    }
    return 0.0f;
}
f32 aiScoreSamePlayConstant(AiScoreContext *context) {
    f32 score = D_8007494C;

    if (context->memberPlay != context->slotPlay) {
        score = 0.0f;
    }
    return score;
}
