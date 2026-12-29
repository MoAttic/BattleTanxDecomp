#include "game/unit_actions.h"
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_8008f4ec.h"
#include "game/ai_commands.h"
#include "span_1000/code_800e21e4.h"
#include <ultra64.h>
#include "game/ai_commands.h"
#include "game/world_calls.h"
#include "game/history_queue.h"
#include "shared/bt_span_1000_code_800d1ad0.h"
#include "game/navigation_calls.h"
#include "game/mapped_calls.h"
#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_8007a470.h"
#include "shared/bt_span_1000_code_800e21e4.h"
#include "shared/bt_span_1000_code_80091a60.h"
#include "shared/bt_unit.h"

#include "include_asm.h"

UnitPairing *unitFindPairing(s32 first, s32 second) {
    u8 index;

    first = (s16)first;
    second = (s16)second;
    if (first < second) {
        index = D_auto_8033B450[first][second];
    } else if (second < first) {
        index = D_auto_8033B450[second][first];
    } else {
        return NULL;
    }
    return &D_8033AAE8[index];
}
#ifdef NON_MATCHING
/**
 * Add a pairing of two units, once for each two.
 * @param a a unit number
 * @param b another unit number
 * @param connected nonzero when they are on the same side
 */
static inline void unitAddPairing(s16 a, s16 b, s32 connected) {
    s16 first, second;
    u8 slot;

    if (a < b) {
        first = a;
        second = b;
    } else {
        first = b;
        second = a;
    }
    if (D_auto_8033B450[first][second] == 0xFF) {
        slot = D_8033B448;
        D_auto_8033B450[first][second] = slot;
        unitPairingInit(&D_8033AAE8[slot], first, second, connected);
        D_8033B448++;
    }
}

void aiBuildUnitPairings(u16 teamCount, AiTeam *teams) {
    AiGroup *own, *allies;
    u16 i, j, team;

    D_auto_8033B5E0 = 0;
    D_8033B448 = 0;
    for (i = 0; i < 20; i++) {
        ((CombatUnit *)unitGetRecord((s16)i))->rosterIndex = i;
    }
    for (i = 0; i < 20; i++) {
        for (j = 0; j < 20; j++) {
            D_auto_8033B450[i][j] = 0xFF;
        }
    }
    for (team = 0; team < teamCount; team++) {
        own = &teams[team].own;
        allies = &teams[team].allies;
        for (i = 0; i < own->unitCount; i++) {
            for (j = 0; j < own->unitCount; j++) {
                if (i != j) {
                    unitAddPairing(own->unitIds[i], own->unitIds[j], 1);
                }
            }
        }
        for (i = 0; i < own->unitCount; i++) {
            for (j = 0; j < allies->unitCount; j++) {
                unitAddPairing(own->unitIds[i], allies->unitIds[j], 0);
            }
        }
    }
}
#else
INCLUDE_ASM("span_1000", aiBuildUnitPairings);
#endif
#include "shared/bt_span_1000_code_800e5328.h"
#include <ultra64.h>
#include "game/sys_80076000.h"




/* Clears five bytes and one word of a record: the bytes at 0x4..0x7, the word at
 * 0x8, and last the byte at 0x3.
 * sb fixes 0x3..0x7 as single bytes and sw fixes 0x8 as a 32-bit field. */



/**
 * Clear what a pairing says about its two units.
 * @param pair the pairing |
 */
inline void recordClearSixFields(UnitPairing *pair) {
    pair->flags[0] = 0;
    pair->flags[1] = 0;
    pair->flags[2] = 0;
    pair->flags[3] = 0;
    *(s32 *)&pair->value = 0;
    pair->state = 0;
}

/**
 * Set up the pairing of two units.
 * @param pair the pairing
 * @param first the lower unit number
 * @param second the higher unit number
 * @param connected nonzero when both are on the same side |
 */
void unitPairingInit(UnitPairing *pair, s32 first, s32 second, s32 connected)
{
    pair->first = first;
    pair->second = second;
    pair->connected = connected;
    pair->flags[0] = 0;
    pair->flags[1] = 0;
    pair->flags[2] = 0;
    pair->flags[3] = 0;
    pair->value = 0;
    pair->state = 0;
}

void unitResolveEncounter(s16, s16, f32);
#include "game/world_data.h"

/**
 * Whether a straight way leads from a point to a unit.
 * @param from the ground point
 * @param unit the unit
 * @return the cell the way ends in, or 0
 */
static inline u16 unitReachable(PointZX *from, CombatUnit *unit) {
    PointZX to;
    u32 path[128];

    to.x = unit->position[0];
    to.z = unit->position[2];
    historyInitBuffer((struct InlineBuffer *)path);
    return meshPathStepCell(path, (struct PolygonPoint *)from, (struct PolygonPoint *)&to, 1, 0);
}

/**
 * Bring a pairing up to date: how far apart the units are, whether they see each other, and what they do when their
 * ways cross.
 * @param pair the pairing |
 */
void aiPairingEvaluate(UnitPairing *pair) {
    CombatUnit *first = unitGetRecord(pair->first);
    CombatUnit *second = unitGetRecord(pair->second);
    u8 previous = pair->flags[1];
    PointZX a, b, to;
    u32 path[128];
    f32 distance, targets, toFirst, toSecond;
    f32 *firstTarget, *secondTarget;
    s32 near;

    recordClearSixFields(pair);
    if (!first->visible || !second->visible) {
        return;
    }
    a.x = first->position[0];
    a.z = first->position[2];
    b.x = second->position[0];
    b.z = second->position[2];
    distance = pointDistanceApprox(&a.z, &b.z);
    pair->value = distance;
    near = distance < historyDistanceLimit();
    pair->flags[0] = 1;
    pair->flags[2] = near;
    if (pair->connected && near) {
        firstTarget = first->selection.target;
        secondTarget = second->selection.target;
        if (firstTarget == NULL || secondTarget == NULL) {
            if (distance <= 400.0f && unitIsState2(first) && unitIsState2(second) && !(first->flags & 4) && !(second->flags & 4)) {
                if (firstTarget == NULL && secondTarget != NULL) {
                    unitResolveEncounter(pair->first, pair->second, distance);
                } else if (firstTarget != NULL && secondTarget == NULL) {
                    unitResolveEncounter(pair->second, pair->first, distance);
                }
            }
        } else {
            targets = pointDistanceApprox(firstTarget, secondTarget);
            toSecond = pointDistanceApprox(&a.z, secondTarget);
            toFirst = pointDistanceApprox(&b.z, firstTarget);
            if (unitIsState2(first) && unitIsState2(second) && !(first->flags & 4) && !(second->flags & 4)) {
                if (targets <= 400.0f || toSecond <= 400.0f || toFirst <= 400.0f || (previous && distance <= 400.0f)) {
                    pair->flags[1] = 1;
                    if (first->route.steering && second->route.steering) {
                        if (second->selection.mode == 8 && ((CombatUnit *)second->selection.link)->carriedBoxes) {
                            unitResolveEncounter(pair->first, pair->second, distance);
                        } else if (first->selection.mode == 8 && ((CombatUnit *)first->selection.link)->carriedBoxes) {
                            unitResolveEncounter(pair->second, pair->first, distance);
                        } else if (second->carriedBoxes) {
                            unitResolveEncounter(pair->first, pair->second, distance);
                        } else if (first->carriedBoxes) {
                            unitResolveEncounter(pair->second, pair->first, distance);
                        } else if (toSecond < toFirst) {
                            unitResolveEncounter(pair->second, pair->first, distance);
                        } else {
                            unitResolveEncounter(pair->first, pair->second, distance);
                        }
                    }
                }
            }
        }
    } else if (near) {
        to.x = second->position[0];
        to.z = second->position[2];
        historyInitBuffer((struct InlineBuffer *)path);
        if ((u16)meshPathStepCell(path, (struct PolygonPoint *)&a, (struct PolygonPoint *)&to, 1, 0)) {
            pair->flags[1] = 1;
        }
    }
}

void aiOpBoostParameter1002(void *arg0, s32 arg1) {
    CombatUnit *arg0Record = arg0;
    if (arg1 != 0) {
        aiSetParameter(arg0, 0x1002U, 1.0f);
        arg0Record->startTick = gameGetTick();
    }
}

/**
 * An effect as a turret.
 * @param effect the effect or NULL
 * @return the turret, or NULL for an effect of another kind
 */
static inline EffectKind1B *effectAsTurret(EffectHeader *effect) {
    if (effect == NULL || effect->kind != 0x1B) {
        return NULL;
    }
    return (EffectKind1B *)effect;
}

/**
 * Whether the effect a unit tracks is a turret that aims at a unit.
 * @param unit the unit that tracks the effect
 * @param id the unit number that may be the target
 * @return 1 when the turret aims at that unit
 */
static inline s32 unitTurretAimsAt(CombatUnit *unit, s16 id) {
    EffectKind1B *turret = effectAsTurret(unit->tracked);

    if (turret == NULL) {
        return 0;
    }
    return (u16)turret->targetUnit == id;
}

/**
 * Tell each active unit when a tracked turret starts or stops aiming at it.
 */
inline void aiSetParametersForActiveUnits(void) {
    CombatUnit *unit;
    s32 targeted;
    s16 i;

    for (i = 0; i < 20; i++) {
        unit = unitGetRecord(i);
        if (unit->visible) {
            targeted = unitTurretAimsAt(unit, i);
            if (targeted != unit->tracking) {
                if (targeted) {
                    aiSetParameter(unit, 0x1002, 1.0f);
                    unit->startTick = gameGetTick();
                    unit->tracking = 1;
                } else {
                    unit->tracked = NULL;
                    unit->tracking = 0;
                }
            }
        }
    }
}

#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_8007a470.h"
#include "shared/bt_span_1000_code_800e5328.h"
#include "shared/bt_unit.h"



static inline void clearUnitPairing(UnitPairing *p) {
    p->flags[0] = 0;
    p->flags[1] = 0;
    p->flags[2] = 0;
    p->flags[3] = 0;
    p->value = 0;
    p->state = 0;
}
static inline void restartPairedUnit(CombatUnit *unit) {
    aiSetParameter(unit, 0x1002, 1.0f);
    unit->startTick = gameGetTick();
}
void aiResetUnitPairings(s32 arg0, s32 arg1) {
    s16 i;
    u16 j;

    if (arg0 != 0) {
        i = 0;
        do {
            CombatUnit *unit = unitGetRecord(i);
            if (unit->visible != 0) {
                unit->route.steering = 1;
            }
            i++;
        } while (i < 20);
    }
    if (arg1 != 0) {
        i = 0;
        do {
            aiSetParameter(unitGetRecord(i), 0x1002, 0);
            i++;
        } while (i < 20);
    }
    j = 0;
    if (D_8033B448 != 0) {
        do {
            UnitPairing *p = &D_8033AAE8[j];
            if (p->connected != 0) {
                if (arg0 != 0) {
                    aiPairingEvaluate(p);
                }
            } else if (arg1 != 0) {
                CombatUnit *a = unitGetRecord(p->first);
                CombatUnit *b = unitGetRecord(p->second);
                if (a->visible == 0) {
                    clearUnitPairing(p);
                } else if (((a->flags & 4) && (b->flags & 4)) ||
                           (unitIsState1(a) != 0 && unitIsState1(b) != 0)) {
                    clearUnitPairing(p);
                    p->flags[0] = 1;
                    p->flags[3] = 1;
                } else {
                    aiPairingEvaluate(p);
                    if (p->flags[1] != 0) {
                        restartPairedUnit(a);
                        restartPairedUnit(b);
                    }
                }
            }
            j++;
        } while (j < D_8033B448);
    }
}

/**
 * The record of a pair of units.
 * @param first the unit number that owns the pair
 * @param second the other unit number
 * @return the record, or NULL for a unit with itself
 */
static inline UnitPairing *pairingOf(s16 first, s16 second) {
    if (first < second) {
        return &D_8033AAE8[D_auto_8033B450[first][second]];
    } else if (second < first) {
        return &D_8033AAE8[D_auto_8033B450[second][first]];
    } else {
        return NULL;
    }
}

/**
 * Find the living team mate that stands closest to a unit and keep its number.
 * @param id the unit number
 */
void aiFindClosestPairedUnit(s16 id) {
    CombatUnit *unit = unitGetRecord(id);
    AiGroup *group = &D_8033A980[playerGetRecord(unit->player)->team].own;
    s16 *ids = group->unitIds;
    s16 nearest = 0xFF;
    f32 best = 16000.0f;
    UnitPairing *pair;
    s16 other;
    u16 i;

    for (i = 0; i < group->unitCount; i++) {
        other = ids[i];
        if (id != other) {
            pair = pairingOf(id, other);
            if (pair->flags[0] && pair->value < best) {
                best = pair->value;
                nearest = other;
            }
        }
    }
    unit->nearestMember = nearest;
}
#include "shared/bt_unit.h"
#include "game/sys_80076000.h"
void aiUnitRunPathStep(CombatUnit *unit)
{
    f32 point[2];
    s32 flag;
    point[1] = unit->position[0];
    flag = 1;
    point[0] = unit->position[2];
    aiUnitSelectGoal(unit, &unit->selection.mode, point, &flag,
        aiParameterAddress(unit, 0x1004), aiParameterAddress(unit, 0x1005));
}

f32 floatGetConstant4E4();
#include "game/navigation_data.h"

/**
 * Bring the picked goal of a unit up to date, search the way to it when asked, and tell how near it is.
 * @param unit the unit
 * @param selection what the unit picked
 * @param point where the unit stands
 * @param repath nonzero to search the way again, cleared after the search, or NULL
 * @param urgency where the nearness goes, 1 for near
 * @param distance where the distance goes, 1 for 16000 |
 */
void aiUnitSelectGoal(CombatUnit *unit, TargetSelection *selection, f32 *point, s32 *repath, f32 *urgency, f32 *distance) {
    PointZX target;
    PointZX aim;
    f32 near = floatGetConstant4E4() * 0.5f;
    f32 length = 16000.0f;
    f32 step;
    s32 search = 0;

    if (repath != NULL) {
        search = *repath;
    }
    switch (selection->mode) {
    case 0:
        break;
    case 4:
        if (selection->unit != NULL && selection->link == ((EffectHeader *)selection->unit)->serial) {
            selection->target = &selection->point.z;
            length = pointDistanceApprox(point, selection->target);
        } else {
            selectionClear(&selection->mode);
        }
        break;
    case 1: {
        CombatUnit *other = selection->unit;
        UnitPairing *pair = (UnitPairing *)selection->link;

        if (other->visible && pair->flags[1] && unitIsIdleLongEnough(other)) {
            selection->target[1] = other->position[0];
            selection->target[0] = other->position[2];
            length = pointDistanceApprox(point, selection->target);
        } else {
            selectionClear(&selection->mode);
        }
        break;
    }
    case 5: {
        CombatUnit *other = selection->unit;
        u8 *path = unit->path;

        if (other->visible) {
            if (search) {
                target.x = other->position[0];
                target.z = other->position[2];
                unit->pathFound = meshPathSearchRun(path, point, &target.z, unit);
                *repath = 0;
            }
            length = unit->route.distance;
        } else {
            selectionClear(&selection->mode);
        }
        break;
    }
    case 3:
        if (!unitCanReachTargetEffect(unit, selection->unit, selection->link)) {
            selectionClear(&selection->mode);
            unit->tracked = NULL;
        }
        break;
    case 9:
        if (unit->route.distance < 40.0f) {
            unitClearTurnStateFull(unit);
        } else {
            unitSetGoalPoint(unit, &selection->point.z);
            length = unit->route.distance;
        }
        break;
    case 8: {
        u8 *path = unit->path;
        f32 *goal = &selection->point.z;

        followSelectionUpdate(selection);
        if (search) {
            unit->pathFound = meshPathSearchRun(path, point, goal, unit);
            *repath = 0;
        }
        length = unit->route.distance;
        break;
    }
    case 6:
    case 12: {
        u8 *path = unit->path;
        f32 *goal = &selection->point.z;

        target.x = unit->position[0];
        target.z = unit->position[2];
        step = pointDistanceApprox(&target.z, goal);
        if (step < 500.0f && (step < 300.0f || ((U16HistoryQueue *)unit->path)->count == 1)) {
            unitSetGoalPoint(unit, NULL);
        } else if (search) {
            unit->pathFound = meshPathSearchRun(path, point, goal, unit);
            *repath = 0;
        }
        length = unit->route.distance;
        break;
    }
    case 7: {
        u8 *path = unit->path;
        f32 *goal = &selection->point.z;

        if (search) {
            unit->pathFound = meshPathSearchRun(path, point, goal, unit);
            *repath = 0;
        }
        length = unit->route.distance;
        break;
    }
    case 10: {
        CombatUnit *other = selection->unit;
        u8 *path = unit->path;

        if (!other->visible) {
            selectionClear(&selection->mode);
        } else if (other == unitGetRecord(D_8033B44A ? ((UnitPairing *)selection->link)->first : ((UnitPairing *)selection->link)->second)) {
            selection->target = NULL;
        } else {
            if (search) {
                aim.x = other->position[0];
                aim.z = other->position[2];
                meshPathBuildStraightRoute((U16HistoryQueue *)path, point, &aim.z);
                *repath = 0;
            }
            length = unit->route.distance;
        }
        break;
    }
    }
    if (length <= near) {
        *urgency = 1.0f;
    } else {
        *urgency = near / length;
    }
    *distance = length / 16000.0f;
}
#include "shared/bt_unit.h"
#include "game/sys_80076000.h"
void aiUnitRunDualPathStep(CombatUnit *unit, s32 *flags)
{
    f32 point[2];
    point[1] = unit->position[0];
    point[0] = unit->position[2];
    aiUnitSelectGoal(unit, &unit->selection.mode, point, flags,
        aiParameterAddress(unit, 0x1004), aiParameterAddress(unit, 0x1005));
    aiUnitSelectGoal(unit, &unit->secondary.mode, point, 0,
        aiParameterAddress(unit, 0x1006), aiParameterAddress(unit, 0x1007));
}

void aiUpdateUnitStates(s32 unused0, s32 unused1, s32 *flags) {
    struct {
        f32 z;
        f32 x;
    } local;
    CombatUnit *unit;
    f32 *primary;
    f32 *secondary;
    f32 *otherPrimary;
    f32 *otherSecondary;
    s16 next;
    s16 i;
    s32 id;
    s32 now;
    s32 state;

    for (i = 0; i < 20; i++) {
        id = i;
        unit = unitGetRecord(id);
        if ((unit->visible == 0) || (unitIsState1(unit) != 0)) {
            if (id == D_801358B0) {
                D_801358B0 = (id + 1) % 20;
            }
        } else {
            if ((id == D_801358B0) && (*flags != 0)) {
                local.x = unit->position[0];
                local.z = unit->position[2];
                primary = aiParameterAddress(unit, 0x1004);
                aiUnitSelectGoal(unit, &unit->selection.mode, &local.z, flags, primary, aiParameterAddress(unit, 0x1005));
                secondary = aiParameterAddress(unit, 0x1006);
                aiUnitSelectGoal(unit, &unit->secondary.mode, &local.z, NULL, secondary, aiParameterAddress(unit, 0x1007));
                next = (D_801358B0 + 1) % 20;
                D_801358B0 = next;
                state = unit->selection.mode;
                if ((u32)state >= 10) {
                    goto clear;
                } else {
                    if ((u32)state < 8) {
                        unit->strandedUntil = 0;
                        goto finish;
                    }
                    if (unit->secondary.mode == 0) {
                        goto update;
                    }
                }
clear:
                unit->strandedUntil = 0;
                goto finish;
update:
                if (unit->strandedUntil == 0) {
                    now = gameGetTick();
                    unit->strandedUntil = now + gameSecondsToTicks(20.0f);
                    goto finish;
                }
                if (unit->strandedUntil < gameGetTick()) {
                    unitAwardKill(unit);
                } else {
                    goto finish;
                }
            } else {
                local.x = unit->position[0];
                local.z = unit->position[2];
                otherPrimary = aiParameterAddress(unit, 0x1004);
                aiUnitSelectGoal(unit, &unit->selection.mode, &local.z, NULL, otherPrimary, aiParameterAddress(unit, 0x1005));
                otherSecondary = aiParameterAddress(unit, 0x1006);
                aiUnitSelectGoal(unit, &unit->secondary.mode, &local.z, NULL, otherSecondary, aiParameterAddress(unit, 0x1007));
            }
finish:
            aiFindClosestPairedUnit(i);
        }
    }
}
#include "game/sys_80076000.h"
#include "shared/bt_ai_team.h"
#include "span_1000/code_8008f4ec.h"

EffectKind0B *aiSpawnEffectKind0B(u16 id, AiTeam *arg)
{
    EffectKind0B *effect;

    if (value80137900Get() != 0) {
        return 0;
    }
    effect = effectAllocate(1, 0xB, 0x10);
    if (effect == 0) {
        return 0;
    }
    aiBuildUnitPairings(id, arg);
    D_8033B44A = 1;
    D_8033B44C = 0;
    D_8033AAE0 = 0;
    effect->active = 1;
    return effect;
}

/**
 * Do one step of the computer players each frame: refresh the pairs of units, the tracked turrets, the players and
 * the unit states in turn.
 * @param arg0 the effect that runs the step
 * @param arg1 gets 2 when that effect ends
 */
void aiUpdateFrame(void *arg0, s32 *arg1) {
    EffectKind0B *effect = arg0;
    s32 newRound;

    if (effect->active == 2) {
        *arg1 = 2;
    }
    if (D_8033AAE0 > 0) {
        D_8033AAE0--;
    } else {
        D_8033AAE0 = 500;
        D_8033B44A = (u8)D_8033B44A == 0;
    }
    switch (D_auto_8033B5E0) {
    case 0:
        aiResetUnitPairings(1, 0);
        D_auto_8033B5E0++;
        break;
    case 1:
        aiResetUnitPairings(0, 1);
        aiSetParametersForActiveUnits();
        D_auto_8033B5E0++;
        break;
    case 2:
        aiTickAllPlayers();
        D_auto_8033B5E0++;
        break;
    case 3:
        if (D_8033B44C > 0) {
            newRound = 0;
            D_8033B44C--;
        } else {
            newRound = 1;
            D_8033B44C = 3;
        }
        aiUpdateUnitStates(D_auto_80135894, D_8033A980, &newRound);
        D_auto_8033B5E0 = 0;
        break;
    }
}
#include "game/sys_80076000.h"
#include "shared/bt_player.h"
s32 aiOpSelectObjectiveForOwner(struct AiUnitContext *context)
{
    PlayerRecord *player = context->player;
    unitSelectionInit(context->selection, context->unitId, player->objectiveId, 1);
    return -1;
}

#include "game/sys_80076000.h"

s32 aiOpSelectObjectiveFromContext(struct AiUnitContext *arg0) {
    unitSelectionInit(arg0->selection, arg0->unitId, arg0->playerId, 1);
    return -1;
}

s32 aiOpApplyLookup(s32 arg0) {
    s16 temp_v0;

    temp_v0 = aiResolveUnitTracking(arg0, &D_auto_80135860, 0);
    if (temp_v0 != 0xFF) {
        targetSelectUnitMode5((*(s32 *)((u8 *)(arg0) + 0xC)), (*(s16 *)((u8 *)(arg0) + 0x18)), temp_v0);
    }
    return -1;
}

s32 aiOpSelectTargetFromUnit(void *arg0) {
    AiUnitContext *context = arg0;
    targetSelectUnitMode10(context->selection, context->unitId, teamSelectLowestPairing(arg0));
    return -1;
}

#include "shared/bt_span_1000_code_800e5328.h"

s32 aiOpDoNothing6A70(void) {
    return -1;
}

s32 aiOpSetSegmentToOrigin(struct AiUnitContext *context) {
    f32 point[2];

    point[1] = 0.0f;
    point[0] = 0.0f;
    selectionSetSegment(context->selection, &((PlayerRecord *)context->player)->originZ, point);
    return -1;
}

s32 aiOpResetSelectionPath(struct AiUnitContext *context) {
    selectionClear(context->selection);
    if (context->paramCount == 1 && context->params[0] > 0.0f) {
        historyTruncate(&((SelectionPath *)context->selection)->history, 0);
    }
    return -1;
}

#include "game/sys_80076000.h"

s32 aiOpUpdateSelectionOffset18(struct AiUnitContext *arg0) {
    selectionSetNearestShot(&arg0->selection[1], arg0->unitId);
    return -1;
}

s32 aiOpApplyLookupAlt(s32 arg0) {
    s32 sp10;
    s16 temp_v0;

    temp_v0 = aiResolveUnitTracking(arg0, &D_80135878, &sp10);
    if (temp_v0 == 0xFF) {
        if (sp10 != 0) {
            targetFillFromObject((*(s32 *)((u8 *)(arg0) + 0xC)) + 0x18, (*(s32 *)((u8 *)(arg0) + 8)));
            return -1;
        }

        return -1;
    }
    targetSelectUnitWithPoint((*(s32 *)((u8 *)(arg0) + 0xC)) + 0x18, (*(s16 *)((u8 *)(arg0) + 0x18)), temp_v0);
    return -1;
}
#include "game/ai_commands.h"

s32 aiOpSelectObjectiveFromCommand(struct AiUnitContext *context) {
    PlayerRecord *player = context->player;
    TargetSelection *secondary = &context->selection[1];

    unitSelectionInit(secondary, context->unitId, player->objectiveId, 0);
    return -1;
}
#include "shared/bt_span_1000_code_800e21e4.h"

s32 aiOpClearSelection(struct AiUnitContext *context) {
    TargetSelection *secondary = &context->selection[1];

    selectionClear(secondary);
    return -1;
}
