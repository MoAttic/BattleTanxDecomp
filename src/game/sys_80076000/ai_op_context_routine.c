#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "shared/bt_span_1000_code_800f29f0.h"
#include "game/ai_commands.h"
#include "shared/bt_span_1000_code_800e0b00.h"
#include "span_1000/code_800e21e4.h"
#include "include_asm.h"
#include "shared/bt_unit.h"

#include "shared/bt_span_1000_code_800e5328.h"
#include <ultra64.h>
#include "shared/bt_span_1000_code_800e0b00.h"










/* Tests whether two points remain within the object's scaled distance threshold. */



/* extern */

s32 unitIsNearRail(CombatUnit *unit, s32 arg1) {
    f32 sp10[4];
    f32 temp_f20;
    f32 temp_f4;
    f32 arg0_2;
    f32 temp_f6;
    s32 var_v0;
    float temp_2;

    temp_f4 = unit->railZ;
    sp10[1] = temp_f4;
    temp_f6 = unit->railX;
    sp10[0] = temp_f6;
    sp10[3] = temp_f4 + (unit->railDirZ * unit->railLength);
    sp10[2] = temp_f6 + ((arg0_2 = unit->railDirX) * unit->railLength);
    temp_f20 = unitDistanceToPoint(arg1, &sp10[0]);
    temp_2 = temp_f20 + unitDistanceToPoint(arg1, &sp10[2]);
    var_v0 = 1;
    if (!(temp_2 < (unit->railLength * 1.2f))) {
        var_v0 = 0;
    }
    return var_v0;
}

INCLUDE_RODATA("span_1000", D_800746C8);
INCLUDE_RODATA("span_1000", D_800746D8);
INCLUDE_RODATA("span_1000", D_800746DC);
INCLUDE_RODATA("span_1000", D_800746E0);
INCLUDE_RODATA("span_1000", D_800746E8);
INCLUDE_DATA("span_1000", D_800746EC);
#ifdef NON_MATCHING
/**
 * Whether a unit stands about on the rail segment another unit follows.
 * @param rail the unit that follows the rail
 * @param unit the unit to test
 * @return 1 when it stands on the segment
 */
static inline s32 unitStandsOnRail(CombatUnit *rail, CombatUnit *unit) {
    f32 start[2];
    f32 end[2];

    start[1] = rail->railZ;
    start[0] = rail->railX;
    end[1] = start[1] + rail->railDirZ * rail->railLength;
    end[0] = start[0] + rail->railDirX * rail->railLength;
    if (unitDistanceToPoint(unit, start) + unitDistanceToPoint(unit, end) < rail->railLength * D_auto_800746D0) {
        return 1;
    }
    return 0;
}

s32 aiScoreRuleAgainstPairing(void *arg0) {
    AiUnitContext *context = arg0;
    u16 nearest = context->unit->nearestMember;
    s16 *ids = context->team->allies.unitIds;
    u16 count = context->team->allies.unitCount;
    u16 best, current;
    s16 id;
    CombatUnit *unit, *target;
    UnitPairing *pair;
    f32 distance;
    s32 found, onRail, i;

    if (nearest != 0xFF && ((UnitPairing *)unitFindPairing(context->unitId, nearest))->value < D_800746C8) {
        context->player->linkedId = nearest;
        return -1;
    }
    best = 0xFF;
    distance = D_auto_800746CC;
    current = 0xFF;
    target = NULL;
    if (context->unit->secondary.mode == 1) {
        target = context->unit->secondary.unit;
    }
    found = 0;
    for (i = 0; (u16)i < count; i++) {
        id = ids[(u16)i];
        nearest = ids[(u16)i];
        pair = unitFindPairing(context->unitId, id);
        if (pair->flags[0] && pair->value < distance) {
            unit = unitGetRecord(id);
            onRail = unitStandsOnRail(context->unit, unit);
            if (unit == target) {
                current = 0xFF;
                if (onRail) {
                    current = nearest;
                }
            } else if (onRail) {
                found = 1;
                best = nearest;
                distance = pair->value;
            }
        }
    }
    if (found) {
        context->player->linkedId = best;
    } else {
        context->player->linkedId = current;
    }
    return -1;
}
#else
INCLUDE_ASM("span_1000", aiScoreRuleAgainstPairing);
#endif
#include "shared/bt_span_1000_code_800e5328.h"
#include "game/sys_80076000.h"

s32 aiOpDoNothing6FA0(void) {
    return -1;
}

s32 aiOpDoNothing6FA8(void) {
    return -1;
}

s32 aiOpClearParameter1003(struct AiUnitContext *arg0) {
    aiSetParameter(arg0->unit, 0x1003, 0);
    return -1;
}

#include "game/sys_80076000.h"

s32 aiOpRunContextRoutine(struct AiUnitContext *context) {
    aiScorePlayerOptions(context);
    return -1;
}
