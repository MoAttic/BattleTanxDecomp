#include "game/sys_80076000.h"
#include "span_1000/code_800e9538.h"
#include "shared/bt_unit.h"

s32 aiSetMaxHealthThreshold(struct AiUnitContext *context) {
    CombatUnit *unit;
    f32 health;

    unit = context->unit;
    health = unit->maxHealth;
    if (health > 1000.0f) {
        health = 1000.0f;
    }
    ((CombatUnit *)context->unit)->threshold = (u16)(health * context->params[0]);
    return -1;
}
