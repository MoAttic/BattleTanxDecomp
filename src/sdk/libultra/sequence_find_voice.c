#include "sdk/sequence_find_voice.h"
#include "sdk/sequence_allocate_voice.h"
#include "sdk/sequence_stop_oscillator.h"
#include "sdk/sequence_gain.h"
#include "sdk/sequence_release.h"
#include "sdk/sequence_release_check.h"
#include "sdk/sequence_next_event.h"

AlVoiceState *sequenceFindVoice(ALSeqPlayer *player, u8 key, u8 channel) {
    AlVoiceState *voice;

    for (voice = player->vAllocHead; voice; voice = voice->next) {
        if (voice->key == key && voice->channel == channel) {
            if (voice->phase != 3 && voice->phase != 4) {
                return voice;
            }
        }
    }
    return NULL;
}
