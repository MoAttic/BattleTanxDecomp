#include "game/navigation_calls.h"
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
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
    k = context->unit->selection.mode;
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
#include "game/data_records.h"

typedef struct AiCandidate {
    u16 id;
    CombatUnit *unit;
    s32 action;
} AiCandidate;

void aiQueueRunUntil(AiUnitContext *, u32);
void callbackStackPush(CallbackStack *, s32);

/**
 * What a unit is doing.
 * @param unit the unit
 * @return the routine it runs, 0 when it runs none
 */
static inline s32 routineRunning(CombatUnit *unit) {
    return unit->routines.count ? unit->routines.slots[0].kind : 0;
}

/**
 * Set up the AI context of a unit.
 * @param context the context to fill
 * @param id the unit number
 */
static inline void memberContextInit(AiUnitContext *context, u16 id) {
    context->mode = 2;
    context->unitId = (u8)id;
    context->unit = unitGetRecord((s16)id);
    context->playerId = context->unit->player;
    context->player = playerGetRecord(context->unit->player);
    context->teamId = context->player->team;
    context->team = &D_8033A980[context->teamId];
    context->selection = &context->unit->selection;
    context->queue = &context->unit->routines.count;
    context->paramCount = 0;
    context->intParamCount = 0;
}

/**
 * Give each play of the player's plan to the free unit that suits it best.
 * @param context the AI context of the player |
 */
void aiScorePlayerOptions(struct AiUnitContext *context) {
    AiScoreContext score;
    AiCandidate candidates[5];
    AiUnitContext member;
    AiCandidate *best, *candidate;
    CombatUnit *unit;
    AiPlay *play;
    f32 highest, value;
    u16 i, n, remaining;
    s16 id;

    score.player = context->player;
    if (!score.player->active) {
        return;
    }
    remaining = 0;
    score.playerId = context->playerId;
    score.target = &D_8033A980[score.player->team];
    for (n = 0; n < 5; n++) {
        id = score.player->unitIds[n];
        unit = unitGetRecord(id);
        if (unit->visible && unit->role != 0x42 && unit->selection.mode != 8) {
            candidates[n].id = id;
            candidates[n].unit = unit;
            if (unit->routines.count == 0) {
                candidates[n].action = 0;
            } else {
                candidates[n].action = unit->routines.slots[0].kind;
            }
            remaining++;
        } else {
            candidates[n].id = 0xFF;
            candidates[n].unit = NULL;
            candidates[n].action = 0;
        }
    }
    play = D_auto_80135CF8[score.player->playIndex];
    score.slotPlay = play->action;
    while (remaining) {
        highest = 0.0f;
        best = NULL;
        for (i = 0; i < 5; i++) {
            candidate = &candidates[i];
            if (candidate->unit == NULL) {
                continue;
            }
            score.unitId = candidate->id;
            score.unit = candidate->unit;
            score.memberPlay = routineRunning(score.unit);
            if (play->evaluate == NULL) {
                best = candidate;
                break;
            }
            if (score.unit->role == 0x42) {
                continue;
            }
            value = play->evaluate(&score);
            if (highest < value) {
                highest = value;
                best = candidate;
                if (highest >= 1.0f) {
                    break;
                }
            }
        }
        if (best) {
            if (best->action != play->action) {
                memberContextInit(&member, best->id);
                aiQueueRunUntil(&member, 0);
                callbackStackPush((CallbackStack *)member.queue, play->action);
            }
            remaining--;
            best->id = 0xFF;
            best->unit = NULL;
        }
        if (play[1].action) {
            play++;
            score.slotPlay = play->action;
        }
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

/**
 * Put a routine on a stack.
 * @param stack the stack
 * @param play the routine |
 */
inline void callbackStackPush(CallbackStack *stack, s32 play) {
    u32 count = stack->count;
    struct CallbackDescriptor *descriptor = D_80137888[play];

    stack->slots[count].kind = play;
    stack->slots[count].payload = descriptor->payload;
    stack->count = count + 1;
}
#include "game/sys_80076000.h"
#include "shared/bt_callback_queue.h"
#include "game/ai_commands.h"
#include <ultra64.h>
#include "game/ai_commands.h"

/**
 * Take one off a counter.
 * @param arg0 the counter |
 */
inline void counterDecrement(s32 *arg0) {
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
    StageRecord *settings = gameGetCurrentState();
    s32 temp;

    switch (context->mode) {
    case 1:
        if (context->player->isAi) {
            switch (settings->mode) {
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
        return settings->mode == 2 ? 26 : 10;
    case 2:
        switch (context->unit->role) {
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

/**
 * Choose what to do next, put it on the queue and enter it.
 * @param context the AI context |
 */
inline void aiPushAction(AiUnitContext *context) {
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
/**
 * The routine on top of a stack.
 * @param stack the stack
 * @return the routine, 0 when the stack is empty
 */
static inline u32 queueTop(CallbackStack *stack) {
    u16 count = stack->count;

    if (count == 0) {
        return 0;
    }
    return stack->slots[count - 1].kind;
}

/**
 * Leave the newest routines of a queue until some are left.
 * @param context the AI context
 * @param left how many stay
 */
static inline void aiQueueUnwind(AiUnitContext *context, u32 left) {
    s32 (*leave)(void *);

    while (((CallbackStack *)context->queue)->count > left) {
        leave = D_80137888[((struct CallbackQueueSlot *)context->queue)[*context->queue].kind]->callback;
        if (leave) {
            leave(context);
        }
        counterDecrement((s32 *)context->queue);
    }
}

/**
 * Put a routine on a queue and enter it.
 * @param context the AI context
 * @param kind the routine
 */
static inline void aiPushStep(AiUnitContext *context, u32 kind) {
    CallbackStack *queue = (CallbackStack *)context->queue;
    struct CallbackDescriptor *step = D_80137888[kind];
    u32 count = queue->count;
    s32 (*enter)(void *);
    s32 result;

    queue->slots[count].kind = kind;
    queue->slots[count].payload = step->payload;
    queue->count = count + 1;
    enter = step->enter;
    if (enter) {
        result = enter(context);
        if (result != -1) {
            queue = (CallbackStack *)context->queue;
            queue->slots[queue->count].payload = result;
        }
    }
}

/**
 * Run the routines on a unit's or player's queue, and step to what follows them.
 * @param data the AI context |
 */
void aiRunQueuedActions(void *data) {
    AiUnitContext *context = data;
    struct CallbackQueueSlot *slot;
    struct CallbackDescriptor *table;
    u32 payload;
    u16 i, last;

    if (queueTop((CallbackStack *)context->queue) == 0) {
        aiPushAction(context);
    }
    do {
        last = ((CallbackStack *)context->queue)->count - 1;
        for (i = 0; i < last; i++) {
            s32 (*handler)(void *);

            slot = &((CallbackStack *)context->queue)->slots[i];
            payload = slot->payload;
            table = D_80137888[slot->kind];
            handler = table[payload].callback;
            if (handler == NULL) {
                continue;
            }
            table = (struct CallbackDescriptor *)handler(context);
            if (((s32)table == -1) | ((u32)table == payload)) {
                continue;
            }
            aiQueueUnwind(context, i + 1);
            slot->payload = (u32)table;
            break;
        }
        slot = &((CallbackStack *)context->queue)->slots[i];
        payload = slot->payload;
        table = D_80137888[slot->kind];
        if (payload == (u32)-2) {
            s32 (*handler)(void *) = table->callback;

            if (handler) {
                handler(context);
            }
            counterDecrement((s32 *)context->queue);
            i--;
            slot = &((CallbackStack *)context->queue)->slots[i];
            table = D_80137888[slot->kind];
            payload = table[slot->payload].payload;
            if (payload != (u32)-1) {
                slot->payload = payload;
            }
        } else {
            struct CallbackDescriptor *state = &table[payload];
            s32 (*enter)(void *) = state->enter;
            u32 next, kind;
            s32 result;

            if (enter == NULL) {
                next = state->payload;
                if (next == (u32)-1) {
                    next = payload;
                }
            } else {
                result = enter(context);
                if (result == -1) {
                    next = state->payload;
                    if (next == (u32)-1) {
                        next = payload;
                    }
                } else if (result == payload) {
                    next = payload;
                } else {
                    slot->payload = result;
                    break;
                }
            }
            kind = table[payload].nextKind;
            if (kind == 0) {
                slot->payload = next;
                break;
            }
            aiPushStep(context, kind);
        }
    } while (0);
}
#else
INCLUDE_ASM("span_1000", aiRunQueuedActions);
#endif
void aiRunOpWithTargetMode2(s32 arg0, void *arg1, u16 arg2, s32 arg3) {
    AiUnitContext context;
    u8 temp_v0;

    context.mode = 2;
    context.unitId = arg3 & 0xFF;
    temp_v0 = (*(u8 *)((u8 *)(arg1) + 4));
    context.teamId = arg2;
    context.team = arg0;
    context.playerId = (s16) temp_v0;
    context.player = playerGetRecord((u16) temp_v0);
    context.unit = arg1;
    context.selection = arg1 + 0x9C;
    context.queue = arg1 + 0xCC;
    context.paramCount = 0;
    context.intParamCount = 0;
    aiRunQueuedActions(&context);
}
void aiRunOpForPlayer(u16 arg0) {
    AiUnitContext context;
    PlayerRecord *temp_v0;

    temp_v0 = playerGetRecord(arg0 & 0xFFFF);
    context.player = temp_v0;
    if (temp_v0->active != 0) {
        context.mode = 1;
        context.playerId = arg0;
        context.teamId = temp_v0->team;
        context.team = &D_8033A980[temp_v0->team];
        context.queue = temp_v0->transform[0];
        context.unitId = 0xFF;
        context.unit = 0;
        context.selection = 0;
        context.paramCount = 0;
        context.intParamCount = 0;
        aiRunQueuedActions(&context);
    }
}
#include "game/data_records.h"

/**
 * Pick the action of the rule that scores highest among those whose thresholds are met.
 * @param context the AI context
 * @param rules up to five rules
 * @return the action, or -1 when no rule fits
 */
s32 aiSelectRuleAction(void *context, struct Rule *rules) {
    s32 eligible[5];
    RuleTerm *terms;
    RuleTerm *weights;
    u16 i, j;
    u16 last = 0;
    u16 count = 0;
    u16 best;
    s32 found;
    RuleTerm *term;
    struct Rule *rule;
    s32 key;
    f32 value, score, highest;

    for (i = 0; i < 5; i++) {
        rule = rules + i;
        if (rule->action == 0) {
            break;
        }
        terms = rule->thresholds;
        if (terms == NULL) {
            eligible[i] = 1;
            count++;
            last = i;
            continue;
        }
        for (j = 0; j < 88; j++) {
            term = terms + j;
key = term->key;
            value = term->value;
            if (key == 0) {
                eligible[i] = 1;
                count++;
                last = i;
                break;
            }
            if (aiEvaluateScore(context, key) < value) {
                eligible[i] = 0;
                break;
            }
        }
    }
    if (count == 0) {
        return -1;
    }
    if (count == 1) {
        return rules[last].action;
    }
    best = 0;
    highest = 0.0f;
    found = 0;
    for (i = 0; i < last; i++) {
        if (eligible[i]) {
            rule = rules + i;
            if (rule->action == 0) {
                break;
            }
            weights = rule->weights;
            score = 0.0f;
            if (weights == NULL) {
                if (!found | (highest < score)) {
                    best = i;
                    highest = score;
                    found = 1;
                }
                continue;
            }
            for (j = 0; j < 88; j++) {
                term = weights + j;
key = term->key;
                value = term->value;
                if (key == 0) {
                    if (!found | (highest < score)) {
                        best = i;
                        highest = score;
                        found = 1;
                    }
                    break;
                }
                score += aiEvaluateScore(context, key) * value;
            }
        }
    }
    if (found) {
        return rules[best].action;
    }
    return -1;
}
