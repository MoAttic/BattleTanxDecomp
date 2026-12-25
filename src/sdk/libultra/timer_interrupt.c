#include "sdk/device_state.h"

void __osTimerInterrupt(void) {
    OsTimer *timer;
    u32 now;
    u32 elapsed;

    if (D_80146110->next == D_80146110) {
        return;
    }
    for (;;) {
        timer = D_80146110->next;
        if (timer == D_80146110) {
            __osSetCompare(0);
            D_auto_803C7650 = 0;
            return;
        }
        now = osGetCount();
        elapsed = now - D_auto_803C7650;
        D_auto_803C7650 = now;
        if (elapsed < timer->value) {
            timer->value -= elapsed;
            __osSetTimerIntr(timer->value);
            return;
        }
        timer->prev->next = timer->next;
        timer->next->prev = timer->prev;
        timer->next = NULL;
        timer->prev = NULL;
        if (timer->mq) {
            osSendMesg(timer->mq, timer->msg, OS_MESG_NOBLOCK);
        }
        if (timer->interval) {
            timer->value = timer->interval;
            __osInsertTimer(timer);
        }
    }
}
