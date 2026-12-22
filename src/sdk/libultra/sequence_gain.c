#include "sdk/sequence_gain.h"
#include "sdk/sequence_find_voice.h"
#include "sdk/sequence_allocate_voice.h"
#include "sdk/sequence_stop_oscillator.h"
#include "sdk/sequence_release.h"
#include "sdk/sequence_release_check.h"
#include "sdk/sequence_next_event.h"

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
