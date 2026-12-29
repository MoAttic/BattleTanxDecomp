#include "sdk/device_state.h"

void osCreateMesgQueue(OSMesgQueue *queue, OSMesg *messages, s32 count) {
    queue->mtqueue = &D_801460F0;
    queue->fullqueue = &D_801460F0;
    queue->validCount = 0;
    queue->first = 0;
    queue->msgCount = count;
    queue->msg = messages;
}
