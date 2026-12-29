#ifndef GAME_FRAME_LISTS_H
#define GAME_FRAME_LISTS_H

#include <ultra64.h>
#include "shared/bt_gfx.h"
#include "shared/bt_span_1000_code_80078e30.h"

/* The buffers one frame fills. The first matrix is the identity gfxAppendSlotMatrixList0 loads. */
typedef struct FrameHeap {
    u32 vertices;
    u32 matrices;
} FrameHeap;

extern u8 D_auto_003DA800[]; /* the depth image, by its physical address */
extern Gfx D_auto_01000080[]; /* the commands every frame starts with, in segment 1 */

typedef struct FrameSlot {
    u32 commands;
    u32 main;
    u32 overlay;
    u32 auxiliary;
    FrameHeap heap;
} FrameSlot;

/* Where the next command of each display list of a frame goes. */
typedef struct FrameCursors {
    Gfx *main;
    Gfx *overlay;
    Gfx *auxiliary;
} FrameCursors;

typedef struct FrameLists {
    SchedulerTask tasks[2];
    FrameSlot slots[2];
    s16 available;
    s16 rendering;
    s16 queued;
    s16 displayed;
    s32 stride;
    u16 *pixels;
    u16 index;
    SchedulerTask *task; /* the frame handed to the scheduler, until it is taken */
    Gfx *lists[3]; /* main, overlay and auxiliary */
    FrameVertex *vertices;
    u32 matrixCursor;
} FrameLists;

extern void *activeFrameLists;

FrameSlot *frameCurrentSlot(void);
void frameSetLists(void *lists);
u16 *frameBufferPixels(s16 index);
s16 frameFindPixelBuffer(u16 *pixels);
s32 frameFindFreeBuffer(void);
void frameAcquireBuffer(void);

#endif
