#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800e9538.h"
#include "game/sys_8011c210.h"
#include "include_asm.h"

/**
 * Set the volume of a sequence player.
 *
 * @behavior Post a volume event with the new volume on the event queue of the sequence player.
 */
void sequenceSetVolume(void *seqp, s16 volume) {
    AudioQueueEvent event;

    event.type = 0xA;
    event.payload.volume = volume;
    audioPostEvent((u8 *)&((ALSeqPlayer *)seqp)->evtq, &event.type, 0);
}
