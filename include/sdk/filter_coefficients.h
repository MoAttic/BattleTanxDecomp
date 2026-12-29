#ifndef SDK_FILTER_COEFFICIENTS_H
#define SDK_FILTER_COEFFICIENTS_H

#include "sdk/audio_filters.h"

typedef struct DelayFilter {
    s16 cutoff;
    s16 gain;
    union {
        s16 coefficients[16];
        s64 alignment;
    } vector;
    void *state;
    s32 flags;
} DelayFilter;

void audioSetFilterTaps(DelayFilter *filter);

#endif
