#ifndef SDK_VOICE_COMMANDS_H
#define SDK_VOICE_COMMANDS_H

#include <ultra64.h>

#include "sdk/audio_bus.h"
FilterState *audioBusInitFilter(AudioBusOwner *owner, s16 index, void *config, void *heap);

void audioVoicePostType16(AlSynth *clock, AlVoice *voice, u8 value);
void audioVoicePostType12(AlSynth *clock, AlVoice *voice, u8 value);
void audioVoicePostPitch(AlSynth *clock, AlVoice *voice, f32 value);
void audioVoicePostType14(AlSynth *clock, AlVoice *voice, s32 value);
void audioVoicePostType15(AlSynth *clock, AlVoice *voice);
void seqPlayerInitChannels(ALSeqPlayer *player, ALBank *bank);
void heapBlockFree(ALSeqPlayer *heap, void *payload);

#endif
