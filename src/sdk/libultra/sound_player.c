/*
 * The sound player: it starts single sounds on the voices of the synthesizer and runs their envelopes from its own events.
 * The file is compiled as a whole (-O3), so its static functions share registers.
 */
#include "sdk/sound_player.h"

#include "game/mapped_calls.h"
#include "game/sys_8011c210.h"
#include "sdk/audio_calls.h"
#include "sdk/audio_data.h"
#include "sdk/audio_links.h"
#include "sdk/audio_utility.h"
#include "sdk/sound_slot.h"
#include "sdk/voice_commands.h"
#include "sdk/voice_volume.h"

#define SOUND_MIN_PITCH 0.0001
#define SOUND_LONGEST_TIME 2147483647.0
#define SOUND_FRAME_US 16000

enum SoundEventType {
    SOUND_PLAY_EVENT,
    SOUND_STOP_EVENT,
    SOUND_PAN_EVENT,
    SOUND_VOLUME_EVENT,
    SOUND_PITCH_EVENT,
    SOUND_FRAME_EVENT,
    SOUND_DECAY_EVENT,
    SOUND_END_EVENT,
    SOUND_FX_EVENT
};

/* An event of the sound player: its type, the sound it is for and the new value of a setting. */
typedef union {
    AlEvent message;
    struct {
        s16 type;
        Slot *slot;
        union {
            u8 pan;
            u8 mix;
            s16 volume;
            f32 pitch;
        } value;
    } sound;
} SoundEvent;

static void soundHandleEvent(ALSndPlayer *player, SoundEvent *event);
static void soundRemoveEvents(AlEventQueue *queue, Slot *slot);
static s32 soundScaleTime(s32 time, f32 pitch);

/**
 * Set up a sound player and add it to the synthesizer.
 *
 * @param player the player to fill
 * @param config its limits and its heap
 */
void soundPlayerInit(ALSndPlayer *player, AlSndpConfig *config) {
    AlEventListItem *events;
    AlEvent event;
    u32 i;
    Slot *states;

    player->maxSounds = config->maxSounds;
    player->target = -1;
    player->frameTime = SOUND_FRAME_US;
    player->sndState = audioHeapAllocate(0, 0, config->heap, 1, config->maxSounds * sizeof(Slot));
    states = player->sndState;
    for (i = 0; i < (u32)config->maxSounds; i++) {
        states[i].sound = NULL;
    }

    events = audioHeapAllocate(0, 0, config->heap, 1, config->maxEvents * sizeof(AlEventListItem));
    eventPoolInit(&player->evtq, events, config->maxEvents);

    player->drvr = (AlSynth *)audioSynthDriver;
    player->node.next = 0;
    player->node.handler = soundPlayerUpdate;
    player->node.clientData = player;
    listPushFrontMasked(player->drvr, &player->node);

    event.type = SOUND_FRAME_EVENT;
    audioPostEvent((u8 *)&player->evtq, &event.type, player->frameTime);
    player->nextDelta = eventListNext(&player->evtq, &player->nextEvent.type);
}

/**
 * Run the events of a sound player that are due.
 *
 * @param node the sound player
 * @return the time to the next event
 */
ALMicroTime soundPlayerUpdate(void *node) {
    ALSndPlayer *player = (ALSndPlayer *)node;
    SoundEvent event;

    do {
        switch (player->nextEvent.type) {
        case SOUND_FRAME_EVENT:
            event.sound.type = SOUND_FRAME_EVENT;
            audioPostEvent((u8 *)&player->evtq, &event.sound.type, player->frameTime);
            break;
        default:
            soundHandleEvent(player, (SoundEvent *)&player->nextEvent);
            break;
        }
        player->nextDelta = eventListNext(&player->evtq, &player->nextEvent.type);
    } while (player->nextDelta == 0);
    player->curTime += player->nextDelta;
    return player->nextDelta;
}

/** Start, stop or change one sound. */
static void soundHandleEvent(ALSndPlayer *player, SoundEvent *event) {
    ALVoiceConfig config;
    ALSound *sound;
    AlVoice *voice;
    u8 pan;
    f32 pitch;
    SoundEvent next;
    Slot *slot;
    s16 loud;
    s32 volume;
    s16 place;
    ALMicroTime delta;
    f32 tune;

    slot = event->sound.slot;
    sound = slot->sound;
    switch (event->sound.type) {
    case SOUND_PLAY_EVENT:
        if (slot->state != AL_STOPPED || !sound) {
            return;
        }
        config.fxBus = 0;
        config.priority = slot->priority;
        config.unityPitch = 0;
        voice = &slot->voice;
        audioAllocateVoice(player->drvr, voice, &config);
        loud = (s16)((s32)sound->envelope->attackVolume * slot->volume / AL_VOL_FULL);
        place = slot->pan - AL_PAN_CENTER + sound->samplePan;
        place = MAX(place, AL_PAN_LEFT);
        pan = (u8)MIN(place, AL_PAN_RIGHT);
        pitch = slot->pitch;
        delta = sound->envelope->attackTime;
        audioVoicePostType14(player->drvr, voice, (s32)sound->wavetable);
        slot->state = AL_PLAYING;
        audioVoicePostType12(player->drvr, voice, pan);
        audioScheduleVolume(player->drvr, voice, loud, delta);
        audioVoicePostPitch(player->drvr, voice, pitch);
        audioVoicePostType16(player->drvr, voice, slot->fxMix);
        next.sound.type = SOUND_DECAY_EVENT;
        next.sound.slot = slot;
        delta = soundScaleTime(sound->envelope->attackTime, slot->pitch);
        audioPostEvent((u8 *)&player->evtq, &next.sound.type, delta);
        break;
    case SOUND_STOP_EVENT:
        if (slot->state != AL_PLAYING || !sound) {
            return;
        }
        delta = soundScaleTime(sound->envelope->releaseTime, slot->pitch);
        audioScheduleVolume(player->drvr, &slot->voice, 0, delta);
        if (delta) {
            next.sound.type = SOUND_END_EVENT;
            next.sound.slot = slot;
            audioPostEvent((u8 *)&player->evtq, &next.sound.type, delta);
            slot->state = AL_STOPPING;
        } else {
            audioVoicePostType15(player->drvr, &slot->voice);
            audioVoiceRelease(player->drvr, &slot->voice);
            soundRemoveEvents(&player->evtq, slot);
            slot->state = AL_STOPPED;
        }
        break;
    case SOUND_PAN_EVENT:
        slot->pan = event->sound.value.pan;
        if (slot->state == AL_PLAYING && sound) {
            place = slot->pan - AL_PAN_CENTER + sound->samplePan;
            place = MAX(place, AL_PAN_LEFT);
            pan = (u8)MIN(place, AL_PAN_RIGHT);
            audioVoicePostType12(player->drvr, &slot->voice, pan);
        }
        break;
    case SOUND_PITCH_EVENT:
        tune = event->sound.value.pitch;
        slot->pitch = tune;
        if (tune < SOUND_MIN_PITCH) {
            slot->pitch = SOUND_MIN_PITCH;
        }
        if (slot->state == AL_PLAYING) {
            audioVoicePostPitch(player->drvr, &slot->voice, slot->pitch);
        }
        break;
    case SOUND_FX_EVENT:
        slot->fxMix = event->sound.value.mix;
        if (slot->state == AL_PLAYING) {
            audioVoicePostType16(player->drvr, &slot->voice, slot->fxMix);
        }
        break;
    case SOUND_VOLUME_EVENT:
        slot->volume = event->sound.value.volume;
        if (slot->state == AL_PLAYING && sound) {
            volume = sound->envelope->decayVolume * slot->volume / AL_VOL_FULL;
            audioScheduleVolume(player->drvr, &slot->voice, volume, AL_GAIN_CHANGE_TIME);
        }
        break;
    case SOUND_DECAY_EVENT:
        /* A looped sound has no decay. */
        if (sound->envelope->decayTime != -1) {
            volume = sound->envelope->decayVolume * slot->volume / AL_VOL_FULL;
            delta = soundScaleTime(sound->envelope->decayTime, slot->pitch);
            audioScheduleVolume(player->drvr, &slot->voice, volume, delta);
            next.sound.type = SOUND_STOP_EVENT;
            next.sound.slot = slot;
            audioPostEvent((u8 *)&player->evtq, &next.sound.type, delta);
        }
        break;
    case SOUND_END_EVENT:
        audioVoicePostType15(player->drvr, &slot->voice);
        audioVoiceRelease(player->drvr, &slot->voice);
        soundRemoveEvents(&player->evtq, slot);
        slot->state = AL_STOPPED;
        break;
    }
}

/** Drop every waiting event of one sound. */
static void soundRemoveEvents(AlEventQueue *queue, Slot *slot) {
    AlLink *node, *nextNode;
    AlEventListItem *item, *nextItem;
    SoundEvent *event;
    OSIntMask mask;

    mask = osSetIntMask(OS_IM_NONE);
    node = queue->allocList.next;
    while (node != 0) {
        nextNode = node->next;
        item = (AlEventListItem *)node;
        nextItem = (AlEventListItem *)nextNode;
        event = (SoundEvent *)&item->evt;
        if (event->sound.slot == slot) {
            if (nextItem) {
                nextItem->delta += item->delta;
            }
            audioUnlinkNode((struct ListNode *)node);
            audioLinkNode((struct ListNode *)node, (struct ListNode *)&queue->freeList);
        }
        node = nextNode;
    }
    osSetIntMask(mask);
}

/** Divide a time by a pitch, at most the longest time. */
static s32 soundScaleTime(s32 time, f32 pitch) {
    f64 scaled;
    s32 result;

    scaled = time / pitch;
    if (scaled > SOUND_LONGEST_TIME) {
        result = 0x7FFFFFFF;
    } else {
        result = (s32)scaled;
    }
    return result;
}
