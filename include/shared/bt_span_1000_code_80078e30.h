#ifndef SHARED_BT_SPAN_1000_CODE_80078E30_H
#define SHARED_BT_SPAN_1000_CODE_80078E30_H
#include <ultra64.h>
extern unsigned char *scratchBufferGet(void);


/* A graphics task and the buffer it draws, which goes to frameSetBuffer. */
typedef struct SchedulerTask {
    OSTask task;
    s32 framebuffer;
} SchedulerTask;
/* The scheduler thread's state; messages 0x29A..0x29E drive it (schedulerMessageLoop), recordResetState1E8 clears it. */
typedef struct Scheduler {
    u8 reserved000[0x1E8];
    s32 retraceCount;
    u16 audioInterval; /* retraces between two audio tasks */
    u16 audioRetraces;
    u16 frameRetraces;
    u16 blanked;
    u16 flags;
    s32 swapPending;
    s32 graphicsRequested;
    s32 audioTask;
    SchedulerTask *task;
} Scheduler;
extern void schedulerStartGraphics(void *scheduler);












#endif
