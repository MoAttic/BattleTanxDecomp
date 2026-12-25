#ifndef SDK_SEQUENCE_PLAYER_INIT_H
#define SDK_SEQUENCE_PLAYER_INIT_H

#include <ultra64.h>

enum {
    SEQUENCE_DEFAULT_TICK_US = 488,
    SEQUENCE_FRAME_US = 16000,
    SEQUENCE_MAX_VOLUME = 0x7FFF
};

AlVoiceState *sequenceFindVoice(ALSeqPlayer *player, u8 key, u8 channel);

AlVoiceState *sequenceAllocateVoice(ALSeqPlayer *player, u8 key, u8 velocity, u8 channel);

void sequenceStopOscillator(ALSeqPlayer *player, AlVoiceState *voice);

s16 sequenceVoiceGain(AlVoiceState *voice, ALSeqPlayer *player);

void sequenceReleaseVoice(ALSeqPlayer *player, AlVoice *voice, s32 delta);

s32 sequenceCheckRelease(ALSeqPlayer *player, AlVoice *voice, s32 delta);

void sequencePostNextEvent(ALSeqPlayer *player);

ALSound *sequenceFindSound(ALSeqPlayer *player, u8 key, u8 velocity, u8 channel);

#endif
