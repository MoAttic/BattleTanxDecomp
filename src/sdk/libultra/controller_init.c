#include <PR/os_cont.h>
#include "sdk/controller_io.h"
#include "sdk/device_state.h"
#include "game/sys_80076000.h"

s32 osContInit(OSMesgQueue *queue, u8 *pattern, OSContStatus *status) {
    OSMesg message;
    s32 result = 0;
    OSTime now;
    OsTimer timer;
    OSMesgQueue delay;

    if (D_auto_80145D70) {
        return 0;
    }
    D_auto_80145D70 = 1;
    now = osGetTime();
    if (now < 500000ULL * D_80145DA0 / 1000000) {
        osCreateMesgQueue(&delay, &message, 1);
        osSetTimer(&timer, 500000ULL * D_80145DA0 / 1000000 - now, 0, &delay, &message);
        osRecvMesg(&delay, &message, OS_MESG_BLOCK);
    }
    D_auto_803C4DC1 = 4;
    __osPackRequestData(0);
    result = __osSiRawStartDma(OS_WRITE, D_803C4D80);
    osRecvMesg(queue, &message, OS_MESG_BLOCK);
    result = __osSiRawStartDma(OS_READ, D_803C4D80);
    osRecvMesg(queue, &message, OS_MESG_BLOCK);
    __osContGetInitData(pattern, status);
    D_803C4DC0 = 0;
    __osSiCreateAccessQueue();
    osCreateMesgQueue(&D_auto_803C4DE8, &D_auto_803C4E00, 1);
    return result;
}
