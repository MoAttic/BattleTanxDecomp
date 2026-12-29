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
    s32 (*dma)(s32, s32, void *);
    void *dmaState;
    s32 position, partial, first;
    s32 cursor;
} Decoder;

Acmd *adpcmDecoderPull(void *filter, s16 *output, s32 count, s32 time, Acmd *commands);
Acmd *rawWavePull(void *filter, s16 *output, s32 count, s32 time, Acmd *commands);
s32 adpcmDecoderSetParameter(void *filter, s32 parameter, void *value);

#endif
