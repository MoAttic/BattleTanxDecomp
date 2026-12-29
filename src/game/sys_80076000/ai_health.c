#include "game/sys_80076000.h"
#include "span_1000/code_800e9538.h"
#include "shared/bt_unit.h"
#include "game/ai_commands.h"

s32 aiSetHealthThreshold(struct AiUnitContext *context) {
    CombatUnit *unit;

    f32 low = context->params[0];
    f32 range = context->params[1] - low;
    f32 factor = low + range * (1.0f - aiEvaluateScore(context, 0x1000));

    unit = context->unit;
    if (unit->health > 1000.0f) {
        unit->threshold = 1000;
    } else {
        ((CombatUnit *)context->unit)->threshold = (u16)(unit->health * factor);
    }
    return -1;
}
