#include "game/unit_actions.h"
#include "game/navigation_calls.h"
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800e9538.h"
#include "shared/bt_span_1000_code_800f29f0.h"
#include "shared/bt_span_1000_code_800e0b00.h"
#include "span_1000/code_8008f4ec.h"
#include "include_asm.h"

f32 unitDistanceToPoint(CombatUnit *unit, f32 *point) {
    f32 offset[2];
    f32 x = unit->position[0] - point[1];
    f32 z;

    if (!(x > 0.0f)) {
        x = -x;
    }
    offset[1] = x;
    z = unit->position[2] - point[0];
    if (!(z > 0.0f)) {
        z = -z;
    }
    offset[0] = z;
    return vectorLengthApprox(offset);
}
#include "span_1000/code_800dda08.h"

typedef struct NavigationItem {
    EffectHeader header;
    PointZX point;
    s32 value14, state, value1C;
    u8 disabled;
} NavigationItem;


NavigationItem *unitFindNearestItemKind3(CombatUnit *unit) {
    union {
        InlineBuffer header;
        u8 storage[0x200];
    } buffer;
    NavigationItem *best = NULL;
    NavigationItem *item;
    f32 distance = D_800744D0;
    f32 current;
    f32 point[2];
    s16 id;
    u16 cell;

    historyInitBuffer(&buffer.header);
    point[1] = unit->position[0];
    point[0] = unit->position[2];
    for (id = D_803B8240; id != -1; id = D_803B8248[id].next) {
        item = (NavigationItem *)D_803B8248[id].owner;
        if (item && item->header.kind == 3 && !item->state && !item->disabled) {
            current = pointDistanceApprox(point, &item->point.z);
            if (!(distance <= current)) {
                cell = meshPathHistoryRebuild(&buffer.header, &item->point);
                if (cell && !(u8)byteAnd(meshCellEnabled(cell), 3)) {
                    best = item;
                    distance = current;
                }
            }
        }
    }
    return best;
}

void *unitFindNearestShotKind1A(CombatUnit *unit) {
    ShotEffect *nearest = NULL;
    ShotEffect *shot;
    f32 best = 16000.0f;
    f32 distance;
    s16 id;

    for (id = D_803B8240; id != -1; id = D_803B8248[id].next) {
        shot = (ShotEffect *)D_803B8248[id].owner;
        if (shot && shot->header.kind == 0x1A && !shot->alternate) {
            distance = positionDistanceApprox(unit->position, shot->position);
            if (!(800.0f <= distance) && !(best <= distance)) {
                nearest = shot;
                best = distance;
            }
        }
    }
    return nearest;
}

INCLUDE_ASM("span_1000", func_800E1D34);

#ifdef NON_MATCHING
#include <ultra64.h>
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_800e0b00.h"
#include "span_1000/code_80097038.h"

typedef struct Record800E1D40A {
    u8 reserved00[0x9C];
    s32 value9C;
    u8 reservedA0[0x2A4];
    u16 value344;
    u8 reserved346[0x2];
    u8 value348;
} Record800E1D40A;

typedef struct Record800E1D40B {
    s32 value00;
    f32 *value04;
    u8 reserved08[0x9];
    u8 value11;
} Record800E1D40B;

typedef struct Record800E1D40C {
    u8 reserved00[0x8];
    f32 value08;
    f32 value0C;
    s16 value10;
    s16 value12;
    s8 value14;
    s8 value15;
    u8 value16;
} Record800E1D40C;

f32 aiPathHistoryTrimByDistance(void *arg0, void *arg1, f32 *arg2) {
    Record800E1D40A *arg0Record = arg0;
    Record800E1D40B *arg1Record = arg1;
    f32 *temp_s1;
    s16 temp_v0;
    s32 temp_s0;
    s32 temp_s0_2;
    s32 var_a1;
    s32 var_a2;
    s32 var_v1;

    temp_s0 = arg0 + 0x134;
    temp_s1 = arg0 + 0x334;
    if (arg0Record->value9C != 0) {
        var_a1 = 0;
        if (arg1Record->value00 == 8) {
            var_a1 = arg1Record->value11 != 0;
        }
        var_a2 = 0;
        if ((arg0Record->value344 != 0) || (arg0Record->value348 != 0)) {
            var_a2 = 1;
        }
        var_v1 = 1;
        if (!(((Record800E1D40C *)temp_s1)->value0C < 0.0f)) {
            var_v1 = 0;
        }
        if (var_a2 & (var_a1 == 0)) {
            if (var_v1 == 0) {
                if (((Record800E1D40C *)temp_s1)->value16 == 0) {
                    arg1Record->value04 = temp_s1;
                } else if (D_800744E0 < ((Record800E1D40C *)temp_s1)->value08) {
                    arg1Record->value04 = temp_s1;
                } else {
                    goto block_16;
                }
            } else {
                ((Record800E1D40C *)temp_s1)->value15 = 1;
                arg1Record->value04 = temp_s1;
            }
        } else {
block_16:
            if (var_a1 != 0) {
                arg1Record->value11 = 0U;
            }
            arg1Record->value04 = NULL;
            ((Record800E1D40C *)temp_s1)->value14 = 0;
            ((Record800E1D40C *)temp_s1)->value15 = 0;
            ((Record800E1D40C *)temp_s1)->value10 = 0;
            if ((var_a2 == 0) || (historyQueueDropOldest(temp_s0, 1) != 0)) {
                temp_v0 = historyAt(temp_s0, 0);
                temp_s0_2 = temp_v0 & 0xFFFF;
                if (temp_s0_2 != 0) {
                    meshEdgeMidpointPoint(temp_s0_2, temp_s1);
                    arg1Record->value04 = temp_s1;
                    ((Record800E1D40C *)temp_s1)->value08 = pointDistanceApprox(arg2, temp_s1);
                    ((Record800E1D40C *)temp_s1)->value10 = temp_v0;
                    ((Record800E1D40C *)temp_s1)->value12 = (s16) ((temp_v0 & 0xFFFF) / 3);
                }
            }
        }
    }
    return 0.0f;
}
#else
INCLUDE_ASM("span_1000", aiPathHistoryTrimByDistance);
#endif

#include <ultra64.h>
#include "game/sys_80076000.h"


f32 floatGetConstant4E4(void) {
    return D_800744E4;
}

#include "game/ai_commands.h"

void searchResultReset(SearchResult *result) {
    result->value = 0;
    result->point.x = 0.0f;
    result->point.z = 0.0f;
    result->first = 0;
    result->second = 0;
    result->flags = 0;
    result->kind = 0;
    result->active = 1;
    result->distance = D_800744E8;
}

void unitResolveEncounter(s16 firstId, s16 secondId, f32 distance) {
    s32 state;
    CombatUnit *first;
    CombatUnit *second;

    first = unitGetRecord(firstId);
    second = unitGetRecord(secondId);
    state = second->selection.mode;
    if (state == 9) {
        unitClearTurnStateFull(second);
        return;
    }
    if (state == 8) {
        if (distance < D_800744EC) {
            unitClearTurnStateFull(first);
        }
    } else if (first->selection.mode == 8) {
        if (distance < D_auto_800744F0) {
            if (first->selection.link != (u32)second) {
                unitAwardKill(first);
            } else {
                second->selection.target = 0;
                second->route.steering = 0;
            }
        }
    } else {
        if (D_auto_800744F4 < distance) {
            first->selection.target = 0;
            first->route.steering = 0;
            return;
        }
        if (*(u16 *)&second->route.stallTicks != 0) {
            followSelectionInit(&first->selection.mode, firstId, secondId);
            second->selection.target = 0;
            second->route.steering = 0;
        }
    }
}

#include "shared/bt_span_1000_code_800e0b00.h"
#include "shared/bt_records.h"
#include "shared/bt_externs.h"

void unitSetGoalPoint(CombatUnit *unit, f32 *point)
{
    RouteProgress *goal = &unit->route;
    f32 delta[2];
    f32 scale;

    if (point == 0) {
        if (&unit->selection.point.z == 0) {
            return;
        }
        delta[1] = unit->selection.point.x - unit->position[0];
        delta[0] = unit->selection.point.z - unit->position[2];
        scale = D_800744F8 / vectorLengthApprox(delta);
        goal->goal.x = unit->selection.point.x + delta[1] * scale;
        goal->goal.z = unit->selection.point.z + delta[0] * scale;
    } else {
        goal->goal.x = point[1];
        goal->goal.z = point[0];
    }
    goal->stallTicks = 0;
    goal->approaching = 1;
    goal->goalSet = 1;
}
s32 unitLineOfFireBlocked(CombatUnit *unit, f32 *target) {
    struct {
        f32 start[2];
        struct {
            u8 reserved[8];
            s32 kind;
            CombatUnit *unit;
        } *object;
        f32 contact[5];
    } query;

    if (!target) {
        return 0;
    }
    if (unit != NULL) {
        query.start[0] = unit->position[2];
        query.start[1] = unit->position[0];
        if (!spatialRayCast(query.start, target, 4, &query.object, unit->effect)
            || (u32)query.object < 4 || query.object->kind != 0
            || unitGetTeam(query.object->unit) != unitGetTeam(unit)) {
            return 1;
        }
    }
    return 0;
}
#include "shared/bt_span_1000_code_8007a470.h"
#include "game/sys_80076000.h"


f32 gameGetTickSeconds(void) {
    return (f32) gameGetTick() * D_80074500;
}

#ifdef NON_MATCHING
#include "game/navigation_data.h"

void aiProbeObstacleRays(CombatUnit *unit, DriveCommand *out, void *target) {
    struct {
        f32 start[2];
        u32 object;
        f32 contact[5];
    } query;
    CombatUnit *temp_a0;
    PlayerRecord *temp_s0;
    f32 temp_f20;
    f32 temp_f20_2;
    f32 temp_f20_3;
    f32 temp_f24;
    f32 temp_f4;
    f32 var_f20;
    f32 var_f22;
    f32 var_f2;
    s16 temp_v0;
    s32 temp_s2;
    s32 temp_v0_2;
    s32 var_s0;
    s32 var_s5;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v0_3;
    s32 var_v0_4;
    s32 primary;
    s32 secondary;

    secondary = 0;
    temp_s0 = playerGetRecord((u16) unit->player);
    temp_f4 = aiScoreElapsedSince(unit->obstacleTick);
    if (unit->kind == 2) {
        if (unit->flags & 4) {
            var_f2 = temp_s0->railFireRate;
        } else {
            var_f2 = temp_s0->offRailFireRate;
        }
    } else {
        var_f2 = temp_s0->aiFireRate;
    }
    var_s5 = 1;
    if (!(temp_f4 < ((var_f2 * D_80074504) / D_auto_80074508))) {
        var_s5 = 0;
    }
    if (((var_s5 == 0) || (unit->kind == 1)) && (target != 0)) {
        if (unit != 0) {
            query.start[0] = unit->position[2];
            query.start[1] = unit->position[0];
            if (!spatialRayCast(&query.start[0], target, 4, &query.object, unit->effect)
                || query.object < 4U || *(s32 *)(query.object + 8) != 0
                || unitGetTeam(*(CombatUnit **)(query.object + 12)) != unitGetTeam(unit)) {
                var_v0 = 1;
            } else {
                var_v0 = 0;
            }
        } else {
            var_v0 = 0;
        }
        if (var_v0 != 0) {
            primary = 0;
            if (gameStateModeIs3To6() == 0) {
                temp_s2 = unit->value374;
                var_f20 = D_auto_8007450C;
                var_s0 = 0;
                switch (temp_s2) {
                case 2:
                    var_f20 = D_auto_8007455C;
                    var_s0 = 4;
                    break;
                case 3:
                    var_f20 = D_auto_80074560;
                    var_s0 = 5;
                    break;
                case 7:
                    var_f20 = D_auto_80074564;
                    var_s0 = 0xB;
                    break;
                case 15:
                    var_f20 = D_auto_80074568;
                    var_s0 = 7;
                    break;
                case 19:
                    var_f20 = D_auto_8007456C;
                    var_s0 = 0xD;
                    break;
                case 9:
                    var_f20 = D_auto_80074570;
                    var_s0 = 0xC;
                    break;
                case 1:
                    var_s0 = 6;
                    var_f20 = D_auto_80074574;
                    break;
                }
                if (unit->flags & 4) {
                    var_f20 /= D_auto_80074578;
                }
                var_v0_2 = 1;
                if (!(randomFloatScaled(D_auto_8007457C) < var_f20)) {
                    var_v0_2 = 0;
                }
                if (var_v0_2 != 0) {
                    temp_v0 = unit->ammo[var_s0];
                    if ((temp_v0 == 0) && (temp_s2 != 1)) {
                        unit->ammo[var_s0] = temp_v0 + 1;
                    }
                    unit->specialWeapon = var_s0;
                    secondary = 1;
                } else {
                    goto block_50;
                }
            } else {
                temp_f20 = (*(f32 *)((u8 *)(gameGetCurrentState()) + 0x21C)) * D_auto_80074580 * D_auto_80074584;
                var_f22 = (f32) gameGetTick() / temp_f20;
                temp_f24 = D_auto_80074588;
                if (temp_f24 < var_f22) {
                    var_f22 = temp_f24;
                }
                if (unit->secondary.mode == 1) {
                    temp_a0 = unit->secondary.unit;
                    temp_s2 = (*(u8 *)((u8 *)(unit) + 0x15)) & 4;
                    var_s0 = (*(u8 *)((u8 *)(temp_a0) + 0x15)) & 4;
                    temp_v0_2 = unitIsState1(temp_a0) & 0xFF;
                    if (var_s0 != 0) {
                        if (temp_v0_2 == 0) {
                            temp_f20_2 = (var_f22 * D_auto_8007458C) + D_auto_80074590;
                            var_v0_3 = 1;
                            if (!(randomFloatScaled(temp_f24) < temp_f20_2)) {
                                var_v0_3 = 0;
                            }
                            if (var_v0_3 != 0) {
                                secondary = 1;
                                unit->specialWeapon = 5;
                                unit->ammo[5] = (u16) unit->ammo[5] + 1;
                            } else {
                                goto block_50;
                            }
                        } else {
                            goto block_50;
                        }
                    } else if (temp_s2 != 0) {
                        temp_f20_3 = (var_f22 * D_auto_80074594) + D_auto_80074598;
                        var_v0_4 = 1;
                        if (!(randomFloatScaled(temp_f24) < temp_f20_3)) {
                            var_v0_4 = 0;
                        }
                        if (var_v0_4 != 0) {
                            unit->specialWeapon = 0;
                            secondary = 1;
                        } else {
                            goto block_50;
                        }
                    } else {
                        goto block_50;
                    }
                } else {
block_50:
                    primary = 1;
                }
            }
            if (secondary & var_s5) {
                primary = 1;
                secondary = 0;
            }
            out->buttons[0] = primary;
            out->buttons[1] = primary;
            out->buttons[2] = secondary;
            out->buttons[3] = secondary;
            if ((var_s5 == 0) && ((secondary | primary) != 0)) {
                unit->obstacleTick = gameGetTick();
            }
        }
    }
}
#else
INCLUDE_ASM("span_1000", aiProbeObstacleRays);
#endif
#include <PR/abi.h>
#include "shared/bt_span_1000_code_800e21e4.h"
#include "shared/bt_unit.h"

              /* size 0x0 */

s32 unitSetMode16(CombatUnit *unit) {
    s32 value = 0x10;
    unit->collisionMask = value;
    return value;
}

              /* size 0x0 */

s32 unitSetMode128(CombatUnit *unit) {
    s32 value = 0x80;
    unit->collisionMask = value;
    return value;
}

s32 memberFlagBit5Clear(CombatUnit *member)
{
    return ((member->flags >> 5) ^ 1) & 1;
}
#include "span_1000/code_80097038.h"

s32 unitFindIndexInGroup(CombatUnit *unit) {
    s16 i;
    s32 start;

    start = unit->player * 5;
    for (i = start; i < start + 5; i++) {
        if (unit == unitGetRecord(i)) {
            return i;
        }
    }
    return 0xFF;
}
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

void unitSetEngageMode(CombatUnit *unit, u8 mode) {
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
#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_800e0b00.h"
#include "shared/bt_span_1000_code_800f29f0.h"
s32 angleIsBefore(u16 angle, u16 reference) {
    u16 delta;
    if (angle > reference) {
        delta = angle - reference;
        return delta < 0x8000;
    }
    delta = reference - angle;
    return delta > 0x8000;
}

u16 headingFromTo(f32 *from, f32 *to)
{
    f32 offset[2];
    f32 length;
    u16 heading;
    offset[1] = to[1] - from[1];
    offset[0] = to[0] - from[0];
    length = vectorLengthApprox(offset);
    offset[1] /= length;
    offset[0] /= length;
    if (offset[1] < 0.0f) {
        heading = -angleFromRadiansLookup(offset[0]);
    } else {
        heading = angleFromRadiansLookup(offset[0]);
    }
    return heading;
}

#include "game/sys_80076000.h"
s32 angleSignedDelta(s32 from, s32 to) {
    to -= from;
    if (to > 0) {
        if (to > 0x8000) {
            return to - 0xFFFF;
        }
        return to;
    }
    if (to < -0x8000) {
        return to + 0xFFFF;
    }
    return to;
}
