#ifndef SDK_AUDIO_SETUP_H
#define SDK_AUDIO_SETUP_H

#include <ultra64.h>

#include "sdk/decoder.h"
#include "sdk/delay_line.h"
#include "sdk/resampler.h"

struct SaveFilter;

void audioCallbackRecordInit(struct SaveFilter *save);
void callbackSetupMixSources(AudioBufferList *bus, void **sources, s32 capacity);
void callbackSetupAuxPull(AudioBufferList *bus, void **sources, s32 capacity);
void callbackSetupResampler(Resampler *resampler, AlHeap *heap);
void callbackSetupSource0(Decoder *decoder, ALDMANew dma, AlHeap *heap);
void callbackSetupSource4(EnvelopeFilter *voice, AlHeap *heap);
void filterDelayLineInit(DelayLine *line, AlSynConfig *config, AlHeap *heap);

#endif
