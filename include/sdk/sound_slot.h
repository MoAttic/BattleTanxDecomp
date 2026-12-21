#ifndef SDK_SOUND_SLOT_H
#define SDK_SOUND_SLOT_H

#include <ultra64.h>

typedef struct {
    AlVoice voice;
    ALSound *sound;
    s16 state;
    f32 pitch;
    s32 active;
    s16 volume;
    u8 pan, mix;
} SoundSlot;

s16 soundAllocateSlot(ALSndPlayer *player, ALSound *sound);

#endif
