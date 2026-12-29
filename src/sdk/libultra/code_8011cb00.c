#include "game/sys_8011c210.h"

/**
 * Set the pitch of the current sound slot.
 *
 * @behavior Post a pitch event with the new pitch for the current slot on the event queue of the sound player.
 */
void soundPlayerSetPitch(ALSndPlayer *player, f32 arg1) {
    AudioQueueEvent event;
    Slot *slots = player->sndState;

    event.type = 4;
    event.payload.sound.slot = (s32)&slots[player->target];
    event.payload.sound.value.pitch = arg1;
    audioPostEvent((u8 *)&((ALSndPlayer *)player)->evtq, &event.type, 0);
}
