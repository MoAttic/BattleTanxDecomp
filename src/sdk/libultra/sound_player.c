#include "sdk/sound_player.h"
#include "sdk/sound_slot.h"
#include "sdk/audio_heap_allocate.h"
#include "sdk/event_post.h"
#include "sdk/audio_data.h"
#include "game/mapped_calls.h"

void soundPlayerInit(ALSndPlayer *player, AlSndpConfig *config) {
    AlEventListItem *events;
    AlEvent event;
    u32 i;
    SoundSlot *states;

    player->maxSounds = config->maxSounds;
    player->target = -1;
    player->frameTime = 16000;
    player->sndState = audioHeapAllocate(0, 0, config->heap, 1, config->maxSounds * sizeof(SoundSlot));
    states = player->sndState;
    for (i = 0; i < (u32)config->maxSounds; i++) {
        states[i].sound = NULL;
    }

    events = audioHeapAllocate(0, 0, config->heap, 1, config->maxEvents * sizeof(AlEventListItem));
    eventPoolInit(&player->evtq, events, config->maxEvents);

    player->drvr = (AlSynth *)audioSynthDriver;
    player->node.next = 0;
    player->node.handler = (ALVoiceHandler)audioProcessSoundEvents;
    player->node.clientData = player;
    listPushFrontMasked(player->drvr, &player->node);

    event.type = 5;
    audioPostEvent((u8 *)&player->evtq, &event.type, player->frameTime);
    player->nextDelta = eventListNext(&player->evtq, &player->nextEvent.type);
}
