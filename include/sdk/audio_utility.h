#ifndef SDK_AUDIO_UTILITY_H
#define SDK_AUDIO_UTILITY_H

#include <ultra64.h>

void audioCopyBytes(void *from, void *to, s32 length);
void *audioHeapAllocate(const char *file, s32 line, AlHeap *heap, s32 count, s32 size);

#endif
