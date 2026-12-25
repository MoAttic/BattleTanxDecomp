#include "sdk/sequence_player_init.h"

s16 sequenceVoiceGain(AlVoiceState *voice, ALSeqPlayer *player) {
    s32 gain, volume;

    gain = voice->tremelo * voice->velocity * voice->envGain;
    gain >>= 6;
    volume = player->chanState[voice->channel].vol * voice->sound->sampleVolume * player->vol;
    volume >>= 14;
    gain *= volume;
    gain = (u32)gain >> 15;
    return gain;
}
