#ifndef SDK_SOUND_SLOT_H
#define SDK_SOUND_SLOT_H

#include <ultra64.h>

/* The state of one allocated sound: its voice and what the player last set for it. */
typedef struct Slot {
    AlVoice voice;
    ALSound *sound;
    s16 priority;
    f32 pitch;
    s32 state;
    s16 volume;
    u8 pan;
    u8 fxMix;
} Slot;

s16 soundAllocateSlot(ALSndPlayer *player, ALSound *sound);

#endif
