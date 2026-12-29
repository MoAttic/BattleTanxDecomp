#ifndef SDK_VOICE_COMMANDS_H
#define SDK_VOICE_COMMANDS_H

#include <ultra64.h>

#include "sdk/audio_bus.h"
FilterState *audioBusInitFilter(AudioBusOwner *owner, s16 index, void *config, void *heap);

struct AudioClock;
struct AudioParameter;
struct FilterState;

void audioVoicePostType16(struct AudioClock *clock, struct AudioParameter *parameter, u8 value);
void audioVoicePostType12(struct AudioClock *clock, struct AudioParameter *parameter, u8 value);
void audioVoicePostPitch(struct AudioClock *clock, struct AudioParameter *parameter, f32 value);
void audioVoicePostType14(struct AudioClock *clock, struct AudioParameter *parameter, s32 value);
void audioVoicePostType15(struct AudioClock *clock, struct AudioParameter *parameter);
void seqPlayerInitChannels(ALSeqPlayer *player, ALBank *bank);
void heapBlockFree(ALSeqPlayer *heap, void *payload);

#endif
