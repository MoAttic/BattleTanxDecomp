#include <PR/os_time.h>
#include "sdk/device_state.h"

s32 osSetTimer(OsTimer *timer, OSTime delay, OSTime interval, OSMesgQueue *queue, OSMesg msg) {
    OSTime remaining;

    timer->next = NULL;
    timer->prev = NULL;
    timer->interval = interval;
    timer->value = delay ? delay : interval;
    timer->mq = queue;
    timer->msg = msg;
    remaining = __osInsertTimer(timer);
    if (D_80146110->next == timer) {
        __osSetTimerIntr(remaining);
    }
    return 0;
}
