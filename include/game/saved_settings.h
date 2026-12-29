#ifndef GAME_SAVED_SETTINGS_H
#define GAME_SAVED_SETTINGS_H

#include <ultra64.h>

typedef struct SavedPreset {
    s32 words[17];
} SavedPreset;

typedef struct SavedSettings {
    s32 value00;
    s32 value04;
    s8 value08;
    s32 value0C;
    s32 value10;
    s16 value14;
    u8 value16;
    u8 value17;
    u8 value18;
    u8 value19;
    u8 value1A;
    u8 value1B;
    s32 value1C;
    s32 value20;
    SavedPreset preset;
} SavedSettings;

#endif
