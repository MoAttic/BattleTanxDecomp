#include "game/unit_actions.h"
#include "game/navigation_calls.h"
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "shared/bt_span_1000_code_800f29f0.h"
#include "game/ai_commands.h"
#include "shared/bt_span_1000_code_800e5328.h"
#include "shared/bt_span_1000_code_80091a60.h"
#include "shared/bt_unit.h"
#include "span_1000/code_800e21e4.h"
#include "game/ai_commands.h"
#include "include_asm.h"

#include "shared/bt_span_1000_code_8008b1f0.h"

inline s32 unitCanReachTargetEffect(CombatUnit *unit, void *object, u32 serial) {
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
/**
 * Whether a unit is in a mode.
 * @param unit the combat unit
 * @param mode the mode
 * @return 1 when it is
 */
static inline s32 unitInMode(CombatUnit *unit, s32 mode) {
    return unit->mode == mode;
}

#include "game/world_data.h"

/**
 * Keep the target a unit tracks while it can reach it, or score the units of the other teams and pick one.
 * @param context the AI context of the unit
 * @param weights the weight of each part of the score
 * @param tracking where to tell whether the old target stays, or NULL
 * @return the number of the unit to attack, or 255
 */
s16 aiResolveUnitTracking(AiUnitContext *context, f32 *weights, s32 *tracking) {
    PlayerRecord *player = context->player;
    CombatUnit *candidate;
    UnitPairing *pair;
    f32 best, score;
    s16 selected;
    s16 id;
    u16 i, count;
    s16 *ids;

    if (tracking) {
        CombatUnit *unit = context->unit;

        if (unitCanReachTargetEffect(unit, unit->tracked, 0)) {
            *tracking = 1;
            return 0xFF;
        }
        *tracking = 0;
        context->unit->tracked = NULL;
        context->unit->tracking = 0;
    }
    selected = 0xFF;
    best = weights[0] - 1e-10f;
    count = context->team->allies.unitCount;
    ids = context->team->allies.unitIds;
    for (i = 0; i < count; i++) {
        id = ids[i];
        candidate = unitGetRecord(id);
        if (candidate->visible) {
            pair = unitFindPairing(context->unitId, id);
            score = 0.0f;
            if (pair->flags[1] && unitIsIdleLongEnough(candidate)) {
                score += weights[1];
            }
            score += weights[2] * aiScoreLinkCountA(candidate);
            if (unitInMode(candidate, 1)) {
                score += weights[4];
            }
            if (candidate->flags & 4) {
                score += weights[3];
            }
            score += weights[5] * pair->value * 0.00004f;
            if ((candidate->flags & 4) && !player->isAi) {
                score = 0.0f;
            }
            if (score > best) {
                selected = id;
                best = score;
            }
        }
    }
    if (selected == 0xFF && tracking && !*tracking) {
        aiSetParameter(context->unit, 0x1002, 0.0f);
    }
    return selected;
}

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

    best = 16000.0f;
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
void unitInitAiState(s16 id, s32 engaged, u8 role) {
    PointZX point;
    ViewMatrix matrix;
    s32 delta;
    CombatUnit *unit = unitGetRecord(id);
    UnitAi *ai = (UnitAi *)&unit->selection;
    PlayerRecord *player = playerGetRecord(unit->player);
    s32 tick;
    f32 base;
    u16 i;

    /* Both arms do the same, so the machine code shows that there are two, but not what they test. */
    if (unit->visible) {
        unit->mode = 3;
        unit->collisionMask = 0x10;
    } else {
        unit->mode = 3;
        unit->collisionMask = 0x10;
    }
    ai->selection.mode = 0;
    ai->selection.target = NULL;
    ai->secondary.mode = 0;
    ai->secondary.target = NULL;
    slotClear((s32 *)&ai->routines);
    if (unit->flags & 0x8000) {
        callbackStackPush(&ai->routines, 0x1C);
    }
    for (i = 0; i < 10; i++) {
        ai->aiParams[i] = 0.0f;
    }
    base = player->aggressiveness;
    ai->aiParams[0] = base * 0.6f + randomFloatAveraged() * 0.4f;
    base = player->intelligence;
    ai->aiParams[1] = base * 0.6f + randomFloatAveraged() * 0.4f;
    historyInitBuffer((struct InlineBuffer *)ai->path);
    searchResultReset(&ai->route);
    point.x = unit->position[0];
    point.z = unit->position[0];
    ai->route.slot = meshPathHistoryRebuild((U16HistoryQueue *)ai->path, (struct PolygonPoint *)&point);
    historyTruncate((U16HistoryQueue *)ai->path, 0);
    ai->tracked = NULL;
    ai->contactPause[0] = 0;
    ai->rosterIndex = id;
    ai->alwaysZero = 0;
    ai->selectionActive = 1;
    if (unit->flags & 4) {
        PlayerRecord *driver;

        ai->role = 0;
        driver = playerGetRecord(unit->player);
        unitComputeHeadingErrors(unit, &unit->railZ, NULL, &delta, 0);
        driver->facesRailEnd = delta <= 0x7FFF;
    } else {
        ai->role = role;
    }
    ai->nearestMember = 0xFF;
    ai->startsFromGoal = 1;
    ai->tracking = 0;
    ai->pathFound = 0;
    ai->threshold = 0;
    ai->status = 1350;
    tick = gameGetTick();
    ai->deadline = 0;
    ai->startTick = tick;
    ai->obstacleTick = tick;
    ai->strandedUntil = 0;
    unitSetModeFromVisibility(unit, engaged);
    aiFlagAllPlayers();
}
#include "shared/bt_span_1000_code_80091a60.h"
#include "shared/bt_unit.h"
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
inline void unitAwardKillPair(CombatUnit *first, CombatUnit *second)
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
/**
 * Handle a contact between a unit and an effect.
 *
 * @behavior Resolve the contact by the effect kind. For two units in state 8 that target each other on the same
 * team, set the contact latch of the one that was targeted. Otherwise apply the damage, status and score changes of
 * the effect to the unit.
 */
/**
 * Answer a contact of a computer driven unit: a box blows up, two attackers of different teams kill each other, a
 * waiting unit pauses.
 * @param unit the combat unit
 * @param effect the effect it touches
 * @param unused not read
 * @param point the place to turn to
 */
void unitHandleContactWithEffect(CombatUnit *unit, void *effect, s32 unused, f32 *point) {
    QueryResult *contact = effect;
    CombatUnit *other;
    u8 team, otherTeam;
    s32 delta;

    if (unitInMode(unit, 1) || contact == NULL) {
        return;
    }
    switch (contact->kind) {
    case 0x1B:
        effectKind1BExplode(effect);
        break;
    case 0:
        other = contact->object;
        team = playerGetRecord(unit->player)->team;
        otherTeam = playerGetRecord(other->player)->team;
        if (unitInMode(unit, 2)) {
            if (unitInMode(other, 2)) {
                if (team == otherTeam) {
                    unitAwardKillPair(unit, other);
                }
            } else {
                unit->contactPause[0] = 60;
            }
        } else if (unitInMode(other, 2)) {
            other->contactPause[0] = 60;
        }
        break;
    default:
        return;
    }
    unitComputeHeadingErrors(unit, point, NULL, &delta, 0);
}
#include "shared/bt_span_1000_code_800e3bc0.h"

/* unitHandlerEmptyA -- does nothing.
 *
 * Two words: the return and an empty delay slot. The cartridge keeps the entry point, so
 * something calls it; what it was meant to do, if anything, is not in the image.
 */

void unitHandlerEmptyA(CombatUnit *unit, s32 event) {
}

              /* size 0x0 */

void unitHandlerEmptyB(void) {

}

INCLUDE_DATA("span_1000", D_800E481C);
