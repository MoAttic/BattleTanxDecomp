#ifndef GAME_SYS_8011C210_H
#define GAME_SYS_8011C210_H

#include <PR/abi.h>
#include "shared/bt_span_1000_code_80091a60.h"
#pragma once

#include "sdk/audio_utility.h"
#include <PR/libaudio.h>

#include "shared/bt_common_types_d507c48987bb.h"
#pragma once


#pragma once

void audioPostEventType11(ALSeqPlayer *owner);

#pragma once

typedef struct Slot Slot;
/* The state of one allocated sound: its voice and what the player last set for it. */
struct Slot {
    AlVoice voice;
    ALSound *sound;
    s16 priority;
    f32 pitch;
    s32 state;
    s16 volume;
    u8 pan;
    u8 fxMix;
};

int slotTableCurrentValue28(ALSndPlayer *owner);
#include "sdk/libultra.h"
#pragma once


#pragma once


typedef struct AudioQueueEvent {
    short type;
    union {
        int words[3];
        short volume;
        struct {
            int slot;
            union {
                float pitch;
                unsigned char pan;
                short volume;
            } value;
        } sound;
    } payload;
} AudioQueueEvent;

void audioPostEvent(u8 *storage, s16 *message, s32 delta);

#endif
