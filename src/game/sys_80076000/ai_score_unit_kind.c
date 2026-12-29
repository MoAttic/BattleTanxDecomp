#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "span_1000/code_800e9538.h"
#include "game/ai_commands.h"
#include "span_1000/code_800e21e4.h"
#include "include_asm.h"
#include "game/mapped_data.h"

#include "game/sys_80076000.h"
#include "shared/bt_unit.h"
f32 aiScoreUnitKindIs1(struct AiUnitContext *context) {
    CombatUnit *unit = context->unit;
    if (unit->kind == 1) return 1.0f;
    return 0.0f;
}

INCLUDE_RODATA("span_1000", D_80074864);
INCLUDE_RODATA("span_1000", D_8007486C);
INCLUDE_RODATA("span_1000", D_80074870);
INCLUDE_RODATA("span_1000", D_80074878);
/**
 * Score a unit by its path distance in the current unit state.
 *
 * @behavior For the move states 6 and 7 measure the approximate distance to the target point and return the path
 * score, for state 5 return the score constant when the unit leader belongs to a team and for other states return 0.
 */
f32 aiScoreUnitPathDistance(struct AiUnitContext *context) {
    struct {
        f32 start[2];
        s32 path[128];
        f32 alternateStart[2];
        s32 alternatePath[128];
    } local;
    s32 *path;
    f32 *target;
    f32 *end;
    f32 *start;
    f32 distance;
    u32 status;
    f32 result;
    CombatUnit *unit;
    f32 *point;

    unit = context->unit;
    status = unit->selection.mode;
    switch (status) {
    case 6:
        local.start[1] = unit->position[0];
        target = &unit->selection.point.z;
        local.start[0] = ((CombatUnit *)context->unit)->position[2];
        distance = pointDistanceApprox(local.start, target);
        if (!(historyDistanceLimit() < distance)) {
            historyInitBuffer((struct InlineBuffer *)local.path);
            path = local.path;
            end = target;
            start = local.start;
checkPath:
            status = meshPathStepCell(path, end, start, 1, 0);
            result = D_80074864;
            if (status & 0xFFFF) {
                return result;
            }
        }
        return 0.0f;
    case 7:
        local.alternateStart[1] = unit->position[0];
        local.alternateStart[0] = ((CombatUnit *)context->unit)->position[2];
        point = &unit->selection.point.z;
        historyInitBuffer((struct InlineBuffer *)local.alternatePath);
        path = local.alternatePath;
        end = point;
        start = local.alternateStart;
        goto checkPath;
    case 5:
        result = 0.0f;
        if (((CombatUnit *)unit->selection.link)->team) {
            result = D_auto_80074868;
        }
        return result;
    default:
        return 0.0f;
    }
}
#include <ultra64.h>
#include "game/sys_80076000.h"

float aiScoreInvertContext9318(void *context) {
    return D_8007486C - aiScoreUnitPathDistance(context);
}

f32 aiScorePairingWeight(void *arg0) {
    u8 partner;

    partner = (*(u8 *)((u8 *)((*(void **)((u8 *)(arg0) + 8))) + 0x359));
    if (partner == 0xFF) {
        return D_auto_80074874;
    } else {
        return (*(f32 *)((u8 *)(unitFindPairing((*(s16 *)((u8 *)(arg0) + 0x18)), partner)) + 8)) * D_80074870;
    }
}
f32 aiScorePairingWeightInverse(void *arg0) {
    f32 var_f2;
    u8 temp_a1;

    temp_a1 = (*(u8 *)((u8 *)((*(void **)((u8 *)(arg0) + 8))) + 0x359));
    if (temp_a1 == 0xFF) {
        var_f2 = D_80074878;
    } else {
        var_f2 = (*(f32 *)((u8 *)(unitFindPairing((*(s16 *)((u8 *)(arg0) + 0x18)), temp_a1)) + 8)) * D_auto_8007487C;
    }
    return D_auto_80074880 - var_f2;
}
