#ifndef SDK_VOICE_LISTS_H
#define SDK_VOICE_LISTS_H

#include <ultra64.h>

#include "sdk/audio_links.h"

void audioVoiceMoveToLameList(s32 base, struct ListNode *entry);
void audioReclaimLameList(void *driver);
void updatePoolFree(s32 *entry);
s32 *audioAllocateUpdate(void);

#endif
