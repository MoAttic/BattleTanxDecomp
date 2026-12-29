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

INCLUDE_RODATA("span_1000", D_800743F4);
INCLUDE_RODATA("span_1000", D_800743FC);
INCLUDE_RODATA("span_1000", D_80074404);
INCLUDE_RODATA("span_1000", D_80074414);
INCLUDE_RODATA("span_1000", D_8007441C);
#include "shared/bt_path_search.h"
#include "shared/bt_span_1000_code_800e0b00.h"
#include "shared/bt_span_1000_code_800d1ad0.h"


f32 pathStepCost(PathWork *work, PathSearchNode *next, u16 id) {
    PathSearchNode *node = &work->nodes[id];
    s32 kind = meshCellCostClass(id);
    f32 penalty = work->weights[id] * D_800743F4 + D_auto_800743F8 + D_80135840[kind];

    return node->cost + pointDistanceApprox(node->position, next->position) + penalty;
}

void pathNodeInit(PathWork *work, u16 id, u16 parent) {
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
        penalty = work->weights[parent] * D_800743FC + D_auto_80074400 + D_80135840[kind];
        node->cost = prev->cost + pointDistanceApprox(prev->position, node->position) + penalty;
    }
    node->total = node->cost + remaining;
}

void pathTreeInsert(void *tree, u16 item) {
    f32 key;
    u16 *link;
    u16 index;
    void *node;
    void *parent;

    link = tree + 0x11958;
    node = tree + ((item & 0xFFFF) * 0x18);
    (*(s8 *)((u8 *)(node) + 1)) = 0;
    (*(s16 *)((u8 *)(node) + 4)) = 0;
    (*(s16 *)((u8 *)(node) + 6)) = 0;
    index = *link;
    key = (*(f32 *)((u8 *)(node) + 0xC));
    if (index != 0) {
        do {
            parent = tree + (index * 24);
            link = parent + 4;
            if (!(key <= (*(f32 *)((u8 *)(parent) + 0xC)))) {
                link = parent + 6;
            }
            index = *link;
        } while (index != 0);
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
#ifdef NON_MATCHING
void meshPathBuildFromParents(PathWork *work) {
    U16HistoryQueue *queue = work->queue;
    u16 id = work->goal;
    u16 parent;
    MeshCorner *cell;
    u16 edge;
    u16 i;

    historyTruncate(queue, 0);
    while ((parent = work->nodes[id].parent) != 0) {
        cell = (MeshCorner *)meshTrianglesForCell(id);
        edge = 0;
        for (i = 0; i < 3; i++) {
            if (cell[i].neighbor / 3 == parent) {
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
#else
INCLUDE_ASM("span_1000", meshPathBuildFromParents);
#endif

#include "game/world_data.h"

#ifdef NON_MATCHING
u16 meshPathSearchRun(s32 arg0,s32 arg1,s32 arg2,s32 arg3) {
    s32 sp1C;
    s32 sp24;
    CombatUnit *temp_v0_9;
    PathSearchNode *temp_s0;
    PathSearchNode *temp_s0_4;
    PathSearchNode *temp_s0_5;
    PathSearchNode *temp_s1_2;
    PathSearchNode *temp_v0;
    PathSearchNode *temp_v0_5;
    PathSearchNode *temp_v0_7;
    PathWork *temp_s0_3;
    PathWork *temp_s2;
    f32 temp_f0;
    f32 temp_f20;
    f32 temp_f20_2;
    f32 temp_f22;
    f32 temp_f2;
    f32 temp_f2_2;
    s32 temp_s0_2;
    s32 temp_s4;
    s32 temp_s5_2;
    s32 var_s1;
    s32 var_s6;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v0_3;
    u16 *var_a0;
    u16 *var_a0_2;
    u16 *var_a0_3;
    u16 temp_a0;
    u16 temp_a2;
    u16 temp_s2_2;
    u16 temp_s5;
    u16 temp_v0_3;
    u16 var_v1;
    u16 var_v1_2;
    u16 var_v1_3;
    u8 *temp_s1;
    u8 *temp_s2_3;
    void *temp_s3;
    void *temp_v0_2;
    void *temp_v0_4;
    void *temp_v0_6;
    void *temp_v0_8;
    void *var_s2;

    meshPathSearchExpand(D_80135830, 0, arg2, 0, arg3, &D_auto_80328458);
    temp_s2 = D_80135830;
    temp_a0 = (*(u16 *)((u8 *)(temp_s2) + 0x11954));
    temp_s0 = &temp_s2->nodes[temp_a0];
    temp_s1 = &temp_s0->position[0];
    meshCellCentroid(meshTrianglesForCell((s32) temp_a0), (struct PolygonPoint *) temp_s1);
    temp_s0->active = 1;
    temp_s0->closed = 1;
    (*(s16 *)((u8 *)(temp_s0) + 2)) = 0;
    temp_s0->left = 0;
    temp_s0->right = 0;
    temp_f0 = pointDistanceApprox((f32 *) temp_s1, temp_s2->target);
    (*(f32 *)((u8 *)(temp_s0) + 8)) = 0.0f;
    (*(f32 *)((u8 *)(temp_s0) + 0xC)) = (f32) (temp_f0 + (*(f32 *)((u8 *)(temp_s0) + 8)));
    temp_a2 = (*(u16 *)((u8 *)(D_80135830) + 0x11954));
    var_a0 = &D_80135830->root;
    temp_v0 = &D_80135830->nodes[temp_a2];
    temp_v0->closed = 0;
    temp_v0->left = 0;
    temp_v0->right = 0;
    var_v1 = D_80135830->root;
    if (var_v1 != 0) {
        var_v0 = var_v1 * 2;
        do {
            temp_v0_2 = (void *)D_80135830 + ((var_v0 + var_v1) * 8);
            var_a0 = temp_v0_2 + 4;
            if (!((*(f32 *)((u8 *)(temp_v0) + 0xC)) <= (*(f32 *)((u8 *)(temp_v0_2) + 0xC)))) {
                var_a0 = temp_v0_2 + 6;
            }
            var_v1 = *var_a0;
            var_v0 = var_v1 * 2;
        } while (var_v1 != 0);
    }
    *var_a0 = temp_a2;
    sp1C = 0;
loop_6:
    temp_v0_3 = pathTreePopMin(D_80135830);
    temp_s0_2 = temp_v0_3 & 0xFFFF;
    if (temp_s0_2 != 0) {
        if (temp_s0_2 != (*(u16 *)((u8 *)(D_80135830) + 0x11956))) {
            sp24 = meshTrianglesForCell(temp_s0_2);
            var_s6 = 0;
            do {
                temp_v0_4 = sp24 + ((var_s6 & 0xFFFF) * 4);
                if ((*(u16 *)((u8 *)(temp_v0_4) + 2)) != 0) {
                    temp_s5 = (*(u16 *)((u8 *)(temp_v0_4) + 2)) / 3;
                    temp_s2_2 = temp_s5 & 0xFFFF;
                    temp_s0_3 = D_80135830;
                    if ((u32) (*(u32 *)((u8 *)(temp_s0_3) + 0x11964)) >= meshCellCostClass(temp_s2_2)) {
                        temp_s1_2 = &temp_s0_3->nodes[temp_s2_2];
                        if (temp_s1_2->active != 0) {
                            temp_s0_4 = &temp_s0_3->nodes[temp_s0_2];
                            temp_f20 = ((f32) *(u8 *)((*(s32 *)((u8 *)(temp_s0_3) + 0x1194C)) + temp_s0_2) * D_80074404) + D_auto_80074408 + D_80135840[meshCellCostClass((u16) temp_s0_2)];
                            temp_f2 = (*(f32 *)((u8 *)(temp_s0_4) + 8)) + pointDistanceApprox(&temp_s0_4->position[0], &temp_s1_2->position[0]) + temp_f20;
                            if (!((*(f32 *)((u8 *)(temp_s1_2) + 8)) <= temp_f2)) {
                                if (temp_s1_2->closed == 0) {
                                    pathTreeRemove((PathWork *) D_80135830, temp_s2_2);
                                }
                                (*(u16 *)((u8 *)(temp_s1_2) + 2)) = temp_v0_3;
                                temp_f2_2 = temp_f2 + ((*(f32 *)((u8 *)(temp_s1_2) + 0xC)) - (*(f32 *)((u8 *)(temp_s1_2) + 8)));
                                (*(f32 *)((u8 *)(temp_s1_2) + 8)) = temp_f2;
                                var_a0_2 = &D_80135830->root;
                                temp_v0_5 = &D_80135830->nodes[temp_s2_2];
                                (*(f32 *)((u8 *)(temp_s1_2) + 0xC)) = temp_f2_2;
                                temp_v0_5->closed = 0;
                                temp_v0_5->left = 0;
                                temp_v0_5->right = 0;
                                var_v1_2 = D_80135830->root;
                                if (var_v1_2 != 0) {
                                    var_v0_2 = var_v1_2 * 2;
                                    do {
                                        temp_v0_6 = (void *)D_80135830 + ((var_v0_2 + var_v1_2) * 8);
                                        var_a0_3 = temp_v0_6 + 4;
                                        if (!((*(f32 *)((u8 *)(temp_v0_5) + 0xC)) <= (*(f32 *)((u8 *)(temp_v0_6) + 0xC)))) {
                                            var_a0_3 = temp_v0_6 + 6;
                                        }
                                        var_v1_2 = *var_a0_3;
                                        var_v0_2 = var_v1_2 * 2;
                                    } while (var_v1_2 != 0);
                                    *var_a0_3 = temp_s5;
                                } else {
                                    goto block_29;
                                }
                            }
                        } else {
                            temp_s2_3 = &temp_s1_2->position[0];
                            meshCellCentroid(meshTrianglesForCell((s32) temp_s2_2), (struct PolygonPoint *) temp_s2_3);
                            temp_s1_2->active = 1;
                            temp_s1_2->closed = 1;
                            (*(u16 *)((u8 *)(temp_s1_2) + 2)) = temp_v0_3;
                            temp_s1_2->left = 0;
                            temp_s1_2->right = 0;
                            temp_f22 = pointDistanceApprox((f32 *) temp_s2_3, temp_s0_3->target);
                            if (temp_s0_2 == 0) {
                                (*(f32 *)((u8 *)(temp_s1_2) + 8)) = 0.0f;
                            } else {
                                temp_s0_5 = &temp_s0_3->nodes[temp_s0_2];
                                temp_f20_2 = ((f32) *(u8 *)((*(s32 *)((u8 *)(temp_s0_3) + 0x1194C)) + temp_s0_2) * D_auto_8007440C) + D_auto_80074410 + D_80135840[meshCellCostClass((u16) temp_s0_2)];
                                (*(f32 *)((u8 *)(temp_s1_2) + 8)) = (f32) ((*(f32 *)((u8 *)(temp_s0_5) + 8)) + pointDistanceApprox(&temp_s0_5->position[0], (f32 *) temp_s2_3) + temp_f20_2);
                            }
                            var_a0_2 = &D_80135830->root;
                            temp_v0_7 = &D_80135830->nodes[temp_s5 & 0xFFFF];
                            (*(f32 *)((u8 *)(temp_s1_2) + 0xC)) = (f32) ((*(f32 *)((u8 *)(temp_s1_2) + 8)) + temp_f22);
                            temp_v0_7->closed = 0;
                            temp_v0_7->left = 0;
                            temp_v0_7->right = 0;
                            var_v1_3 = D_80135830->root;
                            if (var_v1_3 != 0) {
                                var_v0_3 = var_v1_3 * 2;
                                do {
                                    temp_v0_8 = (void *)D_80135830 + ((var_v0_3 + var_v1_3) * 8);
                                    var_a0_2 = temp_v0_8 + 4;
                                    if (!((*(f32 *)((u8 *)(temp_v0_7) + 0xC)) <= (*(f32 *)((u8 *)(temp_v0_8) + 0xC)))) {
                                        var_a0_2 = temp_v0_8 + 6;
                                    }
                                    var_v1_3 = *var_a0_2;
                                    var_v0_3 = var_v1_3 * 2;
                                } while (var_v1_3 != 0);
                            }
block_29:
                            *var_a0_2 = temp_s5;
                        }
                    }
                }
                var_s6 += 1;
            } while ((u32) (var_s6 & 0xFFFF) < 3U);
            goto loop_6;
        }
        sp1C = 1;
    }
    temp_s3 = (*(void **)((u8 *)(D_80135830) + 0x11950));
    temp_s5_2 = (*(s32 *)((u8 *)(D_80135830) + 0x1194C));
    temp_s4 = (*(s32 *)((u8 *)(D_80135830) + 0x1195C));
    if (temp_s3 != NULL) {
        var_s1 = 0;
        if ((s32) (*(u16 *)((u8 *)(temp_s3) + 0x26)) > 0) {
            var_s2 = temp_s3;
            do {
                temp_v0_9 = unitGetRecord((*(s16 *)((u8 *)(var_s2) + 8)));
                if ((temp_v0_9->visible != 0) && (temp_v0_9 != temp_s4) && !(temp_v0_9->flags & 4) && (unitIsState1(temp_v0_9) == 0)) {
                    *(u8 *)(temp_s5_2 + temp_v0_9->route.slot) = 0;
                }
                var_s1 += 1;
                var_s2 += 2;
            } while (var_s1 < (s32) (*(u16 *)((u8 *)(temp_s3) + 0x26)));
        }
    }
    if (sp1C == 0) {
        return 0U;
    }
    meshPathBuildFromParents((PathWork *) D_80135830);
    return (*(u16 *)((u8 *)(D_80135830) + 0x11954));
}
#else
INCLUDE_ASM("span_1000", meshPathSearchRun);
#endif

typedef struct PathEdge {
    u16 id, neighbor;
    s32 open;
    struct PolygonPoint point;
    f32 distance;
    s32 spare; /* nothing reads or writes it */
} PathEdge;

#ifdef NON_MATCHING
s32 meshPathFindCrossingEdge(u16 id, f32 *point, s32 checkFirst, s32 checkSecond, u16 *first, u16 *second) {
    PathEdge edges[3];
    s32 cell = meshTrianglesForCell(id);
    s32 firstFound = 0;
    f32 a = 16000.0f;
    f32 b = 0.01f;
    s32 secondFound = 0;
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
        u16 neighbor = ((MeshCorner *)cell)[i].neighbor;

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
#else
INCLUDE_ASM("span_1000", meshPathFindCrossingEdge);
#endif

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

#ifdef NON_MATCHING
s32 meshFindNearestCell(f32 *point) {
    u16 best = 16000;
    u16 result = 0;
    u16 id, i;
    f32 center[2];
    f32 distance;
    MeshCorner *cell;
    struct PolygonPoint *vertex;

    for (id = 1; id < D_80135834->cellCount; id++) {
        if (!meshCellEnabled(id)) {
            cell = (MeshCorner *)meshTrianglesForCell(id);
            center[0] = center[1] = 0.0f;
            for (i = 0; i < 3; i++) {
                vertex = &D_80135834->vertices[cell[i].vertex];
                center[1] += vertex->x;
                center[0] += vertex->y;
            }
            center[1] /= 3.0f;
            center[0] /= 3.0f;
            distance = pointDistanceApprox(point, center);
            if (distance < best) {
                best = (u16)distance;
                result = id;
            }
        }
    }
    return result;
}

#include "game/mapped_calls.h"

s32 meshCellFirstBlockedEdge(s32 arg0) {
    MeshCorner *triangles = (MeshCorner *)meshTrianglesForCell(arg0 & 0xFFFF);
    s32 edge = 0;
    s32 i;

    for (i = 0; (u16)i < 3; i++) {
        u16 value = triangles[(u16)i].neighbor;

        if (value) {
            if (!(meshCellEnabled((value / 3) & 0xFFFF) & 0xFF)) {
                edge = i + (arg0 & 0xFFFF) * 3;
                break;
            }
        }
    }
    if ((edge & 0xFFFF) == 0) {
        edge = (arg0 & 0xFFFF) * 3;
    }
    return edge & 0xFFFF;
}

s32 meshCountOpenTrianglesNearPoint(void *point) {
    s32 cell = meshFindNearestCell(point);
    MeshCorner *triangles = (MeshCorner *)meshTrianglesForCell(cell & 0xFFFF);
    s32 edge = 0;
    s32 i;

    for (i = 0; (u16)i < 3; i++) {
        u16 value = triangles[(u16)i].neighbor;

        if (value) {
            if (!(meshCellEnabled((value / 3) & 0xFFFF) & 0xFF)) {
                edge = i + (cell & 0xFFFF) * 3;
                break;
            }
        }
    }
    if ((edge & 0xFFFF) == 0) {
        edge = (cell & 0xFFFF) * 3;
    }
    return edge & 0xFFFF;
}
#else
INCLUDE_ASM("span_1000", meshFindNearestCell);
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
