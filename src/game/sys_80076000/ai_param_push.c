#include "include_asm.h"

#include <ultra64.h>
#include "game/sys_80076000.h"
#include "shared/bt_records.h"
#include "shared/bt_externs.h"

void aiPushIntParam(AiUnitContext *params, s32 value)
{
    params->intParams[params->intParamCount] = value;
    params->intParamCount++;
}
void aiPushParam(AiUnitContext *context, f32 value)
{
    context->params[context->paramCount] = value;
    context->paramCount++;
}
#include "shared/bt_span_1000_code_800e9200.h"

              /* size 0x0 */

s32 aiScoreReturnZero9A20(void) {
    return 0;
}

              /* size 0x0 */

s32 aiScoreReturnZero9A28(void) {
    return 0;
}

#include "game/ai_commands.h"

f32 aiScoreSamePlay(AiScoreContext *context) {
    f32 score = D_800748E4;

    if (context->memberPlay != context->slotPlay) {
        score = 0.0f;
    }
    return score;
}
#include "game/mapped_data.h"

#include "shared/bt_ai_team.h"

f32 aiScoreSamePlayOrFlag4(AiScoreContext *context) {
    f32 score;

    if (context->memberPlay == context->slotPlay) {
        score = D_800748E8;
    } else {
        u16 flags = context->unit->flags;

        score = D_auto_800748EC;
        if (!(flags & 4)) {
            score = 0.0f;
        }
    }
    return score;
}

#include "game/world_data.h"

f32 aiScoreMemberKindA(AiScoreContext *context) {
    f32 score;
    s32 kind;
    CombatUnit *unit;

    if (context->memberPlay == context->slotPlay) {
        return D_800748F0;
    }
    unit = context->unit;
    kind = unit->kind;
    if (kind == 1) {
        goto standard;
    }
    if (kind == 0) {
        goto idle;
    }
    if (kind == 2) {
        score = D_auto_800748F4;
        if (unit->flags & 4) {
            return D_auto_800748F8;
        }
        return score;
    }
    goto standard;
idle:
    return D_auto_800748FC;
standard:
    return D_auto_80074900;
}

f32 aiScoreMemberKindB(AiScoreContext *context) {
    f32 score;
    s32 kind;
    CombatUnit *unit;

    if (context->memberPlay != context->slotPlay) {
        unit = context->unit;
        kind = unit->kind;
        if (kind == 1) {
            goto other;
        }
        if (kind == 0) {
            goto zero;
        }
        if (kind != 2) {
            goto other;
        }
        score = D_80074904;
        if (!(unit->flags & 4)) {
            return score;
        }
    }
    return D_auto_80074908;
zero:
    return D_auto_8007490C;
other:
    return D_auto_80074910;
}
