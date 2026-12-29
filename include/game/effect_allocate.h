#ifndef GAME_EFFECT_ALLOCATE_H
#define GAME_EFFECT_ALLOCATE_H

#include <ultra64.h>

void *effectAllocate(u8 group, s32 kind, s32 size);
s32 effectKindUsesDefault(s32 arg0);
void *effectSlotFree(u8 group, s32 kind, s32 size);

#endif
