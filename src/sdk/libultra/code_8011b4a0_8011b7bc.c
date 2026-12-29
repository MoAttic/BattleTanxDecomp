#include "include_asm.h"

#include <ultra64.h>
#include "sdk/libultra.h"






/* eventPoolInit -- clears the five words at the head of the accumulator, then walks `count`
 * consecutive 0x1C-byte entries and hands each one, with the accumulator, to audioLinkNode. The
 * five sw of $zero fix the head as five words; the 0x1C add per iteration fixes the entry stride.
 */






void eventPoolInit(AlEventQueue *accum, AlEventListItem *entries, int count) {
    int i;
    AlEventListItem *entry;

    accum->eventCount = 0;
    accum->allocList.next = 0;
    accum->allocList.prev = 0;
    accum->freeList.next = 0;
    accum->freeList.prev = 0;
    i = 0;
    if (count > 0) {
        entry = entries;
        do {
            audioLinkNode(entry, accum);
            i++;
            entry++;
        } while (i < count);
    }
}

