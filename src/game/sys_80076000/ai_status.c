#include <ultra64.h>
#include "game/sys_80076000.h"
#include "span_1000/code_800e9538.h"
#include "shared/bt_unit.h"

s32 aiSetStatusTicks(struct AiUnitContext *context) {
    CombatUnit *unit;

    unit = context->unit;
    unit->status = (u16)(context->params[0] * 1800.0f);
    return -1;
}

s32 aiSetStatusTicksByScore(struct AiUnitContext *context) {
    CombatUnit *unit;

    f32 low = context->params[0];
    f32 range = context->params[1] - low;
    f32 factor = low + range * (1.0f - aiEvaluateScore(context, 0x1000));

    unit = context->unit;
    unit->status = (u16)(factor * 1800.0f);
    return -1;
}
