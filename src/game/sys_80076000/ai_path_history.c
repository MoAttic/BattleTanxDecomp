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
#include "span_1000/code_800dda08.h"
#include <ultra64.h>
#include "shared/bt_span_1000_code_80091a60.h"
#include "shared/bt_unit.h"

/**
 * Aim a unit at the next place of its route: keep to the place it drives to until it gets there, then take the next
 * one from its path.
 * @param unit the combat unit
 * @param selection its selection, receives the place
 * @param from where the unit stands
 * @return always 0
 */
f32 aiPathHistoryTrimByDistance(CombatUnit *unit, FollowSelection *selection, f32 *from) {
    U16HistoryQueue *history = (U16HistoryQueue *)unit->path;
    RouteProgress *route = &unit->route;
    s32 interrupted, moving, closing;
    u16 slot;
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
        do {
            if (moving && !interrupted) {
                if (!closing) {
                    if (route->steering == 0 || route->distance > 40.0f) {
                        selection->target = (f32 *)route;
                        break;
                    }
                } else {
                    route->approaching = 1;
                    selection->target = (f32 *)route;
                    break;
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
                meshEdgeMidpointPoint(slot, (struct PolygonPoint *)route);
                selection->target = (f32 *)route;
                route->distance = pointDistanceApprox(from, (f32 *)route);
                route->stallTicks = slot;
                route->slot = slot / 3;
            }
        } while (0);
    }
    return result;
}

#include <ultra64.h>
#include "game/sys_80076000.h"


f32 floatGetConstant4E4(void) {
    return 40.0f;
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
    result->distance = 16000.0f;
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
        if (distance < 250.0f) {
            unitClearTurnStateFull(first);
        }
    } else if (first->selection.mode == 8) {
        if (distance < 250.0f) {
            if (first->selection.link != (u32)second) {
                unitAwardKill(first);
            } else {
                second->selection.target = 0;
                second->route.steering = 0;
            }
        }
    } else {
        if (250.0f < distance) {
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
        scale = 30.0f / vectorLengthApprox(delta);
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
