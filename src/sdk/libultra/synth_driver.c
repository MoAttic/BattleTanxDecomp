/*
 * The synthesizer: it owns the voices, the buses and the updates that wait for their time, and builds the command list of a
 * frame. The file is compiled as a whole (-O3).
 */
#include <ultra64.h>
#include "sdk/libultra.h"

#include "sdk/audio_calls.h"
#include "sdk/audio_links.h"
#include "sdk/audio_setup.h"
#include "sdk/audio_utility.h"
#include "sdk/aux_bus.h"
#include "sdk/voice_commands.h"
#include "sdk/voice_lists.h"
#include "sdk/voice_pool.h"

#define SYNTH_MAX_SAMPLES 160
#define SYNTH_TIME_LIMIT 0x7FFFFFFF
#define SYNTH_US_PER_SECOND 1000000.0

static s32 synthNextSampleTime(AlSynth *synth, AlPlayer **client);
static s32 synthTimeToSamples(AlSynth *synth, s32 time);

/** Find the player that is due next, and its time. */
static s32 synthNextSampleTime(AlSynth *synth, AlPlayer **client) {
    ALMicroTime delta = SYNTH_TIME_LIMIT;
    AlPlayer *player;

    *client = 0;
    for (player = synth->head; player != 0; player = player->next) {
        if (player->samplesLeft - synth->curSamples < delta) {
            *client = player;
            delta = player->samplesLeft - synth->curSamples;
        }
    }
    return (*client)->samplesLeft;
}

/** The samples of a time in microseconds. */
static s32 synthTimeToSamples(AlSynth *synth, s32 time) {
    f32 samples;

    samples = ((f32)time) * (f32)synth->outputRate / SYNTH_US_PER_SECOND + 0.5;
    return (s32)samples;
}

/**
 * Set up the synthesizer: its buses, its voices with their filters, and its list of updates.
 *
 * @param synth the synthesizer to fill
 * @param config the limits, the output rate, the effect and the heap
 */
void synthDriverInitClient(AlSynth *synth, AlSynConfig *config) {
    s32 i;
    AudioVoice *voice;
    AudioVoice *voices;
    AlHeap *heap = config->heap;
    void *auxSources;
    void *mainSources;
    SaveFilter *save;
    VoiceStart *updates;
    VoiceStart *update;
    AudioSource *chain;

    synth->head = NULL;
    synth->numPVoices = config->maxPVoices;
    synth->curSamples = 0;
    synth->paramSamples = 0;
    synth->outputRate = config->outputRate;
    synth->maxOutSamples = SYNTH_MAX_SAMPLES;
    synth->dma = (ALDMANew)config->dmaproc;

    save = audioHeapAllocate(0, 0, heap, 1, sizeof(SaveFilter));
    audioCallbackRecordInit(save);
    synth->outputFilter = (struct ALFilter_s *)save;

    synth->auxBus = audioHeapAllocate(0, 0, heap, 1, sizeof(AudioBus));
    synth->maxAuxBusses = 1;
    auxSources = audioHeapAllocate(0, 0, heap, config->maxPVoices, sizeof(void *));
    callbackSetupAuxPull((int *)synth->auxBus, (int)auxSources, config->maxPVoices);

    synth->mainBus = audioHeapAllocate(0, 0, heap, 1, sizeof(AudioBufferList));
    mainSources = audioHeapAllocate(0, 0, heap, config->maxPVoices, sizeof(void *));
    callbackSetupMixSources((int *)synth->mainBus, (int)mainSources, config->maxPVoices);

    if (config->fxType != AL_FX_NONE) {
        audioBusInitFilter((AudioBusOwner *)synth, 0, config, heap);
    } else {
        audioBufferListAppend((AudioBufferList *)synth->mainBus, AL_FILTER_ADD_SOURCE, synth->auxBus);
    }

    synth->pFreeList.next = 0;
    synth->pFreeList.prev = 0;
    synth->pLameList.next = 0;
    synth->pLameList.prev = 0;
    synth->pAllocList.next = 0;
    synth->pAllocList.prev = 0;

    voices = audioHeapAllocate(0, 0, heap, config->maxPVoices, sizeof(AudioVoice));
    for (i = 0; i < config->maxPVoices; i++) {
        voice = &voices[i];
        audioLinkNode((struct ListNode *)voice, (struct ListNode *)&synth->pFreeList);
        voice->owner = 0;
        callbackSetupSource0(&voice->decoder, (s32 (*)(void *))synth->dma, (s32)heap);
        adpcmDecoderSetParameter(&voice->decoder, AL_FILTER_SET_SOURCE, 0);
        callbackSetupResampler((struct AudioFilter *)&voice->resampler, (s32)heap);
        resamplerSetParameter(&voice->resampler, AL_FILTER_SET_SOURCE, &voice->decoder);
        callbackSetupSource4(&voice->envelope, (s32)heap);
        envelopeSetParameter(&voice->envelope, AL_FILTER_SET_SOURCE, &voice->resampler);
        audioAuxAddSource((AudioBufferList *)synth->auxBus, AL_FILTER_ADD_SOURCE, &voice->envelope);
        chain = (AudioSource *)&voice->envelope;
        voice->filter = chain;
    }

    filterSetParameter((FilterState *)save, AL_FILTER_SET_SOURCE, synth->mainBus);

    updates = audioHeapAllocate(0, 0, heap, config->maxUpdates, sizeof(VoiceStart));
    synth->paramList = 0;
    for (i = 0; i < config->maxUpdates; i++) {
        update = &updates[i];
        update->next = (AudioUpdate *)synth->paramList;
        synth->paramList = (struct ALParam_s *)update;
    }
    synth->heap = heap;
}

/**
 * Build the command list of a frame: call the players that are due, then render in blocks.
 *
 * @param commandList the place of the commands
 * @param commandCount where the count of the commands goes
 * @param outputBuffer where the samples go
 * @param samples the samples of the frame
 * @return the end of the commands
 */
u64 *synthDriverBuildFrame(u64 *commandList, s32 *commandCount, s16 *outputBuffer, s32 samples) {
    AlPlayer *client;
    AudioSource *output;
    AlSynth *synth = (AlSynth *)audioSynthDriver;
    s16 place = 0;
    Acmd *end = (Acmd *)commandList;
    Acmd *cursor;
    s32 count;
    s16 *buffer = outputBuffer;

    if (synth->head == 0) {
        *commandCount = 0;
        return commandList;
    }

    for (synth->paramSamples = synthNextSampleTime(synth, &client); synth->paramSamples - synth->curSamples < samples;
         synth->paramSamples = synthNextSampleTime(synth, &client)) {
        synth->paramSamples &= ~0xF;
        client->samplesLeft += synthTimeToSamples(synth, (*client->handler)(client));
    }
    synth->paramSamples &= ~0xF;

    while (samples > 0) {
        count = MIN(synth->maxOutSamples, samples);
        cursor = end;
        aSegment(cursor++, 0, 0);
        output = (AudioSource *)synth->outputFilter;
        (*output->setParameter)(output, AL_FILTER_SET_DRAM, buffer);
        end = (*output->pull)(output, &place, count, synth->curSamples, cursor);
        samples -= count;
        buffer += count << 1;
        synth->curSamples += count;
    }
    *commandCount = (s32)(end - (Acmd *)commandList);
    audioReclaimLameList(synth);
    return (u64 *)end;
}

/** Take an update from the free list. */
AudioUpdate *audioAllocateUpdate(void) {
    AudioUpdate *update = 0;
    AlSynth *synth = (AlSynth *)audioSynthDriver;

    if (synth->paramList) {
        update = (AudioUpdate *)synth->paramList;
        synth->paramList = (struct ALParam_s *)update->next;
        update->next = 0;
    }
    return update;
}

/** Give an update back to the free list. */
void updatePoolFree(AudioUpdate *update) {
    AlSynth *synth = (AlSynth *)audioSynthDriver;

    update->next = (AudioUpdate *)synth->paramList;
    synth->paramList = (struct ALParam_s *)update;
}

/** Make the voices that were released during the frame free again. */
void audioReclaimLameList(AlSynth *synth) {
    AlLink *node;

    while ((node = synth->pLameList.next) != 0) {
        audioUnlinkNode((struct ListNode *)node);
        audioLinkNode((struct ListNode *)node, (struct ListNode *)&synth->pFreeList);
    }
}

/** Release a voice, it is free again at the end of the frame. */
void audioVoiceMoveToLameList(AlSynth *synth, struct ListNode *voice) {
    audioUnlinkNode(voice);
    audioLinkNode(voice, (struct ListNode *)&synth->pLameList);
}

/** The samples of a time in microseconds, in whole blocks of sixteen. */
s32 audioDurationToSamples(AlSynth *synth, s32 time) {
    return synthTimeToSamples(synth, time) & ~0xF;
}
