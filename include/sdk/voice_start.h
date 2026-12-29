#ifndef SDK_VOICE_START_H
#define SDK_VOICE_START_H

#include "sdk/audio_filters.h"

typedef struct VoiceStart {
    AudioUpdate *next;
    s32 time;
    s16 type;
    s16 parameter;
    f32 pitch;
    s16 volume;
    u8 pan, mix;
    s32 duration;
    ALWaveTable *wave;
} VoiceStart;

void audioStartVoice(AlSynth *clock, AlVoice *voice, ALWaveTable *wave,
                   f32 pitch, s16 volume, u8 pan, u8 mix, s32 duration);

#endif
