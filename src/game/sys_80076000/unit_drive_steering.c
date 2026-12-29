#include "game/navigation_calls.h"
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "game/ai_commands.h"
#include "shared/bt_span_1000_code_800e0b00.h"
#include "span_1000/code_800e21e4.h"
#include "game/mapped_calls.h"
#include "include_asm.h"
#include "shared/bt_span_1000_code_800e21e4.h"
#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_8007a470.h"
#include "shared/bt_unit.h"
#include "game/drive_command.h"

/**
 * Clear a drive command.
 * @param unused not read
 * @param command the command |
 */
inline void driveCommandClear(s32 unused, DriveCommand *command)
{
    command->drive = 0.0f;
    command->turn = 0.0f;
    command->turretTurn = 0.0f;
    command->fireMain = 0;
    command->mainPressed = 0;
    command->fireSpecial = 0;
    command->specialPressed = 0;
    command->leaveRail = 0;
}

void unitComputeDriveSteering(CombatUnit *unit, DriveCommand *out, void *target) {
    s32 hasTarget = 1;
    s32 angle;
    s32 magnitude;
    f32 rate;

    if (target == 0) {
        s32 diff = (u16)(u32)(unit->hullHeading * 182.04445f) - (u16)(u32)(unit->turretHeading * 182.04445f);

        if (diff > 0) {
            if (diff > 0x8000) {
                angle = diff - 0xFFFF;
            } else {
                angle = diff;
            }
        } else if (diff < -0x8000) {
            angle = diff + 0xFFFF;
        } else {
            angle = diff;
        }
        hasTarget = 0;
    } else {
        unitComputeHeadingErrors(unit, target, &angle, 0, 0);
    }

    magnitude = (angle >= 0) ? angle : -angle;
    if (magnitude < 600) {
        rate = magnitude / 600.0f;
    } else {
        rate = 1.0f;
    }

    if (hasTarget) {
        if (magnitude < 400) {
            aiProbeObstacleRays(unit, out, target);
        }
    }

    if (unit->kind == 1) {
        rate *= 40.0f;
        if (angle < 0) {
            out->turn = rate;
        } else {
            out->turn = -rate;
        }
    } else {
        if (!(unit->flags & 4)) {
            rate *= 135.0f;
        }
        if (angle < 0) {
            out->turretTurn = -rate;
        } else {
            out->turretTurn = rate;
        }
    }
}

INCLUDE_RODATA("span_1000", D_80074638);
INCLUDE_RODATA("span_1000", D_8007463C);
INCLUDE_DATA("span_1000", D_80074644);
#include <ultra64.h>
#include "shared/bt_records.h"
#include "shared/bt_externs.h"

/**
 * Turn the turret to what the unit aims at, or straight ahead when it aims at nothing.
 * @param obj the unit
 * @param arg1 the drive command to fill |
 */
inline void unitApplyModeValue(CombatUnit *obj, DriveCommand *arg1)
{
    switch ((u32)obj->secondary.mode) {
    case 1:
    case 2:
    case 3:
    case 4:
        unitComputeDriveSteering(obj, arg1, obj->secondary.target);
        break;
    case 0:
        unitComputeDriveSteering(obj, arg1, NULL);
        break;
    }
}
#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_800e0b00.h"



/**
 * Whether a unit is as near to its goal as it wants to be.
 * @param member the unit
 * @return 1 when it is near enough
 */
inline s32 unitIsWithinStatusRange(CombatUnit *member)
{
    f32 distance;

    switch ((u32)member->selection.mode) {
    case 6:
        distance = unitDistanceToPoint(member, &member->selection.point.z);
        break;
    case 7:
        distance = unitDistanceToPoint(member, &member->selection.point.z);
        break;
    case 5:
        distance = positionDistanceApprox(member->position, member->selection.unit->position);
        break;
    default:
        distance = 16000.0f;
        break;
    }
    return distance < member->status;
}

/**
 * How straight ahead a goal lies: 1 for straight ahead, falling to 0 at the angle from which the unit turns on the spot.
 * @param unit the unit
 * @param error the angle to the goal
 * @return the straightness
 */
static inline f32 driveStraightness(s32 kind, s32 error) {
    s32 size = error >= 0 ? error : -error;
    s32 limit = kind == 1 ? 0x1000 : 0x2000;
    f32 left, whole;

    if (size >= limit) {
        return 0.0f;
    }
    left = limit - size;
    left *= left * left;
    whole = limit;
    whole *= whole * whole;
    return left / whole;
}

/**
 * Decide how fast a computer unit drives and turns to reach its goal.
 * @param unit the unit
 * @param command the drive command to fill |
 */
void aiComputeDriveParams(CombatUnit *unit, DriveCommand *command) {
    PointZX point;
    s32 error;
    f32 *goal;
    f32 straight, length;
    f32 throttle = 0.0f;
    f32 turn = 0.0f;
    f32 speed = ((PlayerRecord *)playerGetRecord(unit->player))->aiSpeed;
    RouteProgress *route;

    if (unit->pathFound || ((U16HistoryQueue *)unit->path)->count >= 2) {
        if (unit->contactPause[0]) {
            unit->contactPause[0]--;
            return;
        }
        switch ((u32)unit->selection.mode) {
        case 0:
            if (unit->selection.target == NULL) {
                break;
            }
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
            goal = unit->selection.target;
            if (goal == NULL || aiStoreFloatGet(unit, 0x1003) > 0.0f) {
                break;
            }
            point.x = unit->position[0];
            point.z = unit->position[2];
            unitComputeHeadingErrors(unit, goal, NULL, &error, NULL);
            straight = driveStraightness(unit->kind, error);
            if (!unitIsWithinStatusRange(unit) || unit->secondary.mode == 0) {
                route = &unit->route;
                if (route->approaching) {
                    if (route->distance < 40.0f) {
                        throttle = (straight + (1.0f - route->distance / 40.0f)) / 2.0f;
                    } else {
                        throttle = straight;
                    }
                } else {
                    throttle = straight;
                }
                length = pointDistanceApprox(&point.z, goal);
                route->closing = length - route->distance;
                route->distance = length;
                if (route->closing < 0.0f) {
                    route->approaching = 1;
                }
            }
            turn = (1.0f - straight) * 200.0f;
            if (error > 0) {
                turn = -turn;
            }
            break;
        }
        command->turn = turn;
        command->drive = throttle * 80.0f * speed / 16.0f;
        aiSetParameter(unit, 0x1008, throttle);
        aiSetParameter(unit, 0x1009, 0.0f);
    }
}

/**
 * Decide what a computer unit does this frame: drive, turn, aim and fire.
 * @param unit the unit
 * @param command the drive command to fill |
 */
void aiComputeUnitInput(CombatUnit *unit, DriveCommand *command) {
    PlayerRecord *player;
    PointZX point;
    s32 error;
    s32 near;
    f32 *aim;

    playerGetRecord(unit->player);
    driveCommandClear(0, command);
    if (!unit->visible) {
        return;
    }
    point.x = unit->position[0];
    point.z = unit->position[2];
    aiPathHistoryTrimByDistance(unit, (FollowSelection *)&unit->selection, &point.z);
    if (unit->flags & 4) {
        aiScoreElapsedSince(unit->obstacleTick);
        unitApplyModeValue(unit, command);
        player = playerGetRecord(unit->player);
        command->turn = player->reverseRail ? -player->railSpeed : player->railSpeed;
        return;
    }
    if (unit->kind == 1) {
        aim = unit->secondary.target;
        near = 0;
        if (aim != NULL && unitDistanceToPoint(unit, aim) <= 500.0f) {
            near = 1;
        }
        if (unit->carriedBoxes == NULL && (!unit->route.steering || unit->selection.target == NULL || unitIsWithinStatusRange(unit) || (near && unitSecondaryMatchesMode(unit)))) {
            unitApplyModeValue(unit, command);
        } else {
            aiComputeDriveParams(unit, command);
            if (aim != NULL) {
                unitComputeHeadingErrors(unit, aim, &error, NULL, NULL);
                if ((error < 0 ? -error : error) < 400) {
                    aiProbeObstacleRays(unit, command, aim);
                }
            }
        }
    } else {
        s32 near = 0;

        if (unit->secondary.target != NULL && unitDistanceToPoint(unit, unit->secondary.target) <= 500.0f) {
            near = 1;
        }
        if (unit->kind == 2) {
            aiScoreElapsedSince(unit->obstacleTick);
            unitApplyModeValue(unit, command);
        } else {
            aiScoreElapsedSince(unit->obstacleTick);
            unitApplyModeValue(unit, command);
        }
        if (unit->route.steering && (!near || !unitSecondaryMatchesMode(unit))) {
            aiComputeDriveParams(unit, command);
        }
    }
}

#include "shared/bt_span_1000_code_800e21e4.h"
#include "shared/bt_unit.h"
#include "span_1000/code_800e21e4.h"
#include "shared/bt_span_1000_code_80091a60.h"
#include "shared/bt_unit.h"

              /* size 0x0 */

s32 unitIsState2(const CombatUnit *unit) {
    return unit->mode == 2;
}

int unitIsState1(CombatUnit *unit) {
    return unit->mode == 1;
}

struct CombatUnit;



/* Two neighbouring resets that share one interval.
 * selectionClear clears the two words at the start of the record; unitClearTurnState clears
 * the halfword at 0x344 and the bytes at 0x348 and 0x34A of a much larger one.
 * sw fixes the first pair as words, sh fixes 0x344 as a halfword and sb fixes 0x348
 * and 0x34A as single bytes. */



void selectionClear(int *p) {
    p[0] = 0;
    p[1] = 0;
}

void unitClearTurnState(struct CombatUnit *s) {
    s->route.stallTicks = 0;
    s->route.steering = 0;
    s->route.goalSet = 0;
}




/* unitClearTurnStateFull -- clears five fields of the object it is handed and returns nothing.
 *
 * Every store is of `$zero`, so this writes zeros and reads nothing back; the widths the
 * cartridge uses are what fix the types. Two words go out at 0x09C and 0x0A0, one halfword at
 * 0x344, and two single bytes at 0x34A and 0x348 -- in that order, the last of them in the
 * return's delay slot. The two bytes are written high one first, which is the order they were
 * written in rather than the order they sit in, so they are separate fields and not one pair.
 * Nothing else in the image says what any of them hold, so the struct is a placeholder that
 * names each field for its width and leaves the gaps between them opaque.
 */



void unitClearTurnStateFull(struct CombatUnit *self) {
    self->selection.mode = 0;
    self->selection.target = 0;
    self->route.stallTicks = 0;
    self->route.steering = 0;
    self->route.goalSet = 0;
}

/* extern */






/* extern */

void targetSelectUnitWithPoint(TargetSelection *arg0, s16 arg1, s16 arg2) {
    CombatUnit *temp_v0;
    f32 *ordered_value;
    if (arg2 != 0xFF) {
        unitGetRecord(arg1);
        (void)(arg2 << 0x10);
        temp_v0 = unitGetRecord(arg2);
        arg0->unit = temp_v0;
        arg0->link = unitFindPairing(arg1, arg2);
        arg0->point.x = temp_v0->position[0];
        ordered_value = &arg0->point.z;
        *ordered_value = temp_v0->position[2];
        arg0->target = &arg0->point.z;
        arg0->mode = 1;
        return;
    }
    arg0->mode = 0;
    arg0->target = 0;
}

#ifdef NON_MATCHING
/* Aim a selection at the shot nearest to a unit, or clear it when there is none. */
#define SELECTION_AIM_AT_SHOT(selection, seeker)                       \
    do {                                                               \
        ShotEffect *shot = unitFindNearestShotKind1A(seeker);          \
                                                                       \
        if (shot != NULL) {                                            \
            selection->unit = (CombatUnit *)shot;                      \
            selection->link = shot->header.serial;                     \
            selection->point.x = shot->position[0];                    \
            selection->point.z = shot->position[2];                    \
            selection->target = &selection->point.z;                   \
            selection->mode = 4;                                       \
        } else {                                                       \
            selection->mode = 0;                                       \
            selection->target = NULL;                                  \
        }                                                              \
    } while (0)

/**
 * Aim a selection at the shot nearest to a unit.
 * @param selection the selection
 * @param id the unit number
 */
void selectionSetNearestShot(TargetSelection *selection, s32 id) {
    SELECTION_AIM_AT_SHOT(selection, unitGetRecord((s16)id));
}
#else
INCLUDE_ASM("span_1000", selectionSetNearestShot);
#endif

void targetSelectionReset(TargetSelection *selection) {
    selection->link = -1;
    selection->unit = NULL;
    selection->point.x = 0.0f;
    selection->point.z = 0.0f;
    selection->target = NULL;
    selection->mode = 11;
}
void selectionSetPoint(TargetSelection *selection, s32 unused, f32 x, f32 z) {
    selection->target = &selection->point.z;
    selection->point.x = x;
    selection->point.z = z;
    selection->mode = 9;
}

static inline void followSelectionResolve(FollowSelection *selection, TargetSelection *view, s32 state, CombatUnit *unit) {
    CombatUnit *leader;

    switch (state) {
    case 0:
    case 9:
        break;
    case 5:
        leader = view->unit;
        if (leader->visible) {
            selection->point.x = leader->position[0];
            selection->point.z = leader->position[2];
            return;
        }
        break;
    case 6:
    case 7:
    case 8:
        selection->point.x = view->point.x;
        selection->point.z = view->point.z;
        return;
    }
    unit->selection.mode = 0;
    unit->selection.target = NULL;
    unit->route.stallTicks = 0;
    unit->route.steering = 0;
    unit->route.goalSet = 0;
}

void followSelectionUpdate(void *data) {
    FollowSelection *selection = data;
    CombatUnit *source = selection->source;
    TargetSelection *view;
    CombatUnit *unit = (CombatUnit *)unitGetRecord(selection->index);
    f32 x;
    f32 z;

    if (!source->visible) {
        selection->mode = 0;
        selection->target = NULL;
        return;
    }

    view = (TargetSelection *)&source->selection.mode;
    if (!*(u16 *)&source->route.stallTicks) {
        x = unit->position[0];
        z = unit->position[2];
        selection->target = &selection->point.z;
        selection->mode = 9;
        selection->point.x = x;
        selection->point.z = z;
    }
    followSelectionResolve(selection, (TargetSelection *)&source->selection.mode, view->mode, unit);
}

#ifdef NON_MATCHING
void followSelectionInit(void *data, s32 index, s32 sourceId) {
    FollowSelection *selection = data;
    CombatUnit *unit = unitGetRecord((s16)index);

    selection->source = unitGetRecord((s16)sourceId);
    selection->index = index;
    selection->status = 0;
    selection->target = NULL;
    selection->mode = 8;
    followSelectionUpdate(selection);
    aiUnitRunPathStep(unit);
}
#else
INCLUDE_ASM("span_1000", followSelectionInit);
#endif

void *aiFindNearestPlayerUnit(s32 arg0, PointZX *out, s32 arg2) {
    PointZX from, center, delta;
    AiTeam *team;
    PlayerRecord *player = NULL;
    PlayerStation *station = NULL;
    f32 scale;
    s32 i;

    if ((u16)arg0 != 0xFF) {
        do {
            player = playerGetRecord((u16)arg0);
            if (player->pointCount != 0) {
                break;
            }
            team = &D_8033A980[player->team];
            for (i = 0; (u16)i < team->own.entityCount; i++) {
                player = playerGetRecord((u16)team->own.entityIds[(u16)i]);
                if (player->pointCount != 0) {
                    break;
                }
            }
        } while (0);
        if (player->pointCount != 0) {
            station = (PlayerStation *)player->pointId;
        }
    }
    if (station == NULL) {
        if (out != NULL) {
            out->x = out->z = 0.0f;
        }
    } else if (out != NULL) {
        if (station->wallsBroken >= 2 || arg2 == 0) {
            EffectKind15 *head = station->head;

            if (head != NULL) {
                out->x = head->point.x;
                out->z = head->point.z;
            } else {
                out->x = player->points[0].x;
                out->z = player->points[0].z;
            }
        } else {
            from.x = player->points[0].x;
            from.z = player->points[0].z;
            center.x = (station->corners[0].x + station->corners[1].x) / 2.0f;
            center.z = (station->corners[0].z + station->corners[1].z) / 2.0f;
            delta.x = center.x - from.x;
            delta.z = center.z - from.z;
            scale = 5.0f / vectorLengthApprox(&delta.z);
            delta.x *= scale;
            delta.z *= scale;
            out->x = center.x + delta.x;
            out->z = center.z + delta.z;
        }
    }
    return station;
}

s32 unitSelectionInit(void *arg0, s16 arg1, u16 arg2, s32 arg3) {
    TargetSelection *arg0Record = arg0;
    void *temp_s1;
    CombatUnit *temp_v0;
    EffectHeader *var_v0;

    temp_s1 = arg0 + 8;
    arg0Record->unit = NULL;
    arg0Record->link = (void *)-1;
    arg0Record->point.x = 0;
    arg0Record->point.z = 0;
    arg0Record->target = NULL;
    if (arg3 != 0) {
        arg0Record->mode = 6;
        temp_v0 = unitGetRecord(arg1);
        temp_v0->route.stallTicks = 0;
        temp_v0->route.steering = 0;
        temp_v0->route.goalSet = 0;
    } else {
        arg0Record->mode = 2;
        arg0Record->target = temp_s1;
    }
    var_v0 = aiFindNearestPlayerUnit(arg2 & 0xFFFF, temp_s1, arg3);
    if (var_v0 != NULL) {
        arg0Record->unit = var_v0;
        var_v0 = var_v0->serial;
        arg0Record->link = var_v0;
    }
    return (s32) var_v0;
}

void selectionSetSegment(SegmentSelection *command, f32 *first, f32 *second)
{
    command->start.x = first[1];
    command->start.z = first[0];
    command->end.x = second[1];
    command->end.z = second[0];
    command->mode = 7;
}
void targetFillFromObject(TargetSelection *out, CombatUnit *owner)
{
    EffectKind1B *object = owner->tracked;

    if (object != 0 && object->header.kind == 0x1B) {
        out->unit = object;
        out->link = object->header.serial;
        out->point.x = object->point.x;
        out->point.z = object->point.z;
        out->target = &out->point.z;
        out->mode = 3;
    }
}
#include "shared/bt_span_1000_code_800e21e4.h"
#include "shared/bt_span_1000_code_80091a60.h"
#include "shared/bt_unit.h"
#include "span_1000/code_800e21e4.h"

void targetSelectUnitMode5(TargetSelection *selection, s16 sourceId, s16 targetId) {
    if (targetId != 0xFF) {
        unitGetRecord(sourceId);
        selection->unit = unitGetRecord(targetId);
        selection->link = (s32)unitFindPairing(sourceId, targetId);
        selection->target = 0;
        selection->mode = 5;
    } else {
        selection->mode = 0;
        selection->target = 0;
    }
}

void targetSelectUnitMode10(void *arg0, s16 sourceId, s16 targetId) {
    TargetSelection *selection = arg0;

    if (targetId != 0xFF) {
        unitGetRecord(sourceId);
        selection->unit = unitGetRecord(targetId);
        selection->link = (s32)unitFindPairing(sourceId, targetId);
        selection->target = 0;
        selection->mode = 10;
    } else {
        selection->mode = 0;
        selection->target = 0;
    }
}

s32 unitSecondaryMatchesMode(void *arg0) {
    CombatUnit *arg0Record = arg0;
    u32 temp_v1;

    temp_v1 = arg0Record->secondary.mode;
    if (temp_v1 == 2) {
        goto second;
    }
    if (temp_v1 >= 3) {
        goto other;
    }
    if (temp_v1 == 1) {
        goto first;
    }
    return 0;
second:
    return arg0Record->selection.mode == 6;
first:
    return arg0Record->selection.mode == 5;
other:
    return 0;
}
