#ifndef SHARED_BT_SPAN_1000_CODE_800EC380_H
#define SHARED_BT_SPAN_1000_CODE_800EC380_H
#include <ultra64.h>













/* Header shared by demo loading, playback and frame interpolation. */
typedef struct DemoHeader {
    s32 frameCount, objectCount, firstPlayerObjects, trailerCount;
    s32 rosters[2]; /* by player */
} DemoHeader;
typedef struct DemoEvent {
    s16 frame;
    u8 kind, value;
    s32 x, z;
} DemoEvent;
#endif

