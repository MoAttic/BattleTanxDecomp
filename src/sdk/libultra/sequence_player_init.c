#include "sdk/sequence_player_init.h"
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800e9538.h"

#include "sdk/audio_data.h"
#include "shared/bt_span_1000_code_80119b60.h"

#include "sdk/audio_utility.h"
ALMicroTime sequencePlayerUpdate(void *);

void seqPlayerInit(ALSeqPlayer *player, AlSeqpConfig *config) {
    AlEvent event;
    AlHeap *heap = config->heap;
    AlVoiceState *voices;
    AlEventListItem *events;
    s32 i;

    /* IDO reserves one event on the stack even though no fields are read. */
    (void)&event;

    player->bank = NULL;
    player->target = NULL;
    player->drvr = (AlSynth *)audioSynthDriver;
    player->chanMask = 0xFF;
    player->uspt = SEQUENCE_DEFAULT_TICK_US;
    player->nextDelta = 0;
    player->state = 0;
    player->vol = SEQUENCE_MAX_VOLUME;
    player->debugFlags = config->debugFlags;
    player->frameTime = SEQUENCE_FRAME_US;
    player->curTime = 0;
    player->initOsc = (ALOscInit)config->initOsc;
    player->updateOsc = (ALOscUpdate)config->updateOsc;
    player->stopOsc = (ALOscStop)config->stopOsc;
    player->loopStart = NULL;
    player->loopEnd = NULL;
    player->loopCount = 0;
    player->nextEvent.type = 9;
    player->maxChannels = config->maxChannels;
    player->chanState = (AlChanState *)audioHeapAllocate(0, 0, heap, config->maxChannels, sizeof(AlChanState));
    channelsResetAll(player);
    voices = (AlVoiceState *)audioHeapAllocate(0, 0, heap, config->maxVoices, sizeof(AlVoiceState));
    player->vFreeList = NULL;
    for (i = 0; i < config->maxVoices; i++) {
        (voices + i)->next = player->vFreeList;
        player->vFreeList = voices + i;
    }
    player->vAllocTail = player->vAllocHead = NULL;
    events = (AlEventListItem *)audioHeapAllocate(0, 0, heap, config->maxEvents, sizeof(AlEventListItem));
    eventPoolInit(&player->evtq, events, config->maxEvents);
    player->node.next = NULL;
    player->node.handler = sequencePlayerUpdate;
    player->node.clientData = player;
    listPushFrontMasked((AlSynth *)audioSynthDriver, player);
}
