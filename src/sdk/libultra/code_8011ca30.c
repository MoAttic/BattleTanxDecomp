#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800e9538.h"
#include "game/sys_8011c210.h"

/**
 * Post a start event for the current sound slot when the slot is idle.
 *
 * @behavior Find the slot of the current sound and, when its busy word is zero, post a type 0 event naming that slot
 * on the event queue of the sound player.
 */
void soundPostType00IfIdle(void *arg0) {
    AudioQueueEvent event;
    s32 temp_v0;

    temp_v0 = (*(s32 *)((u8 *)(arg0) + 0x40));
    if ((*(s32 *)((u8 *)((((*(s32 *)((u8 *)(arg0) + 0x3C)) * 0x30) + temp_v0)) + 0x28)) == 0) {
        event.type = 0;
        event.payload.sound.slot = ((*(s32 *)((u8 *)(arg0) + 0x3C)) * 0x30) + temp_v0;
        audioPostEvent((u8 *)&((ALSndPlayer *)arg0)->evtq, &event.type, 0);
    }
}
