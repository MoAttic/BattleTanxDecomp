#ifndef SDK_VOICE_VOLUME_H
#define SDK_VOICE_VOLUME_H

#include "sdk/audio_filters.h"

void audioSetPriority(void *context, AlVoice *voice, u16 value);
void audioScheduleVolume(AlSynth *clock, AlVoice *voice, s16 value, s32 duration);

#endif
