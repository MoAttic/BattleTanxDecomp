#include "include_asm.h"

#include "game/sys_80076000.h"
#include "shared/bt_unit.h"
void aiSetUnitParameter(struct AiUnitContext *context, u32 key, f32 value)
{
    if (key & 0x1000) {
        aiSetParameter(context->unit, key, value);
    }
}

f32 *aiUnitParameterAddress(struct AiUnitContext *context, s32 parameter)
{
    if (parameter & 0x1000) {
        return aiParameterAddress(context->unit, parameter);
    }
    return 0;
}

#include <ultra64.h>
#include "shared/bt_records.h"
#include "shared/bt_externs.h"

/**
 * One number of a unit's AI parameters.
 * @param store the unit
 * @param key the parameter, its low byte counts
 * @return the number
 */
f32 aiStoreFloatGet(CombatUnit *store, s32 key)
{
    return store->aiParams[(u8)key];
}

void aiSetParameter(void *store, u32 key, f32 value) {
    CombatUnit *parameters = store;

    parameters->aiParams[(u8)key] = value;
}
