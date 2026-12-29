#ifndef SDK_RESAMPLER_H
#define SDK_RESAMPLER_H

#include "sdk/audio_filters.h"

typedef struct {
    AudioSource *input;
    s32 (*pull)();
    s32 (*setParameter)();
    s16 inputOffset, outputOffset;
    s32 type;
    void *history;
    f32 ratio;
    s32 unity;
    f32 phase;
    s32 first;
    void *updateHead, *updateTail;
    s32 stopped;
} Resampler;

#endif
