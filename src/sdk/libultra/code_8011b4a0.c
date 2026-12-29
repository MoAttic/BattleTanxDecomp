#include "sdk/audio_calls.h"
#include <ultra64.h>
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "game/sys_80076000.h"
#include "sdk/libultra.h"

f32 floatPowInt(s32 arg0) {
    f32 factor;
    f32 result;

    result = 1.0f;
    if (arg0 >= 0) {
        factor = D_80075C80;
    } else {
        factor = D_80075C84;
        arg0 = -arg0;
    }
    while (arg0 != 0) {
        if (arg0 & 1) {
            result *= factor;
        }
        factor *= factor;
        arg0 >>= 1;
    }
    return result;
}

void eventListRemoveMatching(void *arg0, s16 arg1) {
    AlEventQueue *arg0Record = arg0;
    u8 reserved[12];
    s32 mask;
    u8 tail[4];
    AlEventListItem *next;
    AlEventListItem *event;

    mask = osSetIntMask(1);
    event = arg0Record->allocList.next;
    if (event != NULL) {
        do {
            next = event->node.next;
            if (arg1 == event->evt.type) {
                if (next != NULL) {
                    next->delta = (s32) (next->delta + event->delta);
                }
                audioUnlinkNode(event);
                audioLinkNode(event, arg0);
            }
            event = next;
        } while (next != NULL);
    }
    osSetIntMask(mask);
}
