#include "game/sys_8011c210.h"

/**
 * Set the pan of the current sound slot.
 *
 * @behavior Post a pan event with the new pan for the current slot on the event queue of the sound player.
 */
void soundPostPan(SlotTable *player, u8 arg1) {
    AudioQueueEvent event;
    Slot *slots = player->slots;

    event.type = 8;
    event.payload.sound.slot = (s32)&slots[player->current];
    event.payload.sound.value.pan = arg1;
    audioPostEvent((u8 *)&((ALSndPlayer *)player)->evtq, &event.type, 0);
}
