#ifndef SDK_SEQUENCE_PLAYER_H
#define SDK_SEQUENCE_PLAYER_H

#include <ultra64.h>

enum {
    SEQUENCE_DEFAULT_TICK_US = 488,
    SEQUENCE_FRAME_US = 16000,
    SEQUENCE_MAX_VOLUME = 0x7FFF
};

void seqPlayerInit(ALSeqPlayer *player, AlSeqpConfig *config);
ALMicroTime sequencePlayerUpdate(void *node);
void sequenceResetChannel(ALSeqPlayer *owner, int index);
void sequenceInitFromBank(ALSeqPlayer *player, ALBank *bank);
ALMicroTime sequenceVoiceDelta(AlVoiceState *voice, ALMicroTime time);
s16 sequenceVoiceGain(AlVoiceState *voice, ALSeqPlayer *player);
void sequenceReleaseVoice(ALSeqPlayer *player, AlVoice *voice, ALMicroTime delta);
s32 sequenceCheckRelease(ALSeqPlayer *player, AlVoice *voice, ALMicroTime killTime);
void sequenceFreeVoice(ALSeqPlayer *player, void *voice);
void sequencePostNextEvent(ALSeqPlayer *player);
ALPan sequenceVoicePan(AlVoiceState *voice, ALSeqPlayer *player);
AlVoiceState *sequenceFindVoice(ALSeqPlayer *player, u8 key, u8 channel);
AlVoiceState *sequenceAllocateVoice(ALSeqPlayer *player, u8 key, u8 velocity, u8 channel);
ALSound *sequenceFindSound(ALSeqPlayer *player, u8 key, u8 velocity, u8 channel);
void sequenceStopOscillator(ALSeqPlayer *player, AlVoiceState *voice);
void sequenceResetChannels(ALSeqPlayer *player);
void sequenceSetInstrument(ALSeqPlayer *owner, ALInstrument *src, int index);

#endif
