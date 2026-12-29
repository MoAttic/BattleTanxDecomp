#include "game/unit_actions.h"
#include "game/world_calls.h"
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "span_1000/code_800e9538.h"
#include "shared/bt_navigation_mesh.h"
#include "include_asm.h"
#include "game/mapped_data.h"

#include "game/sys_80076000.h"
#include "shared/bt_navigation_mesh.h"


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

typedef struct PathWork {
    PathSearchNode nodes[3000];
    f32 target[2];
    U16HistoryQueue *queue;
    u8 *weights;
    u8 reserved[6];
    u16 goal;
    u16 root;
} PathWork;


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

Unknown800DF58C *pathNodeAllocate(Unknown800DF58C *pool, u16 *freeHead) {
    Unknown800DF58C *node;
    Unknown800DF58C *tail;
    u16 children;
    u16 next;

    node = &pool[*freeHead];
    children = node->value06;
    next = node->value04;
    if (children == 0) {
        *freeHead = next;
    } else {
        u16 *link;
        tail = &pool[children];
        while (*(link = &tail->value04) != 0) {
            tail = &pool[*link];
        }
        *link = next;
        *freeHead = children;
    }
    node->value01 = 1;
    node->value06 = 0;
    node->value04 = 0;
    return node;
}
#include "game/sys_80076000.h"
#include "shared/bt_path_search.h"

s32 pathTreeRemove(PathSearch *tree, u16 id) {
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

static inline void spliceRightSubtree(Unknown800DF6F4Part1 *tree, u16 *parentSlot, u16 right, u16 left) {
    if (right == 0) {
        *parentSlot = left;
    } else {
        Unknown800DF6F4 *node = &tree->value00[right];
        u16 *slot;

        while (*(slot = &node->value04) != 0) {
            node = &tree->value00[*slot];
        }
        *slot = left;
        *parentSlot = right;
    }
}

u16 pathTreePopMin(Unknown800DF6F4Part1 *tree) {
    u16 dummy;
    u16 *slot;
    u16 *parentSlot;
    Unknown800DF6F4 *node;
    Unknown800DF6F4 *minNode;
    u16 index;
    u16 left;
    u16 right;

    index = 0;
    slot = &tree->value11958;
    dummy = 0;
    node = 0;
    parentSlot = &dummy;
    while (*slot != 0) {
        parentSlot = slot;
        node = &tree->value00[*slot];
        slot = &node->value04;
    }
    if (node != 0) {
        index = *parentSlot;
        minNode = &tree->value00[index];
        right = minNode->value06;
        left = minNode->value04;
        spliceRightSubtree(tree, parentSlot, right, left);
        minNode->value01 = 1;
        minNode->value06 = 0;
        minNode->value04 = 0;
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

#include "game/world_data.h"

u16 meshPathSearchRun(s32 arg0,s32 arg1,s32 arg2,s32 arg3) {
    s32 sp1C;
    s32 sp24;
    CombatUnit *temp_v0_9;
    Unknown800DF6F4 *temp_s0;
    Unknown800DF6F4 *temp_s0_4;
    Unknown800DF6F4 *temp_s0_5;
    Unknown800DF6F4 *temp_s1_2;
    Unknown800DF6F4 *temp_v0;
    Unknown800DF6F4 *temp_v0_5;
    Unknown800DF6F4 *temp_v0_7;
    Unknown800DF6F4Part1 *temp_s0_3;
    Unknown800DF6F4Part1 *temp_s2;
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
    temp_s0 = &temp_s2->value00[temp_a0];
    temp_s1 = &temp_s0->reserved08[8];
    meshCellCentroid(meshTrianglesForCell((s32) temp_a0), (struct PolygonPoint *) temp_s1);
    temp_s0->value00 = 1;
    temp_s0->value01 = 1;
    (*(s16 *)((u8 *)(temp_s0) + 2)) = 0;
    temp_s0->value04 = 0;
    temp_s0->value06 = 0;
    temp_f0 = pointDistanceApprox((f32 *) temp_s1, (f32 *) &temp_s2->reserved18[0x11928]);
    (*(f32 *)((u8 *)(temp_s0) + 8)) = 0.0f;
    (*(f32 *)((u8 *)(temp_s0) + 0xC)) = (f32) (temp_f0 + (*(f32 *)((u8 *)(temp_s0) + 8)));
    temp_a2 = (*(u16 *)((u8 *)(D_80135830) + 0x11954));
    var_a0 = &D_80135830->value11958;
    temp_v0 = &D_80135830->value00[temp_a2];
    temp_v0->value01 = 0;
    temp_v0->value04 = 0;
    temp_v0->value06 = 0;
    var_v1 = D_80135830->value11958;
    if (var_v1 != 0) {
        var_v0 = var_v1 * 2;
        do {
            temp_v0_2 = D_80135830 + ((var_v0 + var_v1) * 8);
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
                        temp_s1_2 = &temp_s0_3->value00[temp_s2_2];
                        if (temp_s1_2->value00 != 0) {
                            temp_s0_4 = &temp_s0_3->value00[temp_s0_2];
                            temp_f20 = ((f32) *(u8 *)((*(s32 *)((u8 *)(temp_s0_3) + 0x1194C)) + temp_s0_2) * D_80074404) + D_auto_80074408 + D_80135840[meshCellCostClass((u16) temp_s0_2)];
                            temp_f2 = (*(f32 *)((u8 *)(temp_s0_4) + 8)) + pointDistanceApprox((f32 *) &temp_s0_4->reserved08[8], (f32 *) &temp_s1_2->reserved08[8]) + temp_f20;
                            if (!((*(f32 *)((u8 *)(temp_s1_2) + 8)) <= temp_f2)) {
                                if (temp_s1_2->value01 == 0) {
                                    pathTreeRemove((PathSearch *) D_80135830, temp_s2_2);
                                }
                                (*(u16 *)((u8 *)(temp_s1_2) + 2)) = temp_v0_3;
                                temp_f2_2 = temp_f2 + ((*(f32 *)((u8 *)(temp_s1_2) + 0xC)) - (*(f32 *)((u8 *)(temp_s1_2) + 8)));
                                (*(f32 *)((u8 *)(temp_s1_2) + 8)) = temp_f2;
                                var_a0_2 = &D_80135830->value11958;
                                temp_v0_5 = &D_80135830->value00[temp_s2_2];
                                (*(f32 *)((u8 *)(temp_s1_2) + 0xC)) = temp_f2_2;
                                temp_v0_5->value01 = 0;
                                temp_v0_5->value04 = 0;
                                temp_v0_5->value06 = 0;
                                var_v1_2 = D_80135830->value11958;
                                if (var_v1_2 != 0) {
                                    var_v0_2 = var_v1_2 * 2;
                                    do {
                                        temp_v0_6 = D_80135830 + ((var_v0_2 + var_v1_2) * 8);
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
                            temp_s2_3 = &temp_s1_2->reserved08[8];
                            meshCellCentroid(meshTrianglesForCell((s32) temp_s2_2), (struct PolygonPoint *) temp_s2_3);
                            temp_s1_2->value00 = 1;
                            temp_s1_2->value01 = 1;
                            (*(u16 *)((u8 *)(temp_s1_2) + 2)) = temp_v0_3;
                            temp_s1_2->value04 = 0;
                            temp_s1_2->value06 = 0;
                            temp_f22 = pointDistanceApprox((f32 *) temp_s2_3, (f32 *) &temp_s0_3->reserved18[0x11928]);
                            if (temp_s0_2 == 0) {
                                (*(f32 *)((u8 *)(temp_s1_2) + 8)) = 0.0f;
                            } else {
                                temp_s0_5 = &temp_s0_3->value00[temp_s0_2];
                                temp_f20_2 = ((f32) *(u8 *)((*(s32 *)((u8 *)(temp_s0_3) + 0x1194C)) + temp_s0_2) * D_auto_8007440C) + D_auto_80074410 + D_80135840[meshCellCostClass((u16) temp_s0_2)];
                                (*(f32 *)((u8 *)(temp_s1_2) + 8)) = (f32) ((*(f32 *)((u8 *)(temp_s0_5) + 8)) + pointDistanceApprox((f32 *) &temp_s0_5->reserved08[8], (f32 *) temp_s2_3) + temp_f20_2);
                            }
                            var_a0_2 = &D_80135830->value11958;
                            temp_v0_7 = &D_80135830->value00[temp_s5 & 0xFFFF];
                            (*(f32 *)((u8 *)(temp_s1_2) + 0xC)) = (f32) ((*(f32 *)((u8 *)(temp_s1_2) + 8)) + temp_f22);
                            temp_v0_7->value01 = 0;
                            temp_v0_7->value04 = 0;
                            temp_v0_7->value06 = 0;
                            var_v1_3 = D_80135830->value11958;
                            if (var_v1_3 != 0) {
                                var_v0_3 = var_v1_3 * 2;
                                do {
                                    temp_v0_8 = D_80135830 + ((var_v0_3 + var_v1_3) * 8);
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

typedef struct PathEdge {
    u16 id, neighbor;
    s32 open;
    struct PolygonPoint point;
    f32 distance;
    u8 reserved[4];
} PathEdge;


s32 meshPathFindCrossingEdge(u16 id, f32 *point, s32 checkFirst, s32 checkSecond, u16 *first, u16 *second) {
    PathEdge edges[3];
    MeshCorner *cell = (MeshCorner *)meshTrianglesForCell(id);
    f32 a = D_80074414;
    f32 b = D_auto_80074418;
    u16 i, left = 0, right = 0, other;
    s32 found = 0;

    *first = 0;
    *second = 0;
    if (cell == NULL) {
        return 0;
    }
    for (i = 0; i < 3; i++) {
        PathEdge *edge = &edges[i];

        edge->id = id * 3 + i;
        edge->neighbor = cell[i].neighbor;
        edge->open = edge->neighbor != 0 && !meshCellEnabled(edge->neighbor / 3);
        meshEdgeMidpointPoint(edge->id, &edge->point);
        edge->distance = pointDistanceApprox((f32 *)&edge->point, point);
        if (a < edge->distance) {
            a = edge->distance;
            left = i;
        }
        if (b < edge->distance) {
            b = edge->distance;
            right = i;
        }
    }
    if (left == right) {
        right = (left + 1) % 3;
    }
    other = 3 - left - right;
    if (!checkFirst || edges[left].open) {
        *first = edges[left].id;
        found = 1;
    } else if (edges[other].open) {
        *first = edges[other].id;
        found = 1;
    }
    if (!checkSecond || edges[right].open) {
        *second = edges[right].id;
    } else if (edges[other].open) {
        *second = edges[other].id;
    } else {
        return 0;
    }
    return found;
}

s32 meshPathBuildStraightRoute(U16HistoryQueue *queue, f32 *start, f32 *target) {
    u16 cell = meshPathHistoryRebuild(queue, start);
    u16 first, second, i;

    historyTruncate(queue, 0);
    for (i = 0; i < 3; i++) {
        if (!meshPathFindCrossingEdge(cell, target, 0, 1, &first, &second)) {
            return 0;
        }
        historyQueuePush(queue, second);
        cell = second / 3;
    }
    return cell;
}
#else
INCLUDE_ASM("span_1000", meshPathBuildFromParents);
INCLUDE_ASM("span_1000", meshPathSearchRun);
INCLUDE_ASM("span_1000", meshPathFindCrossingEdge);
INCLUDE_ASM("span_1000", meshPathBuildStraightRoute);
#endif

#include "game/sys_80076000.h"

void meshSelectCell(s16 arg0) {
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
            center[1] /= D_8007441C;
            center[0] /= D_8007441C;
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

typedef struct Record800E0790A {
    u8 reserved00[0x2];
    u16 value02;
} Record800E0790A;

s32 meshCellFirstBlockedEdge(s32 arg0) {
    Record800E0790A *triangles = (Record800E0790A *)meshTrianglesForCell(arg0 & 0xFFFF);
    s32 edge = 0;
    s32 i;

    for (i = 0; (u16)i < 3; i++) {
        u16 value = triangles[(u16)i].value02;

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

typedef struct Record800E0870A {
    u8 reserved00[0x2];
    u16 value02;
} Record800E0870A;

s32 meshCountOpenTrianglesNearPoint(void *point) {
    s32 cell = meshFindNearestCell(point);
    Record800E0870A *triangles = (Record800E0870A *)meshTrianglesForCell(cell & 0xFFFF);
    s32 edge = 0;
    s32 i;

    for (i = 0; (u16)i < 3; i++) {
        u16 value = triangles[(u16)i].value02;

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
#include "span_1000/code_800e0b00.h"
#include "game/sys_80076000.h"
void meshSetField20(s32 arg0) {
    D_80135834->unk20 = arg0;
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
