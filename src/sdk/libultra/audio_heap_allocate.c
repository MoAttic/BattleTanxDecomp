#include "sdk/audio_utility.h"
#include <ultra64.h>

void *audioHeapAllocate(const char *file, s32 line, AlHeap *heap, s32 count, s32 size) {
    s32 bytes = count * size;
    u8 *result = NULL;

    bytes = (bytes + 15) & ~15;
    if (heap->cur + bytes <= heap->base + heap->len) {
        result = heap->cur;
        heap->cur += bytes;
    }
    return result;
}
