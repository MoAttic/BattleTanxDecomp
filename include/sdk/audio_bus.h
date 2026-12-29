#ifndef SDK_AUDIO_BUS_H
#define SDK_AUDIO_BUS_H

#include "sdk/audio_filters.h"
#include "sdk/delay_line.h"

typedef struct AudioBus {
    AudioBufferList sources;
    DelayLine effect;
} AudioBus;

typedef struct AudioBusOwner {
    AlPlayer *clients;
    AlLink freeVoices, usedVoices, lameVoices;
    s32 updateSamples, samples;
    void *dma;
    AlHeap *heap;
    void *updates;
    AudioBufferList *list;
    AudioBus *buses;
} AudioBusOwner;

#endif
