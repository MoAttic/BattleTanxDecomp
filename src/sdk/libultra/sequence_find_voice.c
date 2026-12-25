#include "sdk/sequence_player_init.h"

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
