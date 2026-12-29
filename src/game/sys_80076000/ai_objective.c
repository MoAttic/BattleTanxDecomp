#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/ai_objective.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800e9538.h"
#include "shared/bt_span_1000_code_800f29f0.h"
#include "game/ai_commands.h"
#include "shared/bt_span_1000_code_800e0b00.h"
#include "span_1000/code_800e21e4.h"
#include "include_asm.h"
#include "shared/bt_unit.h"

#include "shared/bt_span_1000_code_800e5328.h"


s32 aiSetObjective(struct AiUnitContext *context) {
    u16 index = (u32)context->params[0];

    if (index >= 5) {
        ((PlayerRecord *)context->player)->objectiveId = 0xFF;
    } else {
        ((PlayerRecord *)context->player)->objectiveId = index;
    }
    return -1;
}
#include "shared/bt_player.h"

s32 aiSetRailSpeed(struct AiUnitContext *context) {
    switch (context->paramCount) {
    case 0:
        ((PlayerRecord *)context->player)->railSpeed = ((PlayerRecord *)context->player)->railSpeedTuning;
        break;
    case 1:
        ((PlayerRecord *)context->player)->railSpeed = context->params[0] * D_800746D8;
        break;
    }
    return -1;
}

s32 aiOpCopyFlag(struct AiUnitContext *context) {
    u8 *owner = context->player;

    owner[0x1A4] = owner[0x1A5];
    return -1;
}

s32 aiOpCopyFlagInverted(struct AiUnitContext *context) {
    u8 *owner = context->player;

    owner[0x1A4] = !owner[0x1A5];
    return -1;
}
s32 aiOpSetTimerRange(struct AiUnitContext *context) {
    s32 start = (s32)context->params[0];
    s32 range = (s32)context->params[1] - start;
    s32 first = start + gameGetTick();
    f32 offset = (f32)range * randomFloatScaled(D_800746DC);

    ((PlayerRecord *)context->player)->timerRange[0] = first;
    ((PlayerRecord *)context->player)->timerRange[1] = first + gameSecondsToTicks(offset);
    return -1;
}
#ifdef NON_MATCHING
s32 aiOpSpawnModeEffect(struct AiUnitContext *context, s32 action) {
    f32 var_f20;
    s32 temp_v1;
    s32 var_v0;
    u8 var_v0_2;
    void *temp_a0;
    void *temp_v0;
    void *temp_v1_2;
    void *temp_v1_3;

    var_v0 = gameModeGet() < 2;
    if (var_v0 != 0) {
        temp_v1 = context->paramCount;
        switch (temp_v1) {
        case 0:
            if (action != 3) {
                if ((u32) action < 4U) {
                    var_v0_2 = 0;
                    if (action != 2) {

                    } else {
                        var_v0_2 = (*(u8 *)((u8 *)(gameGetCurrentState()) + 0x216));
                    }
                } else {
                    var_v0_2 = 0;
                    if (action == 8) {
                        var_v0_2 = (*(u8 *)((u8 *)(gameGetCurrentState()) + 0x214));
                    }
                }
            } else {
                var_v0_2 = (*(u8 *)((u8 *)(gameGetCurrentState()) + 0x215));
            }
            var_f20 = (f32) var_v0_2 / D_800746E0;
            break;
        case 1:
            var_f20 = context->params[0];
            break;
        default:
            var_f20 = 0.0f;
            break;
        }
        var_v0 = 8;
        if (randomFloatScaled(D_auto_800746E4) < var_f20) {
            if (action != 8) {
                temp_v1_2 = (void *)context->unit + (action * 2);
                (*(u16 *)((u8 *)(temp_v1_2) + 0x480)) = (u16) ((*(u16 *)((u8 *)(temp_v1_2) + 0x480)) + 4);
                temp_v0 = context->unit;
                (*(s32 *)((u8 *)(temp_v0) + 0x474)) = action;
                return (s32) temp_v0;
            }
            temp_v1_3 = context->unit;
            var_v0 = (*(s32 *)((u8 *)(temp_v1_3) + 0x4FC));
            if (var_v0 == 0) {
                (*(s32 *)((u8 *)(context->unit) + 0x4FC)) = effectSpawnKind17((s32) (*(f32 *)((u8 *)(temp_v1_3) + 0x24)), (s32) (*(f32 *)((u8 *)(temp_v1_3) + 0x2C)), (*(u8 *)((u8 *)(temp_v1_3) + 4)), 0x64, (*(s32 *)((u8 *)(temp_v1_3) + 0x504)));
                temp_a0 = context->unit;
                var_v0 = (*(s32 *)((u8 *)(temp_a0) + 0x4FC));
                if (var_v0 != 0) {
                    var_v0 = (*(s32 *)((u8 *)(var_v0) + 4));
                    (*(s32 *)((u8 *)(temp_a0) + 0x500)) = var_v0;
                }
            }

            return var_v0;
        }

        return var_v0;
    }
    return var_v0;
}
#else
INCLUDE_ASM("span_1000", aiOpSpawnModeEffect);
#endif
#include "game/sys_80076000.h"
#include "span_1000/code_800e9538.h"

s32 aiOpUnitCall99D90(struct AiUnitContext *arg0) {
    unitAwardKillPoints(arg0->unit, 0);
    return -1;
}

#include "game/sys_80076000.h"
#include "span_1000/code_800e9538.h"

s32 aiOpSetMode8(struct AiUnitContext *arg0) {
    aiOpSpawnModeEffect(arg0, 8);
    return -1;
}

s32 aiOpSetMode3(struct AiUnitContext *arg0) {
    aiOpSpawnModeEffect(arg0, 3);
    return -1;
}

s32 aiOpSetMode2(struct AiUnitContext *arg0) {
    aiOpSpawnModeEffect(arg0, 2);
    return -1;
}


s32 aiOpSetSelectionFlag(struct AiUnitContext *context) {
    u8 *state = context->selection;

    state[0x2BA] = 1;
    return -1;
}

s32 aiOpClearSelectionFlag(struct AiUnitContext *context) {
    u8 *state = context->selection;

    state[0x2BA] = 0;
    return -1;
}
s32 aiOpClearUnitChildValue18(struct AiUnitContext *arg0) {
    void *temp_v0;

    temp_v0 = (*(void **)((u8 *)(arg0->unit) + 0x4FC));
    if (temp_v0 != NULL) {
        (*(s32 *)((u8 *)(temp_v0) + 0x18)) = 0;
    }
    return -1;
}
#include "game/sys_80076000.h"
#include "span_1000/code_800e9538.h"
#include "shared/bt_unit.h"
#include "shared/bt_span_1000_code_8007a470.h"

s32 aiOpRunUnitRoutine4494(struct AiUnitContext *arg0) {
    unitAwardKill(arg0->unit);
    return -1;
}

s32 aiOpSetDeadline(struct AiUnitContext *context) {
    f32 amount = context->params[0];
    s32 now = gameGetTick();
    s32 delay = (amount * D_800746E8) / D_800746EC;
    CombatUnit *unit = context->unit;
    unit->deadline = now + delay;
    return -1;
}

s32 aiClearDeadline(struct AiUnitContext *context) {
    CombatUnit *unit = context->unit;
    unit->deadline = 0;
    return -1;
}

#include "game/sys_80076000.h"
#include "shared/bt_unit.h"
s32 aiSetThresholdBelowHealth(struct AiUnitContext *context) {
    CombatUnit *unit = context->unit;
    unit->threshold = unit->health - 1;
    return -1;
}

s32 aiSetThresholdHalfHealth(struct AiUnitContext *context) {
    CombatUnit *unit = context->unit;
    unit->threshold = unit->health / 2;
    return -1;
}
