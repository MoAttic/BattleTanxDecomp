#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "span_1000/code_800e9538.h"
#include "game/ai_commands.h"
#include "include_asm.h"
#include "game/mapped_data.h"

#include <ultra64.h>
#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_8007a470.h"
#include "shared/bt_unit.h"
f32 aiScoreElapsedSince(s32 startTime)
{
    s32 elapsed = gameGetTick() - startTime;
    if (elapsed >= 9000) {
        return D_80074890;
    }
    return (f32)elapsed / D_8007488C;
}

f32 aiScoreUnitElapsed(struct AiUnitContext *context) {
    CombatUnit *unit = context->unit;
    s32 start = unit->startTick;
    s32 elapsed = gameGetTick() - start;
    if (elapsed >= 9000) return D_80074898;
    return (f32)elapsed / D_80074894;
}

f32 aiScoreElapsedTicks(struct AiUnitContext *context) {
    CombatUnit *unit = context->unit;
    s32 start = unit->obstacleTick;
    s32 elapsed = gameGetTick() - start;

    if (elapsed >= 9000) {
        return D_auto_800748A0;
    }
    return (f32)elapsed / D_8007489C;
}
f32 aiScoreDeadline(struct AiUnitContext *context) {
    CombatUnit *unit = context->unit;
    s32 deadline = unit->deadline;

    if (!deadline) {
        return 0.0f;
    } else {
        s32 now = gameGetTick();
        f32 score = D_800748A4;

        if (now >= deadline) {
            score = D_auto_800748A8;
        }
        return score;
    }
}
f32 aiEvaluateScore(struct AiUnitContext *context, s32 key) {
    CombatUnit *unit;
    PlayerRecord *player;
    AiScoreFunction score;

    if (key & 0x1000) {
        if (key & 0x100) {
            score = D_auto_80135980[key & 0xFF];
        } else {
            unit = context->unit;
            return unit->aiParams[key & 0xFF];
        }
    } else if (key & 0x2000) {
        if (key & 0x100) {
            score = D_auto_80135920[key & 0xFF];
        } else {
            player = context->player;
            return (&player->aggressiveness)[key & 0xFF];
        }
    } else if (key & 0x8000) {
        score = D_801358C0[key & 0xFF];
    } else {
        return 0.0f;
    }
    return score(context);
}
