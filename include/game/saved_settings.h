#ifndef GAME_SAVED_SETTINGS_H
#define GAME_SAVED_SETTINGS_H

#include <ultra64.h>

typedef struct SavedPreset {
    s32 words[17];
} SavedPreset;

typedef struct SavedSettings {
    s32 version;
    s32 versionCopy;
    s8 level;
    s32 score;
    s32 lives;
    s16 stage;
    u8 difficulty;
    u8 powerups;
    u8 powerupRegen;
    u8 controllerPreset;
    u8 baseDefense;
    u8 unlimitedAmmo;
    s32 effectsVolume;
    s32 musicVolume;
    SavedPreset preset;
} SavedSettings;

#endif
