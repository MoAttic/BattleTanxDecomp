#include "game/history_queue.h"
#include "game/world_calls.h"
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include <ultra64.h>
#include "shared/bt_span_1000_code_800d1ad0.h"
#include "include_asm.h"
#include "shared/bt_span_1000_code_800dad5c.h"
#include "shared/bt_navigation_mesh.h"
#include "shared/bt_ai_team.h"
#include "shared/bt_span_1000_code_8007a470.h"
#include "shared/bt_unit.h"
#include "game/navigation_data.h"
#include "span_1000/code_800dda08.h"

void historyInit(void) {
}

float historyDistanceLimit(void) {
    f32 distance;
    f32 limit;

    distance = (f32)viewDistance;
    limit = historyDefaultDistance;
    if (historyDistanceThreshold < distance) {
        limit = distance * historyDistanceScale;
    }
    return limit;
}

InlineBuffer *historyInitBuffer(InlineBuffer *buffer) {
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

inline void historyCheckBlocked(U16HistoryQueue *queue) {
    u16 i;
    u16 count;
    u16 edge;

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

#ifdef NON_MATCHING
s32 historyQueueDropOldest(U16HistoryQueue *queue, u16 amount) {
    if (queue->count < 2) {
        historyCheckBlocked(queue);
        return 0;
    }
    if (amount > queue->count - 1) {
        amount = queue->count - 1;
    }
    queue->readIndex = (queue->readIndex + amount) % queue->capacity;
    queue->count -= amount;
    queue->historyCount += amount;
    historyCheckBlocked(queue);
    return 1;
}
#else
INCLUDE_ASM("span_1000", historyQueueDropOldest);
#endif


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


inline s32 historyQueuePush(U16HistoryQueue *queue, u16 value) {
    u16 index;
    if (queue->count < queue->capacity) {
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
    return 0;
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

void counterSlotUpdate(u8 *workspace, u16 index, s32 arg2, u16 increment)
{
    if (increment == 0) {
        workspace[index] = 0;
    } else {
        workspace[index]++;
    }
}

void aiClearVisibleSlots(u8 *slots, CombatUnit *skip, AiGroup *group) {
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

#ifdef NON_MATCHING
void meshPathScoreUnitsNearCell(s32 arg0, s32 arg1, void *arg2) {
    CombatUnit *temp_v0;
    f32 temp_f0;
    f32 temp_f20;
    f32 temp_f2;
    s32 var_s1;
    s32 var_v1;
    u16 temp_v1;
    u8 *temp_v1_2;
    void *var_s2;

    var_s1 = 0;
    if ((s32) (*(u16 *)((u8 *)(arg2) + 0x26)) > 0) {
        temp_f20 = D_8007439C;
        var_s2 = arg2;
        do {
            temp_v0 = unitGetRecord((*(s16 *)((u8 *)(var_s2) + 8)));
            if ((temp_v0->visible != 0) && (temp_v0 != arg1) && !(temp_v0->flags & 4) && (unitIsState1(temp_v0) == 0)) {
                temp_f0 = positionDistanceApprox(arg1 + 0x24, temp_v0->position);
                if (!(D_auto_800743A0 < temp_f0)) {
                    temp_f2 = temp_f0 / D_auto_800743A4;
                    if (temp_f20 <= temp_f2) {
                        var_v1 = (s32) (temp_f2 - temp_f20) | 0x80000000;
                    } else {
                        var_v1 = (s32) temp_f2;
                    }
                    temp_v1 = temp_v0->route.slot;
                    if ((4 - var_v1) & 0xFFFF) {
                        temp_v1_2 = temp_v1 + arg0;
                        *temp_v1_2 += 1;
                    } else {
                        *(u8 *)(temp_v1 + arg0) = 0;
                    }
                }
            }
            var_s1 += 1;
            var_s2 += 2;
        } while (var_s1 < (s32) (*(u16 *)((u8 *)(arg2) + 0x26)));
    }
}


void meshPathSearchExpand(void *arg0, s32 unused1, void *arg2, s32 unused3, void *arg4, s32 arg5) {
    U16HistoryQueue queue;
    u16 entries[248];
    AiTeam *temp_v0;
    CombatUnit *temp_v0_2;
    f32 temp_f0;
    f32 temp_f20;
    f32 temp_f2;
    u8 *temp_s4;
    s32 var_a0;
    s32 var_s2;
    s32 var_v1;
    s8 *temp_v1;
    u16 temp_v1_2;
    u8 *temp_v1_3;
    u8 *temp_v1_4;

    var_a0 = 0;
    queue.data = entries;
    queue.readIndex = queue.oldestIndex = 0;
    queue.count = queue.historyCount = 0;
    queue.capacity = 248;
    queue.blocked = 0;
    do {
        temp_v1 = ((var_a0 & 0xFFFF) * 0x18) + arg0;
        var_a0 += 1;
        *temp_v1 = 0;
    } while ((u32) (var_a0 & 0xFFFF) < 0xBB8U);
    (*(f32 *)((u8 *)(arg0) + 0x11944)) = (f32) (*(f32 *)((u8 *)(arg4) + 0x24));
    (*(void **)((u8 *)(arg0) + 0x11948)) = (void *) (arg4 + 0x134);
    (*(f32 *)((u8 *)(arg0) + 0x11940)) = (f32) (*(f32 *)((u8 *)(arg4) + 0x2C));
    (*(s16 *)((u8 *)(arg0) + 0x11954)) = meshPathHistoryRebuild(&queue, arg2);
    if ((*(u8 *)((u8 *)(arg4) + 0x35A)) != 0) {
        (*(s16 *)((u8 *)(arg4) + 0x346)) = meshPathHistoryRebuild(&queue, arg0 + 0x11940);
    }
    (*(s16 *)((u8 *)(arg0) + 0x11958)) = 0;
    (*(s32 *)((u8 *)(arg0) + 0x1194C)) = arg5;
    (*(u16 *)((u8 *)(arg0) + 0x11956)) = (u16) (*(s16 *)((u8 *)(arg4) + 0x346));
    if (arg4 == NULL) {
        (*(AiTeam **)((u8 *)(arg0) + 0x11950)) = NULL;
    } else {
        var_s2 = 0;
        temp_v0 = &D_8033A980[playerGetRecord((u16) (*(u8 *)((u8 *)(arg4) + 4)))->team];
        (*(AiTeam **)((u8 *)(arg0) + 0x11950)) = temp_v0;
        temp_s4 = (*(u8 **)((u8 *)(arg0) + 0x1194C));
        if ((s32) temp_v0->own.unitCount > 0) {
            temp_f20 = D_800743A8;
            do {
                temp_v0_2 = unitGetRecord(temp_v0->own.unitIds[var_s2]);
                if ((temp_v0_2->visible != 0) && (temp_v0_2 != arg4) && !(temp_v0_2->flags & 4) && (unitIsState1(temp_v0_2) == 0)) {
                    temp_f0 = positionDistanceApprox(arg4 + 0x24, temp_v0_2->position);
                    if (!(D_auto_800743AC < temp_f0)) {
                        temp_f2 = temp_f0 / D_auto_800743B0;
                        if (temp_f20 <= temp_f2) {
                            var_v1 = (s32) (temp_f2 - temp_f20) | 0x80000000;
                        } else {
                            var_v1 = (s32) temp_f2;
                        }
                        temp_v1_2 = temp_v0_2->route.slot;
                        if ((4 - var_v1) & 0xFFFF) {
                            temp_v1_3 = temp_v1_2 + temp_s4;
                            *temp_v1_3 += 1;
                        } else {
                            *(temp_v1_2 + temp_s4) = 0;
                        }
                    }
                }
                var_s2 += 1;
            } while (var_s2 < (s32) temp_v0->own.unitCount);
        }
    }
    temp_v1_4 = arg5 + (*(u16 *)((u8 *)(arg0) + 0x11956));
    if (*temp_v1_4 != 0) {
        *temp_v1_4 = 0;
    }
    (*(s32 *)((u8 *)(arg0) + 0x11960)) = 0;
    (*(s32 *)((u8 *)(arg0) + 0x11964)) = 2;
    if (meshCellEnabled((u16) (*(s16 *)((u8 *)(arg4) + 0x346))) & 0xFF) {
        (*(s32 *)((u8 *)(arg0) + 0x11964)) = 3;
        (*(s32 *)((u8 *)(arg0) + 0x11960)) = (s32) ((*(s32 *)((u8 *)(arg0) + 0x11960)) | 1);
    }
    if (meshCellEnabled((u16) (*(s16 *)((u8 *)(arg0) + 0x11954))) & 0xFF) {
        (*(s32 *)((u8 *)(arg0) + 0x11964)) = 3;
        (*(s32 *)((u8 *)(arg0) + 0x11960)) = (s32) ((*(s32 *)((u8 *)(arg0) + 0x11960)) | 2);
    }
    (*(void **)((u8 *)(arg0) + 0x1195C)) = arg4;
}
#else
INCLUDE_ASM("span_1000", meshPathScoreUnitsNearCell);
INCLUDE_ASM("span_1000", meshPathSearchExpand);
#endif
