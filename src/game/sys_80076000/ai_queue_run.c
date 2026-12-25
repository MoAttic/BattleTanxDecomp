#include "game/navigation_calls.h"
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800e9538.h"
#include "include_asm.h"

INCLUDE_DATA("span_1000", D_800EABA8);

#include "shared/bt_unit.h"
#include "shared/bt_ai_team.h"
#include "shared/bt_span_1000_code_800e0b00.h"
#include "game/sys_80076000.h"

f32 aiScoreNearOrigin(AiScoreContext *context) {
    f32 pos[2];
    f32 t;
    f32 r;
    s32 k;

    if (unitIsState1(context->unit) != 0) {
        return 0.0f;
    }
    k = context->unit->state;
    pos[1] = context->unit->position[0];
    r = 0.0f;
    pos[0] = context->unit->position[2];
    if ((u32)(k - 8) < 2U) {
        r = 0.5f;
    }
    t = 0.5f - (vectorLengthApprox(pos) / 16000.0f);
    if (t > 0.0f) {
        r += t;
    }
    return r;
}

INCLUDE_RODATA("span_1000", D_800749A0);
INCLUDE_DATA("span_1000", D_800749A4);
INCLUDE_RODATA("span_1000", D_800749A8);
INCLUDE_DATA("span_1000", D_800749AC);
#ifdef NON_MATCHING
#include "game/ai_commands.h"

typedef struct AiPlay {
    s32 action;
    f32 (*evaluate)(AiScoreContext *);
} AiPlay;

typedef struct AiCandidate {
    u16 id;
    CombatUnit *unit;
    s32 action;
} AiCandidate;

void aiQueueRunUntil(AiUnitContext *, u32);
void callbackStackPush(Unknown800E26DCPart1 *, s32);

void aiScorePlayerOptions(struct ResetState *context) {
    PlayerRecord *player = context->owner;
    AiCandidate candidates[5], *best;
    AiScoreContext score;
    AiUnitContext member;
    CombatUnit *unit;
    AiPlay *play;
    f32 highest, value;
    s32 i, remaining = 0;

    if (!player->active) return;
    score.playerId = context->unk1A;
    score.player = player;
    score.target = &D_8033A980[player->team];
    for (i = 0; i < 5; i++) {
        unit = unitGetRecord(player->unitIds[i]);
        candidates[i].unit = NULL;
        if (unit->visible && unit->value357 != 0x42 && unit->state != 8) {
            candidates[i].id = player->unitIds[i];
            candidates[i].unit = unit;
            candidates[i].action = unit->callbackQueue ? unit->firstAction : 0;
            remaining++;
        }
    }
    play = D_auto_80135CF8[player->value14C];
    while (remaining) {
        score.slotPlay = play->action;
        best = NULL;
        highest = 0.0f;
        for (i = 0; i < 5; i++) {
            unit = candidates[i].unit;
            if (!unit) continue;
            score.unitId = candidates[i].id;
            score.unit = unit;
            score.memberPlay = unit->callbackQueue ? unit->firstAction : 0;
            if (!play->evaluate) {
                best = &candidates[i];
                break;
            }
            if (unit->value357 == 0x42) continue;
            value = play->evaluate(&score);
            if (value > highest) {
                highest = value;
                best = &candidates[i];
                if (highest >= D_8007495C) break;
            }
        }
        if (best) {
            if (best->action != play->action) {
                unit = unitGetRecord((s16)best->id);
                member.mode = 2;
                member.unitId = (u8)best->id;
                member.unit = unit;
                member.playerId = unit->player;
                member.player = playerGetRecord(unit->player);
                member.teamId = member.player->team;
                member.team = &D_8033A980[member.teamId];
                member.selection = &unit->state;
                member.queue = &unit->callbackQueue;
                member.value40 = member.value44 = 0;
                aiQueueRunUntil(&member, 0);
                callbackStackPush((Unknown800E26DCPart1 *)member.queue, play->action);
            }
            best->unit = NULL;
            remaining--;
        }
        if (play[1].action) play++;
    }
}
#else
INCLUDE_ASM("span_1000", aiScorePlayerOptions);
#endif
INCLUDE_ASM("span_1000", func_800EA1AC);
#include "game/ai_commands.h"
/* slotClear -- clears the word the argument points at.
 *
 * The whole function is the store, which rides the return's delay slot. Nothing says the target
 * is a struct rather than a bare word, so it is written as the word it is.
 */

void slotClear(int *slot) {
    *slot = 0;
}

#include "game/ai_commands.h"

void callbackStackPush(Unknown800E26DCPart1 *stack, s32 play) {
    u32 count = stack->value00;
    struct CallbackDescriptor *descriptor = D_80137888[play];

    stack->value08[count].value00 = play;
    stack->value08[count].value04 = descriptor->payload;
    stack->value00 = count + 1;
}
#include "game/sys_80076000.h"
#include "shared/bt_callback_queue.h"
#include "game/ai_commands.h"
#include <ultra64.h>
#include "game/ai_commands.h"

void counterDecrement(s32 *arg0) {
    *arg0 -= 1;
}

/* Pops pending callbacks from the object's queue at its shared +16 field. */
void aiQueueRunUntil(AiUnitContext *arg0, u32 arg1) {
    s32 (*temp_v0)(void *);
    u32 *arg0_2;
    u32 *temp_v0_2;
    if (arg1 < *arg0->queue) {
        temp_v0_2 = arg0->queue;
        do {
            temp_v0 = D_80137888[((struct CallbackQueueSlot *)((u32)temp_v0_2 - (-(*temp_v0_2 * sizeof(struct CallbackQueueSlot)))))->kind]->callback;
            if (temp_v0 != 0) {
                temp_v0(arg0);
            }
            arg0_2 = arg0->queue;
            *arg0_2 -= 1;
        } while (arg1 < *(temp_v0_2 = arg0->queue));
    }
}

const f32 D_8007495C = 1.0f;

s32 aiChooseAction(AiUnitContext *context) {
    S *settings = gameGetCurrentState();
    s32 temp;

    switch (context->mode) {
    case 1:
        if (context->player->isAi) {
            switch (settings->unk0) {
            case 0:
            case 1:
            case 3:
            case 6:
                return 15;
            case 2:
                return 25;
            case 4:
            case 5:
            case 7:
            case 9:
                return 2;
            default:
                return 12;
            }
        }
        return settings->unk0 == 2 ? 26 : 10;
    case 2:
        switch (context->unit->value357) {
        case 66:
        case 70:
            return 3;
        case 65:
        case 67:
        case 69:
            return 5;
        }
        if (context->unit->flags & 4) {
            return 1;
        }
        temp = unitIsState1(context->unit);
        if (temp) {
            return 11;
        }
        return 5;
    default:
        return 12;
    }
}

void aiPushAction(AiUnitContext *context) {
    struct ActionQueue {
        u32 count;
        u32 reserved;
        struct CallbackQueueSlot slots[7];
    };
    struct CallbackDescriptor *action = D_80137888[aiChooseAction(context)];
    struct ActionQueue *queue = (struct ActionQueue *)context->queue;
    u32 kind = action->nextKind;
    struct CallbackDescriptor *next = D_80137888[kind];
    u32 count = queue->count;
    s32 result;
    s32 (*enter)(void *);

    queue->slots[count].kind = kind;
    queue->slots[count].payload = next->payload;
    queue->count = count + 1;
    enter = action->enter;
    if (enter) {
        result = enter(context);
        if (result != -1) {
            struct ActionQueue *current = (struct ActionQueue *)context->queue;
            current->slots[current->count].payload = result;
        }
    }
}
#ifdef NON_MATCHING
void aiRunQueuedActions(void *data) {
    AiUnitContext *context = data;
    struct CallbackQueueSlot *slots = (struct CallbackQueueSlot *)context->queue;
    struct CallbackQueueSlot *slot;
    struct CallbackDescriptor *table, *state;
    u32 count = (u16)*context->queue;
    u32 i, next;
    s32 result;

    if (!count || !slots[count].kind) {
        aiPushAction(context);
    }
    count = (u16)(*context->queue - 1);
    for (i = 0; i < count; i++) {
        slots = (struct CallbackQueueSlot *)context->queue;
        slot = &slots[i + 1];
        state = &D_80137888[slot->kind][slot->payload];
        if (!state->callback) continue;
        result = state->callback(context);
        if (result == -1 || result == slot->payload) continue;
        while (*context->queue > i + 1) {
            slots = (struct CallbackQueueSlot *)context->queue;
            table = D_80137888[slots[*context->queue].kind];
            if (table->callback) table->callback(context);
            (*context->queue)--;
        }
        slot->payload = result;
        break;
    }
    slots = (struct CallbackQueueSlot *)context->queue;
    slot = &slots[i + 1];
    table = D_80137888[slot->kind];
    if (slot->payload == (u32)-2) {
        if (table->callback) table->callback(context);
        (*context->queue)--;
        slots = (struct CallbackQueueSlot *)context->queue;
        slot = &slots[i];
        next = D_80137888[slot->kind][slot->payload].payload;
        if (next != (u32)-1) slot->payload = next;
        return;
    }
    state = &table[slot->payload];
    result = state->enter ? state->enter(context) : -1;
    if (result != -1 && result != slot->payload) {
        slot->payload = result;
        return;
    }
    if (state->nextKind) {
        slots = (struct CallbackQueueSlot *)context->queue;
        slot = &slots[++*context->queue];
        slot->kind = state->nextKind;
        table = D_80137888[slot->kind];
        slot->payload = table->payload;
        if (table->enter) {
            result = table->enter(context);
            if (result != -1) {
                slots = (struct CallbackQueueSlot *)context->queue;
                slots[*context->queue + 1].payload = result;
            }
        }
    } else if (result == -1 && state->payload != (u32)-1) {
        slot->payload = state->payload;
    }
}
#else
INCLUDE_ASM("span_1000", aiRunQueuedActions);
#endif
void aiRunOpWithTargetMode2(s32 arg0, void *arg1, u16 arg2, s32 arg3) {
    struct {
        s32 sp10;
        PlayerRecord *sp14;
        void *sp18;
        void *sp1C;
        void *sp20;
        s32 sp24;
        s16 sp28;
        s16 sp2A;
        s8 sp2C;
        u8 reserved2D[0x23];
        s32 sp50;
        s32 sp54;
    } local;
    u8 temp_v0;

    local.sp24 = 2;
    local.sp28 = arg3 & 0xFF;
    temp_v0 = (*(u8 *)((u8 *)(arg1) + 4));
    local.sp2C = arg2;
    local.sp10 = arg0;
    local.sp2A = (s16) temp_v0;
    local.sp14 = playerGetRecord((u16) temp_v0);
    local.sp18 = arg1;
    local.sp1C = arg1 + 0x9C;
    local.sp20 = arg1 + 0xCC;
    local.sp50 = 0;
    local.sp54 = 0;
    aiRunQueuedActions(&local.sp10);
}
void aiRunOpForPlayer(u16 arg0) {
    struct {
        AiTeam *sp10;
        PlayerRecord *sp14;
        s32 sp18;
        s32 sp1C;
        f32 *sp20;
        s32 sp24;
        s16 sp28;
        s16 sp2A;
        u8 sp2C;
        u8 reserved2D[0x23];
        s32 sp50;
        s32 sp54;
    } local;
    PlayerRecord *temp_v0;

    temp_v0 = playerGetRecord(arg0 & 0xFFFF);
    local.sp14 = temp_v0;
    if (temp_v0->active != 0) {
        local.sp24 = 1;
        local.sp2A = arg0;
        local.sp2C = temp_v0->team;
        local.sp10 = &D_8033A980[temp_v0->team];
        local.sp20 = temp_v0->transform[0];
        local.sp28 = 0xFF;
        local.sp18 = 0;
        local.sp1C = 0;
        local.sp50 = 0;
        local.sp54 = 0;
        aiRunQueuedActions(&local.sp10);
    }
}
#ifdef NON_MATCHING
typedef struct RuleTerm {
    s32 key;
    f32 value;
} RuleTerm;

struct Rule {
    s32 action;
    RuleTerm *thresholds;
    RuleTerm *weights;
};

s32 aiSelectRuleAction(void *context, struct Rule *rules) {
    s32 eligible[5];
    s32 i, j, last = 0, count = 0, best = -1;
    RuleTerm *terms;
    f32 score, highest = 0.0f;

    for (i = 0; i < 5 && rules[i].action; i++) {
        terms = rules[i].thresholds;
        eligible[i] = 0;
        for (j = 0; j < 88; j++) {
            if (!terms || !terms[j].key) {
                eligible[i] = 1;
                count++;
                last = i;
                break;
            }
            if (aiEvaluateScore(context, terms[j].key) < terms[j].value) {
                break;
            }
        }
    }
    if (!count) return -1;
    if (count == 1) return rules[last].action;
    for (i = 0; i < last; i++) {
        if (!eligible[i]) continue;
        terms = rules[i].weights;
        score = 0.0f;
        for (j = 0; j < 88; j++) {
            if (!terms || !terms[j].key) {
                if (best < 0 || highest < score) {
                    best = i;
                    highest = score;
                }
                break;
            }
            score += aiEvaluateScore(context, terms[j].key) * terms[j].value;
        }
    }
    return best < 0 ? -1 : rules[best].action;
}
#else
INCLUDE_ASM("span_1000", aiSelectRuleAction);
#endif
