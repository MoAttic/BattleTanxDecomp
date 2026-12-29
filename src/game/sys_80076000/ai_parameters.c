#include "include_asm.h"

#include "game/sys_80076000.h"
#include "span_1000/code_800e9538.h"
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

f32 aiStoreFloatGet(CombatUnit *store, u8 index)
{
    return store->aiParams[index];
}

void aiSetParameter(void *store, u32 key, f32 value) {
    CombatUnit *parameters = store;

    parameters->aiParams[(u8)key] = value;
}
