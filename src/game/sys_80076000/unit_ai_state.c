#include "game/unit_actions.h"
#include "game/navigation_calls.h"
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800e9538.h"
#include "shared/bt_span_1000_code_800f29f0.h"
#include "game/ai_commands.h"
#include "shared/bt_span_1000_code_800e5328.h"
#include "span_1000/code_80097038.h"
#include "span_1000/code_800e21e4.h"
#include "game/ai_commands.h"
#include "include_asm.h"

#include "shared/bt_span_1000_code_8008b1f0.h"

s32 unitCanReachTargetEffect(CombatUnit *unit, void *object, u32 serial) {
    u32 storage[128];
    PointZX origin;
    EffectKind1B *target;

    if (!object) {
        return 0;
    }
    if (((EffectHeader *)object)->kind != 0x1B) {
        return 0;
    }
    target = object;
    if (target->remaining <= 0) {
        return 0;
    }
    if (serial && target->header.serial != serial) {
        return 0;
    }
    origin.x = unit->position[0];
    origin.z = unit->position[2];
    historyInitBuffer((struct InlineBuffer *)storage);
    historyQueuePush((U16HistoryQueue *)storage, unit->route.slot * 3);
    return (u16)meshPathStepCell(storage, &origin, &target->point, 1, 0) != 0;
}
#ifdef NON_MATCHING
#include "game/world_data.h"

s16 aiResolveUnitTracking(AiUnitContext *context, f32 *weights, s32 *tracking) {
    CombatUnit *unit = context->unit;
    AiGroup *group;
    CombatUnit *candidate;
    UnitPairing *pair;
    f32 best, score;
    s16 selected = 0xFF;
    s16 id;
    u16 i;

    if (tracking) {
        if (unitCanReachTargetEffect(unit, unit->tracked, 0)) {
            *tracking = 1;
            return 0xFF;
        }
        *tracking = 0;
        unit->tracked = NULL;
        unit->tracking = 0;
    }
    group = &context->team->allies;
    best = weights[0] - D_80074630;
    for (i = 0; i < group->unitCount; i++) {
        id = group->unitIds[i];
        candidate = unitGetRecord(id);
        if (!candidate->visible) continue;
        pair = unitFindPairing(context->unitId, id);
        score = 0.0f;
        if (pair->flags[1] && unitIsIdleLongEnough(candidate)) score += weights[1];
        score += weights[2] * aiScoreLinkCountA(candidate);
        if (candidate->mode == 1) score += weights[4];
        if (candidate->flags & 4) score += weights[3];
        score += weights[5] * pair->value * D_auto_80074634;
        if ((candidate->flags & 4) && !context->player->isAi) score = 0.0f;
        if (score > best) {
            selected = id;
            best = score;
        }
    }
    if (selected == 0xFF && tracking && !*tracking) {
        aiSetParameter(unit, 0x1002, 0.0f);
    }
    return selected;
}
#else
INCLUDE_ASM("span_1000", aiResolveUnitTracking);
#endif

/**
 * Pick the team unit with the lowest pairing value that has a record flag.
 *
 * @behavior Walk the unit ids of the own group of the team, skip the id of the context unit and return the id whose
 * pairing with the context unit is the lowest and whose unit record has its second byte set. Return 255 when none
 * qualifies.
 */
s16 teamSelectLowestPairing(void *context) {
    f32 best;
    s16 result = 255;
    AiTeam *team = ((AiUnitContext *)context)->team;
    u16 count;
    s16 *ids;
    s16 self;
    s16 target;
    s16 id;
    u16 i;
    struct UnitPairing *pair;

    best = D_80074638;
    count = team->own.unitCount;
    self = ((AiUnitContext *)context)->unitId;
    ids = team->own.unitIds;
    for (i = 0; i < count; i++) {
        id = ids[i];
        target = id;
        if (self != id) {
            pair = unitFindPairing(self, id);
            if (pair->value < best && ((u8 *)unitGetRecord(id))[1]) {
                result = target;
                best = pair->value;
            }
        }
    }
    return result;
}
#include <ultra64.h>
#include "game/sys_80076000.h"
#include "span_1000/code_800e21e4.h"
#include "shared/bt_records.h"
#include "shared/bt_externs.h"

void unitClearPairingsFor(s16 unitId) {
    s16 other;

    for (other = 0; other < 20; other++) {
        if (unitId != other) {
            recordClearSixFields(unitFindPairing(unitId, other));
        }
    }
}
#ifdef NON_MATCHING
void unitInitAiState(s16 arg0, s32 arg1, s8 arg2) {
    struct {
        f32 sp18;
        f32 sp1C;
        u8 reserved20[0x48];
        s32 sp68;
        u8 reserved6C[0x4];
    } local;
    CombatUnit *temp_v0;
    PlayerRecord *temp_s0_3;
    PlayerRecord *temp_s3;
    f32 temp_f20;
    f32 temp_f22;
    f32 temp_f24;
    f32 temp_f24_2;
    s32 temp_v0_2;
    s32 var_v0;
    s32 var_v1;
    void *temp_s0;
    void *temp_s0_2;
    void *temp_s1;

    temp_v0 = unitGetRecord(arg0);
    temp_s1 = temp_v0 + 0x9C;
    temp_s3 = playerGetRecord((u16) temp_v0->player);
    temp_v0->mode = 3;
    temp_v0->collisionMask = 0x10;
    temp_s0 = temp_s1 + 0x30;
    temp_v0->selection.mode = 0;
    (*(s32 *)((u8 *)(temp_s1) + 4)) = 0;
    (*(s32 *)((u8 *)(temp_s1) + 0x18)) = 0;
    (*(s32 *)((u8 *)(temp_s1) + 0x1C)) = 0;
    slotClear(temp_s0);
    if (temp_v0->flags & 0x8000) {
        callbackStackPush(temp_s0, 0x1C);
    }
    var_v1 = 0;
    var_v0 = 0 & 0xFFFF;
    do {
        (*(s32 *)((u8 *)(((var_v0 * 4) + temp_s1)) + 0x70)) = 0;
        var_v1 += 1;
        var_v0 = var_v1 & 0xFFFF;
    } while ((u32) (var_v1 & 0xFFFF) < 0xAU);
    temp_f24 = temp_s3->aggressiveness;
    temp_f20 = D_8007463C;
    temp_s0_2 = temp_s1 + 0x98;
    temp_f22 = D_auto_80074640;
    (*(f32 *)((u8 *)(temp_s1) + 0x70)) = (f32) ((temp_f24 * temp_f20) + (randomFloatAveraged() * temp_f22));
    temp_f24_2 = temp_s3->intelligence;
    (*(f32 *)((u8 *)(temp_s1) + 0x74)) = (f32) ((temp_f24_2 * temp_f20) + (randomFloatAveraged() * temp_f22));
    historyInitBuffer(temp_s0_2);
    searchResultReset(temp_s1 + 0x298);
    local.sp1C = temp_v0->position[0];
    local.sp18 = temp_v0->position[0];
    (*(s16 *)((u8 *)(temp_s1) + 0x2AA)) = meshPathHistoryRebuild(temp_s0_2, &local.sp18);
    historyTruncate(temp_s0_2, 0U);
    (*(s32 *)((u8 *)(temp_s1) + 0x2B0)) = 0;
    (*(s8 *)((u8 *)(temp_s1) + 0x2B5)) = 0;
    (*(s8 *)((u8 *)(temp_s1) + 0x2B8)) = (s8) arg0;
    (*(s8 *)((u8 *)(temp_s1) + 0x2B9)) = 0;
    (*(s8 *)((u8 *)(temp_s1) + 0x2BA)) = 1;
    if (!(temp_v0->flags & 4)) {
        (*(s8 *)((u8 *)(temp_s1) + 0x2BB)) = arg2;
    } else {
        (*(s8 *)((u8 *)(temp_s1) + 0x2BB)) = 0;
        temp_s0_3 = playerGetRecord((u16) temp_v0->player);
        unitComputeHeadingErrors(temp_v0, temp_v0 + 0x4D0, NULL, &local.sp68, 0);
        temp_s0_3->facesRailEnd = local.sp68 <= 0x7FFF;
    }
    (*(s8 *)((u8 *)(temp_s1) + 0x2BD)) = 0xFF;
    (*(s8 *)((u8 *)(temp_s1) + 0x2BE)) = 1;
    (*(s8 *)((u8 *)(temp_s1) + 0x2BC)) = 0;
    (*(s8 *)((u8 *)(temp_s1) + 0x2BF)) = 0;
    (*(s16 *)((u8 *)(temp_s1) + 0x2C0)) = 0;
    (*(s16 *)((u8 *)(temp_s1) + 0x2C2)) = 0x546;
    temp_v0_2 = gameGetTick();
    (*(s32 *)((u8 *)(temp_s1) + 0x2C4)) = 0;
    (*(s32 *)((u8 *)(temp_s1) + 0x2C8)) = temp_v0_2;
    (*(s32 *)((u8 *)(temp_s1) + 0x2CC)) = temp_v0_2;
    (*(s32 *)((u8 *)(temp_s1) + 0x2D0)) = 0;
    unitSetModeFromVisibility(temp_v0, arg1);
    aiFlagAllPlayers();
}
#else
INCLUDE_ASM("span_1000", unitInitAiState);
#endif
#include "span_1000/code_80097038.h"
#include "shared/bt_unit.h"
static inline s16 findUnitMemberId(CombatUnit *unit) {
    s16 i;
    s32 base;

    base = unit->player * 5;
    for (i = base; i < base + 5; i++) {
        if (unit == unitGetRecord(i)) {
            return i;
        }
    }
    return 0xFF;
}
static inline void setUnitMode(CombatUnit *unit, u8 mode) {
    AiUnitContext context;
    s32 previous;

    previous = unit->mode;
    unit->mode = mode;
    if (mode == 2) {
        unit->collisionMask = 0x80;
        if (previous == 1 && !(unit->flags & 4)) {
            aiScoreContextInit(&context, findUnitMemberId(unit));
            aiQueueRunUntil(&context, 0);
            callbackStackPush(context.queue, 0xB);
        }
    } else {
        unit->collisionMask = 0x10;
    }
}

void unitSetModeFromVisibility(CombatUnit *unit, s32 engaged) {
    if (unit->visible) {
        if (engaged) {
            setUnitMode(unit, 2);
        } else {
            setUnitMode(unit, 1);
        }
    } else {
        setUnitMode(unit, 0);
    }
}

void unitStopAndIdle(CombatUnit *unit) {
    unitSetModeFromVisibility(unit, 0);
    setUnitMode(unit, 0);
}
#include "game/sys_80076000.h"
#include "shared/bt_player.h"
#include "shared/bt_unit.h"
#include "span_1000/code_8007eba0.h"
void unitAwardKill(CombatUnit *unit)
{
    PlayerRecord *entity;
    u16 count;

    unitTakeDamage(unit, 10000, unit->player, 0);
    entity = playerGetRecord(unit->player);
    count = entity->killCount;
    if (count < 10000) {
        entity->killCount = count + 1;
    }
}

void unitAwardKillEither(CombatUnit *arg0, CombatUnit *arg1) {
    u16 temp_v1;
    u8 var_a0;
    PlayerRecord *temp_v0;

    if ((arg0->carriedBoxes) != 0) {
        unitTakeDamage(arg1, 0x2710, (arg1->player), 0);
        var_a0 = (arg1->player);
        goto block_4;
    }
    if ((arg1->carriedBoxes) != 0) {
        unitTakeDamage(arg0, 0x2710, (arg0->player), 0);
        var_a0 = (arg0->player);
block_4:
        temp_v0 = playerGetRecord(var_a0);
        temp_v1 = (temp_v0->killCount);
        if (temp_v1 < 0x2710U) {
            (temp_v0->killCount) = (u16) (temp_v1 + 1);
        }
    }
}
void unitAwardKillPair(CombatUnit *first, CombatUnit *second)
{
    PlayerRecord *record;
    u8 entityId;
    FollowSelection *contact = (FollowSelection *)&second->selection;

    if (first->selection.mode == 8 && ((FollowSelection *)&first->selection)->source == second) {
        ((FollowSelection *)&first->selection)->status = 1;
    } else if (contact->mode == 8 && contact->source == first) {
        contact->status = 1;
    }

    if (first->carriedBoxes != 0) {
        unitTakeDamage(second, 10000, second->player, 0);
        entityId = second->player;
    } else if (second->carriedBoxes != 0) {
        unitTakeDamage(first, 10000, first->player, 0);
        entityId = first->player;
    } else {
        return;
    }

    record = playerGetRecord(entityId);
    if (record->killCount < 10000) {
        record->killCount++;
    }
}
#ifdef NON_MATCHING

/* The byte at 0xAD of a unit that its contact handler sets to hold the unit out of the next contact. */
typedef struct UnitContactLatch {
    u8 reserved000[0xAD];
    u8 held;
} UnitContactLatch;

/**
 * Handle a contact between a unit and an effect.
 *
 * @behavior Resolve the contact by the effect kind. For two units in state 8 that target each other on the same
 * team, set the contact latch of the one that was targeted. Otherwise apply the damage, status and score changes of
 * the effect to the unit.
 */
void unitHandleContactWithEffect(CombatUnit *unit, void *effect, s32 unused, f32 *point) {
    struct Contact {
        u8 reserved[8];
        s32 kind;
        CombatUnit *unit;
    } *contact = effect;
    CombatUnit *other;
    CombatUnit *victim;
    PlayerRecord *player;
    s32 delta;
    s32 kind;

    if (unit->mode == 1 || !effect) {
        return;
    }
    kind = contact->kind;
    if (kind == 0x1B) {
        effectKind1BExplode(effect);
    } else if (kind == 0) {
        other = contact->unit;
        if (unit->mode == 2) {
            if (other->mode != 2) {
                unit->contactPause[0] = 60;
            } else if (playerGetRecord(unit->player)->team == playerGetRecord(other->player)->team) {
                if (unit->selection.mode == 8 && unit->selection.link == (u32)other) {
                    ((UnitContactLatch *)unit)->held = 1;
                } else if (other->selection.mode == 8 && other->selection.link == (u32)unit) {
                    ((UnitContactLatch *)other)->held = 1;
                }
                victim = unit->carriedBoxes ? other : (other->carriedBoxes ? unit : NULL);
                if (victim) {
                    unitTakeDamage(victim, 10000, victim->player, 0);
                    player = playerGetRecord(victim->player);
                    if (player->killCount < 10000) {
                        player->killCount++;
                    }
                }
            }
        } else if (other->mode == 2) {
            other->contactPause[0] = 60;
        }
    } else {
        return;
    }
    unitComputeHeadingErrors(unit, point, NULL, &delta, 0);
}
#else
INCLUDE_ASM("span_1000", unitHandleContactWithEffect);
#endif
#include "shared/bt_span_1000_code_800e3bc0.h"

/* unitHandlerEmptyA -- does nothing.
 *
 * Two words: the return and an empty delay slot. The cartridge keeps the entry point, so
 * something calls it; what it was meant to do, if anything, is not in the image.
 */

void unitHandlerEmptyA(void) {
}

              /* size 0x0 */

void unitHandlerEmptyB(void) {

}

INCLUDE_DATA("span_1000", D_800E481C);
