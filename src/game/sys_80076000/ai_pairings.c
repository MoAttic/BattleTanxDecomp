#include "game/unit_actions.h"
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800e9538.h"
#include "span_1000/code_8008f4ec.h"
#include "game/ai_commands.h"
#include "span_1000/code_800e21e4.h"
#include <ultra64.h>
#include "game/ai_commands.h"
#include "game/mapped_calls.h"
#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_8007a470.h"
#include "shared/bt_span_1000_code_800e21e4.h"
#include "span_1000/code_80097038.h"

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
static void unitAddPairing(s16 a, s16 b, u8 connected) {
    s16 first = a < b ? a : b;
    s16 second = a < b ? b : a;
    u8 *index = &D_auto_8033B450[first][second];

    if (*index == 0xFF) {
        *index = D_8033B448;
        unitPairingInit(&D_8033AAE8[*index], first, second, connected);
        D_8033B448++;
    }
}

void aiBuildUnitPairings(u16 teamCount, AiTeam *teams) {
    CombatUnit *unit;
    AiGroup *own, *allies;
    s32 i, j, team;

    D_auto_8033B5E0 = 0;
    D_8033B448 = 0;
    for (i = 0; i < 20; i++) {
        unit = unitGetRecord(i);
        unit->rosterIndex = i;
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
#include "span_1000/code_800e5328.h"
#include "game/sys_80076000.h"

struct Rec;



/* Clears five bytes and one word of a record: the bytes at 0x4..0x7, the word at
 * 0x8, and last the byte at 0x3.
 * sb fixes 0x3..0x7 as single bytes and sw fixes 0x8 as a 32-bit field. */



void recordClearSixFields(struct Rec *r) {
    r->b = 0;
    r->c = 0;
    r->d = 0;
    r->e = 0;
    r->f = 0;
    r->a = 0;
}

void unitPairingInit(UnitPairing *pair, u8 first, u8 second, u8 connected)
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

#ifdef NON_MATCHING
void unitResolveEncounter(s16, s16, f32);
#include "game/world_data.h"

void aiPairingEvaluate(void *pairing) {
    UnitPairing *pair = pairing;
    CombatUnit *first = unitGetRecord(pair->first);
    CombatUnit *second = unitGetRecord(pair->second);
    u8 previous = pair->flags[1];
    f32 a[2], b[2];
    f32 distance, targets, toFirst, toSecond;
    u32 path[128];
    s32 reverse;

    pair->flags[0] = pair->flags[1] = pair->flags[2] = pair->flags[3] = 0;
    pair->value = 0.0f;
    pair->state = 0;
    if (!first->visible || !second->visible) return;
    a[0] = first->position[2];
    a[1] = first->position[0];
    b[0] = second->position[2];
    b[1] = second->position[0];
    distance = pointDistanceApprox(a, b);
    pair->value = distance;
    pair->flags[0] = 1;
    pair->flags[2] = distance < historyDistanceLimit();
    if (!pair->flags[2]) return;
    if (!pair->connected) {
        historyInitBuffer((struct InlineBuffer *)path);
        pair->flags[1] = (u16)meshPathStepCell(path, a, b, 1, 0) != 0;
        return;
    }

    if (!first->selection.target || !second->selection.target) {
        if (distance > D_80074650 || !unitIsState2(first) || !unitIsState2(second)) return;
        if ((first->flags | second->flags) & 4) return;
        if (!first->selection.target && !second->selection.target) return;
        reverse = first->selection.target != NULL;
    } else {
        targets = pointDistanceApprox(first->selection.target, second->selection.target);
        toSecond = pointDistanceApprox(a, second->selection.target);
        toFirst = pointDistanceApprox(b, first->selection.target);
        if (!unitIsState2(first) || !unitIsState2(second)) return;
        if ((first->flags | second->flags) & 4) return;
        if (targets > D_auto_80074654 && toSecond > D_auto_80074654 &&
            toFirst > D_auto_80074654 && (!previous || distance > D_auto_80074654)) return;
        pair->flags[1] = 1;
        if (!first->route.steering || !second->route.steering) return;
        if (second->selection.mode == 8 && ((CombatUnit *)second->selection.link)->carriedBoxes) {
            reverse = 0;
        } else if (first->selection.mode == 8 && ((CombatUnit *)first->selection.link)->carriedBoxes) {
            reverse = 1;
        } else {
            reverse = !second->carriedBoxes && (first->carriedBoxes || toSecond < toFirst);
        }
    }
    if (reverse) unitResolveEncounter(pair->second, pair->first, distance);
    else unitResolveEncounter(pair->first, pair->second, distance);
}
#else
INCLUDE_ASM("span_1000", aiPairingEvaluate);
#endif

typedef struct Record800E5A70A {
    u8 reserved00[0x364];
    s32 value364;
} Record800E5A70A;

void aiOpBoostParameter1002(void *arg0, s32 arg1) {
    Record800E5A70A *arg0Record = arg0;
    if (arg1 != 0) {
        aiSetParameter(arg0, 0x1002U, 1.0f);
        arg0Record->value364 = gameGetTick();
    }
}

#ifdef NON_MATCHING
typedef struct Record800E5AB0A {
    u8 reserved00[0x1];
    u8 value01;
    u8 reserved02[0x34A];
    void *value34C;
    u8 reserved350[0x8];
    u8 value358;
    u8 reserved359[0xB];
    s32 value364;
} Record800E5AB0A;

typedef struct Record800E5AB0B {
    u8 reserved00[0x8];
    s32 value08;
} Record800E5AB0B;

typedef struct Record800E5AB0C {
    u8 reserved00[0x2E];
    u16 value2E;
} Record800E5AB0C;

void aiSetParametersForActiveUnits(void) {
    s16 temp_v0;
    s16 var_s1;
    s32 var_a0;
    s32 var_v1;
    Record800E5AB0A *temp_v0_2;
    Record800E5AB0B *temp_v1;
    Record800E5AB0C *var_v0;

    var_s1 = 0;
    var_a0 = var_s1 << 0x10;
    do {
        temp_v0_2 = unitGetRecord(var_a0 >> 0x10);
        if (temp_v0_2->value01 != 0) {
            temp_v1 = temp_v0_2->value34C;
            var_v0 = NULL;
            if (temp_v1 != NULL) {
                var_v0 = NULL;
                if (temp_v1->value08 == 0x1B) {
                    var_v0 = temp_v1;
                }
            }
            var_v1 = 0;
            if (var_v0 != NULL) {
                var_v1 = var_v0->value2E == var_s1;
            }
            if (var_v1 != temp_v0_2->value358) {
                if (var_v1 != 0) {
                    aiSetParameter(temp_v0_2, 0x1002U, 1.0f);
                    temp_v0_2->value364 = gameGetTick();
                    temp_v0_2->value358 = 1U;
                } else {
                    temp_v0_2->value34C = NULL;
                    temp_v0_2->value358 = 0U;
                }
            }
        }
        temp_v0 = var_s1 + 1;
        var_s1 = temp_v0;
        var_a0 = var_s1 << 0x10;
    } while (temp_v0 < 0x14);
}
#else
INCLUDE_ASM("span_1000", aiSetParametersForActiveUnits);
#endif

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

#ifdef NON_MATCHING
void aiFindClosestPairedUnit(s32 id) {
    CombatUnit *unit = unitGetRecord((s16)id);
    AiGroup *group = &D_8033A980[playerGetRecord(unit->player)->team].own;
    f32 best = D_80074658;
    u8 nearest = 0xFF;
    UnitPairing *pair;
    s32 i;
    s16 other;

    for (i = 0; i < group->unitCount; i++) {
        other = group->unitIds[i];
        if (other != (s16)id) {
            pair = unitFindPairing(id, other);
            if (pair->flags[0] && pair->value < best) {
                best = pair->value;
                nearest = other;
            }
        }
    }
    unit->nearestMember = nearest;
}
#else
INCLUDE_ASM("span_1000", aiFindClosestPairedUnit);
#endif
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

#ifdef NON_MATCHING
s8 meshPathSearchRun(u8 *, f32 *, f32 *, CombatUnit *);
f32 floatGetConstant4E4();
#include "game/navigation_data.h"

void aiUnitSelectGoal(CombatUnit *unit, void *command, f32 *point, s32 *flags, f32 *a, f32 *b) {
    struct {
        f32 sp10;
        f32 sp14;
        f32 sp18;
        f32 sp1C;
        u8 tail[32];
    } local;
    f32 *temp_s2;
    f32 *var_a1;
    f32 temp_f0;
    f32 temp_f22;
    f32 var_f20;
    s32 var_s3;
    u32 temp_v1;
    u8 var_a0;
    void *temp_s1;
    void *temp_s2_2;
    void *temp_v0;
    void *temp_v1_2;

    var_f20 = D_auto_80074660;
    var_s3 = 0;
    temp_f22 = floatGetConstant4E4() * D_8007465C;
    if (flags != NULL) {
        var_s3 = *flags;
    }
    temp_v1 = (*(u32 *)((u8 *)(command) + 0));
    switch (temp_v1) {
    case 4:
        temp_v0 = (*(void **)((u8 *)(command) + 0x10));
        if ((temp_v0 != NULL) && (var_a1 = command + 8, ((*(void **)((u8 *)(command) + 0x14)) == (*(s32 *)((u8 *)(temp_v0) + 4))))) {
            (*(f32 **)((u8 *)(command) + 4)) = var_a1;
block_11:
            var_f20 = pointDistanceApprox(point, var_a1);
        } else {
block_31:
            selectionClear((s32 *) command);
        }
        break;
    case 1:
        temp_s1 = (*(void **)((u8 *)(command) + 0x10));
        if (((*(u8 *)((u8 *)(temp_s1) + 1)) != 0) && ((*(u8 *)((u8 *)((*(void **)((u8 *)(command) + 0x14))) + 5)) != 0) && (unitIsIdleLongEnough(temp_s1) != 0)) {
            (*(f32 *)((u8 *)((*(f32 **)((u8 *)(command) + 4))) + 4)) = (f32) (*(f32 *)((u8 *)(temp_s1) + 0x24));
            (*(f32 *)((u8 *)((*(f32 **)((u8 *)(command) + 4))) + 0)) = (*(f32 *)((u8 *)(temp_s1) + 0x2C));
            var_a1 = (*(f32 **)((u8 *)(command) + 4));
            goto block_11;
        }
        goto block_31;
    case 5:
        temp_v1_2 = (*(void **)((u8 *)(command) + 0x10));
        if ((*(u8 *)((u8 *)(temp_v1_2) + 1)) != 0) {
            if (var_s3 != 0) {
                local.sp14 = (*(f32 *)((u8 *)(temp_v1_2) + 0x24));
                local.sp10 = (*(f32 *)((u8 *)(temp_v1_2) + 0x2C));
                (*(s8 *)((u8 *)(unit) + 0x35B)) = meshPathSearchRun(unit->path, point, &local.sp10, unit);
block_39:
                *flags = 0;
            }
block_40:
            var_f20 = (*(f32 *)((u8 *)(unit) + 0x33C));
        } else {
            goto block_31;
        }
        break;
    case 3:
        if (unitCanReachTargetEffect(unit, (*(void **)((u8 *)(command) + 0x10)), (*(void **)((u8 *)(command) + 0x14))) == 0) {
            selectionClear((s32 *) command);
            unit->tracked = NULL;
        }
        break;
    case 9:
        if ((*(f32 *)((u8 *)(unit) + 0x33C)) < D_auto_8007469C) {
            unitClearTurnStateFull(unit);
        } else {
            unitSetGoalPoint(unit, command + 8);
            goto block_40;
        }
        break;
    case 8:
        followSelectionUpdate(command);
        if (var_s3 != 0) {
            (*(s8 *)((u8 *)(unit) + 0x35B)) = meshPathSearchRun(unit->path, point, command + 8, unit);
            goto block_39;
        }
        goto block_40;
    case 6:
    case 12:
        local.sp14 = unit->position[0];
        temp_s2 = command + 8;
        local.sp10 = unit->position[2];
        temp_f0 = pointDistanceApprox(&local.sp10, temp_s2);
        if ((temp_f0 < D_auto_800746A0) && ((temp_f0 < D_auto_800746A4) || ((*(u16 *)((u8 *)(unit) + 0x13C)) == 1))) {
            unitSetGoalPoint(unit, NULL);
        } else if (var_s3 != 0) {
            (*(s8 *)((u8 *)(unit) + 0x35B)) = meshPathSearchRun(unit->path, point, temp_s2, unit);
            goto block_39;
        }
        goto block_40;
    case 7:
        if (var_s3 != 0) {
            (*(s8 *)((u8 *)(unit) + 0x35B)) = meshPathSearchRun(unit->path, point, command + 8, unit);
            goto block_39;
        }
        goto block_40;
    case 10:
        temp_s2_2 = (*(void **)((u8 *)(command) + 0x10));
        if ((*(u8 *)((u8 *)(temp_s2_2) + 1)) == 0) {
            goto block_31;
        }
        if ((u8) D_8033B44A != 0) {
            var_a0 = (*(u8 *)((u8 *)((*(void **)((u8 *)(command) + 0x14))) + 0));
        } else {
            var_a0 = (*(u8 *)((u8 *)((*(void **)((u8 *)(command) + 0x14))) + 1));
        }
        if (temp_s2_2 == unitGetRecord(var_a0)) {
            (*(f32 **)((u8 *)(command) + 4)) = NULL;
        } else {
            if (var_s3 != 0) {
                local.sp1C = (*(f32 *)((u8 *)(temp_s2_2) + 0x24));
                local.sp18 = (*(f32 *)((u8 *)(temp_s2_2) + 0x2C));
                meshPathBuildStraightRoute(unit->path, point, &local.sp18);
                goto block_39;
            }
            goto block_40;
        }
        break;
    }
    if (!(var_f20 <= temp_f22)) {
        *a = temp_f22 / var_f20;
    } else {
        *a = D_auto_800746A8;
    }
    *b = var_f20 / D_auto_800746AC;
}
#else
INCLUDE_ASM("span_1000", aiUnitSelectGoal);
#endif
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
                    unit->strandedUntil = now + gameSecondsToTicks(D_800746B0);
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

#ifdef NON_MATCHING
void aiUpdateFrame(void *arg0, s32 *arg1) {
    struct {
        s32 sp10;
        u8 reserved14[0x14];
    } local;
    s16 temp_v0;
    s16 var_s1;
    s16 var_v0_2;
    s32 temp_v1;
    s32 var_a0;
    s32 var_v1;
    void *temp_v0_2;
    void *temp_v1_2;
    void *var_v0;

    temp_v1 = (*(s32 *)((u8 *)(arg0) + 0xC));
    if (temp_v1 == 2) {
        *arg1 = temp_v1;
    }
    if (D_8033AAE0 > 0) {
        D_8033AAE0 -= 1;
    } else {
        D_8033AAE0 = 0x1F4;
        D_8033B44A = (u8) D_8033B44A == 0;
    }
    switch (D_auto_8033B5E0) {
    case 0:
        aiResetUnitPairings(1, 0);
block_29:
        D_auto_8033B5E0 = (u16) D_auto_8033B5E0 + 1;
        return;
    case 1:
        aiResetUnitPairings(0, 1);
        var_s1 = 0;
        var_a0 = 0 << 0x10;
        do {
            temp_v0_2 = unitGetRecord(var_a0 >> 0x10);
            if ((*(u8 *)((u8 *)(temp_v0_2) + 1)) != 0) {
                temp_v1_2 = (*(void **)((u8 *)(temp_v0_2) + 0x34C));
                var_v0 = NULL;
                if (temp_v1_2 != NULL) {
                    var_v0 = NULL;
                    if ((*(s32 *)((u8 *)(temp_v1_2) + 8)) == 0x1B) {
                        var_v0 = temp_v1_2;
                    }
                }
                var_v1 = 0;
                if (var_v0 != NULL) {
                    var_v1 = (*(u16 *)((u8 *)(var_v0) + 0x2E)) == var_s1;
                }
                if (var_v1 != (*(u8 *)((u8 *)(temp_v0_2) + 0x358))) {
                    if (var_v1 != 0) {
                        aiSetParameter(temp_v0_2, 0x1002U, 1.0f);
                        (*(s32 *)((u8 *)(temp_v0_2) + 0x364)) = gameGetTick();
                        (*(u8 *)((u8 *)(temp_v0_2) + 0x358)) = 1U;
                    } else {
                        (*(void **)((u8 *)(temp_v0_2) + 0x34C)) = NULL;
                        (*(u8 *)((u8 *)(temp_v0_2) + 0x358)) = 0U;
                    }
                }
            }
            temp_v0 = var_s1 + 1;
            var_s1 = temp_v0;
            var_a0 = var_s1 << 0x10;
        } while (temp_v0 < 0x14);
        goto block_29;
    case 2:
        aiTickAllPlayers();
        goto block_29;
    case 3:
        if (D_8033B44C > 0) {
            var_v0_2 = D_8033B44C - 1;
            local.sp10 = 0;
        } else {
            var_v0_2 = 3;
            local.sp10 = 1;
        }
        D_8033B44C = var_v0_2;
        aiUpdateUnitStates(D_auto_80135894, D_8033A980, &local.sp10);
        D_auto_8033B5E0 = 0;
        return;
    }
}
#else
INCLUDE_ASM("span_1000", aiUpdateFrame);
#endif
#include "game/sys_80076000.h"
#include "shared/bt_player.h"
#include "span_1000/code_800e9538.h"
s32 aiOpSelectObjectiveForOwner(struct AiUnitContext *context)
{
    PlayerRecord *player = context->player;
    unitSelectionInit(context->selection, context->unitId, player->objectiveId, 1);
    return -1;
}

#include "game/sys_80076000.h"
#include "span_1000/code_800e9538.h"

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
#include "span_1000/code_800e9538.h"

s32 aiOpUpdateSelectionOffset18(struct AiUnitContext *arg0) {
    selectionSetNearestShot(&arg0->selection[1], arg0->unitId);
    return -1;
}

s32 aiOpApplyLookupAlt(s32 arg0) {
    struct {
        s32 sp10;
        u8 reserved14[0x4];
    } local;
    s16 temp_v0;

    temp_v0 = aiResolveUnitTracking(arg0, &D_80135878, &local.sp10);
    if (temp_v0 == 0xFF) {
        if (local.sp10 != 0) {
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
