#include "game/sys_8011c210.h"

/**
 * Post a type 1 event for the current sound slot.
 *
 * @behavior Post a type 1 event naming the current slot on the event queue of the sound player.
 */
void soundPostType01(ALSndPlayer *player) {
    AudioQueueEvent event;
    Slot *slots = player->sndState;

    event.type = 1;
    event.payload.sound.slot = (s32)&slots[player->target];
    audioPostEvent((u8 *)&((ALSndPlayer *)player)->evtq, &event.type, 0);
}
