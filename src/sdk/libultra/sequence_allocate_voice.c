#include "sdk/sequence_player_init.h"

AlVoiceState *sequenceAllocateVoice(ALSeqPlayer *player, u8 key, u8 velocity, u8 channel) {
    AlVoiceState *voice = player->vFreeList;

    if (voice) {
        player->vFreeList = voice->next;
        voice->next = NULL;
        if (player->vAllocHead == NULL) {
            player->vAllocHead = voice;
        } else {
            player->vAllocTail->next = voice;
        }
        player->vAllocTail = voice;
        voice->channel = channel;
        voice->key = key;
        voice->velocity = velocity;
        voice->voice.clientPrivate = voice;
    }
    return voice;
}
