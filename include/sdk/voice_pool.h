#ifndef SDK_VOICE_POOL_H
#define SDK_VOICE_POOL_H

#include "sdk/audio_filters.h"
#include "sdk/decoder.h"
#include "sdk/resampler.h"

/* A physical voice: the filters that decode, resample and mix it, in the order they are chained. */
typedef struct AudioVoice {
    AlLink node;
    AlVoice *owner;
    AudioSource *filter;
    Decoder decoder;
    Resampler resampler;
    EnvelopeFilter envelope;
    s32 offset;
} AudioVoice;

s32 audioSelectVoice(AlSynth *synth, AudioVoice **result, s16 priority);

s32 audioAllocateVoice(AlSynth *synth, AlVoice *voice, ALVoiceConfig *config);

#endif
