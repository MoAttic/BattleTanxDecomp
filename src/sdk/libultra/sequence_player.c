/*
 * The sequence player: it reads the events of a MIDI sequence, gives notes to the voices of the synthesizer and runs their
 * envelopes and oscillators. The file is compiled as a whole (-O3), so its static functions share registers.
 */
#include <ultra64.h>
#include "sdk/sequence_player.h"

#include "game/mapped_calls.h"
#include "game/sys_8011c210.h"
#include "sdk/audio_calls.h"
#include "sdk/audio_data.h"
#include "sdk/audio_filters.h"
#include "sdk/audio_links.h"
#include "sdk/audio_utility.h"
#include "sdk/voice_commands.h"
#include "sdk/voice_volume.h"
#include "shared/bt_callback_state.h"

#define SEQUENCE_KILL_TIME 50000
#define SEQUENCE_DEFAULT_TEMPO 500000.0f
#define SEQUENCE_VOICE_TREMOLO 1
#define SEQUENCE_VOICE_VIBRATO 2

static void sequenceHandleNextEvent(ALSeqPlayer *player);
static void sequenceSetTempo(ALSeqPlayer *player, f32 tempo);
static void sequenceHandleTempoEvent(ALSeqPlayer *player, AlEvent *event);
static void sequenceHandleMidiEvent(ALSeqPlayer *player, AlEvent *event);

/**
 * Set up a sequence player and add it to the synthesizer.
 *
 * @param player the player to fill
 * @param config its limits, its heap and the routines of its oscillators
 */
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
    player->state = AL_STOPPED;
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
    player->nextEvent.type = AL_SEQP_API_EVT;
    player->maxChannels = config->maxChannels;
    player->chanState = (AlChanState *)audioHeapAllocate(0, 0, heap, config->maxChannels, sizeof(AlChanState));
    sequenceResetChannels(player);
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

/**
 * Run the events of a sequence player that are due.
 *
 * @param node the sequence player
 * @return the time to the next event
 */
ALMicroTime sequencePlayerUpdate(void *node) {
    ALSeqPlayer *player = (ALSeqPlayer *)node;
    AlEvent event;
    AlVoice *voice;
    ALMicroTime delta;
    AlVoiceState *state;
    void *oscillator;
    f32 level;
    u8 channel;

    do {
        switch (player->nextEvent.type) {
        case AL_SEQ_REF_EVT:
            sequenceHandleNextEvent(player);
            break;
        case AL_SEQP_API_EVT:
            event.type = AL_SEQP_API_EVT;
            audioPostEvent((u8 *)&player->evtq, &event.type, player->frameTime);
            break;
        case AL_NOTE_END_EVT:
            voice = player->nextEvent.msg.note.voice;
            audioVoicePostType15(player->drvr, voice);
            audioVoiceRelease(player->drvr, voice);
            state = (AlVoiceState *)voice->clientPrivate;
            if (state->flags) {
                sequenceStopOscillator(player, state);
            }
            sequenceFreeVoice(player, voice);
            break;
        case AL_SEQP_ENV_EVT:
            voice = player->nextEvent.msg.vol.voice;
            state = (AlVoiceState *)voice->clientPrivate;
            if (state->envPhase == AL_PHASE_ATTACK) {
                state->envPhase = AL_PHASE_DECAY;
            }
            delta = player->nextEvent.msg.vol.delta;
            state->envGain = player->nextEvent.msg.vol.vol;
            state->envEndTime = player->curTime + delta;
            audioScheduleVolume(player->drvr, voice, sequenceVoiceGain(state, player), delta);
            break;
        case AL_TREM_OSC_EVT:
            state = player->nextEvent.msg.osc.vs;
            oscillator = player->nextEvent.msg.osc.oscState;
            delta = (*player->updateOsc)(oscillator, &level);
            state->tremelo = (u8)level;
            audioScheduleVolume(player->drvr, &state->voice, sequenceVoiceGain(state, player),
                                sequenceVoiceDelta(state, player->curTime));
            event.type = AL_TREM_OSC_EVT;
            event.msg.osc.vs = state;
            event.msg.osc.oscState = oscillator;
            audioPostEvent((u8 *)&player->evtq, &event.type, delta);
            break;
        case AL_VIB_OSC_EVT:
            state = player->nextEvent.msg.osc.vs;
            oscillator = player->nextEvent.msg.osc.oscState;
            channel = player->nextEvent.msg.osc.chan;
            delta = (*player->updateOsc)(oscillator, &level);
            state->vibrato = level;
            audioVoicePostPitch(player->drvr, &state->voice,
                                state->pitch * state->vibrato * player->chanState[channel].pitchBend);
            event.type = AL_VIB_OSC_EVT;
            event.msg.osc.vs = state;
            event.msg.osc.oscState = oscillator;
            event.msg.osc.chan = channel;
            audioPostEvent((u8 *)&player->evtq, &event.type, delta);
            break;
        case AL_SEQP_MIDI_EVT:
            sequenceHandleMidiEvent(player, &player->nextEvent);
            break;
        case AL_SEQP_META_EVT:
            sequenceHandleTempoEvent(player, &player->nextEvent);
            break;
        case AL_SEQP_PLAY_EVT:
            if (player->state != AL_PLAYING) {
                player->state = AL_PLAYING;
                sequencePostNextEvent(player);
            }
            break;
        case AL_SEQP_STOP_EVT:
            if (player->state == AL_STOPPING) {
                for (state = player->vAllocHead; state != 0; state = player->vAllocHead) {
                    audioVoicePostType15(player->drvr, &state->voice);
                    audioVoiceRelease(player->drvr, &state->voice);
                    if (state->flags) {
                        sequenceStopOscillator(player, state);
                    }
                    sequenceFreeVoice(player, &state->voice);
                }
                player->curTime = 0;
                player->state = AL_STOPPED;
            }
            break;
        case AL_SEQP_STOPPING_EVT:
            if (player->state == AL_PLAYING) {
                eventListRemoveMatching(&player->evtq, AL_SEQ_REF_EVT);
                eventListRemoveMatching(&player->evtq, AL_SEQP_MIDI_EVT);
                for (state = player->vAllocHead; state != 0; state = state->next) {
                    if (sequenceCheckRelease(player, &state->voice, SEQUENCE_KILL_TIME)) {
                        sequenceReleaseVoice(player, &state->voice, SEQUENCE_KILL_TIME);
                    }
                }
                player->state = AL_STOPPING;
                event.type = AL_SEQP_STOP_EVT;
                audioPostEvent((u8 *)&player->evtq, &event.type, AL_EVTQ_END);
            }
            break;
        case AL_SEQP_VOL_EVT:
            player->vol = player->nextEvent.msg.spvol.vol;
            for (state = player->vAllocHead; state != 0; state = state->next) {
                audioScheduleVolume(player->drvr, &state->voice, sequenceVoiceGain(state, player),
                                    sequenceVoiceDelta(state, player->curTime));
            }
            break;
        case AL_SEQP_LOOP_EVT:
            player->loopStart = player->nextEvent.msg.loop.start;
            player->loopEnd = player->nextEvent.msg.loop.end;
            player->loopCount = player->nextEvent.msg.loop.count;
            break;
        case AL_SEQP_PRIORITY_EVT:
            channel = player->nextEvent.msg.sppriority.chan;
            player->chanState[channel].priority = player->nextEvent.msg.sppriority.priority;
            break;
        case AL_SEQP_SEQ_EVT:
            player->target = player->nextEvent.msg.spseq.seq;
            sequenceSetTempo(player, SEQUENCE_DEFAULT_TEMPO);
            if (player->bank) {
                sequenceInitFromBank(player, player->bank);
            }
            break;
        case AL_SEQP_BANK_EVT:
            player->bank = player->nextEvent.msg.spbank.bank;
            sequenceInitFromBank(player, player->bank);
            break;
        }
        player->nextDelta = eventListNext(&player->evtq, &player->nextEvent.type);
    } while (player->nextDelta == 0);
    player->curTime += player->nextDelta;
    return player->nextDelta;
}

/** Take the next event of the sequence and play it. */
static void sequenceHandleNextEvent(ALSeqPlayer *player) {
    AlEvent event;

    if (player->target == 0) {
        return;
    }
    sequenceReadEvent((SequenceCursor *)player->target, (SequenceEvent *)&event);
    switch (event.type) {
    case AL_SEQ_MIDI_EVT:
        sequenceHandleMidiEvent(player, &event);
        sequencePostNextEvent(player);
        break;
    case AL_TEMPO_EVT:
        sequenceHandleTempoEvent(player, &event);
        sequencePostNextEvent(player);
        break;
    case AL_SEQ_END_EVT:
        player->state = AL_STOPPING;
        event.type = AL_SEQP_STOP_EVT;
        audioPostEvent((u8 *)&player->evtq, &event.type, AL_EVTQ_END);
        break;
    }
}

/** Take the instrument of every channel away and reset its performance settings. */
void sequenceResetChannels(ALSeqPlayer *player) {
    s32 index;

    for (index = 0; index < player->maxChannels; index++) {
        player->chanState[index].instrument = NULL;
        sequenceResetChannel(player, index);
    }
}

/** Reset the performance settings of a channel. */
void sequenceResetChannel(ALSeqPlayer *owner, int index) {
    owner->chanState[index].fxId = 0;
    owner->chanState[index].fxmix = 0;
    owner->chanState[index].pan = AL_PAN_CENTER;
    owner->chanState[index].vol = AL_VOL_FULL;
    owner->chanState[index].priority = 5;
    owner->chanState[index].sustain = 0;
    owner->chanState[index].bendRange = 200;
    owner->chanState[index].pitchBend = 1.0f;
}

/** Give every channel the first instrument of a bank, and the drum channel its percussion. */
void sequenceInitFromBank(ALSeqPlayer *player, ALBank *bank) {
    ALInstrument *instrument;
    s32 index = 0;

    do {
        instrument = bank->instArray[index++];
    } while (!instrument);
    for (index = 0; index < player->maxChannels; index++) {
        sequenceResetChannel(player, index);
        sequenceSetInstrument(player, instrument, index);
    }
    if (bank->percussion) {
        sequenceResetChannel(player, index);
        sequenceSetInstrument(player, bank->percussion, 9);
    }
}

/** Set the time of one tick from a tempo. */
static void sequenceSetTempo(ALSeqPlayer *player, f32 tempo) {
    if (player->target) {
        player->uspt = (s32)((f32)tempo * (f32)player->target->qnpt);
    } else {
        player->uspt = SEQUENCE_DEFAULT_TICK_US;
    }
}

/** The time left of the envelope segment of a voice, or the time of a gain change when it is over. */
ALMicroTime sequenceVoiceDelta(AlVoiceState *voice, ALMicroTime time) {
    ALMicroTime delta = voice->envEndTime - time;

    if (delta >= 0) {
        return delta;
    }
    return AL_GAIN_CHANGE_TIME;
}

/** The volume of a voice from its envelope, velocity, sound, channel and player. */
s16 sequenceVoiceGain(AlVoiceState *voice, ALSeqPlayer *player) {
    u32 gain, volume;

    gain = (voice->tremelo * voice->velocity * voice->envGain) >> 6;
    volume = (player->chanState[voice->channel].vol * voice->sound->sampleVolume * player->vol) >> 14;
    gain *= volume;
    gain >>= 15;
    return (s16)gain;
}

/** Release a voice: fade it out in a given time and end its note then. */
void sequenceReleaseVoice(ALSeqPlayer *player, AlVoice *voice, ALMicroTime delta) {
    AlEvent event;
    AlLink *node, *nextNode;
    AlEventListItem *item, *next;
    AlVoiceState *state = (AlVoiceState *)voice->clientPrivate;

    if (state->envPhase == AL_PHASE_ATTACK) {
        for (node = player->evtq.allocList.next; node != 0; node = nextNode) {
            nextNode = node->next;
            item = (AlEventListItem *)node;
            next = (AlEventListItem *)nextNode;
            if (item->evt.type == AL_SEQP_ENV_EVT) {
                if (item->evt.msg.vol.voice == voice) {
                    if (next) {
                        next->delta += item->delta;
                    }
                    audioUnlinkNode((struct ListNode *)node);
                    audioLinkNode((struct ListNode *)node, (struct ListNode *)&player->evtq.freeList);
                }
            }
        }
    }
    state->velocity = 0;
    state->envPhase = AL_PHASE_RELEASE;
    state->envGain = 0;
    state->envEndTime = player->curTime + delta;
    audioSetPriority(player->drvr, voice, 0);
    audioScheduleVolume(player->drvr, voice, 0, delta);
    event.type = AL_NOTE_END_EVT;
    event.msg.note.voice = voice;
    audioPostEvent((u8 *)&player->evtq, &event.type, delta);
}

/** Tell if a voice still needs its release: its note end comes later than a given time. */
s32 sequenceCheckRelease(ALSeqPlayer *player, AlVoice *voice, ALMicroTime killTime) {
    AlLink *node, *nextNode;
    AlEventListItem *item, *next;
    u8 needsKill;
    ALMicroTime time;

    time = 0;
    needsKill = TRUE;
    for (node = player->evtq.allocList.next; node != 0; node = nextNode) {
        nextNode = node->next;
        item = (AlEventListItem *)node;
        next = (AlEventListItem *)nextNode;
        time += item->delta;
        if (item->evt.type == AL_NOTE_END_EVT) {
            if (item->evt.msg.note.voice == voice) {
                if (time > killTime) {
                    if (next) {
                        next->delta += item->delta;
                    }
                    audioUnlinkNode((struct ListNode *)node);
                    audioLinkNode((struct ListNode *)node, (struct ListNode *)&player->evtq.freeList);
                } else {
                    needsKill = FALSE;
                }
                break;
            }
        }
    }
    return needsKill;
}

/** Give the state of a voice back to the free list. */
void sequenceFreeVoice(ALSeqPlayer *player, void *voice) {
    AlVoiceState *previous = 0;
    AlVoiceState *state;

    for (state = player->vAllocHead; state != 0; state = state->next) {
        if (&state->voice == voice) {
            if (previous) {
                previous->next = state->next;
            } else {
                player->vAllocHead = state->next;
            }
            if (state == player->vAllocTail) {
                player->vAllocTail = previous;
            }
            state->next = player->vFreeList;
            player->vFreeList = state;
            return;
        }
        previous = state;
    }
}

/** Post the reference event for the next event of the sequence, with its loop. */
void sequencePostNextEvent(ALSeqPlayer *player) {
    AlEvent event;
    s32 delta;
    AlSeq *sequence = player->target;

    if (player->state != AL_PLAYING || sequence == NULL) {
        return;
    }
    if (!sequencePeekDelta(sequence, &delta)) {
        return;
    }
    if (player->loopCount) {
        if (sequenceGetTicks((s32)sequence) + delta >= player->loopEnd->curTicks) {
            sequenceRestorePosition(sequence, player->loopStart);
            if (player->loopCount != -1) {
                player->loopCount--;
            }
        }
    }
    event.type = AL_SEQ_REF_EVT;
    audioPostEvent((u8 *)&player->evtq, &event.type, player->uspt * delta);
}

/** Set the tempo of a player from a tempo event of its sequence. */
static void sequenceHandleTempoEvent(ALSeqPlayer *player, AlEvent *event) {
    AlTempoEvent *change = &event->msg.tempo;
    s32 tempo;

    if (event->msg.tempo.status == AL_MIDI_Meta) {
        if (event->msg.tempo.type == AL_MIDI_META_TEMPO) {
            tempo = (change->byte1 << 16) | (change->byte2 << 8) | (change->byte3 << 0);
            sequenceSetTempo(player, (f32)tempo);
        }
    }
}

/** The pan of a voice from its channel and its sound. */
ALPan sequenceVoicePan(AlVoiceState *voice, ALSeqPlayer *player) {
    s32 pan;

    pan = player->chanState[voice->channel].pan - AL_PAN_CENTER + voice->sound->samplePan;
    pan = MAX(pan, AL_PAN_LEFT);
    pan = MIN(pan, AL_PAN_RIGHT);
    return (ALPan)pan;
}

/** Find the voice that holds a key of a channel. */
AlVoiceState *sequenceFindVoice(ALSeqPlayer *player, u8 key, u8 channel) {
    AlVoiceState *voice;

    for (voice = player->vAllocHead; voice != 0; voice = voice->next) {
        if (voice->key == key && voice->channel == channel && voice->phase != AL_PHASE_RELEASE &&
            voice->phase != AL_PHASE_SUSTREL) {
            return voice;
        }
    }
    return 0;
}

/** Take a voice state from the free list for a key of a channel. */
AlVoiceState *sequenceAllocateVoice(ALSeqPlayer *player, u8 key, u8 velocity, u8 channel) {
    AlVoiceState *voice = player->vFreeList;

    if (voice) {
        player->vFreeList = voice->next;
        voice->next = 0;
        if (!player->vAllocHead) {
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

/** Find the sound of the instrument of a channel for a key and a velocity. */
ALSound *sequenceFindSound(ALSeqPlayer *player, u8 key, u8 velocity, u8 channel) {
    ALInstrument *instrument = player->chanState[channel].instrument;
    s32 low = 1;
    s32 high = instrument->soundCount;
    s32 mid;
    ALKeyMap *range;

    while (high >= low) {
        mid = (low + high) / 2;
        range = instrument->soundArray[mid - 1]->keyMap;
        if (key >= range->keyMin && key <= range->keyMax && velocity >= range->velocityMin &&
            velocity <= range->velocityMax) {
            return instrument->soundArray[mid - 1];
        } else if (key < range->keyMin || (velocity < range->velocityMin && key <= range->keyMax)) {
            high = mid - 1;
        } else {
            low = mid + 1;
        }
    }
    return 0;
}

/**
 * Play one MIDI event.
 *
 * @param player the sequence player
 * @param event the event, with a MIDI message
 */
static void sequenceHandleMidiEvent(ALSeqPlayer *player, AlEvent *event) {
    AlVoice *voice;
    AlVoiceState *state;
    s32 status;
    u8 channel;
    u8 key;
    u8 velocity;
    u8 byte1;
    u8 byte2;
    AlMIDIEvent *midi = &event->msg.midi;
    s16 volume;
    AlEvent next;
    ALMicroTime delta;
    AlVoiceState *started;
    ALPan pan;
    s32 bend;

    status = midi->status & AL_MIDI_StatusMask;
    channel = midi->status & AL_MIDI_ChannelMask;
    byte1 = key = midi->byte1;
    byte2 = velocity = midi->byte2;

    switch (status) {
    case AL_MIDI_NoteOn:
        if (velocity != 0) {
            ALVoiceConfig config;
            ALSound *sound;
            s16 cents;
            f32 pitch, level;
            u8 fxmix;
            void *oscillator;
            ALInstrument *instrument;

            if (player->state != AL_PLAYING) {
                break;
            }
            sound = sequenceFindSound(player, key, velocity, channel);
            if (!sound) {
                return;
            }
            config.priority = player->chanState[channel].priority;
            config.fxBus = 0;
            config.unityPitch = 0;
            started = sequenceAllocateVoice(player, key, velocity, channel);
            if (!started) {
                return;
            }
            voice = &started->voice;
            audioAllocateVoice(player->drvr, voice, &config);

            started->sound = sound;
            started->envPhase = AL_PHASE_ATTACK;
            if (player->chanState[channel].sustain > AL_SUSTAIN) {
                started->phase = AL_PHASE_SUSTAIN;
            } else {
                started->phase = AL_PHASE_NOTEON;
            }
            cents = (key - sound->keyMap->keyBase) * 100 + sound->keyMap->detune;
            started->pitch = floatPowInt(cents);
            started->envGain = sound->envelope->attackVolume;
            started->envEndTime = player->curTime + sound->envelope->attackTime;

            started->flags = 0;
            instrument = player->chanState[channel].instrument;
            level = (f32)AL_VOL_FULL;
            if (instrument->tremType) {
                if (player->initOsc) {
                    delta = (*player->initOsc)(&oscillator, &level, instrument->tremType, instrument->tremRate,
                                               instrument->tremDepth, instrument->tremDelay);
                    if (delta) {
                        next.type = AL_TREM_OSC_EVT;
                        next.msg.osc.vs = started;
                        next.msg.osc.oscState = oscillator;
                        audioPostEvent((u8 *)&player->evtq, &next.type, delta);
                        started->flags |= SEQUENCE_VOICE_TREMOLO;
                    }
                }
            }
            started->tremelo = (u8)level;

            level = 1.0f;
            if (instrument->vibType) {
                if (player->initOsc) {
                    delta = (*player->initOsc)(&oscillator, &level, instrument->vibType, instrument->vibRate,
                                               instrument->vibDepth, instrument->vibDelay);
                    if (delta) {
                        next.type = AL_VIB_OSC_EVT;
                        next.msg.osc.vs = started;
                        next.msg.osc.oscState = oscillator;
                        next.msg.osc.chan = channel;
                        audioPostEvent((u8 *)&player->evtq, &next.type, delta);
                        started->flags |= SEQUENCE_VOICE_VIBRATO;
                    }
                }
            }
            started->vibrato = level;

            fxmix = player->chanState[channel].fxmix;
            pitch = started->pitch * player->chanState[channel].pitchBend * started->vibrato;
            pan = sequenceVoicePan(started, player);
            volume = sequenceVoiceGain(started, player);
            delta = sound->envelope->attackTime;
            audioStartVoice(player->drvr, voice, sound->wavetable, pitch, volume, pan, fxmix, delta);

            next.type = AL_SEQP_ENV_EVT;
            next.msg.vol.voice = voice;
            next.msg.vol.vol = sound->envelope->decayVolume;
            next.msg.vol.delta = sound->envelope->decayTime;
            delta = sound->envelope->attackTime;
            audioPostEvent((u8 *)&player->evtq, &next.type, delta);
            break;
        }
        /* A note on without velocity is a note off. */
    case AL_MIDI_NoteOff:
        state = sequenceFindVoice(player, key, channel);
        if (!state) {
            return;
        }
        if (state->phase == AL_PHASE_SUSTAIN) {
            state->phase = AL_PHASE_SUSTREL;
        } else {
            state->phase = AL_PHASE_RELEASE;
            sequenceReleaseVoice(player, &state->voice, state->sound->envelope->releaseTime);
        }
        break;
    case AL_MIDI_PolyKeyPressure:
        state = sequenceFindVoice(player, key, channel);
        if (!state) {
            return;
        }
        state->velocity = byte2;
        audioScheduleVolume(player->drvr, &state->voice, sequenceVoiceGain(state, player),
                            sequenceVoiceDelta(state, player->curTime));
        break;
    case AL_MIDI_ChannelPressure:
        for (state = player->vAllocHead; state != 0; state = state->next) {
            if (state->channel == channel) {
                state->velocity = byte1;
                audioScheduleVolume(player->drvr, &state->voice, sequenceVoiceGain(state, player),
                                    sequenceVoiceDelta(state, player->curTime));
            }
        }
        break;
    case AL_MIDI_ControlChange:
        switch (byte1) {
        case AL_MIDI_PAN_CTRL:
            player->chanState[channel].pan = byte2;
            for (state = player->vAllocHead; state != 0; state = state->next) {
                if (state->channel == channel) {
                    pan = sequenceVoicePan(state, player);
                    audioVoicePostType12(player->drvr, &state->voice, pan);
                }
            }
            break;
        case AL_MIDI_VOLUME_CTRL:
            player->chanState[channel].vol = byte2;
            for (state = player->vAllocHead; state != 0; state = state->next) {
                if (state->channel == channel && state->envPhase != AL_PHASE_RELEASE) {
                    volume = sequenceVoiceGain(state, player);
                    audioScheduleVolume(player->drvr, &state->voice, volume,
                                        sequenceVoiceDelta(state, player->curTime));
                }
            }
            break;
        case AL_MIDI_PRIORITY_CTRL:
            player->chanState[channel].priority = byte2;
            break;
        case AL_MIDI_SUSTAIN_CTRL:
            player->chanState[channel].sustain = byte2;
            for (state = player->vAllocHead; state != 0; state = state->next) {
                if (state->channel == channel && state->phase != AL_PHASE_RELEASE) {
                    if (byte2 > AL_SUSTAIN) {
                        if (state->phase == AL_PHASE_NOTEON) {
                            state->phase = AL_PHASE_SUSTAIN;
                        }
                    } else {
                        if (state->phase == AL_PHASE_SUSTAIN) {
                            state->phase = AL_PHASE_NOTEON;
                        } else if (state->phase == AL_PHASE_SUSTREL) {
                            state->phase = AL_PHASE_RELEASE;
                            sequenceReleaseVoice(player, &state->voice, state->sound->envelope->releaseTime);
                        }
                    }
                }
            }
            break;
        case AL_MIDI_FX1_CTRL:
            player->chanState[channel].fxmix = byte2;
            for (state = player->vAllocHead; state != 0; state = state->next) {
                if (state->channel == channel) {
                    audioVoicePostType16(player->drvr, &state->voice, byte2);
                }
            }
            break;
        case AL_MIDI_FX_CTRL_0:
        case AL_MIDI_FX_CTRL_1:
        case AL_MIDI_FX_CTRL_2:
        case AL_MIDI_FX_CTRL_3:
        case AL_MIDI_FX_CTRL_4:
        case AL_MIDI_FX_CTRL_5:
        case AL_MIDI_FX_CTRL_6:
        case AL_MIDI_FX_CTRL_7:
        case AL_MIDI_FX3_CTRL:
        default:
            break;
        }
        break;
    case AL_MIDI_ProgramChange:
        if (key < player->bank->instCount) {
            ALInstrument *instrument = player->bank->instArray[key];

            sequenceSetInstrument(player, instrument, channel);
        }
        break;
    case AL_MIDI_PitchBendChange: {
        f32 ratio;
        s32 cents;

        bend = ((byte2 << 7) + byte1) - 8192;
        cents = (player->chanState[channel].bendRange * bend) / 8192;
        ratio = floatPowInt(cents);
        player->chanState[channel].pitchBend = ratio;
        for (state = player->vAllocHead; state != 0; state = state->next) {
            if (state->channel == channel) {
                audioVoicePostPitch(player->drvr, &state->voice, state->pitch * ratio * state->vibrato);
            }
        }
    } break;
    default:
        break;
    }
}

/** Stop the oscillators of a voice and drop their events. */
void sequenceStopOscillator(ALSeqPlayer *player, AlVoiceState *voice) {
    AlEventListItem *item, *next;
    s16 type;

    for (item = (AlEventListItem *)player->evtq.allocList.next; item != 0; item = next) {
        next = (AlEventListItem *)item->node.next;
        type = item->evt.type;
        if (type == AL_TREM_OSC_EVT || type == AL_VIB_OSC_EVT) {
            if (item->evt.msg.osc.vs == voice) {
                (*player->stopOsc)(item->evt.msg.osc.oscState);
                audioUnlinkNode((struct ListNode *)item);
                if (next) {
                    next->delta += item->delta;
                }
                audioLinkNode((struct ListNode *)item, (struct ListNode *)&player->evtq.freeList);
                if (type == AL_TREM_OSC_EVT) {
                    voice->flags = voice->flags & (u8)~SEQUENCE_VOICE_TREMOLO;
                } else {
                    voice->flags = voice->flags & (u8)~SEQUENCE_VOICE_VIBRATO;
                }
                if (!voice->flags) {
                    return;
                }
            }
        }
    }
}

/** Give a channel the settings of an instrument. */
void sequenceSetInstrument(ALSeqPlayer *owner, ALInstrument *src, int index) {
    owner->chanState[index].instrument = src;
    owner->chanState[index].pan = src->pan;
    owner->chanState[index].vol = src->volume;
    owner->chanState[index].priority = src->priority;
    owner->chanState[index].bendRange = src->bendRange;
}
