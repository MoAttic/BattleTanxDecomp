#include "sdk/device_state.h"
#include "sdk/vi_manager.h"

OSDevMgr D_auto_80146190 = { 0 };
OSIoMesg D_auto_803C8840;
OSIoMesg D_auto_803C8858;

void osCreateViManager(OSPri priority) {
    u32 mask;
    OSPri previous;
    OSPri current;

    if (D_auto_80146190.active) {
        return;
    }
    __osTimerServicesInit();
    osCreateMesgQueue(&D_auto_803C8810, D_auto_803C8828, 5);
    D_auto_803C8840.hdr.type = OS_MESG_TYPE_VRETRACE;
    D_auto_803C8840.hdr.pri = OS_MESG_PRI_NORMAL;
    D_auto_803C8840.hdr.retQueue = NULL;
    D_auto_803C8858.hdr.type = OS_MESG_TYPE_COUNTER;
    D_auto_803C8858.hdr.pri = OS_MESG_PRI_NORMAL;
    D_auto_803C8858.hdr.retQueue = NULL;
    osSetEventMesg(OS_EVENT_VI, &D_auto_803C8810, &D_auto_803C8840);
    osSetEventMesg(OS_EVENT_COUNTER, &D_auto_803C8810, &D_auto_803C8858);

    previous = -1;
    current = osGetThreadPri(NULL);
    if (current < priority) {
        previous = current;
        osSetThreadPri(NULL, priority);
    }
    mask = __osDisableInt();
    D_auto_80146190.active = 1;
    D_auto_80146190.thread = &D_auto_803C7660;
    D_auto_80146190.cmdQueue = &D_auto_803C8810;
    D_auto_80146190.evtQueue = &D_auto_803C8810;
    D_auto_80146190.acsQueue = NULL;
    D_auto_80146190.dma = NULL;
    D_auto_80146190.edma = NULL;
    osCreateThread(&D_auto_803C7660, 0, viMgrMain, &D_auto_80146190,
                   D_auto_803C7810 + OS_VIM_STACKSIZE, priority);
    __osViInit();
    osStartThread(&D_auto_803C7660);
    __osRestoreInt(mask);
    if (previous != -1) {
        osSetThreadPri(NULL, previous);
    }
}

void viMgrMain(void *argument) {
    VideoContext *current;
    OSDevMgr *manager;
    OSMesg message = NULL;
    s32 resetClock = 0;
    u32 count;

    current = __osViGetCurrentContext();
    D_auto_803C8870 = current->retraceCount;
    if (!D_auto_803C8870) {
        D_auto_803C8870 = 1;
    }
    manager = argument;
    for (;;) {
        osRecvMesg(manager->evtQueue, &message, OS_MESG_BLOCK);
        switch (((OSIoMesg *)message)->hdr.type) {
        case OS_MESG_TYPE_VRETRACE:
            __osViSwapContext();
            if (--D_auto_803C8870 == 0) {
                current = __osViGetCurrentContext();
                if (current->queue) {
                    osSendMesg(current->queue, current->message, OS_MESG_NOBLOCK);
                }
                D_auto_803C8870 = current->retraceCount;
            }
            D_auto_803C764C++;
            if (resetClock) {
                count = osGetCount();
                D_auto_803C7640 = count;
                resetClock = 0;
            }
            count = D_auto_803C7648;
            D_auto_803C7648 = osGetCount();
            count = D_auto_803C7648 - count;
            D_auto_803C7640 = count + D_auto_803C7640;
            break;
        case OS_MESG_TYPE_COUNTER:
            __osTimerInterrupt();
            break;
        }
    }
}
