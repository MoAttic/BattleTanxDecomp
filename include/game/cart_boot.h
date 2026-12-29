#ifndef GAME_CART_BOOT_H
#define GAME_CART_BOOT_H

#include <ultra64.h>

void cartDmaRead(s32 romAddress, s32 destination, s32 size);
void bootStartIdleThread(s32 argument);
void bootIdleThread(s32 argument);

extern void bootCreateQueueAndRunMain(void *arg);

#endif
