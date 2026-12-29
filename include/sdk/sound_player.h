#ifndef SDK_SOUND_PLAYER_H
#define SDK_SOUND_PLAYER_H

#include <ultra64.h>

ALMicroTime soundPlayerUpdate(void *node);
void soundPlayerInit(ALSndPlayer *player, AlSndpConfig *config);

#endif
