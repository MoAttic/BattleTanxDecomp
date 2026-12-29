#include "game/unit_actions.h"
#include "game/navigation_calls.h"
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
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

EffectKind03 *unitFindNearestItemKind3(CombatUnit *unit) {
    union {
        InlineBuffer header;
        u8 storage[0x200];
    } buffer;
    EffectKind03 *best = NULL;
    EffectKind03 *item;
    f32 distance = D_800744D0;
    f32 current;
    f32 point[2];
    s16 id;
    u16 cell;

    historyInitBuffer(&buffer.header);
    point[1] = unit->position[0];
    point[0] = unit->position[2];
    for (id = D_803B8240; id != -1; id = D_803B8248[id].next) {
        item = (EffectKind03 *)D_803B8248[id].owner;
        if (item && item->header.kind == 3 && !item->kind && !item->taken) {
            current = pointDistanceApprox(point, &item->position.z);
            if (!(distance <= current)) {
                cell = meshPathHistoryRebuild(&buffer.header, &item->position);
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
#include "shared/bt_span_1000_code_80091a60.h"
#include "shared/bt_unit.h"

f32 aiPathHistoryTrimByDistance(CombatUnit *unit, FollowSelection *selection, f32 *arg2) {
    U16HistoryQueue *history = (U16HistoryQueue *)unit->path;
    RouteProgress *route = &unit->route;
    s32 interrupted, moving, closing;
    s32 slot;
    f32 result = 0.0f;

    if (unit->selection.mode != 0) {
        interrupted = 0;
        if (selection->mode == 8) {
            interrupted = selection->status != 0;
        }
        moving = 0;
        if ((u16)unit->route.stallTicks != 0 || (u8)unit->route.goalSet != 0) {
            moving = 1;
        }
        closing = route->closing < 0.0f;
        if (moving && !interrupted) {
            if (!closing) {
                if (route->steering == 0 || route->distance > 40.0f) {
                    selection->target = (f32 *)route;
                    goto done;
                }
            } else {
                route->approaching = 1;
                selection->target = (f32 *)route;
                goto done;
            }
        }
        if (interrupted) {
            selection->status = 0;
        }
        selection->target = NULL;
        route->goalSet = 0;
        route->approaching = 0;
        route->stallTicks = 0;
        if (moving && !historyQueueDropOldest(history, 1)) {
            return result;
        }
        slot = historyAt(history, 0);
        if (slot != 0) {
            meshEdgeMidpointPoint((u16)slot, (struct PolygonPoint *)route);
            selection->target = (f32 *)route;
            route->distance = pointDistanceApprox(arg2, (f32 *)route);
            route->stallTicks = slot;
            route->slot = (u16)slot / 3;
        }
    }
done:
    return result;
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
inline s32 unitLineOfFireBlocked(CombatUnit *unit, f32 *target) {
    struct {
        f32 start[2];
        QueryResult *hit;
        f32 contact[5];
    } query;

    if (!target) {
        return 0;
    }
    if (unit != NULL) {
        query.start[0] = unit->position[2];
        query.start[1] = unit->position[0];
        if (!spatialRayCast(query.start, target, 4, &query.hit, unit->effect)
            || (u32)query.hit < 4 || query.hit->kind != 0
            || unitGetTeam(query.hit->object) != unitGetTeam(unit)) {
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

/**
 * Try the luck.
 * @param chance the chance from 0 to 1
 * @return 1 when it happens
 */
static inline s32 byChance(f32 chance) {
    return randomFloatScaled(1.0f) < chance;
}

/**
 * Decide which fire buttons a computer driven unit presses: it fires when the way to its target is free, and by
 * chance with its special weapon.
 * @param unit the combat unit
 * @param out gets the buttons
 * @param target the place it aims at
 */
void aiProbeObstacleRays(CombatUnit *unit, DriveCommand *out, void *target) {
    s32 primary = 0;
    PlayerRecord *player = playerGetRecord(unit->player);
    s32 secondary = 0;
    f32 elapsed = aiScoreElapsedSince(unit->obstacleTick);
    f32 rate, chance, ramp, share;
    s32 waiting, weapon, reward;
    CombatUnit *other;
    u8 onRail, otherOnRail, idle;

    if (unit->kind == 2) {
        if (unit->flags & 4) {
            rate = player->railFireRate;
        } else {
            rate = player->offRailFireRate;
        }
    } else {
        rate = player->aiFireRate;
    }
    rate = rate * 0.003333f / 16.0f;
    waiting = elapsed < rate;
    if ((!waiting || unit->kind == 1) && target != NULL && unitLineOfFireBlocked(unit, target)) {
        if (!gameStateModeIs3To6()) {
            reward = unit->rewardKind;
            chance = -1.0f;
            weapon = 0;
            switch (reward) {
            case 2:
                chance = 0.125f;
                weapon = 4;
                break;
            case 3:
                chance = 0.07f;
                weapon = 5;
                break;
            case 7:
                chance = 0.125f;
                weapon = 11;
                break;
            case 15:
                chance = 0.125f;
                weapon = 7;
                break;
            case 19:
                chance = 0.09f;
                weapon = 13;
                break;
            case 9:
                chance = 0.1f;
                weapon = 12;
                break;
            case 1:
                weapon = 6;
                chance = 0.001f;
                break;
            }
            if (unit->flags & 4) {
                chance /= 3.0f;
            }
            if (byChance(chance)) {
                if (unit->ammo[weapon] == 0) {
                    if (reward != 1) {
                        unit->ammo[weapon]++;
                    }
                }
                unit->specialWeapon = weapon;
                secondary = 1;
            } else {
                primary = 1;
            }
        } else {
            ramp = gameGetCurrentState()->obstacleRampTime * 30.0f * 60.0f;
            share = gameGetTick() / ramp;
            if (share > 1.0f) {
                share = 1.0f;
            }
            if (unit->secondary.mode == 1) {
                other = unit->secondary.unit;
                onRail = unit->flags & 4;
                otherOnRail = other->flags & 4;
                idle = unitIsState1(other);
                if (otherOnRail) {
                    if (!idle) {
                        if (byChance(share * 0.5f + 0.25f)) {
                            secondary = 1;
                            unit->specialWeapon = 5;
                            unit->ammo[5]++;
                        } else {
                            primary = 1;
                        }
                    } else {
                        primary = 1;
                    }
                } else if (onRail) {
                    if (byChance(share * 0.65f + 0.1f)) {
                        unit->specialWeapon = 0;
                        secondary = 1;
                    } else {
                        primary = 1;
                    }
                } else {
                    primary = 1;
                }
            } else {
                primary = 1;
            }
        }
        if (secondary & waiting) {
            primary = 1;
            secondary = 0;
        }
        out->buttons[0] = primary;
        out->buttons[1] = primary;
        out->buttons[2] = secondary;
        out->buttons[3] = secondary;
        if (!waiting && (secondary | primary)) {
            unit->obstacleTick = gameGetTick();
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
#include "shared/bt_span_1000_code_80091a60.h"
#include "shared/bt_unit.h"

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
