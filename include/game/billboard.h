#ifndef GAME_BILLBOARD_H
#define GAME_BILLBOARD_H

#include <ultra64.h>
#include "shared/bt_gfx.h"

typedef struct BillboardItem {
    s32 commands;
    f32 position[3];
    f32 scaleX;
    f32 scaleY;
    u16 angle;
    struct BillboardItem *next;
} BillboardItem;

typedef struct BillboardGroup {
    u32 key;
    BillboardItem *perPlayer[4];
    struct BillboardGroup *next;
} BillboardGroup;

/* What a frame draws. Models are grouped by display list and billboards by picture; the heads hold the first group of each hash value for
 * each layer. */
typedef struct DrawQueues {
    DrawItem items[2048];
    DrawGroup groups[300];
    DrawGroup *heads[7][32];
    BillboardItem billboardItems[256];
    BillboardGroup billboardGroups[32];
    BillboardGroup *billboardHeads[1][32];
} DrawQueues;

extern DrawQueues D_801B6C20;

#endif
