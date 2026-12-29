#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/ai_objective.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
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
/**
 * Give a computer unit a special weapon or a shield by chance. The chance is a parameter or comes from the stage.
 * @param context the AI context of the unit
 * @param action the special weapon to give, 8 for a shield
 */
void aiOpSpawnModeEffect(struct AiUnitContext *context, s32 action) {
    f32 chance;
    s32 level;

    if (gameModeGet() < 2) {
        switch (context->paramCount) {
        case 0:
            switch ((u32)action) {
            case 8:
                level = gameGetCurrentState()->color[0];
                break;
            case 3:
                level = gameGetCurrentState()->color[1];
                break;
            case 2:
                level = gameGetCurrentState()->color[2];
                break;
            default:
                level = 0;
                break;
            }
            chance = level / D_800746E0;
            break;
        case 1:
            chance = context->params[0];
            break;
        default:
            chance = 0.0f;
            break;
        }
        if (randomFloatScaled(D_auto_800746E4) < chance) {
            switch (action) {
            default:
                context->unit->ammo[action] += 4;
                context->unit->specialWeapon.kind = action;
                break;
            case 8:
                if (context->unit->shield == 0) {
                    context->unit->shield = effectSpawnKind17(context->unit->position[0], context->unit->position[2], context->unit->player, 100, context->unit->effect);
                    if (context->unit->shield) {
                        context->unit->shieldSerial = ((EffectHeader *)context->unit->shield)->serial;
                    }
                }
                break;
            }
        }
    }
}
#include "game/sys_80076000.h"

s32 aiOpUnitCall99D90(struct AiUnitContext *arg0) {
    unitAwardKillPoints(arg0->unit, 0);
    return -1;
}

#include "game/sys_80076000.h"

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
    UnitAi *ai = (UnitAi *)context->selection;

    ai->selectionActive = 1;
    return -1;
}

s32 aiOpClearSelectionFlag(struct AiUnitContext *context) {
    UnitAi *ai = (UnitAi *)context->selection;

    ai->selectionActive = 0;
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
