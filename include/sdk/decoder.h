#ifndef SDK_DECODER_H
#define SDK_DECODER_H

#include "sdk/audio_filters.h"
#include <PR/libaudio.h>

typedef struct Decoder {
    AudioSource source;
    s16 inputOffset, outputOffset;
    s32 type;
    void *state;
    void *history;
    u32 start, end, count;
    ALWaveTable *wave;
    s32 bookSize;
    u32 (*dma)(u32, s32, void *);
    void *dmaState;
    s32 position, partial, first;
    u8 *cursor;
} Decoder;

#endif
