#include "ultra64.h"
#include "sdk/voice_lists.h"
#include "sdk/libultra.h"
#include "game/mapped_calls.h"

void eventListFlush(void *arg0) {
    AlEventQueue *arg0Record = arg0;
    ListNode *previous;
    s32 mask;
    ListNode *node;

    mask = osSetIntMask(1);
    node = arg0Record->allocList.next;
    if (node != NULL) {
        do {
            previous = node->prev;
            audioUnlinkNode(node);
            audioLinkNode(node, arg0);
            node = previous;
        } while (previous != NULL);
    }
    osSetIntMask(mask);
}
