#include "game/unit_actions.h"
#include "game/world_calls.h"
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "shared/bt_navigation_mesh.h"
#include "include_asm.h"
#include "game/mapped_data.h"
#include "game/sys_80076000.h"
#include "shared/bt_navigation_mesh.h"
#include "game/history_queue.h"
#include <ultra64.h>
#include "shared/bt_span_1000_code_800d1ad0.h"
#include "shared/bt_span_1000_code_800dad5c.h"
#include "shared/bt_ai_team.h"
#include "shared/bt_span_1000_code_8007a470.h"
#include "shared/bt_unit.h"
#include "game/navigation_data.h"
#include "span_1000/code_800dda08.h"
#include "shared/bt_path_search.h"

void historyInit(void) {
}

/**
 * How far apart two units may stand to see each other: 2000, or 95 percent of the view distance once that is above 1800.
 * @return the distance
 */
f32 historyDistanceLimit(void) {
    f32 distance = viewDistance;
    f32 limit = 2000.0f;

    if (distance > 1800.0f) {
        limit = distance * 0.95f;
    }
    return limit;
}

/**
 * Set up an empty path of 248 edges in one block of memory.
 * @param buffer the block
 * @return the path
 */
inline InlineBuffer *historyInitBuffer(InlineBuffer *buffer) {
    buffer->entries = buffer->data;
    buffer->readIndex = 0;
    buffer->oldestIndex = 0;
    buffer->count = 0;
    buffer->historyCount = 0;
    buffer->capacity = 0xF8;
    return buffer;
}

s32 historyAt(U16HistoryQueue *ring, u16 index) {
    if (index < ring->count) {
        return ring->data[(ring->readIndex + index) % ring->capacity];
    }
    return 0;
}

inline u16 historyPeekLast(U16HistoryQueue *queue) {
    u16 index;
    u16 result;

    if (!queue->count) {
        return 0;
    }
    index = queue->count - 1;
    if (index < queue->count) {
        result = queue->data[(queue->readIndex + index) % queue->capacity];
    } else {
        result = 0;
    }
    return result;
}

/* Look up how many edges a path holds. */
#define HISTORY_COUNT(count, queue)    \
    do {                               \
        count = queue->count;          \
    } while (0)

inline void historyCheckBlocked(U16HistoryQueue *queue) {
    u16 i;
    u16 count;
    u16 edge;

    queue->blocked = 1;
    for (i = 0; i < queue->count; i++) {
        HISTORY_COUNT(count, queue);
        if (i >= count) {
            edge = 0;
        } else {
            edge = queue->data[(queue->readIndex + i) % queue->capacity];
        }
        if (meshCellEnabled(edge / 3)) {
            queue->blocked = 0;
        }
    }
}

/**
 * Take the oldest edges out of a path, all but the last one at most, and look again whether an edge of it is
 * blocked.
 * @param queue the path
 * @param amount how many
 * @return 0 when the path has no more than one edge
 */
s32 historyQueueDropOldest(U16HistoryQueue *queue, u16 amount) {
    s32 skip;

    if (queue->count < 2) {
        historyCheckBlocked(queue);
        return 0;
    }
    skip = amount;
    if (queue->count - 1 < skip) {
        skip = queue->count - 1;
    }
    queue->readIndex = (queue->readIndex + (u16)skip) % queue->capacity;
    queue->count -= skip;
    queue->historyCount += skip;
    historyCheckBlocked(queue);
    return 1;
}


void u16QueueRemoveLast(U16HistoryQueue *queue) {
    historyQueueDropOldest(queue, (u16)(queue->count - 1));
}

inline void historyTruncate(U16HistoryQueue *queue, u16 length) {
    u16 i;
    u16 count;
    u16 edge;

    if (length < queue->count) {
        queue->count = length;
        queue->blocked = 1;
        for (i = 0; i < (count = queue->count); i++) {
            if (i >= count) {
                edge = 0;
            } else {
                edge = queue->data[(queue->readIndex + i) % queue->capacity];
            }
            if (meshCellEnabled(edge / 3)) {
                queue->blocked = 0;
            }
        }
    }
}


/**
 * Add an edge to the end of a path.
 * @param queue the path
 * @param value the edge
 * @return 1, or 0 when the path is full
 */
inline s32 historyQueuePush(U16HistoryQueue *queue, u16 value) {
    u16 index;
    if (queue->count >= queue->capacity) {
        return 0;
    }
    if (queue->count + queue->historyCount == queue->capacity) {
        index = queue->oldestIndex;
        queue->oldestIndex = (index + 1) % queue->capacity;
        queue->historyCount--;
    } else {
        index = (queue->readIndex + queue->count) % queue->capacity;
    }
    queue->data[index] = value;
    queue->count++;
    return 1;
}

u16 historyQueuePop(U16HistoryQueue *queue) {
    u16 value;
    u16 index;
    u16 next;
    if (queue->count == 0) {
        return 0;
    }
    index = queue->readIndex;
    next = (index + 1) % queue->capacity;
    value = queue->data[index];
    queue->historyCount++;
    queue->count--;
    queue->readIndex = next;
    return value;
}


s32 meshPointInCell(struct PolygonPoint *point, u16 id) {
    struct Triangle { MeshCorner corners[3]; } *cell = (struct Triangle *)meshTrianglesForCell(id);
    struct PolygonPoint *vertices;
    s32 outside = 0;
    u16 i;
    u32 first, second;
    u16 next;
    if (cell == 0) {
        return 0;
    }
    for (i = 0; i < 3; i++) {
        first = cell->corners[i].vertex;
        next = (i + 1) % 3;
        vertices = D_80135834->vertices;
        second = cell->corners[next].vertex;
        if (!polygonCrossIsNegative(&vertices[first], &vertices[second], point)) {
            outside = 1;
        }
    }
    return !outside;
}

/**
 * Start the path of a unit again from the cell it was found in last, and walk it to a point.
 * @param queue the path
 * @param point the point
 * @return the cell the path ends in
 */
u16 meshPathHistoryRebuild(U16HistoryQueue *queue, struct PolygonPoint *point) {
    historyTruncate(queue, 0);
    historyQueuePush(queue, (u16)D_80135838 * 3);
    meshPathStepCell(queue, &D_80328450, point, 0, 1);
    return historyPeekLast(queue) / 3;
}

s32 meshCornerNeighbor(u16);

#ifdef NON_MATCHING
s32 meshPathStepCell(void *arg0, struct PolygonPoint *arg1, struct PolygonPoint *arg2, s32 arg3, s32 arg4) {
    s32 sp10[3];
    struct PolygonPoint *sp20;
    struct PolygonPoint *sp24;
    u8 sp2F[7];
    u16 sp36;
    s16 var_s0_4;
    s16 var_s5;
    s32 temp_s0_2;
    s32 temp_s0_3;
    s32 temp_s0_4;
    s32 temp_s1;
    s32 temp_s3;
    s32 temp_s4;
    s32 temp_v0_2;
    s32 temp_v0_4;
    s32 temp_v0_5;
    s32 temp_v1_3;
    s32 var_a0;
    s32 var_s0;
    s32 var_s0_2;
    s32 var_s0_3;
    s32 var_s1_2;
    s32 var_s1_3;
    s32 var_s3;
    s32 var_s4;
    s32 var_s5_2;
    struct PolygonPoint *temp_v0_3;
    u16 temp_a0_2;
    u16 temp_s0;
    u16 temp_v0;
    u16 temp_v1_2;
    u16 var_a0_3;
    u16 var_v1;
    u16 var_v1_2;
    u32 temp_a0;
    u32 temp_v1;
    u32 var_a0_2;
    u32 var_s1;
    u8 temp_v0_6;

    sp36 = 0;
    temp_v0 = (*(u16 *)((u8 *)(arg0) + 8));
    temp_v1 = temp_v0 & 0xFFFF;
    sp2F[0] = arg3;
    if (temp_v1 == 0) {
        var_v1 = 0;
    } else {
        temp_a0 = (temp_v0 - 1) & 0xFFFF;
        var_v1 = 0;
        if (temp_a0 < temp_v1) {
            var_v1 = *(u16 *)((((s32) ((*(u16 *)((u8 *)(arg0) + 4)) + temp_a0) % (s32) (*(u16 *)((u8 *)(arg0) + 0xC))) * 2) + (*(s32 *)((u8 *)(arg0) + 0)));
        }
    }
    var_s5 = var_v1 / 3;
    if (arg4 == 0) {
        temp_v0_2 = meshTrianglesForCell(var_s5 & 0xFFFF);
        var_s3 = 0;
        if (temp_v0_2 == 0) {
            var_s1 = 0;
        } else {
            var_s0 = 0;
            var_a0 = 0 & 0xFFFF;
            do {
                temp_v0_3 = D_80135834->vertices;
                if (polygonCrossIsNegative(&temp_v0_3[((MeshCorner *)temp_v0_2)[var_a0].vertex], &temp_v0_3[((MeshCorner *)temp_v0_2)[(var_a0 + 1) % 3].vertex], arg1) == 0) {
                    var_s3 = 1;
                }
                var_s0 += 1;
                var_a0 = var_s0 & 0xFFFF;
            } while ((u32) (var_s0 & 0xFFFF) < 3U);
            var_s1 = var_s3 == 0;
        }
        if (var_s1 == 0) {
            var_s5 = meshPathHistoryRebuild(arg0, arg1);
            if (var_s1 < (u16) (*(u16 *)((u8 *)(arg0) + 8))) {
                (*(u16 *)((u8 *)(arg0) + 8)) = 0U;
                (*(s8 *)((u8 *)(arg0) + 0xE)) = 1;
                var_s0_2 = 0;
                if (var_s1 < (u16) (*(u16 *)((u8 *)(arg0) + 8))) {
                    var_a0_2 = 0 & 0xFFFF;
                    do {
                        var_v1_2 = 0;
                        if (var_a0_2 < (*(u16 *)((u8 *)(arg0) + 8))) {
                            var_v1_2 = *(u16 *)((((s32) ((*(u16 *)((u8 *)(arg0) + 4)) + var_a0_2) % (s32) (*(u16 *)((u8 *)(arg0) + 0xC))) * 2) + (*(s32 *)((u8 *)(arg0) + 0)));
                        }
                        if (meshCellEnabled((var_v1_2 / 3) & 0xFFFF) & 0xFF) {
                            (*(s8 *)((u8 *)(arg0) + 0xE)) = 0;
                        }
                        var_s0_2 += 1;
                        var_a0_2 = var_s0_2 & 0xFFFF;
                    } while ((u32) (var_s0_2 & 0xFFFF) < (u16) (*(u16 *)((u8 *)(arg0) + 8)));
                }
            }
        }
    }
    temp_s4 = meshTrianglesForCell(var_s5 & 0xFFFF);
    var_s1_2 = 0;
    var_s0_3 = 0 & 0xFFFF;
    do {
        var_s1_2 += 1;
        (&sp10[0])[var_s0_3] = polygonCrossIsNegative(arg1, meshVertexById((u32) ((MeshCorner *)temp_s4)[var_s0_3].vertex), arg2);
        var_s0_3 = var_s1_2 & 0xFFFF;
    } while ((u32) (var_s1_2 & 0xFFFF) < 3U);
    var_s0_4 = 0;
    var_s1_3 = 0;
    do {
        temp_v0_4 = var_s1_3 & 0xFFFF;
        if (((&sp10[0])[temp_v0_4] != 0) && ((&sp10[0])[((temp_v0_4 + 1) % 3) & 0xFFFF] == 0)) {
            var_s0_4 = var_s1_3 + ((var_s5 & 0xFFFF) * 3);
        }
        var_s1_3 += 1;
    } while ((u32) (var_s1_3 & 0xFFFF) < 3U);
    if (var_s0_4 & 0xFFFF) {
        var_s4 = 0;
        var_s5_2 = (meshCellEnabled(((var_s0_4 & 0xFFFF) / 3) & 0xFFFF) & 0xFF) == 0;
loop_34:
        temp_a0_2 = (*(u16 *)((u8 *)(arg0) + 8));
        temp_v1_2 = (*(u16 *)((u8 *)(arg0) + 0xC));
        if (temp_a0_2 < temp_v1_2) {
            if ((temp_a0_2 + (*(u16 *)((u8 *)(arg0) + 0xA))) == temp_v1_2) {
                var_a0_3 = (*(u16 *)((u8 *)(arg0) + 6));
                (*(u16 *)((u8 *)(arg0) + 0xA)) = (u16) ((*(u16 *)((u8 *)(arg0) + 0xA)) - 1);
                (*(u16 *)((u8 *)(arg0) + 6)) = (u16) ((s32) (var_a0_3 + 1) % (s32) temp_v1_2);
            } else {
                var_a0_3 = (u16) ((s32) ((*(u16 *)((u8 *)(arg0) + 4)) + temp_a0_2) % (s32) temp_v1_2);
            }
            *(u16 *)((var_a0_3 * 2) + (*(s32 *)((u8 *)(arg0) + 0))) = var_s0_4;
            (*(u16 *)((u8 *)(arg0) + 8)) = (u16) ((*(u16 *)((u8 *)(arg0) + 8)) + 1);
        }
        temp_s0 = var_s0_4 & 0xFFFF;
        meshCornerEdgeVertices(temp_s0, &sp20, &sp24);
        if (polygonCrossIsNegative(sp20, sp24, arg2) == 0) {
            temp_v0_5 = meshCornerNeighbor(temp_s0);
            temp_v1_3 = temp_v0_5 & 0xFFFF;
            if (temp_v1_3 != 0) {
                temp_s3 = (temp_v1_3 + 2) % 3;
                temp_s0_2 = (temp_v0_5 & 0xFFFF) / 3;
                temp_v0_6 = meshCellEnabled(temp_s0_2 & 0xFFFF);
                if (!(temp_v0_6 & 0xFF)) {
                    var_s5_2 = 1;
                } else if (var_s5_2 != 0) {
                    (*(s8 *)((u8 *)(arg0) + 0xE)) = 0;
                }
                if (!(temp_v0_6 & sp2F[0] & 0xFF)) {
                    temp_s0_3 = temp_s0_2 & 0xFFFF;
                    temp_s1 = temp_s3 & 0xFFFF;
                    temp_s0_4 = temp_s0_3 * 3;
                    if (polygonCrossIsNegative(arg1, meshVertexById((u32) ((MeshCorner *)meshTrianglesForCell(temp_s0_3))[temp_s1].vertex), arg2) != 0) {
                        var_s0_4 = temp_s3 + temp_s0_4;
                    } else {
                        var_s0_4 = temp_s0_4 + ((temp_s1 + 2) % 3);
                    }
                    var_s4 += 1;
                    if ((u32) (var_s4 & 0xFFFF) < 0xF8U) {
                        goto loop_34;
                    }
                }
            }
        } else {
            sp36 = (var_s0_4 & 0xFFFF) / 3;
        }
    }
    return (s32) sp36;
}
#else
INCLUDE_ASM("span_1000", meshPathStepCell);
#endif


void bufferClearBB8(void) {
    s32 var_v1;
    s8 *var_v0;

    var_v1 = 0xBB7;
    var_v0 = &D_8032900F;
    do {
        *var_v0 = 0;
        var_v1 -= 1;
        var_v0 -= 1;
    } while (var_v1 >= 0);
}

/**
 * Raise the weight of a cell, or clear it.
 * @param workspace the weight of each cell
 * @param index the cell
 * @param arg2 not read
 * @param increment 0 to clear the weight |
 */
inline void counterSlotUpdate(u8 *workspace, u16 index, s32 arg2, u16 increment)
{
    if (increment == 0) {
        workspace[index] = 0;
    } else {
        workspace[index]++;
    }
}

/**
 * Clear the weight of the cells the other units of a group stand on.
 * @param slots the weight of each cell
 * @param skip the unit to leave out
 * @param group the group, or NULL |
 */
inline void aiClearVisibleSlots(u8 *slots, CombatUnit *skip, AiGroup *group) {
    s32 i;
    CombatUnit *unit;

    if (group == 0) {
        return;
    }
    for (i = 0; i < group->unitCount; i++) {
        unit = unitGetRecord(group->unitIds[i]);
        if (unit->visible) {
            if (unit != skip) {
                if (!(unit->flags & 4)) {
                    if (unitIsState1(unit) == 0) {
                        slots[unit->route.slot] = 0;
                    }
                }
            }
        }
    }
}

/**
 * Raise the weight of the cells where other units of the group stand near a unit, so that paths go around them.
 * @param weights the weight of each cell
 * @param unit the unit
 * @param group its group |
 */
inline void meshPathScoreUnitsNearCell(u8 *weights, CombatUnit *unit, AiGroup *group) {
    CombatUnit *other;
    f32 distance;
    u16 nearness;
    s32 i;

    for (i = 0; i < group->unitCount; i++) {
        other = unitGetRecord(group->unitIds[i]);
        if (other->visible) {
            if (other != unit && !(other->flags & 4) && !unitIsState1(other)) {
            distance = positionDistanceApprox(unit->position, other->position);
            if (!(distance > 3000.0f)) {
                nearness = 4 - (u32)(distance / 1000.0f);
                counterSlotUpdate(weights, other->route.slot, 0, nearness);
            }
            }
        }
    }
}

/**
 * Start a path search from the target back to the unit.
 * @param work the search
 * @param unused1 not read
 * @param from the point to reach
 * @param unused3 not read
 * @param unit the unit
 * @param weights the weight of each cell |
 */
void meshPathSearchExpand(PathWork *work, s32 unused1, struct PolygonPoint *from, s32 unused3, CombatUnit *unit, u8 *weights) {
    u32 storage[128];
    PathSearchNode *nodes = work->nodes;
    u16 i;

    historyInitBuffer((InlineBuffer *)storage);
    for (i = 0; i < 3000; i++) {
        nodes[i].active = 0;
    }
    work->target[1] = unit->position[0];
    work->target[0] = unit->position[2];
    work->queue = (U16HistoryQueue *)unit->path;
    work->startCell = meshPathHistoryRebuild((U16HistoryQueue *)storage, from);
    if (unit->startsFromGoal) {
        unit->route.slot = meshPathHistoryRebuild((U16HistoryQueue *)storage, (struct PolygonPoint *)work->target);
    }
    work->goal = unit->route.slot;
    work->root = 0;
    work->weights = weights;
    if (unit == NULL) {
        work->team = NULL;
    } else {
        work->team = &D_8033A980[playerGetRecord(unit->player)->team];
        meshPathScoreUnitsNearCell(work->weights, unit, &work->team->own);
    }
    if (weights[work->goal] != 0) {
        weights[work->goal] = 0;
    }
    work->closedEnds = 0;
    work->costLimit = 2;
    if (meshCellEnabled(unit->route.slot)) {
        work->costLimit = 3;
        work->closedEnds |= 1;
    }
    if (meshCellEnabled(work->startCell)) {
        work->costLimit = 3;
        work->closedEnds |= 2;
    }
    work->unit = unit;
}

s32 meshCellCostClass(u16 id) {
    s32 kind = D_80135834->kinds[id];

    if (D_80135834->enabled[kind] == 0) {
        return 0;
    }
    if (kind >= 15) {
        return 1;
    }
    switch (kind) {
    case 0:
        return 0;
    case 5:
        return 1;
    case 13:
        return gameStateModeIs3To6() != 0;
    case 6:
        return 2;
    case 14:
        return (gameStateModeIs3To6() != 0) << 1;
    case 4:
        return 3;
    case 12:
        return gameStateModeIs3To6() ? 3 : 0;
    }
    return 4;
}

#include "shared/bt_path_search.h"
#include "shared/bt_span_1000_code_800e0b00.h"
#include "shared/bt_span_1000_code_800d1ad0.h"


/**
 * The cost of a cell when it is reached through another one.
 * @param work the search
 * @param next the cell to reach
 * @param id the cell before it
 * @return the cost
 */
inline f32 pathStepCost(PathWork *work, PathSearchNode *next, u16 id) {
    PathSearchNode *node = &work->nodes[id];
    s32 kind = meshCellCostClass(id);
    f32 penalty = work->weights[id] * 1000.0f + 200.0f + D_80135840[kind];

    return node->cost + pointDistanceApprox(node->position, next->position) + penalty;
}

/**
 * Add a cell to the search.
 * @param work the search
 * @param id the cell
 * @param parent the cell before it, or 0 for the start |
 */
inline void pathNodeInit(PathWork *work, u16 id, u16 parent) {
    PathSearchNode *node = &work->nodes[id];
    PathSearchNode *prev;
    f32 remaining;
    f32 penalty;
    s32 kind;

    meshCellCentroid((MeshCorner *)meshTrianglesForCell(id), (struct PolygonPoint *)node->position);
    node->active = 1;
    node->closed = 1;
    node->parent = parent;
    node->left = 0;
    node->right = 0;
    remaining = pointDistanceApprox(node->position, work->target);
    if (parent == 0) {
        node->cost = 0.0f;
    } else {
        prev = &work->nodes[parent];
        kind = meshCellCostClass(parent);
        penalty = work->weights[parent] * 1000.0f + 200.0f + D_80135840[kind];
        node->cost = prev->cost + pointDistanceApprox(prev->position, node->position) + penalty;
    }
    node->total = node->cost + remaining;
}

/**
 * Put a cell into the tree of open cells, ordered by total cost.
 * @param tree the search
 * @param item the cell |
 */
inline void pathTreeInsert(PathWork *tree, u16 item) {
    u16 *link = &tree->root;
    PathSearchNode *node = &tree->nodes[item];
    PathSearchNode *parent;
    f32 key;

    node->closed = 0;
    node->left = 0;
    node->right = 0;
    key = node->total;
    while (*link != 0) {
        parent = &tree->nodes[*link];
        if (key <= parent->total) {
            link = &parent->left;
        } else {
            link = &parent->right;
        }
    }
    *link = item;
}
#include "game/sys_80076000.h"
#include "shared/bt_path_search.h"

u16 *pathNodeLeftmostLink(PathSearchNode *pool, PathSearchNode *record)
{
    u16 *link;

    while ((link = &record->left), *link != 0) {
        record = &pool[*link];
    }
    return link;
}

#include <ultra64.h>
#include "shared/bt_records.h"
#include "shared/bt_externs.h"

PathSearchNode *pathNodeAllocate(PathSearchNode *pool, u16 *freeHead) {
    PathSearchNode *node;
    PathSearchNode *tail;
    u16 children;
    u16 next;

    node = &pool[*freeHead];
    children = node->right;
    next = node->left;
    if (children == 0) {
        *freeHead = next;
    } else {
        u16 *link;
        tail = &pool[children];
        while (*(link = &tail->left) != 0) {
            tail = &pool[*link];
        }
        *link = next;
        *freeHead = children;
    }
    node->closed = 1;
    node->right = 0;
    node->left = 0;
    return node;
}
#include "game/sys_80076000.h"
#include "shared/bt_path_search.h"

s32 pathTreeRemove(PathWork *tree, u16 id) {
    s32 removed = 0;
    u16 *link = &tree->root;
    f32 key = tree->nodes[id].total;

    for (;;) {
        u16 index = *link;

        if (index == id) {
            PathSearchNode *node = &tree->nodes[index];
            u16 right = node->right;
            u16 left = node->left;

            if (right == 0) {
                *link = left;
            } else {
                u16 *slot;
                PathSearchNode *last = &tree->nodes[right];

                while (*(slot = &last->left) != 0) {
                    last = &tree->nodes[*slot];
                }
                *slot = left;
                *link = right;
            }
            removed = 1;
            node->closed = 1;
            node->right = 0;
            node->left = 0;
            break;
        }
        if (index == 0) {
            break;
        }
        if (key <= tree->nodes[index].total) {
            link = &tree->nodes[index].left;
        } else {
            link = &tree->nodes[index].right;
        }
    }
    return removed;
}

static inline void spliceRightSubtree(PathWork *tree, u16 *parentSlot, u16 right, u16 left) {
    if (right == 0) {
        *parentSlot = left;
    } else {
        PathSearchNode *node = &tree->nodes[right];
        u16 *slot;

        while (*(slot = &node->left) != 0) {
            node = &tree->nodes[*slot];
        }
        *slot = left;
        *parentSlot = right;
    }
}

u16 pathTreePopMin(PathWork *tree) {
    u16 dummy;
    u16 *slot;
    u16 *parentSlot;
    PathSearchNode *node;
    PathSearchNode *minNode;
    u16 index;
    u16 left;
    u16 right;

    index = 0;
    slot = &tree->root;
    dummy = 0;
    node = 0;
    parentSlot = &dummy;
    while (*slot != 0) {
        parentSlot = slot;
        node = &tree->nodes[*slot];
        slot = &node->left;
    }
    if (node != 0) {
        index = *parentSlot;
        minNode = &tree->nodes[index];
        right = minNode->right;
        left = minNode->left;
        spliceRightSubtree(tree, parentSlot, right, left);
        minNode->closed = 1;
        minNode->right = 0;
        minNode->left = 0;
    }
    return index;
}
/**
 * Turn the result of a search into the path of the unit, one crossed edge for each step.
 * @param work the search |
 */
void meshPathBuildFromParents(PathWork *work) {
    U16HistoryQueue *queue = work->queue;
    u16 id = work->goal;
    u16 parent;
    MeshCell *cell;
    u16 edge;
    u16 i;

    historyTruncate(queue, 0);
    while ((parent = work->nodes[id].parent) != 0) {
        cell = (MeshCell *)meshTrianglesForCell(id);
        edge = 0;
        for (i = 0; i < 3; i++) {
            if (parent == cell->corners[i].neighbor / 3) {
                edge = id * 3 + i;
                break;
            }
        }
        if (!historyQueuePush(queue, edge)) {
            break;
        }
        id = parent;
    }
}

#include "game/world_data.h"

/**
 * Look at the next cell from a cell of the search: add it, or lead to it by the shorter way.
 * @param work the search
 * @param id the cell the search stands on
 * @param next the cell next to it
 */
static inline void pathSearchVisit(PathWork *work, u16 id, u16 next) {
    PathSearchNode *node = &work->nodes[next];
    f32 cost;

    if (node->active) {
        cost = pathStepCost(work, node, id);
        if (!(node->cost <= cost)) {
            if (!node->closed) {
                pathTreeRemove(D_80135830, next);
            }
            node->parent = id;
            node->total = cost + (node->total - node->cost);
            node->cost = cost;
            pathTreeInsert(D_80135830, next);
        }
    } else {
        pathNodeInit(work, next, id);
        pathTreeInsert(D_80135830, next);
    }
}

/**
 * Find the cheapest path for a unit and write it into its route.
 * @param path not read
 * @param from not read
 * @param to the point to reach
 * @param unit the unit
 * @return the cell of the target, or 0 when there is no path
 */
u16 meshPathSearchRun(u8 *path, f32 *from, f32 *to, CombatUnit *unit) {
    s32 found;
    s32 cell;
    u16 id, i, next;

    meshPathSearchExpand(D_80135830, 0, (struct PolygonPoint *)to, 0, unit, &D_auto_80328458);
    pathNodeInit(D_80135830, D_80135830->startCell, 0);
    pathTreeInsert(D_80135830, D_80135830->startCell);
    found = 0;
    while ((id = pathTreePopMin(D_80135830)) != 0) {
        if (id == D_80135830->goal) {
            found = 1;
            break;
        }
        cell = meshTrianglesForCell(id);
        for (i = 0; i < 3; i++) {
            if (((MeshCell *)cell)->corners[i].neighbor != 0) {
                next = ((MeshCell *)cell)->corners[i].neighbor / 3;
                if (meshCellCostClass(next) <= D_80135830->costLimit) {
                    pathSearchVisit(D_80135830, id, next);
                }
            }
        }
    }
    aiClearVisibleSlots(D_80135830->weights, D_80135830->unit, &D_80135830->team->own);
    if (found) {
        meshPathBuildFromParents(D_80135830);
        return D_80135830->startCell;
    }
    return 0;
}

typedef struct PathEdge {
    u16 id, neighbor;
    s32 open;
    struct PolygonPoint point;
    f32 distance;
    s32 spare; /* nothing reads or writes it */
} PathEdge;

/**
 * Pick the edges a straight line enters and leaves a cell by, or the next best open ones.
 * @param id the cell
 * @param point the point the line leads to
 * @param checkFirst nonzero when the first edge has to be open
 * @param checkSecond nonzero when the second edge has to be open
 * @param first where the first edge goes
 * @param second where the second edge goes
 * @return 1 when both edges were found, else 0
 */
s32 meshPathFindCrossingEdge(u16 id, f32 *point, s32 checkFirst, s32 checkSecond, u16 *first, u16 *second) {
    PathEdge edges[3];
    s32 cell = meshTrianglesForCell(id);
    s32 firstFound = 0;
    s32 secondFound = 0;
    f32 a = 16000.0f;
    f32 b = 0.01f;
    u16 left = 0, right = 0;
    u16 i, other;

    *first = 0;
    *second = 0;
    if (cell == 0) {
        return 0;
    }
    for (i = 0; i < 3; i++) {
        PathEdge *edge = &edges[i];
        u16 id3 = id * 3 + i;
        s32 open = 0;
        u16 neighbor = ((MeshCell *)cell)->corners[i].neighbor;

        edge->id = id3;
        edge->neighbor = neighbor;
        if (neighbor != 0) {
            open = !meshCellEnabled(neighbor / 3);
        }
        edge->open = open;
        meshEdgeMidpointPoint(id3, &edge->point);
        edge->distance = pointDistanceApprox((f32 *)&edge->point, point);
        if (a < edges[i].distance) {
            a = edges[i].distance;
            left = i;
        }
        if (b < edges[i].distance) {
            b = edges[i].distance;
            right = i;
        }
    }
    if (left == right) {
        right = (left + 1) % 3;
    }
    other = 3 - (left + right);
    if (!checkFirst || edges[left].open) {
        *first = edges[left].id;
        firstFound = 1;
    } else if (edges[other].open) {
        *first = edges[other].id;
        firstFound = 1;
    }
    if (!checkSecond || edges[right].open) {
        *second = edges[right].id;
        secondFound = 1;
    } else if (edges[other].open) {
        *second = edges[other].id;
        secondFound = 1;
    }
    return firstFound & secondFound;
}

/**
 * Fill a path with the edges a straight line to the target crosses, for the next three cells.
 * @param queue the path
 * @param start the ground point to start at
 * @param target the ground point to reach
 * @return the cell the route ends in, or 0 when the line leaves the mesh
 */
s32 meshPathBuildStraightRoute(U16HistoryQueue *queue, f32 *start, f32 *target) {
    u16 cell = meshPathHistoryRebuild(queue, start);
    u16 first, second, i;
    u16 steps = 3;

    historyTruncate(queue, 0);
    for (i = 0; i < steps; i++) {
        if (!meshPathFindCrossingEdge(cell, target, 0, 1, &first, &second)) {
            return 0;
        }
        historyQueuePush(queue, second);
        cell = second / 3;
    }
    return cell;
}

#include "game/sys_80076000.h"

void meshSelectCell(u16 arg0) {
    s32 temp_v0;

    D_80135838 = arg0;
    temp_v0 = meshTrianglesForCell(arg0 & 0xFFFF);
    D_8013583C = temp_v0;
    meshCellCentroid((const struct MeshCorner *)temp_v0, &D_80328450);
}

/**
 * Find the open cell whose center is nearest to a point.
 * @param point the ground point
 * @return the cell
 */
u16 meshFindNearestCell(f32 *point) {
    u16 best = 16000;
    f32 result = 0.0f;
    u16 id, i;
    f32 center[2];
    f32 distance;
    s32 cell;
    struct PolygonPoint *vertex;

    for (id = 1; id < D_80135834->cellCount; id++) {
        if (!meshCellEnabled(id)) {
            cell = meshTrianglesForCell(id);
            center[1] = 0.0f;
            center[0] = 0.0f;
            for (i = 0; i < 3; i++) {
                vertex = &D_80135834->vertices[((MeshCell *)cell)->corners[i].vertex];
                center[1] += vertex->x;
                center[0] += vertex->y;
            }
            center[1] /= 3.0f;
            center[0] /= 3.0f;
            distance = pointDistanceApprox(point, center);
            if (distance < best) {
                best = distance;
                result = id;
            }
        }
    }
    return result;
}

#include "game/mapped_calls.h"

#ifdef NON_MATCHING
inline u16 meshCellFirstBlockedEdge(u16 cell) {
    s32 corners = meshTrianglesForCell(cell);
    u16 edge = 0;
    u16 i;

    for (i = 0; i < 3; i++) {
        if (((MeshCell *)corners)->corners[i].neighbor != 0 && !meshCellEnabled(((MeshCell *)corners)->corners[i].neighbor / 3)) {
            edge = cell * 3 + i;
            break;
        }
    }
    if (edge == 0) {
        edge = cell * 3;
    }
    return edge;
}

u16 meshCountOpenTrianglesNearPoint(f32 *point) {
    return meshCellFirstBlockedEdge(meshFindNearestCell(point));
}
#else
INCLUDE_ASM("span_1000", meshCellFirstBlockedEdge);
INCLUDE_ASM("span_1000", meshCountOpenTrianglesNearPoint);
#endif

#include "game/ai_commands.h"

u8 *meshArenaAllocate(u32 size) {
    u8 *cursor = D_80135834->section04;

    cursor += (u32)cursor & 7;
    D_80135834->section04 = cursor + ((size & 7) + size);
    return cursor;
}
#include "shared/bt_span_1000_code_80091a60.h"
#include "shared/bt_navigation_mesh.h"
#include "game/sys_80076000.h"
void meshSetField20(s32 arg0) {
    D_80135834->loadStage = arg0;
}

void meshCornerClear(u16 index) {
    MeshCorner *corner = &D_80135834->corners[index];
    corner->vertex = 0;
    corner->neighbor = 0;
}

s32 meshTrianglesForCell(s32 index) {
    u32 cell = index & 0xFFFF;

    if (cell < D_80135834->cellCount) {
        if (cell != 0) {
            return (s32)&D_80135834->triangles[cell * 3];
        }
    }
    return 0;
}

s32 meshCornersForIndex(s32 index) {
    u32 cell = ((index & 0xFFFF) / 3U) & 0xFFFF;

    if (cell < D_80135834->cellCount) {
        if (cell != 0) {
            return (s32)&D_80135834->corners[index & 0xFFFF];
        }
    }
    return 0;
}

#include "game/sys_80076000.h"
#include "shared/bt_navigation_mesh.h"


struct PolygonPoint *meshVertexById(u32 id)
{
    id &= 0xFFFF;
    if (id >= D_80135834->vertexCount) {
        return 0;
    }
    if (id == 0) {
        return 0;
    }
    return &D_80135834->vertices[id];
}

void meshLoadQuadVertices(u16 *indices, struct PolygonPoint *out) {
    u16 i;

    for (i = 0; i < 4; i++) {
        struct PolygonPoint *vertex;
        struct PolygonPoint *dst;
        u16 index = indices[i];

        if (index >= D_80135834->vertexCount) {
            vertex = 0;
        } else if (index == 0) {
            vertex = 0;
        } else {
            vertex = &D_80135834->vertices[index];
        }
        dst = &out[i];
        dst->x = vertex->x;
        dst->y = vertex->y;
    }
}
