#include "ultra64.h"
#include "sdk/voice_lists.h"
#include "sdk/libultra.h"
#include "game/mapped_calls.h"

s32 eventListNext(void *arg0, s16 *arg1) {
    AlEventQueue *arg0Record = arg0;
    s32 delta;
    s32 mask;
    s32 result;
    u8 *node;

    mask = osSetIntMask(1);
    node = arg0Record->allocList.next;
    if (node != NULL) {
        audioUnlinkNode((ListNode *)node);
        audioCopyBytes(node + 0xC, arg1, 0x10);
        audioLinkNode((ListNode *)node, arg0);
        delta = ((AlEventListItem *)node)->delta;
    } else {
        *arg1 = -1;
        delta = 0;
    }
    result = delta;
    osSetIntMask(mask);
    return result;
}
