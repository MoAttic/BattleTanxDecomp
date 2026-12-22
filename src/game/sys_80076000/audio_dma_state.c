#include "include_asm.h"

#include <ultra64.h>
#include "game/sys_80076000.h"
void *audioDriverStateInit(u8 **state)
{
    u8 *initialized;
    initialized = &D_80152F80;
    if (*initialized == 0) {
        D_80152F88 = (u8 *)&D_80150398;
        D_80152F84.firstUsed = 0;
        *initialized = 1;
    }
    *state = initialized;
    return audioDmaGetBuffer;
}

#include "game/music_data.h"
#include "sdk/voice_lists.h"

/**
 * Find or load the DMA buffer that holds a cartridge address range.
 *
 * @behavior Walk the used DMA buffers in address order and return the physical address inside the first buffer that
 * covers the range after stamping its last frame. When none covers it, take a free buffer, read the range into it and
 * return its physical address.
 */
u32 audioDmaGetBuffer(u32 address, u32 length) {
    AudioDmaBuffer *dmaPtr, *lastDmaPtr;
    s32 addrEnd, buffEnd, delta, addr, len;
    void *foundBuffer;

    addr = address;
    len = length;
    lastDmaPtr = 0;
    dmaPtr = D_80152F84.firstUsed;
    addrEnd = addr + len;
    while (dmaPtr) {
        buffEnd = dmaPtr->startAddr + 0xA00;
        if ((s32)dmaPtr->startAddr > addr) {
            break;
        } else if (addrEnd <= buffEnd) {
            dmaPtr->lastFrame = D_80125768;
            foundBuffer = dmaPtr->ptr + addr - (s32)dmaPtr->startAddr;
            return osVirtualToPhysical(foundBuffer);
        }
        lastDmaPtr = dmaPtr;
        dmaPtr = (AudioDmaBuffer *)dmaPtr->link.prev;
    }
    dmaPtr = D_80152F84.firstFree;
    D_80152F84.firstFree = (AudioDmaBuffer *)dmaPtr->link.prev;
    audioUnlinkNode(&dmaPtr->link);
    if (lastDmaPtr) {
        audioLinkNode(&dmaPtr->link, &lastDmaPtr->link);
    } else if (D_80152F84.firstUsed) {
        lastDmaPtr = D_80152F84.firstUsed;
        D_80152F84.firstUsed = dmaPtr;
        dmaPtr->link.prev = &lastDmaPtr->link;
        dmaPtr->link.next = 0;
        lastDmaPtr->link.next = &dmaPtr->link;
    } else {
        D_80152F84.firstUsed = dmaPtr;
        dmaPtr->link.prev = 0;
        dmaPtr->link.next = 0;
    }
    delta = addr & 1;
    addr -= delta;
    dmaPtr->startAddr = addr;
    foundBuffer = dmaPtr->ptr;
    dmaPtr->lastFrame = D_80125768;
    osPiStartDma(&D_auto_80152BE8[D_8012576C++], 0, 0, addr, foundBuffer, 0xA00, (OSMesgQueue *)&D_801529D8);
    return osVirtualToPhysical(foundBuffer) + delta;
}
