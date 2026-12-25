#include "sdk/device_state.h"

OSTime __osInsertTimer(OsTimer *timer) {
    OsTimer *next;
    OSTime remaining;
    u32 mask;

    mask = __osDisableInt();
    next = D_80146110->next;
    remaining = timer->value;

    for (; next != D_80146110 && remaining > next->value; next = next->next) {
        remaining -= next->value;
    }
    timer->value = remaining;
    if (next != D_80146110) {
        next->value -= remaining;
    }
    timer->next = next;
    timer->prev = next->prev;
    next->prev->next = timer;
    next->prev = timer;
    __osRestoreInt(mask);
    return remaining;
}
