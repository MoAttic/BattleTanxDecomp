#ifndef GAME_FRAME_LISTS_H
#define GAME_FRAME_LISTS_H

#include <ultra64.h>

typedef struct FrameSlot {
    u32 words[6];
} FrameSlot;

typedef struct FrameLists {
    u8 reserved00[0x90];
    FrameSlot slots[2];
    s16 available;
    s16 rendering;
    s16 queued;
    s16 displayed;
    s32 stride;
    u16 *pixels;
    u16 index;
    s32 count;
    Gfx *lists[3];
} FrameLists;

extern void *activeFrameLists;

void frameSetLists(void *lists);
u16 *frameBufferPixels(s16 index);
s16 frameFindPixelBuffer(u16 *pixels);
s32 frameFindFreeBuffer(void);
void frameAcquireBuffer(void);

#endif
