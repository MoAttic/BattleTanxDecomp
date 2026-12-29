#ifndef SDK_VOICE_LISTS_H
#define SDK_VOICE_LISTS_H

#include <ultra64.h>

#include "sdk/audio_filters.h"
#include "sdk/audio_links.h"

void audioVoiceMoveToLameList(AlSynth *synth, struct ListNode *voice);
void audioReclaimLameList(AlSynth *synth);
void updatePoolFree(AudioUpdate *update);
AudioUpdate *audioAllocateUpdate(void);
s32 audioDurationToSamples(AlSynth *synth, s32 time);

#endif
