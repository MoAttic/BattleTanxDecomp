#include <ultra64.h>
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_80078e30.h"
#include "span_1000/code_80078e30.h"

#include "include_asm.h"

INCLUDE_DATA("span_1000", D_800795A8);

#include "shared/bt_span_1000_code_80078e30.h"
#include <ultra64.h>
#include "span_1000/code_80078e30.h"
#include "game/sys_80076000.h"

/* This entry returns the address without reading the object. */

unsigned char *scratchBufferGet(void) {
    return &D_8014E0D0;
}

void schedulerHandleFrameSwap(Scheduler *scheduler);
void schedulerMessageLoop(Scheduler *scheduler) {
    void *message;
    while (1) {
        osRecvMesg(scheduler, &message, 1);
        switch ((s32) message) {
            case 0x29A:
                schedulerHandleRetrace(scheduler);
                break;
            case 0x29B:
                schedulerHandleTaskDone(scheduler);
                break;
            case 0x29C:
                schedulerHandleFrameSwap(scheduler);
                break;
            case 0x29D:
                schedulerRequestGraphics(scheduler);
                break;
            case 0x29E:
                flag801502E0Set(scheduler);
                break;
        }
    }
}

INCLUDE_DATA("span_1000", D_800710D4);
#include "shared/bt_records.h"
#include "shared/bt_externs.h"

void recordResetState1E8(Scheduler *record)
{
    record->retraceCount = 0;
    record->audioRetraces = 0;
    record->frameRetraces = 0;
    record->blanked = 1;
    record->flags = 0;
    record->swapPending = 0;
    record->graphicsRequested = 0;
    record->audioTask = 0;
    record->task = 0;
    D_801502E0 = 0;
}
void cartWaitReady(void) {
    typedef struct {
        u8 prefix[496];
        u16 state;
        u16 reserved;
        u16 busy;
        u8 padding[6];
        u32 pending;
        u8 tail[8];
    } Snapshot;
    Snapshot current;

    do {
        current = *(Snapshot *)D_8014E0D0;
    } while (current.busy || current.pending || current.state < 5);
}

void schedulerHandleRetrace(void *state) {
    Scheduler *scheduler = state;
    s32 pending;
    s32 audioTask;
    s32 fade;
    u16 ticks;
    u16 flags;
    u32 pixel;
    void *queued;
    void *current;

    controllerSendWakeMessage();
    fade = D_801502E0;
    if (fade != 0) {
        D_801502E0 = fade + 1;
        if (fade & 0x10) {
            for (pixel = 0; pixel < 320U * 240 * 3; pixel++) {
                D_auto_80000400[pixel] = (D_auto_80000400[pixel] >> 1) & 0x7BDE;
            }
        }
        if ((D_801502E0 & 0xF) == 0xF) {
            controllerPakRefreshAll();
        }
    } else {
        ticks = scheduler->audioRetraces + 1;
        scheduler->audioRetraces = ticks;
        scheduler->retraceCount++;
        if ((ticks >= scheduler->audioInterval) && (scheduler->audioTask == 0)) {
            audioTask = audioSendStartMessage();
            scheduler->audioTask = audioTask;
            if (audioTask != 0) {
                if (scheduler->flags != 0) {
                    osSpTaskYield();
                    flags = scheduler->flags | 2;
                } else {
                    osWritebackDCacheAll();
                    osSpTaskLoad((OSTask *)scheduler->audioTask);
                    osSpTaskStartGo((OSTask *)scheduler->audioTask);
                    flags = 1;
                }
                scheduler->flags = flags;
                scheduler->audioRetraces = 0U;
            }
        }
        scheduler->frameRetraces++;
        schedulerSwapBuffer(scheduler);
        queued = frameGetBuffer(1);
        if (queued && (current = osViGetCurrentFramebuffer()) == queued) {
            frameSetBuffer(0, current);
            pending = scheduler->swapPending;
            if (pending == 1) {
                frameSetBuffer(1, frameGetBuffer(2));
                if (!scheduler->flags && scheduler->graphicsRequested == pending) {
                    schedulerStartGraphics(scheduler);
                    scheduler->swapPending = 0;
                } else {
                    scheduler->task = 0;
                    scheduler->swapPending = 0;
                }
            } else {
                frameSetBuffer(1, NULL);
            }
        }
    }
}

void schedulerHandleTaskDone(void *state) {
    Scheduler *scheduler = state;
    SchedulerTask *temp_a0;
    u16 temp_v1;

    temp_v1 = scheduler->flags;
    if (temp_v1 & 2) {
        scheduler->flags = (u16) (temp_v1 & 0xFFFD);
        if (osSpTaskYielded((OSTask *)scheduler->task) != 0) {
            scheduler->flags = (u16) (scheduler->flags | 4);
        }
        osWritebackDCacheAll();
        osSpTaskLoad((OSTask *)scheduler->audioTask);
        osSpTaskStartGo((OSTask *)scheduler->audioTask);
        scheduler->flags = (u16) (scheduler->flags | 1);
        return;
    }
    if (scheduler->audioTask == 0) {
        scheduler->flags = 0U;
        return;
    }
    audioSendReplyMessage();
    scheduler->audioTask = 0;
    if (scheduler->flags & 4) {
        temp_a0 = scheduler->task;
        if (temp_a0 == 0) {
            scheduler->flags = 0U;
            return;
        }
        osSpTaskLoad((OSTask *)temp_a0);
        osSpTaskStartGo((OSTask *)scheduler->task);
        if (scheduler->flags & 8) {
            scheduler->task = 0;
        }
        scheduler->flags = 1U;
        return;
    }
    if (!scheduler->task && scheduler->graphicsRequested == 1) {
        schedulerStartGraphics(scheduler);
    } else {
        scheduler->flags = 0;
    }
}

#include "shared/bt_span_1000_code_80078e30.h"














#include "span_1000/code_80078e30.h"


                      /* extern */
                      /* extern */
                /* extern */





/* extern */

void schedulerHandleFrameSwap(Scheduler *scheduler) {
    u16 flags;
    if (frameGetBuffer(1) == 0) {
        frameSetBuffer(1, scheduler->task->framebuffer);
        frameSetBuffer(2, 0);
        if ((scheduler->flags == 0) && (scheduler->graphicsRequested == 1)) {
            schedulerStartGraphics(scheduler);
        } else {
            flags = scheduler->flags;
            if (flags & 4) {
                scheduler->flags = (u16) (flags | 8);
            } else {
                scheduler->task = 0;
            }
        }
    } else {
        scheduler->swapPending = 1;
    }
    schedulerSwapBuffer(scheduler);
}

void schedulerRequestGraphics(void *state) {
    Scheduler *scheduler = state;
    if ((scheduler->task != 0) || (scheduler->flags != 0)) {
        scheduler->graphicsRequested = 1;
        return;
    }
    schedulerStartGraphics(scheduler);
}

#include "game/sys_80076000.h"


void flag801502E0Set(void) {
    D_801502E0 = 1;
}


void schedulerStartGraphics(void *state) {
    Scheduler *scheduler = state;
    SchedulerTask *temp_v0;

    temp_v0 = (SchedulerTask *)frameFlipLists();
    scheduler->task = temp_v0;
    frameSetBuffer(2, (void *)temp_v0->framebuffer);
    frameSetBuffer(3, 0);
    osSpTaskLoad((OSTask *)scheduler->task);
    osSpTaskStartGo((OSTask *)scheduler->task);
    scheduler->graphicsRequested = 0;
    scheduler->flags = 1;
}

void schedulerSwapBuffer(void *state) {
    Scheduler *scheduler = state;
    SchedulerTask *temp_v0;

    if ((u16) scheduler->frameRetraces >= (u16) scheduler->audioInterval) {
        temp_v0 = frameGetBuffer(1);
        if (temp_v0 != NULL) {
            if (scheduler->blanked != 0) {
                osViBlack(0);
                scheduler->blanked = 0U;
            }
            osViSwapBuffer(temp_v0);
            ((Scheduler *)state)->frameRetraces = 0U;
        }
    }
}
