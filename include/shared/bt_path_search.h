#ifndef BT_PATH_SEARCH_H
#define BT_PATH_SEARCH_H
#include <ultra64.h>
#include "shared/bt_span_1000_code_800d1ad0.h"
typedef struct PathSearchNode {
    u8 active, closed;
    u16 parent, left, right;
    f32 cost, total;
    f32 position[2];
} PathSearchNode;
/* One path search: the node pool, the point it looks for and the open list, a tree ordered by total cost. */
typedef struct PathWork {
    PathSearchNode nodes[3000];
    f32 target[2];
    U16HistoryQueue *queue;
    u8 *weights;
    struct AiTeam *team;
    u16 startCell;
    u16 goal;
    u16 root;
    struct CombatUnit *unit;
    s32 closedEnds; /* bit 0: the goal is a closed cell, bit 1: the start is one */
    u32 costLimit; /* cells above this cost class are not entered */
} PathWork;
#endif
