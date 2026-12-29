#include "sdk/voice_commands.h"
#include "include_asm.h"

#include "shared/bt_span_1000_code_80119b60.h"
#include <ultra64.h>
#include "sdk/libultra.h"

struct ChainNode;





/* heapBlockFree -- unlinks one allocation from a heap's in-use list and pushes it onto the free
 * list. The caller hands over the payload address, so the block header is the four bytes ahead of
 * it, which is what the cartridge's `addiu $a2, $a1, -0x4` says. Every field touched is a word, so
 * the three list pointers at 0x064, 0x068 and 0x06C are pointers; the tail pointer at 0x068 is
 * rewound to the predecessor only when the removed block was the tail.
 */




void heapBlockFree(ALSeqPlayer *heap, void *payload) {
    struct ChainNode *previous;
    struct ChainNode *block;
    struct ChainNode *target;

    previous = 0;
    block = heap->vAllocHead;
    target = payload;
    target--;
    while (block != 0) {
        if (block == target) {
            if (previous != 0) {
                previous->next = block->next;
            } else {
                heap->vAllocHead = block->next;
            }
            if (block == (struct ChainNode *)heap->vAllocTail) {
                heap->vAllocTail = previous;
            }
            block->next = heap->vFreeList;
            heap->vFreeList = block;
            return;
        }
        previous = block;
        block = block->next;
    }
}

