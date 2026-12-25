#include "game/sys_8011c210.h"
#include "sdk/voice_lists.h"
#include "game/mapped_calls.h"

/**
 * Queue an event on an audio event queue.
 *
 * @behavior Take a node from the free list of the queue, copy the message into it and insert it by delta time with
 * interrupts masked. A delta of 0x7FFFFFFF appends it with a zero delta.
 */
void audioPostEvent(u8 *storage, s16 *message, s32 delta) {
    AlEventListItem *item;
    AlLink *position;
    AlEventListItem *next;
    s32 append = 0;
    OSIntMask mask = osSetIntMask(1);

    item = (AlEventListItem *)((AlEventQueue *)storage)->freeList.next;
    if (!item) {
        osSetIntMask(mask);
        return;
    }
    audioUnlinkNode((struct ListNode *)item);
    audioCopyBytes(message, &item->evt, sizeof(AlEvent));
    if (delta == 0x7FFFFFFF) {
        append = -1;
    }
    for (position = &((AlEventQueue *)storage)->allocList; position != 0; position = position->next) {
        if (!position->next) {
            item->delta = append ? 0 : delta;
            audioLinkNode((struct ListNode *)item, (struct ListNode *)position);
            break;
        }
        next = (AlEventListItem *)position->next;
        if (delta < next->delta) {
            item->delta = delta;
            next->delta -= delta;
            audioLinkNode((struct ListNode *)item, (struct ListNode *)position);
            break;
        }
        delta -= next->delta;
    }
    osSetIntMask(mask);
}
