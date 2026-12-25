#ifndef SDK_VOICE_POOL_H
#define SDK_VOICE_POOL_H

#include "sdk/audio_filters.h"

s32 audioSelectVoice(AlSynth *synth, AudioVoice **result, s16 priority);

s32 audioAllocateVoice(AlSynth *synth, AlVoice *voice, ALVoiceConfig *config);

#endif
