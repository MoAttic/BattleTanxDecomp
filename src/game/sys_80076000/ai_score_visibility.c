#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "span_1000/code_800e9538.h"
#include "game/ai_commands.h"
#include "shared/bt_span_1000_code_800a6864.h"
#include "include_asm.h"
#include "game/mapped_data.h"

#include "game/sys_80076000.h"
#include "span_1000/code_800e9538.h"
f32 aiScoreInvertEval2001(struct AiUnitContext *context)
{
    return 1.0f - aiEvaluateScore(context, 0x2001);
}

INCLUDE_RODATA("span_1000", D_800747C4);
INCLUDE_RODATA("span_1000", D_800747C8);
INCLUDE_RODATA("span_1000", D_800747D0);
INCLUDE_RODATA("span_1000", D_800747D4);
INCLUDE_RODATA("span_1000", D_800747D8);
INCLUDE_RODATA("span_1000", D_800747E0);
INCLUDE_RODATA("span_1000", D_800747E8);
INCLUDE_RODATA("span_1000", D_800747F4);
INCLUDE_RODATA("span_1000", D_800747FC);
INCLUDE_RODATA("span_1000", D_80074808);
INCLUDE_RODATA("span_1000", D_8007480C);
INCLUDE_RODATA("span_1000", D_80074810);
INCLUDE_RODATA("span_1000", D_80074814);
#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_8007a470.h"
#include <ultra64.h>

void aiRangeFractionAtTick(DmaRegion *arg0) {
    rangeFraction(arg0->flags + 0x198, gameGetTick());
}

#include "game/mapped_data.h"
#include "shared/bt_player.h"
#include "span_1000/code_80097038.h"

static inline f32 visibleScore(AiUnitContext *context, const f32 *weight) {
    PlayerRecord *player;
    u16 index = context->playerId;
    CombatUnit *unit;
    u16 i;
    f32 score = 0.0f;

    if (index >= playerGetCount()) {
        return score;
    }
    player = playerGetRecord(index);
    for (i = 0; i < 5; i++) {
        unit = unitGetRecord(player->unitIds[i]);
        if (unit->visible && unit->carriedBoxes != NULL) {
            score = *weight;
            break;
        }
    }
    return score;
}

f32 aiScoreVisibleA(AiUnitContext *context) {
    return visibleScore(context, &D_800747C4);
}

f32 aiScoreVisibleBInverse(AiUnitContext *context) {
    f32 score = visibleScore(context, &D_800747C8);
    f32 result = 0.0f;

    if (!(score > 0.0f)) {
        result = D_auto_800747CC;
    }
    return result;
}

f32 aiScoreEnemyUnitsNearby(void *arg0) {
    f32 var_f20;
    void *temp_v1;
    void *var_a0;

    var_f20 = 0.0f;
    var_a0 = value802DF350Get();
    if (var_a0 != NULL) {
        do {
            temp_v1 = (*(void **)((u8 *)(var_a0) + 0x28));
            if ((temp_v1 != NULL) && ((*(s32 *)((u8 *)(temp_v1) + 8)) == 0) && ((*(u8 *)((u8 *)((*(void **)((u8 *)(temp_v1) + 0xC))) + 4)) != (*(u16 *)((u8 *)(arg0) + 0x1A)))) {
                var_f20 += D_800747D0;
            }
            var_a0 = (*(void **)((u8 *)(var_a0) + 0x30));
        } while (var_a0 != NULL);
    }
    return var_f20;
}
f32 aiScorePointNodeCount(void *arg0) {
    PlayerRecord *temp_v0;
    f32 var_f20;
    s32 temp_v0_2;
    u16 temp_s0;
    void *var_v0;

    temp_s0 = (*(u16 *)((u8 *)((*(void **)((u8 *)(arg0) + 4))) + 0x1A8));
    var_f20 = 0.0f;
    if ((s32) temp_s0 < playerGetCount()) {
        temp_v0 = playerGetRecord(temp_s0);
        if (temp_v0->pointCount != 0) {
            temp_v0_2 = temp_v0->pointId;
            if (temp_v0_2 != 0) {
                var_v0 = (*(void **)((u8 *)(temp_v0_2) + 0x10));
                if (var_v0 != NULL) {
                    do {
                        var_v0 = (*(void **)((u8 *)(var_v0) + 0x2C));
                        var_f20 += D_800747D4;
                    } while (var_v0 != NULL);
                }
            }
        }
    }
    return var_f20;
}
f32 aiScorePointNodeCountInverse(void *arg0) {
    PlayerRecord *player;
    f32 score;
    f32 total;
    s32 point;
    u16 index;
    void *node;

    index = (*(u16 *)((u8 *)((*(void **)((u8 *)(arg0) + 4))) + 0x1A8));
    score = 0.0f;
    if ((s32) index < playerGetCount()) {
        player = playerGetRecord(index);
        if (player->pointCount != 0) {
            point = player->pointId;
            if (point != 0) {
                node = (*(void **)((u8 *)(point) + 0x10));
                if (node != NULL) {
                    do {
                        node = (*(void **)((u8 *)(node) + 0x2C));
                        score += D_800747D8;
                    } while (node != NULL);
                }
            }
        }
        total = score;
    } else {
        total = score;
    }
    return D_auto_800747DC - total;
}
f32 aiScorePointKindA(void *arg0) {
    PlayerRecord *temp_v0;
    s32 temp_v1;
    u16 temp_a0;

    temp_a0 = (*(u16 *)((u8 *)((*(void **)((u8 *)(arg0) + 4))) + 0x1A8));
    if ((temp_a0 != 0xFF) && (temp_v0 = playerGetRecord(temp_a0), (temp_v0->pointCount != 0))) {
        temp_v1 = (*(s32 *)((u8 *)(temp_v0->pointId) + 0x18));
        switch (temp_v1) {
        case 0:
            return D_800747E0;
        case 1:
            return D_auto_800747E4;
        }
    }
    return 0.0f;
}
f32 aiScorePointKindAInverse(void *arg0) {
    PlayerRecord *temp_v0;
    f32 var_f2;
    s32 temp_v1;
    u16 temp_a0;

    temp_a0 = (*(u16 *)((u8 *)((*(void **)((u8 *)(arg0) + 4))) + 0x1A8));
    if ((temp_a0 != 0xFF) && (temp_v0 = playerGetRecord(temp_a0), (temp_v0->pointCount != 0))) {
        temp_v1 = (*(s32 *)((u8 *)(temp_v0->pointId) + 0x18));
        switch (temp_v1) {
        case 0:
            var_f2 = D_800747E8;
            break;
        case 1:
            var_f2 = D_auto_800747EC;
            break;
        default:
            var_f2 = 0.0f;
            break;
        }
    } else {
        var_f2 = 0.0f;
    }
    return D_auto_800747F0 - var_f2;
}
f32 aiScorePointKindB(void *arg0) {
    PlayerRecord *temp_v0;
    s32 temp_v1;
    u16 temp_a0;

    temp_a0 = (*(u16 *)((u8 *)((*(void **)((u8 *)(arg0) + 4))) + 0x1A8));
    if ((temp_a0 != 0xFF) && (temp_v0 = playerGetRecord(temp_a0), (temp_v0->pointCount != 0))) {
        temp_v1 = (*(s32 *)((u8 *)(temp_v0->pointId) + 0x18));
        switch (temp_v1) {
        case 0:
            return D_800747F4;
        case 1:
            return D_auto_800747F8;
        }
    }
    return 0.0f;
}
f32 aiScorePointKindBInverse(void *arg0) {
    PlayerRecord *temp_v0;
    f32 var_f2;
    s32 temp_v1;
    u16 temp_a0;

    temp_a0 = (*(u16 *)((u8 *)((*(void **)((u8 *)(arg0) + 4))) + 0x1A8));
    if ((temp_a0 != 0xFF) && (temp_v0 = playerGetRecord(temp_a0), (temp_v0->pointCount != 0))) {
        temp_v1 = (*(s32 *)((u8 *)(temp_v0->pointId) + 0x18));
        switch (temp_v1) {
        case 0:
            var_f2 = D_800747FC;
            break;
        case 1:
            var_f2 = D_auto_80074800;
            break;
        default:
            var_f2 = 0.0f;
            break;
        }
    } else {
        var_f2 = 0.0f;
    }
    return D_auto_80074804 - var_f2;
}
#include "game/ai_commands.h"

f32 aiScoreUnitKindNot2(AiUnitContext *context) {
    return context->unit->kind != 2 ? D_80074808 : 0.0f;
}
f32 aiScoreUnitFlag4(AiUnitContext *context) {
    f32 score = D_8007480C;

    if (!(context->unit->flags & 4)) {
        score = 0.0f;
    }
    return score;
}
f32 aiRailProgress(AiUnitContext *context) {
    f32 progress;

    if (!context->player->facesRailEnd) {
        progress = context->unit->railPos / context->unit->railLength;
    } else {
        progress = D_80074810 - context->unit->railPos / context->unit->railLength;
    }
    return progress;
}
#include "shared/bt_ai_team.h"

f32 aiScoreRailProgress(AiUnitContext *context) {
    f32 progress;

    if (context->player->facesRailEnd) {
        progress = D_80074814 - context->unit->railPos / context->unit->railLength;
    } else {
        progress = context->unit->railPos / context->unit->railLength;
    }
    return D_auto_80074818 - progress;
}
